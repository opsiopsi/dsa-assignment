#include <iostream>
#include <string>

using namespace std;

struct Student {
    string id;
    string name;
    string dept;
    int year;
    double gpa;
};

struct Node {
    Student data;
    Node* prev;
    Node* next;
};

class StudentList {
private:
    Node* head;
    Node* tail;
    int size;

public:
    StudentList() {
        head = NULL;
        tail = NULL;
        size = 0;
    }

    ~StudentList() {
        Node* temp = head;
        while (temp != NULL) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    bool checkDuplicate(string id) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data.id == id) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    void addBeginning(Student s) {
        if (checkDuplicate(s.id)) {
            cout << "Error: Student ID already exists!" << endl;
            return;
        }

        Node* newNode = new Node;
        newNode->data = s;
        newNode->prev = NULL;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
        cout << "Student added at beginning." << endl;
    }

    void addEnd(Student s) {
        if (checkDuplicate(s.id)) {
            cout << "Error: Student ID already exists!" << endl;
            return;
        }

        Node* newNode = new Node;
        newNode->data = s;
        newNode->prev = NULL;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
        cout << "Student added at end." << endl;
    }

    void insertPosition(Student s, int pos) {
        if (checkDuplicate(s.id)) {
            cout << "Error: Student ID already exists!" << endl;
            return;
        }

        if (pos < 1 || pos > size + 1) {
            cout << "Invalid position!" << endl;
            return;
        }

        if (pos == 1) {
            addBeginning(s);
            return;
        }

        if (pos == size + 1) {
            addEnd(s);
            return;
        }

        Node* newNode = new Node;
        newNode->data = s;

        Node* temp = head;
        for (int i = 1; i < pos - 1; i++) {
            temp = temp->next;
        }

        newNode->next = temp->next;
        newNode->prev = temp;
        temp->next->prev = newNode;
        temp->next = newNode;

        size++;
        cout << "Student inserted at position " << pos << endl;
    }

    void displayHeadToTail() {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = head;
        cout << "\n--- Student List (Head to Tail) ---" << endl;
        while (temp != NULL) {
            cout << "ID: " << temp->data.id 
                 << " | Name: " << temp->data.name 
                 << " | Dept: " << temp->data.dept 
                 << " | Year: " << temp->data.year 
                 << " | GPA: " << temp->data.gpa << endl;
            temp = temp->next;
        }
    }

    void displayTailToHead() {
        if (tail == NULL) {
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = tail;
        cout << "\n--- Student List (Tail to Head) ---" << endl;
        while (temp != NULL) {
            cout << "ID: " << temp->data.id 
                 << " | Name: " << temp->data.name 
                 << " | Dept: " << temp->data.dept 
                 << " | Year: " << temp->data.year 
                 << " | GPA: " << temp->data.gpa << endl;
            temp = temp->prev;
        }
    }

    void searchStudent(string id) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data.id == id) {
                cout << "\nStudent Found:" << endl;
                cout << "ID: " << temp->data.id << endl;
                cout << "Name: " << temp->data.name << endl;
                cout << "Department: " << temp->data.dept << endl;
                cout << "Year: " << temp->data.year << endl;
                cout << "GPA: " << temp->data.gpa << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Student not found." << endl;
    }

    void updateStudent(string id) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data.id == id) {
                cin.ignore();
                cout << "Enter new Name: ";
                getline(cin, temp->data.name);
                cout << "Enter new Department: ";
                getline(cin, temp->data.dept);
                cout << "Enter new Year of Study: ";
                cin >> temp->data.year;
                cout << "Enter new GPA: ";
                cin >> temp->data.gpa;
                cout << "Student updated successfully." << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Student not found." << endl;
    }

    void deleteStudent(string id) {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = head;
        while (temp != NULL && temp->data.id != id) {
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Student not found." << endl;
            return;
        }

        if (temp == head && temp == tail) {
            head = NULL;
            tail = NULL;
        } else if (temp == head) {
            head = head->next;
            head->prev = NULL;
        } else if (temp == tail) {
            tail = tail->prev;
            tail->next = NULL;
        } else {
            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;
        }

        delete temp;
        size--;
        cout << "Student deleted successfully." << endl;
    }

    void countStudents() {
        cout << "Total students: " << size << endl;
    }
};

Student getStudentInput() {
    Student s;
    cin.ignore();
    cout << "Enter Student ID: ";
    getline(cin, s.id);
    cout << "Enter Full Name: ";
    getline(cin, s.name);
    cout << "Enter Department: ";
    getline(cin, s.dept);
    cout << "Enter Year of Study: ";
    cin >> s.year;
    cout << "Enter GPA: ";
    cin >> s.gpa;
    return s;
}

int main() {
    StudentList list;
    int choice;

    while (true) {
        cout << "\n=== STUDENT MANAGEMENT SYSTEM ===" << endl;
        cout << "1. Add student at beginning" << endl;
        cout << "2. Add student at end" << endl;
        cout << "3. Insert student at position" << endl;
        cout << "4. Display all students (head to tail)" << endl;
        cout << "5. Display all students (tail to head)" << endl;
        cout << "6. Search student by ID" << endl;
        cout << "7. Update student" << endl;
        cout << "8. Delete student by ID" << endl;
        cout << "9. Count total students" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Exiting..." << endl;
            break;
        } else if (choice == 1) {
            Student s = getStudentInput();
            list.addBeginning(s);
        } else if (choice == 2) {
            Student s = getStudentInput();
            list.addEnd(s);
        } else if (choice == 3) {
            int pos;
            cout << "Enter position: ";
            cin >> pos;
            Student s = getStudentInput();
            list.insertPosition(s, pos);
        } else if (choice == 4) {
            list.displayHeadToTail();
        } else if (choice == 5) {
            list.displayTailToHead();
        } else if (choice == 6) {
            string id;
            cout << "Enter ID to search: ";
            cin >> id;
            list.searchStudent(id);
        } else if (choice == 7) {
            string id;
            cout << "Enter ID to update: ";
            cin >> id;
            list.updateStudent(id);
        } else if (choice == 8) {
            string id;
            cout << "Enter ID to delete: ";
            cin >> id;
            list.deleteStudent(id);
        } else if (choice == 9) {
            list.countStudents();
        } else {
            cout << "Invalid choice. Try again." << endl;
        }
    }

    return 0;
}