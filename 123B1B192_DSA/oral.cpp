#include <iostream>
using namespace std;

class node {
public:
    string data;
    node* next;
    node() {
        data = " ";
        next = NULL;
    }
    node(string d) {
        data = d;
        next = NULL;
    }
};

class map {
    node* top = NULL;

public:
    void push(string d);
    void pop();
    void peak();
    void check();
    void show();
};

void map ::push(string d) {

    node* nn = new node(d);
    nn->next = top;
    top = nn;
    cout << "Page added: " << d << endl;
}

void map ::pop() {
    if (top == NULL) {
        cout << "Browsing History is empty\n";
    } else {
        node* temp = top;
        top = top->next;
        cout << "Navigated back from: " << temp->data << endl;
        delete temp; 
    }
}

void map ::show() {
    if (top == NULL) {
        cout << "Browsing History is empty\n";
        return;
    }
    node* temp = top;
    while (temp != NULL) {
        cout << temp->data << endl;
        temp = temp->next;
    }
}

void map ::peak() {
    if (top == NULL) {
        cout << "Current page not found 404\n";
    } else {
        cout << "Current page: " << top->data << endl;
    }
}

void map ::check() {
    if (top == NULL) {
        cout << "Browsing History is empty\n";
    } else {
        cout << "Browsing History is not empty\n";
    }
}

int main() {
    map s;
    int choice;

    do {
        cout << "1. Add visited page\n";
        cout << "2. Navigate back\n";
        cout << "3. View current page\n";
        cout << "4. Check if history is empty\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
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
