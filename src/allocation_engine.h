#pragma once
#include "types.h"
#include "patient_manager.h"
#include "resource_manager.h"

// Allocation Engine: patient + doctor + room ko ek saath match karta hai
class AllocationEngine {
private:
    PatientManager& pm;
    ResourceManager& rm;

    // Treatment duration severity ke hisaab se
    int getTreatmentDuration(int severity);

public:
    AllocationEngine(PatientManager& pManager, ResourceManager& rManager);

    // Sab se best feasible patient ko treat karo
    // Return: true agar koi patient treat hua, false agar nahi
    bool allocateNextPatient(int currentTime);

    // Treatment complete hone par resources release karo
    void releaseResources(int doctorId, int roomId);
};