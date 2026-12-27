#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <fstream>
using namespace std;

const int HR_MIN = 60;
const int HR_MAX = 100;
const int SPO2_CRITICAL = 90;
const int SPO2_LOW = 92;
const int RR_MIN = 10;
const int RR_MAX = 20;

struct Reading {
    string patientId;
    string patientname;
    string sex;
    string birthDate;
    int age;
    string date;
    string time;
    int heartRate;
    int respiratoryRate;
    int systolic;
    int diastolic;
    double temperature;
    int oxygen;
    string complaint;
};

template <typename T>
T readNumber(const string &prompt) {
    cout << prompt;
    string line;

    while (getline(cin, line)) {
        istringstream in(line);
        T value;
        char extra;

        if (in >> value && !(in >> extra))
            return value;

        cout << "Invalid, try again: ";
    }

    exit(0);
}

string readline(const string &x) {
    string text;
    cout << x;

    if (!getline(cin, text))
        exit(0);

    return text;
}

string trim(const string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");

    if (start == string::npos)
        return "";

    size_t end = s.find_last_not_of(" \t\r\n");

    return s.substr(start, end - start + 1);
}

string readNonEmpty(const string &prompt) {
    while (true) {
        string s = trim(readline(prompt));

        if (!s.empty())
            return s;

        cout << "This cannot be empty." << endl;
    }
}

int readIntRange(const string &prompt, int lo, int hi) {
    while (true) {
        int v = readNumber<int>(prompt);

        if (v >= lo && v <= hi)
            return v;

        cout << "Must be between " << lo
             << " and " << hi << "." << endl;
    }
}

double readDoubleRange(const string &prompt,
                       double lo, double hi) {
    while (true) {
        double v = readNumber<double>(prompt);

        if (v >= lo && v <= hi)
            return v;

        cout << "Must be between " << lo
             << " and " << hi << "." << endl;
    }
}

bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0)
           || (y % 400 == 0);
}

int daysInMonth(int y, int m) {
    if (m == 2)
        return isLeap(y) ? 29 : 28;

    if (m == 4 || m == 6 || m == 9 || m == 11)
        return 30;

    return 31;
}

string formatDate(int y, int m, int d) {
    string date = to_string(y) + "-";

    if (m < 10)
        date += "0";

    date += to_string(m) + "-";

    if (d < 10)
        date += "0";

    date += to_string(d);

    return date;
}

string today() {
    time_t now = time(0);
    tm *t = localtime(&now);

    return formatDate(
        t->tm_year + 1900,
        t->tm_mon + 1,
        t->tm_mday
    );
}

string currentTime() {
    time_t now = time(0);
    char text[6];

    strftime(text, sizeof(text), "%H:%M", localtime(&now));

    return text;
}

string showDate(const string &date) {
    return date.substr(8, 2) + "/" +
           date.substr(5, 2) + "/" +
           date.substr(0, 4);
}

string readBirthDate() {
    while (true) {
        istringstream in(
            readline("Date of birth (DD/MM/YYYY): ")
        );

        int d, m, y;
        char slash1, slash2, extra;

        if (!(in >> d >> slash1 >> m >> slash2 >> y)
            || (in >> extra)
            || slash1 != '/'
            || slash2 != '/'
            || y < 1900
            || m < 1
            || m > 12
            || d < 1
            || d > daysInMonth(y, m)) {

            cout << "Invalid date, use DD/MM/YYYY."
                 << endl;
            continue;
        }

        string date = formatDate(y, m, d);

        if (date <= today())
            return date;

        cout << "Date of birth cannot be in the future."
             << endl;
    }
}

int calculateAge(const string &birth,
                 const string &onDate) {
    int age = stoi(onDate.substr(0, 4))
              - stoi(birth.substr(0, 4));

    if (onDate.substr(5) < birth.substr(5))
        age--;

    return age;
}

string readSex() {
    while (true) {
        string s = trim(readline("Sex (M/F): "));

        if (s == "M" || s == "m")
            return "Male";

        if (s == "F" || s == "f")
            return "Female";

        cout << "Please enter M or F." << endl;
    }
}

