#ifndef WISHLIST_H
#define WISHLIST_H

#include <iostream>
#include <vector>
#include "Book.h"

using namespace std;

class Wishlist
{
	private:
		vector<Book*> books;

	public:
		Wishlist();

		void addBook(Book* book);
		void removeBook(Book* book);

		vector<Book*> getBooks() const;

		void displayWishlist() const;
};

#endif