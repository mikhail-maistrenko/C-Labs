#define NOMINMAX
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <windows.h> 

using namespace std;

int readInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка! Введите целое число от " << minVal << " до " << maxVal << ".\n";
    }
}

string readString(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (!s.empty()) return s;
        cout << "Ошибка! Строка не может быть пустой.\n";
    }
}

class MedicalRecord {
private:
    string diagnosis;
    string treatment;
    string recordDate;
public:
    MedicalRecord() : diagnosis("не установлен"), treatment("не назначено"), recordDate("01.01.2026") {}

    MedicalRecord(const string& diag, const string& treat, const string& date)
        : diagnosis(diag), treatment(treat), recordDate(date) {
    }

    void setDiagnosis(const string& d) { diagnosis = d; }
    void setTreatment(const string& t) { treatment = t; }
    void setDate(const string& d) { recordDate = d; }

    string getDiagnosis() const { return diagnosis; }
    string getTreatment() const { return treatment; }
    string getDate() const { return recordDate; }

    void print() const {
        cout << "  Диагноз: " << diagnosis
            << " | Лечение: " << treatment
            << " | Дата: " << recordDate << "\n";
    }
};

class Doctor {
private:
    string fullName;
    string specialization;
public:
    Doctor() : fullName("Неизвестный"), specialization("Терапевт") {}
    Doctor(const string& name, const string& spec) : fullName(name), specialization(spec) {}

    string getName() const { return fullName; }
    string getSpec() const { return specialization; }

    void print() const {
        cout << "  Врач: " << fullName << " (" << specialization << ")\n";
    }
};

class Patient {
private:
    string fullName;
    int age;
    MedicalRecord record;      
    Doctor* doctor;            
public:
    Patient(const string& name, int a, const string& diag,
        const string& treat, const string& date, Doctor* doc)
        : fullName(name), age(a), record(diag, treat, date), doctor(doc) {
    }

    Patient() : fullName("Пациент"), age(0), doctor(nullptr) {}

    string getName() const { return fullName; }
    int getAge() const { return age; }

    const MedicalRecord& getRecord() const { return record; }

    Doctor* getDoctor() const { return doctor; }

    void setDoctor(Doctor* d) { doctor = d; }
    void setRecord(const MedicalRecord& r) { record = r; }

    void print() const {
        cout << "Пациент: " << fullName << ", возраст: " << age << "\n";
        record.print();
        if (doctor) doctor->print();
        else cout << "  Врач не назначен.\n";
    }
};

class Department {
private:
    string name;
    vector<Patient*> patients;   
public:
    Department(const string& n) : name(n) {}
    Department() : name("Отделение") {}

    string getName() const { return name; }

    void addPatient(Patient* p) {
        if (p) patients.push_back(p);
    }

    void printPatients() const {
        cout << "Отделение \"" << name << "\":\n";
        if (patients.empty()) { cout << "  Пациентов нет.\n"; return; }
        for (const auto* p : patients) p->print();
    }

    Patient* findPatientByName(const string& n) const {
        for (auto* p : patients)
            if (p->getName() == n) return p;
        return nullptr;
    }

    const vector<Patient*>& getPatients() const { return patients; }
};

class Hospital {
private:
    string name;
    vector<Department> departments;
public:
    Hospital(const string& n) : name(n) {}

    void addDepartment(const Department& d) { departments.push_back(d); }

    void printAllRecords() const {
        cout << "\n История болезней пациентов больницы \"" << name;
        for (const auto& dep : departments) {
            cout << "Отделение: " << dep.getName() << "\n";
            for (const auto* p : dep.getPatients()) {
                cout << "  " << p->getName() << " (возраст " << p->getAge() << ")\n";
                p->getRecord().print(); 
            }
        }
    }

    bool assignDoctor(const string& depName, const string& patName, Doctor* doc) {
        for (auto& dep : departments) {
            if (dep.getName() == depName) {
                Patient* p = dep.findPatientByName(patName);
                if (p) { p->setDoctor(doc); return true; }
            }
        }
        return false;
    }

