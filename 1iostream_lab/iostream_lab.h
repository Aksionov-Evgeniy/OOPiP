#pragma once
#include <iostream>
#include <iomanip>
#include <fmt/core.h>
#include <fmt/format.h>
#include <fstream>
using namespace fmt::literals;
using namespace std;

struct DeviceStr {
    char brand[32];
    char device_name[32];
    char net_name[32];
    int power;
};

struct LightbulbStr {
    DeviceStr base;
    int brightness;
};

struct TVStr {
    DeviceStr base;
    char resolution[16];
    float diagonal;
};

struct ConditionerStr {
    DeviceStr base;
    int target_temperature;
};

struct RoomStr {
    char net_name[40];
    int device_counter;
};

enum class DeviceType : int { DEVICE = 0, LIGHTBULB = 1, TV = 2, CONDITIONER = 3 };

class Device {
    protected:
        string brand;
        string device_name;
        string net_name;
        int power;
    public:
        Device() {
            brand = "Brand";
            device_name = "Device_name";
            net_name = "Net_name";
            power = 0;
        }
        Device(string b, string dn, string nn, int p) {
            this->brand = b;
            this->device_name = dn;
            this->net_name = nn;
            this->power = p;
        }
        Device(Device &obj) {
            brand = obj.brand;
            device_name = obj.device_name;
            net_name = obj.net_name;
            power = obj.power;
        }
        virtual ~Device() {}
        string get_brand(void);
        string get_device_name(void);
        string get_net_name(void);
        int get_power(void);
        void set_brand(string b);
        void set_device_name(string dn);
        void set_net_name(string nn);
        void set_power(int p);
        virtual void AddDevice(void);
        virtual void ShowDevice(void);
        virtual void RedactDevice(void);

        virtual DeviceType GetType() const { return DeviceType::DEVICE; }

        static DeviceStr ds;
        virtual void ToStruct(void);
        virtual void ToObject(void);
        virtual void SaveToFile(ofstream& ofs);
        virtual void LoadFromFile(ifstream& ifs);

        friend istream& operator>>(istream& i, Device& room);
        friend ostream& operator<<(ostream& o, Device& room);
};

class Lightbulb : public Device {
    protected:
        int brightness;
    public:
        Lightbulb() : Device() {
            brightness = 0;
        }
        Lightbulb(string b, string dn, string nn, int p, int br) : Device(b, dn, nn, p) {
            this->brightness = br;
        }
        Lightbulb(Lightbulb &obj) : Device(obj) {
            brightness = obj.brightness;
        }
        ~Lightbulb() {}
        int get_brightness(void);
        void set_brightness(int b);
        void AddDevice(void);
        void ShowDevice(void);
        void RedactDevice(void);

        DeviceType GetType() const { return DeviceType::LIGHTBULB; }

        static LightbulbStr ls;
        virtual void ToStruct(void);
        virtual void ToObject(void);
        void SaveToFile(ofstream& ofs);
        void LoadFromFile(ifstream& ifs);

        friend istream& operator>>(istream& i, Lightbulb& lightbulb);
        friend ostream& operator<<(ostream& o, Lightbulb& lightbulb);
};

class TV : public Device {
    protected:
        string resolution;
        float diagonal;
    public:
        TV() : Device() {
            resolution = "Resolution";
            diagonal = 0;
        }
        TV(string b, string dn, string nn, int p, string r, float d) : Device(b, dn, nn, p) {
            this->resolution = r;
            this->diagonal = d;
        }
        TV(TV &obj) : Device(obj) {
            resolution = obj.resolution;
            diagonal = obj.diagonal;
        }
        ~TV() {}
        string get_resolution(void);
        float get_diagonal(void);
        void set_resolution(string r);
        void set_diagonal(float d);
        void AddDevice(void);
        void ShowDevice(void);
        void RedactDevice(void);

        DeviceType GetType() const  { return DeviceType::TV; }

        static TVStr ts;
        virtual void ToStruct(void);
        virtual void ToObject(void);
        void SaveToFile(ofstream& ofs);
        void LoadFromFile(ifstream& ifs);

        friend istream& operator>>(istream& i, TV& TV);
        friend ostream& operator<<(ostream& o, TV& TV);
};

