#ifndef CATEGORY_H
#define CATEGORY_H

#include<iostream>
#include<string>
using namespace std;

class Category
{
	private:
		string categoryId;
		string name;

	public:
		Category();
		Category(string categoryId,string name);

		void setCategoryId(string categoryId);
		void setName(string name);

		string getCategoryId() const;
		string getName() const;

		void display() const;
};

#endif