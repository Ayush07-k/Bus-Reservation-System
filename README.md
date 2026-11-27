# Bus Reservation System using C++

A console-based bus reservation application developed in C++.

## Project modules

1. **Manage Bus Routes and Schedules** — add bus routes, dates, departure times, fares, and seat counts.
2. **Check Seat Availability** — search a bus by bus number and see each seat's status.
3. **Book and Cancel Tickets** — select specific seat numbers, create a booking ID, and cancel an active booking.
4. **Calculate Fares and Print Tickets** — calculate the total fare and display or reprint a ticket.

## Features

- Search buses by source and destination.
- Display all registered bus schedules.
- Prevent booking an already-booked seat.
- Save bus and booking records in local text files.
- Restore saved records when the program is opened again.
- Cancel a booking and make its seats available again.

## Requirements

- C++ compiler supporting C++11 or later (for example, g++).
- No external libraries are required.

## Compile and run

### Windows (PowerShell / CMD)

```bash
g++ Bus_Reservation_System.cpp -std=c++11 -o BusReservationSystem.exe
.\BusReservationSystem.exe
```

### Linux / macOS

```bash
g++ Bus_Reservation_System.cpp -std=c++11 -o BusReservationSystem
./BusReservationSystem
```

## Data files

The program creates these files in the same folder where it is run:

- `buses.txt` — saved bus routes and schedules.
- `bookings.txt` — saved passenger bookings and seat numbers.

Keep these files in the same working folder as the program to retain records.

## Important scope

This is a standalone C++ reservation application with persistent local records. Bus routes, dates, schedules, and fares must be entered by the operator. It does **not** connect to actual bus companies, live seat inventories, online payment gateways, or government/transport databases. A live public reservation service would require authorized operator data and online infrastructure.