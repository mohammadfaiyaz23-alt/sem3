/*                  PRN : 123B1B192
                    Name : Mohammad Faiyaz
                    Division : C
                    Batch : C3
*/

#include <iostream>
#include <string>
using namespace std;

class node {
public:
    string data;
    node *next;
    node() {
        data = " ";
        next = NULL;
    }
    node(string d) {
        data = d;
        next = NULL;
    }
};

class link_list {
    node *head;

public:
    link_list() {
        head = NULL;
    }
    void insert_start();
    void insert_end();
    void insert_between();
    void display();
    void delete_start();
    void delete_end();
    void delete_between();
};

void link_list::insert_start() {
    string d;
    cout << "Enter the song name you want to insert at start: ";
    cin >> d;
    node *nn = new node(d);
    if (head == NULL) {
        cout << "Linked list is empty! Adding the first element.\n";
        head = nn;
        return;
    } else {
        nn->next = head;
        head = nn;
    }
}

void link_list::insert_end() {
    string d;
    cout << "Enter the song you want to insert at end: ";
    cin >> d;
    node *nn = new node(d);
    if (head == NULL) {
        cout << "Linked list is empty! Adding the first element as head.\n";
        head = nn;
        return;
    } else {
        node *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = nn;
    }
}

void link_list::insert_between() {
    string key, d;
    cout << "Enter the name of the song after which you want to insert: ";
    cin >> key;
    cout << "Enter the song you want to insert: ";
    cin >> d;
    node *nn = new node(d);
    if (head == NULL) {
        cout << "The linked list is empty. Adding the first element.\n";
        head = nn;
        return;
    } else {
        node *temp = head;
        while (temp != NULL) {
            if (temp->data == key) {
                nn->next = temp->next;
                temp->next = nn;
                return;
            }
            temp = temp->next;
        }
        cout << "Key not found!\n";
    }
}

void link_list::display() {
    if (head == NULL) {
        cout << "The list is empty.\n";
        return;
    }
    node *temp = head;
    while (temp != NULL) {
        cout << temp->data << "  ";
        temp = temp->next;
    }
    cout << endl;
}

void link_list::delete_start() {
    if (head == NULL) {
        cout << "Nothing to delete, list is empty.\n";
    } else {
        node *temp = head;
        head = head->next;
        delete temp;
    }
}

void link_list::delete_end() {
    if (head == NULL) {
        cout << "Playlist is empty.\n";
    } else if (head->next == NULL) {
        delete head;
        head = NULL;
    } else {
        node *temp1 = head;
        node *temp2 = NULL;
        while (temp1->next != NULL) {
            temp2 = temp1;
            temp1 = temp1->next;
        }
        delete temp1;
        temp2->next = NULL;
    }
}

void link_list::delete_between() {
    string key;
    cout << "Enter the song you want to delete from the playlist: ";
    cin >> key;
    if (head == NULL) {
        cout << "The playlist is empty.\n";
    } else if (head->data == key) {
        delete_start();
    } else {
        node *temp1 = head;
        node *temp2 = NULL;
        while (temp1 != NULL && temp1->data != key) {
            temp2 = temp1;
            temp1 = temp1->next;
        }
        if (temp1 == NULL) {
            cout << "Song not found!\n";
        } else {
            temp2->next = temp1->next;
            delete temp1;
        }
    }
}

int main() {
    link_list list;
    int c;
    do {
        cout << "\n1. Add song\n2. Delete the song\n3. Display\n4. Exit\n";
        cout << "Enter your choice: ";
        cin >> c;
        switch (c) {
            case 1: {
                int x;
                do {
                    cout << "1. Insert At Start\n";
                    cout << "2. Insert at End\n";
                    cout << "3. Insert In-between\n";
                    cout << "4. Exit\n";
                    cout << "Enter your choice: ";
                    cin >> x;
                    switch (x) {
                        case 1:
                            list.insert_start();
                            list.display();
                            break;
                        case 2:
                            list.insert_end();
                            list.display();
                            break;
                        case 3:
                            list.insert_between();
                            list.display();
                            break;
                        case 4:
                            cout << "Exiting insertion menu.\n";
                            break;
                        default:
                            cout << "Invalid option.\n";
                            break;
                    }
                } while (x != 4);
                break;
            }
            case 2: {
                int y;
                do {
                    cout << "1. Delete At Start\n";
                    cout << "2. Delete at End\n";
                    cout << "3. Delete In-between\n";
                    cout << "4. Exit\n";
                    cout << "Enter your choice: ";
                    cin >> y;
                    switch (y) {
                        case 1:
                            list.delete_start();
                            list.display();
                            break;
                        case 2:
                            list.delete_end();
                            list.display();
                            break;
                        case 3:
                            list.delete_between();
                            list.display();
                            break;
                        case 4:
                            cout << "Exiting deletion menu.\n";
                            break;
                        default:
                            cout << "Invalid option.\n";
                            break;
                    }
                } while (y != 4);
                break;
            }
            case 3:
                list.display();
                break;
            case 4:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (c != 4);

    return 0;
}
