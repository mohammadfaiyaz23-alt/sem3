#include <iostream>
#include <string>
using namespace std;

class Job {
public:
    int id;
    int priority;
    string desc;
    Job* next;
    Job* prev;

    Job(int jobId, int jobPriority, string jobDesc) {
        id = jobId;
        priority = jobPriority;
        desc = jobDesc;
        next = nullptr;
        prev = nullptr;
    }
};

class JobQueue {
private:
    Job* front;
    Job* rear;

public:
    JobQueue() {
        front = nullptr;
        rear = nullptr;
    }

    void addJob(int id, int priority, string desc) {
        Job* newJob = new Job(id, priority, desc);

        // If the queue is empty
        if (!front) {
            front = rear = newJob;
            cout << "Job added: ID " << id << "\n";
            return;
        }

        // Insert at the front if it has the highest priority
        if (priority > front->priority) {
            newJob->next = front;
            front->prev = newJob;
            front = newJob;
            cout << "Job added: ID " << id << "\n";
            return;
        }

        // Traverse to find the correct position
        Job* temp = front;
        while (temp->next && temp->next->priority >= priority) {
            temp = temp->next;
        }

        // Insert in the middle or at the rear
        newJob->next = temp->next;
        if (temp->next) {
            temp->next->prev = newJob;
        } else {
            rear = newJob; // Update rear if added at the end
        }
        temp->next = newJob;
        newJob->prev = temp;

        cout << "Job added: ID " << id << "\n";
    }

    void removeFront() {
        if (!front) {
            cout << "No jobs to remove from front.\n";
            return;
        }
        Job* temp = front;
        cout << "Removing Job ID from front: " << front->id << "\n";
        front = front->next;
        if (front) {
            front->prev = nullptr;
        } else {
            rear = nullptr;
        }
        delete temp;
    }

    void display() {
        if (!front) {
            cout << "No jobs in the queue.\n";
            return;
        }
        Job* temp = front;
        cout << "Jobs in the queue:\n";
        while (temp) {
            cout << "Job ID: " << temp->id << ", Priority: " << temp->priority << ", Description: " << temp->desc << "\n";
            temp = temp->next;
        }
    }

    void search(int id) {
        Job* temp = front;
        while (temp) {
            if (temp->id == id) {
                cout << "Job found: ID: " << temp->id << ", Priority: " << temp->priority << ", Description: " << temp->desc << "\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Job with ID " << id << " not found.\n";
    }

    ~JobQueue() {
        while (front) {
            removeFront();
        }
    }
};

void showMenu() {
    cout << "\nPriority Job Scheduling System Menu:\n";
    cout << "1. Add Job\n";
    cout << "2. Remove Job from Front\n";
    cout << "3. Display Jobs\n";
    cout << "4. Search Job by ID\n";
    cout << "5. Exit\n";
}

int main() {
    JobQueue queue;
    int choice, id, priority;
    string desc;

    while (true) {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Job ID, Priority, and Description: ";
                cin >> id >> priority;
                cin.ignore();
                getline(cin, desc);
                queue.addJob(id, priority, desc);
                break;
            case 2:
                queue.removeFront();
                break;
            case 3:
                queue.display();
                break;
            case 4:
                cout << "Enter Job ID to search: ";
                cin >> id;
                queue.search(id);
                break;
            case 5:
                cout << "Exiting the program.\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
    return 0;
}
