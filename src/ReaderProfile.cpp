#include "../headers/ReaderProfile.h"

ReaderProfile::ReaderProfile()
{
	readingLevel = 0;
	preferredBookLength = 0;
}

ReaderProfile::ReaderProfile(const vector<Author*>& favouriteAuthors,const vector<Category*>& favouriteGenres,const int& readingLevel,const int& preferredBookLength)
{
	this->favouriteAuthors = favouriteAuthors;
	this->favouriteGenres = favouriteGenres;
	this->readingLevel = readingLevel;
	this->preferredBookLength = preferredBookLength;
	buildPreferenceVector();
}

ReaderProfile::ReaderProfile(const ReaderProfile& rp)
{
	favouriteAuthors = rp.favouriteAuthors;
	favouriteGenres = rp.favouriteGenres;
	readingLevel = rp.readingLevel;
	preferredBookLength = rp.preferredBookLength;
	userPreferenceVector = rp.userPreferenceVector;
}

void ReaderProfile::setFavouriteAuthors(const vector<Author*>& favouriteAuthors)
{
	this->favouriteAuthors = favouriteAuthors;
}

void ReaderProfile::setFavouriteGenres(const vector<Category*>& favouriteGenres)
{
	this->favouriteGenres = favouriteGenres;
}

void ReaderProfile::setReadingLevel(const int& readingLevel)
{
	this->readingLevel = readingLevel;
}

void ReaderProfile::setPreferredBookLength(const int& preferredBookLength)
{
	this->preferredBookLength = preferredBookLength;
}

void ReaderProfile::setUserPreferenceVector(const Vector& userPreferenceVector)
{
	this->userPreferenceVector = userPreferenceVector;
}

void ReaderProfile::addFavouriteGenre(Category* favouriteGenre)
{
	favouriteGenres.push_back(favouriteGenre);
}

void ReaderProfile::addFavouriteAuthor(Author* favouriteAuthor)
{
	favouriteAuthors.push_back(favouriteAuthor);
}

void ReaderProfile::removeFavouriteAuthor(Author* favouriteAuthor)
{
	for(int i=0;i<favouriteAuthors.size();i++)
	{
		if(favouriteAuthors[i] == favouriteAuthor)
		{
			favouriteAuthors.erase(favouriteAuthors.begin()+i);
			break;
		}
	}
}

void ReaderProfile::removeFavouriteGenre(Category* favouriteGenre)
{
	for(int i=0;i<favouriteGenres.size();i++)
	{
		if(favouriteGenres[i] == favouriteGenre)
		{
			favouriteGenres.erase(favouriteGenres.begin()+i);
			break;
		}
	}
}

vector<Author*> ReaderProfile::getFavouriteAuthors() const
{
	return favouriteAuthors;
}

vector<Category*> ReaderProfile::getFavouriteGenres() const
{
	return favouriteGenres;
}

int ReaderProfile::getReadingLevel() const
{
	return readingLevel;
}

int ReaderProfile::getPreferredBookLength() const
{
	return preferredBookLength;
}

Vector ReaderProfile::getUserPreferenceVector() const
{
	return userPreferenceVector;
}

void ReaderProfile::display() const
{
	cout<<"Reading Level: "<<readingLevel<<endl;
	cout<<"Preferred Book Length: "<<preferredBookLength<<endl;

	cout<<"Favourite Authors: ";
	for(int i=0;i<favouriteAuthors.size();i++)
	{
		cout<<favouriteAuthors[i]->getName()<<" ";
	}
	cout<<endl;

	cout<<"Favourite Genres: ";
	for(int i=0;i<favouriteGenres.size();i++)
	{
		cout<<favouriteGenres[i]->getName()<<" ";
	}
	cout<<endl;
}

void ReaderProfile::buildPreferenceVector()
{
	Vector temp;

	for(int i = 0; i < favouriteGenres.size(); i++)
	{
		string id = favouriteGenres[i]->getCategoryId();

		if(id.length() > 1)
		{
			int index = stoi(id.substr(1)) - 1;

			if(index >= 0 && index < GENRE)
			{
				temp.set(index,1);
			}
		}
	}

	userPreferenceVector = temp;
}