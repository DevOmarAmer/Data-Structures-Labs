#include <iostream>
#include <cstring>
using namespace std;

class Employee
{
    int id;
    char name[20];

public:
    Employee()
    {
        id = 0;
        strcpy(name, "Omar Amer");
    }
    Employee(int id, char *n) // add const
    {
        this->id = id;
        strcpy(name, n);
    }

    void setId(int id) { this->id = id; }
    int getId() { return id; }
    void setName(char *n) { strcpy(name, n); }
    char *getName() { return name; }


    void fillEmployee()
    {
        char temp[100];

        cout << "Enter ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Name (max 19 chars): ";
        cin.getline(temp, sizeof(temp));

        strncpy(name, temp, sizeof(name) - 1);
        name[sizeof(name) - 1] = '\0';
    }

    void printEmployee() const
    {
        cout << "ID: " << id << "\n";
        cout << "Name: " << name << "\n";
    }
};

class Node
{
public:
    Employee data;
    Node *prev;
    Node *next;

    Node(const Employee &d)
    {
        data = d;
        prev = next = NULL;
    }
};

class DoubleLinkedList
{
    Node *pHead;
    Node *pTail;

public:
    DoubleLinkedList()
    {
        pHead = pTail = NULL;
    }

    // insert(loc, data) , add (data), search by id(id), search by name(name),  delete(loc), freelist()

    int insert(int loc, Employee eData);
    int addNode(Employee eData);
    Node *searchById(int id);
    Node *searchByName(char name[]);
    int deleteNode(int loc);
    void freeList();
    void displayAll();
};

int DoubleLinkedList::addNode(Employee eData)
{
    int added = 0;               // it is like a flag
    Node *ptr = new Node(eData); // create new node and passing employee data to the paramitarize constractor ... node that shoudn,t create defualt one
    if (ptr != NULL)
    { // ensure that it created successfully
        added = 1;
        if (pHead == NULL) // no node add frist one
        {
            pHead = ptr;
            pTail = ptr;
        }
        else // thare are nodes in linked list and we will and in the last
        {
            pTail->next = ptr;
            ptr->prev = pTail;
            pTail = ptr;
        }
        return added;
    }
    return added;
};

Node *DoubleLinkedList::searchById(int id)
{
    Node *ptr;   // create pointer of Node
    ptr = pHead; // make it ref to heap

    // here we will lopping but we dont have a counter or limit for lopping so we will use #while not #for

    while (ptr != NULL && ptr->data.getId() != id)
    {
        ptr = ptr->next; // move forward a long the list until find node that have data we search about
    }
    return ptr;
};
Node *DoubleLinkedList::searchByName(char name[])
{
    Node *ptr;
    ptr = pHead;

    while (ptr != NULL && strcmp(ptr->data.getName(), name))
    {
        ptr = ptr->next;
    }
    return ptr;
};

/*
   i will create node
   check if created successfully

 i will check if the linked list is empty
  or if there are linked list:
    i will check the if i will insert in the last or in the middle


*/
int DoubleLinkedList::insert(int loc, Employee eData)
{
    int inserted = 0;
    Node *ptr = new Node(eData);

    if (ptr != NULL)
    {
        inserted = 1;

        if (pHead == NULL)
        {
            pHead = pTail = ptr;
        }
        else
        {
            if (loc == 0) // if location = zero i will add in the first
            {
                ptr->next = pHead;
                pHead->prev = ptr;
                pHead = ptr;
            }
            else // here i will chck if shoud add in the middle or in the last
            {
                Node *temp = pHead; // i will create new temp pointer and position it on the frist(heap)
                for (int i = 0; i < loc - 1 && temp; i++)
                {
                    temp = temp->next; // move forward a long the list until find the location
                }

                if (temp == pTail || temp == NULL) // if i in the last node or after it i will add in the last
                {
                    pTail->next = ptr;
                    ptr->prev = pTail;
                    pTail = ptr;
                }
                else // here we want to insert in the middle
                {
                    temp->next->prev = ptr; // 1  =>> the order is imortant
                    ptr->next = temp->next; // 2
                    temp->next = ptr;       // 3
                    ptr->prev = temp;       // 4
                }
            }
        }
    }
    return inserted;
};

void DoubleLinkedList::freeList()
{
    Node *ptr;
    while (pHead != NULL)
    {
        ptr = pHead;
        pHead = pHead->next;
        delete ptr;
    }
    pTail = NULL;
};

