#include <iostream>
#include "types.h"

int main() {
    Patient p;
    p.id = 1;
    p.arrivalTime = 0;
    p.severity = CRITICAL;
    p.treatmentReq = T_CARDIAC;
    p.priorityScore = 100.0;
    p.waitingTime = 0;
    p.status = WAITING;

    Doctor d;
    d.id = 1;
    d.name = "Dr. Ali";
    d.capabilities = { T_GENERAL, T_ISOLATION };
    d.available = true;
    d.busyUntil = 0;

    Room r;
    r.id = 1;
    r.type = "General";
    r.supported = { T_GENERAL };
    r.available = true;

    std::cout << "Patient ID: " << p.id << " | Severity: " << p.severity << std::endl;
    std::cout << "Doctor: " << d.name << " | Available: " << d.available << std::endl;
    std::cout << "Room: " << r.type << " | Available: " << r.available << std::endl;
    std::cout << "Setup OK!" << std::endl;

    return 0;
}