class Conditioner : public Device {
    protected:
        int target_temperature;
    public:
        Conditioner() : Device() {
            target_temperature = 0;
        }
        Conditioner(string b, string dn, string nn, int p, int tt) : Device(b, dn, nn, p) {
            this->target_temperature = tt;
        }
        Conditioner(Conditioner &obj) : Device(obj) {
            target_temperature = obj.target_temperature;
        }
        ~Conditioner() {}
        int get_target_tempeture(void);
        void set_target_temperature(int tt);
        void AddDevice(void);
        void ShowDevice(void);
        void RedactDevice(void);

        DeviceType GetType() const { return DeviceType::CONDITIONER; }

        static ConditionerStr cs;
        virtual void ToStruct(void);
        virtual void ToObject(void);
        void SaveToFile(ofstream& ofs);
        void LoadFromFile(ifstream& ifs);

        friend istream& operator>>(istream& i, Conditioner& conditioner);
        friend ostream& operator<<(ostream& o, Conditioner& conditioner);
};

class Room {
    private:
        string net_name;
        Device **devices;
        int device_counter;
    public:
        Room() {
            net_name = "net_name";
            device_counter = 0;
            devices = nullptr;
        }
        Room(string nn, int dc) {
            this->net_name = nn;
            this->device_counter = dc;
            devices = new Device*[device_counter];
            for(int i = 0; i < device_counter; i++) {
                devices[i] = nullptr;   
            }
        }
        Room(Room &obj) {
            net_name = obj.net_name;
            device_counter = obj.device_counter;
            devices = new Device*[device_counter];
            for(int i = 0; i < device_counter; i++) {
                devices[i] = obj.devices[i];
            }
        }
        virtual ~Room() {
            for(int i = 0; i < device_counter; i++) {
                delete devices[i];
            }
            delete[] devices;
        }
        string get_net_name(void);
        Device** get_devices(void);
        int get_device_counter(void);
        void set_net_name(string nn);
        void set_devices(Device** d);
        void set_device_counter(int dc);
        void ShowDevices(void);
        void AddDevice(void);
        void DeleteDevice(void);
        void RedactDevice(void);
        void SortDevices(void);
        void FindDevice(void);

        static RoomStr rs;
        virtual void ToStruct(void);
        virtual void ToObject(void);

        void RecordToFile(ofstream& out);
        void ReadFromFile(ifstream& in);
};

class SmartHome {
    private:
        Room **rooms;
        int room_counter;
    public:
        SmartHome() {
            room_counter = 0;
            rooms = nullptr;
        }
        SmartHome(int rc) {
            this->room_counter = rc;
            rooms = new Room*[room_counter];
            for(int i = 0; i < room_counter; i++) {
                rooms[i] = nullptr;
            }
        }
        SmartHome(SmartHome &obj) {
            room_counter = obj.room_counter;
            rooms = new Room*[room_counter];
            for(int i = 0; i < room_counter; i++) {
                rooms[i] = obj.rooms[i];
            }
        }
        ~SmartHome() {
            for(int i = 0; i < room_counter; i++) {
                delete rooms[i];
            }
            delete[] rooms;
        }
        int get_room_counter(void);
        Room** get_rooms(void);
        void set_room_counter(int rc);
        void set_rooms(Room** r);
        void ShowRooms(void);
        void AddRoom(void);
        void DeleteRoom(void);
        void WorkWithRoom(void);

        void RecordToFile(string filename);
        void ReadFromFile(string filename);
};

string Device::get_brand(void) {
    return brand;
}

string Device::get_device_name(void) {
    return device_name;
}

string Device::get_net_name(void) {
    return net_name;
}

int Device::get_power(void) {
    return power;
}

void Device::set_brand(string b) {
    this->brand = b;
}

void Device::set_device_name(string dn) {
    this->device_name = dn;
}

void Device::set_net_name(string nn) {
    this->net_name = nn;
}

void Device::set_power(int p) {
    this->power = p;
}

void Device::AddDevice(void) {
    cout << "Введите название бренда: " << endl;
    getline(cin, brand);
    cout << "Введите название устройства: " << endl;
    getline(cin, device_name);
    cout << "Введите название устройства в сети: " << endl;
    getline(cin, net_name);
    while(true) {
        cout << "Введите мощность устройства: " << endl;
        cin >> power;
        if(cin.good())
            break;
        cin.clear();
        cout << "Ошибка. введите число больше нуля" << endl;
        cin.ignore(10, '\n');
    }
    cin.ignore();
}

