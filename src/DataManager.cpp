#include "../headers/DataManager.h"
#include <fstream>
#include <sstream>
#include <cstdio>

DataManager::DataManager()
{
}

DataManager::~DataManager()
{
	for(int i=0;i<(int)authors.size();i++)
		delete authors[i];

	for(int i=0;i<(int)categories.size();i++)
		delete categories[i];

	for(int i=0;i<(int)books.size();i++)
		delete books[i];
}

// ---------- GETTERS ----------
vector<Author*>& DataManager::getAuthors()
{
	return authors;
}

vector<Category*>& DataManager::getCategories()
{
	return categories;
}

vector<Book*>& DataManager::getBooks()
{
	return books;
}

vector<Review>& DataManager::getReviews()
{
	return reviews;
}

// ---------- FIND HELPERS ----------
Author* DataManager::findAuthorById(const string& authorId)
{
	for(int i=0;i<(int)authors.size();i++)
	{
		if(authors[i]->getAuthorId() == authorId)
			return authors[i];
	}
	return NULL;
}

Category* DataManager::findCategoryById(const string& categoryId)
{
	for(int i=0;i<(int)categories.size();i++)
	{
		if(categories[i]->getCategoryId() == categoryId)
			return categories[i];
	}
	return NULL;
}

// ---------- LOAD AUTHORS ----------
void DataManager::loadAuthors(const string& filename)
{
	ifstream fin(filename.c_str());
	if(!fin)
	{
		ofstream fout(filename.c_str());
		if(fout)
			fout<<"authorId,name\n";
		return;
	}

	string line;
	getline(fin, line);

	while(getline(fin, line))
	{
		if(line.empty()) continue;

		stringstream ss(line);
		string authorId, name;

		getline(ss, authorId, ',');
		getline(ss, name);

		if(authorId.empty()) continue;

		Author* author = new Author(authorId, name);
		authors.push_back(author);
	}

	fin.close();
}

// ---------- LOAD CATEGORIES ----------
void DataManager::loadCategories(const string& filename)
{
	ifstream fin(filename.c_str());
	if(!fin)
	{
		ofstream fout(filename.c_str());
		if(fout)
			fout<<"categoryId,name\n";
		return;
	}

	string line;
	getline(fin, line);

	while(getline(fin, line))
	{
		if(line.empty()) continue;

		stringstream ss(line);
		string categoryId, name;

		getline(ss, categoryId, ',');
		getline(ss, name);

		if(categoryId.empty()) continue;

		Category* category = new Category(categoryId, name);
		categories.push_back(category);
	}

	fin.close();
}

// ---------- LOAD BOOKS ----------
void DataManager::loadBooks(const string& filename)
{
	ifstream fin(filename.c_str());
	if(!fin)
	{
		ofstream fout(filename.c_str());
		if(fout)
			fout<<"bookId,title,authorId,categories,rating,pages,difficulty\n";
		return;
	}

	string line;
	getline(fin, line);

	while(getline(fin, line))
	{
		if(line.empty()) continue;

		stringstream ss(line);

		string bookId, title, authorId, categoriesStr, ratingStr, pagesStr, difficultyStr;

		getline(ss, bookId, ',');
		getline(ss, title, ',');
		getline(ss, authorId, ',');
		getline(ss, categoriesStr, ',');
		getline(ss, ratingStr, ',');
		getline(ss, pagesStr, ',');
		getline(ss, difficultyStr);

		while(!categoriesStr.empty() && (categoriesStr.back() == '\r' || categoriesStr.back() == ' '))
			categoriesStr.erase(categoriesStr.size()-1);

		Author* author = findAuthorById(authorId);

		vector<Category*> bookCategories;
		stringstream catStream(categoriesStr);
		string catId;

		while(getline(catStream, catId, '|'))
		{
			while(!catId.empty() && catId[0] == ' ')
				catId.erase(0,1);

			while(!catId.empty() && (catId.back() == '\r' || catId.back() == ' '))
				catId.erase(catId.size()-1);

			Category* category = findCategoryById(catId);

			if(category != NULL)
				bookCategories.push_back(category);
		}

		double rating = 0.0;
		if(!ratingStr.empty())
			rating = stod(ratingStr);

		int pages = 0;
		if(!pagesStr.empty())
			pages = stoi(pagesStr);

		int difficulty = 1;
		if(!difficultyStr.empty())
			difficulty = stoi(difficultyStr);

		Book* book = new Book(bookId, title, author, bookCategories, rating);

		book->setNumberOfPages(pages);
		book->setReadingDifficultyLevel(difficulty);

		books.push_back(book);

		if(author != NULL)
			author->addBook(book);

		book->buildFeatureVector();
	}

	fin.close();
}

