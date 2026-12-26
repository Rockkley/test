package com.rockkley.neondrift

import android.app.Activity
import android.os.Bundle
import android.content.Context
import android.graphics.*
import android.graphics.drawable.GradientDrawable
import android.view.*
import android.widget.*
import kotlin.math.*
import kotlin.random.Random

class MainActivity : Activity() {
    private lateinit var root: FrameLayout
    private lateinit var game: NeonGameView
    private var panel: View? = null
    private var best = 0
    private val cyan = Color.rgb(60, 239, 225)

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.setFlags(1024, 1024)
        window.statusBarColor = Color.rgb(5, 8, 20)
        window.navigationBarColor = Color.rgb(5, 8, 20)
        hideBars()
        best = getPreferences(Context.MODE_PRIVATE).getInt("best", 0)
        root = FrameLayout(this)
        game = NeonGameView(this, ::gameOver)
        root.addView(game)
        setContentView(root)
        showMenu()
    }

    private fun hideBars() {
        window.decorView.systemUiVisibility = (View.SYSTEM_UI_FLAG_FULLSCREEN or
            View.SYSTEM_UI_FLAG_HIDE_NAVIGATION or View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY or
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE or View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN or
            View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION)
    }

    private fun dp(v: Int) = (v * resources.displayMetrics.density).toInt()
    private fun text(s: String, size: Float, color: Int, bold: Boolean = false) =
        TextView(this).apply {
            text = s
            textSize = size
            setTextColor(color)
            gravity = Gravity.CENTER
            letterSpacing = .04f
            if (bold) setTypeface(typeface, Typeface.BOLD)
        }
    private fun btn(s: String, primary: Boolean = false, action: () -> Unit) =
        TextView(this).apply {
            text = s; gravity = Gravity.CENTER; textSize = 15f
            setTypeface(typeface, Typeface.BOLD)
            setTextColor(if (primary) Color.rgb(5, 15, 28) else Color.WHITE)
            background = GradientDrawable(GradientDrawable.Orientation.LEFT_RIGHT,
                if (primary) intArrayOf(0xff43eadf.toInt(), 0xff83ffb5.toInt())
                else intArrayOf(0xff23395d.toInt(), 0xff172342.toInt())).apply {
                cornerRadius = dp(18).toFloat()
            }
            setPadding(dp(18), dp(14), dp(18), dp(14))
            setOnClickListener { action() }
        }
    private fun showCard(vararg views: View) {
        panel?.let { root.removeView(it) }
        val box = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
            setPadding(dp(26), dp(30), dp(26), dp(30))
            background = GradientDrawable(GradientDrawable.Orientation.TL_BR,
                intArrayOf(0xff142442.toInt(), 0xff080f22.toInt())).apply {
                cornerRadius = dp(26).toFloat()
                setStroke(dp(1), 0xff36577c.toInt())
            }
        }
        views.forEach { v ->
            val lp = LinearLayout.LayoutParams(-1, -2)
            lp.bottomMargin = dp(12)
            box.addView(v, lp)
        }
        val scrim = FrameLayout(this).apply {
            setBackgroundColor(0xb9000615.toInt())
            addView(box, FrameLayout.LayoutParams(-1, -2, Gravity.CENTER).apply {
                leftMargin = dp(24); rightMargin = dp(24)
            })
        }
        root.addView(scrim, FrameLayout.LayoutParams(-1, -1))
        panel = scrim
    }
    private fun clearCard() { panel?.let { root.removeView(it) }; panel = null }
    private fun showMenu() {
        game.pause()
        showCard(
            text("NEON", 17f, cyan, true),
            text("DRIFT", 48f, Color.WHITE, true),
            text("SURVIVE THE GRID", 11f, 0xff9eb5d3.toInt(), true),
            text("Скользи между препятствиями.\nСобирай энергию. Держи темп.", 15f, 0xffd0ddf0.toInt()),
            text("ЛУЧШИЙ РЕЗУЛЬТАТ  •  $best", 13f, 0xff68f1df.toInt(), true),
            btn("НАЧАТЬ ЗАЕЗД", true) { clearCard(); game.start() },
            btn("КАК ИГРАТЬ") { showHowTo() },
            text("Управление касанием левой или правой стороны экрана", 10f, 0xff91a8c4.toInt())
        )
    }
    private fun showHowTo() {
        showCard(
            text("ПРАВИЛА ЗАЕЗДА", 22f, Color.WHITE, true),
            text("• Касайся слева или справа, чтобы менять полосу.\n\n• Избегай красных барьеров.\n\n• Бирюзовые сферы дают бонусные очки.\n\n• Скорость постепенно растёт.\n\n• Рекорд сохраняется на устройстве.", 14f, 0xffc5d8ed.toInt()),
            btn("ПОНЯТНО") { showMenu() }
        )
    }
    private fun gameOver(score: Int) {
        if (score > best) {
            best = score
            getPreferences(Context.MODE_PRIVATE).edit().putInt("best", best).apply()
        }
        showCard(
            text("ЗАЕЗД ОКОНЧЕН", 21f, Color.WHITE, true),
            text(score.toString(), 60f, cyan, true),
            text("ОЧКИ", 11f, 0xff8ea8c8.toInt(), true),
            text("РЕКОРД  •  $best", 14f, 0xff75ffb5.toInt(), true),
            btn("ЕЩЁ РАЗ", true) { clearCard(); game.start() },
            btn("В ГЛАВНОЕ МЕНЮ") { showMenu() }
        )
    }
    override fun onPause() { super.onPause(); if (::game.isInitialized) game.pause() }
    override fun onResume() { super.onResume(); hideBars() }
}

