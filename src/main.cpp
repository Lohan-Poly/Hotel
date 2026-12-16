#include<iostream>
#include"Date.h"
#include"Client.h"
#include"Room.h"
#include"Hotel.h"
#include"Reservation.h"

std::string readText(const std::string& message)
{
	std::string text;
	std::cout << message;
	std::cin >> text;
	if (text == "") throw std::invalid_argument("Empty input");
	return text;
}

int toNumber(const std::string& text)
{
	if (text == "" || text.size() > 9) return -1;

	int number = 0;
	for (int i = 0; i < (int)text.size(); i++) {
		if (text[i] < '0' || text[i] > '9') return -1;
		number = number * 10 + (text[i] - '0');
	}
	return number;
}

int readNumber(const std::string& message)
{
	int number;
	do {
		std::string text = readText(message);
		number = toNumber(text);
		if (number < 1) std::cout << "Invalid number." << std::endl;
	} while (number < 1);
	return number;
}

Date readDate()
{
	while (true) {
		std::string year, month, day;
		std::cout << "Start date (year month day): ";
		std::cin >> year >> month >> day;
		if (day == "") throw std::invalid_argument("Incomplete date");
		try {
			return Date(toNumber(year), toNumber(month), toNumber(day));
		}
		catch (const std::invalid_argument&) {
			std::cout << "Invalid date." << std::endl;
		}
	}
}

std::string selectClient(std::vector<Client>& clients)
{
	std::string lastname = readText("Last name: ");
	for (int i = 0; i < (int)clients.size(); i++) {
		if (clients[i].getLastname() == lastname) {
			std::cout << clients[i] << std::endl;
			return clients[i].getId();
		}
	}

	std::string firstname = readText("New client - First name: ");
	std::string id;
	bool exists;
	do {
		id = readText("Client ID: ");
		exists = false;
		for (int i = 0; i < (int)clients.size(); i++) {
			if (clients[i].getId() == id) {
				exists = true;
				std::cout << "ID already used." << std::endl;
			}
		}
	} while (exists);

	Client client(id, firstname, lastname);
	clients.push_back(client);
	std::cout << client << std::endl;
	return id;
}

bool isAvailable(const std::vector<Reservation>& reservations, int room, const Date& date, int nights, int ignoredNumber = 0)
{
	double arrival = date.getDayNumber();
	double departure = arrival + nights;

	for (int i = 0; i < (int)reservations.size(); i++) {
		if (reservations[i].getRoomID() == room && reservations[i].getNumber() != ignoredNumber) {
			double otherArrival = reservations[i].getStartDate().getDayNumber();
			double otherDeparture = otherArrival + reservations[i].getNights();

			if (arrival < otherDeparture && departure > otherArrival)
				return false;
		}
	}
	return true;
}

void displayReservation(const Reservation& reservation)
{
	Date date = reservation.getStartDate();
	std::cout << "Reservation #" << reservation.getNumber() << " - Client: " << reservation.getClientID()
		<< " - Hotel: " << reservation.getHotelID() << " - Room: " << reservation.getRoomID() << std::endl;
	std::cout << "Start: " << date.getDay() << "/" << date.getMonth() << "/" << date.getYear()
		<< " - Nights: " << reservation.getNights() << " - Total: " << reservation.getTotalPrice() << " euros" << std::endl;
}

void displayReservations(const std::vector<Reservation>& reservations, const std::string& clientID = "")
{
	bool found = false;
	for (int i = 0; i < (int)reservations.size(); i++) {
		if (clientID.empty() || reservations[i].getClientID() == clientID) {
			displayReservation(reservations[i]);
			found = true;
		}
	}
	if (!found)
		std::cout << "No reservations found." << std::endl;
}

int findReservation(const std::vector<Reservation>& reservations, int number)
{
	for (int i = 0; i < (int)reservations.size(); i++) {
		if (reservations[i].getNumber() == number)
			return i;
	}
	std::cout << "Reservation not found." << std::endl;
	return -1;
}

void displayReservation(const std::vector<Reservation>& reservations, int number)
{
	int index = findReservation(reservations, number);
	if (index != -1)
		displayReservation(reservations[index]);
}

