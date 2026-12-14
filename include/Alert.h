#ifndef ALERT_H
#define ALERT_H

#include <string>

using namespace std;

struct Alert{
    int alertID;
    string deviceIP;
    string description;
    int severity;
};

struct AlertNode {
    Alert data;
    AlertNode* next;
};
 
class AlertList {
    private:
        AlertNode* head;
        int nextAlertID;

    public:
        AlertList();
        ~AlertList();

        bool addAlert(const string& ip, const string& description, int severity, Alert& addedAlert);

        void displayAlerts() const;
        void sortBySeverity();
};


#endif