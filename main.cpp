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

int main() {
    return 0;
}