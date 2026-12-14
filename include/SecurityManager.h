#ifndef SECURITY_MANAGER_H
#define SECURITY_MANAGER_H

#include "Alert.h"

#include <queue>
#include <vector>

using namespace std;

struct CompareSeverity {
    bool operator()(const Alert& a, const Alert & b) const {
        if (a.severity == b.severity) {
            return a.alertID > b.alertID;
        }

        return a.severity < b.severity;
    }
};

class SecurityManager {
private:
    queue<Alert> incomingAlerts;

    priority_queue<Alert, vector<Alert>, CompareSeverity> priorityAlerts;

    AlertList alertHistory;

public:
    void addAlert(const string& ip, const string& description, int severity);
    void transferIncomingAlerts();
    void processNextAlerts();
    void displayIncomingAlerts() const;
    void displayPendingAlerts() const;
    void displayAlertHistory() const;
    void sortAlertHistory();
};

#endif