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