void Device::ShowDevice(void) {
    cout << string(85, '-') << endl;
    cout.setf(ios::left, ios::adjustfield);
    fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = "Бренд", "device_name"_a = "Название устройства", "net_name"_a = "Название в сети", "power"_a = "Мощность");
    cout.unsetf(ios::left);
    cout << string(85, '-') << endl;
    cout.setf(ios::right, ios::adjustfield);
    fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = brand, "device_name"_a = device_name, "net_name"_a = net_name, "power"_a = power);
    cout.unsetf(ios::right);
    cout << string(85, '-') << endl;
}

void Device::RedactDevice(void) {
    string b, dn, nn;
    int p;
    cout << "Введите название бренда: ";
    getline(cin, b);
    cout << "Введите название устройства: ";
    getline(cin, dn);
    cout << "Введите название устройства в сети: ";
    getline(cin, nn);
    while(true) {
        cout << "Введите мощность устройства: ";
        cin >> p;
        if(cin.good() && p > 0)
            break;
        cin.clear();
        cout << "Ошибка. Введите число больше 0" << endl;
        cin.ignore(10, '\n');
    }
    cin.ignore();
    set_brand(b);
    set_device_name(dn);
    set_net_name(nn);
    set_power(p);

}

void Lightbulb::AddDevice(void) {
    Device::AddDevice();
    while(true) {
        cout << "Введите яркость лампочки: " << endl;
        cin >> brightness;
        if(cin.good())
            break;
        cin.clear();
        cout << "Ошибка. Введите число больше нуля";
        cin.ignore(10, '\n');
    }
    cin.ignore();
}

void TV::AddDevice(void) {
    Device::AddDevice();
    cout << "Введите разрешение экрана: " << endl;
    getline(cin, resolution);
    while(true) {
        cout << "Введите диагональ экрана: " << endl;
        cin >> diagonal;
        if(cin.good())
            break;
        cin.clear();
        cout << "Ошибка. Введите число больше нуля";
        cin.ignore(10, '\n');
    }
    cin.ignore();
}

void Conditioner::AddDevice(void) {
    Device::AddDevice();
    while(true) {
        cout << "Введите целевую температуру: " << endl;
        cin >> target_temperature;
        if(cin.good())
            break;
        cin.clear();
        cout << "Ошибка. Введите число больше нуля" << endl;
        cin.ignore(10, '\n');
    }
    cin.ignore();
}

void Lightbulb::ShowDevice(void) {
    cout << string(106, '-') << endl;
    cout.setf(ios::left, ios::adjustfield);
    fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|{brightness:<20}|\n", "brand"_a = "Бренд", "device_name"_a = "Название устройства", "net_name"_a = "Название в сети", "power"_a = "Мощность", "brightness"_a = "Яркость");
    cout.unsetf(ios::left);
    cout << string(106, '-') << endl;
    cout.setf(ios::right, ios::adjustfield);
    fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|{brightness:<20}|\n", "brand"_a = brand, "device_name"_a = device_name, "net_name"_a = net_name, "power"_a = power, "brightness"_a = brightness);
    cout.unsetf(ios::right);
    cout << string(106, '-') << endl;
}

void TV::ShowDevice(void) {
    cout << string(127, '-') << endl;
    cout.setf(ios::left, ios::adjustfield);
    fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|{resolution:<20}|{diagonal:<20}|\n", "brand"_a = "Бренд", "device_name"_a = "Название устройства", "net_name"_a = "Название в сети", "power"_a = "Мощность", "resolution"_a = "Разрешение", "diagonal"_a = "Диагональ");
    cout.unsetf(ios::left);
    cout << string(127, '-') << endl;
    cout.setf(ios::right, ios::adjustfield);
    fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|{resolution:<20}|{diagonal:<20}|\n", "brand"_a = brand, "device_name"_a = device_name, "net_name"_a = net_name, "power"_a = power, "resolution"_a = resolution, "diagonal"_a = diagonal);
    cout.unsetf(ios::right);
    cout << string(127, '-') << endl;
}

