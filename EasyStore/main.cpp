#include<iostream>
#include"Date.h"
#include"Client.h"

int main() {
	Date date1(2027, 34, 24);
	Client client1("lt572030", "Lohan", "Therin");
	std::cout << "The Id of this client is : " << client1.getId() << " ,his firstname is : " << client1.getFirstname() << " ,and his lastname is : " << client1.getLastname() << std::endl;
	return 0;
}