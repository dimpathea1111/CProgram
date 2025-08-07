#include <iostream>
#include <iomanip>
#include <string>
#include <stack>
#include <queue>
#include <map>
#include <set>
#include <algorithm>
using namespace std;

// Structures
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

struct TreeNode
{
    Employee data;
    TreeNode *left;
    TreeNode *right;
};

// Global Data
Node *head = nullptr;
TreeNode *bstRoot = nullptr;
stack<Employee> deletedStack;
queue<double> salaryQueue;
map<int, set<int>> relationships;
int nextId = 1; // Auto-incremented ID

// ========================== BST =============================
void insertBST(TreeNode *&root, const Employee &emp)
{
    if (!root)
    {
        root = new TreeNode{emp, nullptr, nullptr};
    }
    else if (emp.name < root->data.name)
    {
        insertBST(root->left, emp);
    }
    else
    {
        insertBST(root->right, emp);
    }
}

void inorder(TreeNode *root)
{
    if (!root)
        return;
    inorder(root->left);
    cout << root->data.id << " | " << root->data.name << endl;
    inorder(root->right);
}

void preorder(TreeNode *root)
{
    if (!root)
        return;
    cout << root->data.id << " | " << root->data.name << endl;
    preorder(root->left);
    preorder(root->right);
}

void postorder(TreeNode *root)
{
    if (!root)
        return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data.id << " | " << root->data.name << endl;
}

// ====================== Core Features =========================

void printTableHeader()
{
    cout << left << setw(5) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Gender"
         << setw(25) << "Gmail"
         << setw(10) << "Salary"
         << setw(30) << "Address" << endl;
    cout << string(100, '-') << endl;
}

void printEmployee(const Employee &e)
{
    cout << left << setw(5) << e.id
         << setw(20) << e.name
         << setw(10) << e.gender
         << setw(25) << e.gmail
         << setw(10) << fixed << setprecision(2) << e.salary
         << setw(30) << e.address << endl;
}

void addEmployee()
{
    Employee emp;
    emp.id = nextId++;

    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, emp.name);
    cout << "Enter Gender: ";
    getline(cin, emp.gender);
    cout << "Enter Gmail: ";
    getline(cin, emp.gmail);
    cout << "Enter Salary: ";
    cin >> emp.salary;
    cin.ignore();
    cout << "Enter Address: ";
    getline(cin, emp.address);

    Node *newNode = new Node{emp, head};
    head = newNode;

    insertBST(bstRoot, emp);
    cout << "✅ Employee added with ID: " << emp.id << endl;
}

void displayEmployees()
{
    if (!head)
    {
        cout << "⚠️ No employees to display.\n";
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

void updateEmployee()
{
    int id;
    cout << "Enter ID to update: ";
    cin >> id;

    Node *current = head;
    while (current)
    {
        if (current->data.id == id)
        {
            cin.ignore();
            cout << "Enter New Name: ";
            getline(cin, current->data.name);
            cout << "Enter New Gender: ";
            getline(cin, current->data.gender);
            cout << "Enter New Gmail: ";
            getline(cin, current->data.gmail);
            cout << "Enter New Salary: ";
            cin >> current->data.salary;
            cin.ignore();
            cout << "Enter New Address: ";
            getline(cin, current->data.address);
            cout << "✅ Employee updated.\n";
            return;
        }
        current = current->next;
    }
    cout << "❌ Employee not found.\n";
}

void deleteEmployee()
{
    int id;
    cout << "Enter ID to delete: ";
    cin >> id;

    Node *current = head, *prev = nullptr;
    while (current)
    {
        if (current->data.id == id)
        {
            if (prev)
                prev->next = current->next;
            else
                head = current->next;

            deletedStack.push(current->data);
            delete current;
            cout << "✅ Employee deleted.\n";
            return;
        }
        prev = current;
        current = current->next;
    }
    cout << "❌ Employee not found.\n";
}

void sortEmployeesByName()
{
    vector<Employee> list;
    Node *current = head;
    while (current)
    {
        list.push_back(current->data);
        current = current->next;
    }

    sort(list.begin(), list.end(), [](const Employee &a, const Employee &b)
         { return a.name < b.name; });

    if (list.empty())
    {
        cout << "⚠️ No employees to sort.\n";
        return;
    }

    printTableHeader();
    for (const auto &e : list)
        printEmployee(e);
}

void searchEmployeeById()
{
    int id;
    cout << "Enter ID to search: ";
    cin >> id;

    Node *current = head;
    while (current)
    {
        if (current->data.id == id)
        {
            printTableHeader();
            printEmployee(current->data);
            return;
        }
        current = current->next;
    }
    cout << "❌ Employee not found.\n";
}

void viewDeletedEmployees()
{
    if (deletedStack.empty())
    {
        cout << "⚠️ No deleted employees.\n";
        return;
    }
    printTableHeader();
    stack<Employee> temp = deletedStack;
    while (!temp.empty())
    {
        printEmployee(temp.top());
        temp.pop();
    }
}

void addToSalaryQueue()
{
    double salary;
    cout << "Enter salary to enqueue: ";
    cin >> salary;
    salaryQueue.push(salary);
    cout << "✅ Salary added to queue.\n";
}

void viewSalaryQueue()
{
    if (salaryQueue.empty())
    {
        cout << "⚠️ No salaries in queue.\n";
        return;
    }
    queue<double> temp = salaryQueue;
    cout << "Salaries in Queue:\n";
    while (!temp.empty())
    {
        cout << "- " << fixed << setprecision(2) << temp.front() << endl;
        temp.pop();
    }
}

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
        cout << "⚠️ No relationships.\n";
        return;
    }
    for (auto &[id, rels] : relationships)
    {
        cout << "Employee " << id << " is connected to: ";
        for (int r : rels)
            cout << r << " ";
        cout << endl;
    }
}

// ========================== MAIN ==============================

int main()
{
    int choice;
    do
    {
        cout << "\n===== Employee Management System =====4\n";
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
        cout << "Select option: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addEmployee();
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
            inorder(bstRoot);
            break;
        case 11:
            preorder(bstRoot);
            break;
        case 12:
            postorder(bstRoot);
            break;
        case 13:
            addRelationship();
            break;
        case 14:
            viewRelationships();
            break;
        case 15:
            cout << "👋 Exiting program. Goodbye!\n";
            break;
        default:
            cout << "❌ Invalid option.\n";
        }
    } while (choice != 15);

    return 0;
}
