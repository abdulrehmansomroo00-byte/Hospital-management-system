// Daily hospital work that uses several trees, and the map, together.
#pragma once
#include "HospitalData.h"

const string ENTRANCE = "Entrance";
const int LOW_STOCK_LIMIT = 20;

// Patient -> scheduled appointments -> doctor -> department -> route.
void findMyDoctor(HospitalData& hospital)
{
    int patientID = NOT_SET;
    if (!askPatientID(hospital, patientID))
        return;

    bool found = false;
    for (const Appointment& appointment : hospital.appointments.inorder())
    {
        if (appointment.patientID != patientID || appointment.status != "Scheduled")
            continue;

        Doctor* doctor = hospital.doctors.search(appointment.doctorID);
        if (!doctor)
            continue;

        found = true;
        cout << "\n" << appointment.date << " at " << appointment.time << " with " << doctor->name
             << " (" << doctor->specialization << ") in " << doctor->department << "\n";
        hospital.map.printRoute(ENTRANCE, doctor->department);
    }

    if (!found)
        cout << "This patient has no scheduled appointments.\n";
}

// Prints the open emergencies, the most serious first. Returns how many.
int showOpenEmergencies(HospitalData& hospital)
{
    int count = 0;
    for (const string& severity : vector<string>{"Critical", "High", "Medium", "Low"})
    {
        for (const Emergency& emergency : hospital.emergencies.inorder())
        {
            if (emergency.status != "Open" || emergency.severity != severity)
                continue;

            Patient* patient = hospital.patients.search(emergency.patientID);
            cout << "ID " << emergency.id << " | " << severity << " | " << emergency.condition
                 << " | " << (patient ? patient->name : "Unknown patient") << "\n";
            count++;
        }
    }
    return count;
}

void handleEmergency(HospitalData& hospital)
{
    cout << "\n===== OPEN EMERGENCIES =====\n";
    if (showOpenEmergencies(hospital) == 0)
    {
        cout << "There are no open emergencies.\n";
        return;
    }

    int id = readInt("Emergency ID to handle (0 to go back)", 0, BIGGEST_NUMBER);
    if (id == 0)
        return;

    Emergency* emergency = hospital.emergencies.search(id);
    if (!emergency || emergency->status != "Open")
    {
        cout << "This is not an open emergency.\n";
        return;
    }

    string department = readOption("Take the patient to", {"Emergency", "ICU", "Surgery"});
    hospital.map.printRoute(ENTRANCE, department);

    if (readOption("Is the emergency resolved?", {"Yes", "No"}) == "Yes")
    {
        emergency->status = "Resolved";
        saveTree(hospital.emergencies, EMERGENCIES_FILE);
        cout << "Emergency marked as Resolved.\n";
    }
}

// Giving medicine lowers the stock and makes a new unpaid bill.
void giveMedicine(HospitalData& hospital)
{
    int patientID = NOT_SET;
    if (!askPatientID(hospital, patientID))
        return;

    Medicine* medicine = hospital.medicines.search(readInt("Medicine ID", 1, BIGGEST_NUMBER));
    if (!medicine)
    {
        cout << "No medicine has this ID.\n";
        return;
    }

    cout << medicine->toText();
    if (medicine->expiryDate < todayDate())
    {
        cout << "This medicine has expired. It cannot be given.\n";
        return;
    }
    if (medicine->quantity == 0)
    {
        cout << "This medicine is out of stock.\n";
        return;
    }

    int quantity = readInt("Quantity to give (0 to go back)", 0, medicine->quantity);
    if (quantity == 0)
        return;

    Bill bill;
    bill.id = hospital.bills.nextID();
    bill.patientID = patientID;
    bill.amount = quantity * medicine->price;
    bill.paymentStatus = "Unpaid";
    bill.date = todayDate();

    medicine->quantity -= quantity;
    hospital.bills.insert(bill);
    saveTree(hospital.medicines, MEDICINES_FILE);
    saveTree(hospital.bills, BILLS_FILE);
    cout << "Medicine given. Bill " << bill.id << " of " << moneyText(bill.amount) << " was created.\n";
}

// Prints the unpaid bills of a patient and returns their total.
double showUnpaidBills(HospitalData& hospital, int patientID)
{
    double total = 0;
    for (const Bill& bill : hospital.bills.inorder())
    {
        if (bill.patientID == patientID && bill.paymentStatus == "Unpaid")
        {
            cout << "Bill " << bill.id << " | " << bill.date << " | " << moneyText(bill.amount) << "\n";
            total += bill.amount;
        }
    }
    cout << "Total unpaid: " << moneyText(total) << "\n";
    return total;
}

void payBill(HospitalData& hospital)
{
    int patientID = NOT_SET;
    if (!askPatientID(hospital, patientID) || showUnpaidBills(hospital, patientID) == 0)
        return;

    int id = readInt("Bill ID to pay (0 to go back)", 0, BIGGEST_NUMBER);
    if (id == 0)
        return;

    Bill* bill = hospital.bills.search(id);
    if (!bill || bill->patientID != patientID || bill->paymentStatus != "Unpaid")
    {
        cout << "This is not an unpaid bill of this patient.\n";
        return;
    }

    bill->paymentStatus = "Paid";
    saveTree(hospital.bills, BILLS_FILE);
    cout << "Bill " << id << " is now Paid.\n";
}

void medicineAlerts(HospitalData& hospital)
{
    string today = todayDate();

    cout << "\n===== EXPIRED MEDICINES =====\n";
    for (const Medicine& medicine : hospital.medicines.inorder())
    {
        if (medicine.expiryDate < today)
            cout << medicine.id << " | " << medicine.name << " | expired " << medicine.expiryDate << "\n";
    }

    cout << "\n===== LOW STOCK (less than " << LOW_STOCK_LIMIT << ") =====\n";
    for (const Medicine& medicine : hospital.medicines.inorder())
    {
        if (medicine.quantity < LOW_STOCK_LIMIT)
            cout << medicine.id << " | " << medicine.name << " | " << medicine.quantity << " left\n";
    }
}
