#include"../headers/Book.h"

Book::Book()
{
	bookId = "";
	title = "";
	author = NULL;
	rating = 0.0;
	numberOfPages = 0;
	readingDifficultyLevel = 1;
}

Book::Book(string bookId,string title,Author* author,vector<Category*> categories,double rating)
{
	this->bookId = bookId;
	this->title = title;
	this->author = author;
	this->categories = categories;
	this->rating = rating;
	numberOfPages = 0;
	readingDifficultyLevel = 1;
}

void Book::setBookId(string bookId)
{
	this->bookId = bookId;
}

void Book::setTitle(string title)
{
	this->title = title;
}

void Book::setAuthor(Author* author)
{
	this->author = author;
}

void Book::setCategories(const vector<Category*>& categories)
{
	this->categories = categories;
}

void Book::setRating(double rating)
{
	this->rating = rating;
}

void Book::setFeatureVector(const Vector& featureVector)
{
	this->featureVector = featureVector;
}

void Book::setNumberOfPages(int numberOfPages)
{
	this->numberOfPages = numberOfPages;
}

void Book::setReadingDifficultyLevel(int readingDifficultyLevel)
{
	this->readingDifficultyLevel = readingDifficultyLevel;
}

string Book::getBookId() const
{
	return bookId;
}

string Book::getTitle() const
{
	return title;
}

Author* Book::getAuthor() const
{
	return author;
}

vector<Category*> Book::getCategories() const
{
	return categories;
}

double Book::getRating() const
{
	return rating;
}

Vector Book::getFeatureVector() const
{
	return featureVector;
}

int Book::getNumberOfPages() const
{
	return numberOfPages;
}

int Book::getReadingDifficultyLevel() const
{
	return readingDifficultyLevel;
}

void Book::addCategory(Category* category)
{
	categories.push_back(category);
}

void Book::displayBook() const
{
	cout<<"Book ID: "<<bookId<<endl;
	cout<<"Title: "<<title<<endl;

	if(author != NULL)
		cout<<"Author: "<<author->getName()<<endl;
	else
		cout<<"Author: N/A"<<endl;

	cout<<"Rating: "<<rating<<endl;
	cout<<"Pages: "<<numberOfPages<<endl;
	cout<<"Difficulty Level: "<<readingDifficultyLevel<<endl;

	cout<<"Categories: ";
	for(int i=0;i<categories.size();i++)
	{
		cout<<categories[i]->getName();
		if(i != categories.size()-1)
			cout<<", ";
	}
	cout<<endl;
}

void Book::buildFeatureVector()
{
	Vector temp;

	for(int i = 0; i < categories.size(); i++)
	{
		string id = categories[i]->getCategoryId();

		if(id.length() > 1)
		{
			int index = stoi(id.substr(1)) - 1;

			if(index >= 0 && index < GENRE)
			{
				temp.set(index,1);
			}
		}
	}

	featureVector = temp;
}