#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <stack>
#include <queue>
using namespace std;

// Color codes
const string RESET = "\033[0m";
const string RED = "\033[31m";
const string BLUE = "\033[34m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string CYAN = "\033[36m";
const string MAGENTA = "\033[35m";

// Center helper function
void printCentered(const string &text, int width = 80)
{
    int pad = (width - text.length()) / 2;
    if (pad > 0)
        cout << string(pad, ' ') << text << endl;
    else
        cout << text << endl;
}

struct Employee
{
    int id;
    string name;
    string gender;
    string email;
    double salary;
    string address;
};

struct Node
{
    Employee data;
    Node *next;
};
Node *head = nullptr;

struct TreeNode
{
    Employee data;
    TreeNode *left;
    TreeNode *right;
};

Employee empArray[100];
int empCount = 0;
stack<Employee> deletedStack;
queue<Employee> salaryQueue;

void addToLinkedList(Employee e)
{
    Node *newNode = new Node{e, nullptr};
    if (!head)
        head = newNode;
    else
    {
        Node *temp = head;
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
    }
}

void updateById(int id)
{
    Node *temp = head;
    while (temp)
    {
        if (temp->data.id == id)
        {
            cout << YELLOW << "Enter new name: " << RESET;
            getline(cin, temp->data.name);
            cout << YELLOW << "Enter new gender: " << RESET;
            getline(cin, temp->data.gender);
            cout << YELLOW << "Enter new email: " << RESET;
            getline(cin, temp->data.email);
            cout << YELLOW << "Enter new salary: " << RESET;
            cin >> temp->data.salary;
            cin.ignore();
            cout << YELLOW << "Enter new address: " << RESET;
            getline(cin, temp->data.address);
            printCentered(GREEN + "Employee updated successfully!" + RESET);
            return;
        }
        temp = temp->next;
    }
    printCentered(RED + "Employee not found." + RESET);
}

void deleteById(int id)
{
    Node *temp = head, *prev = nullptr;
    while (temp && temp->data.id != id)
    {
        prev = temp;
        temp = temp->next;
    }
    if (!temp)
    {
        printCentered(RED + "Employee not found." + RESET);
        return;
    }
    if (!prev)
        head = head->next;
    else
        prev->next = temp->next;

    deletedStack.push(temp->data);
    delete temp;
    printCentered(GREEN + "Employee deleted and pushed to stack." + RESET);
}

TreeNode *insertBST(TreeNode *root, Employee e)
{
    if (!root)
        return new TreeNode{e, nullptr, nullptr};
    if (e.id < root->data.id)
        root->left = insertBST(root->left, e);
    else
        root->right = insertBST(root->right, e);
    return root;
}

Employee *searchBST(TreeNode *root, int id)
{
    if (!root)
        return nullptr;
    if (root->data.id == id)
        return &root->data;
    if (id < root->data.id)
        return searchBST(root->left, id);
    return searchBST(root->right, id);
}

void inOrder(TreeNode *root)
{
    if (root)
    {
        inOrder(root->left);
        cout << CYAN << "ID: " << root->data.id << ", Name: " << root->data.name << RESET << endl;
        inOrder(root->right);
    }
}

void preOrder(TreeNode *root)
{
    if (root)
    {
        cout << CYAN << "ID: " << root->data.id << ", Name: " << root->data.name << RESET << endl;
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
        cout << CYAN << "ID: " << root->data.id << ", Name: " << root->data.name << RESET << endl;
    }
}

TreeNode *addEmployee(TreeNode *bstRoot)
{
    char more;
    do
    {
        if (empCount >= 100)
        {
            printCentered(RED + "Employee array full!" + RESET);
            break;
        }
        Employee e;
        cout << YELLOW << "Enter ID: " << RESET;
        cin >> e.id;
        cin.ignore();
        cout << YELLOW << "Enter Name: " << RESET;
        getline(cin, e.name);
        cout << YELLOW << "Enter Gender: " << RESET;
        getline(cin, e.gender);
        cout << YELLOW << "Enter Email: " << RESET;
        getline(cin, e.email);
        cout << YELLOW << "Enter Salary: " << RESET;
        cin >> e.salary;
        cin.ignore();
        cout << YELLOW << "Enter Address: " << RESET;
        getline(cin, e.address);

        empArray[empCount++] = e;
        addToLinkedList(e);
        bstRoot = insertBST(bstRoot, e);

        printCentered(GREEN + "Employee added successfully." + RESET);
        cout << "Add another? (y/n): ";
        cin >> more;
        cin.ignore();
    } while (more == 'y' || more == 'Y');

    return bstRoot;
}

void printEmployeeTableHeader()
{
    cout << MAGENTA;
    cout << left << setw(6) << "ID" << setw(15) << "Name" << setw(10) << "Gender"
         << setw(25) << "Email" << setw(10) << "Salary" << setw(20) << "Address" << endl;
    cout << string(86, '-') << RESET << endl;
}

void printEmployeeRow(const Employee &e)
{
    cout << left << setw(6) << e.id << setw(15) << e.name << setw(10) << e.gender
         << setw(25) << e.email << setw(10) << fixed << setprecision(2) << e.salary
         << setw(20) << e.address << endl;
}

void viewLinkedList()
{
    if (!head)
    {
        printCentered(RED + "No employees in linked list." + RESET);
        return;
    }
    printCentered(MAGENTA + "Employees in Linked List" + RESET);
    printEmployeeTableHeader();
    Node *temp = head;
    while (temp)
    {
        printEmployeeRow(temp->data);
        temp = temp->next;
    }
}

bool compareByName(Employee a, Employee b)
{
    return a.name < b.name;
}

void sortByName()
{
    sort(empArray, empArray + empCount, compareByName);
    printCentered(GREEN + "Employees sorted by name." + RESET);
}

int main()
{
    TreeNode *bstRoot = nullptr;
    int choice;
    do
    {
        cout << endl;
        printCentered(BLUE + "===== Employee Management System =====" + RESET);
        printCentered("1. Add Employee");
        printCentered("2. Display Employees (Linked List)");
        printCentered("3. Update Employee by ID");
        printCentered("4. Delete Employee by ID");
        printCentered("5. Sort Employees by Name");
        printCentered("6. Search Employee by ID");
        printCentered("7. View Deleted Employees (Stack)");
        printCentered("8. Add to Salary Queue");
        printCentered("9. View Salary Queue");
        printCentered("10. BST In-order Traversal");
        printCentered("11. BST Pre-order Traversal");
        printCentered("12. BST Post-order Traversal");
        printCentered("13. Exit");
        cout << YELLOW << "Enter your choice: " << RESET;
        cin >> choice;
        cin.ignore();
        switch (choice)
        {
        case 1:
            bstRoot = addEmployee(bstRoot);
            break;
        case 2:
            viewLinkedList();
            break;
        case 3:
        {
            int id;
            cout << YELLOW << "Enter ID to update: " << RESET;
            cin >> id;
            cin.ignore();
            updateById(id);
            break;
        }
        case 4:
        {
            int id;
            cout << YELLOW << "Enter ID to delete: " << RESET;
            cin >> id;
            cin.ignore();
            deleteById(id);
            break;
        }
        case 5:
            sortByName();
            break;
        case 6:
        {
            int id;
            cout << YELLOW << "Enter ID to search: " << RESET;
            cin >> id;
            Employee *found = searchBST(bstRoot, id);
            if (found)
                printCentered(GREEN + "Found: " + found->name + ", Email: " + found->email + RESET);
            else
                printCentered(RED + "Employee not found." + RESET);
            break;
        }
        case 7:
        {
            if (deletedStack.empty())
                printCentered(RED + "No deleted employees." + RESET);
            else
            {
                printCentered(MAGENTA + "Deleted Employees (Stack):" + RESET);
                stack<Employee> tempStack = deletedStack;
                printEmployeeTableHeader();
                while (!tempStack.empty())
                {
                    printEmployeeRow(tempStack.top());
                    tempStack.pop();
                }
            }
            break;
        }
        case 8:
        {
            int id;
            cout << YELLOW << "Enter ID to enqueue for salary: " << RESET;
            cin >> id;
            Employee *e = searchBST(bstRoot, id);
            if (e)
            {
                salaryQueue.push(*e);
                printCentered(GREEN + "Employee added to salary queue." + RESET);
            }
            else
                printCentered(RED + "Employee not found." + RESET);
            break;
        }
        case 9:
        {
            if (salaryQueue.empty())
                printCentered(RED + "Salary queue is empty." + RESET);
            else
            {
                printCentered(MAGENTA + "Salary Queue:" + RESET);
                queue<Employee> tempQueue = salaryQueue;
                printEmployeeTableHeader();
                while (!tempQueue.empty())
                {
                    printEmployeeRow(tempQueue.front());
                    tempQueue.pop();
                }
            }
            break;
        }
        case 10:
            printCentered(BLUE + "BST In-order Traversal:" + RESET);
            inOrder(bstRoot);
            break;
        case 11:
            printCentered(BLUE + "BST Pre-order Traversal:" + RESET);
            preOrder(bstRoot);
            break;
        case 12:
            printCentered(BLUE + "BST Post-order Traversal:" + RESET);
            postOrder(bstRoot);
            break;
        case 13:
            printCentered(GREEN + "Goodbye!" + RESET);
            break;
        default:
            printCentered(RED + "Invalid choice." + RESET);
        }
    } while (choice != 13);

    return 0;
}
