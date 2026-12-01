
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <cctype>
#include "Vehicle.h"

using namespace std;

const string VEHICLE_FILE = "vehicles.txt";
const string TRANSACTION_FILE = "transactions.txt";
const int SPEED_LIMIT = 80;

// ---------- INPUT HELPERS ----------

string readText(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;
        getline(cin, value);

        size_t first = value.find_first_not_of(" \t");
        size_t last = value.find_last_not_of(" \t");

        if (first == string::npos) {
            cout << "Input cannot be empty!\n";
            continue;
        }

        value = value.substr(first, last - first + 1);

        if (value.find('|') != string::npos) {
            cout << "Special character | is not allowed!\n";
            continue;
        }

        return value;
    }
}

int readNumber(const string& prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin, input);

        stringstream ss(input);
        int number;
        char extra;

        if (ss >> number && !(ss >> extra)) {
            return number;
        }

        cout << "Please enter a valid number!\n";
    }
}

string normalizeRegistration(string reg) {
    transform(reg.begin(), reg.end(), reg.begin(),
        [](unsigned char c) {
            return static_cast<char>(toupper(c));
        });
    return reg;
}

string normalizeType(string type) {
    transform(type.begin(), type.end(), type.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });

    if (type == "car") return "Car";
    if (type == "bike") return "Bike";
    if (type == "bus") return "Bus";
    if (type == "truck") return "Truck";

    return "";
}

// ---------- VEHICLE DATA ----------

const Vehicle* findVehicle(
    const vector<Vehicle>& vehicles,
    const string& reg
) {
    for (const auto& vehicle : vehicles) {
        if (vehicle.getRegistrationNumber() == reg) {
            return &vehicle;
        }
    }

    return nullptr;
}

bool saveVehicle(const Vehicle& vehicle) {
    ofstream file(VEHICLE_FILE, ios::app);

    if (!file) {
        cout << "Unable to save vehicle data!\n";
        return false;
    }

    file << vehicle.getRegistrationNumber() << '|'
         << vehicle.getOwnerName() << '|'
         << vehicle.getVehicleType() << '\n';

    return true;
}

void loadVehicles(vector<Vehicle>& vehicles) {
    ifstream file(VEHICLE_FILE);
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string reg, owner, type;

        getline(ss, reg, '|');
        getline(ss, owner, '|');
        getline(ss, type, '|');

        if (!reg.empty() && !owner.empty() && !type.empty()
            && !findVehicle(vehicles, reg)) {
            vehicles.emplace_back(reg, owner, type);
        }
    }
}

// ---------- TRANSACTION DATA ----------

string getTimestamp() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    stringstream ss;
    ss << put_time(localTime, "%Y-%m-%d %H:%M:%S");

    return ss.str();
}

bool saveTransaction(
    const string& reg,
    const string& event,
    double amount,
    int speed = 0
) {
    ofstream file(TRANSACTION_FILE, ios::app);

    if (!file) {
        cout << "Unable to save transaction!\n";
        return false;
    }

    file << getTimestamp() << '|'
         << reg << '|'
         << event << '|'
         << fixed << setprecision(2) << amount << '|'
         << speed << '\n';

    return true;
}

void loadActiveVehicles(unordered_set<string>& active) {
    ifstream file(TRANSACTION_FILE);
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string timestamp, reg, event;

        getline(ss, timestamp, '|');
        getline(ss, reg, '|');
        getline(ss, event, '|');

        if (event == "ENTRY") {
            active.insert(reg);
        }
        else if (event == "EXIT") {
            active.erase(reg);
        }
    }
}

// ---------- TOLL CALCULATION ----------

int calculateToll(const string& type) {
    if (type == "Bike") return 20;
    if (type == "Car") return 50;
    if (type == "Bus") return 100;
    if (type == "Truck") return 150;

    return -1;
}

// ---------- FEATURES ----------

void registerVehicle(vector<Vehicle>& vehicles) {
    string reg = normalizeRegistration(
        readText("Registration Number: ")
    );

    if (findVehicle(vehicles, reg)) {
        cout << "Error: Vehicle already registered!\n";
        return;
    }

    string owner = readText("Owner Name: ");
    string type = normalizeType(
        readText("Vehicle Type (Car/Bike/Bus/Truck): ")
    );

    if (type.empty()) {
        cout << "Invalid vehicle type!\n";
        return;
    }

    Vehicle vehicle(reg, owner, type);

    if (saveVehicle(vehicle)) {
        vehicles.push_back(vehicle);
        cout << "\nVehicle registered successfully!\n";
        vehicle.displayDetails();
    }
}

void tollCalculation(const vector<Vehicle>& vehicles) {
    string reg = normalizeRegistration(
        readText("Enter Registration Number: ")
    );

    const Vehicle* vehicle = findVehicle(vehicles, reg);

    if (!vehicle) {
        cout << "Vehicle not found!\n";
        return;
    }

    int toll = calculateToll(vehicle->getVehicleType());

    cout << "\n--------- TOLL DETAILS ---------\n";
    cout << "Registration: " << reg << '\n';
    cout << "Vehicle Type: " << vehicle->getVehicleType() << '\n';
    cout << "Toll Amount: Rs. " << toll << '\n';
    cout << "--------------------------------\n";
}

