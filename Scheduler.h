// Scheduler.h - owns the dynamic arrays of areas, requests and slots
#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <iostream>
#include <iomanip>
#include <cctype>
#include "Common.h"
#include "ReturnRequest.h"
#include "PickupSlot.h"

const int AREA_NAME_SIZE = 30;

class Scheduler {
    // User-defined areas (dynamic array that grows when full)
    char (*areaNames)[AREA_NAME_SIZE];
    int areaCount;
    int areaCapacity;

    ReturnRequest* requests;      // dynamic array (size read at run time)
    int requestCount;
    int requestCapacity;
    PickupSlot* slots;            // dynamic array (size read at run time)
    int slotCount;

    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;

    // Compare two texts ignoring capital / small letters
    static bool sameText(const char* a, const char* b) {
        while (*a && *b) {
            if (std::tolower((unsigned char)*a) != std::tolower((unsigned char)*b)) return false;
            a++; b++;
        }
        return *a == '\0' && *b == '\0';
    }

public:
    Scheduler(int numSlots, int maxRequests)
        : areaNames(nullptr), areaCount(0), areaCapacity(0),
          requests(nullptr), requestCount(0), requestCapacity(0),
          slots(nullptr), slotCount(0) {
        if (numSlots <= 0 || maxRequests <= 0)
            throw SchedulerException("Number of slots and requests must be at least 1.");
        areaCapacity = 4;
        areaNames = new char[areaCapacity][AREA_NAME_SIZE];
        slots = new PickupSlot[numSlots];
        requests = new ReturnRequest[maxRequests];
        slotCount = numSlots;
        requestCapacity = maxRequests;
        std::cout << "[Scheduler created: " << slotCount << " slots, room for "
                  << requestCapacity << " requests]\n";
    }

    ~Scheduler() {
        delete[] requests;
        delete[] slots;
        delete[] areaNames;
        std::cout << "[Scheduler destroyed: memory for " << slotCount << " slots, "
                  << requestCapacity << " requests and " << areaCapacity
                  << " area names freed]\n";
    }

    int getSlotCount()    const { return slotCount; }
    int getRequestCount() const { return requestCount; }
    int getAreaCount()    const { return areaCount; }

    const char* getAreaName(int i) const { return areaNames[i]; }

    void checkArea(int area) const {
        if (area < 0 || area >= areaCount) throw InvalidAreaException();
    }

    // Add a new user-defined area. Returns its index.
    int addArea(const char* name) {
        if (name[0] == '\0')
            throw SchedulerException("Area name cannot be empty.");
        for (int i = 0; i < areaCount; i++)
            if (sameText(areaNames[i], name))
                throw SchedulerException("This area already exists.");
        if (areaCount == areaCapacity) {          // list is full: make it bigger
            int newCap = areaCapacity * 2;
            char (*bigger)[AREA_NAME_SIZE] = new char[newCap][AREA_NAME_SIZE];
            for (int i = 0; i < areaCount; i++)
                std::strcpy(bigger[i], areaNames[i]);
            delete[] areaNames;
            areaNames = bigger;
            areaCapacity = newCap;
        }
        std::strncpy(areaNames[areaCount], name, AREA_NAME_SIZE - 1);
        areaNames[areaCount][AREA_NAME_SIZE - 1] = '\0';
        return areaCount++;
    }

    void printAreas() const {
        std::cout << "\nAreas:\n";
        if (areaCount == 0) std::cout << "  (no areas yet)\n";
        for (int i = 0; i < areaCount; i++)
            std::cout << "  " << (i + 1) << ". " << areaNames[i] << "\n";
    }

    void configureSlot(int index, int area, const char* time, int capacity) {
        if (index < 0 || index >= slotCount)
            throw SchedulerException("Slot number out of range.");
        checkArea(area);
        slots[index].setup(index + 1, area, time, capacity);
    }

    // Adds a request and returns its ID
    int addRequest(const char* customer, const char* product, int area) {
        checkArea(area);
        if (requestCount >= requestCapacity)
            throw CapacityException("Request list is full. Cannot add more requests.");
        requests[requestCount].set(requestCount + 1, customer, product, area);
        requestCount++;
        return requestCount;
    }

    // Assign every pending request to the first slot of the same area with space.
    // Returns how many were newly scheduled.
    int scheduleAll() {
        int done = 0;
        for (int r = 0; r < requestCount; r++) {
            if (requests[r].isScheduled()) continue;
            for (int s = 0; s < slotCount; s++) {
                if (slots[s].getArea() == requests[r].getArea() && slots[s].hasSpace()) {
                    slots[s].addRequest(requests[r].getId());
                    requests[r].assignTo(slots[s].getId());
                    done++;
                    break;
                }
            }
        }
        return done;
    }

    void printSlots() const {
        std::cout << "\n--- Pickup Slots ---\n";
        std::cout << std::left << std::setw(6) << "Slot" << std::setw(20) << "Area"
                  << std::setw(16) << "Time" << "Booked/Capacity\n";
        for (int s = 0; s < slotCount; s++) {
            if (slots[s].getArea() < 0) continue;
            std::cout << std::left << std::setw(6) << slots[s].getId()
                      << std::setw(20) << areaNames[slots[s].getArea()]
                      << std::setw(16) << slots[s].getTime()
                      << slots[s].getBooked() << "/" << slots[s].getCapacity() << "\n";
        }
    }

    void printSchedule() const {
        std::cout << "\n===== PICKUP SCHEDULE =====\n";
        bool any = false;
        for (int s = 0; s < slotCount; s++) {
            if (slots[s].getArea() < 0) continue;
            std::cout << "\nSlot " << slots[s].getId() << " | "
                      << areaNames[slots[s].getArea()] << " | "
                      << slots[s].getTime() << " | "
                      << slots[s].getBooked() << "/" << slots[s].getCapacity() << " booked\n";
            if (slots[s].getBooked() == 0) {
                std::cout << "   (no pickups)\n";
                continue;
            }
            any = true;
            for (int i = 0; i < slots[s].getBooked(); i++) {
                const ReturnRequest& r = requests[slots[s].getRequestId(i) - 1];
                std::cout << "   Request #" << r.getId() << "  " << r.getCustomer()
                          << "  (" << r.getProduct() << ")\n";
            }
        }
        if (!any) std::cout << "\nNothing has been scheduled yet.\n";
    }

    void printUnscheduled() const {
        std::cout << "\n===== UNSCHEDULED REQUESTS =====\n";
        int count = 0;
        for (int r = 0; r < requestCount; r++) {
            if (requests[r].isScheduled()) continue;
            if (count == 0) {
                std::cout << std::left << std::setw(6) << "ID" << std::setw(20) << "Customer"
                          << std::setw(20) << "Product" << "Area\n";
            }
            std::cout << std::left << std::setw(6) << requests[r].getId()
                      << std::setw(20) << requests[r].getCustomer()
                      << std::setw(20) << requests[r].getProduct()
                      << areaNames[requests[r].getArea()] << "\n";
            count++;
        }
        if (count == 0) std::cout << "All requests are scheduled.\n";
        else std::cout << "Total unscheduled: " << count << "\n";
    }
};

#endif
