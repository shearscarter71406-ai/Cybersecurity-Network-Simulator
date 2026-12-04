#include <iostream>
#include <limits>
#include "Device.h"

using namespace std;
//device info
void displayDevice(const Device& device) {
    cout << "\n====== Device Information ======\n";
    cout << "IP Address: " << device.ipAddress << endl;
    cout << "Hostname: " << device.hostname << endl;
    cout << "Device Type: " << device.deviceType << endl;
    cout << "Risk Level: " << device.riskLevel << endl;
    cout << "================================\n";
}

//main menu
void displayMenu() {
    cout << "\n================================\n";
    cout << "Device Management System\n";
    cout << "================================\n";
    cout << "1. Add Device\n";
    cout << "2. Search Device\n";
    cout << "3. Remove Device\n";
    cout << "4. Display All Devices\n";
    cout << "5. Exit\n";
    cout << "================================\n";
    cout << "Enter your choice: ";
}

int main() {
    DeviceTable network;

    int choice = 0;

    cout << "Welcome to the Device Management System!" << endl;

    do {
        displayMenu();
        
        if (!(cin >> choice)) {

            cout << "\nInvalid input. Please enter a number between 1 and 5." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                string ip, hostname, deviceType;
                int risk;

                cout << "\nEnter IP Address: ";
                cin >> ip;
                cout << "\nEnter Hostname: ";
                cin >> hostname;
                cout << "\nEnter Device Type: ";
                cin >> deviceType;
                cout << "\nEnter Risk Level (0-100): ";
                if (!(cin >> risk)) {
                    cout << "Invalid risk level.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                if (risk < 0 || risk > 100) {
                    cout << "Risk level must be between 0 and 100.\n";
                    break;
                }
                Device newDevice(ip, hostname, deviceType, risk);
                if (network.addDevice(newDevice)) {
                    cout << "\nDevice added successfully!\n";
                } 
                else {
                    cout << "\nDevice with this IP already exists.\n";
                }
                break;
            }

            case 2: {
                string ip;
                Device result;
                cout << "\nEnter IP Address to search: ";
                cin >> ip;

                if (network.searchDevice(ip, result)){
                    displayDevice(result);
                }
                else {
                    cout << "\nDevice not found.\n";
                }
                break;
            }

            case 3: {
                string ip;
                cout << "\nEnter IP Address to remove: ";
                cin >> ip;

                if (network.removeDevice(ip)) {
                    cout << "\nDevice removed successfully!\n";
                } else {
                    cout << "\nDevice not found.\n";
                }

                break;
            }

            case 4:
                network.displayAll();
                break;

            case 5:
                cout << "\nShutting down the Device Management System...\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }
    } while (choice != 5);

    cout << "\nExiting the Device Management System. Goodbye!" << endl;

    return 0;
}
