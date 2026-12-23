#include <iostream>
#include <ctime>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <limits>
#include <cstdlib>

using namespace std;

class VehicleException : public exception {
private:
    string message;
public:
    VehicleException(string msg) {
        message = msg;
    }
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class Vehicle {
protected:
    string plateNumber;
    string vehicleType;
    double ratePerHour;
    time_t entryTime;
    time_t exitTime;
    int floorNumber;
    int slotNumber;
public:
    Vehicle(string plate, string type, double rate) {
        if (plate.length() < 4) {
            throw VehicleException("Plate number too short!");
        }
        plateNumber = plate;
        vehicleType = type;
        ratePerHour = rate;
        entryTime = time(0);
        floorNumber = -1;
        slotNumber = -1;
    }
    virtual ~Vehicle() {}
    virtual double calculateFare(double hours) = 0;
    void setLocation(int floor, int slot) {
        floorNumber = floor;
        slotNumber = slot;
    }
    int getFloor() const {
        return floorNumber;
    }
    int getSlot() const {
        return slotNumber;
    }
    string getPlate() const {
        return plateNumber;
    }
    string getType() const {
        return vehicleType;
    }
    double getRate() const {
        return ratePerHour;
    }
    void setExitTime() {
        exitTime = time(0);
    }
    double getDurationHours() {
        double seconds = difftime(exitTime, entryTime);
        double hours = seconds / 3600.0;
        if (hours <= 0) {
            hours = 1;
        }
        return ceil(hours);
    }
    void displayVehicleInfo() {
        cout << "\nVehicle Info\n";
        cout << "Plate: " << plateNumber << endl;
        cout << "Type: " << vehicleType << endl;
        cout << "Rate per Hour: Rs " << ratePerHour << endl;
        cout << "Floor: " << floorNumber + 1 << endl;
        cout << "Slot: " << slotNumber + 1 << endl;
    }
};

class SUV : public Vehicle {
public:
    SUV(string plate) : Vehicle(plate, "SUV", 120) {}
    double calculateFare(double hours) override {
        if (hours <= 2) {
            return hours * ratePerHour;
        } else if (hours <= 5) {
            return hours * ratePerHour * 1.10;
        } else {
            return hours * ratePerHour * 1.25;
        }
    }
};

class Sedan : public Vehicle {
public:
    Sedan(string plate) : Vehicle(plate, "Sedan", 80) {}
    double calculateFare(double hours) override {
        if (hours <= 3) {
            return hours * ratePerHour;
        } else {
            return hours * ratePerHour * 1.15;
        }
    }
};

class TwoWheeler : public Vehicle {
public:
    TwoWheeler(string plate) : Vehicle(plate, "TwoWheeler", 40) {}
    double calculateFare(double hours) override {
        return hours * ratePerHour;
    }
};

class VehicleFactory {
public:
    static Vehicle* createVehicle(int choice, string plate) {
        if (choice == 1) {
            return new SUV(plate);
        } else if (choice == 2) {
            return new Sedan(plate);
        } else if (choice == 3) {
            return new TwoWheeler(plate);
        } else {
            throw VehicleException("Invalid vehicle type selected!");
        }
    }
};

#define FLOORS 4
#define SLOTS_PER_FLOOR 15
#define VIP_SLOTS 2

class ParkingSlot {
private:
    bool occupied;
    bool vipSlot;
public:
    ParkingSlot(bool vip = false) {
        occupied = false;
        vipSlot = vip;
    }
    bool isOccupied() const {
        return occupied;
    }
    bool isVIP() const {
        return vipSlot;
    }
    void occupy() {
        occupied = true;
    }
    void free() {
        occupied = false;
    }
};

class ParkingGrid {
private:
    vector<vector<ParkingSlot>> grid;
public:
    ParkingGrid() {
        for (int i = 0; i < FLOORS; i++) {
            vector<ParkingSlot> floor;
            for (int j = 0; j < SLOTS_PER_FLOOR; j++) {
                if (j < VIP_SLOTS) {
                    floor.push_back(ParkingSlot(true));
                } else {
                    floor.push_back(ParkingSlot(false));
                }
            }
            grid.push_back(floor);
        }
    }
    bool parkVehicle(int &floorNo, int &slotNo, bool isVIP = false) {
        for (int i = 0; i < FLOORS; i++) {
            for (int j = 0; j < SLOTS_PER_FLOOR; j++) {
                if (!grid[i][j].isOccupied()) {
                    if (isVIP || !grid[i][j].isVIP()) {
                        grid[i][j].occupy();
                        floorNo = i;
                        slotNo = j;
                        return true;
                    }
                }
            }
        }
        return false;
    }
    void freeSlot(int floorNo, int slotNo) {
        grid[floorNo][slotNo].free();
    }
    void displayParkingMap() {
        cout << "\n=========== PARKING MAP ===========\n";
        for (int i = 0; i < FLOORS; i++) {
            cout << "\nFloor " << i + 1 << ":\n";
            for (int j = 0; j < SLOTS_PER_FLOOR; j++) {
                if (grid[i][j].isOccupied()) {
                    cout << setw(4) << "[X]";
                } else if (grid[i][j].isVIP()) {
                    cout << setw(4) << "[V]";
                } else {
                    cout << setw(4) << "[ ]";
                }
            }
            cout << endl;
        }
        cout << "\nPress Enter to continue\n";
        cin.get();
        cin.get();
    }
    int countAvailableSlots() {
        int count = 0;
        for (int i = 0; i < FLOORS; i++) {
            for (int j = 0; j < SLOTS_PER_FLOOR; j++) {
                if (!grid[i][j].isOccupied()) {
                    count++;
                }
            }
        }
        return count;
    }
    void displayFloorAvailability() {
        cout << "\nFloor-wise Availability:\n";
        for (int i = 0; i < FLOORS; i++) {
            int freeSlots = count_if(
                grid[i].begin(),
                grid[i].end(),
                [](ParkingSlot &slot) {
                    return !slot.isOccupied();
                }
            );
            cout << "Floor " << i + 1
                 << " Free Slots: "
                 << freeSlots << endl;
        }
    }
};

class WaitingQueue {
private:
    queue<string> waitingList;
public:
    void addToWaiting(string plate) {
        waitingList.push(plate);
        cout << "Vehicle added to waiting queue.\n";
    }
    void removeFromWaiting() {
        if (!waitingList.empty()) {
            cout << "Now Parking: "
                 << waitingList.front()
                 << endl;
            waitingList.pop();
        }
    }
    void displayWaitingList() {
        if (waitingList.empty()) {
            cout << "No vehicles in waiting list.\n";
            return;
        }
        queue<string> temp = waitingList;
        cout << "\nWaiting Vehicles:\n";
        while (!temp.empty()) {
            cout << temp.front() << endl;
            temp.pop();
        }
    }
    bool isEmpty() {
        return waitingList.empty();
    }
};

class VehicleTracker {
private:
    map<string, pair<int, int>> vehicleLocation;
public:
    void addVehicle(string plate, int floor, int slot) {
        vehicleLocation[plate] = make_pair(floor, slot);
    }
    void removeVehicle(string plate) {
        vehicleLocation.erase(plate);
    }
    bool exists(string plate) {
        return vehicleLocation.find(plate) != vehicleLocation.end();
    }
    pair<int, int> getLocation(string plate) {
        return vehicleLocation[plate];
    }
    void displayAllVehicles() {
        if (vehicleLocation.empty()) {
            cout << "No vehicles currently parked.\n";
            return;
        }
        cout << "\nParked Vehicles:\n";
        for (auto &entry : vehicleLocation) {
            cout << "Plate: " << entry.first
                 << " | Floor: " << entry.second.first + 1
                 << " | Slot: " << entry.second.second + 1
                 << endl;
        }
        cout << "\nPress Enter to Continue\n";
        cin.get();
        cin.get();
    }
    int totalParkedVehicles() {
        return vehicleLocation.size();
    }
};

struct Bill {
    string plate;
    string type;
    double hours;
    double amount;
    Bill(string p, string t, double h, double a) {
        plate = p;
        type = t;
        hours = h;
        amount = a;
    }
};

class BillingSystem {
private:
    vector<Bill> allBills;
    map<string, double> revenueByType;
public:
    void generateBill(string plate, string type, double hours, double amount) {
        Bill bill(plate, type, hours, amount);
        allBills.push_back(bill);
        revenueByType[type] += amount;
        cout << "\n======= BILL GENERATED =======\n";
        cout << "Plate: " << plate << endl;
        cout << "Type: " << type << endl;
        cout << "Hours: " << hours << endl;
        cout << "Amount: Rs " << amount << endl;
    }
    double calculateTotalRevenue() {
        return accumulate(
            allBills.begin(),
            allBills.end(),
            0.0,
            [](double sum, const Bill &b) {
                return sum + b.amount;
            }
        );
    }
    void displayRevenueByType() {
        cout << "\n===== Revenue By Vehicle Type =====\n";
        for (auto &entry : revenueByType) {
            cout << entry.first
                 << " : Rs "
                 << entry.second
                 << endl;
        }
        cout << "\nPress Enter to Continue\n";
        cin.get();
        cin.get();
    }
    void displayAllBills() {
        if (allBills.empty()) {
            cout << "No bills generated yet.\n";
            return;
        }
        cout << "\n========== ALL BILLS ==========\n";
        for (const auto &b : allBills) {
            cout << "Plate: " << b.plate
                 << " | Type: " << b.type
                 << " | Hours: " << b.hours
                 << " | Amount: Rs " << b.amount
                 << endl;
        }
        cout << "\nPress Enter to Continue\n";
        cin.get();
        cin.get();
    }
    void sortBillsByAmount() {
        sort(allBills.begin(), allBills.end(),
             [](const Bill &a, const Bill &b) {
                 return a.amount > b.amount;
             });
        cout << "\nBills sorted by highest amount first.\n";
        cout << "\nPress Enter to Continue\n";
        cin.get();
        cin.get();
    }
    void sortBillsByHours() {
        sort(allBills.begin(), allBills.end(),
             [](const Bill &a, const Bill &b) {
                 return a.hours > b.hours;
             });
        cout << "\nBills sorted by longest duration first.\n";
    }
    void displayHighestPayingVehicle() {
        if (allBills.empty()) {
            cout << "No bills available.\n";
            return;
        }
        auto maxBill = max_element(
            allBills.begin(),
            allBills.end(),
            [](const Bill &a, const Bill &b) {
                return a.amount < b.amount;
            });
        cout << "\nHighest Paying Vehicle:\n";
        cout << "Plate: " << maxBill->plate
             << " | Amount: Rs " << maxBill->amount
             << endl;
        cout << "\nPress Enter to Continue\n";
        cin.get();
        cin.get();
    }
    void displayLongestParkedVehicle() {
        if (allBills.empty()) {
            cout << "No bills available.\n";
            return;
        }
        auto longest = max_element(
            allBills.begin(),
            allBills.end(),
            [](const Bill &a, const Bill &b) {
                return a.hours < b.hours;
            });
        cout << "\nLongest Parked Vehicle:\n";
        cout << "Plate: " << longest->plate
             << " | Hours: " << longest->hours
             << endl;
        cout << "\nPress Enter to Continue\n";
        cin.get();
        cin.get();
    }
    void displayStatistics() {
        cout << "\n========== STATISTICS ==========\n";
        cout << "Total Vehicles Served: "
             << allBills.size() << endl;
        cout << "Total Revenue: Rs "
             << calculateTotalRevenue() << endl;
        if (!allBills.empty()) {
            double avg = calculateTotalRevenue() / allBills.size();
            cout << "Average Bill Amount: Rs "
                 << avg << endl;
        }
        cout << "\nPress Enter to Continue\n";
        cin.get();
        cin.get();
    }
    void searchBillByPlate(string plate) {
        auto it = find_if(
            allBills.begin(),
            allBills.end(),
            [&](const Bill &b) {
                return b.plate == plate;
            });
        if (it != allBills.end()) {
            cout << "\nBill Found:\n";
            cout << "Plate: " << it->plate
                 << " | Amount: Rs " << it->amount
                 << endl;
        } else {
            cout << "No bill found for this plate.\n";
        }
    }
};

class LoginException : public exception {
public:
    const char* what() const noexcept override {
        return "Invalid Login Credentials!";
    }
};

class InputException : public exception {
public:
    const char* what() const noexcept override {
        return "Invalid Input Provided!";
    }
};

class PermissionException : public exception {
public:
    const char* what() const noexcept override {
        return "Admin Permission Required!";
    }
};

class AdminSystem {
private:
    string password;
    bool loggedIn;
    map<string, double> rates;
public:
    AdminSystem() {
        password = "jiit_admin";
        loggedIn = false;
        rates["SUV"] = 50;
        rates["Sedan"] = 40;
        rates["TwoWheeler"] = 20;
    }
    void login() {
        string input;
        int attempts = 0;
        while (attempts < 3) {
            cout << "Enter Admin Password: ";
            cin >> input;
            if (input == password) {
                loggedIn = true;
                cout << "Login Successful!\n";
                return;
            } else {
                attempts++;
                cout << "Wrong Password! Attempts left: "
                     << 3 - attempts << endl;
                cout << "\nPress Enter to Continue\n";
                cin.get();
                cin.get();
            }
        }
        throw LoginException();
    }
    void logout() {
        loggedIn = false;
        cout << "Logged Out Successfully.\n";
    }
    bool isLoggedIn() {
        return loggedIn;
    }
    void displayRates() {
        cout << "\n===== CURRENT PARKING RATES =====\n";
        for (auto &r : rates) {
            cout << r.first
                 << " : Rs "
                 << r.second
                 << " per hour\n";
        }
    }
    void updateRate() {
        if (!loggedIn)
            throw PermissionException();
        string type;
        double newRate;
        cout << "Enter Vehicle Type: ";
        cin >> type;
        if (rates.find(type) == rates.end())
            throw InputException();
        cout << "Enter New Rate: ";
        cin >> newRate;
        if (cin.fail() || newRate <= 0)
            throw InputException();
        rates[type] = newRate;
        cout << "Rate Updated Successfully!\n";
    }
    double getRate(string type) {
        if (rates.find(type) != rates.end())
            return rates[type];
        return 0;
    }
    void systemDashboard() {
        if (!loggedIn)
            throw PermissionException();
        cout << "\n========== SYSTEM DASHBOARD ==========\n";
        cout << "1. View Rates\n";
        cout << "2. Update Rates\n";
        cout << "3. Logout\n";
    }
    int safeIntegerInput() {
        int value;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw InputException();
        }
        return value;
    }
    double safeDoubleInput() {
        double value;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw InputException();
        }
        return value;
    }
    void manualRemoval() {
        if (!loggedIn)
            throw PermissionException();
        string plate;
        cout << "Enter Plate Number to Remove: ";
        cin >> plate;
        cout << "Vehicle " << plate
             << " removed manually by Admin.\n";
    }
};

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

