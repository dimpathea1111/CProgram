#include <iostream>
#include <string>
#include <algorithm>
#include <stack>
#include <queue>
#include <map>
#include <vector>
using namespace std;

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
map<int, vector<int>> employeeGraph; // Graph: employee connections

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
            cout << "Employee updated.\n";
            return;
        }
        temp = temp->next;
    }
    cout << "Employee not found.\n";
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
        cout << "Employee not found.\n";
        return;
    }
    if (!prev)
        head = head->next;
    else
        prev->next = temp->next;

    deletedStack.push(temp->data);
    delete temp;
    cout << "Employee deleted and pushed to stack.\n";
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
        cout << "ID: " << root->data.id << ", Name: " << root->data.name << endl;
        inOrder(root->right);
    }
}

void preOrder(TreeNode *root)
{
    if (root)
    {
        cout << "ID: " << root->data.id << ", Name: " << root->data.name << endl;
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
        cout << "ID: " << root->data.id << ", Name: " << root->data.name << endl;
    }
}

void addRelationship(int id1, int id2)
{
    employeeGraph[id1].push_back(id2);
    employeeGraph[id2].push_back(id1);
    cout << "Relationship added between " << id1 << " and " << id2 << ".\n";
}

void viewRelationships(int id)
{
    if (employeeGraph.find(id) == employeeGraph.end())
    {
        cout << "No relationships found for employee " << id << ".\n";
        return;
    }
    cout << "Employee " << id << " is connected to:\n";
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
            cout << "Employee array full!\n";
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

        cout << "Employee added successfully.\n";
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
        cout << "No employees in linked list.\n";
        return;
    }
    Node *temp = head;
    cout << "Employees in Linked List:\n";
    while (temp)
    {
        cout << "-----------------------------\n";
        cout << "ID: " << temp->data.id << "\n";
        cout << "Name: " << temp->data.name << "\n";
        cout << "Gender: " << temp->data.gender << "\n";
        cout << "Email: " << temp->data.email << "\n";
        cout << "Salary: " << temp->data.salary << "\n";
        cout << "Address: " << temp->data.address << "\n";
        temp = temp->next;
    }
    cout << "-----------------------------\n";
}

bool compareByName(Employee a, Employee b)
{
    return a.name < b.name;
}

void sortByName()
{
    sort(empArray, empArray + empCount, compareByName);
    cout << "Employees sorted by name.\n";
}

int main()
{
    TreeNode *bstRoot = nullptr;
    int choice;
    do
    {
        cout << "\n===== Employee Management System =====\n";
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
                cout << "Found: " << found->name << ", Email: " << found->email << endl;
            else
                cout << "Employee not found.\n";
            break;
        }
        case 7:
        {
            if (deletedStack.empty())
                cout << "No deleted employees.\n";
            else
            {
                cout << "Deleted Employees (Stack):\n";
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
                cout << "Employee added to salary queue.\n";
            }
            else
                cout << "Employee not found.\n";
            break;
        }
        case 9:
        {
            if (salaryQueue.empty())
                cout << "Salary queue is empty.\n";
            else
            {
                queue<Employee> tempQueue = salaryQueue;
                cout << "Salary Queue:\n";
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
            cout << "BST In-order Traversal:\n";
            inOrder(bstRoot);
            break;
        case 11:
            cout << "BST Pre-order Traversal:\n";
            preOrder(bstRoot);
            break;
        case 12:
            cout << "BST Post-order Traversal:\n";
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
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 15);

    return 0;
}