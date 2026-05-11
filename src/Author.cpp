#include "../headers/Author.h"
#include "../headers/Book.h"

Author::Author()
{
	authorId = "";
	name = "";
}

Author::Author(string authorId, string name)
{
	this->authorId = authorId;
	this->name = name;
}

void Author::setAuthorId(string authorId)
{
	this->authorId = authorId;
}

void Author::setName(string name)
{
	this->name = name;
}

string Author::getAuthorId() const
{
	return authorId;
}

string Author::getName() const
{
	return name;
}

void Author::addBook(Book* book)
{
	if(book == NULL)
		return;

	for(int i=0;i<(int)books.size();i++)
	{
		if(books[i] == book)
			return;
	}

	books.push_back(book);
}

void Author::removeBook(Book* book)
{
	if(book == NULL)
		return;

	for(int i=0;i<(int)books.size();i++)
	{
		if(books[i] == book)
		{
			books.erase(books.begin() + i);
			return;
		}
	}
}

vector<Book*> Author::getBooks() const
{
	return books;
}

void Author::displayAuthor() const
{
	cout<<"Author ID: "<<authorId<<endl;
	cout<<"Name: "<<name<<endl;
	cout<<"Books Written: "<<books.size()<<endl;
}