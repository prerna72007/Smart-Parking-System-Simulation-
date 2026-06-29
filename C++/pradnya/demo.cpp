#include <iostream>
#include <string>
using namespace std;

// ── RATES per hour ──────────────────────────────────────
double twoWheelerRate = 30.0;
double carRate        = 60.0;
double truckRate      = 120.0;

// ── SLOT STORAGE ────────────────────────────────────────

bool   isOccupied[3][5];
string plateStored[3][5];
int    entryHour[3][5];
int    entryMin[3][5];

// Slot counts: 5 two-wheeler, 4 car, 3 truck
int slotCount[3] = {5, 4, 3};

// Total revenue and vehicles served
double totalRevenue = 0;
int    totalServed  = 0;

// ── GET CURRENT HOUR & MINUTE ───────────────────────────
int getCurrentHour()
{
    time_t t = time(0);
    t += 19800; // add IST offset (+5h 30min)
    struct tm* now = gmtime(&t);
    return now->tm_hour;
}

int getCurrentMin()
{
    time_t t = time(0);
    t += 19800;
    struct tm* now = gmtime(&t);
    return now->tm_min;
}

string getCurrentTimeStr()
{
    time_t t = time(0);
    t += 19800;
    struct tm* now = gmtime(&t);
    char buf[40];
    sprintf(buf, "%02d/%02d/%04d  %02d:%02d",
        now->tm_mday, now->tm_mon+1, now->tm_year+1900,
        now->tm_hour, now->tm_min);
    return string(buf);
}

// ── INITIALISE ALL SLOTS TO EMPTY ───────────────────────
void setupSlots()
{
    for (int type = 0; type < 3; type++)
    {
        for (int slot = 0; slot < 5; slot++)
        {
            isOccupied[type][slot] = false;
            plateStored[type][slot] = "";
            entryHour[type][slot] = 0;
            entryMin[type][slot]  = 0;
        }
    }
}

// ── SLOT ID: W0, C1, T2 etc ─────────────────────────────
string getSlotID(int type, int slot)
{
    string prefix = "";
    if (type == 0) prefix = "W";
    if (type == 1) prefix = "C";
    if (type == 2) prefix = "T";
    return prefix + to_string(slot);
}

// ── GET TYPE NAME ────────────────────────────────────────
string getTypeName(int type)
{
    if (type == 0) return "2-Wheeler";
    if (type == 1) return "Car";
    return "Truck";
}

// ── GET RATE ─────────────────────────────────────────────
double getRate(int type)
{
    if (type == 0) return twoWheelerRate;
    if (type == 1) return carRate;
    return truckRate;
}

// ── SHOW MENU ────────────────────────────────────────────
void showMenu()
{
    cout << "  +============================================+" << endl;
    cout << "  |      SMART PARKING SYSTEM        |" << endl;
    cout << "  +============================================+" << endl;
    cout << "    1. Vehicle Entry        " << endl;
    cout << "    2. Vehicle Exit         " << endl;
    cout << "    3. View Slot Status     " << endl;
    cout << "    4. View Parked Vehicles  " << endl;
    cout << "    5. View Statistics       " << endl;
    cout << "    6. Exit                  " << endl;
    cout << "  Your choice: ";
}

