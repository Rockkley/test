extends Node3D

const WALK_SPEED := 5.2
const JUMP_SPEED := 8.0
const GRAVITY := 24.0
const MAX_HEALTH := 100

var rng := RandomNumberGenerator.new()
var player: CharacterBody3D
var camera_pivot: Node3D
var camera: Camera3D
var touch_flags := {"up": false, "down": false, "left": false, "right": false}
var interactables: Array[Dictionary] = []
var enemies: Array[Dictionary] = []

var health := MAX_HEALTH
var gold := 0
var moonleaf := 0
var potions := 0
var experience := 0
var player_level := 1
var quest_state := 0 # 0: not accepted, 1: active, 2: complete
var attack_cooldown := 0.0
var message_time := 0.0
var elapsed := 0.0
var mouse_dragging := false
var bag_open := false
var game_over := false

var status_label: Label
var quest_label: Label
var message_label: Label
var hp_bar: ProgressBar
var xp_bar: ProgressBar
var bag_panel: PanelContainer
var bag_label: Label
var overlay: Control


func _ready() -> void:
	rng.seed = 912734
	_configure_input()
	_build_world()
	_spawn_player()
	_build_hud()
	_show_message("The forest has gone quiet. Find the Forest Keeper near the cabin.")
	_refresh_hud()


func _configure_input() -> void:
	_add_key_action("move_forward", KEY_W)
	_add_key_action("move_back", KEY_S)
	_add_key_action("move_left", KEY_A)
	_add_key_action("move_right", KEY_D)
	_add_key_action("jump", KEY_SPACE)
	_add_key_action("interact", KEY_E)
	_add_key_action("attack", KEY_F)
	_add_key_action("potion", KEY_H)


func _add_key_action(action_name: String, keycode: Key) -> void:
	if not InputMap.has_action(action_name):
		InputMap.add_action(action_name)
	var key_event := InputEventKey.new()
	key_event.physical_keycode = keycode
	InputMap.action_add_event(action_name, key_event)


func _build_world() -> void:
	var environment := WorldEnvironment.new()
	var env := Environment.new()
	env.background_mode = Environment.BG_COLOR
	env.background_color = Color(0.035, 0.065, 0.085)
	env.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	env.ambient_light_color = Color(0.48, 0.58, 0.62)
	env.ambient_light_energy = 0.72
	env.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	env.fog_enabled = true
	env.fog_light_color = Color(0.16, 0.23, 0.25)
	env.fog_density = 0.006
	environment.environment = env
	add_child(environment)

	var sun := DirectionalLight3D.new()
	sun.rotation_degrees = Vector3(-48.0, -32.0, 0.0)
	sun.light_color = Color(1.0, 0.84, 0.65)
	sun.light_energy = 1.15
	sun.shadow_enabled = true
	add_child(sun)

	_create_ground()
	_create_path()
	_create_cabin()
	_create_trees()
	_create_rocks()
	_create_keeper()
	_create_moonleaf(Vector3(-8.0, 0.0, -13.0))
	_create_moonleaf(Vector3(-5.0, 0.0, -19.0))
	_create_moonleaf(Vector3(0.5, 0.0, -23.0))
	_create_moonleaf(Vector3(5.8, 0.0, -18.0))
	_create_moonleaf(Vector3(9.0, 0.0, -11.5))
	_create_chest(Vector3(10.0, 0.0, -11.0))
	_create_wisp(Vector3(10.0, 0.0, -2.5))
	_create_wisp(Vector3(14.0, 0.0, -17.0))
	_create_ruins()


func _create_ground() -> void:
	var ground_body := StaticBody3D.new()
	ground_body.name = "ForestFloor"
	add_child(ground_body)

	var ground_mesh := PlaneMesh.new()
	ground_mesh.size = Vector2(112.0, 112.0)
	_make_mesh(ground_body, ground_mesh, _mat(Color(0.105, 0.19, 0.13)), Vector3(0.0, -0.12, 0.0))

	var floor_shape := CollisionShape3D.new()
	var floor_box := BoxShape3D.new()
	floor_box.size = Vector3(112.0, 0.25, 112.0)
	floor_shape.shape = floor_box
	floor_shape.position.y = -0.13
	ground_body.add_child(floor_shape)


func _create_path() -> void:
	var path_mat := _mat(Color(0.28, 0.27, 0.22))
	for i in range(11):
		var stone := BoxMesh.new()
		stone.size = Vector3(3.0 + rng.randf_range(-0.35, 0.35), 0.12, 2.1)
		var x := rng.randf_range(-0.25, 0.25)
		var z := 12.0 - float(i) * 2.5
		_make_mesh(self, stone, path_mat, Vector3(x, 0.015, z), Vector3(0.0, rng.randf_range(-0.12, 0.12), 0.0))
	for i in range(9):
		var stepping := BoxMesh.new()
		stepping.size = Vector3(1.15, 0.10, 1.0)
		_make_mesh(self, stepping, _mat(Color(0.36, 0.34, 0.27)), Vector3(rng.randf_range(-1.2, 1.2), 0.02, -15.0 - i * 1.8))


