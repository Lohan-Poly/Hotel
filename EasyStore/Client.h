#pragma once
#include<string>


class Client
{
private:
	std::string Id_;
	std::string firstname_;
	std::string lastname_;
public:
	Client(const std::string& Id, const std::string& firstname, const std::string& lastname);
	const std::string& getId() const;
	const std::string& getFirstname() const;
	const std::string& getLastname() const;
};

