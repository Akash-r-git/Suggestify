#ifndef READERPROFILE_H
#define READERPROFILE_H

#include<iostream>
#include<vector>
#include<string>
#include"Author.h"
#include"Category.h"
#include"Vector.h"
using namespace std;

class ReaderProfile
{
	private:
		vector<Author*> favouriteAuthors;
		vector<Category*> favouriteGenres;
		int readingLevel;
		int preferredBookLength;
		Vector userPreferenceVector;

	public:
		ReaderProfile();
		ReaderProfile(const vector<Author*>& favouriteAuthors,const vector<Category*>& favouriteGenres,const int& readingLevel,const int& preferredBookLength);
		ReaderProfile(const ReaderProfile& rp);

		void setFavouriteAuthors(const vector<Author*>& favouriteAuthors);
		void setFavouriteGenres(const vector<Category*>& favouriteGenres);
		void setReadingLevel(const int& readingLevel);
		void setPreferredBookLength(const int& preferredBookLength);
		void setUserPreferenceVector(const Vector& userPreferenceVector);

		void addFavouriteGenre(Category* favouriteGenre);
		void addFavouriteAuthor(Author* favouriteAuthor);
		void removeFavouriteAuthor(Author* favouriteAuthor);
		void removeFavouriteGenre(Category* favouriteGenre);

		vector<Author*> getFavouriteAuthors() const;
		vector<Category*> getFavouriteGenres() const;
		int getReadingLevel() const;
		int getPreferredBookLength() const;
		Vector getUserPreferenceVector() const;

		void display() const;
		void buildPreferenceVector();
};

#endif