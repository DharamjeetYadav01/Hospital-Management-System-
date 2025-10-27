#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Hospital {
public:
    void menu();
    void addPatient();
    void viewPatients();
    void searchPatient();
    void deletePatient();
};

void Hospital::menu() {
    int choice;
    while (true) {
        cout << "\n==============================\n";
        cout << "  HOSPITAL MANAGEMENT SYSTEM\n";
        cout << "==============================\n";
        cout << "1. Add Patient\n";
        cout << "2. View All Patients\n";
        cout << "3. Search Patient\n";
        cout << "4. Delete Patient Record\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatient(); break;
            case 4: deletePatient(); break;
            case 5: 
                cout << "Exiting... Thank you!\n";
                return;
            default: 
                cout << "Invalid choice! Try again.\n";
        }
    }
}

void Hospital::addPatient() {
    ofstream file("patients.txt", ios::app);
    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    string id, name, disease;
    int age;
    cout << "Enter Patient ID: ";
    cin >> id;
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Age: ";
    cin >> age;
    cout << "Enter Disease: ";
    cin.ignore();
    getline(cin, disease);

    file << id << "," << name << "," << age << "," << disease << endl;
    file.close();
    cout << "Patient added successfully!\n";
}

void Hospital::viewPatients() {
    ifstream file("patients.txt");
    if (!file) {
        cout << "No patient records found!\n";
        return;
    }

    string line;
    cout << "\n----- All Patients -----\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

void Hospital::searchPatient() {
    ifstream file("patients.txt");
    if (!file) {
        cout << "No patient records found!\n";
        return;
    }

    string id, line;
    cout << "Enter Patient ID to search: ";
    cin >> id;

    bool found = false;
    while (getline(file, line)) {
        if (line.find(id) == 0) {
            cout << "Patient Found: " << line << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "No patient found with ID: " << id << endl;

    file.close();
}

void Hospital::deletePatient() {
    ifstream file("patients.txt");
    ofstream temp("temp.txt");

    if (!file) {
        cout << "No patient records found!\n";
        return;
    }

    string id, line;
    cout << "Enter Patient ID to delete: ";
    cin >> id;

    bool deleted = false;
    while (getline(file, line)) {
        if (line.find(id) != 0) {
            temp << line << endl;
        } else {
            deleted = true;
        }
    }

    file.close();
    temp.close();

    remove("patients.txt");
    rename("temp.txt", "patients.txt");

    if (deleted)
        cout << "Patient record deleted successfully!\n";
    else
        cout << "Patient not found!\n";
}

int main() {
    Hospital h;
    h.menu();
    return 0;
}