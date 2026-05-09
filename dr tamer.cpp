#include <iostream>
#include<algorithm>
using namespace std;

const int MAX = 100;
const int NUM_APARTMENTS = 20;

// ================== STRUCTS ==================

struct Student {
    string name, id, preferredType;
    bool specialCase;
    bool paid = false;
    int apartmentNumber = -1;
    int roomNumber = -1;
};

struct Room {
    string type;
    int capacity;
    int occupied;
};

struct Apartment {
    Room rooms[4];
};

struct Feedback {
    string id;
    int rating;
    string message;
};

// ================== LINKED LIST NODES ==================

struct StudentNode {
    Student data;
    StudentNode* next;
};

struct FeedbackNode {
    Feedback data;
    FeedbackNode* next;
};

// ================== NOTIFICATION ==================

void notify(string msg) {
    cout << "[Notification] " << msg << endl;
}

// ================== QUEUE ==================

class Queue {
private:
    Student arr[MAX];
    int front, rear;
public:
    Queue() { front = rear = -1; }

    bool isEmpty() { return (front == -1 || front > rear); }

    void enqueue(Student s) {
        if (rear == MAX - 1) {
            notify("Queue Full!");
            return;
        }
        if (front == -1) front = 0;
        arr[++rear] = s;
    }

    Student dequeue() {
        Student s;
        if (isEmpty()) return s;
        s = arr[front++];
        if (front > rear) front = rear = -1;
        return s;
    }

    bool exists(string id) {
        for (int i = front; i <= rear; i++)
            if (arr[i].id == id)
                return true;
        return false;
    }

    void display() {
        for (int i = front; i <= rear; i++)
            cout << arr[i].name << " | ID: " << arr[i].id << endl;
    }
};

// ================== GLOBAL ==================

Apartment apartments[NUM_APARTMENTS];
Queue normalQueue, priorityQueue;

StudentNode* assignedHead = NULL;
FeedbackNode* feedbackHead = NULL;

int totalRequests = 0;

// ================== INIT ==================

void initializeApartments() {
    for (int i = 0; i < NUM_APARTMENTS; i++) {
        for (int j = 0; j < 4; j++) {
            if (j < 2) {
                apartments[i].rooms[j].type = "Single";
                apartments[i].rooms[j].capacity = 1;
            } else {
                apartments[i].rooms[j].type = "Double";
                apartments[i].rooms[j].capacity = 2;
            }
            apartments[i].rooms[j].occupied = 0;
        }
    }
}

// ================== LINKED LIST HELPERS ==================

void addAssigned(Student s) {
    StudentNode* newNode = new StudentNode{s, NULL};

    if (!assignedHead) {
        assignedHead = newNode;
        return;
    }

    StudentNode* temp = assignedHead;
    while (temp->next)
        temp = temp->next;

    temp->next = newNode;
}

