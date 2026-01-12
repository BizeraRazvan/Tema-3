#include "pch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FLIGHTS 10
#define MAX_SEATS 100
#define MAX_PASSENGERS 100

// Define structures to store flight and passenger details
struct Flight {
    int id;
    char destination[50];
    int availableSeats;
    int seats[MAX_SEATS];
};

struct Passenger {
    int id;
    char name[50];
    int flightId;
    int seatNumber;
};

// Declare arrays to store flights and passengers
struct Flight flights[MAX_FLIGHTS];
struct Passenger passengers[MAX_PASSENGERS];
int flightCount = 0;
int passengerCount = 0;

// Function to add a new flight
void addFlight() {
    if (flightCount >= MAX_FLIGHTS) {
        printf("Cannot add more flights. The list is full.\n");
        return;
    }
    struct Flight newFlight;
    printf("Enter Flight ID: ");
    scanf("%d", &newFlight.id);
    printf("Enter Destination: ");
    scanf("%s", newFlight.destination);
    newFlight.availableSeats = MAX_SEATS;
    for (int i = 0; i < MAX_SEATS; i++) {
        newFlight.seats[i] = 0; // Initialize all seats as available
    }
    flights[flightCount++] = newFlight;
    printf("Flight added successfully!\n");
}

// Function to display all flights
void displayFlights() {
    if (flightCount == 0) {
        printf("No flights to display.\n");
        return;
    }
    printf("ID\tDestination\tAvailable Seats\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < flightCount; i++) {
        printf("%d\t%s\t\t%d\n", flights[i].id, flights[i].destination, flights[i].availableSeats);
    }
}

// Function to reserve a seat
void reserveSeat() {
    if (passengerCount >= MAX_PASSENGERS) {
        printf("Cannot add more passengers. The list is full.\n");
        return;
    }
    int flightId, seatNumber;
    printf("Enter Flight ID: ");
    scanf("%d", &flightId);
    struct Flight* selectedFlight = NULL;
    for (int i = 0; i < flightCount; i++) {
        if (flights[i].id == flightId) {
            selectedFlight = &flights[i];
            break;
        }
    }
    if (selectedFlight == NULL) {
        printf("Flight with ID %d not found.\n", flightId);
        return;
    }
    if (selectedFlight->availableSeats == 0) {
        printf("No available seats on this flight.\n");
        return;
    }
    printf("Enter Seat Number (1-%d): ", MAX_SEATS);
    scanf("%d", &seatNumber);
    if (seatNumber < 1 || seatNumber > MAX_SEATS || selectedFlight->seats[seatNumber - 1] == 1) {
        printf("Invalid seat number or seat already reserved.\n");
        return;
    }
    struct Passenger newPassenger;
    printf("Enter Passenger ID: ");
    scanf("%d", &newPassenger.id);
    printf("Enter Passenger Name: ");
    scanf("%s", newPassenger.name);
    newPassenger.flightId = flightId;
    newPassenger.seatNumber = seatNumber;
    passengers[passengerCount++] = newPassenger;

    selectedFlight->seats[seatNumber - 1] = 1;
    selectedFlight->availableSeats--;
    printf("Seat %d reserved successfully on flight %s.\n", seatNumber, selectedFlight->destination);
}

// Function to display all passengers
void displayPassengers() {
    if (passengerCount == 0) {
        printf("No passengers to display.\n");
        return;
    }
    printf("ID\tName\t\tFlight ID\tSeat Number\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < passengerCount; i++) {
        printf("%d\t%s\t\t%d\t\t%d\n", passengers[i].id, passengers[i].name, passengers[i].flightId, passengers[i].seatNumber);
    }
}

// Function to cancel a reservation
void cancelReservation() {
    int passengerId;
    printf("Enter Passenger ID to cancel reservation: ");
    scanf("%d", &passengerId);
    struct Passenger* selectedPassenger = NULL;
    for (int i = 0; i < passengerCount; i++) {
        if (passengers[i].id == passengerId) {
            selectedPassenger = &passengers[i];
            break;
        }
    }
    if (selectedPassenger == NULL) {
        printf("Passenger with ID %d not found.\n", passengerId);
        return;
    }
    struct Flight* selectedFlight = NULL;
    for (int i = 0; i < flightCount; i++) {
        if (flights[i].id == selectedPassenger->flightId) {
            selectedFlight = &flights[i];
            break;
        }
    }
    if (selectedFlight == NULL) {
        printf("Flight with ID %d not found.\n", selectedPassenger->flightId);
        return;
    }
    selectedFlight->seats[selectedPassenger->seatNumber - 1] = 0;
    selectedFlight->availableSeats++;
    for (int i = 0; i < passengerCount; i++) {
        if (passengers[i].id == passengerId) {
            for (int j = i; j < passengerCount - 1; j++) {
                passengers[j] = passengers[j + 1];
            }
            passengerCount--;
            break;
        }
    }
    printf("Reservation for Passenger ID %d canceled successfully.\n", passengerId);
}

