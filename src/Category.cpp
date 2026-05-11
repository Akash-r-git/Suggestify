#include "../headers/Category.h"

Category::Category()
{
	categoryId = "";
	name = "";
}

Category::Category(string categoryId,string name)
{
	this->categoryId = categoryId;
	this->name = name;
}

void Category::setCategoryId(string categoryId)
{
	this->categoryId = categoryId;
}

void Category::setName(string name)
{
	this->name = name;
}

string Category::getCategoryId() const
{
	return categoryId;
}

string Category::getName() const
{
	return name;
}

void Category::display() const
{
	cout<<"Category ID: "<<categoryId<<endl;
	cout<<"Name: "<<name<<endl;
}