func _create_cabin() -> void:
	var cabin := Node3D.new()
	cabin.name = "KeeperCabin"
	cabin.position = Vector3(5.5, 0.0, -13.0)
	add_child(cabin)

	_make_mesh(cabin, _box(Vector3(7.2, 2.9, 6.0)), _mat(Color(0.30, 0.17, 0.10)), Vector3(0.0, 1.45, 0.0))
	_make_mesh(cabin, _box(Vector3(1.4, 2.2, 0.18)), _mat(Color(0.12, 0.075, 0.045)), Vector3(0.0, 1.1, 3.08))
	_make_mesh(cabin, _box(Vector3(2.2, 0.22, 0.25)), _mat(Color(0.72, 0.48, 0.19)), Vector3(0.0, 2.25, 3.22))
	_make_mesh(cabin, _box(Vector3(4.3, 0.34, 7.2)), _mat(Color(0.19, 0.09, 0.075)), Vector3(-1.75, 3.2, 0.0), Vector3(0.0, 0.0, -0.46))
	_make_mesh(cabin, _box(Vector3(4.3, 0.34, 7.2)), _mat(Color(0.23, 0.11, 0.075)), Vector3(1.75, 3.2, 0.0), Vector3(0.0, 0.0, 0.46))
	_make_mesh(cabin, _box(Vector3(0.15, 1.0, 0.08)), _mat(Color(0.85, 0.64, 0.28), true), Vector3(-2.0, 1.65, 3.12))
	_make_mesh(cabin, _box(Vector3(0.15, 1.0, 0.08)), _mat(Color(0.85, 0.64, 0.28), true), Vector3(2.0, 1.65, 3.12))

	var lantern := MeshInstance3D.new()
	var lantern_mesh := SphereMesh.new()
	lantern_mesh.radius = 0.16
	lantern_mesh.height = 0.32
	lantern.mesh = lantern_mesh
	lantern.position = Vector3(0.0, 2.7, 3.0)
	lantern.material_override = _mat(Color(1.0, 0.55, 0.18), true)
	cabin.add_child(lantern)

	var fire_light := OmniLight3D.new()
	fire_light.position = Vector3(-3.5, 1.0, 4.1)
	fire_light.light_color = Color(1.0, 0.43, 0.16)
	fire_light.light_energy = 1.1
	fire_light.omni_range = 8.0
	add_child(fire_light)

	# A low stone ring and warm campfire beside the keeper's home.
	for i in range(8):
		var angle := TAU * float(i) / 8.0
		var rock := SphereMesh.new()
		rock.radius = 0.38
		rock.height = 0.48
		var p := Vector3(-3.5 + cos(angle) * 1.0, 0.22, -8.8 + sin(angle) * 1.0)
		_make_mesh(self, rock, _mat(Color(0.28, 0.30, 0.28)), p)
	var flame := SphereMesh.new()
	flame.radius = 0.30
	flame.height = 0.72
	_make_mesh(self, flame, _mat(Color(1.0, 0.31, 0.06), true), Vector3(-3.5, 0.43, -8.8))


func _create_trees() -> void:
	for i in range(38):
		var angle := rng.randf_range(0.0, TAU)
		var distance := rng.randf_range(21.0, 48.0)
		var p := Vector3(cos(angle) * distance, 0.0, sin(angle) * distance)
		if Vector2(p.x, p.z).distance_to(Vector2(0.0, 0.0)) < 18.0:
			continue
		_create_tree(p, rng.randf_range(0.85, 1.25))


func _create_tree(p: Vector3, scale: float) -> void:
	var tree := Node3D.new()
	tree.position = p
	add_child(tree)

	var trunk := CylinderMesh.new()
	trunk.top_radius = 0.22 * scale
	trunk.bottom_radius = 0.42 * scale
	trunk.height = 3.0 * scale
	_make_mesh(tree, trunk, _mat(Color(0.22, 0.12, 0.07)), Vector3(0.0, 1.5 * scale, 0.0))

	var foliage_mat := _mat(Color(0.08 + rng.randf() * 0.04, 0.25 + rng.randf() * 0.10, 0.13))
	var crown := SphereMesh.new()
	crown.radius = 1.75 * scale
	crown.height = 3.1 * scale
	_make_mesh(tree, crown, foliage_mat, Vector3(0.0, 3.55 * scale, 0.0))
	var crown_side := SphereMesh.new()
	crown_side.radius = 1.1 * scale
	crown_side.height = 2.0 * scale
	_make_mesh(tree, crown_side, foliage_mat, Vector3(0.9 * scale, 3.0 * scale, 0.15 * scale))


