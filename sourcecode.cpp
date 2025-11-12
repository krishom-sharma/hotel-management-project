#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Room {
private:
    int roomNumber;
    string roomType;
    float pricePerDay;
    bool occupied;

public:
    Room() {
        roomNumber = -1;
        roomType = "NA";
        pricePerDay = 0;
        occupied = false;
    }

    void setRoom(int rno, string type, float price) {
        roomNumber = rno;
        roomType = type;
        pricePerDay = price;
        occupied = false; // new room starts as free
    }

    int getRoomNumber() const {
        return roomNumber;
    }

    string getRoomType() const {
        return roomType;
    }

    float getPricePerDay() const {
        return pricePerDay;
    }

    bool isOccupied() const {
        return occupied;
    }

    void occupy() {
        occupied = true;
    }

    void freeUp() {
        occupied = false;
    }

    void display() const {
        cout << left << setw(12) << roomNumber
             << setw(12) << roomType
             << setw(12) << pricePerDay
             << setw(12) << (occupied ? "OCCUPIED" : "FREE")
             << endl;
    }
};

class Customer {
private:
    string name;
    int daysStayed;
    int roomNumber;
    bool active;

public:
    Customer() {
        name = "";
        daysStayed = 0;
        roomNumber = -1;
        active = false;
    }

    void checkInCustomer(string n, int days, int rno) {
        name = n;
        daysStayed = days;
        roomNumber = rno;
        active = true;
    }

    void checkOutCustomer() {
        active = false;
        name = "";
        daysStayed = 0;
        roomNumber = -1;
    }

    bool isActive() const {
        return active;
    }

    int getRoomNumber() const {
        return roomNumber;
    }

    string getName() const {
        return name;
    }

    int getDaysStayed() const {
        return daysStayed;
    }

    void display() const {
        cout << "\n--- Customer Details ---\n";
        cout << "Name         : " << name << endl;
        cout << "Room Number  : " << roomNumber << endl;
        cout << "Days Stayed  : " << daysStayed << endl;
    }
};

class Hotel {
private:
    static const int MAX_ROOMS = 50;
    Room rooms[MAX_ROOMS];
    Customer customers[MAX_ROOMS];
    int totalRooms;

    // helper: find array index of a room number
    int findRoomIndex(int roomNo) {
        for (int i = 0; i < totalRooms; i++) {
            if (rooms[i].getRoomNumber() == roomNo) {
                return i;
            }
        }
        return -1;
    }

    // helper: find a customer currently in a given room
    int findCustomerIndexByRoom(int roomNo) {
        for (int i = 0; i < MAX_ROOMS; i++) {
            if (customers[i].isActive() && customers[i].getRoomNumber() == roomNo) {
                return i;
            }
        }
        return -1;
    }

public:
    Hotel() {
        totalRooms = 0;
        // customers[] default constructed as inactive
    }

    // 1. Add Room
    void addRoom() {
        if (totalRooms >= MAX_ROOMS) {
            cout << "Cannot add more rooms (limit reached).\n";
            return;
        }

        int rno;
        string type;
        float price;

        cout << "\nEnter Room Number           : ";
        cin >> rno;
        cin.ignore();
        cout << "Enter Room Type (Single/Double/Deluxe): ";
        getline(cin, type);
        cout << "Enter Price per Day (INR)   : ";
        cin >> price;

        // check if room already exists
        if (findRoomIndex(rno) != -1) {
            cout << "Room number already exists. Not adding.\n";
            return;
        }

        rooms[totalRooms].setRoom(rno, type, price);

        // also pre-setup same index customer slot to inactive
        customers[totalRooms] = Customer();

        totalRooms++;

        cout << "\nRoom added successfully.\n";
    }

    // 2. Show All Rooms
    void showAllRooms() {
        if (totalRooms == 0) {
            cout << "\nNo rooms added yet.\n";
            return;
        }

        cout << "\n-------------- ROOM LIST --------------\n";
        cout << left << setw(12) << "Room No"
             << setw(12) << "Type"
             << setw(12) << "Price"
             << setw(12) << "Status"
             << endl;
        cout << "---------------------------------------\n";

        for (int i = 0; i < totalRooms; i++) {
            rooms[i].display();
        }
    }

    // 3. Check-In
    void checkIn() {
        if (totalRooms == 0) {
            cout << "\nNo rooms available.\n";
            return;
        }

        int rno;
        cout << "\nEnter Room Number to check-in: ";
        cin >> rno;
        cin.ignore();

        int idx = findRoomIndex(rno);
        if (idx == -1) {
            cout << "Room not found.\n";
            return;
        }

        if (rooms[idx].isOccupied()) {
            cout << "Room already occupied.\n";
            return;
        }

        string cname;
        int days;
        cout << "Enter Customer Name        : ";
        getline(cin, cname);
        cout << "Enter Number of Days Stay  : ";
        cin >> days;

        // find a free slot in customers[]
        int slot = -1;
        for (int i = 0; i < MAX_ROOMS; i++) {
            if (!customers[i].isActive()) {
                slot = i;
                break;
            }
        }

        if (slot == -1) {
            cout << "No more customer slots available.\n";
            return;
        }

        // store data in that slot
        customers[slot].checkInCustomer(cname, days, rno);

        // mark room occupied
        rooms[idx].occupy();

        cout << "\nCheck-in successful. Room " << rno
             << " given to " << cname << ".\n";
    }

    // 4. Check-Out
    void checkOut() {
        if (totalRooms == 0) {
            cout << "\nNo rooms available.\n";
            return;
        }

        int rno;
        cout << "\nEnter Room Number to check-out: ";
        cin >> rno;

        int idx = findRoomIndex(rno);
        if (idx == -1) {
            cout << "Room not found.\n";
            return;
        }

        if (!rooms[idx].isOccupied()) {
            cout << "This room is already free.\n";
            return;
        }

        int custIdx = findCustomerIndexByRoom(rno);
        if (custIdx == -1) {
            cout << "Customer record not found.\n";
            return;
        }

        // Calculate bill
        int days = customers[custIdx].getDaysStayed();
        float rate = rooms[idx].getPricePerDay();
        float totalBill = days * rate;

        cout << "\n----------- BILL -----------\n";
        cout << "Room Number   : " << rooms[idx].getRoomNumber() << endl;
        cout << "Customer Name : " << customers[custIdx].getName() << endl;
        cout << "Days Stayed   : " << days << endl;
        cout << "Rate / Day    : " << rate << " INR\n";
        cout << "Total Bill    : " << totalBill << " INR\n";
        cout << "----------------------------\n";

        // free the room
        rooms[idx].freeUp();

        // mark customer inactive
        customers[custIdx].checkOutCustomer();

        cout << "\nCheckout complete. Room is now FREE.\n";
    }

    // 5. Menu loop
    void menu() {
        int choice;
        while (true) {
            cout << "\n===============================\n";
            cout << "     HOTEL MANAGEMENT SYSTEM\n";
            cout << "===============================\n";
            cout << "1. Add Room\n";
            cout << "2. Show All Rooms\n";
            cout << "3. Check-In Customer\n";
            cout << "4. Check-Out Customer\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            cin.ignore();

            switch (choice) {
            case 1:
                addRoom();
                break;
            case 2:
                showAllRooms();
                break;
            case 3:
                checkIn();
                break;
            case 4:
                checkOut();
                break;
            case 5:
                cout << "\nExiting program...\n";
                return;
            default:
                cout << "Invalid choice. Try again.\n";
            }
        }
    }
};

int main() {
    Hotel h;
    h.menu();
    return 0;
}
