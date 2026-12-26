#include "AdventureCharacter.h"
#include "AdventureObject.h"
#include "AdventurePlayerController.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"

AAdventureCharacter::AAdventureCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(42.f, 92.f);
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 520.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 470.f;
    GetCharacterMovement()->JumpZVelocity = 590.f;
    GetCharacterMovement()->AirControl = 0.25f;

    CharacterVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CharacterVisual"));
    CharacterVisual->SetupAttachment(GetCapsuleComponent());
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Body(TEXT("/Engine/BasicShapes/Capsule.Capsule"));
    if (Body.Succeeded()) CharacterVisual->SetStaticMesh(Body.Object);
    CharacterVisual->SetRelativeLocation(FVector(0.f, 0.f, -4.f));
    CharacterVisual->SetRelativeScale3D(FVector(0.78f, 0.78f, 0.92f));
    CharacterVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    if (UMaterialInterface* BaseMaterial = CharacterVisual->GetMaterial(0))
    {
        if (UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(BaseMaterial, this))
        {
            Material->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.13f, 0.28f, 0.55f));
            Material->SetVectorParameterValue(TEXT("BaseColor"), FLinearColor(0.13f, 0.28f, 0.55f));
            CharacterVisual->SetMaterial(0, Material);
        }
    }

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 520.f;
    CameraBoom->SetRelativeLocation(FVector(0.f, 0.f, 95.f));
    CameraBoom->SetRelativeRotation(FRotator(-14.f, 0.f, 0.f));
    CameraBoom->bUsePawnControlRotation = true;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AAdventureCharacter::BeginPlay()
{
    Super::BeginPlay();
    CurrentNotice = TEXT("Find the Forest Keeper. Your first quest awaits.");
}

void AAdventureCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Controller && !FMath::IsNearlyZero(TouchForwardAxis))
        MoveForward(TouchForwardAxis);
    if (Controller && !FMath::IsNearlyZero(TouchRightAxis))
        MoveRight(TouchRightAxis);
}

void AAdventureCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AAdventureCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AAdventureCharacter::MoveRight);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AAdventureCharacter::Interact);
    PlayerInputComponent->BindAction(TEXT("Attack"), IE_Pressed, this, &AAdventureCharacter::Attack);
}

void AAdventureCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
        AddMovementInput(FRotationMatrix(FRotator(0.f, Controller->GetControlRotation().Yaw, 0.f)).GetUnitAxis(EAxis::X), Value);
}

void AAdventureCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
        AddMovementInput(FRotationMatrix(FRotator(0.f, Controller->GetControlRotation().Yaw, 0.f)).GetUnitAxis(EAxis::Y), Value);
}

void AAdventureCharacter::SetTouchMovement(float Forward, float Right)
{
    TouchForwardAxis = FMath::Clamp(Forward, -1.f, 1.f);
    TouchRightAxis = FMath::Clamp(Right, -1.f, 1.f);
}

AAdventureObject* AAdventureCharacter::FindNearestObject(float MaxDistance, bool bEnemiesOnly) const
{
    AAdventureObject* Best = nullptr;
    float BestDistance = MaxDistance;
    for (TActorIterator<AAdventureObject> It(GetWorld()); It; ++It)
    {
        AAdventureObject* Candidate = *It;
        if (!IsValid(Candidate) || Candidate->IsConsumed()) continue;
        if (bEnemiesOnly && Candidate->GetObjectType() != EAdventureObjectType::Enemy) continue;
        if (!bEnemiesOnly && Candidate->GetObjectType() == EAdventureObjectType::Decoration) continue;
        const float Distance = FVector::Dist(GetActorLocation(), Candidate->GetActorLocation());
        if (Distance < BestDistance)
        {
            BestDistance = Distance;
            Best = Candidate;
        }
    }
    return Best;
}

void AAdventureCharacter::Interact()
{
    AAdventureObject* Target = FindNearestObject(320.f);
    if (!Target) { SetNotice(TEXT("Nothing nearby to interact with.")); return; }

    switch (Target->GetObjectType())
    {
        case EAdventureObjectType::QuestGiver:
            if (!bQuestStarted)
            {
                bQuestStarted = true;
                SetNotice(TEXT("Keeper: Three Moonleaf herbs have vanished from the grove. Bring me three, and I will reward you."));
            }
            else if (!bQuestCompleted && MoonleafCount >= 3)
            {
                bQuestCompleted = true;
                MoonleafCount -= 3;
                Gold += 50; Experience += 100;
                if (Experience >= PlayerLevel * 100) { Experience -= PlayerLevel * 100; ++PlayerLevel; }
                SetNotice(TEXT("Quest complete! +50 gold, +100 XP. The keeper smiles: the grove can heal again."));
            }
            else if (bQuestCompleted)
                SetNotice(TEXT("Keeper: The old paths are safer now. There are more stories beyond the hills."));
            else
                SetNotice(FString::Printf(TEXT("Keeper: Bring me three Moonleaf herbs. You have %d/3."), MoonleafCount));
            break;
        case EAdventureObjectType::Moonleaf:
            ++MoonleafCount; Target->Consume();
            SetNotice(FString::Printf(TEXT("Moonleaf gathered (%d/3)."), MoonleafCount));
            break;
        case EAdventureObjectType::TreasureChest:
            Gold += 12; Target->Consume();
            SetNotice(TEXT("You opened the chest and found 12 gold."));
            break;
        case EAdventureObjectType::Enemy:
            SetNotice(TEXT("A forest wisp blocks your path. Press ATTACK to fight."));
            break;
        default:
            SetNotice(Target->GetLabel().IsEmpty() ? TEXT("An old object, worn by time.") : Target->GetLabel());
            break;
    }
}

void AAdventureCharacter::Attack()
{
    const float Now = GetWorld()->GetTimeSeconds();
    if (Now - LastAttackTime < 0.55f) return;
    LastAttackTime = Now;
    AAdventureObject* Enemy = FindNearestObject(260.f, true);
    if (!Enemy) { SetNotice(TEXT("Your blade cuts only air.")); return; }
    Enemy->Damage(1);
    if (Enemy->IsConsumed())
    {
        Gold += 8; Experience += 25;
        if (Experience >= PlayerLevel * 100) { Experience -= PlayerLevel * 100; ++PlayerLevel; }
        SetNotice(TEXT("The wisp dissolves. +8 gold, +25 XP."));
    }
    else SetNotice(FString::Printf(TEXT("You strike the wisp. %d vitality remains."), Enemy->GetHealth()));
}

void AAdventureCharacter::SetNotice(const FString& Text)
{
    CurrentNotice = Text;
    if (AAdventurePlayerController* PC = Cast<AAdventurePlayerController>(Controller))
        PC->SetNotice(Text);
}

FString AAdventureCharacter::GetStatusText() const
{
    return FString::Printf(TEXT("LEVEL %d   HP %d/100   XP %d   GOLD %d   MOONLEAF %d/3"),
        PlayerLevel, Health, Experience, Gold, MoonleafCount);
}