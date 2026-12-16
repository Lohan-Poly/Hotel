#include<iostream>
#include"Date.h"
#include"Client.h"
#include"Room.h"
#include"Hotel.h"
#include"Reservation.h"

#include<sstream>
#include<cstdlib>

std::string readText(const std::string& message)
{
	std::string text;
	do {
		std::cout << message;
		if (!std::getline(std::cin, text))
			std::exit(0);
	} while (text.find_first_not_of(" \t") == std::string::npos);
	return text;
}

int readNumber(const std::string& message)
{
	int number;
	char extra;
	while (true) {
		std::istringstream input(readText(message));
		if (input >> number && !(input >> extra) && number > 0)
			return number;
		std::cout << "Enter a positive number." << std::endl;
	}
}

Date readDate()
{
	int year, month, day;
	char extra;
	while (true) {
		std::istringstream input(readText("Start date (year month day): "));
		if (input >> year >> month >> day && !(input >> extra)) {
			try {
				return Date(year, month, day);
			}
			catch (const std::invalid_argument&) {
				std::cout << "Invalid date." << std::endl;
			}
		}
		else
			std::cout << "Invalid date." << std::endl;
	}
}

std::string selectClient(std::vector<Client>& clients)
{
	std::string lastname = readText("Last name: ");
	for (std::size_t i = 0; i < clients.size(); i++) {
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
		for (std::size_t i = 0; i < clients.size(); i++) {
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
	long long start = date.getDayNumber();
	for (std::size_t i = 0; i < reservations.size(); i++) {
		const Reservation& r = reservations[i];
		if (r.getRoomID() == room && r.getNumber() != ignoredNumber) {
			long long otherStart = r.getStartDate().getDayNumber();
			// A room is free again on the day of departure.
			if (start < otherStart + r.getNights() && otherStart < start + nights)
				return false;
		}
	}
	return true;
}

void displayReservation(const Reservation& r)
{
	const Date& date = r.getStartDate();
	std::cout << "Reservation #" << r.getNumber() << " - Client: " << r.getClientID()
		<< " - Hotel: " << r.getHotelID() << " - Room: " << r.getRoomID() << std::endl;
	std::cout << "Start: " << date.getDay() << "/" << date.getMonth() << "/" << date.getYear()
		<< " - Nights: " << r.getNights() << " - Total: " << r.getTotalPrice() << " euros" << std::endl;
}

void displayReservations(const std::vector<Reservation>& reservations, const std::string& clientID = "")
{
	bool found = false;
	for (std::size_t i = 0; i < reservations.size(); i++) {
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
	for (std::size_t i = 0; i < reservations.size(); i++) {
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

	for (std::size_t i = 0; i < hotel.getRooms().size(); i++) {
		const Room& room = hotel.getRooms()[i];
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

	Reservation& r = reservations[index];
	displayReservation(r);
	Date date = readDate();
	int nights = readNumber("Number of nights: ");
	if (!isAvailable(reservations, r.getRoomID(), date, nights, number)) {
		std::cout << "Room unavailable. Reservation unchanged." << std::endl;
		return;
	}
	r.setStartDate(date);
	r.setNights(nights);
	displayReservation(r);
}

void cancelReservation(std::vector<Reservation>& reservations, int number)
{
	int index = findReservation(reservations, number);
	if (index != -1) {
		reservations.erase(reservations.begin() + index);
		std::cout << "Reservation cancelled." << std::endl;
	}
}


int main() {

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
	for (std::size_t i = 0; i < clients.size(); i++)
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
	return 0;
}
