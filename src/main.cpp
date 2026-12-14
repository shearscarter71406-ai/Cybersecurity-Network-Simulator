
#include <iostream>
#include <limits>
#include "Device.h"
#include "Network.h"
#include "SecurityManager.h"

using namespace std;

// Display device information
void displayDevice(const Device& device) {
    cout << "\n====== Device Information ======\n";
    cout << "IP Address: " << device.ipAddress << endl;
    cout << "Hostname: " << device.hostname << endl;
    cout << "Device Type: " << device.deviceType << endl;
    cout << "Risk Level: " << device.riskLevel << endl;
    cout << "================================\n";
}

// Main menu
void displayMenu() {
    cout << "\n================================\n";
    cout << "Cybersecurity Network Defense Simulator\n";
    cout << "================================\n";
    cout << "1. Add Device\n";
    cout << "2. Search Device\n";
    cout << "3. Remove Device\n";
    cout << "4. Display All Devices\n";
    cout << "5. Display Network Topology\n";
    cout << "6. Add Network Connection\n";
    cout << "7. Breadth-First Search (BFS)\n";
    cout << "8. Depth-First Search (DFS)\n";
    cout << "9. Find Lowest-Risk Path (Dijkstra)\n";
    cout << "10. Add Security Alert\n";
    cout << "11. Display Incoming Alerts (FIFO)\n";
    cout << "12. Transfer Alerts to Priority Queue\n";
    cout << "13. Process Highest-Severity Alert\n";
    cout << "14. Display Pending Priority Alerts\n";
    cout << "15. Display Alert History\n";
    cout << "16. Sort Alert History\n";
    cout << "17. Exit\n";
    cout << "================================\n";
    cout << "Enter your choice: ";
}

int main() {
    DeviceTable deviceTable;
    Network network;
    SecurityManager securityManager;

    int choice = 0;

    cout << "Welcome to the Cybersecurity Network Defense Simulator!\n";

    do {
        displayMenu();

        if (!(cin >> choice)) {
            cout << "\nInvalid input. Please enter a menu number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {

            // Add Device
            case 1: {
                string ip, hostname, deviceType;
                int risk;

                cout << "\nEnter IP Address: ";
                cin >> ip;

                cout << "Enter Hostname: ";
                cin >> hostname;

                cout << "Enter Device Type: ";
                cin >> deviceType;

                cout << "Enter Risk Level (0-100): ";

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

                if (!deviceTable.addDevice(newDevice)) {
                    cout << "\nDevice with this IP already exists "
                         << "or the device table is full.\n";
                    break;
                }

                if (!network.addVertex(ip)) {
                    deviceTable.removeDevice(ip);
                    cout << "\nUnable to add device to the network graph.\n";
                    break;
                }

                cout << "\nDevice added successfully!\n";
                break;
            }

            // Search Device
            case 2: {
                string ip;
                Device result;

                cout << "\nEnter IP Address to search: ";
                cin >> ip;

                if (deviceTable.searchDevice(ip, result)) {
                    displayDevice(result);
                } else {
                    cout << "\nDevice not found.\n";
                }

                break;
            }

            // Remove Device
            case 3: {
                string ip;

                cout << "\nEnter IP Address to remove: ";
                cin >> ip;

                if (deviceTable.removeDevice(ip)) {
                    network.removeVertex(ip);
                    cout << "\nDevice removed successfully!\n";
                } else {
                    cout << "\nDevice not found.\n";
                }

                break;
            }

            // Display All Devices
            case 4:
                deviceTable.displayAll();
                break;

            // Display Network
            case 5:
                network.displayNetwork();
                break;

            // Add Network Connection
            case 6: {
                string ip1, ip2;
                int risk;

                cout << "\nEnter first device IP: ";
                cin >> ip1;

                cout << "Enter second device IP: ";
                cin >> ip2;

                cout << "Enter connection risk weight (1-100): ";

                if (!(cin >> risk)) {
                    cout << "Invalid risk weight.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }

                if (network.addConnection(ip1, ip2, risk)) {
                    cout << "\nConnection created successfully!\n";
                } else {
                    cout << "\nUnable to create connection. "
                         << "Check the device IPs and risk weight.\n";
                }

                break;
            }

            // BFS
            case 7: {
                string ip;

                cout << "\nEnter starting device IP: ";
                cin >> ip;

                network.BFS(ip);
                break;
            }

            // DFS
            case 8: {
                string ip;

                cout << "\nEnter starting device IP: ";
                cin >> ip;

                network.DFS(ip);
                break;
            }

            case 9: {
                string startIP, destinationIP;

                cout << "\nEnter starting device IP: ";
                cin >> startIP;

                cout << "Enter destination device IP: ";
                cin >> destinationIP;

                network.Dijkstra(startIP, destinationIP);
                break;
            }

            case 10: {
                string ip;
                string description;
                int severity;

                cout << "\nEnter device IP: ";
                cin >> ip;

                cout << "Enter alert description: ";
                getline(cin >> ws, description);

                cout << "Enter severity (1-100): ";

                if (!(cin >> severity)) {
                    cout << "Invalid severity.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                securityManager.addAlert(ip, description, severity);
                break;
            }

            case 11: {
                securityManager.displayIncomingAlerts();
                break;
            }

            case 12:
                securityManager.transferIncomingAlerts();
                break;

            case 13:
                securityManager.processNextAlerts();
                break;

            case 14:
                securityManager.displayPendingAlerts();
                break;

            case 15:
                securityManager.displayAlertHistory();
                break;

            case 16:
                securityManager.sortAlertHistory();
                break;

            // Exit
            case 17:
                cout << "\nShutting down the simulator...\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 17);

    cout << "\nExiting the Cybersecurity Network Defense Simulator. Goodbye!\n";

    return 0;
}
