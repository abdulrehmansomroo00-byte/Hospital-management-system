// Daily hospital work that uses several trees, and the map, together.
#pragma once
#include "HospitalData.h"

const string ENTRANCE = "Entrance";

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
