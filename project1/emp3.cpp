#include <iostream>
#include <string>
#include <algorithm>
#include <stack>
#include <queue>
#include <map>
#include <vector>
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
map<int, vector<int>> employeeGraph;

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
            cout << "Enter new name: ";
            getline(cin, temp->data.name);
            cout << "Enter new gender: ";
            getline(cin, temp->data.gender);
            cout << "Enter new email: ";
            getline(cin, temp->data.email);
            cout << "Enter new salary: ";
            cin >> temp->data.salary;
            cin.ignore();
            cout << "Enter new address: ";
            getline(cin, temp->data.address);
            cout << GREEN << "Employee updated.\n"
                 << RESET;
            return;
        }
        temp = temp->next;
    }
    cout << RED << "Employee not found.\n"
         << RESET;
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
        cout << RED << "Employee not found.\n"
             << RESET;
        return;
    }
    if (!prev)
        head = head->next;
    else
        prev->next = temp->next;

    deletedStack.push(temp->data);
    delete temp;
    cout << GREEN << "Employee deleted and pushed to stack.\n"
         << RESET;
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
        cout << YELLOW << "ID: " << root->data.id << ", Name: " << root->data.name << RESET << endl;
        inOrder(root->right);
    }
}

void preOrder(TreeNode *root)
{
    if (root)
    {
        cout << YELLOW << "ID: " << root->data.id << ", Name: " << root->data.name << RESET << endl;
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
        cout << YELLOW << "ID: " << root->data.id << ", Name: " << root->data.name << RESET << endl;
    }
}

void addRelationship(int id1, int id2)
{
    employeeGraph[id1].push_back(id2);
    employeeGraph[id2].push_back(id1);
    cout << GREEN << "Relationship added between " << id1 << " and " << id2 << ".\n"
         << RESET;
}

void viewRelationships(int id)
{
    if (employeeGraph.find(id) == employeeGraph.end())
    {
        cout << RED << "No relationships found for employee " << id << ".\n"
             << RESET;
        return;
    }
    cout << CYAN << "Employee " << id << " is connected to:\n"
         << RESET;
    for (int neighbor : employeeGraph[id])
    {
        cout << " - Employee ID: " << neighbor << endl;
    }
}

TreeNode *addEmployee(TreeNode *bstRoot)
{
    char more;
    do
    {
        if (empCount >= 100)
        {
            cout << RED << "Employee array full!\n"
                 << RESET;
            break;
        }
        Employee e;
        cout << "Enter ID: ";
        cin >> e.id;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, e.name);
        cout << "Enter Gender: ";
        getline(cin, e.gender);
        cout << "Enter Email: ";
        getline(cin, e.email);
        cout << "Enter Salary: ";
        cin >> e.salary;
        cin.ignore();
        cout << "Enter Address: ";
        getline(cin, e.address);
        empArray[empCount++] = e;
        addToLinkedList(e);
        bstRoot = insertBST(bstRoot, e);

        cout << GREEN << "Employee added successfully.\n"
             << RESET;
        cout << "Add another? (y/n): ";
        cin >> more;
        cin.ignore();
    } while (more == 'y' || more == 'Y');

    return bstRoot;
}

void viewLinkedList()
{
    if (!head)
    {
        cout << RED << "No employees in linked list.\n"
             << RESET;
        return;
    }
    Node *temp = head;
    cout << YELLOW << "Employees in Linked List:\n"
         << RESET;
    while (temp)
    {
        cout << CYAN << "-----------------------------\n";
        cout << "ID: " << temp->data.id << "\n";
        cout << "Name: " << temp->data.name << "\n";
        cout << "Gender: " << temp->data.gender << "\n";
        cout << "Email: " << temp->data.email << "\n";
        cout << "Salary: " << temp->data.salary << "\n";
        cout << "Address: " << temp->data.address << "\n"
             << RESET;
        temp = temp->next;
    }
    cout << CYAN << "-----------------------------\n"
         << RESET;
}

