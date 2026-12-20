#include "Records.h"
#include "AVLTree.h"
#include "Graph.h"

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