static void resetSystem()
{
    flightCount = 0;
    passengerCount = 0;
    for (int i = 0; i < MAX_FLIGHTS; ++i) {
        flights[i].id = 0;
        flights[i].destination[0] = '\0';
        flights[i].availableSeats = 0;
        for (int j = 0; j < MAX_SEATS; ++j) {
            flights[i].seats[j] = 0;
        }
    }
    for (int i = 0; i < MAX_PASSENGERS; ++i) {
        passengers[i].id = 0;
        passengers[i].name[0] = '\0';
        passengers[i].flightId = 0;
        passengers[i].seatNumber = 0;
    }
}

static void prepareStdin(const char* data)
{
    FILE* f = fopen("test_input.txt", "w");
    ASSERT_NE(f, nullptr);
    fputs(data, f);
    fclose(f);

    freopen("test_input.txt", "r", stdin);
}

// 1) Pozitiv: adaugam un zbor corect in lista goala
TEST(TesteZboruri, AddFlight_ValidFlight_IncrementsCountAndInitializesSeats)
{
    resetSystem();
    prepareStdin("1\nParis\n");  // Flight ID = 1, Destination = "Paris"

    addFlight();

    ASSERT_EQ(flightCount, 1);
    EXPECT_EQ(flights[0].id, 1);
    EXPECT_STREQ(flights[0].destination, "Paris");
    EXPECT_EQ(flights[0].availableSeats, MAX_SEATS);
    // verificam cateva locuri ca sunt libere
    EXPECT_EQ(flights[0].seats[0], 0);
    EXPECT_EQ(flights[0].seats[MAX_SEATS - 1], 0);
}

// 2) Boundary: lista de zboruri plina -> nu mai adaugam nimic
TEST(TesteZboruri, AddFlight_FlightListFull_DoesNotIncreaseCount)
{
    resetSystem();
    flightCount = MAX_FLIGHTS;  // simulam lista plina

    addFlight(); // nu ar trebui sa ceara input, iese direct

    EXPECT_EQ(flightCount, MAX_FLIGHTS);
}


// 3) Negative/boundary: nu exista zboruri
TEST(TesteZboruri, DisplayFlights_NoFlights_DoesNotCrash)
{
    resetSystem();
    displayFlights();   // intra pe if (flightCount == 0)
    SUCCEED();
}

// 4) Pozitiv: exista cel putin un zbor
TEST(TesteZboruri, DisplayFlights_WithFlights_DoesNotCrash)
{
    resetSystem();
    flights[0].id = 10;
    strcpy(flights[0].destination, "London");
    flights[0].availableSeats = 50;
    flightCount = 1;

    displayFlights();   // afiseaza datele
    SUCCEED();
}

// 5) Negative: lista de pasageri este plina
TEST(TesteZboruri, ReserveSeat_PassengerListFull_DoesNotAddPassenger)
{
    resetSystem();
    passengerCount = MAX_PASSENGERS;  // lista de pasageri plina

    reserveSeat();  // iese imediat pe if (passengerCount >= MAX_PASSENGERS)

    EXPECT_EQ(passengerCount, MAX_PASSENGERS);
}

// 6) Negative: ID de zbor inexistent
TEST(TesteZboruri, ReserveSeat_FlightNotFound_DoesNotAddPassenger)
{
    resetSystem();
    // nu avem niciun zbor
    prepareStdin("999\n");  // Flight ID cautat

    reserveSeat();

    EXPECT_EQ(passengerCount, 0);
}

// 7) Negative: zbor gasit, dar fara locuri disponibile
TEST(TesteZboruri, ReserveSeat_NoAvailableSeats_DoesNotAddPassenger)
{
    resetSystem();
    flights[0].id = 1;
    strcpy(flights[0].destination, "Rome");
    flights[0].availableSeats = 0;
    for (int i = 0; i < MAX_SEATS; ++i) {
        flights[0].seats[i] = 1;  // toate ocupate
    }
    flightCount = 1;

    prepareStdin("1\n"); // Flight ID = 1

    reserveSeat();

    EXPECT_EQ(passengerCount, 0);
}

