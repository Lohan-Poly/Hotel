#pragma once
#include<stdexcept>
#include<string>
#include<iostream>

class Date
{
private:
	int day_;
	int month_;
	int year_;
public:
	Date(int year = 2026, int month = 1, int day = 1);
	bool isDate() const;
	long long getDayNumber() const;
	int getYear() const;
	int getMonth() const;
	int getDay() const;

};

