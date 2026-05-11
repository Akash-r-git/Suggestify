#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include <string>
#include "Account.h"
#include "DataManager.h"

using namespace std;

class Admin : public Account
{
	public:
		Admin();
		Admin(string username,string password);

		void viewBooks(DataManager& dm) const;
};

#endif