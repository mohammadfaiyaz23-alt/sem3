#include<iostream>
using namespace std;

class node {
public:
    string data;
    node* next;
    node* prev;

    node() {
        data = " ";
        next = NULL;
        prev = NULL;
    }
    node(string s) {
        data = s;
        next = NULL;
        prev = NULL;
    }
};

class routes {
    node* head;

public:
    routes() : head(NULL) {}
    
    void add_start(string s);
    void add_end(string s);
    void add_between(string s, string key);
    void remove_start();
    void remove_end();
    void remove_between(string key);
    void display();
};

void routes::add_start(string s) {
    node* nn = new node(s);
    if (head == NULL) {
        head = nn;
        nn->next = nn;
        nn->prev = nn;
    } else {
        nn->next = head;
        nn->prev = head->prev;
        head->prev->next = nn;
        head->prev = nn;
        head = nn;
    }
}

void routes::add_end(string s) {
    node* nn = new node(s);
    if (head == NULL) {
        head = nn;
        nn->next = nn;
        nn->prev = nn;
    } else {
        nn->next = head;
        nn->prev = head->prev;
        head->prev->next = nn;
        head->prev = nn;
    }
}

void routes::add_between(string s, string key) {
    node* nn = new node(s);
    if (head == NULL) {
        head = nn;
        nn->next = nn;
        nn->prev = nn;
    } else {
        node* temp = head;
        do {
            if (temp->data == key) {
                nn->next = temp->next;
                nn->prev = temp;
                temp->next->prev = nn;
                temp->next = nn;
                return;
            }
            temp = temp->next;
        } while (temp != head);
        cout << "Key not found!" << endl;
        delete nn; 
    }
}

void routes::remove_start() {
    if (head == NULL) {
        cout << "List is empty!" << endl;
        return;
    }
    if (head->next == head) {
        delete head;
        head = NULL;
    } else {
        node* temp = head;
        head->prev->next = head->next;
        head->next->prev = head->prev;
        head = head->next;
        delete temp;
    }
}

void routes::remove_end() {
    if (head == NULL) {
        cout << "List is empty!" << endl;
        return;
    }
    if (head->next == head) {
        delete head;
        head = NULL;
    } else {
        node* temp = head->prev;
        temp->prev->next = head;
        head->prev = temp->prev;
        delete temp;
    }
}

void routes::remove_between(string key) {
    if (head == NULL) {
        cout << "List is empty!" << endl;
        return;
    }
    node* temp = head;
    do {
        if (temp->data == key) {
            if (temp == head) {
                remove_start();
            } else if (temp->next == head) {
                remove_end();
            } else {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
                delete temp;
            }
            return;
        }
        temp = temp->next;
    } while (temp != head);
    cout << "Key not found!" << endl;
}

void routes::display() {
    if (head == NULL) {
        cout << "List is empty!" << endl;
        return;
    }
    node* temp = head;
    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);
    cout << endl;
}

int main() {
    routes r;
    int choice;
    string data, key;

    do {
        cout << "\nMenu:\n";
        cout << "1. Add Route at Start\n";
        cout << "2. Add Route at End\n";
        cout << "3. Add Route Between\n";
        cout << "4. Remove Route from Start\n";
        cout << "5. Remove Route from End\n";
        cout << "6. Remove Route by Key\n";
        cout << "7. Display Routes\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter route to add at start: ";
                cin >> data;
                r.add_start(data);
                break;
            case 2:
                cout << "Enter route to add at end: ";
                cin >> data;
                r.add_end(data);
                break;
            case 3:
                cout << "Enter route to add: ";
                cin >> data;
                cout << "Enter key after which to add: ";
                cin >> key;
                r.add_between(data, key);
                break;
            case 4:
                r.remove_start();
                break;
            case 5:
                r.remove_end();
                break;
            case 6:
                cout << "Enter key to remove: ";
                cin >> key;
                r.remove_between(key);
                break;
            case 7:
                cout << "Current Routes: ";
                r.display();
                break;
            case 8:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 8);

    return 0;
}