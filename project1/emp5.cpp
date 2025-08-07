#include <iostream>
#include <iomanip>
#include <string>
#include <stack>
#include <queue>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
using namespace std;

struct Employee
{
    int id;
    string name;
    string gender;
    string gmail;
    double salary;
    string address;
};

struct Node
{
    Employee data;
    Node *next;
};

// Globals
Node *head = nullptr;
stack<Employee> deletedEmployees; // For deleted employees (Stack)
queue<int> salaryQueue;           // Store employee IDs for salary updates
map<int, set<int>> relationships; // Employee relationships graph

// --------------------- Helper Functions ---------------------

void printTableHeader()
{
    cout << left << setw(5) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Gender"
         << setw(25) << "Gmail"
         << setw(12) << "Salary"
         << setw(30) << "Address" << endl;
    cout << string(102, '-') << endl;
}

void printEmployee(const Employee &e)
{
    cout << left << setw(5) << e.id
         << setw(20) << e.name
         << setw(10) << e.gender
         << setw(25) << e.gmail
         << setw(12) << fixed << setprecision(2) << e.salary
         << setw(30) << e.address << endl;
}

Node *findEmployeeById(int id)
{
    Node *current = head;
    while (current)
    {
        if (current->data.id == id)
            return current;
        current = current->next;
    }
    return nullptr;
}

// --------------------- Menu Features -------------------------

// 1. Add Employees using loop
void addEmployees()
{
    int n;
    cout << "Enter number of employees to add: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; ++i)
    {
        Employee emp;
        cout << "\nEnter details for Employee #" << (i + 1) << ":\n";
        cout << "ID: ";
        cin >> emp.id;
        cin.ignore();
        cout << "Name: ";
        getline(cin, emp.name);
        cout << "Gender: ";
        getline(cin, emp.gender);
        cout << "Gmail: ";
        getline(cin, emp.gmail);
        cout << "Salary: ";
        cin >> emp.salary;
        cin.ignore();
        cout << "Address: ";
        getline(cin, emp.address);

        Node *newNode = new Node{emp, nullptr};
        newNode->next = head;
        head = newNode;
    }
    cout << "✅ Employees added successfully.\n";
}

// 2. Display Employees
void displayEmployees()
{
    if (!head)
    {
        cout << "No employees to display.\n";
        return;
    }
    printTableHeader();
    Node *current = head;
    while (current)
    {
        printEmployee(current->data);
        current = current->next;
    }
}

// 3. Update Employee by ID
void updateEmployee()
{
    int id;
    cout << "Enter employee ID to update: ";
    cin >> id;
    cin.ignore();

    Node *empNode = findEmployeeById(id);
    if (!empNode)
    {
        cout << "Employee with ID " << id << " not found.\n";
        return;
    }

    cout << "Updating employee with ID " << id << ". Enter new info:\n";
    cout << "Name: ";
    getline(cin, empNode->data.name);
    cout << "Gender: ";
    getline(cin, empNode->data.gender);
    cout << "Gmail: ";
    getline(cin, empNode->data.gmail);
    cout << "Salary: ";
    cin >> empNode->data.salary;
    cin.ignore();
    cout << "Address: ";
    getline(cin, empNode->data.address);

    cout << "✅ Employee updated.\n";
}

// 4. Delete Employee by ID
void deleteEmployee()
{
    int id;
    cout << "Enter employee ID to delete: ";
    cin >> id;

    Node *current = head;
    Node *prev = nullptr;

    while (current)
    {
        if (current->data.id == id)
        {
            if (prev)
                prev->next = current->next;
            else
                head = current->next;

            deletedEmployees.push(current->data);
            delete current;
            cout << "✅ Employee deleted and saved to deleted stack.\n";
            return;
        }
        prev = current;
        current = current->next;
    }
    cout << "Employee not found.\n";
}

// 5. Sort Employees by Name (using vector for sorting)
void sortEmployeesByName()
{
    if (!head)
    {
        cout << "No employees to sort.\n";
        return;
    }

    vector<Employee> list;
    Node *current = head;
    while (current)
    {
        list.push_back(current->data);
        current = current->next;
    }

    sort(list.begin(), list.end(), [](const Employee &a, const Employee &b)
         { return a.name < b.name; });

    printTableHeader();
    for (auto &emp : list)
    {
        printEmployee(emp);
    }
}

