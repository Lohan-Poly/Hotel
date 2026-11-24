#include "Date.h"

bool Date::isDate(int year, int month, int day) {
	if ((day < 1) || (day > 31)) return false;
	if ((month < 1) || (month > 12)) return false;
	if ((month == 2) && (day > 28)) return false;
	if (((month == 4) || (month == 6) || (month == 9) || (month == 11)) && (day > 30)) return false;
	if (year < 2026) return false;
	return true;
}

Date::Date(int year, int month, int day) : year_(year), month_(month), day_(day)
{
	if (!isDate(year, month, day)) {
		//throw std::invalid_argument("Invalid date: " + std::to_string(month) + "/" + std::to_string(day));
		std::cout << "ereur, date invalide" << std::endl;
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