#ifndef NETWORK_H
#define NETWORK_H

#include <string>
using namespace std;

class Network {
    private:
        static const int MAX_DEVICES = 50;
        string devices[MAX_DEVICES];
        int adjacencyMatrix[MAX_DEVICES][MAX_DEVICES];

        int deviceCount;

        int findDeviceIndex(const string& ip) const;
        void DFSHelper(int index, bool visited[]) const;

    public:
        Network();
        bool addVertex(const string& ip);
        bool removeVertex(const string& ip);

        bool addConnection(const string& ip1, const string& ip2, int riskLevel);

        void displayNetwork() const;

        void BFS(const string& startIp) const;
        void DFS(const string& startIp) const;

        void Dijkstra(const string& startIP, const string& destinationIP) const;
};



#endif