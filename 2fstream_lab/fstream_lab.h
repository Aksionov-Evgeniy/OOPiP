#pragma once
#include "../1iostream_lab/iostream_lab.h"

void Device::ToStruct(void) {
    strcpy(ds.brand, this->brand.c_str());
    strcpy(ds.device_name, this->device_name.c_str());
    strcpy(ds.net_name, this->net_name.c_str());
    ds.power = this->power;
}

void Device::ToObject(void) {
    this->brand = ds.brand;
    this->device_name = ds.device_name;
    this->net_name = ds.net_name;
    this->power = ds.power;
}

void Lightbulb::ToStruct(void) {
    strcpy(ls.base.brand, this->brand.c_str());
    strcpy(ls.base.device_name, this->device_name.c_str());
    strcpy(ls.base.net_name, this->net_name.c_str());
    ls.base.power = this->power;
    ls.brightness = this->brightness;
}

void Lightbulb::ToObject(void) {
    this->brand = ls.base.brand;
    this->device_name = ls.base.device_name;
    this->net_name = ls.base.net_name;
    this->power = ls.base.power;
    this->brightness = ls.brightness;
}

void TV::ToStruct(void) {
    strcpy(ts.base.brand, this->brand.c_str());
    strcpy(ts.base.device_name, this->device_name.c_str());
    strcpy(ts.base.net_name, this->net_name.c_str());
    ts.base.power = this->power;
    strcpy(ts.resolution, this->resolution.c_str());
    ts.diagonal = this->diagonal;
}

void TV::ToObject(void) {
    this->brand = ts.base.brand;
    this->device_name = ts.base.device_name;
    this->net_name = ts.base.net_name;
    this->power = ts.base.power;
    this->resolution = ts.resolution;
    this->diagonal = ts.diagonal;
}

void Conditioner::ToStruct(void) {
    strcpy(cs.base.brand, this->brand.c_str());
    strcpy(cs.base.device_name, this->device_name.c_str());
    strcpy(cs.base.net_name, this->net_name.c_str());
    cs.base.power = this->power;
    cs.target_temperature = this->target_temperature;
}

void Conditioner::ToObject(void) {
    this->brand = cs.base.brand;
    this->device_name = cs.base.device_name;
    this->net_name = cs.base.net_name;
    this->power = cs.base.power;
    this->target_temperature = cs.target_temperature;
}

void Room::ToStruct(void) {
    strcpy(rs.net_name, this->net_name.c_str());
    rs.device_counter = this->device_counter;
}

void Room::ToObject(void) {
    this->net_name = rs.net_name;
    this->device_counter = rs.device_counter;
}

istream& operator>>(istream& i, Device& lightbulb) {
    getline(i, lightbulb.brand);
    getline(i, lightbulb.device_name);
    getline(i, lightbulb.net_name);
    i >> lightbulb.power;
    i.ignore();
    return i;
}

ostream& operator<<(ostream& o, Device& lightbulb) {
    o << lightbulb.brand << '\n'
        << lightbulb.device_name << '\n'
        << lightbulb.net_name << '\n'
        << lightbulb.power << '\n';
    return o;
}

istream& operator>>(istream& i, Lightbulb& lightbulb) {
    i >> static_cast<Device&>(lightbulb);
    i >> lightbulb.brightness;
    i.ignore();
    return i;
}

ostream& operator<<(ostream& o, Lightbulb& lightbulb) {
    o << static_cast<Device&>(lightbulb) 
        << lightbulb.brightness << '\n';
    return o;
}

istream& operator>>(istream& i, TV& TV) {
    i >> static_cast<Device&>(TV);
    getline(i, TV.resolution);
    i >> TV.diagonal;
    i.ignore();
    return i;
}

ostream& operator<<(ostream& o, TV& TV) {
    o << static_cast<Device&>(TV)
        << TV.resolution << '\n'
        << TV.diagonal << '\n';
        return o;
}