void recordEntryExit(
    const vector<Vehicle>& vehicles,
    unordered_set<string>& active
) {
    string reg = normalizeRegistration(
        readText("Enter Registration Number: ")
    );

    const Vehicle* vehicle = findVehicle(vehicles, reg);

    if (!vehicle) {
        cout << "Vehicle not found! Register it first.\n";
        return;
    }

    cout << "1. Vehicle Entry\n";
    cout << "2. Vehicle Exit\n";

    int choice = readNumber("Select action: ");

    if (choice == 1) {
        if (active.count(reg)) {
            cout << "Vehicle is already inside the highway!\n";
            return;
        }

        if (saveTransaction(reg, "ENTRY", 0)) {
            active.insert(reg);
            cout << "Vehicle entry recorded successfully!\n";
        }
    }
    else if (choice == 2) {
        if (!active.count(reg)) {
            cout << "Vehicle entry record not found!\n";
            return;
        }

        int toll = calculateToll(vehicle->getVehicleType());

        if (saveTransaction(reg, "EXIT", toll)) {
            active.erase(reg);
            cout << "\nVehicle exit recorded!\n";
            cout << "Toll charged: Rs. " << toll << '\n';
        }
    }
    else {
        cout << "Invalid selection!\n";
    }
}

void checkSpeedViolation() {
    string reg = normalizeRegistration(
        readText("Enter Registration Number: ")
    );

    int speed = readNumber("Enter vehicle speed (km/h): ");

    if (speed < 0) {
        cout << "Speed cannot be negative!\n";
        return;
    }

    cout << "\nSpeed Limit: " << SPEED_LIMIT << " km/h\n";
    cout << "Vehicle Speed: " << speed << " km/h\n";

    if (speed <= SPEED_LIMIT) {
        cout << "No speed violation detected!\n";
        return;
    }

    int fine = 500 + (speed - SPEED_LIMIT) * 20;

    cout << "SPEED VIOLATION DETECTED!\n";
    cout << "Fine Amount: Rs. " << fine << '\n';

    saveTransaction(reg, "VIOLATION", fine, speed);
}

void searchVehicle(const vector<Vehicle>& vehicles) {
    string reg = normalizeRegistration(
        readText("Enter Registration Number: ")
    );

    const Vehicle* vehicle = findVehicle(vehicles, reg);

    if (vehicle) {
        vehicle->displayDetails();
    }
    else {
        cout << "Vehicle not found!\n";
    }
}

void viewReports(
    const vector<Vehicle>& vehicles,
    const unordered_set<string>& active
) {
    ifstream file(TRANSACTION_FILE);

    string line;
    int entries = 0, exits = 0, violations = 0;
    double tollRevenue = 0, fineRevenue = 0;

    while (getline(file, line)) {
        stringstream ss(line);
        string timestamp, reg, event, amountText, speedText;

        getline(ss, timestamp, '|');
        getline(ss, reg, '|');
        getline(ss, event, '|');
        getline(ss, amountText, '|');
        getline(ss, speedText, '|');

        double amount = 0;
        try {
            amount = stod(amountText);
        }
        catch (...) {
            continue;
        }

        if (event == "ENTRY") entries++;
        else if (event == "EXIT") {
            exits++;
            tollRevenue += amount;
        }
        else if (event == "VIOLATION") {
            violations++;
            fineRevenue += amount;
        }
    }

    cout << "\n========== HIGHWAY REPORT ==========\n";
    cout << "Registered Vehicles : " << vehicles.size() << '\n';
    cout << "Vehicles Currently Inside: " << active.size() << '\n';
    cout << "Total Entries       : " << entries << '\n';
    cout << "Total Exits         : " << exits << '\n';
    cout << "Speed Violations    : " << violations << '\n';
    cout << "Toll Revenue        : Rs. "
         << fixed << setprecision(2) << tollRevenue << '\n';
    cout << "Fine Revenue        : Rs. "
         << fixed << setprecision(2) << fineRevenue << '\n';
    cout << "Total Revenue       : Rs. "
         << tollRevenue + fineRevenue << '\n';
    cout << "====================================\n";
}

// ---------- MAIN MENU ----------

void showMenu() {
    cout << "\n========================================\n";
    cout << " HIGHWAY TOLL & TRAFFIC MANAGEMENT\n";
    cout << "========================================\n";
    cout << "1. Register Vehicle\n";
    cout << "2. Calculate Toll\n";
    cout << "3. Record Vehicle Entry/Exit\n";
    cout << "4. Check Speed Violation\n";
    cout << "5. Search Vehicle\n";
    cout << "6. View Reports\n";
    cout << "7. Exit\n";
    cout << "========================================\n";
}

int main() {
    vector<Vehicle> vehicles;
    unordered_set<string> activeVehicles;

    loadVehicles(vehicles);
    loadActiveVehicles(activeVehicles);

    cout << "\nWelcome to Highway Management System!\n";
    cout << "Registered vehicles loaded: "
         << vehicles.size() << '\n';

    while (true) {
        showMenu();

        int choice = readNumber("Enter your choice: ");

        switch (choice) {
            case 1:
                registerVehicle(vehicles);
                break;

            case 2:
                tollCalculation(vehicles);
                break;

            case 3:
                recordEntryExit(vehicles, activeVehicles);
                break;

            case 4:
                checkSpeedViolation();
                break;

            case 5:
                searchVehicle(vehicles);
                break;

            case 6:
                viewReports(vehicles, activeVehicles);
                break;

            case 7:
                cout << "Thank you for using Highway Management System!\n";
                return 0;

            default:
                cout << "Invalid choice! Choose between 1 and 7.\n";
        }
    }
}
