
#include <iostream>
#include <fstream>
using namespace std;

class Student {
    int rollno, marks;
    char name[20];
public:
    Student() { rollno = -1; marks = 0; name[0] = '\0'; }
    void input() {
        cout << "Enter Roll no: ";
        cin >> rollno;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Marks: ";
        cin >> marks;
    }
    void display() {
        cout << rollno << "\t" << name << "\t" << marks << endl;
    }
    int getRollno() { return rollno; }
    void setRollno(int r) { rollno = r; }
};

class Hashfile {
    fstream file;
    int size = 10;
public:
    int hashfunction(int key) { return key % size; }
    void create() {
        file.open("student.dat", ios::out | ios::binary);
        Student s;
        for (int i = 0; i < size; i++) file.write((char*)&s, sizeof(s));
        file.close();
        cout << "Database created\n";
    }
    void insertWithoutReplacement() {
        Student s;
        s.input();
        int pos = hashfunction(s.getRollno());
        file.open("student.dat", ios::in | ios::out | ios::binary);
        Student temp;
        bool inserted = false;
        for (int i = 0; i < size; i++) {
            int curr = (pos + i) % size;
            file.seekg(curr * sizeof(Student), ios::beg);
            file.read((char*)&temp, sizeof(temp));
            if (temp.getRollno() == -1) {
                file.seekp(curr * sizeof(Student), ios::beg);
                file.write((char*)&s, sizeof(s));
                cout << "Record inserted at position " << curr << ".\n";
                inserted = true;
                break;
            }
        }
        if (!inserted) cout << "Hash table is full.\n";
        file.close();
    }
    void insertWithReplacement() {
        Student s;
        s.input();
        int pos = hashfunction(s.getRollno());
        file.open("student.dat", ios::in | ios::out | ios::binary);
        Student temp;
        bool inserted = false;
        for (int i = 0; i < size; i++) {
            int curr = (pos + i) % size;
            file.seekg(curr * sizeof(Student), ios::beg);
            file.read((char*)&temp, sizeof(temp));
            if (temp.getRollno() == -1) {
                file.seekp(curr * sizeof(Student), ios::beg);
                file.write((char*)&s, sizeof(s));
                cout << "Record inserted at position " << curr << ".\n";
                inserted = true;
                break;
            } else if (hashfunction(temp.getRollno()) != curr) {
                file.seekp(curr * sizeof(Student), ios::beg);
                file.write((char*)&s, sizeof(s));
                cout << "Record inserted with replacement at position " << curr << ".\n";
                s = temp;
                pos = (curr + 1) % size;
                i = 0;
            }
        }
        if (!inserted) cout << "Hash table is full.\n";
        file.close();
    }
    void displayAll() {
        file.open("student.dat", ios::in | ios::binary);
        Student s;
        cout << "RollNo\tName\tMarks\n";
        for (int i = 0; i < size; i++) {
            file.read((char*)&s, sizeof(s));
            if (s.getRollno() != -1) s.display();
        }
        file.close();
    }
    void search(int key) {
        int pos = hashfunction(key);
        file.open("student.dat", ios::in | ios::binary);
        Student s;
        bool found = false;
        for (int i = 0; i < size; i++) {
            int curr = (pos + i) % size;
            file.seekg(curr * sizeof(Student), ios::beg);
            file.read((char*)&s, sizeof(s));
            if (s.getRollno() == key) {
                cout << "Record found at position " << curr << ":\n";
                s.display();
                found = true;
                break;
            }
        }
        if (!found) cout << "Record not found.\n";
        file.close();
    }
    void remove(int key) {
        int pos = hashfunction(key);
        file.open("student.dat", ios::in | ios::out | ios::binary);
        Student s;
        bool found = false;
        for (int i = 0; i < size; i++) {
            int curr = (pos + i) % size;
            file.seekg(curr * sizeof(Student), ios::beg);
            file.read((char*)&s, sizeof(s));
            if (s.getRollno() == key) {
                Student empty;
                file.seekp(curr * sizeof(Student), ios::beg);
                file.write((char*)&empty, sizeof(empty));
                cout << "Record deleted from position " << curr << ".\n";
                found = true;
                break;
            }
        }
        if (!found) cout << "Record not found.\n";
        file.close();
    }
    void modify(int key) {
        int pos = hashfunction(key);
        file.open("student.dat", ios::in | ios::out | ios::binary);
        Student s;
        bool found = false;
        for (int i = 0; i < size; i++) {
            int curr = (pos + i) % size;
            file.seekg(curr * sizeof(Student), ios::beg);
            file.read((char*)&s, sizeof(s));
            if (s.getRollno() == key) {
                cout << "Current record:\n";
                s.display();
                cout << "Enter new details:\n";
                s.input();
                file.seekp(curr * sizeof(Student), ios::beg);
                file.write((char*)&s, sizeof(s));
                cout << "Record modified at position " << curr << ".\n";
                found = true;
                break;
            }
        }
        if (!found) cout << "Record not found.\n";
        file.close();
    }
};

int main() {
    Hashfile h;
    int ch, key;
    do {
        cout << "\n1. Create Database\n2. Insert (Without Replacement)\n3. Insert (With Replacement)\n4. Display All\n5. Search\n6. Delete\n7. Modify\n0. Exit\nEnter choice: ";
        cin >> ch;
        switch (ch) {
            case 1: h.create(); break;
            case 2: h.insertWithoutReplacement(); break;
            case 3: h.insertWithReplacement(); break;
            case 4: h.displayAll(); break;
            case 5: cout << "Enter roll no to search: "; cin >> key; h.search(key); break;
            case 6: cout << "Enter roll no to delete: "; cin >> key; h.remove(key); break;
            case 7: cout << "Enter roll no to modify: "; cin >> key; h.modify(key); break;
        }
    } while (ch != 0);
    return 0;
}
