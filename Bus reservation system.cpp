#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
using namespace std;

/*
    BUS RESERVATION SYSTEM
    ----------------------

    IMPORTANT:
    - Bus routes and fares are entered by the system operator.
    - Bookings are saved in local text files, so they remain after closing
      and reopening the program.
*/

const string BUS_FILE = "buses.txt";
const string BOOKING_FILE = "bookings.txt";

struct Bus {
    int busNumber;
    string source;
    string destination;
    string journeyDate;
    string departureTime;
    double farePerSeat;
    int totalSeats;
};

struct Booking {
    int bookingId;
    string passengerName;
    int busNumber;
    vector<int> seatNumbers;
    double totalFare;
    bool active;
};

class BusReservationSystem {
private:
    vector<Bus> buses;
    vector<Booking> bookings;
    int nextBookingId = 1001;

    // Find a bus by its unique bus number.
    int findBusIndex(int busNumber) const {
        for (int i = 0; i < static_cast<int>(buses.size()); i++) {
            if (buses[i].busNumber == busNumber) {
                return i;
            }
        }
        return -1;
    }

    // Find a booking by ID. Only active bookings can be cancelled/reprinted.
    int findActiveBookingIndex(int bookingId) const {
        for (int i = 0; i < static_cast<int>(bookings.size()); i++) {
            if (bookings[i].bookingId == bookingId && bookings[i].active) {
                return i;
            }
        }
        return -1;
    }

    // Check whether a particular seat is already booked on a bus.
    bool isSeatBooked(int busNumber, int seatNumber) const {
        for (const Booking& booking : bookings) {
            if (booking.active && booking.busNumber == busNumber) {
                if (find(booking.seatNumbers.begin(), booking.seatNumbers.end(),
                         seatNumber) != booking.seatNumbers.end()) {
                    return true;
                }
            }
        }
        return false;
    }

    // Save all bus records to a local file.
    void saveBuses() const {
        ofstream file(BUS_FILE);
        for (const Bus& bus : buses) {
            file << bus.busNumber << '|'
                 << bus.source << '|'
                 << bus.destination << '|'
                 << bus.journeyDate << '|'
                 << bus.departureTime << '|'
                 << bus.farePerSeat << '|'
                 << bus.totalSeats << '\n';
        }
    }

    // Save all booking records, including cancelled records, to a local file.
    void saveBookings() const {
        ofstream file(BOOKING_FILE);
        for (const Booking& booking : bookings) {
            file << booking.bookingId << '|'
                 << booking.passengerName << '|'
                 << booking.busNumber << '|'
                 << booking.totalFare << '|'
                 << booking.active << '|';

            for (size_t i = 0; i < booking.seatNumbers.size(); i++) {
                file << booking.seatNumbers[i];
                if (i + 1 < booking.seatNumbers.size()) file << ',';
            }
            file << '\n';
        }
    }