// ── VEHICLE ENTRY ────────────────────────────────────────
void vehicleEntry()
{
    // Step 1: Get license plate
    string plate;
    cout << "\n  Enter License Plate: ";
    cin  >> plate;

    // Step 2: Choose vehicle type
    cout << "\n  Select Vehicle Type:" << endl;
    cout << "  1. 2-Wheeler  (Rs.30/hr)" << endl;
    cout << "  2. Car        (Rs.60/hr)" << endl;
    cout << "  3. Truck      (Rs.120/hr)" << endl;
    cout << "  Your choice: ";
    int choice;
    cin  >> choice;

  
    int type = choice - 1;
    if (type < 0 || type > 2) type = 1; // default = car

    //  Find a free slot for this vehicle type
    int freeSlot = -1; // -1 means no free slot found yet

    for (int s = 0; s < slotCount[type]; s++)
    {
        if (isOccupied[type][s] == false)
        {
            freeSlot = s;
            break; // found one, stop searching
        }
    }

    //  If no slot found, show error
    if (freeSlot == -1)
    {
        cout << "\n  Sorry! No " << getTypeName(type) << " slots available." << endl;
        return;
    }

    //  Park the vehicle
    isOccupied[type][freeSlot]  = true;
    plateStored[type][freeSlot] = plate;
    entryHour[type][freeSlot]   = getCurrentHour();
    entryMin[type][freeSlot]    = getCurrentMin();

    //  Show receipt
    cout << "  +============================================+" << endl;
    cout << "  |     Vehicle Parked Successfully!        |" << endl;
    cout << "  +============================================+" << endl;
    cout << "  | Plate   : " << plate                        << endl;
    cout << "  | Type    : " << getTypeName(type)            << endl;
    cout << "  | Slot    : " << getSlotID(type, freeSlot)    << endl;
    cout << "  | Time    : " << getCurrentTimeStr()           << endl;
    cout << "  | Rate    : Rs." << getRate(type) << "/hr"    << endl;
 
}

// ── VEHICLE EXIT ─────────────────────────────────────────
void vehicleExit()
{
    // Step 1: Get plate to search for
    string plate;
    cout << "\n  Enter License Plate to exit: ";
    cin  >> plate;

    // Step 2: Search all slots for this plate
    int foundType = -1;
    int foundSlot = -1;

    for (int type = 0; type < 3; type++)
    {
        for (int slot = 0; slot < slotCount[type]; slot++)
        {
            if (isOccupied[type][slot] == true &&
                plateStored[type][slot] == plate)
            {
                foundType = type;
                foundSlot = slot;
            }
        }
    }

    // If not found, show error
    if (foundType == -1)
    {
        cout << "\n  Vehicle '" << plate << "' not found!" << endl;
        return;
    }

    // Calculate time parked
    int exitHour = getCurrentHour();
    int exitMin  = getCurrentMin();

    int startMin = entryHour[foundType][foundSlot] * 60
                 + entryMin[foundType][foundSlot];
    int endMin   = exitHour * 60 + exitMin;
    int diffMin  = endMin - startMin;
    if (diffMin < 0) diffMin += 24 * 60; // handle midnight crossing

    // Convert minutes to hours (round up, minimum 1 hour)
    int hours = diffMin / 60;
    if (diffMin % 60 > 0) hours++; // round up partial hour
    if (hours < 1) hours = 1;       // minimum 1 hour

    // Ask if user wants to simulate hours (for testing)
    cout << "\n  Actual minutes parked : " << diffMin << " min" << endl;
    cout << "  Enter hours to simulate (0 = use real time): ";
    int simHours;
    cin  >> simHours;
    if (simHours > 0) hours = simHours;

    // Calculate fee
    double fee = hours * getRate(foundType);
    cout << "  +============================================+" << endl;
    cout << "  |         Vehicle Exit Details             |" << endl;
    cout << "  +============================================+" << endl;
    cout << "  | Plate    : " << plate                       << endl;
    cout << "  | Slot     : " << getSlotID(foundType, foundSlot) << endl;
    cout << "  | Type     : " << getTypeName(foundType)      << endl;
    cout << "  | Entry    : " << entryHour[foundType][foundSlot]
         << ":" << entryMin[foundType][foundSlot] << endl;
    cout << "  | Exit     : " << exitHour << ":" << exitMin  << endl;
    cout << "  | Hours    : " << hours << " hr(s)"           << endl;
    cout << "  | Rate     : Rs." << getRate(foundType) << "/hr" << endl;
    cout << "  +------------------------------------------+" << endl;
    cout << "  | Fee      : Rs." << fee                      << endl;
    cout << "  +------------------------------------------+" << endl;

    // Update statistics and free the slot
    totalRevenue += fee;
    totalServed  += 1;

    isOccupied[foundType][foundSlot]  = false;
    plateStored[foundType][foundSlot] = "";
    entryHour[foundType][foundSlot]   = 0;
    entryMin[foundType][foundSlot]    = 0;
}

