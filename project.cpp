#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int TOTAL_SEATS = 5;
const int MAX_WAITING = 100;

struct Passenger {
    int id;
    string name;
    int age;
    int seatNo;
};


int readInt(const string& prompt, int lo, int hi) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= lo && x <= hi) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Enter a number between " << lo << " and " << hi << ".\n";
    }
}


class CircularQueue {
    int seats[TOTAL_SEATS];
    int front, rear, count;

public:
    CircularQueue() {
        front = 0;
        rear = -1;
        count = 0;
        for (int i = 1; i <= TOTAL_SEATS; i++) enqueue(i);
    }

    bool isEmpty() { return count == 0; }
    bool isFull() { return count == TOTAL_SEATS; }

    void enqueue(int seat) {
        if (isFull()) return;
        rear = (rear + 1) % TOTAL_SEATS;
        seats[rear] = seat;
        count++;
    }

    int dequeue() {
        if (isEmpty()) return -1;
        int seat = seats[front];
        front = (front + 1) % TOTAL_SEATS;
        count--;
        return seat;
    }

    void display() {
        cout << "\nAvailable Seats: ";
        if (isEmpty()) {
            cout << "No Seats Available\n";
            return;
        }
        for (int i = 0; i < count; i++)
            cout << seats[(front + i) % TOTAL_SEATS] << " ";
        cout << endl;
    }
};


class WaitingQueue {
    Passenger waiting[MAX_WAITING];
    int front, rear;

public:
    WaitingQueue() { front = 0; rear = 0; }

    bool isEmpty() { return front == rear; }

    bool enqueue(Passenger p) {
        if (rear == MAX_WAITING) {
            if (front == 0) return false;
            int j = 0;
            for (int i = front; i < rear; i++) waiting[j++] = waiting[i];
            rear = j;
            front = 0;
        }
        waiting[rear++] = p;
        return true;
    }

    
    Passenger dequeue() {
        if (isEmpty()) {
            Passenger empty;
            empty.id = -1;
            empty.name = "";
            empty.age = 0;
            empty.seatNo = -1;
            return empty;
        }
        Passenger p = waiting[front];
        front++;
        if (front == rear) { front = 0; rear = 0; }
        return p;
    }

    bool remove(int id) {
        for (int i = front; i < rear; i++) {
            if (waiting[i].id == id) {
                for (int j = i; j < rear - 1; j++)
                    waiting[j] = waiting[j + 1];
                rear--;
                if (front == rear) { front = 0; rear = 0; }
                return true;
            }
        }
        return false;
    }

    bool search(int id) {
        for (int i = front; i < rear; i++)
            if (waiting[i].id == id) return true;
        return false;
    }

    void display() {
        cout << "\n----- WAITING LIST -----\n";
        if (isEmpty()) {
            cout << "Waiting List is Empty\n";
            return;
        }
        for (int i = front; i < rear; i++) {
            cout << "ID: " << waiting[i].id
                 << " | Name: " << waiting[i].name
                 << " | Age: " << waiting[i].age
                 << " | Waiting No: " << i - front + 1 << endl;
        }
    }
};


class LinkedList {
    struct Node {
        Passenger data;
        Node* next;
        Node(Passenger p) { data = p; next = NULL; }
    };

    Node* head;

public:
    LinkedList() { head = NULL; }

    void insert(Passenger p) {
        Node* newNode = new Node(p);
        if (head == NULL) { head = newNode; return; }
        Node* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }

    int deletePassenger(int id) {
        Node* temp = head;
        Node* prev = NULL;
        while (temp != NULL) {
            if (temp->data.id == id) {
                int seat = temp->data.seatNo;
                if (prev == NULL) head = temp->next;
                else prev->next = temp->next;
                delete temp;
                return seat;
            }
            prev = temp;
            temp = temp->next;
        }
        return -1;
    }

