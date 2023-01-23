//
// Created by Kurtis Baker on 23/01/2023.
//

#ifndef UNTITLED_BASERALLYVEHICLE_H
#define UNTITLED_BASERALLYVEHICLE_H

#include CoreMinimal.h
#include ABaseRallyGenerated.h


// Class to be used to implement a basic vehicle in unreal engine 5.0.3


class ABaseRallyVehicle : UWheeledVehiclePawn{

    GeneratedBody();

public:
    ABaseRallyVehicle();

    float m_clutchBitingPoint = 0.75f;

    void BeginPlay() override;
    void Tick(float DeltaTime) override;
    void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    // Vehicle components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle Components")
    USkeletalMeshComponent* VehicleMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle Components")
    UChaosVehicleMovementComponent* ChaosVehicleMovement;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle Components")
    UCameraComponent* ExtCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicle Components")
    UCameraComponent* IntCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound Components")
    UAudioComponent* IgnitionSound;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound Components")
    UAudioComponent* EngineSound;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound Components")
    UAudioComponent* GearShiftSound;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound Components")
    UAudioComponent* BrakeSound;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound Components")
    UAudioComponent* CrashSound;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound Components")
    UAudioComponent* SkidSound;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound Components")
    UAudioComponent* HornSound;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound Components")
    UAudioComponent* ReverseSound;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sound Components")
    UAudioComponent* HandbrakeSound;



    // Functions to be used to control the vehicle
private:

    bool bIsExtCameraActive = true;
    bool bIsSkidding = false;

    void Accelerate(const float amount);
    void Brake(const float amount);
    void Clutch(const float amount);
    void HandBrake(const float amount);
    void Steer(const float amount);

    void GearUp();
    void GearDown();
    void SetGear(const int gear);

    void ToggleCamera();
    void ResetCar();

    void DetectSkid();
    void DetectCrash();

    void DoSkid();

    void PlayIgnitionSound();
    void PlayEngineSound();
    void PlayGearShiftSound();
    void PlayBrakeSound();
    void PlayCrashSound();
    void PlaySkidSound();
    void PlayHornSound();
    void PlayReverseSound();
    void PlayHandbrakeSound();

};


#endif //UNTITLED_BASERALLYVEHICLE_H
