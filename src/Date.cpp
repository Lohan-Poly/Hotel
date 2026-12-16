#include "Date.h"

bool isLeapYear(int year)
{
	return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

// Count days from the beginning of year 1 to compare stays across months and years.
long long Date::getDayNumber() const
{
	int daysBeforeMonth[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
	long long years = year_ - 1;
	long long days = 365 * years + years / 4 - years / 100 + years / 400;
	if (month_ > 2 && isLeapYear(year_))
		days++;
	return days + daysBeforeMonth[month_ - 1] + day_;
}

bool Date::isDate() const {
	if ((day_ < 1) || (day_ > 31)) return false;
	if ((month_ < 1) || (month_ > 12)) return false;
	if (month_ == 2 && day_ > 28 + isLeapYear(year_)) return false;
	if (((month_ == 4) || (month_ == 6) || (month_ == 9) || (month_ == 11)) && (day_ > 30)) return false;
	if (year_ < 1) return false;
	return true;
}

Date::Date(int year, int month, int day) : day_(day), month_(month), year_(year)
{
	if (!isDate()) throw std::invalid_argument("Invalid date");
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