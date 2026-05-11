#ifndef RECOMMENDATION_H
#define RECOMMENDATION_H

#include<iostream>
#include"Book.h"
using namespace std;

class Recommendation
{
	private:
		Book* book;
		double similarityScore;

	public:
		Recommendation();
		Recommendation(Book* book,const double& similarityScore);
		Recommendation(const Recommendation& r);

		void setBook(Book* book);
		void setSimilarityScore(const double& similarityScore);

		Book* getBook() const;
		double getSimilarityScore() const;

		void display() const;
};

#endif