private data class Barrier(val lane: Int, var y: Float, val w: Float, val h: Float)
private data class Energy(val lane: Int, var y: Float, val r: Float)
private data class Star(val x: Float, val y: Float, val speed: Float)

private class NeonGameView(context: Context, private val onEnd: (Int) -> Unit) : View(context) {
    private val p = Paint(Paint.ANTI_ALIAS_FLAG)
    private val rng = Random(System.nanoTime())
    private val barriers = mutableListOf<Barrier>()
    private val energy = mutableListOf<Energy>()
    private val stars = List(90) { Star(rng.nextFloat(), rng.nextFloat(), rng.nextFloat() * .8f + .2f) }
    private var active = false
    private var last = 0L
    private var lane = 1
    private var seconds = 0f
    private var spawn = .5f
    private var orbSpawn = 1f
    private var score = 0
    private val cyan = 0xff42f0df.toInt()
    private val green = 0xff79ffba.toInt()
    private val red = 0xffff527a.toInt()
    private val white = 0xfff0f7ff.toInt()

    fun start() {
        barriers.clear(); energy.clear()
        lane = 1; seconds = 0f; spawn = .5f; orbSpawn = 1.2f; score = 0
        active = true; last = System.nanoTime(); invalidate()
    }
    fun pause() { active = false; invalidate() }
    private fun trackW() = width * .78f
    private fun left() = (width - trackW()) / 2f
    private fun laneW() = trackW() / 3f
    private fun center(i: Int) = left() + laneW() * (i + .5f)