// 8) Negative/boundary: numar de loc invalid (0)
TEST(TesteZboruri, ReserveSeat_InvalidSeatNumber_Zero_DoesNotAddPassenger)
{
    resetSystem();
    flights[0].id = 1;
    strcpy(flights[0].destination, "Berlin");
    flights[0].availableSeats = MAX_SEATS;
    for (int i = 0; i < MAX_SEATS; ++i) flights[0].seats[i] = 0;
    flightCount = 1;

    // Flight ID = 1, Seat = 0 (invalid)
    prepareStdin("1\n0\n");

    reserveSeat();

    EXPECT_EQ(passengerCount, 0);
    EXPECT_EQ(flights[0].availableSeats, MAX_SEATS);
}

// 9) Negative: loc deja rezervat
TEST(TesteZboruri, ReserveSeat_SeatAlreadyReserved_DoesNotAddPassenger)
{
    resetSystem();
    flights[0].id = 1;
    strcpy(flights[0].destination, "Madrid");
    flights[0].availableSeats = MAX_SEATS - 1;
    for (int i = 0; i < MAX_SEATS; ++i) flights[0].seats[i] = 0;
    flights[0].seats[9] = 1; // locul 10 deja ocupat
    flightCount = 1;

    // Flight ID =1, Seat=10
    prepareStdin("1\n10\n");

    reserveSeat();

    EXPECT_EQ(passengerCount, 0);
    EXPECT_EQ(flights[0].availableSeats, MAX_SEATS - 1);
}

// 10) Pozitiv: rezervare reusita
TEST(TesteZboruri, ReserveSeat_ValidReservation_AddsPassengerAndUpdatesFlight)
{
    resetSystem();
    flights[0].id = 1;
    strcpy(flights[0].destination, "Vienna");
    flights[0].availableSeats = MAX_SEATS;
    for (int i = 0; i < MAX_SEATS; ++i) flights[0].seats[i] = 0;
    flightCount = 1;

    // Flight ID=1, Seat=10, Passenger ID=100, Name=John
    prepareStdin("1\n10\n100\nJohn\n");

    reserveSeat();

    ASSERT_EQ(passengerCount, 1);
    EXPECT_EQ(passengers[0].id, 100);
    EXPECT_STREQ(passengers[0].name, "John");
    EXPECT_EQ(passengers[0].flightId, 1);
    EXPECT_EQ(passengers[0].seatNumber, 10);
    EXPECT_EQ(flights[0].seats[9], 1);
    EXPECT_EQ(flights[0].availableSeats, MAX_SEATS - 1);
}


// 11) Negative/boundary: nu exista pasageri
TEST(TesteZboruri, DisplayPassengers_NoPassengers_DoesNotCrash)
{
    resetSystem();
    displayPassengers();
    SUCCEED();
}

// 12) Pozitiv: cel putin un pasager
TEST(TesteZboruri, DisplayPassengers_WithPassengers_DoesNotCrash)
{
    resetSystem();
    passengers[0].id = 1;
    strcpy(passengers[0].name, "Alice");
    passengers[0].flightId = 10;
    passengers[0].seatNumber = 5;
    passengerCount = 1;

    displayPassengers();
    SUCCEED();
}


// 13) Negative: pasager inexistent
TEST(TesteZboruri, CancelReservation_PassengerNotFound_DoesNotChangePassengerCount)
{
    resetSystem();
    // avem un pasager cu ID 1
    passengers[0].id = 1;
    passengerCount = 1;

    prepareStdin("999\n"); // cautam ID 999, care nu exista

    cancelReservation();

    EXPECT_EQ(passengerCount, 1);
}

// 14) Negative: pasager exista, dar zborul asociat nu mai exista
TEST(TesteZboruri, CancelReservation_FlightNotFound_DoesNotRemovePassenger)
{
    resetSystem();
    // pasager ligat de un zbor inexistent
    passengers[0].id = 1;
    passengers[0].flightId = 10;
    passengers[0].seatNumber = 5;
    passengerCount = 1;
    // flightCount = 0 -> nu exista zborul 10

    prepareStdin("1\n"); // incercam sa anulam rezervarea pasagerului 1

    cancelReservation();

    // pasagerul ramane in lista, pentru ca nu se gaseste zborul
    EXPECT_EQ(passengerCount, 1);
}