    // Load previously saved bus routes when the program starts.
    void loadBuses() {
        ifstream file(BUS_FILE);
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            string field;
            Bus bus{};

            try {
                getline(ss, field, '|'); bus.busNumber = stoi(field);
                getline(ss, bus.source, '|');
                getline(ss, bus.destination, '|');
                getline(ss, bus.journeyDate, '|');
                getline(ss, bus.departureTime, '|');
                getline(ss, field, '|'); bus.farePerSeat = stod(field);
                getline(ss, field, '|'); bus.totalSeats = stoi(field);
                buses.push_back(bus);
            } catch (...) {
                // Ignore an incomplete or incorrectly formatted file row.
            }
        }
    }

    // Load saved bookings and update the next booking ID.
    void loadBookings() {
        ifstream file(BOOKING_FILE);
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            string field;
            Booking booking{};

            try {
                getline(ss, field, '|'); booking.bookingId = stoi(field);
                getline(ss, booking.passengerName, '|');
                getline(ss, field, '|'); booking.busNumber = stoi(field);
                getline(ss, field, '|'); booking.totalFare = stod(field);
                getline(ss, field, '|'); booking.active = (field == "1");

                string seats;
                getline(ss, seats, '|');
                stringstream seatStream(seats);
                string seat;
                while (getline(seatStream, seat, ',')) {
                    if (!seat.empty()) booking.seatNumbers.push_back(stoi(seat));
                }

                nextBookingId = max(nextBookingId, booking.bookingId + 1);
                bookings.push_back(booking);
            } catch (...) {
                // Ignore an incomplete or incorrectly formatted file row.
            }
        }
    }

    // Display a single ticket using the saved booking and bus information.
    void printTicket(const Booking& booking) const {
        int busIndex = findBusIndex(booking.busNumber);
        if (busIndex == -1) {
            cout << "The bus for this booking is no longer present in the bus list.\n";
            return;
        }

        const Bus& bus = buses[busIndex];

        cout << "\n================================================\n";
        cout << "                 BUS TICKET\n";
        cout << "================================================\n";
        cout << "Booking ID       : " << booking.bookingId << '\n';
        cout << "Passenger Name   : " << booking.passengerName << '\n';
        cout << "Bus Number       : " << bus.busNumber << '\n';
        cout << "Route            : " << bus.source << " to " << bus.destination << '\n';
        cout << "Journey Date     : " << bus.journeyDate << '\n';
        cout << "Departure Time   : " << bus.departureTime << '\n';
        cout << "Seat Number(s)   : ";
        for (int seat : booking.seatNumbers) cout << seat << ' ';
        cout << "\nNumber of Seats  : " << booking.seatNumbers.size() << '\n';
        cout << "Fare per Seat    : Rs. " << fixed << setprecision(2)
             << bus.farePerSeat << '\n';
        cout << "Total Fare       : Rs. " << booking.totalFare << '\n';
        cout << "================================================\n";
        cout << "Keep your booking ID for ticket cancellation.\n";
        cout << "================================================\n";
    }

