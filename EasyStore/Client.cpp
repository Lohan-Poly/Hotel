#include "Client.h"

Client::Client(const std::string& Id, const std::string& firstname, const std::string& lastname) : Id_(Id), firstname_(firstname), lastname_(lastname) 
{
}

const std::string& Client::getId() const
{
	return Id_;
}

const std::string& Client::getFirstname() const
{
	return firstname_;
}

const std::string& Client::getLastname() const
{
	return lastname_;
}