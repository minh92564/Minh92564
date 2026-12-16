#include <iostream>
#include <string>
using namespace std;

class Vehicle {
protected:
    int vehicleID, entryTime, parkingDuration;
public:
    Vehicle(int id, int entry, int duration) {
        vehicleID = id;
        entryTime = entry;
        parkingDuration = duration;
    }
    virtual ~Vehicle() {}
    int getVehicleID() const { return vehicleID; }
    int getEntryTime() const { return entryTime; }
    int getParkingDuration() const { return parkingDuration; }
    void setVehicleID(int id) { vehicleID = id; }
    void setEntryTime(int entry) { entryTime = entry; }
    void setParkingDuration(int duration) { parkingDuration = duration; }
    virtual double calculateFee() const = 0;
    virtual void display() const = 0;
    virtual string getType() const = 0;
};

class Car : public Vehicle {
private:
    int numberOfSeats;
public:
    Car(int id, int entry, int duration, int seats) : Vehicle(id, entry, duration) {
        numberOfSeats = seats;
    }
    double calculateFee() const override {
        double fee = 0;
        for (int i = 0; i < parkingDuration; i++) {
            double rate = 6;
            int hour = (entryTime + i) % 24;
            if ((hour >= 6 && hour < 9) || (hour >= 15 && hour < 18)) {
                if (i < 2) rate *= 1.3;
            } else {
                if (i < 2) rate *= 0.95;
                else rate *= 0.9;
            }
            fee += rate;
        }
        return fee;
    }
    void display() const override {
        cout << "ID: " << vehicleID << " | Type: Car | Entry: " << entryTime << " | Duration: " << parkingDuration << " | Seats: " << numberOfSeats << " | Fee: " << calculateFee() << endl;
    }
    string getType() const override { return "Car"; }
};

class Motorcycle : public Vehicle {
private:
    int engineCapacity;
public:
    Motorcycle(int id, int entry, int duration, int capacity) : Vehicle(id, entry, duration) {
        engineCapacity = capacity;
    }
    double calculateFee() const override {
        double fee = 0;
        for (int i = 0; i < parkingDuration; i++) {
            double rate = 4;
            int hour = (entryTime + i) % 24;
            if ((hour >= 6 && hour < 9) || (hour >= 15 && hour < 18)) {
                if (i < 2) rate *= 1.3;
            } else {
                if (i < 2) rate *= 0.95;
                else rate *= 0.9;
            }
            fee += rate;
        }
        return fee;
    }
    void display() const override {
        cout << "ID: " << vehicleID << " | Type: Motorcycle | Entry: " << entryTime << " | Duration: " << parkingDuration << " | Engine: " << engineCapacity << "cc | Fee: " << calculateFee() << endl;
    }
    string getType() const override { return "Motorcycle"; }
};

class Bicycle : public Vehicle {
private:
    bool isElectric;
public:
    Bicycle(int id, int entry, int duration, bool electric) : Vehicle(id, entry, duration) {
        isElectric = electric;
    }
    double calculateFee() const override {
        double fee = 0;
        for (int i = 0; i < parkingDuration; i++) {
            double rate = 2;
            int hour = (entryTime + i) % 24;
            if ((hour >= 6 && hour < 9) || (hour >= 15 && hour < 18)) {
                if (i < 2) rate *= 1.3;
            } else {
                if (i < 2) rate *= 0.95;
                else rate *= 0.9;
            }
            fee += rate;
        }
        return fee;
    }
    void display() const override {
        cout << "ID: " << vehicleID << " | Type: Bicycle | Entry: " << entryTime << " | Duration: " << parkingDuration << " | Electric: " << (isElectric ? "Yes" : "No") << " | Fee: " << calculateFee() << endl;
    }
    string getType() const override { return "Bicycle"; }
};

