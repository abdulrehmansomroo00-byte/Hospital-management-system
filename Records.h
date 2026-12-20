// The seven kinds of record kept by the hospital.
// Each one can:
//   input()      ask the user for the details
//   toText()     give the text shown on screen and written to the file
//   fromLines()  fill itself from the lines of one record in a file
#pragma once
#include "Input.h"

// ---------- Reading one field from a file ----------

// Finds "label: value" in the lines of a record.
// Example: label "Name" in "Name: Saad Awan" gives value = "Saad Awan".
bool readField(const vector<string>& lines, const string& label, string& value)
{
    string start = label + ": ";
    for (const string& line : lines)
    {
        if (line.substr(0, start.size()) == start)
        {
            value = line.substr(start.size());
            return true;
        }
    }
    return false;
}

bool readField(const vector<string>& lines, const string& label, int& number)
{
    string value;
    return readField(lines, label, value) && toInt(value, number);
}

bool readField(const vector<string>& lines, const string& label, double& number)
{
    string value;
    return readField(lines, label, value) && toDouble(value, number);
}

// ---------- Records ----------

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

    bool fromLines(const vector<string>& lines)
    {
        return readField(lines, "Patient ID", id) &&
               readField(lines, "Name", name) &&
               readField(lines, "Age", age) &&
               readField(lines, "Gender", gender) &&
               readField(lines, "Contact", contact) &&
               readField(lines, "Blood group", bloodGroup) &&
               readField(lines, "Disease", disease);
    }
};

struct Doctor
{
    int id = 0;
    string name, specialization, department, contact;
    int experienceYears = NOT_SET;

    // The department is chosen from the hospital map (see RecordMenu.h).
    void input()
    {
        name = readText("Name", name);
        specialization = readText("Specialization", specialization);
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

    bool fromLines(const vector<string>& lines)
    {
        string experience;
        bool allFound = readField(lines, "Doctor ID", id) &&
                        readField(lines, "Name", name) &&
                        readField(lines, "Specialization", specialization) &&
                        readField(lines, "Department", department) &&
                        readField(lines, "Contact", contact) &&
                        readField(lines, "Experience", experience);

        // "13 years": keep only the part before the space.
        return allFound && toInt(experience.substr(0, experience.find(' ')), experienceYears);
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

    bool fromLines(const vector<string>& lines)
    {
        return readField(lines, "Appointment ID", id) &&
               readField(lines, "Patient ID", patientID) &&
               readField(lines, "Doctor ID", doctorID) &&
               readField(lines, "Date", date) &&
               readField(lines, "Time", time) &&
               readField(lines, "Status", status);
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

    bool fromLines(const vector<string>& lines)
    {
        return readField(lines, "Emergency ID", id) &&
               readField(lines, "Patient ID", patientID) &&
               readField(lines, "Severity", severity) &&
               readField(lines, "Condition", condition) &&
               readField(lines, "Status", status);
    }
};

struct MedicalRecord
{
    int id = 0;
    int patientID = NOT_SET;
    string diagnosis, treatment, medicines, date;

    void input()
    {
        diagnosis = readText("Diagnosis", diagnosis);
        treatment = readText("Treatment", treatment);
        medicines = readText("Medicines", medicines);
        date = readDate("Date", date);
    }

    string toText() const
    {
        return "Record ID: " + to_string(id) +
               "\nPatient ID: " + to_string(patientID) +
               "\nDiagnosis: " + diagnosis +
               "\nTreatment: " + treatment +
               "\nMedicines: " + medicines +
               "\nDate: " + date + "\n";
    }

    bool fromLines(const vector<string>& lines)
    {
        return readField(lines, "Record ID", id) &&
               readField(lines, "Patient ID", patientID) &&
               readField(lines, "Diagnosis", diagnosis) &&
               readField(lines, "Treatment", treatment) &&
               readField(lines, "Medicines", medicines) &&
               readField(lines, "Date", date);
    }
};

struct Bill
{
    int id = 0;
    int patientID = NOT_SET;
    double amount = NOT_SET;
    string paymentStatus, date;

    void input()
    {
        amount = readPrice("Amount", amount);
        paymentStatus = readOption("Payment status", {"Paid", "Unpaid"}, paymentStatus);
        date = readDate("Date", date);
    }

    string toText() const
    {
        return "Bill ID: " + to_string(id) +
               "\nPatient ID: " + to_string(patientID) +
               "\nAmount: " + moneyText(amount) +
               "\nPayment status: " + paymentStatus +
               "\nDate: " + date + "\n";
    }

    bool fromLines(const vector<string>& lines)
    {
        return readField(lines, "Bill ID", id) &&
               readField(lines, "Patient ID", patientID) &&
               readField(lines, "Amount", amount) &&
               readField(lines, "Payment status", paymentStatus) &&
               readField(lines, "Date", date);
    }
};

struct Medicine
{
    int id = 0;
    string name;
    int quantity = NOT_SET;
    double price = NOT_SET;
    string expiryDate;

    void input()
    {
        name = readText("Medicine name", name);
        quantity = readInt("Quantity", 0, 1000000, quantity);
        price = readPrice("Price per unit", price);
        expiryDate = readDate("Expiry date", expiryDate);
    }

    string toText() const
    {
        return "Medicine ID: " + to_string(id) +
               "\nName: " + name +
               "\nQuantity: " + to_string(quantity) +
               "\nPrice: " + moneyText(price) +
               "\nExpiry date: " + expiryDate + "\n";
    }

    bool fromLines(const vector<string>& lines)
    {
        return readField(lines, "Medicine ID", id) &&
               readField(lines, "Name", name) &&
               readField(lines, "Quantity", quantity) &&
               readField(lines, "Price", price) &&
               readField(lines, "Expiry date", expiryDate);
    }
};
