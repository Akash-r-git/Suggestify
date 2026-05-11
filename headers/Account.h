#ifndef ACCOUNT_H
#define ACCOUNT_H

#include<iostream>
#include<string>
using namespace std;

class Account
{
	private:
		string username;
		string password;
		string role;

	public:
		Account();
		Account(string username,string password,string role);

		void setUsername(string username);
		void setPassword(string password);
		void setRole(string role);

		string getUsername() const;
		string getPassword() const;
		string getRole() const;
};

#endif