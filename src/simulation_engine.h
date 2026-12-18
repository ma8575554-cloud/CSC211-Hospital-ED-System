#pragma once
#include "types.h"
#include "patient_manager.h"
#include "resource_manager.h"
#include "allocation_engine.h"
#include <vector>

// Treatment ka ek record
struct TreatmentRecord {
    int patientId;
    int doctorId;
    int roomId;
    int startTime;
    int endTime;
    int severity;
    int arrivalTime;
};

// Simulation Engine: treatment complete karta hai aur metrics nikalta hai
class SimulationEngine {
private:
    PatientManager& pm;
    ResourceManager& rm;
    AllocationEngine& engine;
    std::vector<TreatmentRecord> records;

public:
    SimulationEngine(PatientManager& pMgr, ResourceManager& rMgr, AllocationEngine& eng);

    // Ek patient ka treatment karo aur record banao
    bool simulatePatientTreatment(int patientId, int currentTime);

    // Metrics print karo
    void printMetrics();

    // Records clear karo
    void clearRecords();

    // Simple FIFO comparison (alternative strategy)
    void runFIFO(int currentTime, const std::vector<Patient>& patients);
};