#include<stdexcept>
#include "Hotel.h"
#include"Room.h"

Hotel::Hotel(const std::string& Id, const std::string& name, std::string city) : Id_(Id), name_(name), city_(city)
{
	if (Id.empty() || name.empty() || city.empty())
		throw std::invalid_argument("Invalid Hotel");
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

bool Hotel::addRoom(const Room& room) {
	for (int i = 0; i < (int)rooms_.size(); i++) {
		if (rooms_[i].getNumber() == room.getNumber())
		{
			return false;
		}
	}
	rooms_.push_back(room);
	return true;
}

bool Hotel::delRoom(int number) {
	for (int i = 0; i < (int)rooms_.size(); i++) {
		if (rooms_[i].getNumber() == number)
		{
			rooms_.erase(rooms_.begin() + i);
			return true;
		}
	}
	return false;
}

std::ostream& operator<<(std::ostream& os, const Hotel& hotel)
{
	os << "Hotel ID: " << hotel.getId() << std::endl << "Hotel name :" << hotel.getName() << std::endl << "Hotel city :" << hotel.getCity() << std::endl << "Number of rooms :" << hotel.getRooms().size() << std::endl;
	for (int i = 0; i < (int)hotel.getRooms().size(); i++)
	{
		os << hotel.getRooms()[i] << std::endl;
	}
	return os;
}