void Conditioner::ShowDevice(void) {
    cout << string(106, '-') << endl;
    cout.setf(ios::left, ios::adjustfield);
    fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|{target_temperature:<20}|\n", "brand"_a = "Бренд", "device_name"_a = "Название устройства", "net_name"_a = "Название в сети", "power"_a = "Мощность", "target_temperature"_a = "Целевая температура");
    cout.unsetf(ios::left);
    cout << string(106, '-') << endl;
    cout.setf(ios::right, ios::adjustfield);
    fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|{target_temperature:<20}|\n", "brand"_a = brand, "device_name"_a = device_name, "net_name"_a = net_name, "power"_a = power, "target_temperature"_a = target_temperature);
    cout.unsetf(ios::right);
    cout << string(106, '-') << endl;
}

void Lightbulb::RedactDevice(void) {
    Device::RedactDevice();

    int brightness;
    while(true) {
        cout << "Введите яркость лампочки: ";
        cin >> brightness;
        if(cin.good() && brightness > 0)
            break;
        cin.clear();
        cout << "Ошибка. Введите число больше 0" << endl;
        cin.ignore(10, '\n');
    }
    cin.ignore();
    set_brightness(brightness);
}

void TV::RedactDevice(void) {
    Device::RedactDevice();

    string resolution;
    float diagonal;
    cout << "Введите разрешение телевизора: ";
    getline(cin, resolution);
    while(true) {
        cout << "Введите диагональ телевизора: ";
        cin >> diagonal;
        if(cin.good() && diagonal > 0)
            break;
        cin.clear();
        cout << "Ошибка. Введите число больше 0" << endl;
        cin.ignore(10, '\n');
    }
    cin.ignore();
    set_resolution(resolution);
    set_diagonal(diagonal);
}

void Conditioner::RedactDevice(void) {
    Device::RedactDevice();

    int target_temperature;
    while(true) {
        cout << "Введите целевую температуру: ";
        cin >> target_temperature;
        if(cin.good() && target_temperature > 0)
            break;
        cin.clear();
        cout << "Ошибка. Введите число больше 0" << endl;
        cin.ignore(10, '\n');
    }
    cin.ignore();
    set_target_temperature(target_temperature);
}


int Lightbulb::get_brightness(void) {
    return brightness;
}

void Lightbulb::set_brightness(int b) {
    this->brightness = b;
}

string TV::get_resolution(void) {
    return resolution;
}

float TV::get_diagonal(void) {
    return diagonal; 
}

void TV::set_resolution(string r) {
    this->resolution = r;
}

void TV::set_diagonal(float d) {
    this->diagonal = d;
}

int Conditioner::get_target_tempeture(void) {
    return target_temperature;
}

void Conditioner::set_target_temperature(int tt) {
    this->target_temperature = tt;
}

string Room::get_net_name(void) {
    return net_name;
}
Device** Room::get_devices(void) {
    return devices;
}

int Room::get_device_counter(void) {
    return device_counter;
}

void Room::set_net_name(string nn) {
    this->net_name = nn;
}

void Room::set_devices(Device** d) {
    this->devices = d;
}

void Room::set_device_counter(int dc) {
    this->device_counter = dc;
}

void Room::ShowDevices(void) {

    if(device_counter == 0) {
        cout << "Нет устройств" << endl;
        return;
    }

    cout << "\n\n\n" << string(85, '-') << endl;
    fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = "Бренд", "device_name"_a = "Название устройства", "net_name"_a = "Название в сети", "power"_a = "Мощность");
    cout << string(85, '-') << endl;
    cout.setf(ios::right, ios::adjustfield);
    for(int i = 0; i < device_counter; i++) {
        fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = devices[i]->get_brand(), "device_name"_a = devices[i]->get_device_name(), "net_name"_a = devices[i]->get_net_name(), "power"_a = devices[i]->get_power());
        cout << string(85, '-') << endl;
    }
    cout << "\n\n\n" << endl;
}

