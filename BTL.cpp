#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Manager {
public:
    virtual void display() = 0;
    virtual void add() = 0;
    virtual void remove() = 0;
    virtual void update() = 0;
    virtual ~Manager() {}
};

class ClassRoom {
private:
    string classId;
    string className;
    string major;
    string type;

public:
    void input();
    void output();
    string getId();
    void setId(string id);
};

class ClassManager : public Manager {
private:
    vector<ClassRoom> classes;
    bool isDuplicateId(string id);

public:
    void display() override;
    void add() override;
    void remove() override;
    void update() override;
};

class Student {
private:
    string studentId;
    string name;
    string dob;
    string email;
    string phone;

public:
    void input();
    void output();
    string getId();
};

class StudentManager : public Manager {
private:
    vector<Student> students;
    bool isDuplicateId(string id);

public:
    void display() override;
    void add() override;
    void remove() override;
    void update() override;
};

void subMenu(Manager* manager);

int main() {
    ClassManager classManager;
    StudentManager studentManager;

    int choice;
    do {
        cout << "\n===== MENU TONG =====\n";
        cout << "1. Quan ly lop hoc\n";
        cout << "2. Quan ly sinh vien\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> choice;

        switch (choice) {
        case 1:
            subMenu(&classManager);
            break;
        case 2:
            subMenu(&studentManager);
            break;
        }
    } while (choice != 0);

    return 0;
}

void ClassRoom::input() {
    cout << "Ten lop: ";
    getline(cin, className);
    cout << "Chuyen nganh: ";
    getline(cin, major);
    cout << "Phan loai (CNTT/Ngoai ngu): ";
    getline(cin, type);
}

void ClassRoom::output() {
    cout << left << setw(12) << classId
         << setw(20) << className
         << setw(20) << major
         << setw(15) << type << endl;
}

string ClassRoom::getId() {
    return classId;
}

void ClassRoom::setId(string id) {
    classId = id;
}

bool ClassManager::isDuplicateId(string id) {
    for (auto &c : classes) {
        if (c.getId() == id) return true;
    }
    return false;
}

void ClassManager::display() {
    if (classes.empty()) {
        cout << "Danh sach lop hoc rong. Vui long them lop truoc!\n";
        return;
    }

    cout << "\nDANH SACH LOP HOC\n";
    cout << left << setw(12) << "Ma lop"
         << setw(20) << "Ten lop"
         << setw(20) << "Chuyen nganh"
         << setw(15) << "Phan loai" << endl;
    cout << string(67, '-') << endl;

    for (auto &c : classes) {
        c.output();
    }
}

void ClassManager::add() {
    ClassRoom c;
    string id;
    cin.ignore();

    do {
        cout << "Ma lop: ";
        getline(cin, id);
        if (isDuplicateId(id)) {
            cout << "Ma lop da ton tai! Vui long nhap lai.\n";
        }
    } while (isDuplicateId(id));

    c.setId(id);
    c.input();
    classes.push_back(c);
}

void ClassManager::remove() {
    if (classes.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }

    string id;
    cin.ignore();

    while (true) {
        cout << "Nhap ma lop can xoa: ";
        getline(cin, id);

        for (auto it = classes.begin(); it != classes.end(); it++) {
            if (it->getId() == id) {
                classes.erase(it);
                cout << "Xoa thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay lop. Vui long nhap lai.\n";
    }
}

void ClassManager::update() {
    if (classes.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }

    string oldId, newId;
    cin.ignore();

    while (true) {
        cout << "Nhap ma lop can cap nhat: ";
        getline(cin, oldId);

        for (auto &c : classes) {
            if (c.getId() == oldId) {
                do {
                    cout << "Nhap ma lop moi: ";
                    getline(cin, newId);
                    if (newId != oldId && isDuplicateId(newId)) {
                        cout << "Ma lop da ton tai! Vui long nhap lai.\n";
                    }
                } while (newId != oldId && isDuplicateId(newId));

                c.setId(newId);
                c.input();
                cout << "Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay lop. Vui long nhap lai.\n";
    }
}

void Student::input() {
    cout << "Ma SV: ";
    getline(cin, studentId);
    cout << "Ten SV: ";
    getline(cin, name);
    cout << "Ngay sinh: ";
    getline(cin, dob);
    cout << "Email: ";
    getline(cin, email);
    cout << "So dien thoai: ";
    getline(cin, phone);
}

void Student::output() {
    cout << left << setw(12) << studentId
         << setw(20) << name
         << setw(15) << dob
         << setw(25) << email
         << setw(15) << phone << endl;
}

string Student::getId() {
    return studentId;
}

bool StudentManager::isDuplicateId(string id) {
    for (auto &s : students) {
        if (s.getId() == id) return true;
    }
    return false;
}

void StudentManager::display() {
    if (students.empty()) {
        cout << "Danh sach sinh vien rong. Vui long them sinh vien truoc!\n";
        return;
    }

    cout << "\nDANH SACH SINH VIEN\n";
    cout << left << setw(12) << "Ma SV"
         << setw(20) << "Ten SV"
         << setw(15) << "Ngay sinh"
         << setw(25) << "Email"
         << setw(15) << "SDT" << endl;
    cout << string(87, '-') << endl;

    for (auto &s : students) {
        s.output();
    }
}

void StudentManager::add() {
    Student s;
    cin.ignore();

    do {
        s.input();
        if (isDuplicateId(s.getId())) {
            cout << "Ma sinh vien da ton tai! Vui long nhap lai.\n";
        }
    } while (isDuplicateId(s.getId()));

    students.push_back(s);
}

void StudentManager::remove() {
    if (students.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }

    string id;
    cin.ignore();

    while (true) {
        cout << "Nhap ma SV can xoa: ";
        getline(cin, id);

        for (auto it = students.begin(); it != students.end(); it++) {
            if (it->getId() == id) {
                students.erase(it);
                cout << "Xoa thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay sinh vien. Vui long nhap lai.\n";
    }
}

void StudentManager::update() {
    if (students.empty()) {
        cout << "Danh sach rong!\n";
        return;
    }

    string id;
    cin.ignore();

    while (true) {
        cout << "Nhap ma SV can cap nhat: ";
        getline(cin, id);

        for (auto &s : students) {
            if (s.getId() == id) {
                s.input();
                cout << "Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay sinh vien. Vui long nhap lai.\n";
    }
}

void subMenu(Manager* manager) {
    int choice;
    do {
        cout << "\n1. Hien thi\n2. Them moi\n3. Xoa\n4. Cap nhat\n0. Quay lai\n";
        cout << "Chon: ";
        cin >> choice;

        switch (choice) {
        case 1:
            manager->display();
            break;
        case 2:
            manager->add();
            break;
        case 3:
            manager->remove();
            break;
        case 4:
            manager->update();
            break;
        }
    } while (choice != 0);
}

