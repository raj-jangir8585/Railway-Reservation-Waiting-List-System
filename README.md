# Railway Reservation & Waiting List System

A simple console project in **C** that shows how **Linked List** and **Queue (Circular Queue)** work in a real-life example.

## About the Project

This program books train tickets. If seats are available, the ticket is confirmed. If the train is full, the passenger goes to a waiting list. When someone cancels, the first person on the waiting list gets the seat automatically.

## Data Structures Used

| Data Structure | Used For |
|----------------|----------|
| Linked List | Storing confirmed passengers |
| Circular Queue | Storing the waiting list (first in, first out) |

## Features

- Book a ticket (confirmed or waiting)
- Cancel a ticket using its PNR number
- Automatic promotion from waiting list to confirmed
- Show confirmed and waiting passengers

## How to Run

```
gcc railway_easy.c -o railway
./railway
```

On Windows:

```
gcc railway_easy.c -o railway.exe
railway.exe
```

## Menu

```
1.Book  2.Cancel  3.Show  0.Exit
```

## Sample Run

With 3 seats and a waiting list of 3:

1. Book A, B, C: all three are **CONFIRMED** (PNR 101, 102, 103)
2. Book D: seats are full, so D goes to the **WAITING LIST** (PNR 104)
3. Cancel PNR 101: A's ticket is removed, and D moves to **CONFIRMED**
4. Show: B, C, D are confirmed and the waiting list is empty

## How It Works

- **Booking:** if `confirmed < SEATS`, the passenger is added at the end of the linked list. Otherwise, if the waiting list has space, the passenger is added to the circular queue. If both are full, the booking is rejected.
- **Cancelling:** the passenger is searched in the linked list by PNR and removed. Then the front passenger of the circular queue is moved into the linked list.
- **Circular queue:** `front` and `rear` wrap around using `% WL`, so the array space is reused.

## Change the Limits

At the top of `railway_easy.c`:

```c
#define SEATS 3   // confirmed seats
#define WL    3   // waiting list size
```

## Limitations

- Names must be a single word (no spaces)
- Only confirmed tickets can be cancelled (not waiting list tickets)
- Data is not saved after the program closes

## Files

- `railway_easy.c`: the main source code
- `README.md`: this file
