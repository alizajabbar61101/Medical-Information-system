#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

const int MAX = 50;

struct Patient {
    string id, name, age, gender, disease, medication, notes;
};

struct Doctor {
    string id, name, specialization;
};

struct Appointment {
    string appId, patientId, doctorId, date, time;
};

Patient patients[MAX];
Doctor doctors[MAX];
Appointment appointments[MAX];

int patientCount = 0;
int doctorCount = 0;
int appointmentCount = 0;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool empty(const string& s) {
    return s.empty();
}


void loadData() {
    ifstream f;

    patientCount = doctorCount = appointmentCount = 0;

    f.open("patients.txt");
    if (f)
        while (getline(f, patients[patientCount].id) &&
            getline(f, patients[patientCount].name) &&
            getline(f, patients[patientCount].age) &&
            getline(f, patients[patientCount].gender) &&
            getline(f, patients[patientCount].disease) &&
            getline(f, patients[patientCount].medication) &&
            getline(f, patients[patientCount].notes))
            patientCount++;
    f.close();

    f.open("doctors.txt");
    if (f)
        while (getline(f, doctors[doctorCount].id) &&
            getline(f, doctors[doctorCount].name) &&
            getline(f, doctors[doctorCount].specialization))
            doctorCount++;
    f.close();

    f.open("appointments.txt");
    if (f)
        while (getline(f, appointments[appointmentCount].appId) &&
            getline(f, appointments[appointmentCount].patientId) &&
            getline(f, appointments[appointmentCount].doctorId) &&
            getline(f, appointments[appointmentCount].date) &&
            getline(f, appointments[appointmentCount].time))
            appointmentCount++;
    f.close();
}

void saveData() {
    ofstream f;

    f.open("patients.txt");
    for (int i = 0; i < patientCount; i++)
        f << patients[i].id << "\n"
        << patients[i].name << "\n"
        << patients[i].age << "\n"
        << patients[i].gender << "\n"
        << patients[i].disease << "\n"
        << patients[i].medication << "\n"
        << patients[i].notes << "\n";
    f.close();

    f.open("doctors.txt");
    for (int i = 0; i < doctorCount; i++)
        f << doctors[i].id << "\n"
        << doctors[i].name << "\n"
        << doctors[i].specialization << "\n";
    f.close();

    f.open("appointments.txt");
    for (int i = 0; i < appointmentCount; i++)
        f << appointments[i].appId << "\n"
        << appointments[i].patientId << "\n"
        << appointments[i].doctorId << "\n"
        << appointments[i].date << "\n"
        << appointments[i].time << "\n";
    f.close();
}

void login() {
    string u, p;

    while (true) {
        cout << "\nUsername: ";
        getline(cin, u);
        cout << "Password: ";
        getline(cin, p);

        if (empty(u) || empty(p)) {
            cout << "Invalid entry! Fields cannot be empty.\n";
            continue;
        }

        if (u == "admin" && p == "admin") {
            cout << "Login successful.\n";
            return;
        }

        cout << "Invalid credentials! Try again.\n";
    }
}


void addPatient() {
    if (patientCount >= MAX) return;

    Patient& p = patients[patientCount];

    cout << "Patient ID: "; getline(cin, p.id);
    cout << "Name: "; getline(cin, p.name);
    cout << "Age: "; getline(cin, p.age);
    cout << "Gender: "; getline(cin, p.gender);
    cout << "Disease: "; getline(cin, p.disease);

    if (empty(p.id) || empty(p.name) || empty(p.age) ||
        empty(p.gender) || empty(p.disease)) {
        cout << "Invalid input.\n";
        return;
    }

    for (int i = 0; i < patientCount; i++)
        if (patients[i].id == p.id) {
            cout << "Patient already exists.\n";
            return;
        }

    p.medication = "";
    p.notes = "";

    patientCount++;
    saveData();
    cout << "Patient added successfully.\n";
}

void viewPatients() {
    if (patientCount == 0) {
        cout << "No patient record found.\n";
        return;
    }

    for (int i = 0; i < patientCount; i++)
        cout << "\nID: " << patients[i].id
        << "\nName: " << patients[i].name
        << "\nAge: " << patients[i].age
        << "\nGender: " << patients[i].gender
        << "\nDisease: " << patients[i].disease
        << "\nMedication: " << patients[i].medication
        << "\nNotes: " << patients[i].notes << "\n";
}

void updatePatient() {
    if (patientCount == 0) {
        cout << "No patient record found.\n";
        return;
    }

    string id;
    cout << "Enter Patient ID: ";
    getline(cin, id);

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            cout << "New Age: ";
            getline(cin, patients[i].age);
            cout << "New Disease: ";
            getline(cin, patients[i].disease);

            if (empty(patients[i].age) || empty(patients[i].disease)) {
                cout << "Invalid input.\n";
                return;
            }

            saveData();
            cout << "Patient updated.\n";
            return;
        }
    }

    cout << "Patient not found.\n";
}

