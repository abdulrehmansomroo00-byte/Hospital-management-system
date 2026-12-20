// The Add / Search / Update / Delete menu. The same menu works for all seven
// kinds of record.
#pragma once
#include "HospitalData.h"

// ---------- Filling in a record ----------
// fillDetails asks for everything in a record and returns false if the record
// must not be saved, for example when the patient ID does not exist.

// A doctor cannot see two patients at the same date and time.
bool doctorIsFree(HospitalData& hospital, const Appointment& wanted)
{
    if (wanted.status == "Cancelled")
        return true;

    for (const Appointment& other : hospital.appointments.inorder())
    {
        if (other.id != wanted.id && other.status != "Cancelled" && other.doctorID == wanted.doctorID &&
            other.date == wanted.date && other.time == wanted.time)
        {
            cout << "This doctor already has appointment " << other.id << " at that time.\n";
            return false;
        }
    }
    return true;
}

bool fillDetails(HospitalData&, Patient& patient)
{
    patient.input();
    return true;
}

bool fillDetails(HospitalData& hospital, Doctor& doctor)
{
    doctor.input();
    doctor.department = readOption("Department", hospital.map.departmentNames(), doctor.department);
    return true;
}

bool fillDetails(HospitalData& hospital, Appointment& appointment)
{
    if (!askPatientID(hospital, appointment.patientID) || !askDoctorID(hospital, appointment.doctorID))
        return false;
    appointment.input();
    return doctorIsFree(hospital, appointment);
}

bool fillDetails(HospitalData& hospital, Emergency& emergency)
{
    if (!askPatientID(hospital, emergency.patientID))
        return false;
    emergency.input();
    return true;
}

bool fillDetails(HospitalData& hospital, MedicalRecord& medicalRecord)
{
    if (!askPatientID(hospital, medicalRecord.patientID))
        return false;
    medicalRecord.input();
    return true;
}

bool fillDetails(HospitalData& hospital, Bill& bill)
{
    if (!askPatientID(hospital, bill.patientID))
        return false;
    bill.input();
    return true;
}

bool fillDetails(HospitalData&, Medicine& medicine)
{
    medicine.input();
    return true;
}

// ---------- Checking before a delete ----------

// Counts how many records in a tree belong to one patient.
template<class T>
int countForPatient(const AVLTree<T>& tree, int patientID)
{
    int count = 0;
    for (const T& record : tree.inorder())
    {
        if (record.patientID == patientID)
            count++;
    }
    return count;
}

// A patient with appointments, bills and so on must stay, otherwise those
// records would point to nobody.
bool canDelete(HospitalData& hospital, const Patient& patient)
{
    int linked = countForPatient(hospital.appointments, patient.id) +
                 countForPatient(hospital.emergencies, patient.id) +
                 countForPatient(hospital.medicalRecords, patient.id) +
                 countForPatient(hospital.bills, patient.id);
    if (linked > 0)
        cout << "Cannot delete: " << linked << " other records belong to this patient.\n";
    return linked == 0;
}

bool canDelete(HospitalData& hospital, const Doctor& doctor)
{
    int linked = 0;
    for (const Appointment& appointment : hospital.appointments.inorder())
    {
        if (appointment.doctorID == doctor.id)
            linked++;
    }
    if (linked > 0)
        cout << "Cannot delete: this doctor has " << linked << " appointments.\n";
    return linked == 0;
}

// Nothing else depends on these records.
bool canDelete(HospitalData&, const Appointment&) { return true; }
bool canDelete(HospitalData&, const Emergency&) { return true; }
bool canDelete(HospitalData&, const MedicalRecord&) { return true; }
bool canDelete(HospitalData&, const Bill&) { return true; }
bool canDelete(HospitalData&, const Medicine&) { return true; }

// ---------- The menu actions ----------

template<class T>
void printList(const vector<T>& list)
{
    for (const T& record : list)
        cout << record.toText() << RECORD_END << "\n";
    cout << list.size() << " records.\n";
}

// Asks for an ID and finds it in the tree. Returns nullptr if it is not there.
template<class T>
T* askRecord(AVLTree<T>& tree)
{
    T* record = tree.search(readInt("Enter ID", 1, BIGGEST_NUMBER));
    if (!record)
        cout << "Record not found.\n";
    return record;
}

template<class T>
void addRecord(HospitalData& hospital, AVLTree<T>& tree, const string& fileName)
{
    T record;
    record.id = tree.nextID();
    if (!fillDetails(hospital, record))
    {
        cout << "Nothing was added.\n";
        return;
    }

    tree.insert(record);
    saveTree(tree, fileName);
    cout << "Record added. Its ID is " << record.id << ".\n";
}

template<class T>
void searchByID(AVLTree<T>& tree)
{
    T* record = askRecord(tree);
    if (record)
        cout << record->toText();
}

// Finds any record containing the word. Example: "asthma" or "Saad".
template<class T>
void searchByWord(const AVLTree<T>& tree)
{
    string word = toLowerCase(readText("Enter a name, disease, date or any other word"));
    vector<T> matches;
    for (const T& record : tree.inorder())
    {
        if (toLowerCase(record.toText()).find(word) != string::npos)
            matches.push_back(record);
    }
    printList(matches);
}

template<class T>
void updateRecord(HospitalData& hospital, AVLTree<T>& tree, const string& fileName)
{
    T* record = askRecord(tree);
    if (!record)
        return;

    // Change a copy first, so the real record stays the same if a check fails.
    T changed = *record;
    cout << "Press Enter to keep the old value shown in [ ].\n";
    if (!fillDetails(hospital, changed))
    {
        cout << "Nothing was changed.\n";
        return;
    }

    *record = changed;
    saveTree(tree, fileName);
    cout << "Record updated.\n";
}

template<class T>
void deleteRecord(HospitalData& hospital, AVLTree<T>& tree, const string& fileName)
{
    T* record = askRecord(tree);
    if (!record)
        return;

    cout << record->toText();
    if (!canDelete(hospital, *record))
        return;
    if (readOption("Delete this record?", {"Yes", "No"}) == "No")
        return;

    tree.remove(record->id);
    saveTree(tree, fileName);
    cout << "Record deleted.\n";
}

template<class T>
void recordMenu(HospitalData& hospital, AVLTree<T>& tree, const string& fileName, const string& title)
{
    while (true)
    {
        cout << "\n===== " << title << " =====\n"
             << "1. Add\n"
             << "2. Search by ID\n"
             << "3. Search by Word\n"
             << "4. Update\n"
             << "5. Delete\n"
             << "6. Show All (Inorder, sorted by ID)\n"
             << "7. Show All (Preorder)\n"
             << "8. Show All (Postorder)\n"
             << "9. AVL Tree Details\n"
             << "10. Back\n";

        switch (readInt("Choose", 1, 10))
        {
            case 1: addRecord(hospital, tree, fileName); break;
            case 2: searchByID(tree); break;
            case 3: searchByWord(tree); break;
            case 4: updateRecord(hospital, tree, fileName); break;
            case 5: deleteRecord(hospital, tree, fileName); break;
            case 6: printList(tree.inorder()); break;
            case 7: printList(tree.preorder()); break;
            case 8: printList(tree.postorder()); break;
            case 9: tree.printTreeDetails(); break;
            case 10: return;
        }
    }
}