    void printDoctors() const {
        cout << "\n Врачи больницы \n";
        for (const auto& dep : departments)
            for (const auto* p : dep.getPatients())
                if (p->getDoctor()) p->getDoctor()->print();
    }

    vector<Department>& getDepartments() { return departments; }
};

Patient* generateRandomPatient(Doctor* doc) {
    static const string names[] = { "Чистяков Д.И.", "Сабельников П.С.", "Кустовой М.М.",
                                   "Кузнецова Р.А.", "Сичкарев В.В." };
    static const string diags[] = { "ОРВИ", "Гастрит", "Гипертония", "Ангина", "Мигрень" };
    static const string treats[] = { "Постельный режим", "Диета", "Лекарства", "Физиотерапия", "Покой" };
    int i = rand() % 5;
    int age = 18 + rand() % 60;
    return new Patient(names[i], age, diags[i], treats[i], "01.01.2026", doc);
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    Hospital hospital("Городская больница 1");

    Doctor doctor1("Кутовой А.М.", "Терапевт");
    Doctor doctor2("Козлова Е.Н.", "Кардиолог"); 

    Department dep1("Терапевтическое");
    Department dep2("Кардиологическое");
    hospital.addDepartment(dep1);
    hospital.addDepartment(dep2);

    vector<Patient*> allPatients;

    while (true) {
        cout << "\nМЕНЮ\n";
        cout << "1. Добавить пациента вручную\n";
        cout << "2. Сгенерировать случайного пациента\n";
        cout << "3. Показать всех пациентов по отделениям\n";
        cout << "4. Показать историю болезней\n";
        cout << "5. Показать врачей\n";
        cout << "6. Назначить врача пациенту\n";
        cout << "0. Выход\n";

        int choice = readInt("Выбор: ", 0, 6);

        if (choice == 0) break;

        if (choice == 1 || choice == 2) {
            cout << "Отделения:\n1 - Терапевтическое\n2 - Кардиологическое\n";
            int depChoice = readInt("Выберите отделение (1-2): ", 1, 2);
            Department& dep = (depChoice == 1) ? hospital.getDepartments()[0]
                : hospital.getDepartments()[1];

            Patient* p = nullptr;
            if (choice == 2) {
                p = generateRandomPatient(nullptr);
                cout << "Сгенерирован пациент: " << p->getName() << "\n";
            }
            else {
                string name = readString("Введите ФИО пациента: ");
                int age = readInt("Введите возраст (0-130): ", 0, 130);
                string diag = readString("Введите диагноз: ");
                string treat = readString("Введите лечение: ");
                string date = readString("Введите дату записи: ");

                cout << "Врачи:\n1 - Кутовой А.М.\n2 - Козлова Е.Н.\n0 - без врача\n";
                int docChoice = readInt("Выберите врача (0-2): ", 0, 2);
                Doctor* doc = (docChoice == 1) ? &doctor1 :
                    (docChoice == 2) ? &doctor2 : nullptr;

                p = new Patient(name, age, diag, treat, date, doc);
            }

            allPatients.push_back(p);
            dep.addPatient(p);
            cout << "Пациент добавлен в отделение \"" << dep.getName() << "\".\n";
        }
        else if (choice == 3) {
            for (auto& dep : hospital.getDepartments()) dep.printPatients();
        }
        else if (choice == 4) {
            hospital.printAllRecords();
        }
        else if (choice == 5) {
            hospital.printDoctors();
        }
        else if (choice == 6) {
            string depName = readString("Введите название отделения: ");
            string patName = readString("Введите ФИО пациента: ");
            cout << "Врачи:\n1 - Кутовой А.М.\n2 - Козлова Е.Н.\n";
            int docChoice = readInt("Выберите врача (1-2): ", 1, 2);
            Doctor* doc = (docChoice == 1) ? &doctor1 : &doctor2;
            if (hospital.assignDoctor(depName, patName, doc))
                cout << "Врач назначен.\n";
            else
                cout << "Пациент или отделение не найдены.\n";
        }
    }

    for (auto* p : allPatients) delete p;

    cout << "Программа завершена.\n";
    return 0;
}