    bool search(int id) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data.id == id) {
                cout << "\nPassenger Found!\n";
                cout << "ID: " << temp->data.id << endl;
                cout << "Name: " << temp->data.name << endl;
                cout << "Age: " << temp->data.age << endl;
                cout << "Seat Number: " << temp->data.seatNo << endl;
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    void display() {
        cout << "\n----- CONFIRMED PASSENGERS -----\n";
        if (head == NULL) {
            cout << "No Confirmed Passengers\n";
            return;
        }
        Node* temp = head;
        while (temp != NULL) {
            cout << "ID: " << temp->data.id
                 << " | Name: " << temp->data.name
                 << " | Age: " << temp->data.age
                 << " | Seat: " << temp->data.seatNo << endl;
            temp = temp->next;
        }
    }

    ~LinkedList() {
        Node* temp;
        while (head != NULL) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};


class RailwaySystem {
    CircularQueue availableSeats;
    WaitingQueue waitingList;
    LinkedList confirmedList;
    int nextID;

public:
    RailwaySystem() { nextID = 101; }

    void bookTicket() {
        Passenger p;

        cout << "\nEnter Passenger Name: ";
        getline(cin, p.name);

        p.age = readInt("Enter Passenger Age: ", 1, 120);

       
        p.id = nextID++;

        if (!availableSeats.isEmpty()) {
            p.seatNo = availableSeats.dequeue();
            confirmedList.insert(p);

            cout << "\nTicket Confirmed Successfully!\n";
            cout << "Passenger ID: " << p.id << endl;
            cout << "Seat Number: " << p.seatNo << endl;
        }
        else {
            p.seatNo = -1;
            if (waitingList.enqueue(p)) {
                cout << "\nAll Seats are Booked!\n";
                cout << "Passenger Added to Waiting List.\n";
                cout << "Passenger ID: " << p.id << endl;
            }
            else {
                nextID--;  // ID wapas, kyunki ticket issue nahi hua
                cout << "Waiting List is Full!\n";
            }
        }
    }

    void cancelTicket() {
        int id = readInt("\nEnter Passenger ID to Cancel: ", 1, 1000000);

        int seat = confirmedList.deletePassenger(id);

        if (seat == -1) {
            
            if (waitingList.remove(id)) {
                cout << "\nWaiting List Ticket Cancelled Successfully!\n";
            }
            else {
                cout << "\nTicket Not Found!\n";
            }
            return;
        }

        cout << "\nTicket Cancelled Successfully!\n";

        if (!waitingList.isEmpty()) {
            Passenger p = waitingList.dequeue();
            p.seatNo = seat;
            confirmedList.insert(p);

            cout << "\nWaiting Passenger Promoted!\n";
            cout << "Passenger Name: " << p.name << endl;
            cout << "New Seat Number: " << p.seatNo << endl;
        }
        else {
            availableSeats.enqueue(seat);
            cout << "Seat " << seat << " is now Available.\n";
        }
    }

    void searchPassenger() {
        int id = readInt("\nEnter Passenger ID: ", 1, 1000000);

        if (!confirmedList.search(id)) {
            if (waitingList.search(id))
                cout << "\nPassenger Found in Waiting List.\n";
            else
                cout << "\nPassenger Not Found!\n";
        }
    }

    void displayMenu() {
        cout << "\n================================\n";
        cout << " RAILWAY RESERVATION SYSTEM\n";
        cout << "================================\n";
        cout << "1. Book Ticket\n";
        cout << "2. Cancel Ticket\n";
        cout << "3. Display Confirmed Passengers\n";
        cout << "4. Display Waiting List\n";
        cout << "5. Search Passenger\n";
        cout << "6. Display Available Seats\n";
        cout << "7. Exit\n";
    }

    void run() {
        int choice;
        do {
            displayMenu();
            choice = readInt("Enter Your Choice: ", 1, 7);

            switch (choice) {
                case 1: bookTicket(); break;
                case 2: cancelTicket(); break;
                case 3: confirmedList.display(); break;
                case 4: waitingList.display(); break;
                case 5: searchPassenger(); break;
                case 6: availableSeats.display(); break;
                case 7: cout << "\nThank You for Using Railway System!\n"; break;
            }
        } while (choice != 7);
    }
};

int main() {
    RailwaySystem railway;
    railway.run();
    return 0;
}