func _create_rocks() -> void:
	for i in range(32):
		var angle := rng.randf_range(0.0, TAU)
		var distance := rng.randf_range(12.0, 42.0)
		var p := Vector3(cos(angle) * distance, 0.0, sin(angle) * distance)
		if absf(p.x) < 8.0 and p.z < 3.0 and p.z > -22.0:
			continue
		var mesh := SphereMesh.new()
		mesh.radius = rng.randf_range(0.25, 0.65)
		mesh.height = rng.randf_range(0.35, 0.85)
		_make_mesh(self, mesh, _mat(Color(0.21, 0.25, 0.23)), p + Vector3(0.0, 0.18, 0.0), Vector3(rng.randf(), rng.randf(), rng.randf()))


func _create_keeper() -> void:
	var npc := Node3D.new()
	npc.name = "ForestKeeper"
	npc.position = Vector3(-2.3, 0.0, -5.0)
	add_child(npc)

	var cloak := CapsuleMesh.new()
	cloak.radius = 0.48
	cloak.height = 1.85
	_make_mesh(npc, cloak, _mat(Color(0.47, 0.30, 0.15)), Vector3(0.0, 0.95, 0.0))
	var head := SphereMesh.new()
	head.radius = 0.31
	head.height = 0.62
	_make_mesh(npc, head, _mat(Color(0.76, 0.57, 0.39)), Vector3(0.0, 2.02, 0.0))
	var hood := SphereMesh.new()
	hood.radius = 0.38
	hood.height = 0.34
	_make_mesh(npc, hood, _mat(Color(0.20, 0.28, 0.20)), Vector3(0.0, 2.25, 0.0))
	var staff := CylinderMesh.new()
	staff.top_radius = 0.045
	staff.bottom_radius = 0.07
	staff.height = 2.1
	_make_mesh(npc, staff, _mat(Color(0.31, 0.18, 0.08)), Vector3(0.67, 1.05, 0.0), Vector3(0.0, 0.0, -0.08))
	var gem := SphereMesh.new()
	gem.radius = 0.14
	gem.height = 0.28
	_make_mesh(npc, gem, _mat(Color(0.46, 0.86, 0.52), true), Vector3(0.67, 2.1, 0.0))

	var marker := Label3D.new()
	marker.text = "FOREST KEEPER"
	marker.font_size = 42
	marker.pixel_size = 0.005
	marker.position = Vector3(0.0, 2.9, 0.0)
	marker.billboard = BaseMaterial3D.BILLBOARD_ENABLED
	marker.modulate = Color(1.0, 0.88, 0.56)
	npc.add_child(marker)

	interactables.append({"kind": "keeper", "name": "Forest Keeper", "node": npc})


func _create_moonleaf(p: Vector3) -> void:
	var herb := Node3D.new()
	herb.position = p
	add_child(herb)

	var core := SphereMesh.new()
	core.radius = 0.25
	core.height = 0.50
	_make_mesh(herb, core, _mat(Color(0.25, 0.95, 0.52), true), Vector3(0.0, 0.35, 0.0))
	for i in range(3):
		var leaf := SphereMesh.new()
		leaf.radius = 0.18
		leaf.height = 0.42
		var angle := TAU * float(i) / 3.0
		_make_mesh(herb, leaf, _mat(Color(0.12, 0.55, 0.29)), Vector3(cos(angle) * 0.22, 0.38, sin(angle) * 0.22), Vector3(0.0, 0.0, -0.5 + float(i) * 0.35))

	var glow := OmniLight3D.new()
	glow.position.y = 0.55
	glow.light_color = Color(0.18, 1.0, 0.48)
	glow.light_energy = 0.42
	glow.omni_range = 2.2
	herb.add_child(glow)
	interactables.append({"kind": "moonleaf", "name": "Moonleaf herb", "node": herb})


func _create_chest(p: Vector3) -> void:
	var chest := Node3D.new()
	chest.position = p
	add_child(chest)
	_make_mesh(chest, _box(Vector3(1.35, 0.78, 0.92)), _mat(Color(0.29, 0.13, 0.055)), Vector3(0.0, 0.45, 0.0))
	_make_mesh(chest, _box(Vector3(1.48, 0.16, 1.0)), _mat(Color(0.69, 0.43, 0.12)), Vector3(0.0, 0.88, 0.0))
	_make_mesh(chest, _box(Vector3(0.17, 0.92, 1.04)), _mat(Color(0.75, 0.58, 0.22)), Vector3(0.0, 0.48, 0.0))
	_make_mesh(chest, _box(Vector3(0.30, 0.27, 0.12)), _mat(Color(0.91, 0.75, 0.31), true), Vector3(0.0, 0.49, 0.51))
	interactables.append({"kind": "chest", "name": "Old treasure chest", "node": chest})


