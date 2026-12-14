#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

string readText(const string& prompt){
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int readInt(const string& prompt){
    while (true){
        string s = readText(prompt);
        stringstream ss(s);
        int value;
        char extra;
        if (ss >> value && !(ss >> extra))
            return value;
        cout << "Invalid number. Try again.\n";
    }
}

double readDouble(const string& prompt){
    while (true){
        string s = readText(prompt);
        stringstream ss(s);
        double value;
        char extra;

        if (ss >> value && !(ss >> extra)){
            return value;
        }

        cout << "Invalid amount. Try again.\n";
    }
}

vector<string> splitLine(const string& line){
    vector<string> parts;
    string part;
    stringstream ss(line);

    while (getline(ss, part, '|')){
        parts.push_back(part);
    }

    if (!line.empty() && line[line.size() - 1] == '|'){
        parts.push_back("");
    }

    return parts;
}

bool toInt(const string& s, int& value){
    stringstream ss(s);
    char c;
    return (ss >> value) && !(ss >> c);
}

bool toDouble(const string& s, double& value){
    stringstream ss(s);
    char c;
    return (ss >> value) && !(ss >> c);
}


void func() {
    cout << "\n========== HOSPITAL MANAGEMENT SYSTEM ==========\n";

            cout << "1. Patient Management\n";
            cout << "2. Doctor Management\n";
            cout << "3. Appointment Management\n";
            cout << "4. Emergency Management\n";
            cout << "5. Medical Record Management\n";
            cout << "6. Billing Management\n";
            cout << "7. Pharmacy / Medicine Management\n";
            cout << "8. Complete Patient Report\n";
            cout << "9. Hospital Statistics\n";
            cout << "10. Reload Data From Text Files\n";
            cout << "11. Save All Data\n";
            cout << "12. Exit\n";

            int choice = readInt("Choose an option: ");

            switch (choice)
            {
                case 1:
                   
                    break;

                case 2:
                  
                    break;

                case 3:
                   
                    break;

                case 4:
                    
                    break;

                case 5:
                  
                    break;

                case 6:
                   
                    break;

                case 7:
                    
                    break;

                case 8:
                    
                    break;

                case 9:
                   
                    break;

                case 10:
                   
                    break;

                case 11:
                  
                    break;

                case 12:
                   

                    cout << "Thank you for using the Hospital Management System.\n";

                    return;

                default:
                    cout << "Invalid option.\n";
            }
        
    
};

int main() {
    func();
    return 0;
}