public:
    BusReservationSystem() {
        // Restore buses and bookings from files at startup.
        loadBuses();
        loadBookings();
    }

    // MODULE 1: Add a bus route and its schedule.
    void addBusRoute() {
        Bus bus{};

        cout << "\n--- ADD BUS ROUTE ---\n";
        cout << "Enter unique bus number: ";
        cin >> bus.busNumber;

        if (findBusIndex(bus.busNumber) != -1) {
            cout << "This bus number already exists. Route not added.\n";
            return;
        }

        cout << "Enter source city: ";
        getline(cin >> ws, bus.source);
        cout << "Enter destination city: ";
        getline(cin, bus.destination);
        cout << "Enter journey date (DD-MM-YYYY): ";
        getline(cin, bus.journeyDate);
        cout << "Enter departure time: ";
        getline(cin, bus.departureTime);
        cout << "Enter fare per seat: Rs. ";
        cin >> bus.farePerSeat;
        cout << "Enter total number of seats: ";
        cin >> bus.totalSeats;

        if (bus.farePerSeat <= 0 || bus.totalSeats <= 0) {
            cout << "Fare and seat count must be greater than zero.\n";
            return;
        }

        buses.push_back(bus);
        saveBuses();
        cout << "Bus route and schedule saved successfully.\n";
    }

    // MODULE 1: Display all bus routes currently stored in the system.
    void displayAllBuses() const {
        cout << "\n--- ALL AVAILABLE BUS SCHEDULES ---\n";

        if (buses.empty()) {
            cout << "No bus routes are registered yet. Add a route first.\n";
            return;
        }

        cout << left << setw(10) << "Bus No."
             << setw(16) << "Source"
             << setw(16) << "Destination"
             << setw(14) << "Date"
             << setw(14) << "Departure"
             << "Fare\n";
        cout << string(84, '-') << '\n';

        // This loop displays every bus currently stored in the bus list.
        for (const Bus& bus : buses) {
            cout << left << setw(10) << bus.busNumber
                 << setw(16) << bus.source
                 << setw(16) << bus.destination
                 << setw(14) << bus.journeyDate
                 << setw(14) << bus.departureTime
                 << "Rs. " << fixed << setprecision(2) << bus.farePerSeat << '\n';
        }
    }

    // MODULE 1: Search and display buses matching the entered route.
    void searchBusesByRoute() const {
        string source, destination;
        cout << "\n--- SEARCH BUS BY ROUTE ---\n";
        cout << "Enter source city: ";
        getline(cin >> ws, source);
        cout << "Enter destination city: ";
        getline(cin, destination);

        bool foundBus = false;

        // Search the stored bus list for the exact source and destination.
        for (const Bus& bus : buses) {
            if (bus.source == source && bus.destination == destination) {
                if (!foundBus) {
                    cout << "\nMatching buses found:\n";
                    cout << left << setw(10) << "Bus No."
                         << setw(14) << "Date"
                         << setw(14) << "Departure"
                         << "Fare\n";
                }

                // Display only the bus that matches the requested route.
                cout << left << setw(10) << bus.busNumber
                     << setw(14) << bus.journeyDate
                     << setw(14) << bus.departureTime
                     << "Rs. " << fixed << setprecision(2)
                     << bus.farePerSeat << '\n';
                foundBus = true;
            }
        }

        if (!foundBus) {
            cout << "No bus found for " << source << " to " << destination << ".\n";
        }
    }

    // MODULE 2: Display seat status for the bus number entered by the user.
    void checkSeatAvailability() const {
        int busNumber;
        cout << "\n--- CHECK SEAT AVAILABILITY ---\n";
        cout << "Enter bus number to check: ";
        cin >> busNumber;

        int busIndex = findBusIndex(busNumber);
        if (busIndex == -1) {
            cout << "No bus found with this number.\n";
            return;
        }

        const Bus& bus = buses[busIndex];
        cout << "\nSeat status for Bus " << bus.busNumber << " ("
             << bus.source << " to " << bus.destination << ")\n";

        // Display every seat and mark it BOOKED or AVAILABLE.
        for (int seat = 1; seat <= bus.totalSeats; seat++) {
            cout << "Seat " << setw(2) << seat << ": "
                 << (isSeatBooked(busNumber, seat) ? "BOOKED" : "AVAILABLE")
                 << "   ";
            if (seat % 4 == 0) cout << '\n';
        }

        int available = 0;
        for (int seat = 1; seat <= bus.totalSeats; seat++) {
            if (!isSeatBooked(busNumber, seat)) available++;
        }

        cout << "\nTotal seats: " << bus.totalSeats
             << " | Available: " << available
             << " | Booked: " << bus.totalSeats - available << '\n';
    }

    // MODULE 3: Book selected seat numbers for a passenger.
    void bookTicket() {
        int busNumber, numberOfSeats;
        string passengerName;

        cout << "\n--- BOOK BUS TICKET ---\n";
        cout << "Enter passenger name: ";
        getline(cin >> ws, passengerName);
        cout << "Enter bus number: ";
        cin >> busNumber;

        int busIndex = findBusIndex(busNumber);
        if (busIndex == -1) {
            cout << "Bus not found. Search available routes first.\n";
            return;
        }

        const Bus& bus = buses[busIndex];

        // Show the selected bus details before asking for seat numbers.
        cout << "Selected bus: " << bus.busNumber << " | "
             << bus.source << " to " << bus.destination
             << " | " << bus.journeyDate << " | " << bus.departureTime << '\n';

        cout << "Enter number of seats to book: ";
        cin >> numberOfSeats;

        if (numberOfSeats <= 0 || numberOfSeats > bus.totalSeats) {
            cout << "Invalid number of seats.\n";
            return;
        }

        Booking booking{};
        booking.bookingId = nextBookingId;
        booking.passengerName = passengerName;
        booking.busNumber = busNumber;
        booking.active = true;

        cout << "Enter " << numberOfSeats << " seat number(s) from 1 to "
             << bus.totalSeats << ":\n";

        // Validate each requested seat so one seat cannot be booked twice.
        for (int i = 0; i < numberOfSeats; i++) {
            int seatNumber;
            cout << "Seat " << (i + 1) << ": ";
            cin >> seatNumber;

            if (seatNumber < 1 || seatNumber > bus.totalSeats ||
                isSeatBooked(busNumber, seatNumber) ||
                find(booking.seatNumbers.begin(), booking.seatNumbers.end(),
                     seatNumber) != booking.seatNumbers.end()) {
                cout << "Seat is invalid, already booked, or repeated. Booking stopped.\n";
                return;
            }

            booking.seatNumbers.push_back(seatNumber);
        }

        // Calculate the fare using the selected bus fare and number of seats.
        booking.totalFare = numberOfSeats * bus.farePerSeat;

        bookings.push_back(booking);
        nextBookingId++;
        saveBookings();

        cout << "\nBooking saved successfully.\n";
        printTicket(bookings.back());
    }

    // MODULE 3: Cancel a booking using its booking ID.
    void cancelTicket() {
        int bookingId;
        cout << "\n--- CANCEL TICKET ---\n";
        cout << "Enter booking ID: ";
        cin >> bookingId;

        int bookingIndex = findActiveBookingIndex(bookingId);
        if (bookingIndex == -1) {
            cout << "Active booking not found. Check the booking ID.\n";
            return;
        }

        // Mark the booking inactive. Its seats become available automatically.
        bookings[bookingIndex].active = false;
        saveBookings();

        cout << "Booking " << bookingId
             << " has been cancelled. Its seats are now available.\n";
    }

    // MODULE 4: Search a booking ID and display its ticket again.
    void reprintTicket() const {
        int bookingId;
        cout << "\n--- DISPLAY / PRINT TICKET ---\n";
        cout << "Enter booking ID: ";
        cin >> bookingId;

        int bookingIndex = findActiveBookingIndex(bookingId);
        if (bookingIndex == -1) {
            cout << "Active booking not found.\n";
            return;
        }

        // Display the ticket belonging to the booking ID entered above.
        printTicket(bookings[bookingIndex]);
    }

    // Display all bookings that have not been cancelled.
    void displayAllBookings() const {
        cout << "\n--- ACTIVE PASSENGER BOOKINGS ---\n";
        bool foundBooking = false;

        for (const Booking& booking : bookings) {
            if (booking.active) {
                foundBooking = true;
                cout << "Booking ID: " << booking.bookingId
                     << " | Passenger: " << booking.passengerName
                     << " | Bus: " << booking.busNumber
                     << " | Seats: ";

                for (int seat : booking.seatNumbers) cout << seat << ' ';

                cout << "| Total Fare: Rs. " << fixed << setprecision(2)
                     << booking.totalFare << '\n';
            }
        }

        if (!foundBooking) cout << "No active bookings found.\n";
    }

    // Main menu: user selects which module to operate.
    void run() {
        int choice;

        do {
            cout << "\n================================================\n";
            cout << "             BUS RESERVATION SYSTEM\n";
            cout << "================================================\n";
            cout << "1. Add Bus Route and Schedule\n";
            cout << "2. Display All Buses\n";
            cout << "3. Search Bus by Source and Destination\n";
            cout << "4. Check Seat Availability\n";
            cout << "5. Book Ticket\n";
            cout << "6. Cancel Ticket\n";
            cout << "7. Display / Print Ticket\n";
            cout << "8. Display All Active Bookings\n";
            cout << "9. Exit\n";
            cout << "------------------------------------------------\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter a valid menu number.\n";
                continue;
            }

            switch (choice) {
                case 1: addBusRoute(); break;
                case 2: displayAllBuses(); break;
                case 3: searchBusesByRoute(); break;
                case 4: checkSeatAvailability(); break;
                case 5: bookTicket(); break;
                case 6: cancelTicket(); break;
                case 7: reprintTicket(); break;
                case 8: displayAllBookings(); break;
                case 9: cout << "System closed. Thank you.\n"; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 9);
    }
};

int main() {
    BusReservationSystem system;
    system.run();
    return 0;
}
