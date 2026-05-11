#ifndef BOOK_H
#define BOOK_H

#include<iostream>
#include<string>
#include<vector>
#include"Author.h"
#include"Category.h"
#include"Vector.h"

using namespace std;

class Book
{
	private:
		string bookId;
		string title;
		Author* author;
		vector<Category*> categories;
		double rating;
		Vector featureVector;
		int numberOfPages;
		int readingDifficultyLevel;

	public:
		Book();
		Book(string bookId,string title,Author* author,vector<Category*> categories,double rating);

		void setBookId(string bookId);
		void setTitle(string title);
		void setAuthor(Author* author);
		void setCategories(const vector<Category*>& categories);
		void setRating(double rating);
		void setFeatureVector(const Vector& featureVector);
		void setNumberOfPages(int numberOfPages);
		void setReadingDifficultyLevel(int readingDifficultyLevel);

		string getBookId() const;
		string getTitle() const;
		Author* getAuthor() const;
		vector<Category*> getCategories() const;
		double getRating() const;
		Vector getFeatureVector() const;
		int getNumberOfPages() const;
		int getReadingDifficultyLevel() const;

		void addCategory(Category* category);
		void displayBook() const;

		void buildFeatureVector();   // ✅ ADDED
};

#endif