// ---------- LOAD REVIEWS ----------
void DataManager::loadReviews(const string& filename)
{
	ifstream fin(filename.c_str());
	if(!fin)
	{
		ofstream fout(filename.c_str());
		if(fout)
			fout<<"username,bookId,rating,comment\n";
		return;
	}

	string line;
	getline(fin, line);

	while(getline(fin, line))
	{
		if(line.empty()) continue;

		stringstream ss(line);
		string userName, bookId, ratingStr, comment;

		getline(ss, userName, ',');
		getline(ss, bookId, ',');
		getline(ss, ratingStr, ',');
		getline(ss, comment);

		double rating = 0.0;
		if(!ratingStr.empty())
			rating = stod(ratingStr);

		Review review(userName, bookId, rating, comment);
		reviews.push_back(review);
	}

	fin.close();
}

// ---------- LOAD USERS ----------
void DataManager::loadUsers(const string& filename, vector<User>& users)
{
	ifstream fin(filename.c_str());

	if(!fin)
	{
		ofstream fout(filename.c_str());
		fout<<"username,password,name,readingLevel,preferredBookLength,role\n";
		fout.close();
		return;
	}

	users.clear();

	string line;
	getline(fin, line);

	while(getline(fin, line))
	{
		if(line.empty()) continue;

		stringstream ss(line);

		string username, password, name, readingLevelStr, preferredLengthStr, role;

		getline(ss, username, ',');
		getline(ss, password, ',');
		getline(ss, name, ',');
		getline(ss, readingLevelStr, ',');
		getline(ss, preferredLengthStr, ',');
		getline(ss, role);

		while(!role.empty() && (role.back() == '\r' || role.back() == ' '))
			role.pop_back();

		int readingLevel = 0;
		if(!readingLevelStr.empty())
			readingLevel = stoi(readingLevelStr);

		int preferredLength = 0;
		if(!preferredLengthStr.empty())
			preferredLength = stoi(preferredLengthStr);

		vector<Author*> favAuthors;
		vector<Category*> favGenres;

		ReaderProfile profile(favAuthors, favGenres, readingLevel, preferredLength);
		RecommendationHistory history;
		Wishlist wishlist;

		if(role != "admin")
		{
			User user(username, password, profile, history, wishlist);
			user.setName(name);
			users.push_back(user);
		}
	}

	fin.close();
}

// ---------- SAVE USERS ----------
void DataManager::saveUsers(const string& filename, const vector<User>& users)
{
	vector<string> adminLines;

	{
		ifstream fin(filename.c_str());
		if(fin)
		{
			string line;
			getline(fin, line);

			while(getline(fin, line))
			{
				if(line.empty()) continue;

				stringstream ss(line);
				string username, password, name, readingLevelStr, preferredLengthStr, role;

				getline(ss, username, ',');
				getline(ss, password, ',');
				getline(ss, name, ',');
				getline(ss, readingLevelStr, ',');
				getline(ss, preferredLengthStr, ',');
				getline(ss, role);

				while(!role.empty() && (role.back() == '\r' || role.back() == ' '))
					role.pop_back();

				if(role == "admin")
					adminLines.push_back(line);
			}

			fin.close();
		}
	}

	ofstream fout(filename.c_str());

	if(!fout)
	{
		cout<<"Could not open "<<filename<<endl;
		return;
	}

	fout<<"username,password,name,readingLevel,preferredBookLength,role\n";

	for(int i=0;i<(int)users.size();i++)
	{
		fout
			<< users[i].getUsername() << ","
			<< users[i].getPassword() << ","
			<< users[i].getName() << ","
			<< users[i].getProfile().getReadingLevel() << ","
			<< users[i].getProfile().getPreferredBookLength() << ","
			<< "user\n";
	}

	for(int i=0;i<(int)adminLines.size();i++)
	{
		fout<<adminLines[i]<<endl;
	}

	fout.close();
}

// ---------- CHECK USERNAME ----------
bool DataManager::usernameExists(const vector<User>& users, const string& username) const
{
	for(int i=0;i<(int)users.size();i++)
	{
		if(users[i].getUsername() == username)
			return true;
	}
	return false;
}

// ---------- ADD REVIEW ----------
void DataManager::addReviewToFile(const Review& review)
{
	ifstream fin("data/review.csv");
	bool fileExists = fin.good();
	fin.close();

	ofstream fout("data/review.csv", ios::app);

	if(!fout)
	{
		cout<<"Could not open review.csv"<<endl;
		return;
	}

	if(!fileExists)
	{
		fout<<"username,bookId,rating,comment\n";
	}

	fout
		<< review.getUsername() << ","
		<< review.getBookId() << ","
		<< review.getRating() << ","
		<< review.getComment() << endl;

	fout.close();
}

