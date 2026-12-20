// Graph: the map of the hospital.
// Departments are the nodes and corridors are the edges (length in metres).
// It is not a complete graph: only departments that really share a corridor
// are connected.
#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include "Input.h"
using namespace std;

const string DEPARTMENT_LABEL = "Department: ";
const string CORRIDOR_LABEL = "Corridor: ";
const int NO_ROUTE = 1000000000;

struct Corridor
{
    int to;        // position of the other department in the list
    int metres;
};

class Graph
{
private:
    // Adjacency list. Example: if departments[0] is "Entrance", then
    // corridors[0] holds every corridor that starts at the Entrance.
    vector<string> departments;
    vector<vector<Corridor>> corridors;

    void removeOneWay(int from, int to)
    {
        for (size_t i = 0; i < corridors[from].size(); i++)
        {
            if (corridors[from][i].to == to)
            {
                corridors[from].erase(corridors[from].begin() + i);
                return;
            }
        }
    }

    void visitDepthFirst(int current, vector<bool>& visited) const
    {
        visited[current] = true;
        cout << departments[current] << "\n";

        for (const Corridor& corridor : corridors[current])
        {
            if (!visited[corridor.to])
                visitDepthFirst(corridor.to, visited);
        }
    }

    // The closest department that Dijkstra has not finished yet, or -1.
    int closestUnfinished(const vector<int>& distance, const vector<bool>& finished) const
    {
        int closest = -1;
        for (size_t i = 0; i < departments.size(); i++)
        {
            if (!finished[i] && distance[i] < NO_ROUTE && (closest == -1 || distance[i] < distance[closest]))
                closest = i;
        }
        return closest;
    }

    // Example: "Corridor: Entrance <-> Reception (10 m)"
    bool addCorridorFromLine(const string& line)
    {
        size_t arrow = line.find(" <-> ");
        size_t bracket = line.rfind(" (");
        if (arrow == string::npos || bracket == string::npos || bracket < arrow)
            return false;

        string from = line.substr(CORRIDOR_LABEL.size(), arrow - CORRIDOR_LABEL.size());
        string to = line.substr(arrow + 5, bracket - arrow - 5);
        string length = line.substr(bracket + 2);      // "10 m)"

        int metres;
        return toInt(length.substr(0, length.find(' ')), metres) && addCorridor(from, to, metres);
    }

public:
    vector<string> departmentNames() const
    {
        return departments;
    }

    // Position of a department in the list, or -1 if it is not on the map.
    int positionOf(const string& name) const
    {
        for (size_t i = 0; i < departments.size(); i++)
        {
            if (departments[i] == name)
                return i;
        }
        return -1;
    }

    bool hasCorridor(int from, int to) const
    {
        for (const Corridor& corridor : corridors[from])
        {
            if (corridor.to == to)
                return true;
        }
        return false;
    }

    bool addDepartment(const string& name)
    {
        if (positionOf(name) != -1)
            return false;
        departments.push_back(name);
        corridors.push_back({});
        return true;
    }

    // People can walk both ways, so the corridor is added to both sides.
    bool addCorridor(const string& fromName, const string& toName, int metres)
    {
        int from = positionOf(fromName);
        int to = positionOf(toName);
        if (from == -1 || to == -1 || from == to || metres <= 0 || hasCorridor(from, to))
            return false;

        corridors[from].push_back({to, metres});
        corridors[to].push_back({from, metres});
        return true;
    }

    bool removeCorridor(const string& fromName, const string& toName)
    {
        int from = positionOf(fromName);
        int to = positionOf(toName);
        if (from == -1 || to == -1 || !hasCorridor(from, to))
            return false;

        removeOneWay(from, to);
        removeOneWay(to, from);
        return true;
    }

    void showMap() const
    {
        for (size_t i = 0; i < departments.size(); i++)
        {
            cout << departments[i] << "\n";
            for (const Corridor& corridor : corridors[i])
                cout << "    -> " << departments[corridor.to] << " (" << corridor.metres << " m)\n";
        }
    }

