#include "../headers/UI.h"

void titleBox(const string& title)
{
	cout<<CYAN;
	line('=');
	cout<<BOLD<<setw(45)<<title<<RESET<<endl;
	cout<<CYAN;
	line('=');
	cout<<RESET;
}

void sectionTitle(const string& title,const string& color)
{
	cout<<color;
	line('-');
	cout<<BOLD<<title<<RESET<<endl;
	cout<<color;
	line('-');
	cout<<RESET;
}

void showDashboardStats(DataManager& dm)
{
	int totalBooks = dm.getBooks().size();
	int totalAuthors = dm.getAuthors().size();
	int totalCategories = dm.getCategories().size();
	int totalReviews = dm.getReviews().size();

	cout<<BOLD
		<<" Books: "<<GREEN<<totalBooks<<RESET<<BOLD
		<<"   Authors: "<<CYAN<<totalAuthors<<RESET<<BOLD
		<<"   Categories: "<<YELLOW<<totalCategories<<RESET<<BOLD
		<<"   Reviews: "<<MAGENTA<<totalReviews<<RESET<<endl;
}

void listAllCategories(DataManager& dm)
{
	vector<Category*>& categories = dm.getCategories();

	if(categories.empty())
	{
		cout<<RED<<"No categories found."<<RESET<<endl;
		return;
	}

	for(int i=0;i<categories.size();i++)
	{
		cout<<BRIGHT_GREEN<<"["<<i+1<<"] "<<RESET<<categories[i]->getName()<<endl;
	}
}

void listAllAuthors(DataManager& dm)
{
	vector<Author*>& authors = dm.getAuthors();

	if(authors.empty())
	{
		cout<<RED<<"No authors found."<<RESET<<endl;
		return;
	}

	for(int i=0;i<authors.size();i++)
	{
		cout<<BRIGHT_GREEN<<"["<<i+1<<"] "<<RESET<<authors[i]->getName()<<endl;
	}
}

bool isFavouriteAuthor(const ReaderProfile& profile, Author* author)
{
	vector<Author*> favAuthors = profile.getFavouriteAuthors();

	for(int i=0;i<favAuthors.size();i++)
	{
		if(favAuthors[i] == author)
			return true;
	}

	return false;
}

void viewAllBooks(DataManager& dm)
{
	clearScreen();
	titleBox("SUGGESTIFY - BOOK CATALOG");
	showDashboardStats(dm);

	cout<<"\n";
	sectionTitle("AVAILABLE BOOKS",BRIGHT_CYAN);

	vector<Book*>& books = dm.getBooks();

	if(books.empty())
	{
		cout<<RED<<"No books available."<<RESET<<endl;
		return;
	}

	for(int i=0;i<books.size();i++)
	{
		cout<<BRIGHT_GREEN<<"["<<i+1<<"] "<<RESET<<BOLD<<books[i]->getTitle()<<RESET;

		if(books[i]->getAuthor()!=NULL)
			cout<<"  "<<CYAN<<"by "<<books[i]->getAuthor()->getName()<<RESET;

		cout<<"  "<<YELLOW<<"Rating: "<<fixed<<setprecision(1)<<books[i]->getRating()<<RESET<<endl;

		cout<<"    "<<BLUE<<"Pages: "<<books[i]->getNumberOfPages()
			<<"   Difficulty: "<<books[i]->getReadingDifficultyLevel()<<RESET<<endl;

		vector<Category*> cats = books[i]->getCategories();
		cout<<"    "<<MAGENTA<<"Genres: "<<RESET;
		for(int j=0;j<cats.size();j++)
		{
			cout<<cats[j]->getName();
			if(j!=cats.size()-1) cout<<", ";
		}
		cout<<endl;
	}
}

