// Reports that only read the data and print it.
#pragma once
#include "HospitalData.h"

// Prints every record in a tree that belongs to one patient.
template<class T>
void printForPatient(const AVLTree<T>& tree, int patientID, const string& title)
{
    cout << "\n===== " << title << " =====\n";
    bool found = false;
    for (const T& record : tree.inorder())
    {
        if (record.patientID == patientID)
        {
            cout << record.toText() << RECORD_END << "\n";
            found = true;
        }
    }
    if (!found)
        cout << "None.\n";
}

void patientReport(HospitalData& hospital)
{
    int patientID = NOT_SET;
    if (!askPatientID(hospital, patientID))
        return;

    cout << "\n===== PATIENT =====\n" << hospital.patients.search(patientID)->toText();
    printForPatient(hospital.appointments, patientID, "APPOINTMENTS");
    printForPatient(hospital.medicalRecords, patientID, "MEDICAL RECORDS");
    printForPatient(hospital.emergencies, patientID, "EMERGENCIES");
    printForPatient(hospital.bills, patientID, "BILLS");
}

void hospitalStatistics(HospitalData& hospital)
{
    int scheduled = 0;
    for (const Appointment& appointment : hospital.appointments.inorder())
    {
        if (appointment.status == "Scheduled")
            scheduled++;
    }

    int openEmergencies = 0;
    for (const Emergency& emergency : hospital.emergencies.inorder())
    {
        if (emergency.status == "Open")
            openEmergencies++;
    }

    double paid = 0, unpaid = 0;
    for (const Bill& bill : hospital.bills.inorder())
    {
        if (bill.paymentStatus == "Paid")
            paid += bill.amount;
        else
            unpaid += bill.amount;
    }

    cout << "\n===== HOSPITAL STATISTICS =====\n"
         << "Patients: " << hospital.patients.size() << "\n"
         << "Doctors: " << hospital.doctors.size() << "\n"
         << "Appointments: " << hospital.appointments.size() << " (" << scheduled << " scheduled)\n"
         << "Emergencies: " << hospital.emergencies.size() << " (" << openEmergencies << " open)\n"
         << "Medical records: " << hospital.medicalRecords.size() << "\n"
         << "Medicines: " << hospital.medicines.size() << "\n"
         << "Bills: " << hospital.bills.size() << "\n"
         << "Money received: " << moneyText(paid) << "\n"
         << "Money unpaid: " << moneyText(unpaid) << "\n";
}
