#include "Alert.h"

#include <iostream>

using namespace std;

AlertList::AlertList() {
    head = nullptr;
    nextAlertID = 1;
}

AlertList::~AlertList() {
    AlertNode* current = head;

    while (current != nullptr) {
        AlertNode* next = current->next;
        delete current;
        current = next;
    }
}

bool AlertList::addAlert(const string& ip, const string& description, int severity, Alert& addedAlert) {
    if (severity < 1 || severity > 100) {
        cout << "\nSeverity must be between 1 and 100.\n";
        return false;
    }

    
    addedAlert.alertID = nextAlertID;
    addedAlert.deviceIP = ip;
    addedAlert.description = description;
    addedAlert.severity = severity;

    AlertNode* newNode = new AlertNode;
    newNode->data = addedAlert;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
    } else {
        AlertNode* current = head;

        while (current->next != nullptr) {
            current = current->next;
        }

        current->next = newNode;
    }
    nextAlertID++;
    cout << "\nSecurity alert added successfully!\n";
    return true;
}

void AlertList::displayAlerts() const {
    if (head == nullptr) {
        cout << "\nNo security alerts found.\n";
        return;
    }

    AlertNode* current = head;

    cout << "\n========== SECURITY ALERTS ==========\n";

    while (current != nullptr) {
        cout << "\nAlert ID: " << current->data.alertID << endl;
        cout << "\nDevice IP: " << current->data.deviceIP << endl;
        cout << "\nDescription: " << current->data.description << endl;
        cout << "\nSeverity: " << current->data.severity << endl;

        current = current->next;
    }

    cout << "\n=====================================\n";
}

void AlertList::sortBySeverity() {
    if (head == nullptr || head->next == nullptr) {
        cout << "\nNot enough alerts to sort.\n";
        return;
    }

    bool swapped;

    do {
        swapped = false;

        AlertNode* current = head;

        while(current->next != nullptr) {
            if (current->data.severity < current->next->data.severity) {
                Alert temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;

                swapped = true;
            }

            current = current->next;
        }
    } while (swapped);

    cout << "\nAlerts sorted by severity (highest first).\n";
}