void showUserProfile(const ReaderProfile& profile)
{
	sectionTitle("USER PROFILE",BRIGHT_YELLOW);

	cout<<BOLD<<"Reading Level: "<<RESET<<profile.getReadingLevel()<<endl;
	cout<<BOLD<<"Preferred Book Length: "<<RESET<<profile.getPreferredBookLength()<<" pages"<<endl;

	cout<<BOLD<<"Favourite Authors: "<<RESET;
	vector<Author*> favAuthors = profile.getFavouriteAuthors();
	if(favAuthors.empty())
		cout<<"None";
	else
	{
		for(int i=0;i<favAuthors.size();i++)
		{
			cout<<favAuthors[i]->getName();
			if(i!=favAuthors.size()-1) cout<<", ";
		}
	}
	cout<<endl;

	cout<<BOLD<<"Favourite Genres: "<<RESET;
	vector<Category*> favGenres = profile.getFavouriteGenres();
	if(favGenres.empty())
		cout<<"None";
	else
	{
		for(int i=0;i<favGenres.size();i++)
		{
			cout<<favGenres[i]->getName();
			if(i!=favGenres.size()-1) cout<<", ";
		}
	}
	cout<<endl;
}

Book* chooseBook(DataManager& dm)
{
	vector<Book*>& books = dm.getBooks();

	if(books.empty())
	{
		cout<<RED<<"No books available."<<RESET<<endl;
		return NULL;
	}

	sectionTitle("SELECT A BOOK",BRIGHT_CYAN);

	for(int i=0;i<books.size();i++)
	{
		cout<<BRIGHT_GREEN<<"["<<i+1<<"] "<<RESET<<books[i]->getTitle();
		if(books[i]->getAuthor()!=NULL)
			cout<<"  "<<CYAN<<"by "<<books[i]->getAuthor()->getName()<<RESET;
		cout<<endl;
	}

	int ch = getValidatedInt("Enter book number: ",1,books.size());
	return books[ch-1];
}

void showMainAuthMenu()
{
	clearScreen();
	titleBox("SUGGESTIFY");
	cout<<BRIGHT_GREEN<<"[1] "<<RESET<<"User Login\n";
	cout<<BRIGHT_GREEN<<"[2] "<<RESET<<"User Sign Up\n";
	cout<<BRIGHT_GREEN<<"[3] "<<RESET<<"Admin Login\n";
	cout<<BRIGHT_RED  <<" [0] "<<RESET<<"Exit\n";
	line('-');
}

void showUserMenu(const string& name)
{
	clearScreen();
	titleBox("SUGGESTIFY - USER MENU");
	cout<<BOLD<<"Logged in as: "<<BRIGHT_YELLOW<<name<<RESET<<"\n\n";

	cout<<BRIGHT_GREEN<<"[1] "<<RESET<<"View all books\n";
	cout<<BRIGHT_GREEN<<"[2] "<<RESET<<"Search book by title\n";
	cout<<BRIGHT_GREEN<<"[3] "<<RESET<<"Get recommendations\n";
	cout<<BRIGHT_GREEN<<"[4] "<<RESET<<"View wishlist\n";
	cout<<BRIGHT_GREEN<<"[5] "<<RESET<<"Add book to wishlist\n";
	cout<<BRIGHT_GREEN<<"[6] "<<RESET<<"View recommendation history\n";
	cout<<BRIGHT_GREEN<<"[7] "<<RESET<<"Show my profile\n";
	cout<<BRIGHT_GREEN<<"[8] "<<RESET<<"Update my profile\n";
	cout<<BRIGHT_GREEN<<"[9] "<<RESET<<"Add review\n";
	cout<<BRIGHT_RED  <<" [0] "<<RESET<<"Logout\n";
	line('-');
}

void showAdminMenu()
{
	clearScreen();
	titleBox("SUGGESTIFY - ADMIN MENU");
	cout<<BRIGHT_GREEN<<"[1] "<<RESET<<"Quick admin view\n";
	cout<<BRIGHT_RED  <<" [0] "<<RESET<<"Logout\n";
	line('-');
}

