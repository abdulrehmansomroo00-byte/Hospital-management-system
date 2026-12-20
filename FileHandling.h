// Saves an AVL tree to a text file and loads it back.
// In the file every record is a few "label: value" lines followed by a line
// of dashes, so the files are easy to read in Notepad too.
#pragma once
#include <fstream>
#include "AVLTree.h"
#include "Records.h"

const string RECORD_END = "-------------------------";

template<class T>
void saveTree(const AVLTree<T>& tree, const string& fileName)
{
    ofstream file(fileName);
    if (!file)
    {
        cout << "Could not write " << fileName << "\n";
        return;
    }

    for (const T& record : tree.inorder())
        file << record.toText() << RECORD_END << "\n";
}

// Returns false if any record in the file could not be read.
template<class T>
bool loadTree(AVLTree<T>& tree, const string& fileName)
{
    tree.clear();

    ifstream file(fileName);
    if (!file)
    {
        cout << fileName << ": not found, starting with an empty list\n";
        return true;
    }

    vector<string> recordLines;
    string line;
    int badRecords = 0;

    while (getline(file, line))
    {
        if (line == "")
            continue;

        if (line != RECORD_END)
        {
            recordLines.push_back(line);
            continue;
        }

        T record;
        if (!record.fromLines(recordLines) || !tree.insert(record))
            badRecords++;
        recordLines.clear();
    }

    // Lines left over mean the last record was cut off.
    if (!recordLines.empty())
        badRecords++;

    cout << fileName << ": loaded " << tree.size() << " records";
    if (badRecords > 0)
        cout << ", could not read " << badRecords;
    cout << "\n";

    return badRecords == 0;
}