bool compareByName(Employee a, Employee b)
{
    return a.name < b.name;
}

void sortByName()
{
    sort(empArray, empArray + empCount, compareByName);
    cout << GREEN << "Employees sorted by name.\n"
         << RESET;
}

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
 
               
)";
    TreeNode *bstRoot = nullptr;
    int choice;
    do
    {
        cout << CYAN << "\n===== Employee Management System =====\n"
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
        cout<<"=================================================="<<endl;
        cout << "Enter your choice: ";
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
            cout << "Enter ID to update: ";
            cin >> id;
            cin.ignore();
            updateById(id);
            break;
        }
        case 4:
        {
            int id;
            cout << "Enter ID to delete: ";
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
            cout << "Enter ID to search: ";
            cin >> id;
            Employee *found = searchBST(bstRoot, id);
            if (found)
                cout << GREEN << "Found: " << found->name << ", Email: " << found->email << RESET << endl;
            else
                cout << RED << "Employee not found.\n"
                     << RESET;
            break;
        }
        case 7:
        {
            if (deletedStack.empty())
                cout << RED << "No deleted employees.\n"
                     << RESET;
            else
            {
                cout << YELLOW << "Deleted Employees (Stack):\n"
                     << RESET;
                stack<Employee> tempStack = deletedStack;
                while (!tempStack.empty())
                {
                    Employee e = tempStack.top();
                    tempStack.pop();
                    cout << "ID: " << e.id << ", Name: " << e.name << endl;
                }
            }
            break;
        }
        case 8:
        {
            int id;
            cout << "Enter ID to enqueue for salary: ";
            cin >> id;
            Employee *e = searchBST(bstRoot, id);
            if (e)
            {
                salaryQueue.push(*e);
                cout << GREEN << "Employee added to salary queue.\n"
                     << RESET;
            }
            else
                cout << RED << "Employee not found.\n"
                     << RESET;
            break;
        }
        case 9:
        {
            if (salaryQueue.empty())
                cout << RED << "Salary queue is empty.\n"
                     << RESET;
            else
            {
                queue<Employee> tempQueue = salaryQueue;
                cout << YELLOW << "Salary Queue:\n"
                     << RESET;
                while (!tempQueue.empty())
                {
                    Employee e = tempQueue.front();
                    tempQueue.pop();
                    cout << "ID: " << e.id << ", Name: " << e.name << endl;
                }
            }
            break;
        }
        case 10:
            cout << CYAN << "BST In-order Traversal:\n"
                 << RESET;
            inOrder(bstRoot);
            break;
        case 11:
            cout << CYAN << "BST Pre-order Traversal:\n"
                 << RESET;
            preOrder(bstRoot);
            break;
        case 12:
            cout << CYAN << "BST Post-order Traversal:\n"
                 << RESET;
            postOrder(bstRoot);
            break;
        case 13:
        {
            int id1, id2;
            cout << "Enter first employee ID: ";
            cin >> id1;
            cout << "Enter second employee ID: ";
            cin >> id2;
            addRelationship(id1, id2);
            break;
        }
        case 14:
        {
            int id;
            cout << "Enter employee ID to view relationships: ";
            cin >> id;
            viewRelationships(id);
            break;
        }
        case 15:
            // cout << MAGENTA << "Goodbye!\n"
            //      << RESET;
            cout << MAGENTA << "\t\t\t" << R"(
  _____ _                 _                         
 |_   _| |__   __ _ _ __ | | __  _   _  ___  _   _  
   | | | '_ \ / _` | '_ \| |/ / | | | |/ _ \| | | | 
   | | | | | | (_| | | | |   <  | |_| | (_) | |_| | 
   |_| |_| |_|\__,_|_| |_|_|\_\  \__, |\___/ \__,_| 
                                 |___/              
)" << endl;
            break;
        default:
            cout << RED << "Invalid choice.\n"
                 << RESET;
        }
    } while (choice != 15);

    return 0;
}
