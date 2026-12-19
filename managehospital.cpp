 #include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
 #include  <cstdlib>
#include <sstream>
#include <limits>
using namespace std;

const int MAX = 100;
const string FILE_NAME = "hospital_data.txt";

// ========================================
// STRUCTURES
// ========================================

struct Patient
{

    int id;
    string name;
    int age;
    string gender;
    string phone;
    string symptoms;
    string department;
    bool emergency;
};

struct Doctor
{
    int id;
    string name;
    string department;
    string phone;
};

struct Appointment
{
    int id;
    int patientId;
    int doctorId;
    string date;
};

struct Medicine
{
    int id;
    string name;
    int stock;
    double price;
};

// ========================================
// GLOBAL ARRAYS
// ========================================

Patient patients[MAX];
Doctor doctors[MAX];
Appointment appointments[MAX];
Medicine medicines[MAX];

int patientCount = 0;
int doctorCount = 0;
int appointmentCount = 0;
int medicineCount = 0;

int nextPatientId = 1001;
int nextDoctorId = 201;
int nextAppointmentId = 501;
int nextMedicineId = 301;

// ========================================
// INPUT FUNCTIONS
// ========================================

string inputText(string message)
{
    string value;

    cout << message;
    getline(cin, value);

    for (int i = 0; i < value.length(); i++)
    {
        if (value[i] == '|')
            value[i] = '/';
    }

    return value;
}

int inputInteger(string message)
{
    string line;
    int value;
    stringstream ss;

    while (true)
    {
        cout << message;
        getline(cin, line);

        ss.clear();
        ss.str(line);

        if (ss >> value && !(ss >> line))
            return value;

        cout << "Invalid input! Enter a whole number.\n";
    }
}

double inputDouble(string message)
{
    string line;
    double value;
    stringstream ss;

    while (true)
    {
        cout << message;
        getline(cin, line);

        ss.clear();
        ss.str(line);

        if (ss >> value && !(ss >> line) && value >= 0)
            return value;

        cout << "Invalid amount! Try again.\n";
    }
}

// ========================================
// SEARCH FUNCTIONS
// ========================================

int findPatient(int id)
{
    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i].id == id)
            return i;
    }

    return -1;
}

int findDoctor(int id)
{
    for (int i = 0; i < doctorCount; i++)
    {
        if (doctors[i].id == id)
            return i;
    }

    return -1;
}

int findMedicine(int id)
{
    for (int i = 0; i < medicineCount; i++)
    {
        if (medicines[i].id == id)
            return i;
    }

    return -1;
}

// ========================================
// SAVE DATA TO FILE
// ========================================

void saveData()
{
    ofstream file(FILE_NAME.c_str());

    if (!file)
    {
        cout << "Unable to save data!\n";
        return;
    }

    for (int i = 0; i < patientCount; i++)
    {
        file << "P|" << patients[i].id << "|"
             << patients[i].name << "|"
             << patients[i].age << "|"
             << patients[i].gender << "|"
             << patients[i].phone << "|"
             << patients[i].symptoms << "|"
             << patients[i].department << "|"
             << patients[i].emergency << "\n";
    }

    for (int i = 0; i < doctorCount; i++)
    {
        file << "D|" << doctors[i].id << "|"
             << doctors[i].name << "|"
             << doctors[i].department << "|"
             << doctors[i].phone << "\n";
    }

    for (int i = 0; i < appointmentCount; i++)
    {
        file << "A|" << appointments[i].id << "|"
             << appointments[i].patientId << "|"
             << appointments[i].doctorId << "|"
             << appointments[i].date << "\n";
    }

    for (int i = 0; i < medicineCount; i++)
    {
        file << "M|" << medicines[i].id << "|"
             << medicines[i].name << "|"
             << medicines[i].stock << "|"
             << medicines[i].price << "\n";
    }

    file.close();
}

// ========================================
// LOAD DATA FROM FILE
// ========================================

