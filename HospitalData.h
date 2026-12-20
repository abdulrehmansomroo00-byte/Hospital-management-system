// All the data of the hospital: seven AVL trees and one graph.
#pragma once
#include "FileHandling.h"
#include "Graph.h"

const string PATIENTS_FILE = "patients.txt";
const string DOCTORS_FILE = "doctors.txt";
const string APPOINTMENTS_FILE = "appointments.txt";
const string EMERGENCIES_FILE = "emergencies.txt";
const string MEDICAL_RECORDS_FILE = "medical_records.txt";
const string BILLS_FILE = "bills.txt";
const string MEDICINES_FILE = "medicines.txt";
const string MAP_FILE = "hospital_map.txt";

struct HospitalData
{
    AVLTree<Patient> patients;
    AVLTree<Doctor> doctors;
    AVLTree<Appointment> appointments;
    AVLTree<Emergency> emergencies;
    AVLTree<MedicalRecord> medicalRecords;
    AVLTree<Bill> bills;
    AVLTree<Medicine> medicines;
    Graph map;

    // Returns false if any file has a problem. The program must then stop,
    // because saving would overwrite the records it could not read.
    bool loadAll()
    {
        cout << "\nLoading hospital data...\n";
        bool mapLoaded = map.loadFrom(MAP_FILE);
        bool patientsLoaded = loadTree(patients, PATIENTS_FILE);
        bool doctorsLoaded = loadTree(doctors, DOCTORS_FILE);
        bool appointmentsLoaded = loadTree(appointments, APPOINTMENTS_FILE);
        bool emergenciesLoaded = loadTree(emergencies, EMERGENCIES_FILE);
        bool medicalRecordsLoaded = loadTree(medicalRecords, MEDICAL_RECORDS_FILE);
        bool billsLoaded = loadTree(bills, BILLS_FILE);
        bool medicinesLoaded = loadTree(medicines, MEDICINES_FILE);

        return mapLoaded && patientsLoaded && doctorsLoaded && appointmentsLoaded &&
               emergenciesLoaded && medicalRecordsLoaded && billsLoaded && medicinesLoaded;
    }

    void saveAll()
    {
        map.saveTo(MAP_FILE);
        saveTree(patients, PATIENTS_FILE);
        saveTree(doctors, DOCTORS_FILE);
        saveTree(appointments, APPOINTMENTS_FILE);
        saveTree(emergencies, EMERGENCIES_FILE);
        saveTree(medicalRecords, MEDICAL_RECORDS_FILE);
        saveTree(bills, BILLS_FILE);
        saveTree(medicines, MEDICINES_FILE);
        cout << "All data saved.\n";
    }
};

// Asks for a patient ID. Returns false if there is no such patient.
bool askPatientID(HospitalData& hospital, int& patientID)
{
    patientID = readInt("Patient ID", 1, BIGGEST_NUMBER, patientID);
    Patient* patient = hospital.patients.search(patientID);
    if (!patient)
    {
        cout << "No patient has this ID.\n";
        return false;
    }
    cout << "Patient: " << patient->name << "\n";
    return true;
}

// Asks for a doctor ID. Returns false if there is no such doctor.
bool askDoctorID(HospitalData& hospital, int& doctorID)
{
    doctorID = readInt("Doctor ID", 1, BIGGEST_NUMBER, doctorID);
    Doctor* doctor = hospital.doctors.search(doctorID);
    if (!doctor)
    {
        cout << "No doctor has this ID.\n";
        return false;
    }
    cout << "Doctor: " << doctor->name << " (" << doctor->specialization << ")\n";
    return true;
}
