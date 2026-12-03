#include<iostream>
#include"Date.h"
#include"Client.h"
#include"Room.h"
#include"Hotel.h"
#include"Reservation.h"

int main() {

//test program
/*	Date date1(2027, 34, 24);
	Client client1("lt572030", "Lohan", "Therin");
	std::cout << "The Id of this client is : " << client1.getId() << " ,his firstname is : " << client1.getFirstname() << " ,and his lastname is : " << client1.getLastname() << std::endl;
	Room room1(101, "Single", 100);
	std::cout << "The price of the room " << room1.getNumber() << " cost " << room1.getPice() << " euros per night" << std::endl;
	room1.SetPrice(150);
	std::cout << "The price of the room " << room1.getNumber() << " cost " << room1.getPice() << " euros per night" << std::endl;

	Hotel hotel1("H01", "Signiel", "Seoul");
	std::cout << "Hotel ID : " << hotel1.getId() << std::endl << "Hotel name : " << hotel1.getName() << std::endl << "Hotel city : " << hotel1.getCity() << std::endl;

	Room room2(102, "Double", 125);
	Room room3(103, "Suite", 210);

	hotel1.addRoom(room1);
	hotel1.addRoom(room2);
	hotel1.addRoom(room3);

	std::cout << "Number of rooms : " << hotel1.getRooms().size() << std::endl;

	std::cout << hotel1.addRoom(room1) << std::endl;

	hotel1.delRoom(102);

	std::cout << "Number of Rooms : " << hotel1.getRooms().size() << std::endl;

	for (int i = 0; i < hotel1.getRooms().size(); i++)
	{
		std::cout << hotel1.getRooms()[i].getNumber() << std::endl;
	}

	Date startDate(2026, 12, 10);
	Reservation reservation1(startDate, 5, hotel1.getId(), room1.getNumber(), client1.getId(), 100);

	std::cout << reservation1.getHotelID() << std::endl << reservation1.getRoomID() << std::endl << reservation1.getClientID() << std::endl << reservation1.getNights() << std::endl << reservation1.getTotalPrice() << std::endl;


	reservation1.setNights(7);
	std::cout << reservation1.getNights() << std::endl;
	reservation1.calculateTotalPrice();
	std::cout << reservation1.getTotalPrice() << std::endl;

	Date newDate(2026, 12, 20);
	reservation1.setStartDate(newDate);

	std::cout << reservation1.getStartDate().getYear() << std::endl << reservation1.getStartDate().getMonth() << std::endl << reservation1.getStartDate().getDay() << std::endl;
*/
//end of test program

//main program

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
	std::vector<Client> clients = {client1, client2, client3}
return 0;
}