void loadData()
{
    ifstream file(FILE_NAME.c_str());
    string line;

    while (getline(file, line))
    {
        stringstream ss(line);
        string type, value;

        getline(ss, type, '|');

        if (type == "P" && patientCount < MAX)
        {
            Patient p;

            getline(ss, value, '|');
            p.id = atoi(value.c_str());

            getline(ss, p.name, '|');

            getline(ss, value, '|');
            p.age = atoi(value.c_str());

            getline(ss, p.gender, '|');
            getline(ss, p.phone, '|');
            getline(ss, p.symptoms, '|');
            getline(ss, p.department, '|');

            getline(ss, value, '|');
            p.emergency = (value == "1");

            patients[patientCount++] = p;

            if (p.id >= nextPatientId)
                nextPatientId = p.id + 1;
        }

        else if (type == "D" && doctorCount < MAX)
        {
            Doctor d;

            getline(ss, value, '|');
            d.id = atoi(value.c_str());

            getline(ss, d.name, '|');
            getline(ss, d.department, '|');
            getline(ss, d.phone, '|');

            doctors[doctorCount++] = d;

            if (d.id >= nextDoctorId)
                nextDoctorId = d.id + 1;
        }

        else if (type == "A" && appointmentCount < MAX)
        {
            Appointment a;

            getline(ss, value, '|');
            a.id = atoi(value.c_str());

            getline(ss, value, '|');
            a.patientId = atoi(value.c_str());

            getline(ss, value, '|');
            a.doctorId = atoi(value.c_str());

            getline(ss, a.date, '|');

            appointments[appointmentCount++] = a;

            if (a.id >= nextAppointmentId)
                nextAppointmentId = a.id + 1;
        }

        else if (type == "M" && medicineCount < MAX)
        {
            Medicine m;

            getline(ss, value, '|');
            m.id = atoi(value.c_str());

            getline(ss, m.name, '|');

            getline(ss, value, '|');
            m.stock = atoi(value.c_str());

            getline(ss, value, '|');
            m.price = atof(value.c_str());

            medicines[medicineCount++] = m;

            if (m.id >= nextMedicineId)
                nextMedicineId = m.id + 1;
        }
    }

    file.close();
}

// ========================================
// PATIENT MANAGEMENT
// ========================================

void addPatient()
{
    if (patientCount >= MAX)
    {
        cout << "Patient storage is full!\n";
        return;
    }

    Patient p;

    p.id = nextPatientId++;

    cout << "\n========== PATIENT REGISTRATION ==========\n";

    p.name = inputText("Enter patient name: ");
    p.age = inputInteger("Enter age: ");
    p.gender = inputText("Enter gender: ");
    p.phone = inputText("Enter phone number: ");
    p.symptoms = inputText("Enter symptoms: ");
    p.department = inputText("Enter department: ");

    p.emergency = false;

    patients[patientCount++] = p;

    saveData();

    cout << "\nPatient registered successfully!\n";
    cout << "Patient ID: " << p.id << "\n";
}

void viewPatients()
{
    cout << "\n========== ALL PATIENTS ==========\n";

    if (patientCount == 0)
    {
        cout << "No patient records found.\n";
        return;
    }

    for (int i = 0; i < patientCount; i++)
    {
        cout << "\nPatient ID: " << patients[i].id;
        cout << "\nName: " << patients[i].name;
        cout << "\nAge: " << patients[i].age;
        cout << "\nGender: " << patients[i].gender;
        cout << "\nPhone: " << patients[i].phone;
        cout << "\nDepartment: " << patients[i].department;
        cout << "\nSymptoms: " << patients[i].symptoms;
        cout << "\nEmergency: "
             << (patients[i].emergency ? "YES" : "NO");
        cout << "\n----------------------------------\n";
    }
}

void searchPatient()
{
    int id = inputInteger("Enter patient ID: ");

    int index = findPatient(id);

    if (index == -1)
    {
        cout << "Patient not found!\n";
        return;
    }

    cout << "\nPatient Found!\n";
    cout << "Name: " << patients[index].name << "\n";
    cout << "Age: " << patients[index].age << "\n";
    cout << "Phone: " << patients[index].phone << "\n";
    cout << "Department: " << patients[index].department << "\n";
}

void updatePatient()
{
    int id = inputInteger("Enter patient ID to update: ");

    int index = findPatient(id);

    if (index == -1)
    {
        cout << "Patient not found!\n";
        return;
    }

    cout << "\nEnter new information:\n";

    patients[index].name = inputText("New name: ");
    patients[index].age = inputInteger("New age: ");
    patients[index].phone = inputText("New phone: ");
    patients[index].department = inputText("New department: ");

    saveData();

    cout << "Patient information updated!\n";
}

