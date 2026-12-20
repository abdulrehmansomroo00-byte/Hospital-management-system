#include "Input.h"

struct Patient
{
    int id = 0;
    string name;
    int age = NOT_SET;
    string gender, contact, bloodGroup, disease;

    void input()
    {
        name = readText("Name", name);
        age = readInt("Age", 0, 120, age);
        gender = readOption("Gender", {"Male", "Female", "Other"}, gender);
        contact = readText("Contact", contact);
        bloodGroup = readOption("Blood group", {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"}, bloodGroup);
        disease = readText("Disease", disease);
    }

    string toText() const
    {
        return "Patient ID: " + to_string(id) +
               "\nName: " + name +
               "\nAge: " + to_string(age) +
               "\nGender: " + gender +
               "\nContact: " + contact +
               "\nBlood group: " + bloodGroup +
               "\nDisease: " + disease + "\n";
    }
};

struct Doctor
{
    int id = 0;
    string name, specialization, department, contact;
    int experienceYears = NOT_SET;

    void input()
    {
        name = readText("Name", name);
        specialization = readText("Specialization", specialization);
        department = readText("Department", department);
        contact = readText("Contact", contact);
        experienceYears = readInt("Years of experience", 0, 80, experienceYears);
    }

    string toText() const
    {
        return "Doctor ID: " + to_string(id) +
               "\nName: " + name +
               "\nSpecialization: " + specialization +
               "\nDepartment: " + department +
               "\nContact: " + contact +
               "\nExperience: " + to_string(experienceYears) + " years\n";
    }
};

struct Appointment
{
    int id = 0;
    int patientID = NOT_SET, doctorID = NOT_SET;
    string date, time, status;

    void input()
    {
        date = readDate("Date", date);
        time = readTime("Time", time);
        status = readOption("Status", {"Scheduled", "Completed", "Cancelled"}, status);
    }

    string toText() const
    {
        return "Appointment ID: " + to_string(id) +
               "\nPatient ID: " + to_string(patientID) +
               "\nDoctor ID: " + to_string(doctorID) +
               "\nDate: " + date +
               "\nTime: " + time +
               "\nStatus: " + status + "\n";
    }
};

struct Emergency
{
    int id = 0;
    int patientID = NOT_SET;
    string severity, condition, status;

    void input()
    {
        severity = readOption("Severity", {"Critical", "High", "Medium", "Low"}, severity);
        condition = readText("Condition", condition);
        status = readOption("Status", {"Open", "Resolved"}, status);
    }

    string toText() const
    {
        return "Emergency ID: " + to_string(id) +
               "\nPatient ID: " + to_string(patientID) +
               "\nSeverity: " + severity +
               "\nCondition: " + condition +
               "\nStatus: " + status + "\n";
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

            int choice = readInt("Choose an option", 1, 12);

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

            }
        
    
};

int main() {
    func();
    return 0;
}

