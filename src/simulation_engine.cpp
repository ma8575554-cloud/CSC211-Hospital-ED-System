#include "simulation_engine.h"
#include <iostream>

using namespace std;

SimulationEngine::SimulationEngine(PatientManager& pMgr, ResourceManager& rMgr, AllocationEngine& eng)
    : pm(pMgr), rm(rMgr), engine(eng) {}

// Ek patient ka treatment karo
bool SimulationEngine::simulatePatientTreatment(int patientId, int currentTime) {
    Patient* p = pm.getPatient(patientId);
    if (p == nullptr) return false;

    int doctorId = rm.findFreeDoctor(p->treatmentReq);
    int roomId = rm.findFreeRoom(p->treatmentReq);

    if (doctorId == -1 || roomId == -1) {
        cout << "Patient " << patientId << " cannot be treated (no compatible resources)" << endl;
        return false;
    }

    // Treatment time (severity ke hisaab se)
    int duration = 30;
    if (p->severity == 2) duration = 20;
    else if (p->severity == 3) duration = 15;
    else if (p->severity == 4) duration = 10;
    else if (p->severity == 5) duration = 5;

    TreatmentRecord rec;
    rec.patientId = patientId;
    rec.doctorId = doctorId;
    rec.roomId = roomId;
    rec.startTime = currentTime;
    rec.endTime = currentTime + duration;
    rec.severity = p->severity;
    rec.arrivalTime = p->arrivalTime;

    records.push_back(rec);

    p->status = IN_TREATMENT;
    rm.allocateDoctor(doctorId, rec.endTime);
    rm.allocateRoom(roomId);
    pm.removePatient(patientId);

    cout << "Patient " << patientId << " -> Doctor " << doctorId
         << ", Room " << roomId
         << " [start=" << rec.startTime << ", end=" << rec.endTime << "]" << endl;

    return true;
}

// Metrics print karo
void SimulationEngine::printMetrics() {
    if (records.empty()) {
        cout << "No treatments recorded." << endl;
        return;
    }

    int totalWait = 0;
    int maxWait = 0;

    for (TreatmentRecord& rec : records) {
        int wait = rec.startTime - rec.arrivalTime;
        totalWait += wait;
        if (wait > maxWait) maxWait = wait;
    }

    double avgWait = (double)totalWait / records.size();

    cout << "----- METRICS -----" << endl;
    cout << "Treated patients: " << records.size() << endl;
    cout << "Average waiting time: " << avgWait << " min" << endl;
    cout << "Maximum waiting time: " << maxWait << " min" << endl;
    cout << "Available doctors: " << rm.availableDoctors() << endl;
    cout << "Available rooms: " << rm.availableRooms() << endl;
}

void SimulationEngine::clearRecords() {
    records.clear();
}

// Simple FIFO strategy
void SimulationEngine::runFIFO(int currentTime, const std::vector<Patient>& patients) {
    cout << "--- FIFO (Simple) Strategy ---" << endl;

    for (const Patient& p : patients) {
        int doctorId = rm.findFreeDoctor(p.treatmentReq);
        int roomId = rm.findFreeRoom(p.treatmentReq);

        if (doctorId != -1 && roomId != -1) {
            int duration = 30;
            if (p.severity == 2) duration = 20;
            else if (p.severity == 3) duration = 15;
            else if (p.severity == 4) duration = 10;
            else if (p.severity == 5) duration = 5;

            rm.allocateDoctor(doctorId, currentTime + duration);
            rm.allocateRoom(roomId);

            int wait = currentTime - p.arrivalTime;
            cout << "FIFO: Patient " << p.id << " treated (wait=" << wait << ")" << endl;
            currentTime += duration;
        } else {
            cout << "FIFO: Patient " << p.id << " cannot be treated (no resources)" << endl;
        }
    }
}