void Room::AddDevice(void) {
    int choice = -1;
    do {
        cout << string(50, '=') << endl;
        cout << "1. Добавить лампочку" << endl;
        cout << "2. Добавить телевизор" << endl;
        cout << "3. Добавить кондиционер" << endl;
        cout << "0. Выход" << endl;
        cout << string(50, '=') << endl;

        while(true) {
            cout << "Ваш выбор: ";
            cin >> choice;
            if(cin.good())
                break;
            cin.clear();
            cout << "Ошибка введите число" << endl;
            cin.ignore(10, '\n');
        }
        cin.ignore();

        if(choice == 0) {
            break;
        }

        if(choice != 0 && choice >= 1 && choice <= 3) {
            Device **new_devices = new Device*[device_counter + 1];
            for(int i = 0; i < device_counter; i++) {
                new_devices[i] = devices[i];
            }
            new_devices[device_counter] = nullptr;
            delete[] devices;
            devices = new_devices;
            device_counter++;
        }

        switch(choice) {
            case 1:
                devices[device_counter - 1] = new Lightbulb();
                break;
            case 2:
                devices[device_counter - 1] = new TV();
                break;
            case 3:
                devices[device_counter - 1] = new Conditioner();
                break;
            default:
                cout << "Ошибка. Повторите попытку" << endl;
                break;
        }
        devices[device_counter - 1]->AddDevice();
    } while (choice != 0);
}

void Room::DeleteDevice(void) {
    if(device_counter == 0) {
        cout << "Нет устройств" << endl;
        return;
    }

    string device_name;

    ShowDevices();

    cout << "Введите название устройства: ";
    getline(cin, device_name);
    for(int i = 0; i < device_counter; i++) {
        if(device_name == devices[i]->get_device_name()) {
            Device **new_devices = new Device*[device_counter - 1];
            for(int j = 0; j < device_counter - 1; j ++) {
                if(j < i) {
                    new_devices[j] = devices[j];
                } else {
                    new_devices[j] = devices[j + 1];
                }
            }
            delete devices[i];
            delete[] devices;
            devices = new_devices;
            device_counter--;
            return;
        }
    }
    cout << "Устройство с таким названием не найдено" << endl;
}

void Room::RedactDevice(void) {
    if(device_counter == 0) {
        cout << "Нет устройств" << endl;
        return;
    }

    ShowDevices();

    int device_number;

    while(true) {
        cout << "Введите номер устройсва, которое хотите отредактировать:" << endl;
        cin >> device_number;
        if(cin.good() && device_number > 0 && device_number <= device_counter)
            break;
        cin.clear();
        cout << "Ошибка. Введите число от 1 до " << device_counter << endl;
        cin.ignore(10, '\n');
    }
    cin.ignore();
    devices[device_number - 1]->RedactDevice();
}