func _create_wisp(p: Vector3) -> void:
	var wisp := Node3D.new()
	wisp.position = p + Vector3(0.0, 1.15, 0.0)
	add_child(wisp)

	var orb := SphereMesh.new()
	orb.radius = 0.55
	orb.height = 1.1
	_make_mesh(wisp, orb, _mat(Color(0.18, 0.78, 1.0), true), Vector3.ZERO)
	var inner := SphereMesh.new()
	inner.radius = 0.22
	inner.height = 0.44
	_make_mesh(wisp, inner, _mat(Color(0.85, 0.98, 1.0), true), Vector3(0.0, 0.0, -0.38))
	var ring := TorusMesh.new()
	ring.inner_radius = 0.66
	ring.outer_radius = 0.73
	_make_mesh(wisp, ring, _mat(Color(0.16, 0.65, 0.92), true), Vector3.ZERO, Vector3(0.9, 0.0, 0.0))
	var glow := OmniLight3D.new()
	glow.light_color = Color(0.17, 0.68, 1.0)
	glow.light_energy = 0.75
	glow.omni_range = 4.0
	wisp.add_child(glow)
	enemies.append({"node": wisp, "hp": 3, "cooldown": 0.8, "phase": rng.randf_range(0.0, TAU)})


func _create_ruins() -> void:
	var ruins_center := Vector3(25.0, 0.0, -28.0)
	var stone_mat := _mat(Color(0.31, 0.34, 0.32))
	for i in range(4):
		var pillar := BoxMesh.new()
		pillar.size = Vector3(0.85, rng.randf_range(3.0, 4.1), 0.85)
		var x := -4.0 if i < 2 else 4.0
		var z := -3.0 if i % 2 == 0 else 3.0
		_make_mesh(self, pillar, stone_mat, ruins_center + Vector3(x, pillar.size.y * 0.5, z))
	var lintel := BoxMesh.new()
	lintel.size = Vector3(9.0, 0.8, 1.0)
	_make_mesh(self, lintel, stone_mat, ruins_center + Vector3(0.0, 3.7, 0.0))
	var rune := SphereMesh.new()
	rune.radius = 0.38
	rune.height = 0.76
	_make_mesh(self, rune, _mat(Color(0.34, 0.76, 0.96), true), ruins_center + Vector3(0.0, 1.5, 0.0))


func _spawn_player() -> void:
	player = CharacterBody3D.new()
	player.name = "Wanderer"
	player.position = Vector3(0.0, 0.96, 13.0)
	add_child(player)

	var collision := CollisionShape3D.new()
	var capsule_shape := CapsuleShape3D.new()
	capsule_shape.radius = 0.38
	capsule_shape.height = 1.9
	collision.shape = capsule_shape
	player.add_child(collision)

	var body := CapsuleMesh.new()
	body.radius = 0.38
	body.height = 1.85
	_make_mesh(player, body, _mat(Color(0.14, 0.28, 0.54)), Vector3(0.0, 0.0, 0.0))
	var head := SphereMesh.new()
	head.radius = 0.28
	head.height = 0.56
	_make_mesh(player, head, _mat(Color(0.78, 0.59, 0.43)), Vector3(0.0, 0.94, 0.0))
	var hair := SphereMesh.new()
	hair.radius = 0.29
	hair.height = 0.22
	_make_mesh(player, hair, _mat(Color(0.16, 0.10, 0.07)), Vector3(0.0, 1.15, 0.02))
	var pack := BoxMesh.new()
	pack.size = Vector3(0.48, 0.60, 0.26)
	_make_mesh(player, pack, _mat(Color(0.42, 0.22, 0.09)), Vector3(0.0, 0.02, 0.38))
	var blade := BoxMesh.new()
	blade.size = Vector3(0.09, 0.78, 0.13)
	_make_mesh(player, blade, _mat(Color(0.72, 0.78, 0.81)), Vector3(0.52, 0.02, -0.05), Vector3(0.0, 0.0, -0.38))

	camera_pivot = Node3D.new()
	camera_pivot.name = "CameraPivot"
	camera_pivot.position = Vector3(0.0, 1.2, 0.0)
	player.add_child(camera_pivot)

	camera = Camera3D.new()
	camera.position = Vector3(0.0, 4.5, 8.2)
	camera.rotation_degrees = Vector3(-23.0, 0.0, 0.0)
	camera.fov = 66.0
	camera.far = 115.0
	camera_pivot.add_child(camera)
	camera.make_current()