// 15) Pozitiv: anulare reusita, loc eliberat, pasager sters
TEST(TesteZboruri, CancelReservation_ValidPassenger_RemovesPassengerAndFreesSeat)
{
    resetSystem();
    // setam un zbor
    flights[0].id = 10;
    strcpy(flights[0].destination, "Prague");
    flights[0].availableSeats = MAX_SEATS - 1;
    for (int i = 0; i < MAX_SEATS; ++i) flights[0].seats[i] = 0;
    flights[0].seats[4] = 1; // locul 5 ocupat
    flightCount = 1;

    // setam un pasager pe acest zbor si loc
    passengers[0].id = 1;
    strcpy(passengers[0].name, "Bob");
    passengers[0].flightId = 10;
    passengers[0].seatNumber = 5;
    passengerCount = 1;

    prepareStdin("1\n"); // Passenger ID = 1

    cancelReservation();

    EXPECT_EQ(passengerCount, 0);
    EXPECT_EQ(flights[0].seats[4], 0); // locul eliberat
    EXPECT_EQ(flights[0].availableSeats, MAX_SEATS);
}

// 16) BUG: se permit doua zboruri cu acelasi ID
TEST(TesteZboruri, AddFlight_DuplicateFlightId_ShouldBeRejectedButIsAccepted)
{
    resetSystem();

    prepareStdin("1\nParis\n");
    addFlight();

    prepareStdin("1\nLondon\n");
    addFlight();

    // Asteptarea logica (in mod ideal): sa avem un singur zbor cu ID 1
    ASSERT_EQ(flightCount, 1);   // In implementarea actuala VA FI 2 => testul pica
}

// 17) BUG: se permit doi pasageri cu acelasi ID
TEST(TesteZboruri, ReserveSeat_DuplicatePassengerId_ShouldBeRejectedButIsAccepted)
{
    resetSystem();
    // avem zborul 1
    flights[0].id = 1;
    strcpy(flights[0].destination, "Rome");
    flights[0].availableSeats = MAX_SEATS;
    for (int i = 0; i < MAX_SEATS; ++i) flights[0].seats[i] = 0;
    flightCount = 1;

    // primul pasager cu ID 10, loc 1
    prepareStdin("1\n1\n10\nAna\n");
    reserveSeat();

    // al doilea pasager cu ACELASI ID 10, loc 2
    prepareStdin("1\n2\n10\nMihai\n");
    reserveSeat();

    // Ideal: ar trebui refuzat al doilea pasager cu ID duplicat
    ASSERT_EQ(passengerCount, 1);  // In codul actual VA FI 2 => testul pica
}


//18
TEST(TesteZboruri, CancelReservation_FlightMissing_ShouldStillRemovePassengerButDoesNot)
{
    resetSystem();

    // Avem un pasager cu flightId 10, dar nu exista niciun zbor in lista
    passengers[0].id = 1;
    strcpy(passengers[0].name, "Ghost");
    passengers[0].flightId = 10;
    passengers[0].seatNumber = 5;
    passengerCount = 1;

    // flightCount ramane 0 => zborul "10" nu exista
    prepareStdin("1\n");  // Passenger ID = 1

    cancelReservation();

    // Așteptarea „ideală”: rezervarea pasagerului să fie anulată oricum
    ASSERT_EQ(passengerCount, 0);   // VA PICA: codul actual lasa passengerCount = 1
}


//19
TEST(TesteZboruri, ReserveSeat_PassengerNameWithSpaces_ShouldStoreFullNameButIsTruncated)
{
    resetSystem();

    // Pregătim un zbor valid
    flights[0].id = 1;
    strcpy(flights[0].destination, "Paris");
    flights[0].availableSeats = MAX_SEATS;
    for (int i = 0; i < MAX_SEATS; ++i) flights[0].seats[i] = 0;
    flightCount = 1;

    // FlightID=1, Seat=10, PassengerID=100, Name="Ana Popescu"
    prepareStdin("1\n10\n100\nAna Popescu\n");

    reserveSeat();

    ASSERT_EQ(passengerCount, 1);
    // Ne-am aștepta să se păstreze numele complet:
    ASSERT_STREQ(passengers[0].name, "Ana Popescu");   // VA PICA: in cod rămâne doar "Ana"
}
