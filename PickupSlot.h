// PickupSlot.h - one pickup time slot for one area, with limited capacity
#ifndef PICKUPSLOT_H
#define PICKUPSLOT_H

#include "Common.h"

class PickupSlot {
    int   id;
    int   area;           // index in the Scheduler's area list
    char  timeLabel[20];
    int   capacity;
    int   booked;
    int*  requestIds;     // dynamic array: IDs of the requests in this slot

    // A slot owns memory, so copying is not allowed (avoids double delete)
    PickupSlot(const PickupSlot&) = delete;
    PickupSlot& operator=(const PickupSlot&) = delete;

public:
    PickupSlot() : id(0), area(-1), capacity(0), booked(0), requestIds(nullptr) {
        timeLabel[0] = '\0';
    }

    ~PickupSlot() { delete[] requestIds; }   // free memory

    // The Scheduler checks the area before calling this
    void setup(int id_, int area_, const char* time, int cap) {
        if (cap <= 0)
            throw SchedulerException("Slot capacity must be at least 1.");
        if (time[0] == '\0')
            throw SchedulerException("Slot time cannot be empty.");
        delete[] requestIds;               // in case setup is called again
        requestIds = new int[cap];
        id = id_;
        area = area_;
        capacity = cap;
        booked = 0;
        std::strncpy(timeLabel, time, 19);
        timeLabel[19] = '\0';
    }

    bool hasSpace() const { return requestIds != nullptr && booked < capacity; }

    void addRequest(int requestId) {
        if (!hasSpace()) throw CapacityException("This pickup slot is already full.");
        requestIds[booked++] = requestId;
    }

    int         getId()        const { return id; }
    int         getArea()      const { return area; }
    const char* getTime()      const { return timeLabel; }
    int         getCapacity()  const { return capacity; }
    int         getBooked()    const { return booked; }
    int         getRequestId(int i) const { return requestIds[i]; }
};

#endif
