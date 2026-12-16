#include<stdexcept>
#include "Room.h"

Room::Room(int number, const std::string& type, int price) : number_(number), type_(type), price_(price)
{
	if (number <= 0 || type.empty() || price <= 0)
		throw std::invalid_argument("Invalid Room");
}

int Room::getNumber() const
{
	return number_;
}

const std::string& Room::getType() const
{
	return type_;
}

int Room::getPrice() const
{
	return price_;
}

void Room::SetPrice(int new_price)
{
	if (new_price <= 0) throw std::invalid_argument("Invalid price");
	price_ = new_price;
}

std::ostream& operator<<(std::ostream& os, const Room& room)
{
	os << "Room number: " << room.getNumber() << std::endl << "Room type: " << room.getType() << std::endl << "Room price: " << room.getPrice() << std::endl;
	return os;
}