class ParkingLot {
private:
    int parkID, capacity, currentVehicleCount;
    char size;
    Vehicle** vehicles;
    void resize(int newCapacity) {
        Vehicle** temp = new Vehicle*[newCapacity];
        for (int i = 0; i < currentVehicleCount; i++) temp[i] = vehicles[i];
        delete[] vehicles;
        vehicles = temp;
        capacity = newCapacity;
    }
public:
    ParkingLot(int id, char s) {
        parkID = id;
        size = s;
        if (s == 'S' || s == 's') capacity = 1;
        else if (s == 'M' || s == 'm') capacity = 2;
        else capacity = 3;
        currentVehicleCount = 0;
        vehicles = new Vehicle*[capacity];
    }
    ~ParkingLot() {
        for (int i = 0; i < currentVehicleCount; i++) delete vehicles[i];
        delete[] vehicles;
    }
    int getParkID() const { return parkID; }
    int getCurrentVehicleCount() const { return currentVehicleCount; }
    int getCapacity() const { return capacity; }
    bool addVehicle(Vehicle* v) {
        if (currentVehicleCount >= capacity) return false;
        vehicles[currentVehicleCount++] = v;
        return true;
    }
    bool removeVehicle(int id) {
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i]->getVehicleID() == id) {
                delete vehicles[i];
                for (int j = i; j < currentVehicleCount - 1; j++) vehicles[j] = vehicles[j + 1];
                currentVehicleCount--;
                return true;
            }
        }
        return false;
    }
    void displayLotInfo() const {
        cout << "\nParking Lot ID: " << parkID << " | Size: " << size << " | Vehicles: " << currentVehicleCount << "/" << capacity << endl;
        for (int i = 0; i < currentVehicleCount; i++) vehicles[i]->display();
    }
    double totalFee() const {
        double total = 0;
        for (int i = 0; i < currentVehicleCount; i++) total += vehicles[i]->calculateFee();
        return total;
    }
    void displayByType(string type) const {
        for (int i = 0; i < currentVehicleCount; i++)
            if (vehicles[i]->getType() == type) vehicles[i]->display();
    }
};