// ── SHOW SLOT STATUS ─────────────────────────────────────
void showSlots()
{
    cout << "\n  Time (IST): " << getCurrentTimeStr() << endl;
   
    cout << "  |          PARKING LOT STATUS                |" << endl;
 

    string labels[3] = {"2-Wheeler", "Car      ", "Truck    "};

    for (int type = 0; type < 3; type++)
    {
        int freeCount = 0;
        cout << "  | " << labels[type] << " : ";

        for (int slot = 0; slot < slotCount[type]; slot++)
        {
            if (isOccupied[type][slot] == true)
            {
                cout << "[" << getSlotID(type, slot) << ":XX]";
            }
            else
            {
                cout << "[" << getSlotID(type, slot) << ":  ]";
                freeCount++;
            }
        }

        // Padding for shorter rows
        for (int p = slotCount[type]; p < 5; p++) cout << "       ";

        cout << " Free:" << freeCount << "/" << slotCount[type] << " |" << endl;
    }


    cout << "  [XX] = Occupied    [  ] = Free" << endl;
}

// ── SHOW PARKED VEHICLES ─────────────────────────────────
void showParked()
{
    cout << "  +============================================+" << endl;
    cout << "  |       CURRENTLY PARKED VEHICLES            |" << endl;
    cout << "  +============================================+" << endl;

    bool anyFound = false;

    for (int type = 0; type < 3; type++)
    {
        for (int slot = 0; slot < slotCount[type]; slot++)
        {
            if (isOccupied[type][slot] == true)
            {
                cout << "  | Slot: " << getSlotID(type, slot)
                     << "  Plate: " << plateStored[type][slot]
                     << "  Type: "  << getTypeName(type)
                     << "  Entry: " << entryHour[type][slot]
                     << ":" << entryMin[type][slot]
                     << endl;
                anyFound = true;
            }
        }
    }

    if (anyFound == false)
    {
        cout << "  |     No vehicles currently parked.          |" << endl;
    }

    cout << "  +============================================+" << endl;
}

// ── SHOW STATISTICS ──────────────────────────────────────
void showStats()
{
    cout << "\n  +============================================+" << endl;
    cout << "  |           PARKING STATISTICS               |" << endl;
    cout << "  +============================================+" << endl;
    cout << "  | Vehicles Served : " << totalServed            << endl;
    cout << "  | Total Revenue   : Rs." << totalRevenue        << endl;
    cout << "  +============================================+" << endl;

    cout << "\n  Rate Reference:" << endl;
    cout << "  +----------+---------+------+-------+--------+" << endl;
    cout << "  | Vehicle  | Rate/hr | 1 hr | 3 hrs | 8 hrs  |" << endl;
    cout << "  +----------+---------+------+-------+--------+" << endl;
    cout << "  | 2-Wheeler| Rs.30   |Rs.30 | Rs.90 | Rs.240 |" << endl;
    cout << "  | Car      | Rs.60   |Rs.60 |Rs.180 | Rs.480 |" << endl;
    cout << "  | Truck    | Rs.120  |Rs.120|Rs.360 | Rs.960 |" << endl;
    cout << "  +----------+---------+------+-------+--------+" << endl;
}

// ── MAIN FUNCTION ────────────────────────────────────────
int main()
{
    setupSlots();

    int choice;

    cout << "Welcome to Smart Parking System" << endl;
    cout << "Time (IST): " << getCurrentTimeStr() << endl;

    do
    {
        showMenu();
        cin >> choice;

        if (choice == 1)
            vehicleEntry();
        else if (choice == 2)
            vehicleExit();
        else if (choice == 3)
            showSlots();
        else if (choice == 4)
            showParked();
        else if (choice == 5)
            showStats();
        else if (choice == 6)
            cout << "\nThank you! Goodbye.\n";
        else
            cout << "\nInvalid choice.\n";

    } while (choice != 6);

    return 0;
}