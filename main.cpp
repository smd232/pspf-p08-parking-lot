#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const int LEVELS = 3;
const int SLOTS = 10;
const int MAX_WAIT = 20;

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

int main() {
    return 0;
}