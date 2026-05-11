#include "../headers/Recommendation.h"

Recommendation::Recommendation()
{
	book = NULL;
	similarityScore = 0.0;
}

Recommendation::Recommendation(Book* book,const double& similarityScore)
{
	this->book = book;
	this->similarityScore = similarityScore;
}

Recommendation::Recommendation(const Recommendation& r)
{
	book = r.book;
	similarityScore = r.similarityScore;
}

void Recommendation::setBook(Book* book)
{
	this->book = book;
}

void Recommendation::setSimilarityScore(const double& similarityScore)
{
	this->similarityScore = similarityScore;
}

Book* Recommendation::getBook() const
{
	return book;
}

double Recommendation::getSimilarityScore() const
{
	return similarityScore;
}

void Recommendation::display() const
{
	if(book == NULL)
	{
		return;
	}

	cout<<"Book Title: "<<book->getTitle()<<endl;

	if(book->getAuthor() != NULL)
	{
		cout<<"Author: "<<book->getAuthor()->getName()<<endl;
	}

	cout<<"Categories: ";
	vector<Category*> categories = book->getCategories();
	for(int i=0;i<categories.size();i++)
	{
		cout<<categories[i]->getName();
		if(i != categories.size()-1)
		{
			cout<<", ";
		}
	}
	cout<<endl;

	cout<<"Similarity Score: "<<similarityScore<<endl;
}