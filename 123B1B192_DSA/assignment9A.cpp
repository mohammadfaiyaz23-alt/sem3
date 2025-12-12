#include <iostream>
#include <string>
using namespace std;

#define MAX_SIZE 100

class CustomQueue {
private:
    string waitlist[MAX_SIZE];
    int front;
    int rear;
    int size;

public:
    CustomQueue() {
        front = 0;
        rear = -1;
        size = 0;
    }

    void addParty(const string& partyName) {
        if (size == MAX_SIZE) {
            cout << "Waitlist is full. Cannot add more parties.\n";
            return;
        }
        rear = rear + 1;
        waitlist[rear] = partyName;
        size++;
        cout << partyName << " has been added to the waitlist.\n";
    }

    void seatParty() {
        if (size == 0) {
            cout << "No parties in the waitlist to seat.\n";
            return;
        }
        cout << waitlist[front] << " has been seated.\n";
        front = front + 1;
        size--;
    }

    void displayWaitlist() {
        if (size == 0) {
            cout << "The waitlist is currently empty.\n";
            return;
        }

        cout << "Current waitlist:\n";
        for (int i = 0; i < size; i++) {
            int index = (front + i);
            cout << i + 1 << ". " << waitlist[index] << "\n";
        }
    }
};

int main() {
    CustomQueue waitlistSystem;
    int choice;
    string partyName;

    do {
        cout << "\n--- Waitlist Menu ---\n";
        cout << "1. Add a Party\n";
        cout << "2. Seat a Party\n";
        cout << "3. Display Waitlist\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter the party name: ";
                cin.ignore(); 
                getline(cin, partyName);
                waitlistSystem.addParty(partyName);
                break;
            case 2:
                waitlistSystem.seatParty();
                break;
            case 3:
                waitlistSystem.displayWaitlist();
                break;
            case 4:
                cout << "Exiting the program.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}