void searchPatient() {
    if (patientCount == 0) {
        cout << "No patient record found.\n";
        return;
    }

    string key;
    cout << "Enter ID or Name: ";
    getline(cin, key);

    bool found = false;

    for (int i = 0; i < patientCount; i++)
        if (patients[i].id == key || patients[i].name == key) {
            cout << "\nID: " << patients[i].id
                << "\nName: " << patients[i].name
                << "\nAge: " << patients[i].age
                << "\nGender: " << patients[i].gender
                << "\nDisease: " << patients[i].disease << "\n";
            found = true;
        }

    if (!found)
        cout << "No matching patient found.\n";
}

void sortPatients() {
    if (patientCount < 2) {
        cout << "Not enough records to sort.\n";
        return;
    }

    for (int i = 0; i < patientCount - 1; i++)
        for (int j = 0; j < patientCount - i - 1; j++)
            if (patients[j].name > patients[j + 1].name)
                swap(patients[j], patients[j + 1]);

    saveData();
    cout << "Patients sorted A-Z.\n";
}

void addDoctor() {
    if (doctorCount >= MAX) return;

    Doctor& d = doctors[doctorCount];

    cout << "Doctor ID: "; getline(cin, d.id);
    cout << "Name: "; getline(cin, d.name);
    cout << "Specialization: "; getline(cin, d.specialization);

    if (empty(d.id) || empty(d.name) || empty(d.specialization)) {
        cout << "Invalid input.\n";
        return;
    }

    doctorCount++;
    saveData();
    cout << "Doctor added.\n";
}

void viewDoctors() {
    if (doctorCount == 0) {
        cout << "No doctor record found.\n";
        return;
    }

    for (int i = 0; i < doctorCount; i++)
        cout << "\nID: " << doctors[i].id
        << "\nName: " << doctors[i].name
        << "\nSpecialization: " << doctors[i].specialization << "\n";
}

void addAppointment() {
    if (appointmentCount >= MAX) return;

    Appointment& a = appointments[appointmentCount];

    cout << "Appointment ID: "; getline(cin, a.appId);
    cout << "Patient ID: "; getline(cin, a.patientId);
    cout << "Doctor ID: "; getline(cin, a.doctorId);
    cout << "Date: "; getline(cin, a.date);
    cout << "Time: "; getline(cin, a.time);

    if (empty(a.appId) || empty(a.patientId) || empty(a.doctorId)
        || empty(a.date) || empty(a.time)) {
        cout << "Invalid input.\n";
        return;
    }

    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].doctorId == a.doctorId &&
            appointments[i].date == a.date &&
            appointments[i].time == a.time) {
            cout << "Doctor already booked.\n";
            return;
        }

    appointmentCount++;
    saveData();
    cout << "Appointment added.\n";
}

void viewAppointments() {
    if (appointmentCount == 0) {
        cout << "No appointment record found.\n";
        return;
    }

    for (int i = 0; i < appointmentCount; i++)
        cout << "\nAppointment ID: " << appointments[i].appId
        << "\nPatient ID: " << appointments[i].patientId
        << "\nDoctor ID: " << appointments[i].doctorId
        << "\nDate: " << appointments[i].date
        << "\nTime: " << appointments[i].time << "\n";
}

void doctorAddMedNotes() {
    string did, pid;

    cout << "Doctor ID: ";
    getline(cin, did);
    cout << "Patient ID: ";
    getline(cin, pid);

    int pIndex = -1;
    for (int i = 0; i < patientCount; i++)
        if (patients[i].id == pid)
            pIndex = i;

    if (pIndex == -1) {
        cout << "Patient not found.\n";
        return;
    }

    bool allowed = false;
    for (int i = 0; i < appointmentCount; i++)
        if (appointments[i].patientId == pid &&
            appointments[i].doctorId == did)
            allowed = true;

    if (!allowed) {
        cout << "No appointment with this doctor.\n";
        return;
    }

    cout << "Medication: ";
    getline(cin, patients[pIndex].medication);
    cout << "Notes: ";
    getline(cin, patients[pIndex].notes);

    saveData();
    cout << "Medication updated.\n";
}


int main() {
    cout << "=================================================================\n";
    cout << "  MEDICAL INFORMATION SYSTEM By Kashaf Shehzadi & Aliza Jabbar \n";
    cout << "=================================================================\n";

    loadData();
    login();

    int choice;

    do {
        cout << "\n1 Add Patient\n2 View Patients\n3 Update Patient\n4 Search Patient\n";
        cout << "5 Sort Patients\n6 Add Doctor\n7 View Doctors\n";
        cout << "8 Add Appointment\n9 View Appointments\n";
        cout << "10 Doctor Add Medication\n0 Exit\n";

        while (true) {
            cout << "Choice: ";
            if (!(cin >> choice)) {
                cout << "Invalid input! Numbers only.\n";
                clearInput();
                continue;
            }
            clearInput();
            break;
        }

        switch (choice) {
        case 1: addPatient(); break;
        case 2: viewPatients(); break;
        case 3: updatePatient(); break;
        case 4: searchPatient(); break;
        case 5: sortPatients(); break;
        case 6: addDoctor(); break;
        case 7: viewDoctors(); break;
        case 8: addAppointment(); break;
        case 9: viewAppointments(); break;
        case 10: doctorAddMedNotes(); break;
        case 0: cout << "Exiting...\n"; break;
        default: cout << "Invalid option.\n";
        }

    } while (choice != 0);

    return 0;
}
