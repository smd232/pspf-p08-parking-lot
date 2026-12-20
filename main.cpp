#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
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
bool exitVehicle(const char plate[], long exitMin) {
    int level, slot;

    // Find the vehicle in the parking lot
    if (!findVehicle(plate, level, slot)) {
        cout << "Vehicle not found in the parking lot!\n";
        return false;
    }

    long entryMin = lot[level][slot].entryMin;

    // Validate exit time
    if (exitMin < entryMin) {
        cout << "Invalid exit time! Exit cannot be before entry.\n";
        return false;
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
    if (historyFile) {
        historyFile << ticketNo << ","
                    << plate << ","
                    << type << ","
                    << entryMin << ","
                    << exitMin << ","
                    << fee << endl;
        historyFile.close();
    } else {
        cout << "Error saving parking history!\n";
    }

    // Free the parking slot (always, even if history failed)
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
             << " assigned to Level " << level
             << ", Slot " << slot << endl;
    }

    return true;
}

// ===== MARYAM: menu helpers =====

int readInt(const char prompt[], int lo, int hi) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) {
            cin.ignore(1000, '\n');
            return v;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, try again." << endl;
    }
}

void readPlate(char plate[]) {
    while (true) {
        cout << "Plate number (max 14 characters): ";
        cin.getline(plate, 15);
        if (cin.fail()) {                      // too long
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Too long, try again." << endl;
        } else if (strlen(plate) == 0) {
            cout << "Plate cannot be empty." << endl;
        } else if (strchr(plate, ',') != NULL) {
            cout << "Plate cannot contain a comma." << endl;
        } else {
            return;
        }
    }
}

char readType() {
    char t;
    while (true) {
        cout << "Vehicle type (C = car, B = bike): ";
        cin >> t;
        cin.ignore(1000, '\n');
        t = toupper(t);
        if (t == 'C' || t == 'B') return t;
        cout << "Only C or B allowed." << endl;
    }
}

long readTime() {
    int day = readInt("Day number (0 or more): ", 0, 100000);
    int hour = readInt("Hour (0-23): ", 0, 23);
    int min = readInt("Minute (0-59): ", 0, 59);
    return (long)day * 1440 + hour * 60 + min;
}

bool plateExists(const char plate[]) {
    int l, s;
    if (findVehicle(plate, l, s)) return true;     // already parked?
    for (int i = 0; i < waitCount; i++) {          // already waiting?
        int pos = (front + i) % MAX_WAIT;
        if (strcmp(waitList[pos].plate, plate) == 0) return true;
    }
    return false;
}

int main() {
    loadData();

    int choice;
    do {
        cout << "\n===== PARKING LOT =====" << endl;
        cout << "1. Vehicle entry" << endl;
        cout << "2. Vehicle exit" << endl;
        cout << "3. Show occupancy" << endl;
        cout << "4. Quit" << endl;
        choice = readInt("Choose (1-4): ", 1, 4);

        if (choice == 1) {
            char plate[15];
            readPlate(plate);
            if (plateExists(plate)) {
                cout << "This vehicle is already parked or waiting." << endl;
            } else {
                char type = readType();
                long entry = readTime();
                if (parkVehicle(plate, type, entry)) {
                    int l, s;
                    findVehicle(plate, l, s);
                    cout << "Parked at level " << l << ", slot " << s
                         << ", ticket " << lot[l][s].ticketNo << endl;
                } else if (enqueue(plate, type)) {
                    cout << "Lot full. Added to the waiting list." << endl;
                } else {
                    cout << "No space: lot and waiting list are full." << endl;
                }
                saveData();
            }
        }
        else if (choice == 2) {
            char plate[15];
            readPlate(plate);
            long exitTime = readTime();
            exitVehicle(plate, exitTime);   // prints its own errors
            saveData();
        }
        else if (choice == 3) {
            showOccupancy();
        }
    } while (choice != 4);

    saveData();
    cout << "Goodbye!" << endl;
    return 0;
}