void deletePatient()
{
    int id = inputInteger("Enter patient ID to delete: ");

    int index = findPatient(id);

    if (index == -1)
    {
        cout << "Patient not found!\n";
        return;
    }

    for (int i = index; i < patientCount - 1; i++)
    {
        patients[i] = patients[i + 1];
    }

    patientCount--;

    // Remove appointments belonging to this patient
    for (int i = 0; i < appointmentCount; )
    {
        if (appointments[i].patientId == id)
        {
            for (int j = i; j < appointmentCount - 1; j++)
                appointments[j] = appointments[j + 1];

            appointmentCount--;
        }
        else
        {
            i++;
        }
    }

    saveData();

    cout << "Patient deleted successfully!\n";
}

// ========================================
// DOCTOR MANAGEMENT
// ========================================

void addDoctor()
{
    if (doctorCount >= MAX)
    {
        cout << "Doctor storage is full!\n";
        return;
    }

    Doctor d;

    d.id = nextDoctorId++;

    cout << "\n========== DOCTOR REGISTRATION ==========\n";

    d.name = inputText("Doctor name: ");
    d.department = inputText("Department: ");
    d.phone = inputText("Phone number: ");

    doctors[doctorCount++] = d;

    saveData();

    cout << "Doctor registered!\n";
    cout << "Doctor ID: " << d.id << "\n";
}

void viewDoctors()
{
    cout << "\n========== DOCTOR DIRECTORY ==========\n";

    if (doctorCount == 0)
    {
        cout << "No doctors registered.\n";
        return;
    }

    for (int i = 0; i < doctorCount; i++)
    {
        cout << "\nDoctor ID: " << doctors[i].id;
        cout << "\nName: " << doctors[i].name;
        cout << "\nDepartment: " << doctors[i].department;
        cout << "\nPhone: " << doctors[i].phone;
        cout << "\n----------------------------------\n";
    }
}

// ========================================
// APPOINTMENT MANAGEMENT
// ========================================

void bookAppointment()
{
    if (appointmentCount >= MAX)
    {
        cout << "Appointment storage is full!\n";
        return;
    }

    int patientId = inputInteger("Enter patient ID: ");
    int doctorId = inputInteger("Enter doctor ID: ");

    if (findPatient(patientId) == -1)
    {
        cout << "Patient does not exist!\n";
        return;
    }

    if (findDoctor(doctorId) == -1)
    {
        cout << "Doctor does not exist!\n";
        return;
    }

    Appointment a;

    a.id = nextAppointmentId++;
    a.patientId = patientId;
    a.doctorId = doctorId;
    a.date = inputText("Enter appointment date: ");

    appointments[appointmentCount++] = a;

    saveData();

    cout << "\nAppointment booked successfully!\n";
    cout << "Appointment ID: " << a.id << "\n";
}

void viewAppointments()
{
    cout << "\n========== APPOINTMENT RECORDS ==========\n";

    if (appointmentCount == 0)
    {
        cout << "No appointments found.\n";
        return;
    }

    for (int i = 0; i < appointmentCount; i++)
    {
        int p = findPatient(appointments[i].patientId);
        int d = findDoctor(appointments[i].doctorId);

        cout << "\nAppointment ID: " << appointments[i].id;

        cout << "\nPatient: ";
        if (p != -1)
            cout << patients[p].name;
        else
            cout << "Unknown";

        cout << "\nDoctor: ";
        if (d != -1)
            cout << doctors[d].name;
        else
            cout << "Unknown";

        cout << "\nDate: " << appointments[i].date;
        cout << "\n----------------------------------\n";
    }
}

// ========================================
// EMERGENCY UNIT
// ========================================

void emergencyRegistration()
{
    if (patientCount >= MAX)
    {
        cout << "Patient storage is full!\n";
        return;
    }

    Patient p;

    p.id = nextPatientId++;

    cout << "\n========== EMERGENCY REGISTRATION ==========\n";

    p.name = inputText("Patient name: ");
    p.age = inputInteger("Patient age: ");
    p.gender = inputText("Gender: ");
    p.phone = inputText("Phone: ");
    p.symptoms = inputText("Emergency details: ");

    p.department = "Emergency";
    p.emergency = true;

    patients[patientCount++] = p;

    saveData();

    cout << "\nEmergency record created!\n";
    cout << "Patient ID: " << p.id << "\n";
    cout << "Please alert qualified hospital staff immediately.\n";
}

// ========================================
// SMART PHARMACY
// ========================================

