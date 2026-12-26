#include "RunnerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

ARunnerCharacter::ARunnerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(48.f, 96.f);
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->GravityScale = 2.1f;
    GetCharacterMovement()->AirControl = 0.15f;
    GetCharacterMovement()->MaxWalkSpeed = 0.f;

    USpringArmComponent* Arm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    Arm->SetupAttachment(RootComponent);
    Arm->TargetArmLength = 780.f;
    Arm->SetRelativeRotation(FRotator(-18.f, -90.f, 0.f));
    Arm->bDoCollisionTest = false;
    UCameraComponent* Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("RunnerCamera"));
    Camera->SetupAttachment(Arm);
    Camera->bUsePawnControlRotation = false;

    UStaticMeshComponent* Visual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RunnerVisual"));
    Visual->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Capsule.Capsule"));
    if (Sphere.Succeeded()) Visual->SetStaticMesh(Sphere.Object);
    Visual->SetRelativeLocation(FVector(0,0,-12));
    Visual->SetRelativeScale3D(FVector(0.72f,0.72f,0.95f));
    Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ARunnerCharacter::BeginPlay()
{
    Super::BeginPlay();
    TargetY = GetActorLocation().Y;
    for (int32 i=0; i<7; ++i) SpawnTrackSegment();
}

void ARunnerCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AddActorWorldOffset(FVector(ForwardSpeed * DeltaSeconds, 0, 0), true);
    FVector P = GetActorLocation();
    P.Y = FMath::FInterpTo(P.Y, TargetY, DeltaSeconds, LaneInterpSpeed);
    SetActorLocation(P, true);
    RunDistance += ForwardSpeed * DeltaSeconds;
    if (FMath::Fmod(RunDistance, 1100.f) < ForwardSpeed * DeltaSeconds) SpawnTrackSegment();
}

void ARunnerCharacter::SwipeLane(int32 Direction)
{
    CurrentLane = FMath::Clamp(CurrentLane + Direction, -1, 1);
    TargetY = CurrentLane * LaneWidth;
}

void ARunnerCharacter::TriggerJump()
{
    if (GetCharacterMovement()->IsMovingOnGround())
        LaunchCharacter(FVector(0,0,JumpVelocity), false, true);
}

void ARunnerCharacter::SpawnTrackSegment()
{
    if (!GetWorld()) return;
    const float X = GetActorLocation().X + 4200.f;
    for (int32 Lane=-1; Lane<=1; ++Lane)
    {
        AActor* Tile = GetWorld()->SpawnActor<AActor>();
        if (!Tile) continue;
        UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(Tile);
        Tile->SetRootComponent(Mesh); Mesh->RegisterComponent();
        static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
        if (Cube.Succeeded()) Mesh->SetStaticMesh(Cube.Object);
        Mesh->SetWorldScale3D(FVector(22.f,3.5f,0.35f));
        Mesh->SetWorldLocation(FVector(X, Lane*LaneWidth, -45.f));
        Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        Tile->SetLifeSpan(18.f);
    }
    for (int32 i=0; i<2; ++i) SpawnObstacle(X + FMath::FRandRange(700.f, 1900.f));
    if (FMath::FRand() > 0.25f) SpawnPickup(X + 2300.f, FMath::RandRange(-1,1)*LaneWidth);
}

void ARunnerCharacter::SpawnObstacle(float X)
{
    const int32 Lane = FMath::RandRange(-1,1);
    AActor* Obstacle = GetWorld()->SpawnActor<AActor>();
    if (!Obstacle) return;
    UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(Obstacle);
    Obstacle->SetRootComponent(Mesh); Mesh->RegisterComponent();
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) Mesh->SetStaticMesh(Cube.Object);
    Mesh->SetWorldScale3D(FVector(0.8f,1.15f,1.4f));
    Mesh->SetWorldLocation(FVector(X, Lane*LaneWidth, 90.f));
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    Obstacle->SetLifeSpan(18.f);
}

void ARunnerCharacter::SpawnPickup(float X, float Y)
{
    AActor* Pickup = GetWorld()->SpawnActor<AActor>();
    if (!Pickup) return;
    UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(Pickup);
    Pickup->SetRootComponent(Mesh); Mesh->RegisterComponent();
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (Sphere.Succeeded()) Mesh->SetStaticMesh(Sphere.Object);
    Mesh->SetWorldScale3D(FVector(0.55f));
    Mesh->SetWorldLocation(FVector(X,Y,115.f));
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Mesh->SetGenerateOverlapEvents(true);
    Pickup->SetLifeSpan(18.f);
}