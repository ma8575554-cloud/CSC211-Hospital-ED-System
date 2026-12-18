#include <iostream>
#include "types.h"
#include "patient_manager.h"

using namespace std;

int main() {
    PatientManager pm;

    // 3 patients add karo
    pm.addPatient({1, 0, 1, T_CARDIAC, 0, 0, WAITING}, 0);  // Critical
    pm.addPatient({2, 0, 3, T_GENERAL, 0, 0, WAITING}, 0);  // Moderate
    pm.addPatient({3, 0, 5, T_GENERAL, 0, 0, WAITING}, 0);  // Minor

    cout << "Waiting patients: " << pm.waitingCount() << endl;

    // t=2 par kaun pehle?
    cout << "Next patient at t=2: ID " << pm.getNextPatient(2) << endl;

    // t=10 par patient 2 ki condition kharab ho gayi (3 -> 1)
    pm.deteriorate(2, 1, 10);
    cout << "Next patient at t=10 (after deterioration): ID "
         << pm.getNextPatient(10) << endl;

    return 0;
}