void addMedicine()
{
    if (medicineCount >= MAX)
    {
        cout << "Medicine storage is full!\n";
        return;
    }

    Medicine m;

    m.id = nextMedicineId++;

    cout << "\n========== ADD MEDICINE ==========\n";

    m.name = inputText("Medicine name: ");
    m.stock = inputInteger("Available quantity: ");
    m.price = inputDouble("Price per unit: ");

    if (m.stock < 0)
    {
        cout << "Invalid stock quantity!\n";
        return;
    }

    medicines[medicineCount++] = m;

    saveData();

    cout << "Medicine added successfully!\n";
}

void viewMedicines()
{
    cout << "\n========== PHARMACY INVENTORY ==========\n";

    if (medicineCount == 0)
    {
        cout << "No medicine records found.\n";
        return;
    }

    for (int i = 0; i < medicineCount; i++)
    {
        cout << "\nMedicine ID: " << medicines[i].id;
        cout << "\nName: " << medicines[i].name;
        cout << "\nStock: " << medicines[i].stock;
        cout << "\nPrice: Rs. " << medicines[i].price;

        if (medicines[i].stock <= 5)
            cout << "\nLOW STOCK ALERT!";

        cout << "\n----------------------------------\n";
    }
}

void sellMedicine()
{
    int id = inputInteger("Enter medicine ID: ");

    int index = findMedicine(id);

    if (index == -1)
    {
        cout << "Medicine not found!\n";
        return;
    }

    int quantity = inputInteger("Enter quantity: ");

    if (quantity <= 0 || quantity > medicines[index].stock)
    {
        cout << "Invalid quantity or insufficient stock!\n";
        return;
    }

    double total = quantity * medicines[index].price;

    medicines[index].stock -= quantity;

    saveData();

    cout << "\nMedicine sale successful!\n";
    cout << "Total amount: Rs. " << total << "\n";
    cout << "Remaining stock: " << medicines[index].stock << "\n";
}

// ========================================
// BILLING SYSTEM
// ========================================

void generateBill()
{
    int id = inputInteger("Enter patient ID: ");

    int index = findPatient(id);

    if (index == -1)
    {
        cout << "Patient not found!\n";
        return;
    }

    cout << "\n========== SMART HOSPITAL BILL ==========\n";

    double consultation = inputDouble("Consultation fee: ");
    double tests = inputDouble("Test charges: ");
    double medicine = inputDouble("Medicine charges: ");

    double total = consultation + tests + medicine;

    cout << "\nPatient: " << patients[index].name;
    cout << "\nPatient ID: " << id;

    cout << fixed << setprecision(2);

    cout << "\nConsultation: Rs. " << consultation;
    cout << "\nTests: Rs. " << tests;
    cout << "\nMedicine: Rs. " << medicine;

    cout << "\n----------------------------------";
    cout << "\nTOTAL BILL: Rs. " << total;
    cout << "\n==================================\n";
}

// ========================================
// SMART DEPARTMENT SUGGESTIONS
// ========================================

void smartSuggestions()
{
    cout << "\n========== SMART DEPARTMENT GUIDE ==========\n";

    cout << "Enter a symptom or concern:\n";

    string symptom = inputText("> ");

    // Convert to lowercase for simple matching
    for (int i = 0; i < symptom.length(); i++)
    {
        if (symptom[i] >= 'A' && symptom[i] <= 'Z')
            symptom[i] = symptom[i] + 32;
    }

    if (symptom.find("heart") != string::npos ||
        symptom.find("chest") != string::npos)
    {
        cout << "Suggested department: Cardiology\n";
    }

    else if (symptom.find("skin") != string::npos ||
             symptom.find("rash") != string::npos)
    {
        cout << "Suggested department: Dermatology\n";
    }

    else if (symptom.find("eye") != string::npos)
    {
        cout << "Suggested department: Ophthalmology\n";
    }

    else if (symptom.find("bone") != string::npos ||
             symptom.find("joint") != string::npos)
    {
        cout << "Suggested department: Orthopedics\n";
    }

    else if (symptom.find("tooth") != string::npos)
    {
        cout << "Suggested department: Dentistry\n";
    }

    else
    {
        cout << "Suggested department: General Medicine\n";
    }

    cout << "\nThis is a basic educational department guide, ";
    cout << "not a medical diagnosis.\n";

    cout << "For urgent symptoms, seek immediate medical attention.\n";
}

// ========================================
// HOSPITAL ANALYTICS
// ========================================