void Room::SortDevices(void) {

    if(device_counter == 0) {
        cout << "Нет устройств" << endl;
        return;
    }

    int choice = -1;
    Device **new_devices = new Device*[device_counter];
    for(int i = 0; i < device_counter; i++) {
        new_devices[i] = devices[i];
    }

    cout << "\n\n\n" << string(50, '=') << endl;
    cout << "\n1. Вывести по названию бренда" << endl;
    cout << "2. Вывести по названию устройства" << endl;
    cout << "3. Вывести по названию устройства в сети" << endl;
    cout << "4. Вывести по мощности" << endl;
    cout << "0. Выход\n" << endl;
    cout << string(50, '=') << "\n\n\n" << endl;

    while(true) {
        cout << "Ваш выбор: ";
        cin >> choice;
        if(cin.good())
            break;
        cin.clear();
        cout << "Ошибка. Введите число" << endl;
        cin.ignore(10, '\n');
    }
    cin.ignore();

    Device *temp;

    switch (choice) {
    case 1:
        for(int i = 0; i < device_counter - 1; i++) {
            for(int j = 0; j < device_counter - i - 1; j++) {
                if(new_devices[j]->get_brand() < new_devices[j + 1]->get_brand()) {
                    temp = new_devices[j];
                    new_devices[j] = new_devices[j + 1];
                    new_devices[j + 1] = temp;
                }
            }
        }
        cout << "\n\n\n" << string(85, '-') << endl;
        cout.setf(ios::left, ios::adjustfield);
        fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = "Бренд", "device_name"_a = "Название устройства", "net_name"_a = "Название в сети", "power"_a = "Мощность");
        cout << string(85, '-') << endl;
        cout.setf(ios::right, ios::adjustfield);
        for(int i = 0; i < device_counter; i++) {
            fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = new_devices[i]->get_brand(), "device_name"_a = new_devices[i]->get_device_name(), "net_name"_a = new_devices[i]->get_net_name(), "power"_a = new_devices[i]->get_power());
            cout << string(85, '-') << endl;
        }
        cout << "\n\n\n" << endl;
        break;
    case 2:
        for(int i = 0; i < device_counter - 1; i++) {
            for(int j = 0; j < device_counter - i - 1; j++) {
                if(new_devices[j]->get_device_name() < new_devices[j + 1]->get_device_name()) {
                    temp = new_devices[j];
                    new_devices[j] = new_devices[j + 1];
                    new_devices[j + 1] = temp;
                }
            }
        }
        cout << "\n\n\n" << string(85, '-') << endl;
        cout.setf(ios::left, ios::adjustfield);
        fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = "Бренд", "device_name"_a = "Название устройства", "net_name"_a = "Название в сети", "power"_a = "Мощность");
        cout << string(85, '-') << endl;
        cout.setf(ios::right, ios::adjustfield);
        for(int i = 0; i < device_counter; i++) {
            fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = new_devices[i]->get_brand(), "device_name"_a = new_devices[i]->get_device_name(), "net_name"_a = new_devices[i]->get_net_name(), "power"_a = new_devices[i]->get_power());
            cout << string(85, '-') << endl;
        }
        cout << "\n\n\n" << endl;
        break;
    case 3:
        for(int i = 0; i < device_counter - 1; i++) {
            for(int j = 0; j < device_counter - i - 1; j++) {
                if(new_devices[j]->get_net_name() < new_devices[j + 1]->get_net_name()) {
                    temp = new_devices[j];
                    new_devices[j] = new_devices[j + 1];
                    new_devices[j + 1] = temp;
                }
            }
        }
        cout << "\n\n\n" << string(85, '-') << endl;
        cout.setf(ios::left, ios::adjustfield);
        fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = "Бренд", "device_name"_a = "Название устройства", "net_name"_a = "Название в сети", "power"_a = "Мощность");
        cout << string(85, '-') << endl;
        cout.setf(ios::right, ios::adjustfield);
        for(int i = 0; i < device_counter; i++) {
            fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = new_devices[i]->get_brand(), "device_name"_a = new_devices[i]->get_device_name(), "net_name"_a = new_devices[i]->get_net_name(), "power"_a = new_devices[i]->get_power());
            cout << string(85, '-') << endl;
        }
        cout << "\n\n\n" << endl;
        break;
    case 4:
        for(int i = 0; i < device_counter - 1; i++) {
            for(int j = 0; j < device_counter - i - 1; j++) {
                if(new_devices[j]->get_power() < new_devices[j + 1]->get_power()) {
                    temp = new_devices[j];
                    new_devices[j] = new_devices[j + 1];
                    new_devices[j + 1] = temp;
                }
            }
        }
        cout << "\n\n\n" << string(85, '-') << endl;
        cout.setf(ios::left, ios::adjustfield);
        fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = "Бренд", "device_name"_a = "Название устройства", "net_name"_a = "Название в сети", "power"_a = "Мощность");
        cout << string(85, '-') << endl;
        cout.setf(ios::right, ios::adjustfield);
        for(int i = 0; i < device_counter; i++) {
            fmt::print("|{brand:<20}|{device_name:<20}|{net_name:<20}|{power:<20}|\n", "brand"_a = new_devices[i]->get_brand(), "device_name"_a = new_devices[i]->get_device_name(), "net_name"_a = new_devices[i]->get_net_name(), "power"_a = new_devices[i]->get_power());
            cout << string(85, '-') << endl;
        }
        cout << "\n\n\n" << endl;
        break;
    case 0:
        break;
    default:
        cout << "Ошибка. Повторите попытку" << endl;
        break;
    }
    delete[] new_devices;
}

void Room::FindDevice(void) {
    if(device_counter == 0) {
        cout << "Нет устройств" << endl;
        return;
    }

    string device_name;

    cout << "Введите название устройства: ";
    getline(cin, device_name);

    for(int i = 0; i < device_counter; i++) {
        if(device_name == devices[i]->get_device_name()) {
            devices[i]->ShowDevice();
            return;
        }
    }
    cout << "Устройство с таким названием не найдено" << endl;
}

int SmartHome::get_room_counter(void) {
    return room_counter;
}

Room** SmartHome::get_rooms(void) {
    return rooms;
}

void SmartHome::set_room_counter(int rc) {
    this->room_counter = rc;
}

void SmartHome::set_rooms(Room** r) {
    this->rooms = r;
}

