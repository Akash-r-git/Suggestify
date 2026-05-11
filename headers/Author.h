#ifndef AUTHOR_H
#define AUTHOR_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Book;

class Author
{
private:
	string authorId;
	string name;
	vector<Book*> books;

public:
	Author();
	Author(string authorId, string name);

	void setAuthorId(string authorId);
	void setName(string name);

	string getAuthorId() const;
	string getName() const;

	void addBook(Book* book);
	void removeBook(Book* book);
	vector<Book*> getBooks() const;

	void displayAuthor() const;
};

#endif