func _physics_process(delta: float) -> void:
	if player == null or game_over:
		return

	var horizontal := float(Input.is_action_pressed("move_right")) - float(Input.is_action_pressed("move_left"))
	var vertical := float(Input.is_action_pressed("move_forward")) - float(Input.is_action_pressed("move_back"))
	horizontal += float(touch_flags["right"]) - float(touch_flags["left"])
	vertical += float(touch_flags["up"]) - float(touch_flags["down"])
	horizontal = clampf(horizontal, -1.0, 1.0)
	vertical = clampf(vertical, -1.0, 1.0)

	var forward := -camera_pivot.global_transform.basis.z
	forward.y = 0.0
	forward = forward.normalized()
	var right := camera_pivot.global_transform.basis.x
	right.y = 0.0
	right = right.normalized()
	var direction := (right * horizontal + forward * vertical).normalized()

	if direction.length() > 0.01:
		player.velocity.x = direction.x * WALK_SPEED
		player.velocity.z = direction.z * WALK_SPEED
		var target_yaw := atan2(-direction.x, -direction.z)
		player.rotation.y = lerp_angle(player.rotation.y, target_yaw, delta * 10.0)
	else:
		player.velocity.x = move_toward(player.velocity.x, 0.0, WALK_SPEED * 7.0 * delta)
		player.velocity.z = move_toward(player.velocity.z, 0.0, WALK_SPEED * 7.0 * delta)

	if not player.is_on_floor():
		player.velocity.y -= GRAVITY * delta
	elif Input.is_action_just_pressed("jump"):
		player.velocity.y = JUMP_SPEED

	player.move_and_slide()
	player.position.x = clampf(player.position.x, -50.0, 50.0)
	player.position.z = clampf(player.position.z, -50.0, 50.0)


func _process(delta: float) -> void:
	elapsed += delta
	attack_cooldown = maxf(0.0, attack_cooldown - delta)
	message_time = maxf(0.0, message_time - delta)
	if message_time <= 0.0 and message_label != null:
		message_label.text = "Explore the grove. The keeper may know what happened."
	_update_enemies(delta)
	_refresh_hud()


func _update_enemies(delta: float) -> void:
	if player == null or game_over:
		return
	for i in range(enemies.size()):
		var enemy: Dictionary = enemies[i]
		var node: Node3D = enemy["node"]
		if not is_instance_valid(node):
			continue
		enemy["cooldown"] = maxf(0.0, float(enemy["cooldown"]) - delta)
		var to_player := player.global_position - node.global_position
		var flat := Vector3(to_player.x, 0.0, to_player.z)
		var distance := flat.length()
		if distance < 13.0 and distance > 1.65:
			node.global_position += flat.normalized() * 2.15 * delta
		node.position.y = 1.15 + sin(elapsed * 2.7 + float(enemy["phase"])) * 0.17
		node.rotation.y += delta * 0.7
		if distance < 2.05 and float(enemy["cooldown"]) <= 0.0:
			health = maxi(0, health - 9)
			enemy["cooldown"] = 1.45
			_show_message("A forest wisp struck you. Find space and fight back.")
			if health <= 0:
				_show_game_over()
		enemies[i] = enemy


func _input(event: InputEvent) -> void:
	if event is InputEventScreenDrag:
		var screen_height := get_viewport().get_visible_rect().size.y
		if event.position.y < screen_height * 0.70:
			camera_pivot.rotation.y -= event.relative.x * 0.005
			camera.rotation.x = clampf(camera.rotation.x - event.relative.y * 0.0025, -0.72, -0.12)
	elif event is InputEventMouseButton and event.button_index == MOUSE_BUTTON_LEFT:
		mouse_dragging = event.pressed and event.position.y < get_viewport().get_visible_rect().size.y * 0.70
	elif event is InputEventMouseMotion and mouse_dragging:
		camera_pivot.rotation.y -= event.relative.x * 0.006
		camera.rotation.x = clampf(camera.rotation.x - event.relative.y * 0.003, -0.72, -0.12)


