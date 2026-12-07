# P221 - Reverse Logistics Return Pickup Scheduler

**Course:** Object Oriented Programming Lab, B.Tech 2nd Year, III Semester (RTU)
**Domain:** E-commerce
**Language:** Standard C++ (console only, no STL containers)

## What this program does
When a customer returns a product, a delivery person must come to pick it up.
This program schedules those pickups:

1. The number of **pickup slots** and **return requests** is typed in at run time.
2. Memory for them is created dynamically (`new`) and freed in destructors (`delete[]`).
3. Each request is assigned to the **first slot of the same area that still has space**.
4. Requests that could not be placed are listed as **unscheduled**.
5. Wrong area numbers (or a full slot / full request list) are handled with **exceptions**, so the program never crashes.

## Files
| File | Purpose |
|------|---------|
| `Common.h` | Custom exception classes |
| `ReturnRequest.h` | `ReturnRequest` class (customer, product, area, status) |
| `PickupSlot.h` | `PickupSlot` class (owns a dynamic array of request IDs, has a destructor) |
| `Scheduler.h` | `Scheduler` class (owns dynamic arrays of areas, requests and slots, scheduling logic) |
| `main.cpp` | Menu and user input |

## How to compile and run
You need a C++ compiler (g++).

```
g++ -std=c++11 -o p221 main.cpp
./p221
```
On Windows (MinGW), run `p221.exe` instead of `./p221`.

## How to use
At start choose:
- **1 - Quick demo:** loads 4 slots and 7 requests, so you can test quickly.
- **2 - Enter my own:** you type the number of slots and requests, then your own area names, then each slot's area, time and capacity.

Menu options:
```
1. Add a return request
2. Schedule all pending requests
3. Show pickup schedule
4. Show unscheduled requests
5. Show slots
6. Show area list
7. Add a new area
0. Exit
```
Areas are defined by the user (type your own area names; use option 7 to add more at any time).

Quick try with the demo: choose `1`, then menu `2` (schedule), then `3` (schedule) and `4` (unscheduled).

## OOP concepts used (as asked in the problem)
| Concept | Where |
|---------|-------|
| Dynamic memory allocation | `new PickupSlot[n]`, `new ReturnRequest[m]`, `new int[capacity]`, and a growing array of area names |
| Array of objects | `slots[]` and `requests[]` in `Scheduler` |
| Classes and objects | `ReturnRequest`, `PickupSlot`, `Scheduler` |
| Constructors | Default constructors, and `Scheduler(numSlots, maxRequests)` |
| Destructors | `~Scheduler()` and `~PickupSlot()` free all memory |
| Exception handling | `SchedulerException`, `InvalidAreaException`, `CapacityException` with try / catch |

## Sample output (demo, after scheduling)
```
Slot 1 | Malviya Nagar | 10:00-12:00 | 2/2 booked
   Request #1  Ravi Sharma  (Headphones)
   Request #2  Anita Verma  (Shoes)
Slot 2 | Vaishali Nagar | 12:00-14:00 | 1/2 booked
   Request #4  Pooja Singh  (Kurti)
Slot 3 | Mansarovar | 14:00-16:00 | 1/1 booked
   Request #5  Karan Mehta  (Backpack)
Slot 4 | Malviya Nagar | 16:00-18:00 | 1/1 booked
   Request #3  Mohit Jain  (Mixer Grinder)

UNSCHEDULED REQUESTS
6   Sneha Gupta   Mobile Cover   Mansarovar   (slot full)
7   Vikas Yadav   Water Bottle   Jagatpura    (no slot in this area)
```