StudentNode* findStudent(string id) {
    StudentNode* temp = assignedHead;

    while (temp) {
        if (temp->data.id == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

bool isAssigned(string id) {
    return findStudent(id) != NULL;
}

// ================== SEARCH ==================

void searchHousing() {
    cout << "\nAvailable Rooms:\n";
    for (int i = 0; i < NUM_APARTMENTS; i++) {
        for (int j = 0; j < 4; j++) {
            if (apartments[i].rooms[j].occupied < apartments[i].rooms[j].capacity) {
                cout << "Apartment " << i + 1
                     << " Room " << j + 1
                     << " Type: " << apartments[i].rooms[j].type << endl;
            }
        }
    }
    notify("Search Completed");
}

// ================== ASSIGN ==================

bool assignRoom(Student &s) {
    if (!s.paid) {
        notify("Payment Required Before Assignment");
        return false;
    }

    for (int i = 0; i < NUM_APARTMENTS; i++) {
        for (int j = 0; j < 4; j++) {

            if (apartments[i].rooms[j].type == s.preferredType &&
                apartments[i].rooms[j].occupied < apartments[i].rooms[j].capacity) {

                apartments[i].rooms[j].occupied++;
                s.apartmentNumber = i;
                s.roomNumber = j;

                addAssigned(s);

                notify("Room Assigned Successfully");
                return true;
            }
        }
    }

    notify("No Available Room");
    return false;
}

// ================== RELEASE ==================

void releaseRoom(string id) {
    StudentNode* temp = assignedHead;
    StudentNode* prev = NULL;

    while (temp) {
        if (temp->data.id == id) {

            int a = temp->data.apartmentNumber;
            int r = temp->data.roomNumber;

            apartments[a].rooms[r].occupied--;

            if (!prev)
                assignedHead = temp->next;
            else
                prev->next = temp->next;

            delete temp;

            notify("Room Released");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    notify("No Room Found");
}

// ================== PAYMENT ==================

void payFees(string id) {
    StudentNode* s = findStudent(id);

    if (s) {
        s->data.paid = true;
        notify("Payment Completed");
    } else {
        notify("Student not assigned yet");
    }
}

// ================== SWAP (LINKED LIST) ==================

void swapRooms(string id1, string id2) {

    StudentNode* s1 = findStudent(id1);
    StudentNode* s2 = findStudent(id2);

    if (!s1 || !s2) {
        notify("Swap Failed: Student not found");
        return;
    }

    int a1 = s1->data.apartmentNumber;
    int r1 = s1->data.roomNumber;

    int a2 = s2->data.apartmentNumber;
    int r2 = s2->data.roomNumber;

    if (apartments[a1].rooms[r1].type != apartments[a2].rooms[r2].type) {
        notify("Swap Failed: Different room types");
        return;
    }

    swap(s1->data.apartmentNumber, s2->data.apartmentNumber);
    swap(s1->data.roomNumber, s2->data.roomNumber);

    notify("Rooms Swapped Successfully");
}

// ================== FEEDBACK (LINKED LIST) ==================

void addFeedback() {
    Feedback f;
    cin >> f.id >> f.rating;
    cin.ignore();

    FeedbackNode* newNode = new FeedbackNode;
    newNode->data = f;
    newNode->next = NULL;

    if (!feedbackHead)
        feedbackHead = newNode;
    else {
        FeedbackNode* temp = feedbackHead;
        while (temp->next)
            temp = temp->next;

        temp->next = newNode;
    }

    notify("Feedback Added");
}

// ================== STATISTICS ==================

int countAssigned() {
    int count = 0;
    StudentNode* temp = assignedHead;

    while (temp) {
        count++;
        temp = temp->next;
    }
    return count;
}

void showStats() {
    int occupied = 0;
    int total = NUM_APARTMENTS * 4;

    for (int i = 0; i < NUM_APARTMENTS; i++)
        for (int j = 0; j < 4; j++)
            occupied += apartments[i].rooms[j].occupied;

    cout << "\n=== SYSTEM STATS ===\n";
    cout << "Total Requests: " << totalRequests << endl;
    cout << "Assigned Students: " << countAssigned() << endl;
    cout << "Occupied Slots: " << occupied << endl;
    cout << "Occupancy Rate: " << (occupied * 100.0 / total) << "%\n";

    notify("Statistics Displayed");
}

// ================== ADMIN ==================

void processRequest() {

    Student s;

    if (!priorityQueue.isEmpty())
        s = priorityQueue.dequeue();
    else if (!normalQueue.isEmpty())
        s = normalQueue.dequeue();
    else {
        notify("No Requests");
        return;
    }

    if (!assignRoom(s)) {
        if (s.specialCase)
            priorityQueue.enqueue(s);
        else
            normalQueue.enqueue(s);
    }
}

// ================== MAIN ==================

int main() {
    initializeApartments();

    int mode;
    do {
        cout << "\n1.Student\n2.Admin\n3.Exit\n";
        cin >> mode;

        if (mode == 1) {
            int c;
            do {
                cout << "\n1.Search\n2.Add\n3.Pay\n4.Release\n5.Swap\n6.Feedback\n7.Back\n";
                cin >> c;

                if (c == 1) searchHousing();

                else if (c == 2) {
                    Student s;
                    cin >> s.name >> s.id >> s.preferredType >> s.specialCase;

                    if (normalQueue.exists(s.id) || priorityQueue.exists(s.id) || isAssigned(s.id)) {
                        notify("Duplicate ID Not Allowed");
                        continue;
                    }

                    totalRequests++;

                    if (s.specialCase)
                        priorityQueue.enqueue(s);
                    else
                        normalQueue.enqueue(s);

                    notify("Request Added");
                }

                else if (c == 3) {
                    string id;
                    cin >> id;
                    payFees(id);
                }

                else if (c == 4) {
                    string id;
                    cin >> id;
                    releaseRoom(id);
                }

                else if (c == 5) {
                    string a, b;
                    cin >> a >> b;
                    swapRooms(a, b);
                }

                else if (c == 6) addFeedback();

            } while (c != 7);
        }

        else if (mode == 2) {
            int c;
            do {
                cout << "\n1.Process\n2.Show Queues\n3.Stats\n4.Back\n";
                cin >> c;

                if (c == 1) processRequest();

                else if (c == 2) {
                    cout << "Priority:\n";
                    priorityQueue.display();
                    cout << "Normal:\n";
                    normalQueue.display();
                }

                else if (c == 3) showStats();

            } while (c != 4);
        }

    } while (mode != 3);

    notify("System Closed");
    return 0;
}