// 6. Search Employee by ID
void searchEmployeeById()
{
    int id;
    cout << "Enter employee ID to search: ";
    cin >> id;

    Node *empNode = findEmployeeById(id);
    if (!empNode)
    {
        cout << "Employee not found.\n";
        return;
    }

    printTableHeader();
    printEmployee(empNode->data);
}

// 7. View Deleted Employees (Stack)
void viewDeletedEmployees()
{
    if (deletedEmployees.empty())
    {
        cout << "No deleted employees to show.\n";
        return;
    }

    stack<Employee> tempStack = deletedEmployees;
    printTableHeader();
    while (!tempStack.empty())
    {
        printEmployee(tempStack.top());
        tempStack.pop();
    }
}

// 8. Add to Salary Queue and update salary
void addToSalaryQueue()
{
    int id;
    cout << "Enter employee ID to update salary and add to queue: ";
    cin >> id;

    Node *empNode = findEmployeeById(id);
    if (!empNode)
    {
        cout << "Employee not found.\n";
        return;
    }

    cout << "Current salary: " << empNode->data.salary << endl;
    cout << "Enter new salary: ";
    double newSalary;
    cin >> newSalary;

    empNode->data.salary = newSalary;
    salaryQueue.push(id);

    cout << "✅ Salary updated and employee added to salary queue.\n";
}

// 9. View Salary Queue (full employee info)
void viewSalaryQueue()
{
    if (salaryQueue.empty())
    {
        cout << "Salary queue is empty.\n";
        return;
    }

    queue<int> tempQueue = salaryQueue;
    printTableHeader();

    while (!tempQueue.empty())
    {
        int id = tempQueue.front();
        tempQueue.pop();

        Node *empNode = findEmployeeById(id);
        if (empNode)
        {
            printEmployee(empNode->data);
        }
    }
}

// 10,11,12 BST Traversals - simplified placeholders
void bstInorder()
{
    cout << "[BST In-order Traversal is not implemented in this demo]\n";
}
void bstPreorder()
{
    cout << "[BST Pre-order Traversal is not implemented in this demo]\n";
}
void bstPostorder()
{
    cout << "[BST Post-order Traversal is not implemented in this demo]\n";
}

// 13,14 Employee relationships graph - simplified placeholders
void addRelationship()
{
    int id1, id2;
    cout << "Enter first employee ID: ";
    cin >> id1;
    cout << "Enter second employee ID: ";
    cin >> id2;
    relationships[id1].insert(id2);
    relationships[id2].insert(id1);
    cout << "✅ Relationship added.\n";
}

void viewRelationships()
{
    if (relationships.empty())
    {
        cout << "No relationships found.\n";
        return;
    }
    for (auto &[emp, friends] : relationships)
    {
        cout << "Employee " << emp << " is connected to: ";
        for (int f : friends)
            cout << f << " ";
        cout << endl;
    }
}

// ----------------------- Main -------------------------------
int main()
{
    int choice;
    do
    {
        cout << "\n===== Employee Management System =====5\n";
        cout << " 1. Add Employee\n";
        cout << " 2. Display Employees (Linked List)\n";
        cout << " 3. Update Employee by ID\n";
        cout << " 4. Delete Employee by ID\n";
        cout << " 5. Sort Employees by Name\n";
        cout << " 6. Search Employee by ID\n";
        cout << " 7. View Deleted Employees (Stack)\n";
        cout << " 8. Add to Salary Queue\n";
        cout << " 9. View Salary Queue\n";
        cout << "10. BST In-order Traversal\n";
        cout << "11. BST Pre-order Traversal\n";
        cout << "12. BST Post-order Traversal\n";
        cout << "13. Add Relationship Between Employees (Graph)\n";
        cout << "14. View Employee Relationships\n";
        cout << "15. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
            addEmployees();
            break;
        case 2:
            displayEmployees();
            break;
        case 3:
            updateEmployee();
            break;
        case 4:
            deleteEmployee();
            break;
        case 5:
            sortEmployeesByName();
            break;
        case 6:
            searchEmployeeById();
            break;
        case 7:
            viewDeletedEmployees();
            break;
        case 8:
            addToSalaryQueue();
            break;
        case 9:
            viewSalaryQueue();
            break;
        case 10:
            bstInorder();
            break;
        case 11:
            bstPreorder();
            break;
        case 12:
            bstPostorder();
            break;
        case 13:
            addRelationship();
            break;
        case 14:
            viewRelationships();
            break;
        case 15:
            cout << "Exiting program.\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 15);

    // Cleanup linked list memory on exit
    while (head)
    {
        Node *temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}
