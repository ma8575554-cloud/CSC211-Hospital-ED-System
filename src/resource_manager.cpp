#include "resource_manager.h"

// Doctor add karo
void ResourceManager::addDoctor(const Doctor& d) {
    doctors.push_back(d);
}

// Room add karo
void ResourceManager::addRoom(const Room& r) {
    rooms.push_back(r);
}

// Doctor is treatment ko kar sakta hai?
bool ResourceManager::doctorCanTreat(int doctorId, TreatmentType t) {
    Doctor* d = getDoctor(doctorId);
    if (d == nullptr) return false;
    for (TreatmentType cap : d->capabilities) {
        if (cap == t) return true;
    }
    return false;
}

// Room is treatment ko support karta hai?
bool ResourceManager::roomCanSupport(int roomId, TreatmentType t) {
    Room* r = getRoom(roomId);
    if (r == nullptr) return false;
    for (TreatmentType sup : r->supported) {
        if (sup == t) return true;
    }
    return false;
}

// Free compatible doctor dhoondo
int ResourceManager::findFreeDoctor(TreatmentType t) {
    for (Doctor& d : doctors) {
        if (d.available && doctorCanTreat(d.id, t)) {
            return d.id;
        }
    }
    return -1;
}

// Free compatible room dhoondo
int ResourceManager::findFreeRoom(TreatmentType t) {
    for (Room& r : rooms) {
        if (r.available && roomCanSupport(r.id, t)) {
            return r.id;
        }
    }
    return -1;
}

// Doctor ko busy karo
bool ResourceManager::allocateDoctor(int doctorId, int busyUntil) {
    Doctor* d = getDoctor(doctorId);
    if (d == nullptr) return false;
    if (!d->available) return false; // already busy
    d->available = false;
    d->busyUntil = busyUntil;
    return true;
}

// Room ko busy karo
bool ResourceManager::allocateRoom(int roomId) {
    Room* r = getRoom(roomId);
    if (r == nullptr) return false;
    if (!r->available) return false; // already busy
    r->available = false;
    return true;
}

// Doctor free karo
void ResourceManager::releaseDoctor(int doctorId) {
    Doctor* d = getDoctor(doctorId);
    if (d != nullptr) {
        d->available = true;
        d->busyUntil = 0;
    }
}

// Room free karo
void ResourceManager::releaseRoom(int roomId) {
    Room* r = getRoom(roomId);
    if (r != nullptr) {
        r->available = true;
    }
}

// Available doctors count
int ResourceManager::availableDoctors() {
    int count = 0;
    for (Doctor& d : doctors) {
        if (d.available) count++;
    }
    return count;
}

// Available rooms count
int ResourceManager::availableRooms() {
    int count = 0;
    for (Room& r : rooms) {
        if (r.available) count++;
    }
    return count;
}

// ID se doctor dhoondo
Doctor* ResourceManager::getDoctor(int doctorId) {
    for (Doctor& d : doctors) {
        if (d.id == doctorId) return &d;
    }
    return nullptr;
}

// ID se room dhoondo
Room* ResourceManager::getRoom(int roomId) {
    for (Room& r : rooms) {
        if (r.id == roomId) return &r;
    }
    return nullptr;
}