void hospitalStatistics()
{
    cout << "\n========== HOSPITAL ANALYTICS ==========\n";

    int emergencyCount = 0;

    for (int i = 0; i < patientCount; i++)
    {
        if (patients[i].emergency)
            emergencyCount++;
    }

    int totalStock = 0;

    for (int i = 0; i < medicineCount; i++)
    {
        totalStock += medicines[i].stock;
    }

    cout << "\nTotal Patients: " << patientCount;
    cout << "\nRegistered Doctors: " << doctorCount;
    cout << "\nTotal Appointments: " << appointmentCount;
    cout << "\nEmergency Patients: " << emergencyCount;
    cout << "\nMedicine Types: " << medicineCount;
    cout << "\nTotal Medicine Units: " << totalStock;

    cout << "\n\nSYSTEM STATUS: ONLINE";
    cout << "\nHEALTHCARE NETWORK: ACTIVE\n";
}

// ========================================
// MENUS
// ========================================

void patientMenu()
{
    int choice;

    do
    {
        cout << "\n========== PATIENT MANAGEMENT ==========\n";
        cout << "1. Add Patient\n";
        cout << "2. View All Patients\n";
        cout << "3. Search Patient\n";
        cout << "4. Update Patient\n";
        cout << "5. Delete Patient\n";
        cout << "0. Back to Main Menu\n";

        choice = inputInteger("Enter choice: ");

        switch (choice)
        {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 0: break;
  default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

void doctorMenu()
{
    int choice;

    do
    {
        cout << "\n========== DOCTOR MANAGEMENT ==========\n";
        cout << "1. Add Doctor\n";
        cout << "2. View Doctors\n";
        cout << "0. Back\n";
														   choice = inputInteger("Enter choice: ");

        switch (choice)
        {
            case 1: addDoctor(); break;
            case 2: viewDoctors(); break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

// ========================================
// MAIN FUNCTION
// ========================================

int main()
{
    loadData();

    int choice;

    cout << "\n";
    cout << "================================================\n";
    cout << "             SMART HOSPITAL 2050                \n";
    cout << "          NEXT GENERATION HEALTHCARE            \n";
    cout << "================================================\n";
cout << "\nWelcome to the Future of Healthcare!\n";

    do
    {
        cout << "\n";
        cout << "================================================\n";
        cout << "               MAIN DASHBOARD                  \n";
        cout << "================================================\n";

        cout << "\n1.  Patient Management";
        cout << "\n2.  Doctor Management";
        cout << "\n3.  Appointment Booking";
        cout << "\n4.  Emergency Unit";
        cout << "\n5.  Medical Records";
        cout << "\n6.  Smart Pharmacy";
        cout << "\n7.  Billing System";
        cout << "\n8.  Smart Suggestions";
        cout << "\n9.  Hospital Analytics";
        cout << "\n0.  Exit";

        cout << "\n\nSYSTEM STATUS: ONLINE";
        cout << "\n----------------------------------------------\n";

        choice = inputInteger("Select an option: ");

        switch (choice)
        {
            case 1:
                patientMenu();
                break;

            case 2:
                doctorMenu();
                break;

            case 3:
                bookAppointment();
                break;

            case 4:
                emergencyRegistration();
                break;

            case 5:
                viewPatients();
                break;

            case 6:
            {
                int pharmacyChoice;

                do
                {
                    cout << "\n========== SMART PHARMACY ==========\n";
                    cout << "1. Add Medicine\n";
                    cout << "2. View Medicines\n";
                    cout << "3. Sell Medicine\n";
                    cout << "0. Back\n";
pharmacyChoice = inputInteger("Choice: ");

                    switch (pharmacyChoice)
                    {
                        case 1: addMedicine(); break;
                        case 2: viewMedicines(); break;
                        case 3: sellMedicine(); break;
                        case 0: break;
                        default: cout << "Invalid choice!\n";
                    }

                } while (pharmacyChoice != 0);

                break;
            }

            case 7:
                generateBill();
                break;

            case 8:
                smartSuggestions();
                break;

            case 9:
                hospitalStatistics();
                break;

            case 0:
                saveData();

                cout << "\n============================================\n";
                cout << "       THANK YOU FOR USING OUR SYSTEM       \n";
                cout << "          SMART HOSPITAL 2050               \n";
                cout << "============================================\n";

                break;

            default:
                cout << "\nInvalid option! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
