#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const int LEVELS = 3;
const int SLOTS = 10;
const int MAX_WAIT = 20;

const int CAR_RATE = 100;    // Rs per started hour
const int CAR_CAP = 500;     // max Rs per day
const int BIKE_RATE = 50;
const int BIKE_CAP = 250;
const int FREE_MIN = 30;     // T1: free minutes

struct Ticket {
    bool occupied;
    int ticketNo;
    char plate[15];
    char type;        // 'C' car, 'B' bike
    long entryMin;
};

struct Waiting {
    char plate[15];
    char type;
};

Ticket lot[LEVELS][SLOTS];
Waiting waitList[MAX_WAIT];

int front = 0, waitCount = 0;
int nextTicket = 1;     // number given to the next ticket

// ===== MARYAM: slots and queue =====
int calculateFee(long minutes, char type) {
    int rate = CAR_RATE;
    int cap = CAR_CAP;
    if (type == 'B') {
        rate = BIKE_RATE;
        cap = BIKE_CAP;
    }

    if (minutes <= FREE_MIN)            // T1: short stay is free
        return 0;

    long days = minutes / 1440;         // full days
    long rest = minutes % 1440;         // leftover minutes
    long hours = (rest + 59) / 60;      // round up to started hours

    long lastPart = hours * rate;
    if (lastPart > cap)                 // T2: daily cap
        lastPart = cap;

    return days * cap + lastPart;
}

void initLot() {
    for (int l = 0; l < LEVELS; l++) {
        for (int s = 0; s < SLOTS; s++) {
            lot[l][s].occupied = false;
            lot[l][s].ticketNo = 0;
            lot[l][s].plate[0] = '\0';
            lot[l][s].type = ' ';
            lot[l][s].entryMin = 0;
        }
    }
}

bool findFreeSlot(int &level, int &slot) { //& lets the function change your variable, not a copy
    for (int l = 0; l < LEVELS; l++) {
        for (int s = 0; s < SLOTS; s++) {
            if (!lot[l][s].occupied) {
                level = l;
                slot = s;
                return true;     // found one, stop here
            }
        }
    }
    return false;                // lot is full
}

bool findVehicle(const char plate[], int &level, int &slot) {
    for (int l = 0; l < LEVELS; l++) {
        for (int s = 0; s < SLOTS; s++) {
            if (lot[l][s].occupied && strcmp(lot[l][s].plate, plate) == 0) {
                level = l;
                slot = s;
                return true;     // found it
            }
        }
    }
    return false;                // plate is not in the lot
}

bool parkVehicle(const char plate[], char type, long entryMin) {
    int level, slot;
    if (!findFreeSlot(level, slot))
        return false;                    // lot is full

    lot[level][slot].occupied = true;
    lot[level][slot].ticketNo = nextTicket;
    strncpy(lot[level][slot].plate, plate, 14);
    lot[level][slot].plate[14] = '\0';
    lot[level][slot].type = type;
    lot[level][slot].entryMin = entryMin;

    nextTicket++;                        // next car gets a new number
    return true;
}

bool enqueue(const char plate[], char type) {
    if (waitCount == MAX_WAIT)
        return false;                         // line is full

    int pos = (front + waitCount) % MAX_WAIT; // first empty place at the back
    strncpy(waitList[pos].plate, plate, 14);
    waitList[pos].plate[14] = '\0';
    waitList[pos].type = type;

    waitCount++;
    return true;
}

bool dequeue(Waiting &w) {
    if (waitCount == 0)
        return false;                         // nobody is waiting

    w = waitList[front];                      // copy the first vehicle out
    front = (front + 1) % MAX_WAIT;           // move the front forward
    waitCount--;
    return true;
}

// ===== YUMNA: SHOW PARKING OCCUPANCY =====
void showOccupancy() {
    int occupied, freeSlots;

    cout << "\n===== PARKING LOT OCCUPANCY =====\n";

    for (int l = 0; l < LEVELS; l++) {
        occupied = 0;
        freeSlots = 0;

        for (int s = 0; s < SLOTS; s++) {
            if (lot[l][s].occupied) {
                occupied++;
            }
            else {
                freeSlots++;
            }
        }

        cout << "\nLevel " << l + 1 << endl;
        cout << "Occupied slots: " << occupied << endl;
        cout << "Free slots: " << freeSlots << endl;
        cout << "Total slots: " << SLOTS << endl;
    }
}


// ===== YUMNA: SAVE PARKING AND WAITING DATA =====
void saveData() {
    ofstream parkedFile("parked.txt");
    ofstream waitingFile("waiting.txt");

    if (!parkedFile || !waitingFile) {
        cout << "Error opening files for saving data!\n";
        return;
    }

    // Save all occupied parking slots
    for (int l = 0; l < LEVELS; l++) {
        for (int s = 0; s < SLOTS; s++) {
            if (lot[l][s].occupied) {
                parkedFile << l << ","
                           << s << ","
                           << lot[l][s].ticketNo << ","
                           << lot[l][s].plate << ","
                           << lot[l][s].type << ","
                           << lot[l][s].entryMin << endl;
            }
        }
    }

    // Save waiting vehicles in FIFO order
    for (int i = 0; i < waitCount; i++) {
        int pos = (front + i) % MAX_WAIT;

        waitingFile << waitList[pos].plate << ","
                    << waitList[pos].type << endl;
    }

    parkedFile.close();
    waitingFile.close();

    cout << "Parking and waiting data saved successfully!\n";
}


int main() {
   
}