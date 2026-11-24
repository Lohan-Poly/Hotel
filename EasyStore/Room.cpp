#include "Room.h"

Room::Room(int number, const std::string& type, int price) : number_(number), type_(type), price_(price)
{
}

int Room::getNumber() const
{
	return number_;
}

const std::string& Room::getType() const
{
	return type_;
}

int Room::getPice() const
{
	return price_;
}

void Room::SetPrice(int new_price)
{
	price_ = new_price;
}