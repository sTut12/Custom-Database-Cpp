#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Student {
private:
    int id;
    string name;
    int age;
    string course;

public:
    void input() {
        cout << "Enter ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();

        cout << "Enter Course: ";
        getline(cin, course);
    }

    void writeToFile() {
        ofstream file("database.txt", ios::app);
        file << id << "|" << name << "|" << age << "|" << course << endl;
        file.close();
    }

    static void readFromFile() {
        ifstream file("database.txt");
        string line;

        if (!file) {
            cout << "No records found!\n";
            return;
        }

        cout << "\n--- All Records ---\n";
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }

    static void deleteRecord(int deleteId) {
        ifstream file("database.txt");
        ofstream temp("temp.txt");
        string line;
        bool found = false;

        while (getline(file, line)) {
            int fileId = stoi(line.substr(0, line.find("|")));

            if (fileId != deleteId) {
                temp << line << endl;
            } else {
                found = true;
            }
        }

        file.close();
        temp.close();

        remove("database.txt");
        rename("temp.txt", "database.txt");

        if (found)
            cout << "Record deleted successfully!\n";
        else
            cout << "Record not found!\n";
    }

    static void updateRecord(int updateId) {
        ifstream file("database.txt");
        ofstream temp("temp.txt");
        string line;
        bool found = false;

        while (getline(file, line)) {
            int fileId = stoi(line.substr(0, line.find("|")));

            if (fileId == updateId) {
                found = true;
                Student s;
                cout << "\nEnter new details:\n";
                s.input();
                temp << s.id << "|" << s.name << "|" << s.age << "|" << s.course << endl;
            } else {
                temp << line << endl;
            }
        }

        file.close();
        temp.close();

        remove("database.txt");
        rename("temp.txt", "database.txt");

        if (found)
            cout << "Record updated successfully!\n";
        else
            cout << "Record not found!\n";
    }

    static void searchRecord(int searchId) {
        ifstream file("database.txt");
        string line;
        bool found = false;

        while (getline(file, line)) {
            int fileId = stoi(line.substr(0, line.find("|")));

            if (fileId == searchId) {
                cout << "\nRecord Found:\n";
                cout << line << endl;
                found = true;
                break;
            }
        }

        file.close();

        if (!found)
            cout << "Record not found!\n";
    }
};

int main() {
    int choice, id;

    do {
        cout << "\n===== Custom Database Menu =====\n";
        cout << "1. Add Record\n";
        cout << "2. View Records\n";
        cout << "3. Update Record\n";
        cout << "4. Delete Record\n";
        cout << "5. Search Record\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        Student s;

        switch (choice) {
        case 1:
            s.input();
            s.writeToFile();
            cout << "Record added successfully!\n";
            break;

        case 2:
            Student::readFromFile();
            break;

        case 3:
            cout << "Enter ID to update: ";
            cin >> id;
            Student::updateRecord(id);
            break;

        case 4:
            cout << "Enter ID to delete: ";
            cin >> id;
            Student::deleteRecord(id);
            break;

        case 5:
            cout << "Enter ID to search: ";
            cin >> id;
            Student::searchRecord(id);
            break;

        case 6:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}