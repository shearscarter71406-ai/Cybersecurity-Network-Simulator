#include "Device.h"
#include <iostream>

using namespace std;

Device::Device() {
    ipAddress = "";
    hostname = "";
    deviceType = "";
    riskLevel = 0;
}

Device::Device(string ip, string name, string type, int risk){
    ipAddress = ip;
    hostname = name;
    deviceType = type;
    riskLevel = risk;
}

DeviceTable::DeviceTable() {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        occupied[i] = false;
        deleted[i] = false;
    }
}

int DeviceTable::hashFunction(const string& ip) const {
    unsigned int hash = 0;

    for (int i = 0; i < static_cast<int>(ip.length()); ++i) {
        hash = (hash * 31 + ip[i]) % TABLE_SIZE;
    }

    return hash;
}

// Add a device to the table
bool DeviceTable::addDevice(const Device& device) {
    int index = hashFunction(device.ipAddress);

    int firstDeleted = -1;
    int firstEmpty = -1;

    // Scan the entire table to check for duplicates
    for (int i = 0; i < TABLE_SIZE; i++) {
        int current = (index + i) % TABLE_SIZE;

        if (occupied[current]) {

            // Reject duplicate IP addresses
            if (devices[current].ipAddress == device.ipAddress) {
                return false;
            }

        }
        else if (deleted[current]) {

            if (firstDeleted == -1) {
                firstDeleted = current;
            }

        }
        else {

            if (firstEmpty == -1) {
                firstEmpty = current;
            }
        }
    }

    // Prefer reusing a deleted position
    int insertPosition = (firstDeleted != -1)
        ? firstDeleted : firstEmpty;

    // No available positions
    if (insertPosition == -1) {
        return false;
    }

    devices[insertPosition] = device;
    occupied[insertPosition] = true;
    deleted[insertPosition] = false;

    return true;
}

bool DeviceTable::searchDevice(const string& ip, Device& result) const {
    int index = hashFunction(ip);

    for (int i = 0; i < TABLE_SIZE; i++) {
        int current = (index + i) % TABLE_SIZE;

        if (!occupied[current] && !deleted[current]) {
            return false;
        }

        if (occupied[current] && devices[current].ipAddress == ip) {
            result = devices[current];
            return true;
        }
    }

    return false;
}

bool DeviceTable::removeDevice(const string& ip) {
    int index = hashFunction(ip);

    for (int i = 0; i < TABLE_SIZE; i++) {
        int current = (index + i) % TABLE_SIZE;

        if (!occupied[current] && !deleted[current]) {
            return false;
        }

        if (occupied[current] && devices[current].ipAddress == ip) {
            occupied[current] = false;
            deleted[current] = true;
            return true;
        }
    }

    return false;
}

void DeviceTable::displayAll() const {
    bool found = false;

    cout << "Devices in the table:" << endl;
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (occupied[i]) {
            found = true;

            cout << "\nIP Address: " << devices[i].ipAddress;
            cout << "\nHostname: " << devices[i].hostname;
            cout << "\nDevice Type: " << devices[i].deviceType;
            cout << "\nRisk Level: " << devices[i].riskLevel;

            cout << "\n-----------------------------------";
        }
    }

    if (!found) {
        cout << "\nNo devices currently connected.\n";
    }

    cout << endl;
}