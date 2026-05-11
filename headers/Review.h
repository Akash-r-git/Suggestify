#ifndef REVIEW_H
#define REVIEW_H

#include<iostream>
#include<string>
using namespace std;

class Review
{
	private:
		string username;
		string bookId;
		int rating;
		string comment;

	public:
		Review();
		Review(string username,string bookId,int rating,string comment);

		void setUsername(string username);
		void setBookId(string bookId);
		void setRating(int rating);
		void setComment(string comment);

		string getUsername() const;
		string getBookId() const;
		int getRating() const;
		string getComment() const;

		void display() const;
};

#endif