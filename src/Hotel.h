#pragma once
#include<string>
#include<vector>
#include"Room.h"


class Hotel
{
	private:
		std::string Id_;
		std::string name_;
		std::string city_;
		std::vector<Room> rooms_;
	public:
		Hotel(const std::string& Id, const std::string& name, std::string city);
		const std::string& getId() const;
		const std::string& getName() const;
		const std::string& getCity() const;
		const std::vector<Room>& getRooms() const;
		bool addRoom(const Room& room);
		bool delRoom(int number);

		friend std::ostream& operator<<(std::ostream& os, const Hotel& hotel);
};