class SystemInterface {
private:
    ParkingLot** parkingLots;
    int lotCapacity, currentLotCount;
    void resizeLots(int newCapacity) {
        ParkingLot** temp = new ParkingLot*[newCapacity];
        for (int i = 0; i < currentLotCount; i++) temp[i] = parkingLots[i];
        delete[] parkingLots;
        parkingLots = temp;
        lotCapacity = newCapacity;
    }
    ParkingLot* findLot(int id) {
        for (int i = 0; i < currentLotCount; i++)
            if (parkingLots[i]->getParkID() == id) return parkingLots[i];
        return NULL;
    }
public:
    SystemInterface() {
        lotCapacity = 2;
        currentLotCount = 0;
        parkingLots = new ParkingLot*[lotCapacity];
    }
    ~SystemInterface() {
        for (int i = 0; i < currentLotCount; i++) delete parkingLots[i];
        delete[] parkingLots;
    }
    void createLot() {
        int id;
        char size;
        cout << "Nhap ma bai xe: ";
        cin >> id;
        if (findLot(id) != NULL) {
            cout << "Ma bai xe da ton tai!\n";
            return;
        }
        cout << "Nhap kich thuoc (S/M/L): ";
        cin >> size;
        if (currentLotCount == lotCapacity) resizeLots(lotCapacity * 2);
        parkingLots[currentLotCount++] = new ParkingLot(id, size);
        cout << "Tao bai xe thanh cong!\n";
    }
    void addVehicle() {
        int lotID;
        cout << "Nhap ma bai xe: ";
        cin >> lotID;
        ParkingLot* lot = findLot(lotID);
        if (lot == NULL) {
            cout << "Khong tim thay bai xe!\n";
            return;
        }
        if (lot->getCurrentVehicleCount() >= lot->getCapacity()) {
            cout << "Bai xe da day!\n";
            return;
        }
        int type, id, entry, duration;
        cout << "1. Car\n2. Motorcycle\n3. Bicycle\n";
        cout << "Chon loai xe: ";
        cin >> type;
        cout << "Nhap ma xe: ";
        cin >> id;
        cout << "Nhap gio vao: ";
        cin >> entry;
        cout << "Nhap thoi gian do: ";
        cin >> duration;
        if (entry < 0 || entry > 23 || duration < 1 || duration > 23) {
            cout << "Du lieu khong hop le!\n";
            return;
        }
        Vehicle* newVehicle = NULL;
        if (type == 1) {
            int seats;
            cout << "Nhap so cho ngoi: ";
            cin >> seats;
            newVehicle = new Car(id, entry, duration, seats);
        } else if (type == 2) {
            int cc;
            cout << "Nhap dung tich xi-lanh: ";
            cin >> cc;
            newVehicle = new Motorcycle(id, entry, duration, cc);
        } else if (type == 3) {
            int choice;
            cout << "Xe dap dien (1: Co, 0: Khong): ";
            cin >> choice;
            newVehicle = new Bicycle(id, entry, duration, choice == 1);
        } else {
            cout << "Loai xe khong hop le!\n";
            return;
        }
        if (lot->addVehicle(newVehicle)) cout << "Them xe thanh cong!\n";
        else {
            delete newVehicle;
            cout << "Khong the them xe!\n";
        }
    }
    void deleteLot() {
        int id;
        cout << "Nhap ma bai xe can xoa: ";
        cin >> id;
        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i]->getParkID() == id) {
                delete parkingLots[i];
                for (int j = i; j < currentLotCount - 1; j++) parkingLots[j] = parkingLots[j + 1];
                currentLotCount--;
                cout << "Xoa bai xe thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay bai xe!\n";
    }
    void removeVehicle() {
        int lotID, vehicleID;
        cout << "Nhap ma bai xe: ";
        cin >> lotID;
        ParkingLot* lot = findLot(lotID);
        if (lot == NULL) {
            cout << "Khong tim thay bai xe!\n";
            return;
        }
        cout << "Nhap ma xe can lay ra: ";
        cin >> vehicleID;
        if (lot->removeVehicle(vehicleID)) cout << "Lay xe thanh cong!\n";
        else cout << "Khong tim thay xe!\n";
    }
    void displayAllLots() const {
        for (int i = 0; i < currentLotCount; i++) parkingLots[i]->displayLotInfo();
    }
    void displaySpecificLot() {
        int id;
        cout << "Nhap ma bai xe: ";
        cin >> id;
        ParkingLot* lot = findLot(id);
        if (lot == NULL) cout << "Khong tim thay bai xe!\n";
        else lot->displayLotInfo();
    }
    void displayByType() {
        int id, type;
        cout << "Nhap ma bai xe: ";
        cin >> id;
        ParkingLot* lot = findLot(id);
        if (lot == NULL) {
            cout << "Khong tim thay bai xe!\n";
            return;
        }
        cout << "1. Car\n2. Motorcycle\n3. Bicycle\n";
        cout << "Chon loai xe: ";
        cin >> type;
        if (type == 1) lot->displayByType("Car");
        else if (type == 2) lot->displayByType("Motorcycle");
        else if (type == 3) lot->displayByType("Bicycle");
        else cout << "Loai xe khong hop le!\n";
    }
    void averageFee() const {
        double total = 0;
        int count = 0;
        for (int i = 0; i < currentLotCount; i++) {
            total += parkingLots[i]->totalFee();
            count += parkingLots[i]->getCurrentVehicleCount();
        }
        if (count == 0) cout << "Chua co xe trong bai!\n";
        else cout << "Phi do xe trung binh: " << total / count << endl;
    }
    void menu() {
        int choice;
        do {
            cout << "\n===== PARKING LOT MANAGEMENT =====\n";
            cout << "1. Tao bai do xe moi\n";
            cout << "2. Them xe vao bai do\n";
            cout << "3. Xoa bai do xe\n";
            cout << "4. Lay xe ra khoi bai\n";
            cout << "5. Hien thi tat ca bai xe\n";
            cout << "6. Hien thi xe theo bai\n";
            cout << "7. Liet ke xe theo loai\n";
            cout << "8. Phi do xe trung binh\n";
            cout << "9. Thoat\n";
            cout << "Nhap lua chon: ";
            cin >> choice;
            switch (choice) {
                case 1: createLot(); break;
                case 2: addVehicle(); break;
                case 3: deleteLot(); break;
                case 4: removeVehicle(); break;
                case 5: displayAllLots(); break;
                case 6: displaySpecificLot(); break;
                case 7: displayByType(); break;
                case 8: averageFee(); break;
                case 9: cout << "Thoat chuong trinh!\n"; break;
                default: cout << "Lua chon khong hop le!\n";
            }
        } while (choice != 9);
    }
};

int main() {
    SystemInterface system;
    system.menu();
    return 0;
}
