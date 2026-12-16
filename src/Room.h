#pragma once
#include<string>
#include<iostream>

class Room
{
	private:
		int number_;
		std::string type_;
		int price_;
	public:
		Room(int number, const std::string& type, int price);
		int getNumber() const;
		const std::string& getType() const;
		int getPrice() const;
		void SetPrice(int new_price);
		friend std::ostream& operator<<(std::ostream& os, const Room& room);

};


