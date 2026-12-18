#include <iostream>
#include "types.h"
#include "patient_manager.h"
#include "resource_manager.h"
#include "allocation_engine.h"
#include "simulation_engine.h"

using namespace std;

int main() {
    PatientManager pm;
    ResourceManager rm;
    AllocationEngine engine(pm, rm);
    SimulationEngine sim(pm, rm, engine);

    // Doctors
    rm.addDoctor({1, "Dr. General 1", {T_GENERAL, T_ISOLATION}, true, 0});
    rm.addDoctor({2, "Dr. General 2", {T_GENERAL, T_ISOLATION}, true, 0});
    rm.addDoctor({3, "Dr. Cardiac",   {T_CARDIAC, T_GENERAL},   true, 0});
    rm.addDoctor({4, "Dr. Trauma",    {T_TRAUMA, T_GENERAL},    true, 0});
    rm.addDoctor({5, "Dr. Neuro",     {T_NEURO, T_GENERAL},     true, 0});

    // Rooms
    rm.addRoom({1, "General",   {T_GENERAL}, true});
    rm.addRoom({2, "General",   {T_GENERAL}, true});
    rm.addRoom({3, "ICU",       {T_CARDIAC, T_NEURO}, true});
    rm.addRoom({4, "Trauma",    {T_TRAUMA}, true});
    rm.addRoom({5, "Isolation", {T_ISOLATION}, true});

    // Patients
    pm.addPatient({1, 0, 1, T_CARDIAC, 0, 0, WAITING}, 0);
    pm.addPatient({2, 0, 3, T_GENERAL, 0, 0, WAITING}, 0);
    pm.addPatient({3, 0, 5, T_GENERAL, 0, 0, WAITING}, 0);

    cout << "=== SIMULATION START ===" << endl;
    cout << "Waiting patients: " << pm.waitingCount() << endl;

    // Best patient treat karo
    int best = pm.getNextPatient(0);
    cout << "Next best patient: ID " << best << endl;
    sim.simulatePatientTreatment(best, 0);

    cout << "Waiting after treatment: " << pm.waitingCount() << endl;

    sim.printMetrics();

    return 0;
}