#include <iostream>
using namespace std;

class node
{
public:
    string data;
    node *next;
    node()
    {
        data = " ";
        next = NULL;
    }
    node(string d)
    {
        data = d;
        next = NULL;
    }
};

class stack1
{
    node *head = NULL;

public:
    void push(string d);
    void pop();
    void peak();
    void check();
    void show();
};

void stack1 ::push(string d)
{
    node *nn = new node(d);
    nn->next = head;
    head = nn;
    cout << "Page added: " << d << endl;
}

void stack1 ::pop()
{
    if (head == NULL)
    {
        cout << "Browsing History is empty\n";
    }
    else
    {
        node *temp = head;
        head = head->next;
        cout << "Navigated back from: " << temp->data << endl;
        delete temp;
    }
}

void stack1 ::show()
{
    if (head == NULL)
    {
        cout << "Browsing History is empty\n";
        return;
    }
    node *temp = head;
    while (temp != NULL)
    {
        cout << temp->data << endl;
        temp = temp->next;
    }
}

void stack1 ::peak()
{
    if (head == NULL)
    {
        cout << "View current page not found 400\n";
    }
    else
    {
        cout << "Current page: " << head->data << endl;
    }
}

void stack1 ::check()
{
    if (head == NULL)
    {
        cout << "Browsing History is empty\n";
    }
    else
    {
        cout << "Browsing History is not empty\n";
    }
}

int main()
{
    stack1
        s;
    int choice;

    do
    {
        cout << "1. Add visited page\n";
        cout << "2. Navigate back\n";
        cout << "3. View current page\n";
        cout << "4. Check if history is empty\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            string url;
            cout << "Enter URL: ";
            cin >> url;
            s.push(url);
            break;
        }
        case 2:
            s.pop();
            break;
        case 3:
            s.peak();
            break;
        case 4:
            s.check();
            break;
        case 5:
            cout << "Exiting the menu...\n";
            break;
        default:
            cout << "Option Not Matched!!!\n";
        }
    } while (choice != 5);

    return 0;
}