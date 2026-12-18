#pragma once
#include "types.h"
#include <vector>
#include <unordered_map>

// Resource Manager: doctors aur rooms ko manage karta hai
class ResourceManager {
private:
    std::vector<Doctor> doctors;
    std::vector<Room> rooms;

public:
    // Doctor aur Room add karo
    void addDoctor(const Doctor& d);
    void addRoom(const Room& r);

    // Doctor compatible hai ya nahi (treatment kar sakta hai?)
    bool doctorCanTreat(int doctorId, TreatmentType t);

    // Room compatible hai ya nahi (support kar sakta hai?)
    bool roomCanSupport(int roomId, TreatmentType t);

    // Free compatible doctor dhoondo, na mile to -1
    int findFreeDoctor(TreatmentType t);

    // Free compatible room dhoondo, na mile to -1
    int findFreeRoom(TreatmentType t);

    // Doctor/Room ko busy karo (allocate)
    bool allocateDoctor(int doctorId, int busyUntil);
    bool allocateRoom(int roomId);

    // Wapis free karo (release)
    void releaseDoctor(int doctorId);
    void releaseRoom(int roomId);

    // Kitne available hain
    int availableDoctors();
    int availableRooms();

    // ID se dhoondo
    Doctor* getDoctor(int doctorId);
    Room* getRoom(int roomId);
};