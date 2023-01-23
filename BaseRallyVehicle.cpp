//
// Created by Kurtis Baker on 23/01/2023.
//

#include "BaseRallyVehicle.h"

void ABaseRallyVehicle::BeginPlay() {
    Super::BeginPlay();

    //get a reference to the chaos vehicle movement component
    ChaosVehicleMovement = Cast<UChaosVehicleMovementComponent>(GetVehicleMovement());

    //set a timer to check for skidding
    GetWorld()->GetTimerManager().SetTimer(SkidTimerHandle, this, &ABaseRallyVehicle::DetectSkid, 0.1f, true);
}

void ABaseRallyVehicle::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
}

void ABaseRallyVehicle::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) {
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Bind the functions to the input
    PlayerInputComponent->BindAxis("Accelerate", this, &ABaseRallyVehicle::Accelerate);
    PlayerInputComponent->BindAxis("Brake", this, &ABaseRallyVehicle::Brake);
    PlayerInputComponent->BindAxis("Clutch", this, &ABaseRallyVehicle::Clutch);
    PlayerInputComponent->BindAxis("HandBrake", this, &ABaseRallyVehicle::HandBrake);
    PlayerInputComponent->BindAxis("Steer", this, &ABaseRallyVehicle::Steer);

    PlayerInputComponent->BindAction("GearUp", IE_Pressed, this, &ABaseRallyVehicle::GearUp);
    PlayerInputComponent->BindAction("GearDown", IE_Pressed, this, &ABaseRallyVehicle::GearDown);
    PlayerInputComponent->BindAction("Gear1", IE_Pressed, this, &ABaseRallyVehicle::SetGear);
    PlayerInputComponent->BindAction("Gear2", IE_Pressed, this, &ABaseRallyVehicle::SetGear);
    PlayerInputComponent->BindAction("Gear3", IE_Pressed, this, &ABaseRallyVehicle::SetGear);
    PlayerInputComponent->BindAction("Gear4", IE_Pressed, this, &ABaseRallyVehicle::SetGear);
    PlayerInputComponent->BindAction("Gear5", IE_Pressed, this, &ABaseRallyVehicle::SetGear);
    PlayerInputComponent->BindAction("Gear6", IE_Pressed, this, &ABaseRallyVehicle::SetGear);
    PlayerInputComponent->BindAction("Gear7", IE_Pressed, this, &ABaseRallyVehicle::SetGear);

    PlayerInputComponent->BindAction("ToggleCamera", IE_Pressed, this, &ABaseRallyVehicle::ToggleCamera);
    PlayerInputComponent->BindAction("ResetCar", IE_Pressed, this, &ABaseRallyVehicle::ResetCar);
}

void ABaseRallyVehicle::Accelerate(const float amount)
{
    ChaosVehicleMovement->SetThrottleInput(amount);
}

void ABaseRallyVehicle::Brake(const float amount)
{
    ChaosVehicleMovement->SetBrakeInput(amount);
}

// basic implementation of a 'fake' clutch
// will shift the car to neutral if the clutch is pressed more than 75%
void ABaseRallyVehicle::Clutch(const float amount)
{
    // start by getting the current gear

    int currentGear = ChaosVehicleMovement->GetCurrentGear();



    if (amount > m_clutchBitingPoint) //use .75 as the "biting point"
    {
        ChaosVehicleMovement->SetTargetGear(0);
    }
    else
    {
        ChaosVehicleMovement->SetTargetGear(currentGear);
    }

}

void ABaseRallyVehicle::HandBrake(const float amount)
{
    ChaosVehicleMovement->SetHandbrakeInput(amount);
}

void ABaseRallyVehicle::Steer(const float amount)
{
    ChaosVehicleMovement->SetSteeringInput(amount);
}

void ABaseRallyVehicle::GearUp()
{
    ChaosVehicleMovement->SetTargetGear(ChaosVehicleMovement->GetCurrentGear() + 1);
}

void ABaseRallyVehicle::GearDown()
{
    ChaosVehicleMovement->SetTargetGear(ChaosVehicleMovement->GetCurrentGear() - 1);
}

void ABaseRallyVehicle::SetGear(const int gear)
{
    ChaosVehicleMovement->SetTargetGear(gear);
}

void ABaseRallyVehicle::ToggleCamera()
{
    //switch between the internal and external cameras
    if (bIsExtCameraActive)
    {
        bIsExtCameraActive = false;
        IntCamera->SetActive(true);
        ExtCamera->SetActive(false);
    }
    else
    {
        bIsExtCameraActive = true;
        IntCamera->SetActive(false);
        ExtCamera->SetActive(true);
    }
}

void ABaseRallyVehicle::ResetCar()
{
    //reset the vehicle in its place (flip it over)

    //get the current location of the vehicle
    FVector location = GetActorLocation();
    location += FVector(0, 0, 10);

    //get the current rotation of the vehicle
    FRotator rotation = GetActorRotation();

    //create a new transform
    FTransform transform = FTransform(rotation, location);

    //set the new transform
    SetActorTransform(transform);
}

void ABaseRallyVehicle::DetectSkid()
{
    //get the current speed of the vehicle
    float speed = ChaosVehicleMovement->GetForwardSpeed();

    if (speed > 5.0f)
    {
        //check if the wheels are slipping
        for (int i = 0; i < ChaosVehicleMovement->Wheels.Num(); i++)
        {

            //TODO: change this to a threshold value instead of checking the bool
            if (ChaosVehicleMovement->Wheels[i]->bIsSlipping)
            {
                //if any of the wheels are slipping, set the skid sound to play
                bIsSkidding = true;
            }
            else
            {
                //if none of the wheels are slipping, set the skid sound to stop
                bIsSkidding = false;
            }
        }
    }

    if (bIsSkidding)
    {
        DoSkid();
    }
}

void ABaseRallyVehicle::DoSkid()
{
    PlaySkidSound();

    //TODO: add a skid particle effect
    //TODO: add a skid tire mark effect
    //TODO: make skidding reduce the health of the tires;
}

void ABaseRallyVehicle::PlaySkidSound()
{
    if (SkidSound != nullptr && !SkidSound->IsPlaying()
    {
        UGameplayStatics::PlaySoundAtLocation(this, SkidSound, GetActorLocation());
    }
}