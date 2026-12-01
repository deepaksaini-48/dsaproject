# Railway Reservation System (C++)

A console-based railway ticket reservation system built in C++ to demonstrate core **Data Structures**: Circular Queue, Queue (array-based) and Singly Linked List.

## Features

- Book a ticket (confirmed seat or waiting list)
- Cancel a ticket (confirmed or waiting)
- Automatic promotion of the first waiting passenger when a confirmed ticket is cancelled
- Search a passenger by ID (confirmed or waiting list)
- Display confirmed passengers, waiting list and available seats
- Input validation (invalid age, non-numeric input)

## Data Structures Used

| Data Structure | Used For | Why |
|---|---|---|
| Circular Queue | Available seats | Cancelled seats are reused in FIFO order without wasting space |
| Queue (array) | Waiting list | First come, first served promotion |
| Singly Linked List | Confirmed passengers | Dynamic insertion and deletion by passenger ID |

## Configuration

| Constant | Default | Meaning |
|---|---|---|
| `TOTAL_SEATS` | 5 | Total seats available in the train |
| `MAX_WAITING` | 100 | Maximum waiting list size |

## How to Compile and Run

```bash
g++ railway_fixed.cpp -o railway
./railway
```

On Windows:

```bash
g++ railway_fixed.cpp -o railway.exe
railway.exe
```

## Menu

```
1. Book Ticket
2. Cancel Ticket
3. Display Confirmed Passengers
4. Display Waiting List
5. Search Passenger
6. Display Available Seats
7. Exit
```

## How It Works

1. **Booking**: Name and age are taken. Age must be between 1 and 120. If a seat is free, it is dequeued from the circular queue and the passenger is added to the confirmed linked list. If no seat is free, the passenger goes to the waiting queue.
2. **Cancellation**: The passenger is searched in the confirmed list first, then in the waiting list.
   - If a confirmed ticket is cancelled and the waiting list is not empty, the first waiting passenger gets the freed seat.
   - If the waiting list is empty, the seat goes back to the circular queue.
3. **Passenger IDs** start from 101 and increase by 1 for every successfully issued ticket.

## Sample Run

```
Enter Your Choice: 1
Enter Passenger Name: Amit
Enter Passenger Age: 25

Ticket Confirmed Successfully!
Passenger ID: 101
Seat Number: 1
```

## Time Complexity

| Operation | Complexity |
|---|---|
| Book ticket (seat available) | O(n), linked list insert at tail |
| Add to waiting list | O(1) amortised |
| Cancel confirmed ticket | O(n) |
| Cancel waiting ticket | O(n) |
| Search passenger | O(n) |
| Get / return a seat | O(1) |

## Possible Improvements

- Store data in a file so records persist after exit
- Keep a tail pointer in the linked list for O(1) insertion
- Add multiple trains and classes (Sleeper, AC)
- Use `std::queue` or a linked queue for an unbounded waiting list

## Concepts Covered

Classes and objects, structures, circular queue, linear queue, singly linked list, dynamic memory allocation, destructors, input validation.