// ---------- UPDATE BOOK RATING ----------
void DataManager::updateBookRating(const string& bookId)
{
	double total = 0.0;
	int count = 0;

	for(int i=0;i<(int)reviews.size();i++)
	{
		if(reviews[i].getBookId() == bookId)
		{
			total += reviews[i].getRating();
			count++;
		}
	}

	double avg = (count == 0) ? 0.0 : total / count;

	for(int i=0;i<(int)books.size();i++)
	{
		if(books[i]->getBookId() == bookId)
		{
			books[i]->setRating(avg);
			break;
		}
	}

	ofstream fout("data/book.csv");
	if(!fout)
	{
		cout<<"Could not open book.csv"<<endl;
		return;
	}

	fout<<"bookId,title,authorId,categories,rating,pages,difficulty\n";

	for(int i=0;i<(int)books.size();i++)
	{
		string catStr = "";
		vector<Category*> cats = books[i]->getCategories();

		for(int j=0;j<(int)cats.size();j++)
		{
			catStr += cats[j]->getCategoryId();
			if(j != (int)cats.size()-1)
				catStr += "|";
		}

		fout
			<< books[i]->getBookId() << ","
			<< books[i]->getTitle() << ","
			<< (books[i]->getAuthor() ? books[i]->getAuthor()->getAuthorId() : "") << ","
			<< catStr << ","
			<< books[i]->getRating() << ","
			<< books[i]->getNumberOfPages() << ","
			<< books[i]->getReadingDifficultyLevel()
			<< endl;
	}

	fout.close();
}

// ---------- ADD AUTHOR ----------
void DataManager::addAuthorToFile(Author* author)
{
	if(author == NULL)
		return;

	ifstream fin("data/author.csv");
	bool fileExists = fin.good();
	fin.close();

	ofstream fout("data/author.csv", ios::app);
	if(!fout)
		return;

	if(!fileExists)
	{
		fout<<"authorId,name\n";
	}

	fout << author->getAuthorId() << ","
		 << author->getName() << endl;

	fout.close();
}

// ---------- ADD BOOK ----------
void DataManager::addBookToFile(Book* book)
{
	if(book == NULL)
		return;

	ifstream fin("data/book.csv");
	bool fileExists = fin.good();
	fin.close();

	ofstream fout("data/book.csv", ios::app);

	if(!fout)
	{
		cout<<"Could not open book.csv"<<endl;
		return;
	}

	if(!fileExists)
	{
		fout<<"bookId,title,authorId,categories,rating,pages,difficulty\n";
	}

	string catStr = "";
	vector<Category*> cats = book->getCategories();

	for(int i=0;i<(int)cats.size();i++)
	{
		catStr += cats[i]->getCategoryId();
		if(i != (int)cats.size()-1)
			catStr += "|";
	}

	fout
		<< book->getBookId() << ","
		<< book->getTitle() << ","
		<< (book->getAuthor() ? book->getAuthor()->getAuthorId() : "") << ","
		<< catStr << ","
		<< book->getRating() << ","
		<< book->getNumberOfPages() << ","
		<< book->getReadingDifficultyLevel()
		<< endl;

	fout.close();

	books.push_back(book);

	if(book->getAuthor() != NULL)
		book->getAuthor()->addBook(book);
}

// ---------- DELETE BOOK ----------
void DataManager::deleteBookFromFile(const string& bookId)
{
	ifstream fin("data/book.csv");
	ofstream fout("data/temp.csv");

	if(!fin || !fout)
	{
		cout<<"File error"<<endl;
		return;
	}

	string line;

	if(!getline(fin, line))
	{
		cout<<"File is empty"<<endl;
		fin.close();
		fout.close();
		remove("data/temp.csv");
		return;
	}

	fout<<line<<endl;

	bool found = false;

	while(getline(fin, line))
	{
		if(line.empty()) continue;

		stringstream ss(line);
		string id;

		getline(ss, id, ',');

		while(!id.empty() && id[0]==' ') id.erase(0,1);
		while(!id.empty() && (id.back()==' ' || id.back()=='\r')) id.pop_back();

		if(id == bookId)
		{
			found = true;
			continue;
		}

		fout<<line<<endl;
	}

	fin.close();
	fout.close();

	remove("data/book.csv");
	rename("data/temp.csv", "data/book.csv");

	if(found)
	{
		for(int i=0;i<(int)books.size();i++)
		{
			if(books[i]->getBookId() == bookId)
			{
				Author* author = books[i]->getAuthor();
				if(author != NULL)
					author->removeBook(books[i]);

				delete books[i];
				books.erase(books.begin() + i);
				break;
			}
		}
		cout<<"Book deleted successfully"<<endl;
	}
	else
	{
		cout<<"Book ID not found"<<endl;
	}
}