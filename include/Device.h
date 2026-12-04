#ifndef DEVICE_H
#define DEVICE_H
#include <string>

using namespace std;

struct Device {
    string ipAddress;
    string hostname;
    string deviceType;
    int riskLevel;

    Device();
    Device(string ip, string name, string type, int risk);
};

class DeviceTable {
private:
    static const int TABLE_SIZE = 101;

    Device devices[TABLE_SIZE];
    bool occupied[TABLE_SIZE];
    bool deleted[TABLE_SIZE];

    int hashFunction(const string& ip) const;

public:
    DeviceTable();
    
    bool addDevice(const Device& device);
    bool searchDevice(const string& ip, Device& result) const;
    bool removeDevice(const string& ip);

    void displayAll() const;

};


#endif