string checkReading(const Reading &r) {
    string warnings = "";

    if (r.heartRate < HR_MIN)
        warnings += "[Low heart rate (bradycardia)] ";
    else if (r.heartRate > HR_MAX)
        warnings += "[High heart rate (tachycardia)] ";

    if (r.respiratoryRate < RR_MIN)
        warnings += "[Low respiratory rate (bradypnea)] ";
    else if (r.respiratoryRate > RR_MAX)
        warnings += "[High respiratory rate (tachypnea)] ";

    if (r.systolic >= 180 || r.diastolic >= 120)
        warnings += "[Very high blood pressure - urgent] ";
    else if (r.systolic >= 140 || r.diastolic >= 90)
        warnings += "[High blood pressure] ";

    if (r.systolic <= 90)
        warnings += "[Low blood pressure] ";

    if (r.temperature < 36.0)
        warnings += "[Low temperature] ";
    else if (r.temperature > 38.0)
        warnings += "[Fever] ";

    if (r.oxygen < SPO2_CRITICAL)
        warnings += "[Severe low oxygen - emergency] ";
    else if (r.oxygen <= SPO2_LOW)
        warnings += "[Low oxygen] ";

    if (warnings == "")
        return "All normal";

    return warnings;
}

void printReading(const Reading &r, ostream &out = cout) {
    out << "Patient ID: " << r.patientId << endl;

    out << r.patientname << " | " << r.sex
        << ", " << r.age << " years old"
        << " (born " << showDate(r.birthDate) << ")"
        << endl;

    out << " Chief complaint: "
        << r.complaint << endl;

    out << " Reading on " << showDate(r.date)
        << " at " << r.time
        << " | HR " << r.heartRate
        << " | RR " << r.respiratoryRate
        << " | BP " << r.systolic
        << "/" << r.diastolic
        << " | Temp " << r.temperature << " C"
        << " | SpO2 " << r.oxygen << "%"
        << endl;

    out << " Status: " << checkReading(r) << endl;
}

void exportReport(const vector<Reading> &readings) {
    if (readings.size() == 0) {
        cout << "No readings yet." << endl;
        return;
    }

    ofstream file("medical_report.txt");

    if (!file) {
        cout << "Could not save the report." << endl;
        return;
    }

    file << "VITAL SIGNS REPORT - created "
         << showDate(today()) << endl;

    file << "For educational use only, not medical advice."
         << endl;

    for (const Reading &r : readings) {
        file << "----------------------------------------"
             << endl;

        printReading(r, file);
    }

    file.close();

    if (file)
        cout << "Report saved to medical_report.txt"
             << endl;
    else
        cout << "Could not save the report." << endl;
}

string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = s[i] + 32;
    }

    return s;
}

string generatePatientId(const vector<Reading> &readings) {
    while (true) {
        int number = 10000 + rand() % 90000;
        string id = "PT-" + to_string(number);

        bool exists = false;

        for (const Reading &r : readings) {
            if (r.patientId == id) {
                exists = true;
                break;
            }
        }

        if (!exists)
            return id;
    }
}

void viewAll(const vector<Reading> &readings) {
    if (readings.size() == 0) {
        cout << "No readings yet." << endl;
        return;
    }

    for (const Reading &r : readings)
        printReading(r);
}

void viewByPatientId(const vector<Reading> &readings) {
    if (readings.size() == 0) {
        cout << "No readings yet." << endl;
        return;
    }

    string id = toLower(trim(
        readline("Patient ID: ")
    ));

    bool found = false;

    for (const Reading &r : readings) {
        if (toLower(r.patientId) == id) {
            printReading(r);
            found = true;
        }
    }

    if (!found)
        cout << "No readings found for that patient ID."
             << endl;
}

void readVitals(Reading &r) {
    r.heartRate = readIntRange(
        "Heart rate (bpm): ", 20, 250
    );

    r.respiratoryRate = readIntRange(
        "Respiratory rate (breaths/min): ", 4, 80
    );

    while (true) {
        r.systolic = readIntRange(
            "Systolic BP: ", 40, 260
        );

        r.diastolic = readIntRange(
            "Diastolic BP: ", 20, 150
        );

        if (r.systolic > r.diastolic)
            break;

        cout << "Systolic must be higher than diastolic. "
             << "Enter both again." << endl;
    }

    r.temperature = readDoubleRange(
        "Temperature (Celsius): ", 30.0, 45.0
    );

    r.oxygen = readIntRange(
        "Oxygen SpO2 (%): ", 50, 100
    );
}

