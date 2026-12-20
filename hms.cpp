// Hospital Management System using AVL trees and a graph.
//
// Compile:  g++ -std=c++11 hms.cpp -o hms
// Run:      ./hms        (on Windows: hms.exe)
#include "HospitalData.h"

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
            case 16: hospital.saveAll(); break;
            case 17:
                cout << "Goodbye. Your changes were saved when you made them.\n";
                return 0;
            default:
                cout << "This option is not ready yet.\n";
        }
    }
}
