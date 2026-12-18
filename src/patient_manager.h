#pragma once
#include "types.h"
#include <vector>
#include <unordered_map>

// Patient Manager: waiting patients aur unki priority manage karta hai
class PatientManager {
private:
    std::vector<int> waitingIds;               // waiting patients ki list
    std::unordered_map<int, Patient> patients; // ID -> Patient (fast lookup)

public:
    // Naya patient add karo
    void addPatient(const Patient& p, int currentTime);

    // Patient ki condition kharab ho jaye to severity update karo
    void deteriorate(int patientId, int newSeverity, int currentTime);

    // Patient ki priority calculate karo (chhota score = pehle treat)
    double calculatePriority(Patient& p, int currentTime);

    // Sab se pehle kaun sa patient treat hona chahiye
    int getNextPatient(int currentTime);

    // Patient ko waiting list se hatao (treatment start hone par)
    void removePatient(int patientId);

    // ID se patient dhoondo
    Patient* getPatient(int patientId);

    // Kitne patients wait kar rahe hain
    int waitingCount() const;

    // Har severity ka waiting threshold (minutes)
    static int getThreshold(int severity);
};