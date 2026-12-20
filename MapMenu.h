// The menu for the hospital map (the graph).
#pragma once
#include "HospitalData.h"

void addCorridor(Graph& map)
{
    string from = readOption("From", map.departmentNames());
    string to = readOption("To", map.departmentNames());
    int metres = readInt("Length in metres", 1, 10000);

    if (!map.addCorridor(from, to, metres))
    {
        cout << "These are the same department or are already connected.\n";
        return;
    }
    map.saveTo(MAP_FILE);
    cout << "Corridor added.\n";
}

void removeCorridor(Graph& map)
{
    string from = readOption("From", map.departmentNames());
    string to = readOption("To", map.departmentNames());

    if (!map.removeCorridor(from, to))
    {
        cout << "There is no corridor between them.\n";
        return;
    }
    map.saveTo(MAP_FILE);
    cout << "Corridor removed.\n";
}

void findRoute(const Graph& map)
{
    string from = readOption("From", map.departmentNames());
    string to = readOption("To", map.departmentNames());
    map.printRoute(from, to);
}

void mapMenu(Graph& map)
{
    while (true)
    {
        cout << "\n===== HOSPITAL MAP =====\n"
             << "1. Show Map\n"
             << "2. Shortest Route (Dijkstra)\n"
             << "3. Visit Departments Breadth First (BFS)\n"
             << "4. Visit Departments Depth First (DFS)\n"
             << "5. Add Corridor\n"
             << "6. Remove Corridor\n"
             << "7. Back\n";

        switch (readInt("Choose", 1, 7))
        {
            case 1: map.showMap(); break;
            case 2: findRoute(map); break;
            case 3: map.breadthFirst(readOption("Start from", map.departmentNames())); break;
            case 4: map.depthFirst(readOption("Start from", map.departmentNames())); break;
            case 5: addCorridor(map); break;
            case 6: removeCorridor(map); break;
            case 7: return;
        }
    }
}
