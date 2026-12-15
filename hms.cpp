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

struct Patient {
    int id = 0;
    int age = 0;
    string name;
    string gender;
    string contact;
    string bloodGroup;
    string disease;

    void input() {
        id = readInt("Patient ID: ");
        name = readText("Name: ");
        age = readInt("Age: ");
        gender = readText("Gender: ");
        contact = readText("Contact: ");
        bloodGroup = readText("Blood group: ");
        disease = readText("Disease: ");
    }

    void display() const {
        cout << "Patient ID: " << id << "\n";
        cout << "Name: " << name << "\n";
        cout << "Age: " << age << "\n";
        cout << "Gender: " << gender << "\n";
        cout << "Contact: " << contact << "\n";
        cout << "Blood group: " << bloodGroup << "\n";
        cout << "Disease: " << disease << "\n";
    }

    void toFile(ofstream& out) const {
        cout << "Patient ID: " << id << "\n";
        cout << "Name: " << name << "\n";
        cout << "Age: " << age << "\n";
        cout << "Gender: " << gender << "\n";
        cout << "Contact: " << contact << "\n";
        cout << "Blood group: " << bloodGroup << "\n";
        cout << "Disease: " << disease << "\n";
        cout << "-------------------------\n";
    }
};
struct Doctor{
    int id = 0, experience = 0;
    string name, specialization, department, contact;
    void input(){
        id = readInt("Doctor ID: ");
        name = readText("Name: ");
        specialization = readText("Specialization: ");
        department = readText("Department: ");
        contact = readText("Contact: ");
        experience = readInt("Years of experience: ");
    }

    void display() const{
        cout << "Doctor ID: " << id
             << "\nName: " << name
             << "\nSpecialization: " << specialization
             << "\nDepartment: " << department
             << "\nContact: " << contact
             << "\nExperience: " << experience << " years\n";
    }

    string toFile() const{
        stringstream s;
        s << id << '|' << name << '|'
          << specialization << '|' << department
          << '|' << contact << '|' << experience;
        return s.str();
    }
};

struct Appointment{
    int id = 0, patientID = 0, doctorID = 0;
    string date, time, status;
    void input(){
        id = readInt("Appointment ID: ");
        patientID = readInt("Patient ID: ");
        doctorID = readInt("Doctor ID: ");
        date = readText("Date (YYYY-MM-DD): ");
        time = readText("Time: ");
        status = readText("Status (Scheduled/Completed/Cancelled): ");
    }

    void display() const{
        cout << "Appointment ID: " << id
             << "\nPatient ID: " << patientID
             << "\nDoctor ID: " << doctorID
             << "\nDate: " << date
             << "\nTime: " << time
             << "\nStatus: " << status << "\n";
    }

    string toFile() const{
        stringstream s;
        s << id << '|' << patientID << '|' << doctorID << '|' << date << '|' << time << '|' << status;
        return s.str();
    }
};

struct Emergency{
    int id = 0, patientID = 0;
    string severity, condition, status;
    void input(){
        id = readInt("Emergency ID: ");
        patientID = readInt("Patient ID: ");
        severity = readText("Severity (Critical/High/Medium/Low): ");
        condition = readText("Condition: ");
        status = readText("Status: ");
    }

    void display() const{
        cout << "Emergency ID: " << id
             << "\nPatient ID: " << patientID
             << "\nSeverity: " << severity
             << "\nCondition: " << condition
             << "\nStatus: " << status << "\n";
    }

    string toFile() const{
        stringstream s;
        s << id << '|' << patientID << '|' << severity << '|' << condition << '|' << status;
        return s.str();
    }
};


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

