#include "Reservation.h"


double Reservation::calculateTotalPrice() {
	return totalprice_ = nights_ * pricepernight_;
}


Reservation::Reservation(const Date& startdate, int nights, const std::string& hotelID, int roomID, const std::string& clientID, double pricepernight) 
	: startdate_(startdate), nights_(nights), HotelID_(hotelID), roomID_(roomID), clientID_(clientID), pricepernight_(pricepernight), totalprice_(0.0)
{
	if ((startdate.isDate() == false) || nights < +0 || pricepernight <= 0 || hotelID.empty() || clientID.empty())
		std::cout << "erreur, données non valide" << std::endl;
	else
		totalprice_ = calculateTotalPrice();
}

const Date& Reservation::getStartDate() const {
	return startdate_;
}

int Reservation::getNights() const {
	return nights_;
}

const std::string& Reservation::getHotelID() const {
	return HotelID_;
}

int Reservation::getRoomID() const {
	return roomID_;
}

const std::string& Reservation::getClientID() const {
	return clientID_;
}

double Reservation::getTotalPrice() const {
	return totalprice_;
}

bool Reservation::setStartDate(const Date& date)
{
	if (date.isDate() == false)
	{
		std::cout << "date de changment de reservation est invalide" << std::endl;
		return 0;
	}
	startdate_ = date;
	return 1;
}

bool Reservation::setNights(int nights)
{
	if (nights <= 0)
	{
		std::cout << "Le nombre de nuits doit etre superieur à 0 " << std::endl;
		return 0;
	}
	nights_ = nights;
	return 1;
}