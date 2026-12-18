#include <iostream>
#include "types.h"
#include "patient_manager.h"
#include "resource_manager.h"
#include "allocation_engine.h"

using namespace std;

int main() {
    PatientManager pm;
    ResourceManager rm;
    AllocationEngine engine(pm, rm);

    // Doctors add karo
    rm.addDoctor({1, "Dr. General 1", {T_GENERAL, T_ISOLATION}, true, 0});
    rm.addDoctor({2, "Dr. General 2", {T_GENERAL, T_ISOLATION}, true, 0});
    rm.addDoctor({3, "Dr. Cardiac",   {T_CARDIAC, T_GENERAL},   true, 0});
    rm.addDoctor({4, "Dr. Trauma",    {T_TRAUMA, T_GENERAL},    true, 0});
    rm.addDoctor({5, "Dr. Neuro",     {T_NEURO, T_GENERAL},     true, 0});

    // Rooms add karo
    rm.addRoom({1, "General",   {T_GENERAL}, true});
    rm.addRoom({2, "General",   {T_GENERAL}, true});
    rm.addRoom({3, "ICU",       {T_CARDIAC, T_NEURO}, true});
    rm.addRoom({4, "Trauma",    {T_TRAUMA}, true});
    rm.addRoom({5, "Isolation", {T_ISOLATION}, true});

    // 2 patients add karo
    pm.addPatient({1, 0, 1, T_CARDIAC, 0, 0, WAITING}, 0);  // Critical cardiac
    pm.addPatient({2, 0, 3, T_GENERAL, 0, 0, WAITING}, 0);  // Moderate general

    cout << "Waiting before allocation: " << pm.waitingCount() << endl;
    cout << "Available doctors before: " << rm.availableDoctors() << endl;
    cout << "Available rooms before: " << rm.availableRooms() << endl;

    // Allocate next patient
    bool allocated = engine.allocateNextPatient(0);
    cout << "Allocation success: " << (allocated ? "YES" : "NO") << endl;

    cout << "Waiting after allocation: " << pm.waitingCount() << endl;
    cout << "Available doctors after: " << rm.availableDoctors() << endl;
    cout << "Available rooms after: " << rm.availableRooms() << endl;

    return 0;
}