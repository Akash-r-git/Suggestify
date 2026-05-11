#include "../headers/Review.h"

Review::Review()
{
	username = "";
	bookId = "";
	rating = 0;
	comment = "";
}

Review::Review(string username,string bookId,int rating,string comment)
{
	this->username = username;
	this->bookId = bookId;
	this->rating = rating;
	this->comment = comment;
}

void Review::setUsername(string username)
{
	this->username = username;
}

void Review::setBookId(string bookId)
{
	this->bookId = bookId;
}

void Review::setRating(int rating)
{
	this->rating = rating;
}

void Review::setComment(string comment)
{
	this->comment = comment;
}

string Review::getUsername() const
{
	return username;
}

string Review::getBookId() const
{
	return bookId;
}

int Review::getRating() const
{
	return rating;
}

string Review::getComment() const
{
	return comment;
}

void Review::display() const
{
	cout<<"Username: "<<username<<endl;
	cout<<"Book ID: "<<bookId<<endl;
	cout<<"Rating: "<<rating<<endl;
	cout<<"Comment: "<<comment<<endl;
}