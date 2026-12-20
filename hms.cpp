// Hospital Management System using AVL trees and a graph.
//
// Compile:  g++ -std=c++11 hms.cpp -o hms
// Run:      ./hms        (on Windows: hms.exe)
#include "RecordMenu.h"
#include "Services.h"
#include "Reports.h"
#include "MapMenu.h"

void printMainMenu()
{
    cout << "\n========== HOSPITAL MANAGEMENT SYSTEM ==========\n"
         << "1. Patients\n"
         << "2. Doctors\n"
         << "3. Appointments\n"
         << "4. Emergencies\n"
         << "5. Medical Records\n"
         << "6. Bills\n"
         << "7. Medicines\n"
         << "8. Complete Patient Report\n"
         << "9. Hospital Statistics\n"
         << "10. Find My Doctor (with route)\n"
         << "11. Handle an Emergency (most serious first)\n"
         << "12. Give Medicine to a Patient\n"
         << "13. Pay a Bill\n"
         << "14. Medicine Alerts (expired or low stock)\n"
         << "15. Hospital Map\n"
         << "16. Save All Data\n"
         << "17. Exit\n";
}

int main()
{
    HospitalData hospital;
    if (!hospital.loadAll())
    {
        cout << "Please fix the file above and start again. No file was changed.\n";
        return 1;
    }

    while (true)
    {
        printMainMenu();
        switch (readInt("Choose", 1, 17))
        {
            case 1: recordMenu(hospital, hospital.patients, PATIENTS_FILE, "PATIENTS"); break;
            case 2: recordMenu(hospital, hospital.doctors, DOCTORS_FILE, "DOCTORS"); break;
            case 3: recordMenu(hospital, hospital.appointments, APPOINTMENTS_FILE, "APPOINTMENTS"); break;
            case 4: recordMenu(hospital, hospital.emergencies, EMERGENCIES_FILE, "EMERGENCIES"); break;
            case 5: recordMenu(hospital, hospital.medicalRecords, MEDICAL_RECORDS_FILE, "MEDICAL RECORDS"); break;
            case 6: recordMenu(hospital, hospital.bills, BILLS_FILE, "BILLS"); break;
            case 7: recordMenu(hospital, hospital.medicines, MEDICINES_FILE, "MEDICINES"); break;
            case 8: patientReport(hospital); break;
            case 9: hospitalStatistics(hospital); break;
            case 10: findMyDoctor(hospital); break;
            case 11: handleEmergency(hospital); break;
            case 12: giveMedicine(hospital); break;
            case 13: payBill(hospital); break;
            case 15: mapMenu(hospital.map); break;
            case 16: hospital.saveAll(); break;
            case 17:
                cout << "Goodbye. Your changes were saved when you made them.\n";
                return 0;
            default:
                cout << "This option is not ready yet.\n";
        }
    }
}
