#include <iostream>
#include <vector>
using namespace std;

class q {
public:
    string job;
    int pr;
};

void AddJobRear(string val, int pr, int &front, int &rear, vector<q> &arr) {
    q newJob;
    newJob.job = val;
    newJob.pr = pr;

    if (front == -1) {
        // If queue is empty
        cout << "Adding first job to the queue\n";
        front = rear = 0;
        arr[rear] = newJob;
    } else {
        rear++;
        if (rear < arr.size()) {
            arr[rear] = newJob;
        } else {
            cout << "Queue is full, cannot add job at rear\n";
        }
    }
}

void AddJobFront(string val, int pr, int &front, int &rear, vector<q> &arr) {
    q newJob;
    newJob.job = val;
    newJob.pr = pr;

    if (front == -1) {
        // If queue is empty
        cout << "Adding first job to the queue\n";
        front = rear = 0;
        arr[front] = newJob;
    } else {
        front--;
        if (front >= 0) {
            arr[front] = newJob;
        } else {
            cout << "Queue is full at the front, cannot add job\n";
            front++;
        }
    }
}

q RemoveEndJob(int &front, int &rear, vector<q> &arr) {
    if (rear >= front) {
        q temp = arr[rear];
        rear--;
        return temp;
    } else {
        cout << "No job to remove at rear\n";
        return q();
    }
}

q RemoveFrontJob(int &front, int &rear, vector<q> &arr) {
    if (front <= rear) {
        q temp = arr[front];
        front++;
        return temp;
    } else {
        cout << "No job to remove at front\n";
        return q();
    }
}

bool SearchJob(string val, int front, int rear, vector<q> &arr) {
    for (int i = front; i <= rear; i++) {
        if (arr[i].job == val) {
            return true;
        }
    }
    return false;
}

void display(int front, int rear, vector<q> &arr) {
    if (front == -1) {
        cout << "Queue is empty\n";
    } else {
        for (int i = front; i <= rear; i++) {
            cout << "Job: " << arr[i].job << ", Priority: " << arr[i].pr << endl;
        }
    }
}

int main() {
    vector<q> arr(5); // Size of 5

    int front = -1;
    int rear = -1;

    AddJobRear("Job1", 3, front, rear, arr);
    AddJobRear("Job2", 2, front, rear, arr);
    AddJobFront("Job3", 1, front, rear, arr);

    display(front, rear, arr);

    return 0;
}
