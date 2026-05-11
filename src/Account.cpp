#include"../headers/Account.h"

Account::Account()
{
	username = "";
	password = "";
	role = "";
}

Account::Account(string username,string password,string role)
{
	this->username = username;
	this->password = password;
	this->role = role;
}

void Account::setUsername(string username)
{
	this->username = username;
}

void Account::setPassword(string password)
{
	this->password = password;
}

void Account::setRole(string role)
{
	this->role = role;
}

string Account::getUsername() const
{
	return username;
}

string Account::getPassword() const
{
	return password;
}

string Account::getRole() const
{
	return role;
}