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

        cout << "\nLevel " << l << endl;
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
}


// ===== YUMNA: LOAD PARKING AND WAITING DATA =====
void loadData() {
    initLot();

    front = 0;
    waitCount = 0;
    nextTicket = 1;

    ifstream parkedFile("parked.txt");
    ifstream waitingFile("waiting.txt");

    // Load parked vehicles
    if (parkedFile) {
        int level, slot, ticketNo;
        char plate[15], type;
        long entryMin;

        while (parkedFile >> level) {
            parkedFile.ignore(1, ',');

            if (!(parkedFile >> slot)) break;
            parkedFile.ignore(1, ',');

            if (!(parkedFile >> ticketNo)) break;
            parkedFile.ignore(1, ',');

            parkedFile.getline(plate, 15, ',');

            if (!parkedFile.get(type)) break;
            parkedFile.ignore(1, ',');

            if (!(parkedFile >> entryMin)) break;
            parkedFile.ignore(1000, '\n');

            if (level >= 0 && level < LEVELS &&
                slot >= 0 && slot < SLOTS) {

                lot[level][slot].occupied = true;
                lot[level][slot].ticketNo = ticketNo;
                strcpy(lot[level][slot].plate, plate);
                lot[level][slot].type = type;
                lot[level][slot].entryMin = entryMin;

                if (ticketNo >= nextTicket)
                    nextTicket = ticketNo + 1;
            }
        }

        parkedFile.close();
    }

    // Load waiting vehicles
    if (waitingFile) {
        char plate[15], type;

        while (waitingFile.getline(plate, 15, ',')) {
            if (!waitingFile.get(type)) break;
            waitingFile.ignore(1000, '\n');

            if (waitCount < MAX_WAIT) {
                enqueue(plate, type);
            }
        }

        waitingFile.close();
    }
}


// ===== YUMNA: VEHICLE EXIT =====
void exitVehicle() {
    char plate[15];
    int level, slot;
    long exitMin;

    cout << "\nEnter vehicle registration number: ";
    cin >> plate;

    // Find the vehicle in the parking lot
    if (!findVehicle(plate, level, slot)) {
        cout << "Vehicle not found in the parking lot!\n";
        return;
    }

    // Ask for exit time
    cout << "Enter exit time in minutes: ";
    cin >> exitMin;

    long entryMin = lot[level][slot].entryMin;

    // Validate exit time
    if (exitMin < entryMin) {
        cout << "Invalid exit time! Exit cannot be before entry.\n";
        return;
    }

    // Calculate parking duration and fee
    long duration = exitMin - entryMin;
    char type = lot[level][slot].type;
    int fee = calculateFee(duration, type);
    int ticketNo = lot[level][slot].ticketNo;

    // Display bill
    cout << "\n========== PARKING BILL ==========\n";
    cout << "Ticket Number: " << ticketNo << endl;
    cout << "Vehicle Number: " << plate << endl;
    cout << "Vehicle Type: " << type << endl;
    cout << "Parking Duration: " << duration << " minutes\n";
    cout << "Total Bill: Rs. " << fee << endl;
    cout << "==================================\n";

    // Save completed record in history.txt
    ofstream historyFile("history.txt", ios::app);

    if (!historyFile) {
        cout << "Error saving parking history!\n";
        return;
    }

    historyFile << ticketNo << ","
                << plate << ","
                << type << ","
                << entryMin << ","
                << exitMin << ","
                << fee << endl;

    historyFile.close();

    // Free the parking slot
    lot[level][slot].occupied = false;
    lot[level][slot].ticketNo = 0;
    lot[level][slot].plate[0] = '\0';
    lot[level][slot].type = ' ';
    lot[level][slot].entryMin = 0;

    cout << "\nParking slot released successfully!\n";

    // Give the freed slot to the first waiting vehicle
    Waiting w;

    if (dequeue(w)) {
        lot[level][slot].occupied = true;
        lot[level][slot].ticketNo = nextTicket++;
        strcpy(lot[level][slot].plate, w.plate);
        lot[level][slot].type = w.type;
        lot[level][slot].entryMin = exitMin;

        cout << "Waiting vehicle " << w.plate
             << " assigned to Level " << level + 1
             << ", Slot " << slot + 1 << endl;
    }

    // Save updated parking and waiting information
    saveData();
}

int main() {
   
}