void addReading(vector<Reading> &readings) {
    Reading r;

    r.patientname = readNonEmpty("Patient name: ");

    r.sex = readSex();
    r.birthDate = readBirthDate();

    bool existingPatient = false;

    for (const Reading &existing : readings) {
        if (toLower(existing.patientname) == toLower(r.patientname)
            && existing.birthDate == r.birthDate) {

            r.patientId = existing.patientId;
            existingPatient = true;
            break;
        }
    }

    if (!existingPatient)
        r.patientId = generatePatientId(readings);

    r.complaint = readNonEmpty("Chief complaint: ");

    r.date = today();
    r.time = currentTime();
    r.age = calculateAge(r.birthDate, r.date);

    readVitals(r);

    readings.push_back(r);

    cout << "Reading saved!" << endl;
    cout << "Patient ID: " << r.patientId << endl;
}

int chooseReading(const vector<Reading> &readings) {
    if (readings.size() == 0) {
        cout << "No readings yet." << endl;
        return -1;
    }

    for (size_t i = 0; i < readings.size(); i++) {
        const Reading &r = readings[i];

        cout << i + 1 << ". "
             << r.patientname << " (" << r.patientId << ") | "
             << showDate(r.date) << " "
             << r.time << " | "
             << r.complaint << endl;
    }

    int choice = readIntRange(
        "Reading number (0 to cancel): ",
        0,
        readings.size()
    );

    if (choice == 0)
        return -1;

    return choice - 1;
}

void modifyReading(vector<Reading> &readings) {
    int index = chooseReading(readings);

    if (index < 0)
        return;

    Reading &r = readings[index];

    printReading(r);

    cout << "What do you want to change?" << endl;
    cout << "1. Name\n"
         << "2. Sex\n"
         << "3. Date of birth\n"
         << "4. Chief complaint\n"
         << "5. Vital signs\n"
         << "0. Cancel" << endl;

    int choice = readIntRange("Choose: ", 0, 5);

    if (choice == 0)
        return;

    if (choice == 1) {
        r.patientname = readNonEmpty("Patient name: ");
    }
    else if (choice == 2) {
        r.sex = readSex();
    }
    else if (choice == 3) {
        r.birthDate = readBirthDate();
        r.age = calculateAge(r.birthDate, r.date);
    }
    else if (choice == 4) {
        r.complaint = readNonEmpty("Chief complaint: ");
    }
    else {
        readVitals(r);
    }

    cout << "Reading updated!" << endl;
}

void deleteReading(vector<Reading> &readings) {
    int index = chooseReading(readings);

    if (index < 0)
        return;

    printReading(readings[index]);

    string answer = readline(
        "Delete this reading? (y/n): "
    );

    if (answer == "y" || answer == "Y") {
        readings.erase(readings.begin() + index);

        cout << "Reading deleted." << endl;
    }
    else {
        cout << "Nothing was deleted." << endl;
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    vector<Reading> readings;

    cout << "\nVital Signs Logger - "
         << "for educational use only, not medical advice."
         << endl;

    while (true) {
        cout << "\n=== Vital Signs Logger ===" << endl;
        cout << "1. Add reading" << endl;
        cout << "2. View all readings" << endl;
        cout << "3. View by patient ID" << endl;
        cout << "4. Modify a reading" << endl;
        cout << "5. Delete a reading" << endl;
        cout << "6. Export report to file" << endl;
        cout << "7. Exit" << endl;

        int choice = readNumber<int>("Choose: ");

        if (choice == 1)
            addReading(readings);
        else if (choice == 2)
            viewAll(readings);
        else if (choice == 3)
            viewByPatientId(readings);
        else if (choice == 4)
            modifyReading(readings);
        else if (choice == 5)
            deleteReading(readings);
        else if (choice == 6)
            exportReport(readings);
        else if (choice == 7)
            break;
        else
            cout << "Invalid choice." << endl;
    }

    return 0;
}
