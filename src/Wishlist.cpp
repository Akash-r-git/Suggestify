#include "../headers/Wishlist.h"

Wishlist::Wishlist()
{
}

void Wishlist::addBook(Book* book)
{
	if(book == NULL)
		return;

	for(int i=0;i<books.size();i++)
	{
		if(books[i] == book)
			return;
	}

	books.push_back(book);
}

void Wishlist::removeBook(Book* book)
{
	for(int i=0;i<books.size();i++)
	{
		if(books[i] == book)
		{
			books.erase(books.begin() + i);
			return;
		}
	}
}

vector<Book*> Wishlist::getBooks() const
{
	return books;
}

void Wishlist::displayWishlist() const
{
	if(books.empty())
	{
		cout<<"Wishlist is empty."<<endl;
		return;
	}

	cout<<"Wishlist Books:"<<endl;
	for(int i=0;i<books.size();i++)
	{
		cout<<"["<<i+1<<"] "<<books[i]->getTitle();

		if(books[i]->getAuthor() != NULL)
			cout<<" by "<<books[i]->getAuthor()->getName();

		cout<<endl;
	}
}