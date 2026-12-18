#include "patient_manager.h"
#include <algorithm>

// Har severity level ka waiting threshold
int PatientManager::getThreshold(int severity) {
    if (severity == 1) return 5;
    if (severity == 2) return 15;
    if (severity == 3) return 30;
    if (severity == 4) return 60;
    return 120; // severity 5
}

// Priority score calculate karo
// Chhota score = pehle treat hoga
double PatientManager::calculatePriority(Patient& p, int currentTime) {
    p.waitingTime = currentTime - p.arrivalTime;
    int threshold = getThreshold(p.severity);

    // Base score: severity sab se important (severity 1 sab se pehle)
    double score = p.severity * 100.0;

    // Waiting time ka chhota sa boost
    score += (double)p.waitingTime / threshold * 20.0;

    // Agar bohot zyada wait kar liya to extra boost (starvation se bachao)
    if (p.waitingTime > threshold) {
        score -= 30.0;
    }

    p.priorityScore = score;
    return score;
}

// Naya patient add karo
void PatientManager::addPatient(const Patient& p, int currentTime) {
    Patient newPatient = p;
    newPatient.status = WAITING;
    newPatient.waitingTime = currentTime - newPatient.arrivalTime;

    patients[newPatient.id] = newPatient;
    waitingIds.push_back(newPatient.id);

    calculatePriority(patients[newPatient.id], currentTime);
}

// Patient ki halat kharab ho to severity badlo
void PatientManager::deteriorate(int patientId, int newSeverity, int currentTime) {
    auto it = patients.find(patientId);
    if (it == patients.end()) return;

    it->second.severity = newSeverity;
    calculatePriority(it->second, currentTime);
}

// Agla kaun sa patient treat hoga (sab se kam score wala)
int PatientManager::getNextPatient(int currentTime) {
    if (waitingIds.empty()) return -1;

    int bestId = -1;
    double bestScore = 999999.0;

    for (int id : waitingIds) {
        Patient& p = patients[id];
        double score = calculatePriority(p, currentTime);
        if (score < bestScore) {
            bestScore = score;
            bestId = id;
        }
    }
    return bestId;
}

// Patient ko waiting list se hatao
void PatientManager::removePatient(int patientId) {
    waitingIds.erase(
        std::remove(waitingIds.begin(), waitingIds.end(), patientId),
        waitingIds.end()
    );
}

// ID se patient dhoondo
Patient* PatientManager::getPatient(int patientId) {
    auto it = patients.find(patientId);
    if (it == patients.end()) return nullptr;
    return &it->second;
}

// Kitne wait kar rahe hain
int PatientManager::waitingCount() const {
    return (int)waitingIds.size();
}