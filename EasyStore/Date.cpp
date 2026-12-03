#include "Date.h"

bool Date::isDate() const {
	if ((day_ < 1) || (day_ > 31)) return false;
	if ((month_ < 1) || (month_ > 12)) return false;
	if ((month_ == 2) && (day_ > 28)) return false;
	if (((month_ == 4) || (month_ == 6) || (month_ == 9) || (month_ == 11)) && (day_ > 30)) return false;
	if (year_ < 2026) return false;
	return true;
}

Date::Date(int year, int month, int day) : year_(year), month_(month), day_(day)
{
	if (!isDate()) {
		//throw std::invalid_argument("Invalid date: " + std::to_string(month) + "/" + std::to_string(day));
		std::cout<<"ereur, date invalide" << std::endl;
	}
}

int Date::getDay() const {
	return day_;
}

int Date::getMonth() const {
	return month_;
}

int Date::getYear() const {
	return year_;
}