void searchBookByTitle(DataManager& dm)
{
	clearScreen();
	titleBox("SUGGESTIFY - SEARCH BOOK");

	string key = toLowerCase(getLineInput("Enter book title keyword: "));
	vector<Book*>& books = dm.getBooks();

	bool found = false;

	sectionTitle("SEARCH RESULTS",BRIGHT_GREEN);

	for(int i=0;i<books.size();i++)
	{
		string title = toLowerCase(books[i]->getTitle());

		if(title.find(key) != string::npos)
		{
			found = true;
			cout<<BRIGHT_GREEN<<"["<<i+1<<"] "<<RESET<<BOLD<<books[i]->getTitle()<<RESET;
			if(books[i]->getAuthor()!=NULL)
				cout<<"  "<<CYAN<<"by "<<books[i]->getAuthor()->getName()<<RESET;
			cout<<"  "<<YELLOW<<"Rating: "<<fixed<<setprecision(1)<<books[i]->getRating()<<RESET<<endl;
		}
	}

	if(!found)
		cout<<RED<<"No matching books found."<<RESET<<endl;
}

void showWishlist(User& user)
{
	clearScreen();
	titleBox("SUGGESTIFY - WISHLIST");
	user.displayWishlist();
}

void showRecommendationHistory(User& user)
{
	clearScreen();
	titleBox("SUGGESTIFY - RECOMMENDATION HISTORY");
	user.displayRecommendationHistory();
}

void showRecommendations(User& user,RecommendationEngine& engine,DataManager& dm)
{
	clearScreen();
	titleBox("SUGGESTIFY - RECOMMENDATIONS");

	vector<Book*>& allBooks = dm.getBooks();
	vector<Recommendation> recs = engine.generateRecommendations(user.getProfile(),allBooks,5);

	showUserProfile(user.getProfile());

	cout<<"\n";
	sectionTitle("TOP RECOMMENDATIONS",BRIGHT_GREEN);

	if(recs.empty())
	{
		cout<<RED<<"No recommendations generated."<<RESET<<endl;
		return;
	}

	for(int i=0;i<recs.size();i++)
	{
		Book* b = recs[i].getBook();
		double percent = recs[i].getSimilarityScore() * 100.0;

		bool lengthMatch = b->getNumberOfPages() <= user.getProfile().getPreferredBookLength();
		bool levelMatch = b->getReadingDifficultyLevel() <= user.getProfile().getReadingLevel();
		bool authorMatch = isFavouriteAuthor(user.getProfile(), b->getAuthor());

		cout<<BRIGHT_GREEN<<"["<<i+1<<"] "<<RESET<<BOLD<<b->getTitle()<<RESET;
		if(b->getAuthor()!=NULL)
			cout<<"  "<<CYAN<<"by "<<b->getAuthor()->getName()<<RESET;

		cout<<"\n    "<<YELLOW<<"Match Score: "<<fixed<<setprecision(1)<<percent<<"%"<<RESET<<endl;
		cout<<"    "<<BLUE<<"Pages: "<<b->getNumberOfPages()
			<<"   Difficulty: "<<b->getReadingDifficultyLevel()<<RESET<<endl;

		cout<<"    "<<MAGENTA<<"Genres: "<<RESET;
		vector<Category*> cats = b->getCategories();
		for(int j=0;j<cats.size();j++)
		{
			cout<<cats[j]->getName();
			if(j!=cats.size()-1) cout<<", ";
		}
		cout<<endl;

		cout<<"    "<<(lengthMatch ? GREEN : RED)
			<<(lengthMatch ? "Within preferred length" : "Not within preferred length")
			<<RESET<<endl;

		cout<<"    "<<(levelMatch ? GREEN : RED)
			<<(levelMatch ? "Within reading level" : "Above reading level")
			<<RESET<<endl;

		cout<<"    "<<(authorMatch ? GREEN : RED)
			<<(authorMatch ? "Written by favourite author" : "Not written by favourite author")
			<<RESET<<"\n"<<endl;

		user.getRecommendationHistory().addRecommendation(recs[i]);
	}
}

void adminView(DataManager& dm)
{
	clearScreen();
	titleBox("SUGGESTIFY - ADMIN PANEL");
	showDashboardStats(dm);

	cout<<"\n";
	sectionTitle("BOOKS",BRIGHT_CYAN);
	vector<Book*>& books = dm.getBooks();

	if(books.empty())
	{
		cout<<RED<<"No books found."<<RESET<<endl;
		return;
	}

	for(int i=0;i<books.size();i++)
	{
		cout<<BRIGHT_GREEN<<"["<<i+1<<"] "<<RESET<<books[i]->getTitle()<<endl;
	}
}