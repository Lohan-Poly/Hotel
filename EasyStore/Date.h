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
	bool isDate(int year, int month, int day);
public:
	Date(int year = 2026, int month = 1, int day = 1);
	int getYear() const;
	int getMonth() const;
	int getDay() const;

};