func _build_hud() -> void:
	var layer := CanvasLayer.new()
	layer.layer = 5
	add_child(layer)

	var root := Control.new()
	root.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	root.mouse_filter = Control.MOUSE_FILTER_PASS
	layer.add_child(root)

	var status_panel := _make_panel(root, Vector2(18.0, 18.0), Vector2(470.0, 116.0))
	var status_box := VBoxContainer.new()
	status_box.add_theme_constant_override("separation", 5)
	status_panel.add_child(status_box)

	status_label = _make_label("ASHEN GROVE     LV 1     GOLD 0", 19, Color(1.0, 0.88, 0.62))
	status_box.add_child(status_label)
	hp_bar = ProgressBar.new()
	hp_bar.min_value = 0
	hp_bar.max_value = MAX_HEALTH
	hp_bar.value = health
	hp_bar.show_percentage = false
	hp_bar.custom_minimum_size = Vector2(420.0, 16.0)
	hp_bar.add_theme_stylebox_override("background", _bar_style(Color(0.10, 0.12, 0.13)))
	hp_bar.add_theme_stylebox_override("fill", _bar_style(Color(0.66, 0.20, 0.17)))
	status_box.add_child(hp_bar)

	xp_bar = ProgressBar.new()
	xp_bar.min_value = 0
	xp_bar.max_value = 100
	xp_bar.value = experience
	xp_bar.show_percentage = false
	xp_bar.custom_minimum_size = Vector2(420.0, 10.0)
	xp_bar.add_theme_stylebox_override("background", _bar_style(Color(0.10, 0.12, 0.13)))
	xp_bar.add_theme_stylebox_override("fill", _bar_style(Color(0.25, 0.59, 0.82)))
	status_box.add_child(xp_bar)

	quest_label = _make_label("QUEST  •  Find the Forest Keeper", 20, Color(0.95, 0.91, 0.77))
	quest_label.position = Vector2(22.0, 146.0)
	quest_label.size = Vector2(590.0, 44.0)
	root.add_child(quest_label)

	message_label = _make_label("", 18, Color(1.0, 0.95, 0.82))
	message_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	message_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	message_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	message_label.anchor_left = 0.28
	message_label.anchor_right = 0.72
	message_label.anchor_top = 1.0
	message_label.anchor_bottom = 1.0
	message_label.offset_left = 0.0
	message_label.offset_right = 0.0
	message_label.offset_top = -145.0
	message_label.offset_bottom = -78.0
	root.add_child(message_label)

	_make_touch_button(root, "▲", Vector2(0.0, 1.0), Vector2(91.0, -238.0), Vector2(72.0, 66.0), "up")
	_make_touch_button(root, "◀", Vector2(0.0, 1.0), Vector2(14.0, -164.0), Vector2(72.0, 66.0), "left")
	_make_touch_button(root, "▼", Vector2(0.0, 1.0), Vector2(91.0, -164.0), Vector2(72.0, 66.0), "down")
	_make_touch_button(root, "▶", Vector2(0.0, 1.0), Vector2(168.0, -164.0), Vector2(72.0, 66.0), "right")

	_make_action_button(root, "ATTACK", Vector2(1.0, 1.0), Vector2(-154.0, -238.0), Vector2(134.0, 66.0), _on_attack)
	_make_action_button(root, "INTERACT", Vector2(1.0, 1.0), Vector2(-154.0, -164.0), Vector2(134.0, 66.0), _on_interact)
	_make_action_button(root, "JUMP", Vector2(1.0, 1.0), Vector2(-298.0, -164.0), Vector2(128.0, 66.0), _on_jump)
	_make_action_button(root, "POTION", Vector2(1.0, 1.0), Vector2(-298.0, -238.0), Vector2(128.0, 66.0), _use_potion)
	_make_action_button(root, "BAG", Vector2(1.0, 0.0), Vector2(-126.0, 18.0), Vector2(108.0, 54.0), _toggle_bag)

	bag_panel = _make_panel(root, Vector2(900.0, 86.0), Vector2(350.0, 212.0))
	bag_panel.visible = false
	bag_label = _make_label("", 18, Color(0.94, 0.91, 0.82))
	bag_label.position = Vector2(18.0, 16.0)
	bag_label.size = Vector2(310.0, 180.0)
	bag_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	bag_panel.add_child(bag_label)


func _make_touch_button(parent: Control, text_value: String, anchor: Vector2, offset: Vector2, button_size: Vector2, direction: String) -> void:
	var button := _make_button(parent, text_value, anchor, offset, button_size)
	button.button_down.connect(_set_touch_dir.bind(direction, true))
	button.button_up.connect(_set_touch_dir.bind(direction, false))


func _make_action_button(parent: Control, text_value: String, anchor: Vector2, offset: Vector2, button_size: Vector2, callback: Callable) -> void:
	var button := _make_button(parent, text_value, anchor, offset, button_size)
	button.pressed.connect(callback)


func _make_button(parent: Control, text_value: String, anchor: Vector2, offset: Vector2, button_size: Vector2) -> Button:
	var button := Button.new()
	button.text = text_value
	button.focus_mode = Control.FOCUS_NONE
	button.anchor_left = anchor.x
	button.anchor_right = anchor.x
	button.anchor_top = anchor.y
	button.anchor_bottom = anchor.y
	button.offset_left = offset.x
	button.offset_top = offset.y
	button.offset_right = offset.x + button_size.x
	button.offset_bottom = offset.y + button_size.y
	button.add_theme_font_size_override("font_size", 18)
	button.add_theme_color_override("font_color", Color(1.0, 0.94, 0.80))
	button.add_theme_stylebox_override("normal", _button_style(Color(0.055, 0.095, 0.105, 0.91)))
	button.add_theme_stylebox_override("hover", _button_style(Color(0.12, 0.17, 0.16, 0.96)))
	button.add_theme_stylebox_override("pressed", _button_style(Color(0.28, 0.20, 0.11, 0.98)))
	parent.add_child(button)
	return button


