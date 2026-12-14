#include "SecurityManager.h"
#include <iostream>

using namespace std;

void SecurityManager::addAlert(const string& ip, const string& description, int severity) {
    Alert newAlert;

    if (alertHistory.addAlert(ip, description, severity, newAlert)) {
        incomingAlerts.push(newAlert);

        cout << "Alert added to incoming queue.\n";
    }
}

void SecurityManager::transferIncomingAlerts() {
    if (incomingAlerts.empty()) {
        cout << "\nNo incoming alerts to transfer.\n";
        return;
    }

    while (!incomingAlerts.empty()) {
        priorityAlerts.push(incomingAlerts.front());
        incomingAlerts.pop();
    }

    cout << "\nIncoming alerts transferred to priority queue.\n";
}

void SecurityManager::processNextAlerts() {
    if (priorityAlerts.empty()) {
        cout << "\nNo alerts waiting to be processed.\n";
        return;
    }

    Alert current = priorityAlerts.top();
    priorityAlerts.pop();

    cout << "\n========= PROCESSING SECURITY ALERT =========\n";
    cout << "Alert ID: " << current.alertID << endl;
    cout << "Device IP: " << current.deviceIP << endl;
    cout << "Description: " << current.description << endl;
    cout << "Severity: " << current.severity << endl;
    cout << "\nAlert processed successfully.\n";
    cout << "===============================================\n";
}

void SecurityManager::displayIncomingAlerts() const {
    if (incomingAlerts.empty()) {
        cout << "\nNo incoming alerts.\n";
        return;
    }

    queue<Alert> temp = incomingAlerts;

    cout << "\n========== INCOMING ALERTS (FIFO) ==========\n";

    while (!temp.empty()) {
        Alert current = temp.front();

        cout << "\nAlert ID: " << current.alertID;
        cout << "\nDevice IP: " << current.deviceIP;
        cout << "\nSeverity: " << current.severity << endl;

        temp.pop();
    }
}

void SecurityManager::displayPendingAlerts() const {
    if (priorityAlerts.empty()) {
        cout << "\nNo pending alerts.\n";
        return;
    }


    priority_queue<Alert, vector<Alert>, CompareSeverity> temp = priorityAlerts;

    cout << "\n========== PENDING ALERTS (PRIOIRTY) ==========\n";

    while (!temp.empty()) {
        Alert current = temp.top();

        cout << "\nAlert ID: " << current.alertID;
        cout << "\nDevice IP: " << current.deviceIP;
        cout << "\nSeverity: " << current.severity << endl;

        temp.pop();
    }
}

void SecurityManager::displayAlertHistory() const {
    alertHistory.displayAlerts();
}

void SecurityManager::sortAlertHistory() {
    alertHistory.sortBySeverity();
}