    // Breadth-first: visit the nearest neighbours first, using a queue.
    void breadthFirst(const string& startName) const
    {
        int start = positionOf(startName);
        if (start == -1)
            return;

        vector<bool> visited(departments.size(), false);
        queue<int> waiting;
        waiting.push(start);
        visited[start] = true;

        while (!waiting.empty())
        {
            int current = waiting.front();
            waiting.pop();
            cout << departments[current] << "\n";

            for (const Corridor& corridor : corridors[current])
            {
                if (!visited[corridor.to])
                {
                    visited[corridor.to] = true;
                    waiting.push(corridor.to);
                }
            }
        }
    }

    // Depth-first: follow one corridor as far as possible, then come back.
    void depthFirst(const string& startName) const
    {
        int start = positionOf(startName);
        if (start == -1)
            return;

        vector<bool> visited(departments.size(), false);
        visitDepthFirst(start, visited);
    }

    // Dijkstra's algorithm. Returns the departments to walk through and puts
    // the total length in totalMetres. The list is empty if there is no route.
    // Example: Entrance to ICU gives {Entrance, Emergency, ICU} and 40.
    vector<string> shortestRoute(const string& startName, const string& endName, int& totalMetres) const
    {
        int start = positionOf(startName);
        int end = positionOf(endName);
        if (start == -1 || end == -1)
            return {};

        vector<int> distance(departments.size(), NO_ROUTE);
        vector<int> cameFrom(departments.size(), -1);
        vector<bool> finished(departments.size(), false);
        distance[start] = 0;

        int current = closestUnfinished(distance, finished);
        while (current != -1)
        {
            finished[current] = true;
            for (const Corridor& corridor : corridors[current])
            {
                int newDistance = distance[current] + corridor.metres;
                if (newDistance < distance[corridor.to])
                {
                    distance[corridor.to] = newDistance;
                    cameFrom[corridor.to] = current;
                }
            }
            current = closestUnfinished(distance, finished);
        }

        if (distance[end] == NO_ROUTE)
            return {};

        // Walk backwards from the end to the start to collect the route.
        totalMetres = distance[end];
        vector<string> route;
        for (int i = end; i != -1; i = cameFrom[i])
            route.insert(route.begin(), departments[i]);
        return route;
    }

    void printRoute(const string& startName, const string& endName) const
    {
        int totalMetres = 0;
        vector<string> route = shortestRoute(startName, endName, totalMetres);
        if (route.empty())
        {
            cout << "No route from " << startName << " to " << endName << ".\n";
            return;
        }

        cout << "Shortest route: " << route[0];
        for (size_t i = 1; i < route.size(); i++)
            cout << " -> " << route[i];
        cout << " (" << totalMetres << " m)\n";
    }

    bool loadFrom(const string& fileName)
    {
        departments.clear();
        corridors.clear();

        ifstream file(fileName);
        if (!file)
        {
            cout << fileName << ": not found. Run the program from the project folder.\n";
            return false;
        }

        string line;
        while (getline(file, line))
        {
            if (line == "")
                continue;

            bool added = false;
            if (line.find(DEPARTMENT_LABEL) == 0)
                added = addDepartment(line.substr(DEPARTMENT_LABEL.size()));
            else if (line.find(CORRIDOR_LABEL) == 0)
                added = addCorridorFromLine(line);

            if (!added)
            {
                cout << fileName << ": cannot read this line: " << line << "\n";
                return false;
            }
        }

        cout << fileName << ": loaded " << departments.size() << " departments\n";
        return true;
    }

    void saveTo(const string& fileName) const
    {
        ofstream file(fileName);
        if (!file)
        {
            cout << "Could not write " << fileName << "\n";
            return;
        }

        for (const string& name : departments)
            file << DEPARTMENT_LABEL << name << "\n";
        file << "\n";

        // Each corridor is stored on both sides, so write it only once.
        for (int from = 0; from < (int)departments.size(); from++)
        {
            for (const Corridor& corridor : corridors[from])
            {
                if (from < corridor.to)
                    file << CORRIDOR_LABEL << departments[from] << " <-> " << departments[corridor.to]
                         << " (" << corridor.metres << " m)\n";
            }
        }
    }
};