istream& operator>>(istream& i, Conditioner& conditioner) {
    i >> static_cast<Device&>(conditioner);
    i >> conditioner.target_temperature;
    i.ignore();
    return i;
}

ostream& operator<<(ostream& o, Conditioner& conditioner) {
    o << static_cast<Device&>(conditioner)
        << conditioner.target_temperature << '\n';
        return o;   
}

void Device::SaveToFile(ofstream& out) {
    ToStruct();
    out.write(reinterpret_cast<const char*>(&ds), sizeof(DeviceStr));
}

void Device::LoadFromFile(ifstream& in) {
    in.read(reinterpret_cast<char*>(&ds), sizeof(DeviceStr));
    ToObject();
}

void Lightbulb::SaveToFile(ofstream& out) {
    ToStruct();
    out.write(reinterpret_cast<const char*>(&ls), sizeof(LightbulbStr));
}

void Lightbulb::LoadFromFile(ifstream& in) {
    in.read(reinterpret_cast<char*>(&ls), sizeof(LightbulbStr));
    ToObject();
}

void TV::SaveToFile(ofstream& out) {
    ToStruct();
    out.write(reinterpret_cast<const char*>(&ts), sizeof(TVStr));
}

void TV::LoadFromFile(ifstream& in) {
    in.read(reinterpret_cast<char*>(&ts), sizeof(TVStr));
    ToObject();
}

void Conditioner::SaveToFile(ofstream& out) {
    ToStruct();
    out.write(reinterpret_cast<const char*>(&cs), sizeof(ConditionerStr));
}

void Conditioner::LoadFromFile(ifstream& in) {
    in.read(reinterpret_cast<char*>(&cs), sizeof(ConditionerStr));
    ToObject();
}

void Room::RecordToFile(ofstream& out) {
    ToStruct();
    out.write(reinterpret_cast<const char*>(&rs), sizeof(RoomStr));

    for (int i = 0; i < device_counter; i++) {
        int type = static_cast<int>(devices[i]->GetType());
        out.write(reinterpret_cast<const char*>(&type), sizeof(int));
        devices[i]->SaveToFile(out);
    }
}

void Room::ReadFromFile(ifstream& in) {
    for (int i = 0; i < device_counter; i++) delete devices[i];
    delete[] devices;
    devices = nullptr;

    in.read(reinterpret_cast<char*>(&rs), sizeof(RoomStr));
    ToObject();
    devices = new Device*[device_counter];

    for (int i = 0; i < device_counter; i++) {
        int type;
        in.read(reinterpret_cast<char*>(&type), sizeof(int));
        switch (static_cast<DeviceType>(type)) {
            case DeviceType::LIGHTBULB:   devices[i] = new Lightbulb();   break;
            case DeviceType::TV:          devices[i] = new TV();          break;
            case DeviceType::CONDITIONER: devices[i] = new Conditioner(); break;
            default: devices[i] = new Device(); break;
        }
        devices[i]->LoadFromFile(in);
    }
}

void SmartHome::RecordToFile(string filename) {
    ofstream out;
    out.open(filename, ios::binary | ios::trunc);
    if(!out.is_open()) {
        cerr << "Ошибка открытия файла" << endl;
        return;
    }

    out.write(reinterpret_cast<char*>(&room_counter), sizeof(room_counter));

    for(int i = 0; i < room_counter; i++) {
        rooms[i]->RecordToFile(out);
    }
    out.close();
}

void SmartHome::ReadFromFile(string filename) {
    ifstream in;
    in.open(filename, ios::binary);
    if(!in.is_open()) {
        cerr << "Ошибка открытия файла" << endl;
        return;
    }

    for(int i = 0; i < room_counter; i++) {
        delete rooms[i];
    }
    delete[] rooms;
    rooms = nullptr;

    in.read(reinterpret_cast<char*>(&room_counter), sizeof(room_counter));
    rooms = new Room*[room_counter];
    for(int i = 0; i < room_counter; i++) {
        rooms[i] = new Room;
        rooms[i]->ReadFromFile(in);
    }
    in.close();
}

void lab2();