void DoubleLinkedList::displayAll()
{
    if (pHead == NULL)
    {
        cout << "\n==== List is empty ====\n";
        return;
    }
    
    Node *ptr = pHead;
    int index = 0;
    cout << "\n==== All Employees ====\n";
    
    while (ptr != NULL)
    {
        cout << "\n[Position " << index << "]\n";
        ptr->data.printEmployee();
        ptr = ptr->next;
        index++;
    }
    cout << "==== End of List ====\n";
};

int DoubleLinkedList::deleteNode(int loc)
{
    int deleted = 0;
    Node *ptr;
    ptr = pHead;
    if (pHead == NULL)
    {
        cout << "This list is already empty\n";
        return 0;
    }
    else
    {
        if (loc == 0) // delete first node
        {
            ptr = pHead;
            if (pHead == pTail) // only one node
            {
                pHead = pTail = NULL;
            }
            else // more than one node
            {
                pHead = pHead->next;
                pHead->prev = NULL;
            }
            delete ptr;
            deleted = 1; 
        }else // delete in the middle or last
        {
            for (int i = 0; i < loc && ptr != NULL; i++)
            {
                ptr = ptr->next;
            }
            if (ptr != NULL){ // exist node to delete
                if (ptr == pTail) 
                /*
                // next node is the last node
                 and this node not the only node and there are many nodes
                if it only on node the code will excute the first if where loc ==0
                */
                {
                    ptr->prev->next = NULL; 
                    pTail = ptr->prev;
                    delete ptr;
                    deleted = 1;
                }else // delete in the middle
                {
                    ptr->prev->next = ptr->next; 
                    ptr->next->prev = ptr->prev;
                    delete ptr;
                    deleted = 1;
                }
            }

        }
        //  if (loc == 0) // delete first node
        // {
        //     ptr = pHead;
        //     pHead = pHead->next;
        //     if (pHead != NULL)
        //         pHead->prev = NULL;
        //     else
        //         pTail = NULL;
        //     delete ptr;
        //     deleted = 1;
        // }
        // else // delete in the middle or last
        // {
        //     for (int i = 0; i < loc - 1 && ptr; i++)
        //     {
        //         ptr = ptr->next;
        //     }
            
        //     if (ptr == NULL || ptr->next == NULL)
        //     {
        //         cout << "Invalid location\n";
        //         deleted = 0;
        //     }
        //     else if (ptr->next == pTail) // next node is the last node, so we delete it
        //     {
        //         Node *nodeToDelete = ptr->next;
        //         ptr->next = nodeToDelete->next;
        //         if (nodeToDelete->next != NULL)
        //             nodeToDelete->next->prev = ptr;
        //         else
        //             pTail = ptr;
        //         delete nodeToDelete;
        //         deleted = 1;
        //     }
        //     else // delete in the middle
        //     {
        //         Node *nodeToDelete = ptr->next;
        //         ptr->next = nodeToDelete->next;
        //         nodeToDelete->next->prev = ptr;
        //         delete nodeToDelete;
        //         deleted = 1;
        //     }
        // }
    }
    return deleted;
};

int main()
{
    DoubleLinkedList list;   
    Employee emp;

    while (true)
    {
        cout << "\nWhat do you want to test?\n"
             << "1- Add Node\n"
             << "2- Search by ID\n"
             << "3- Search by Name\n"
             << "4- Insert Node\n"
             << "5- Delete Node\n"
             << "6- Display All Data\n"
             << "7- Free List\n"
             << "0- Exit\n";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
            emp.fillEmployee();
            list.addNode(emp);
            cout << emp.getName() << " added successfully\n";
            break;

        case 2:
        {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            cin.ignore();

            Node *result = list.searchById(id);
            if (result)
                result->data.printEmployee();
            else
                cout << "ID not found\n";
            break;
        }

        case 3:
        {
            char name[20];
            cout << "Enter Name: ";
            cin.getline(name, sizeof(name));

            Node *result = list.searchByName(name);
            if (result)
                result->data.printEmployee();
            else
                cout << "Name not found\n";
            break;
        }

        case 4:
        {
            int loc;
            emp.fillEmployee();
            cout << "Enter location: ";
            cin >> loc;
            cin.ignore();

            list.insert(loc, emp);
            cout << "Inserted successfully\n";
            break;
        }

        case 5:
        {
            int loc;
            cout << "Enter location to delete: ";
            cin >> loc;
            cin.ignore();

            if (list.deleteNode(loc))
                cout << "Deleted successfully\n";
            else
                cout << "Failed to delete\n";
            break;
        }

        case 6:
            list.displayAll();
            break;

        case 7:
            list.freeList();
            cout << "List cleared\n";
            break;

        case 0:
            return 0;

        default:
            cout << "Invalid choice!\n";
        }
    }
}
