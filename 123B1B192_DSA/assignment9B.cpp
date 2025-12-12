#include <iostream>
using namespace std;

class Customer {
public:
    string name;
    Customer* next;

    Customer(string iname) {
        name = iname;
        next = NULL;
    }
};

class CheckoutQueue {
    Customer** queue;  
    int front;
    int rear;
    int maxSize;
    int currentSize;

public:
    CheckoutQueue(int size) {
        maxSize = size;
        queue = new Customer*[maxSize];
        front = -1;
        rear = -1;
        currentSize = 0;
    }

    bool isFull() {
        return currentSize == maxSize;
    }

    bool isEmpty() {
        return currentSize == 0;
    }

    void addCustomer(string cname) {
        if (isFull()) {
            cout << "Checkout queue is full.\n";
            return;
        }

        Customer* newCustomer = new Customer(cname);
        if (isEmpty()) {
            front = 0;
            rear = 0;
            queue[rear] = newCustomer;
        } else {
            rear = (rear + 1) % maxSize;
            queue[rear] = newCustomer;
        }
        currentSize++;
        cout << "Customer " << cname << " added to the checkout queue.\n";
    }

    void processCheckout() {
        if (isEmpty()) {
            cout << "No customer in the queue.\n";
            return;
        }

        cout << "Customer " << queue[front]->name << " has checked out.\n";
        delete queue[front];
        front = (front + 1) % maxSize;
        currentSize--;

        if (currentSize == 0) {
            front = -1;
            rear = -1;
        }
    }

    void viewQueue() {
        if (isEmpty()) {
            cout << "No customer in the queue.\n";
            return;
        }

        cout << "Customers in queue:\n";
        for (int i = 0; i < currentSize; i++) {
            int index = (front + i) % maxSize;
            cout << queue[index]->name << endl;
        }
    }

    void closeCheckout() {
        cout << "Closing the checkout.\n";
        while (!isEmpty()) {
            processCheckout();
        }
    }

    ~CheckoutQueue() {
        while (!isEmpty()) {
            processCheckout();
        }
        delete[] queue;
    }
};

int main() {
    int size, choice;
    string cname;

    cout << "Enter maximum queue size: ";
    cin >> size;

    CheckoutQueue cq(size);

    do {
        cout << "\n--- Menu ---\n";
        cout << "1. Add Customer to Queue\n";
        cout << "2. Process Checkout\n";
        cout << "3. View Queue\n";
        cout << "4. Close Checkout\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter customer name: ";
                cin >> cname;
                cq.addCustomer(cname);
                break;
            case 2:
                cq.processCheckout();
                break;
            case 3:
                cq.viewQueue();
                break;
            case 4:
                cq.closeCheckout();
                break;
            case 5:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}
