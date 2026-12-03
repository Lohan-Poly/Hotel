#include "Hotel.h"

Hotel::Hotel(const std::string& Id, const std::string& name, std::string city) : Id_(Id), name_(name), city_(city)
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

bool Hotel::addRoom(const Room& room) {
	for (int i = 0; i < rooms_.size(); i++) {
		if (rooms_[i].getNumber() == room.getNumber())
		{
			return false;
		}
	}
	rooms_.push_back(room);
	return true;
}

bool Hotel::delRoom(int number) {
	for (int i = 0; i < rooms_.size(); i++) {
		if (rooms_[i].getNumber() == number)
		{
			rooms_.erase(rooms_.begin() + i);
			return true;
		}
	}
	return false;
}