bool createReservation(const Hotel& hotel, std::vector<Client>& clients, std::vector<Reservation>& reservations, int number)
{
	std::string clientID = selectClient(clients);
	Date date = readDate();
	int nights = readNumber("Number of nights: ");
	std::string type = readText("Room type (Single, Double, Suite): ");
	while (type != "Single" && type != "Double" && type != "Suite")
		type = readText("Invalid type. Enter Single, Double or Suite: ");

	for (int i = 0; i < (int)hotel.getRooms().size(); i++) {
		Room room = hotel.getRooms()[i];
		if (room.getType() == type && isAvailable(reservations, room.getNumber(), date, nights)) {
			std::cout << room;
			Reservation reservation(date, nights, hotel.getId(), room.getNumber(), clientID, room.getPrice(), number);
			reservations.push_back(reservation);
			displayReservation(reservation);
			return true;
		}
	}
	std::cout << "No room available for this stay." << std::endl;
	return false;
}

void modifyReservation(std::vector<Reservation>& reservations, int number)
{
	int index = findReservation(reservations, number);
	if (index == -1) return;

	displayReservation(reservations[index]);
	Date date = readDate();
	int nights = readNumber("Number of nights: ");
	if (!isAvailable(reservations, reservations[index].getRoomID(), date, nights, number)) {
		std::cout << "Room unavailable. Reservation unchanged." << std::endl;
		return;
	}
	reservations[index].setStartDate(date);
	reservations[index].setNights(nights);
	displayReservation(reservations[index]);
}

void cancelReservation(std::vector<Reservation>& reservations, int number)
{
	int index = findReservation(reservations, number);
	if (index != -1) {
		reservations.erase(reservations.begin() + index);
		std::cout << "Reservation cancelled." << std::endl;
	}
}


void hotelMenu() {

	Room room1(1, "Single", 100);
	Room room2(2, "Single", 100);
	Room room3(3, "Single", 100);
	Room room4(4, "Double", 125);
	Room room5(5, "Double", 125);
	Room room6(6, "Double", 125);
	Room room7(7, "Double", 125);
	Room room8(8, "Double", 125);
	Room room9(9, "Suite", 210);
	Room room10(10, "Suite", 210);

	Hotel hotel1("H01", "Signiel", "Seoul");
	hotel1.addRoom(room1);
	hotel1.addRoom(room2);
	hotel1.addRoom(room3);
	hotel1.addRoom(room4);
	hotel1.addRoom(room5);
	hotel1.addRoom(room6);
	hotel1.addRoom(room7);
	hotel1.addRoom(room8);
	hotel1.addRoom(room9);
	hotel1.addRoom(room10);

	std::cout << hotel1 << std::endl;

	Client client1("lt572030", "Lohan", "Therin");
	Client client2("H4520", "Hugo", "Lapierre");
	Client client3("V8932", "Victor", "calpere");
	std::vector<Client> clients = {client1, client2, client3};
	for (int i = 0; i < (int)clients.size(); i++)
		std::cout << clients[i] << std::endl;

	std::vector<Reservation> reservations;
	int nextNumber = 1;
	int choice;
	do {
		std::cout << "\n1. New reservation\n2. All reservations\n3. Find by number\n4. Find by client ID"
			<< "\n5. Modify reservation\n6. Cancel reservation\n7. Quit" << std::endl;
		choice = readNumber("Choice: ");
		switch (choice) {
		case 1:
			if (createReservation(hotel1, clients, reservations, nextNumber))
				nextNumber++;
			break;
		case 2:
			displayReservations(reservations);
			break;
		case 3:
			displayReservation(reservations, readNumber("Reservation number: "));
			break;
		case 4:
			displayReservations(reservations, readText("Client ID: "));
			break;
		case 5:
			modifyReservation(reservations, readNumber("Reservation number: "));
			break;
		case 6:
			cancelReservation(reservations, readNumber("Reservation number: "));
			break;
		case 7:
			break;
		default:
			std::cout << "Invalid choice." << std::endl;
		}
	} while (choice != 7);
}

int main()
{
	try {
		hotelMenu();
	}
	catch (const std::invalid_argument&) {
		std::cout << "Invalid input." << std::endl;
	}
	return 0;
}
