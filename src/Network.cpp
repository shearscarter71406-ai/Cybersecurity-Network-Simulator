#include "Network.h"
#include <iostream>

using namespace std;

Network::Network() {
    deviceCount = 0;

    for (int i = 0; i < MAX_DEVICES; i++) {
        for (int j = 0; j < MAX_DEVICES; j++) {
            adjacencyMatrix[i][j] = 0;
        }
    }
}

int Network::findDeviceIndex(const string& ip) const {
    for (int i = 0; i < deviceCount; i++) {
        if (devices[i] == ip) {
            return i;
        }
    }
    return -1;
}

bool Network::addVertex(const string& ip) {
    if (deviceCount >= MAX_DEVICES) {
        return false;
    }

    devices[deviceCount] = ip;
    deviceCount++;
    
    return true;
}

bool Network::removeVertex(const string& ip) {
    int index = findDeviceIndex(ip);

    if (index == -1) {
        return false;
    }
    //shifts devcice enteries
    for (int i = index; i < deviceCount -1; i++) {
        devices[i] = devices[i + 1];
    }
    //Remove matrix row
    for (int i = 0; i < deviceCount; i++) {
        for (int j = index; j < deviceCount - 1; j++) {
            adjacencyMatrix[i][j] = adjacencyMatrix[i][j + 1];
        }
    }
    //Remove matrix column
    for (int i = 0; i < deviceCount - 1; i++) {
        for (int j = index; j < deviceCount - 1; j++) {
            adjacencyMatrix[i][j] = adjacencyMatrix[i][j + 1];
        }
    } 


    deviceCount--;

    for (int i = 0; i < MAX_DEVICES; i++) {
        adjacencyMatrix[deviceCount][i] = 0;
        adjacencyMatrix[i][deviceCount] = 0;
    }

    return true;
}

bool Network:: addConnection(const string& ip1, const string& ip2, int riskLevel) {
    int index1 = findDeviceIndex(ip1);
    int index2 = findDeviceIndex(ip2);

    if (index1 == -1 || index2 == -1 || index1 == index2 || riskLevel < 1 || riskLevel > 100) {
        return false;
    }

    adjacencyMatrix[index1][index2] = riskLevel;
    adjacencyMatrix[index2][index1] = riskLevel;

    return true;
}

void Network::displayNetwork() const {
    if (deviceCount == 0) {
        cout << "\nNo devices in the network.\n";
        return;
    }

    cout << "\n==== Network Devices ====\n";

    for (int i = 0; i < deviceCount; i++) {
        cout << "\n" << devices[i] << " connected to: ";
        bool hasConnections = false;

        for (int j = 0; j < deviceCount; j++) {
            if (adjacencyMatrix[i][j] > 0) {
                cout << devices[j] << " (Risk: " << adjacencyMatrix[i][j] << ") ";
                hasConnections = true;
            }
        }
        if (!hasConnections) {
            cout << "No connections";
        }

        cout << endl;
    }
}

void Network::BFS(const string& startIP) const {
    int start = findDeviceIndex(startIP);

    if (start == -1) {
        cout << "\nStarting device not found.\n";
        return;
    }

    bool visited[MAX_DEVICES] = {};
    int queue[MAX_DEVICES];
    int front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    cout << "\nBFS traversal: ";

    while (front < rear) {
        int current = queue[front++];

        cout << devices[current] << " ";

        for (int i = 0; i < deviceCount; i++) {
            if (adjacencyMatrix[current][i] != 0 && !visited[i]) {
                visited[i] = true;
                queue[rear++] = i;
            }
        }
    }

    cout << endl;
}

void Network::DFSHelper(int vertex, bool visited[]) const {
    visited[vertex] = true;

    cout << devices[vertex] << " ";

    for (int i = 0; i < deviceCount; i++) {
        if (adjacencyMatrix[vertex][i] != 0 && !visited[i]) {
            DFSHelper(i, visited);
        }
    }
}

void Network::DFS(const string& startIP) const {
    int start = findDeviceIndex(startIP);

    if (start == -1) {
        cout << "\nStarting device not found.\n";
        return;
    }

    bool visited[MAX_DEVICES] = {};

    cout << "\nDFS traversal: ";
    DFSHelper(start, visited);

    cout << endl;

}