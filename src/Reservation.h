#pragma once
#include"Date.h"
#include<string>

class Reservation
{
private:
	Date startdate_;
	int nights_;
	std::string HotelID_;
	int roomID_;
	std::string clientID_;
	double pricepernight_;
	double totalprice_;
	int number_;
public:
	Reservation(const Date& startdate, int nights, const std::string& hotelID, int roomID, const std::string& clientID, double pricepernight, int number = 0);
	int getNumber() const;
	const Date& getStartDate() const;
	int getNights() const;
	const std::string& getHotelID() const;
	int getRoomID() const;
	const std::string& getClientID() const;
	double getTotalPrice() const;
	bool setStartDate(const Date& date);
	bool setNights(int nights);
	double calculateTotalPrice();
};

