#include<iostream>
#include"Date.h"
#include"Client.h"
#include"Room.h"

int main() {

//test program
	Date date1(2027, 34, 24);
	Client client1("lt572030", "Lohan", "Therin");
	std::cout << "The Id of this client is : " << client1.getId() << " ,his firstname is : " << client1.getFirstname() << " ,and his lastname is : " << client1.getLastname() << std::endl;
	Room room1(101, "Single", 100);
	std::cout << "The price of the room " << room1.getNumber() << " cost " << room1.getPice() << " euros per night" << std::endl;
	room1.SetPrice(150);
	std::cout << "The price of the room " << room1.getNumber() << " cost " << room1.getPice() << " euros per night" << std::endl;
//end of test program

	return 0;
}