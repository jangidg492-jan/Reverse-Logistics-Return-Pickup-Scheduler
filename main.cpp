// P221 - Reverse Logistics Return Pickup Scheduler
// Console program, standard C++ only (no STL containers).
#include <iostream>
#include <limits>
#include "Scheduler.h"
using namespace std;

// Read a whole number safely (keeps asking until a number is typed)
int readInt(const char* prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        if (cin.eof()) throw InputEnded();
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please type a number.\n";
    }
}

// Read a line of text into buf
void readLine(const char* prompt, char* buf, int size) {
    cout << prompt;
    cin.getline(buf, size);
    if (cin.eof()) throw InputEnded();
    if (cin.fail()) {               // line was too long
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Ready-made data so the program can be shown quickly
void loadDemo(Scheduler& sch) {
    sch.addArea("Malviya Nagar");
    sch.addArea("Vaishali Nagar");
    sch.addArea("Mansarovar");
    sch.addArea("C-Scheme");
    sch.addArea("Jagatpura");
    sch.configureSlot(0, 0, "10:00-12:00", 2);   // Malviya Nagar
    sch.configureSlot(1, 1, "12:00-14:00", 2);   // Vaishali Nagar
    sch.configureSlot(2, 2, "14:00-16:00", 1);   // Mansarovar
    sch.configureSlot(3, 0, "16:00-18:00", 1);   // Malviya Nagar (2nd slot)
    sch.addRequest("Ravi Sharma",   "Headphones",    0);
    sch.addRequest("Anita Verma",   "Shoes",         0);
    sch.addRequest("Mohit Jain",    "Mixer Grinder", 0);
    sch.addRequest("Pooja Singh",   "Kurti",         1);
    sch.addRequest("Karan Mehta",   "Backpack",      2);
    sch.addRequest("Sneha Gupta",   "Mobile Cover",  2);
    sch.addRequest("Vikas Yadav",   "Water Bottle",  4);   // no slot for Jagatpura
    cout << "Demo data loaded: 5 areas, 4 slots and 7 requests.\n";
}

void runMenu(Scheduler& sch) {
    char customer[40], product[40], areaName[AREA_NAME_SIZE];
    int choice;
    do {
        cout << "\n====== RETURN PICKUP SCHEDULER ======\n"
             << "1. Add a return request\n"
             << "2. Schedule all pending requests\n"
             << "3. Show pickup schedule\n"
             << "4. Show unscheduled requests\n"
             << "5. Show slots\n"
             << "6. Show area list\n"
             << "7. Add a new area\n"
             << "0. Exit\n";
        choice = readInt("Your choice: ");
        try {
            switch (choice) {
            case 1: {
                sch.printAreas();
                readLine("Customer name: ", customer, 40);
                readLine("Product to return: ", product, 40);
                int a = readInt("Area number from the list: ");
                int id = sch.addRequest(customer, product, a - 1);
                cout << "Request #" << id << " added.\n";
                break;
            }
            case 2: {
                int n = sch.scheduleAll();
                cout << n << " request(s) scheduled.\n";
                break;
            }
            case 3: sch.printSchedule();    break;
            case 4: sch.printUnscheduled(); break;
            case 5: sch.printSlots();       break;
            case 6: sch.printAreas();       break;
            case 7: {
                readLine("New area name: ", areaName, AREA_NAME_SIZE);
                int idx = sch.addArea(areaName);
                cout << "Area added as number " << (idx + 1) << ".\n";
                break;
            }
            case 0: cout << "Goodbye!\n";   break;
            default: cout << "Please choose 0 to 7.\n";
            }
        } catch (const SchedulerException& e) {
            cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
}

int main() {
    try {
        cout << "Reverse Logistics Return Pickup Scheduler\n"
             << "1. Quick demo (ready-made data)\n"
             << "2. Enter my own areas and slots\n";
        int mode = readInt("Your choice: ");

        if (mode == 1) {
            Scheduler sch(4, 10);
            loadDemo(sch);
            runMenu(sch);
        } else {
            int slotsN, reqN, areasN;
            slotsN = readInt("How many pickup slots? ");
            reqN   = readInt("Maximum number of return requests? ");
            while (slotsN <= 0 || reqN <= 0) {
                cout << "Both numbers must be at least 1.\n";
                slotsN = readInt("How many pickup slots? ");
                reqN   = readInt("Maximum number of return requests? ");
            }
            Scheduler sch(slotsN, reqN);

            // User defines the areas
            areasN = readInt("How many areas do you want to enter now? ");
            while (areasN <= 0) {
                cout << "Enter at least 1 area.\n";
                areasN = readInt("How many areas do you want to enter now? ");
            }
            for (int i = 0; i < areasN; i++) {
                bool ok = false;
                while (!ok) {
                    char name[AREA_NAME_SIZE];
                    cout << "Area " << (i + 1) << " of " << areasN << "\n";
                    readLine("Area name: ", name, AREA_NAME_SIZE);
                    try {
                        sch.addArea(name);
                        ok = true;
                    } catch (const SchedulerException& e) {
                        cout << "Error: " << e.what() << " Try again.\n";
                    }
                }
            }

            // Slots
            sch.printAreas();
            for (int i = 0; i < slotsN; i++) {
                bool ok = false;
                while (!ok) {
                    cout << "\n-- Slot " << (i + 1) << " --\n";
                    char t[20];
                    int a = readInt("Area number from the list: ");
                    readLine("Time (e.g. 10:00-12:00): ", t, 20);
                    int c = readInt("Capacity (how many pickups): ");
                    try {
                        sch.configureSlot(i, a - 1, t, c);
                        ok = true;
                    } catch (const SchedulerException& e) {
                        cout << "Error: " << e.what() << " Please enter this slot again.\n";
                    }
                }
            }
            runMenu(sch);
        }
    } catch (const InputEnded&) {
        cout << "\nInput ended. Exiting.\n";
    }
    return 0;
}
