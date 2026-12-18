#include "allocation_engine.h"

// Constructor: references save karo
AllocationEngine::AllocationEngine(PatientManager& pManager, ResourceManager& rManager)
    : pm(pManager), rm(rManager) {}

// Severity ke hisaab se treatment time (minutes)
int AllocationEngine::getTreatmentDuration(int severity) {
    if (severity == 1) return 30;
    if (severity == 2) return 20;
    if (severity == 3) return 15;
    if (severity == 4) return 10;
    return 5;
}

// Next feasible patient ko treat karo
bool AllocationEngine::allocateNextPatient(int currentTime) {
    // Waiting patients ki list lo (priority order mein)
    // Simple approach: getNextPatient se best patient lo,
    // agar uske liye resource na mile to -1 return karo

    int patientId = pm.getNextPatient(currentTime);
    if (patientId == -1) return false;

    Patient* p = pm.getPatient(patientId);
    if (p == nullptr) return false;

    // Patient ki zaroorat ke mutabiq doctor aur room dhoondo
    int doctorId = rm.findFreeDoctor(p->treatmentReq);
    int roomId = rm.findFreeRoom(p->treatmentReq);

    // Joint allocation: dono ka hona zaroori hai
    if (doctorId == -1 || roomId == -1) {
        // Koi ek bhi nahi mila to patient wait karega
        return false;
    }

    // Dono allocate karo
    int duration = getTreatmentDuration(p->severity);
    rm.allocateDoctor(doctorId, currentTime + duration);
    rm.allocateRoom(roomId);

    // Patient ki status update karo
    p->status = IN_TREATMENT;
    pm.removePatient(patientId); // waiting list se hatao

    return true;
}

// Treatment complete hone par resources release karo
void AllocationEngine::releaseResources(int doctorId, int roomId) {
    rm.releaseDoctor(doctorId);
    rm.releaseRoom(roomId);
}