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

const string RESET = "\033[0m";
const string RED = "\033[31m";
const string BLUE = "\033[34m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string CYAN = "\033[36m";
const string MAGENTA = "\033[35m";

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

Node *head = nullptr;
TreeNode *bstRoot = nullptr;
stack<Employee> deletedEmployees;
queue<int> salaryQueue;
map<int, set<int>> relationships;

void printTableHeader()
{
    cout << YELLOW;
    cout << left << setw(5) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Gender"
         << setw(25) << "Gmail"
         << setw(12) << "Salary"
         << setw(30) << "Address" << endl;
    cout << string(102, '-') << endl;
    cout << RESET;
}

void printEmployee(const Employee &e)
{
    cout << CYAN;
    cout << left << setw(5) << e.id
         << setw(20) << e.name
         << setw(10) << e.gender
         << setw(25) << e.gmail
         << setw(12) << fixed << setprecision(2) << e.salary
         << setw(30) << e.address << endl;
    cout << RESET;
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

TreeNode *insertBST(TreeNode *root, const Employee &emp)
{
    if (!root)
        return new TreeNode{emp, nullptr, nullptr};
    if (emp.id < root->data.id)
        root->left = insertBST(root->left, emp);
    else if (emp.id > root->data.id)
        root->right = insertBST(root->right, emp);
    return root;
}

void addEmployees()
{
    int n;
    cout << BLUE << "Enter number of employees to add: " << RESET;
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; ++i)
    {
        Employee emp;
        cout << GREEN << "\nEnter details for Employee #" << (i + 1) << ":\n"
             << RESET;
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

        bstRoot = insertBST(bstRoot, emp);
    }
    cout << GREEN << "\u2705 Employees added successfully.\n"
         << RESET;
}

void displayEmployees()
{
    if (!head)
    {
        cout << RED << "No employees to display.\n"
             << RESET;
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
    cout << "Enter employee ID to update: ";
    cin >> id;
    cin.ignore();

    Node *empNode = findEmployeeById(id);
    if (!empNode)
    {
        cout << RED << "Employee with ID " << id << " not found.\n"
             << RESET;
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

    cout << GREEN << "\u2705 Employee updated.\n"
         << RESET;
}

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
            cout << GREEN << "\u2705 Employee deleted and saved to deleted stack.\n"
                 << RESET;
            return;
        }
        prev = current;
        current = current->next;
    }
    cout << RED << "Employee not found.\n"
         << RESET;
}

void sortEmployeesByName()
{
    if (!head)
    {
        cout << RED << "No employees to sort.\n"
             << RESET;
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

void searchEmployeeById()
{
    int id;
    cout << "Enter employee ID to search: ";
    cin >> id;

    Node *empNode = findEmployeeById(id);
    if (!empNode)
    {
        cout << RED << "Employee not found.\n"
             << RESET;
        return;
    }

    printTableHeader();
    printEmployee(empNode->data);
}

void viewDeletedEmployees()
{
    if (deletedEmployees.empty())
    {
        cout << RED << "No deleted employees to show.\n"
             << RESET;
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

void addToSalaryQueue()
{
    int id;
    cout << "Enter employee ID to update salary and add to queue: ";
    cin >> id;

    Node *empNode = findEmployeeById(id);
    if (!empNode)
    {
        cout << RED << "Employee not found.\n"
             << RESET;
        return;
    }

    cout << "Current salary: " << empNode->data.salary << endl;
    cout << "Enter new salary: ";
    double newSalary;
    cin >> newSalary;

    empNode->data.salary = newSalary;
    salaryQueue.push(id);

    cout << GREEN << "\n\u2705 Salary updated and employee added to salary queue.\n"
         << RESET;
}

void viewSalaryQueue()
{
    if (salaryQueue.empty())
    {
        cout << RED << "Salary queue is empty.\n"
             << RESET;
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
        }}
}

void inOrder(TreeNode *root)
{
    if (root)
    {
        inOrder(root->left);
        printEmployee(root->data);
        inOrder(root->right);
    }
}

void preOrder(TreeNode *root)
{
    if (root)
    {
        printEmployee(root->data);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(TreeNode *root)
{
    if (root)
    {
        postOrder(root->left);
        postOrder(root->right);
        printEmployee(root->data);
    }
}

void bstInorder()
{
    if (!bstRoot)
    {
        cout << RED << "BST is empty.\n"
             << RESET;
        return;
    }
    printTableHeader();
    inOrder(bstRoot);
}

void bstPreorder()
{
    if (!bstRoot)
    {
        cout << RED << "BST is empty.\n"
             << RESET;
        return;
    }
    printTableHeader();
    preOrder(bstRoot);
}

void bstPostorder()
{
    if (!bstRoot)
    {
        cout << RED << "BST is empty.\n"
             << RESET;
        return;
    }
    printTableHeader();
    postOrder(bstRoot);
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
    cout << GREEN << "\n\u2705 Relationship added.\n"
         << RESET;
}

void viewRelationships()
{
    if (relationships.empty())
    {
        cout << RED << "No relationships found.\n"
             << RESET;
        return;
    }
    for (auto &[emp, friends] : relationships)
    {
        cout<<"----------------------------------------------"<<endl;
        cout<<YELLOW<<"|" << "Employee " << emp << " is connected to: "<<"|";
        for (int f : friends)
            cout << f << " ";
        cout << endl;
        cout<<"----------------------------------------------"<<endl;

    }}

int main()
{
    system("clear");
    cout << MAGENTA << "\t\t\t" << R"(
    _____                 _                         __  __                                                   _     ____            _                 
   | ____|_ __ ___  _ __ | | ___  _   _  ___  ___  |  \/  | __ _ _ __   __ _  __ _  ___ _ __ ___   ___ _ __ | |_  / ___| _   _ ___| |_ ___ _ __ ___  
   |  _| | '_ ` _ \| '_ \| |/ _ \| | | |/ _ \/ _ \ | |\/| |/ _` | '_ \ / _` |/ _` |/ _ \ '_ ` _ \ / _ \ '_ \| __| \___ \| | | / __| __/ _ \ '_ ` _ \ 
   | |___| | | | | | |_) | | (_) | |_| |  __/  __/ | |  | | (_| | | | | (_| | (_| |  __/ | | | | |  __/ | | | |_   ___) | |_| \__ \ ||  __/ | | | | |
   |_____|_| |_| |_| .__/|_|\___/ \__, |\___|\___| |_|  |_|\__,_|_| |_|\__,_|\__, |\___|_| |_| |_|\___|_| |_|\__| |____/ \__, |___/\__\___|_| |_| |_|
                   |_|            |___/                                      |___/                                       |___/                       
)" << RESET
         << endl;

    int choice;
    do
    {
        cout << BLUE << "\n===== Employee Management System ===== 7\n"
             << RESET;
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
            cout <<BLUE<< "Exiting program.\n";
            cout << MAGENTA << "\t\t\t" << R"(
  _____ _                 _                         
 |_   _| |__   __ _ _ __ | | __  _   _  ___  _   _  
   | | | '_ \ / _` | '_ \| |/ / | | | |/ _ \| | | | 
   | | | | | | (_| | | | |   <  | |_| | (_) | |_| | 
   |_| |_| |_|\__,_|_| |_|_|\_\  \__, |\___/ \__,_| 
                                 |___/              
)" << RESET << endl;
            break;
        default:
            cout << RED << "Invalid choice! Try again.\n"
                 << RESET;
        }
    } while (choice != 15);

    while (head)
    {
        Node *temp = head;
        head = head->next;
        delete temp;
    }
    return 0;
}
