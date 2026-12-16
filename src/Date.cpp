#include "Date.h"

bool isLeapYear(int year)
{
	return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

int daysInMonth(int year, int month)
{
	if (month == 2) {
		if (isLeapYear(year)) return 29;
		return 28;
	}
	if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
	return 31;
}

int Date::getDayNumber() const
{
	int days = day_;
	for (int year = 1; year < year_; year++) {
		days += 365;
		if (isLeapYear(year)) days++;
	}
	for (int month = 1; month < month_; month++)
		days += daysInMonth(year_, month);

	return days;
}

bool Date::isDate() const {
	if (year_ < 1 || year_ > 9999) return false;
	if (month_ < 1 || month_ > 12) return false;
	return day_ >= 1 && day_ <= daysInMonth(year_, month_);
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