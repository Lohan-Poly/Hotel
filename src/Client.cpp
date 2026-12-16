#include<stdexcept>
#include "Client.h"

Client::Client(const std::string& Id, const std::string& firstname, const std::string& lastname) : Id_(Id), firstname_(firstname), lastname_(lastname) 
{
	if (Id.empty() || firstname.empty() || lastname.empty())
		throw std::invalid_argument("Invalid Client");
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
std::ostream& operator<<(std::ostream& os, const Client& client)
{
	os << "Client ID: " << client.getId() << " - " << client.getFirstname() << " " << client.getLastname();
	return os;
}