void SmartHome::ShowRooms(void) {
    cout << "\n\n\n" << string(43, '-') << endl;
    cout.setf(ios::left, ios::adjustfield);
    fmt::print("|{room_name:<20}|{number_of_devices:<20}|\n", "room_name"_a = "Название комнаты", "number_of_devices"_a = "Количество устройств");
    cout << string(43, '-') << endl;
    for(int i = 0; i < room_counter; i++) {
        fmt::print("|{room_name:<20}|{number_of_devices:<20}|\n", "room_name"_a = rooms[i]->get_net_name(), "number_of_devices"_a = rooms[i]->get_device_counter());
        cout << string(43, '-') << endl;
    }
    cout << "\n\n\n" << endl;
}

void SmartHome::AddRoom(void) {

    bool error = false;
    string room_name;
    while(true) {
        cout << "Введите название комнаты: ";
        getline(cin, room_name);
        for(int i = 0; i < room_counter; i++) {
            if(room_name == rooms[i]->get_net_name()) {
                cout << "Ошибка. Комната с таким названием уже существует" << endl;
                cin.ignore(30, '\n');
                error = true;
                break;
            }
            error = false;
        }
        if(error == true) {
            continue;
        }
        if(room_name.length() <= 40)
            break;
        cout << "Ошибка. Слишком длинное название. Максимальная длина названия - 40 символов" << endl;
        cin.ignore(20, '\n');
    }
    if(error == false) {
        Room **new_rooms = new Room*[room_counter + 1];
        for(int i = 0; i < room_counter; i++) {
            new_rooms[i] = rooms[i];
        }
        new_rooms[room_counter] = nullptr;
        delete[] rooms;
        rooms = new_rooms;
        rooms[room_counter] = new Room(room_name, 0);
        room_counter++;
    }
}

void SmartHome::DeleteRoom(void) {

    string room_name;
    cout << "Введите название комнаты, которую хотите удалить: ";
    getline(cin, room_name);
    for(int i = 0; i < room_counter; i++) {
        if(room_name == rooms[i]->get_net_name()) {
            delete rooms[i];
            Room **new_rooms = new Room*[room_counter - 1];
            for(int j = 0; j < room_counter - 1; j++) {
                if(j < i) {
                    new_rooms[j] = rooms[j];
                } else {
                    new_rooms[j] = rooms[j + 1];
                }
            }
            delete[] rooms;
            rooms = new_rooms;
            room_counter--;
            break;
        }
    }
}

void SmartHome::WorkWithRoom(void) {

    int room_number = -1;
    ShowRooms();

    cout << "С какой комнатой вы хотите работать? (Введите 0, если передумали)" << endl;
    while (true) {
        cout << "Ваш выбор: ";
        cin >> room_number;
        if(!cin.bad() && (room_number >= 0 && room_number <= get_room_counter()))
            break;
        cin.clear();
        cout << "Ошибка. Введите число от 1 до " << room_counter << endl;
        cin.ignore(10, '\n');
    }
    cin.ignore();
    if(room_number == 0) {
        return;
    } else {

        int choice = -1;

        do {
            cout << "\n\n\n" << string(50, '=') << endl;
            cout << "\n1. Показать устройства в этой комнате" << endl;
            cout << "2. Добавить устройство" << endl;
            cout << "3. Удалить устройство" << endl;
            cout << "4. Редактировать устройство" << endl;
            cout << "5. Поиск устройства" << endl;
            cout << "6. Вывести отсортированный список устройств" << endl;
            cout << "0. Выход\n" << endl;
            cout << string(50, '=') << "\n\n\n" << endl;

            while(true) {
                cout << "Ваш выбор: ";
                cin >> choice;
                if(cin.good())
                    break;
                cin.clear();
                cout << "Ошибка. Введите число" << endl;
                cin.ignore(10, '\n');
            }
            cin.ignore();

            switch (choice) {
                case 1:
                    rooms[room_number - 1]->ShowDevices();
                    break;
                case 2:
                    rooms[room_number - 1]->AddDevice();
                    break;
                case 3:
                    rooms[room_number - 1]->DeleteDevice();
                    break;
                case 4:
                    rooms[room_number - 1]->RedactDevice();
                    break;
                case 5:
                    rooms[room_number - 1]->FindDevice();
                    break;
                case 6:
                    rooms[room_number - 1]->SortDevices();
                    break;
                case 0:
                    break;                
                default:
                    cout << "Ошибка. Повторите попытку" << endl;
                    break;
            }
        } while (choice != 0);
    }
}

void lab1(void);