func _make_panel(parent: Control, position_value: Vector2, size_value: Vector2) -> PanelContainer:
	var panel := PanelContainer.new()
	panel.position = position_value
	panel.size = size_value
	panel.add_theme_stylebox_override("panel", _panel_style())
	parent.add_child(panel)
	return panel


func _make_label(text_value: String, font_size: int, color: Color) -> Label:
	var label := Label.new()
	label.text = text_value
	label.add_theme_font_size_override("font_size", font_size)
	label.add_theme_color_override("font_color", color)
	return label


func _panel_style() -> StyleBoxFlat:
	var style := StyleBoxFlat.new()
	style.bg_color = Color(0.035, 0.065, 0.068, 0.84)
	style.border_color = Color(0.53, 0.42, 0.25, 0.95)
	style.set_border_width_all(2)
	style.set_corner_radius_all(12)
	style.content_margin_left = 16.0
	style.content_margin_right = 16.0
	style.content_margin_top = 12.0
	style.content_margin_bottom = 12.0
	return style


func _button_style(color_value: Color) -> StyleBoxFlat:
	var style := StyleBoxFlat.new()
	style.bg_color = color_value
	style.border_color = Color(0.66, 0.53, 0.31, 0.9)
	style.set_border_width_all(2)
	style.set_corner_radius_all(12)
	style.content_margin_left = 8.0
	style.content_margin_right = 8.0
	style.content_margin_top = 5.0
	style.content_margin_bottom = 5.0
	return style


func _bar_style(color_value: Color) -> StyleBoxFlat:
	var style := StyleBoxFlat.new()
	style.bg_color = color_value
	style.set_corner_radius_all(5)
	return style


func _set_touch_dir(direction: String, pressed: bool) -> void:
	touch_flags[direction] = pressed


func _on_jump() -> void:
	if player != null and player.is_on_floor() and not game_over:
		player.velocity.y = JUMP_SPEED


func _on_interact() -> void:
	if game_over:
		return
	var target := _nearest_interactable(3.8)
	if target.is_empty():
		_show_message("Nothing nearby. Walk closer to a person or object.")
		return

	match String(target["kind"]):
		"keeper":
			if quest_state == 0:
				quest_state = 1
				_show_message("Keeper: The Moonleaf has withered. Find three glowing herbs in the grove and bring them back.")
			elif quest_state == 1 and moonleaf >= 3:
				quest_state = 2
				moonleaf -= 3
				gold += 50
				_add_experience(100)
				_show_message("Quest complete! The keeper rewards you with 50 gold and 100 XP.")
			elif quest_state == 1:
				_show_message("Keeper: I still need three Moonleaf herbs. You have %d of 3." % moonleaf)
			else:
				_show_message("Keeper: The grove is healing. The old ruins to the east may hold another secret.")
		"moonleaf":
			moonleaf += 1
			_remove_interactable(target)
			_show_message("Moonleaf gathered. Herb pouch: %d/3." % moonleaf)
		"chest":
			gold += 12
			potions += 1
			_remove_interactable(target)
			_show_message("Chest opened: +12 gold and one healing potion.")
		_:
			_show_message("There is nothing useful to do here.")
	_refresh_hud()


func _nearest_interactable(max_distance: float) -> Dictionary:
	var best: Dictionary = {}
	var best_distance := max_distance
	for item in interactables:
		var node: Node3D = item["node"]
		if not is_instance_valid(node):
			continue
		var distance := Vector2(player.global_position.x, player.global_position.z).distance_to(Vector2(node.global_position.x, node.global_position.z))
		if distance < best_distance:
			best_distance = distance
			best = item
	return best


func _remove_interactable(item: Dictionary) -> void:
	interactables.erase(item)
	var node: Node3D = item["node"]
	if is_instance_valid(node):
		node.queue_free()