    override fun onDraw(c: Canvas) {
        super.onDraw(c)
        val now = System.nanoTime()
        val dt = if (last == 0L) 0f else ((now-last)/1e9f).coerceIn(0f, .04f)
        last = now
        if (active) update(dt)
        c.drawColor(0xff050814.toInt())
        background(c)
        track(c)
        objects(c)
        player(c)
        hud(c)
        if (active) postInvalidateOnAnimation()
    }
    private fun update(dt: Float) {
        seconds += dt
        val speed = (height * (.50f + seconds * .010f)).coerceAtMost(height * 1.25f)
        spawn -= dt
        if (spawn <= 0f) {
            spawn += (.94f - seconds * .009f).coerceAtLeast(.40f)
            val h = height * .075f
            val bw = laneW() * .54f
            val a = rng.nextInt(3)
            barriers.add(Barrier(a, -h, bw, h))
            if (seconds > 14f && rng.nextFloat() < .22f) {
                barriers.add(Barrier((a + rng.nextInt(1, 3)) % 3, -h * 1.7f, bw, h))
            }
        }
        orbSpawn -= dt
        if (orbSpawn <= 0f) {
            orbSpawn = rng.nextFloat() * 1.25f + 1f
            energy.add(Energy(rng.nextInt(3), -height * .06f, height * .018f))
        }
        barriers.forEach { it.y += speed * dt }
        energy.forEach { it.y += speed * dt * .92f }
        barriers.removeAll { it.y > height + 90 }
        energy.removeAll { it.y > height + 90 }

        val py = height * .79f
        val ph = height * .026f
        val pw = laneW() * .19f
        if (barriers.any { it.lane == lane && abs(it.y + it.h/2 - py) < it.h/2 + ph && abs(center(it.lane)-center(lane)) < it.w/2 + pw }) {
            active = false
            onEnd(score)
            return
        }
        val collected = energy.filter { it.lane == lane && abs(it.y-py) < it.r + ph + height*.012f }
        if (collected.isNotEmpty()) {
            score += 35 * collected.size
            energy.removeAll(collected.toSet())
        }
        score += (dt * (10f + seconds * .45f)).toInt()
    }
    private fun background(c: Canvas) {
        val glow = Paint(Paint.ANTI_ALIAS_FLAG).apply {
            shader = RadialGradient(width*.5f, height*.56f, width*.76f,
                intArrayOf(0x26312b75, 0x0c142c55, Color.TRANSPARENT), null, Shader.TileMode.CLAMP)
        }
        c.drawRect(0f,0f,width.toFloat(),height.toFloat(),glow)
        for (s in stars) {
            val y = (s.y * height + seconds * height * s.speed * .025f) % height
            p.color = 0xff7fc9e8.toInt()
            p.alpha = (35 + s.speed*95).toInt()
            c.drawCircle(s.x*width, y, 1f+s.speed*1.2f, p)
        }
        p.alpha = 255
    }
    private fun track(c: Canvas) {
        val top = height*.13f; val bottom=height*.96f
        val path=Path().apply {
            moveTo(width*.37f,top); lineTo(width*.63f,top)
            lineTo(left()+trackW(),bottom); lineTo(left(),bottom); close()
        }
        p.shader=LinearGradient(0f,top,0f,bottom,intArrayOf(0x261f7290,0x1a12395f,0x351a5978),null,Shader.TileMode.CLAMP)
        c.drawPath(path,p); p.shader=null
        p.color=0xaa35dce0.toInt(); p.strokeWidth=2f
        c.drawLine(width*.37f,top,left(),bottom,p)
        c.drawLine(width*.63f,top,left()+trackW(),bottom,p)
        for(i in 1..2) {
            c.drawLine(width*(.37f+.26f*i/3f),top,left()+trackW()*i/3f,bottom,p.apply { color=0x6650b6d7 })
        }
        val offset=(seconds*(.65f+seconds*.012f)*height*.08f)%(height*.095f)
        for(i in 0..12) {
            val q=(i*height*.095f+offset)/height
            val y=top+q*(bottom-top); val s=(y-top)/(bottom-top)
            p.color=Color.argb((14+s*18).toInt(),86,186,210); p.strokeWidth=1f
            c.drawLine(width*.37f+(left()-width*.37f)*s,y,width*.63f+(left()+trackW()-width*.63f)*s,y,p)
        }
    }
    private fun objects(c: Canvas) {
        barriers.forEach { o ->
            val x=center(o.lane); val r=RectF(x-o.w/2,o.y,x+o.w/2,o.y+o.h)
            p.setShadowLayer(22f,0f,0f,red)
            p.shader=LinearGradient(r.left,r.top,r.right,r.bottom,intArrayOf(0xffff5b77.toInt(),0xff7e1948.toInt()),null,Shader.TileMode.CLAMP)
            c.drawRoundRect(r,12f,12f,p); p.shader=null; p.clearShadowLayer()
            p.color=0xbffff0f2.toInt(); p.strokeWidth=3f
            c.drawLine(r.left+9,r.top+7,r.right-9,r.top+7,p)
        }
        energy.forEach { o ->
            val x=center(o.lane)
            p.setShadowLayer(22f,0f,0f,cyan)
            p.shader=RadialGradient(x-o.r*.3f,o.y-o.r*.35f,o.r*1.4f,intArrayOf(Color.WHITE,cyan,0x0038efe2),null,Shader.TileMode.CLAMP)
            c.drawCircle(x,o.y,o.r*1.45f,p); p.shader=null; p.clearShadowLayer()
            p.color=white; c.drawCircle(x-o.r*.25f,o.y-o.r*.3f,o.r*.22f,p)
        }
    }
    private fun player(c: Canvas) {
        val x=center(lane); val y=height*.79f; val w=laneW()*.44f; val h=height*.045f
        val halo=Paint(Paint.ANTI_ALIAS_FLAG).apply {
            shader=RadialGradient(x,y,w*2.2f,intArrayOf(0x9938efe2.toInt(),0x0038efe2),null,Shader.TileMode.CLAMP)
        }
        c.drawCircle(x,y,w*2.2f,halo)
        val r=RectF(x-w/2,y-h/2,x+w/2,y+h/2)
        p.setShadowLayer(26f,0f,0f,cyan)
        p.shader=LinearGradient(r.left,r.top,r.right,r.bottom,intArrayOf(0xff73ffca.toInt(),0xff2dc1e2.toInt()),null,Shader.TileMode.CLAMP)
        c.drawRoundRect(r,h*.45f,h*.45f,p); p.shader=null; p.clearShadowLayer()
        p.color=Color.WHITE
        c.drawRoundRect(r.left+w*.17f,r.top+h*.18f,r.right-w*.17f,r.top+h*.31f,h,h,p)
        p.color=0xaa05172d.toInt(); c.drawCircle(x,y,h*.16f,p)
    }
    private fun hud(c: Canvas) {
        val y=height*.045f
        p.typeface=Typeface.create("sans-serif",Typeface.BOLD)
        p.textAlign=Paint.Align.LEFT; p.color=Color.WHITE; p.textSize=height*.028f
        c.drawText("SCORE",width*.09f,y+p.textSize,p)
        p.textSize=height*.052f; p.color=cyan
        c.drawText(score.toString(),width*.09f,y+p.textSize*2.15f,p)
        p.textAlign=Paint.Align.RIGHT; p.textSize=height*.018f; p.color=0xff91a8c4.toInt()
        c.drawText("NEON DRIFT",width*.91f,y+p.textSize,p)
        p.textSize=height*.026f; p.color=Color.WHITE
        c.drawText("${seconds.toInt()}s  •  x${String.format(java.util.Locale.US,"%.1f",1f+seconds/50f)}",width*.91f,y+p.textSize*2.2f,p)
        val w=width*.28f; val l=width/2-w/2
        p.color=0x4439d5d4; c.drawRoundRect(l,height*.055f,l+w,height*.061f,8f,8f,p)
        p.color=green; c.drawRoundRect(l,height*.055f,l+w*(seconds/60f).coerceIn(0f,1f),height*.061f,8f,8f,p)
        if(active && seconds<5f) {
            p.textAlign=Paint.Align.CENTER; p.textSize=height*.018f; p.color=0xcccae8f4.toInt()
            c.drawText("TAP LEFT  /  TAP RIGHT",width/2f,height*.91f,p)
        }
    }
    override fun onTouchEvent(e: MotionEvent): Boolean {
        if(!active) return true
        if(e.action==MotionEvent.ACTION_DOWN) {
            lane=if(e.x<width/2f) (lane-1).coerceAtLeast(0) else (lane+1).coerceAtMost(2)
            return true
        }
        return true
    }
}