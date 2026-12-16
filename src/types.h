#pragma once
#include <string>
#include <vector>

enum Severity { CRITICAL = 1, SEVERE = 2, MODERATE = 3, MILD = 4, MINOR = 5 };

enum TreatmentType {
    T_GENERAL, T_CARDIAC, T_TRAUMA, T_NEURO, T_ISOLATION
};

enum PatientStatus {
    WAITING, IN_TREATMENT, COMPLETED, UNTREATABLE
};

struct Patient {
    int id;
    int arrivalTime;
    int severity;              // 1 (most critical) .. 5
    TreatmentType treatmentReq;
    double priorityScore;      // computed dynamically
    int waitingTime;
    PatientStatus status;
};

struct Doctor {
    int id;
    std::string name;
    std::vector<TreatmentType> capabilities;
    bool available;
    int busyUntil;
};

struct Room {
    int id;
    std::string type;
    std::vector<TreatmentType> supported;
    bool available;
};

struct Event {
    int time;
    std::string type;   // "ARRIVAL", "DETERIORATE", "COMPLETE", "RESOURCE_UNAVAILABLE"
    int entityId;       // patient/doctor/room id
    int param1, param2; // extra parameters
};