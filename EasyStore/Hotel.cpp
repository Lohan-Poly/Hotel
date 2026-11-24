#include "Hotel.h"

Hotel::Hotel(const std::string& Id, const std::string& name, std::string city, std::vector<Room>& rooms) : Id_(Id), name_(name), city_(city), rooms_(rooms)
{
}

const std::string& Hotel::getId() const
{
	return Id_;
}

const std::string& Hotel::getName() const
{
	return name_;
}

const std::string& Hotel::getCity() const
{
	return city_;
}

const std::vector<Room>& Hotel::getRooms() const
{
	return rooms_;
}