func _on_attack() -> void:
	if game_over or attack_cooldown > 0.0:
		return
	attack_cooldown = 0.48
	var best_index := -1
	var best_distance := 3.4
	for i in range(enemies.size()):
		var node: Node3D = enemies[i]["node"]
		if not is_instance_valid(node):
			continue
		var d := Vector2(player.global_position.x, player.global_position.z).distance_to(Vector2(node.global_position.x, node.global_position.z))
		if d < best_distance:
			best_distance = d
			best_index = i
	if best_index < 0:
		_show_message("Your blade cuts through the mist. No wisp is close enough.")
		return

	enemies[best_index]["hp"] = int(enemies[best_index]["hp"]) - 1
	var remaining := int(enemies[best_index]["hp"])
	if remaining <= 0:
		var defeated: Node3D = enemies[best_index]["node"]
		defeated.queue_free()
		enemies.remove_at(best_index)
		gold += 8
		_add_experience(25)
		_show_message("The wisp fades into the trees. +8 gold, +25 XP.")
	else:
		_show_message("A clean strike! The wisp has %d vitality left." % remaining)
	_refresh_hud()


func _use_potion() -> void:
	if game_over:
		return
	if potions <= 0:
		_show_message("Your pouch has no healing potions.")
		return
	if health >= MAX_HEALTH:
		_show_message("You are already at full health.")
		return
	potions -= 1
	health = mini(MAX_HEALTH, health + 38)
	_show_message("Healing potion used. Health restored.")
	_refresh_hud()


func _add_experience(amount: int) -> void:
	experience += amount
	var threshold := 100 + (player_level - 1) * 60
	while experience >= threshold:
		experience -= threshold
		player_level += 1
		health = mini(MAX_HEALTH, health + 20)
		_show_message("Level up! You are now level %d." % player_level)
		threshold = 100 + (player_level - 1) * 60


func _toggle_bag() -> void:
	bag_open = not bag_open
	bag_panel.visible = bag_open
	_refresh_hud()


func _refresh_hud() -> void:
	if status_label == null:
		return
	status_label.text = "ASHEN GROVE     LV %d     GOLD %d" % [player_level, gold]
	hp_bar.max_value = MAX_HEALTH
	hp_bar.value = health
	xp_bar.max_value = 100 + (player_level - 1) * 60
	xp_bar.value = experience
	match quest_state:
		0:
			quest_label.text = "QUEST  •  Find the Forest Keeper and speak with him"
		1:
			quest_label.text = "QUEST  •  Gather Moonleaf     %d / 3" % moonleaf
		2:
			quest_label.text = "QUEST COMPLETE  •  Explore the old ruins to the east"
	if bag_label != null:
		bag_label.text = "TRAVELER'S PACK\n\nMoonleaf: %d\nGold: %d\nHealing potions: %d\n\nLevel: %d\nExperience: %d" % [moonleaf, gold, potions, player_level, experience]


func _show_message(text_value: String) -> void:
	if message_label != null:
		message_label.text = text_value
	message_time = 5.5


func _show_game_over() -> void:
	if game_over:
		return
	game_over = true
	for key in touch_flags.keys():
		touch_flags[key] = false
	overlay = Control.new()
	overlay.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	overlay.mouse_filter = Control.MOUSE_FILTER_STOP
	var shade := ColorRect.new()
	shade.color = Color(0.015, 0.025, 0.03, 0.84)
	shade.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	overlay.add_child(shade)
	var title := _make_label("THE GROVE FALLS SILENT", 34, Color(1.0, 0.82, 0.59))
	title.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	title.anchor_left = 0.2
	title.anchor_right = 0.8
	title.anchor_top = 0.36
	title.anchor_bottom = 0.48
	overlay.add_child(title)
	var retry := Button.new()
	retry.text = "RETURN TO THE GROVE"
	retry.anchor_left = 0.38
	retry.anchor_right = 0.62
	retry.anchor_top = 0.53
	retry.anchor_bottom = 0.53
	retry.offset_top = 0.0
	retry.offset_bottom = 68.0
	retry.add_theme_font_size_override("font_size", 21)
	retry.add_theme_stylebox_override("normal", _button_style(Color(0.16, 0.21, 0.16)))
	retry.pressed.connect(func(): get_tree().reload_current_scene())
	overlay.add_child(retry)
	get_child(get_child_count() - 1).add_child(overlay)


func _box(size_value: Vector3) -> BoxMesh:
	var mesh := BoxMesh.new()
	mesh.size = size_value
	return mesh


func _mat(color_value: Color, emissive: bool = false) -> StandardMaterial3D:
	var material := StandardMaterial3D.new()
	material.albedo_color = color_value
	material.roughness = 0.88
	if emissive:
		material.emission_enabled = true
		material.emission = color_value
		material.emission_energy_multiplier = 1.45
	return material


func _make_mesh(parent: Node3D, mesh: Mesh, material: Material, position_value: Vector3, rotation_value: Vector3 = Vector3.ZERO) -> MeshInstance3D:
	var instance := MeshInstance3D.new()
	instance.mesh = mesh
	instance.material_override = material
	instance.position = position_value
	instance.rotation = rotation_value
	parent.add_child(instance)
	return instance