int main() {
    AdminSystem admin;
    BillingSystem billing;
    ParkingGrid parking;
    VehicleTracker tracker;
    WaitingQueue waiting;
    int choice;
    while (true) {
        cout << "\n========== PARKING MANAGEMENT SYSTEM ==========\n";
        cout << "1. Park Vehicle (Entry)\n";
        cout << "2. Exit Vehicle\n";
        cout << "3. View Parking Map\n";
        cout << "4. View Parked Vehicles\n";
        cout << "5. Admin Login\n";
        cout << "6. View All Bills\n";
        cout << "7. View Revenue By Type\n";
        cout << "8. View Statistics\n";
        cout << "9. Sort Bills By Amount\n";
        cout << "10. Highest Paying Vehicle\n";
        cout << "11. Longest Parked Vehicle\n";
        cout << "12. Exit System\n";
        cout << "Enter Choice: ";
        cin >> choice;
        try {
            switch (choice) {
                case 1: {
                    string plate;
                    int typeChoice;
                    cout << "Enter Plate Number: ";
                    cin >> plate;
                    if (tracker.exists(plate)) {
                        cout << "Vehicle already parked!\n";
                        break;
                    }
                    cout << "Select Type:\n";
                    cout << "1. SUV\n2. Sedan\n3. TwoWheeler\n";
                    cin >> typeChoice;
                    Vehicle* vehicle = VehicleFactory::createVehicle(typeChoice, plate);
                    int floor, slot;
                    bool parked = parking.parkVehicle(floor, slot);
                    if (parked) {
                        vehicle->setLocation(floor, slot);
                        tracker.addVehicle(plate, floor, slot);
                        cout << "Vehicle Parked at Floor "
                             << floor + 1
                             << " Slot "
                             << slot + 1
                             << endl;
                    } else {
                        cout << "Parking Full. Added to Waiting List.\n";
                        waiting.addToWaiting(plate);
                    }
                    delete vehicle;
                    cout << "\nPress Enter to Continue\n";
                    cin.get();
                    cin.get();
                    break;
                }
                case 2: {
                    string plate;
                    cout << "Enter Plate Number to Exit: ";
                    cin >> plate;
                    if (!tracker.exists(plate)) {
                        cout << "Vehicle not found!\n";
                        break;
                    }
                    pair<int, int> location = tracker.getLocation(plate);
                    int floor = location.first;
                    int slot = location.second;
                    parking.freeSlot(floor, slot);
                    tracker.removeVehicle(plate);
                    double hours;
                    cout << "Enter Total Hours Parked: ";
                    cin >> hours;
                    string type;
                    cout << "Enter Vehicle Type (SUV/Sedan/TwoWheeler): ";
                    cin >> type;
                    double rate = admin.getRate(type);
                    double amount = hours * rate;
                    billing.generateBill(plate, type, hours, amount);
                    if (!waiting.isEmpty()) {
                        waiting.removeFromWaiting();
                    }
                    cout << "\nPress Enter to Continue\n";
                    cin.get();
                    cin.get();
                    break;
                }
                case 3:
                    parking.displayParkingMap();
                    break;
                case 4:
                    tracker.displayAllVehicles();
                    break;
                case 5: {
                    admin.login();
                    while (admin.isLoggedIn()) {
                        admin.systemDashboard();
                        cout << "Enter Admin Choice: ";
                        int adminChoice = admin.safeIntegerInput();
                        if (adminChoice == 1) {
                            admin.displayRates();
                        } else if (adminChoice == 2) {
                            admin.updateRate();
                        } else if (adminChoice == 3) {
                            admin.logout();
                        } else {
                            cout << "Invalid choice!\n";
                        }
                    }
                    break;
                }
                case 6:
                    billing.displayAllBills();
                    break;
                case 7:
                    billing.displayRevenueByType();
                    break;
                case 8:
                    billing.displayStatistics();
                    break;
                case 9:
                    billing.sortBillsByAmount();
                    break;
                case 10:
                    billing.displayHighestPayingVehicle();
                    break;
                case 11:
                    billing.displayLongestParkedVehicle();
                    break;
                case 12:
                    cout << "Exiting Parking Management System. Goodbye!\n";
                    return 0;
                default:
                    cout << "Invalid choice! Please try again.\n";
            }
        } catch (const exception &e) {
            cout << "Error: " << e.what() << endl;
            cout << "\nPress Enter to Continue\n";
            cin.get();
            cin.get();
        }
    }
    return 0;
}
