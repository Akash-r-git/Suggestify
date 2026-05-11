#include "../headers/Helper.h"
#include "../headers/Utils.h"
#include "../headers/UI.h"
#include "../headers/Wishlist.h"
#include "../headers/Review.h"
#include "../headers/RecommendationHistory.h"
#include "../headers/ReaderProfile.h"

// ---------- USER PROFILE CREATION ----------
vector<Category*> chooseFavouriteGenres(DataManager& dm)
{
	vector<Category*> selected;
	vector<Category*>& categories = dm.getCategories();

	if(categories.empty())
		return selected;

	clearScreen();
	titleBox("CHOOSE FAVOURITE GENRES");
	listAllCategories(dm);

	int count = getValidatedInt("\nHow many favourite genres do you want to select? ",1,(int)categories.size());

	for(int i=0;i<count;i++)
	{
		int choice = getValidatedInt("Enter genre number: ",1,(int)categories.size());

		bool alreadyAdded = false;
		for(int j=0;j<(int)selected.size();j++)
		{
			if(selected[j] == categories[choice-1])
			{
				alreadyAdded = true;
				break;
			}
		}

		if(alreadyAdded)
		{
			cout<<RED<<"Genre already selected. Choose another one."<<RESET<<endl;
			i--;
		}
		else
		{
			selected.push_back(categories[choice-1]);
		}
	}

	return selected;
}

vector<Author*> chooseFavouriteAuthors(DataManager& dm)
{
	vector<Author*> selected;
	vector<Author*>& authors = dm.getAuthors();

	if(authors.empty())
		return selected;

	clearScreen();
	titleBox("CHOOSE FAVOURITE AUTHORS");
	listAllAuthors(dm);

	int count = getValidatedInt("\nHow many favourite authors do you want to select? ",1,(int)authors.size());

	for(int i=0;i<count;i++)
	{
		int choice = getValidatedInt("Enter author number: ",1,(int)authors.size());

		bool alreadyAdded = false;
		for(int j=0;j<(int)selected.size();j++)
		{
			if(selected[j] == authors[choice-1])
			{
				alreadyAdded = true;
				break;
			}
		}

		if(alreadyAdded)
		{
			cout<<RED<<"Author already selected. Choose another one."<<RESET<<endl;
			i--;
		}
		else
		{
			selected.push_back(authors[choice-1]);
		}
	}

	return selected;
}

User createUserFromInput(DataManager& dm)
{
	clearScreen();
	titleBox("SUGGESTIFY - USER SIGN UP");

	string username = getLineInput("Enter username: ");
	string password = getLineInput("Enter password: ");
	string name = getLineInput("Enter your name: ");

	int readingLevel = getValidatedInt("Enter reading level (1 to 10): ",1,10);
	int preferredLength = getValidatedInt("Enter preferred book length (pages): ",50,2000);

	vector<Author*> favAuthors = chooseFavouriteAuthors(dm);
	vector<Category*> favGenres = chooseFavouriteGenres(dm);

	ReaderProfile profile(favAuthors,favGenres,readingLevel,preferredLength);
	RecommendationHistory history;
	Wishlist wishlist;

	User user(username,password,profile,history,wishlist);
	user.setName(name);

	return user;
}

// ---------- AUTH ----------
bool adminLogin()
{
	clearScreen();
	titleBox("ADMIN LOGIN");

	string username = getLineInput("Enter admin username: ");
	string password = getLineInput("Enter admin password: ");

	if(username == "admin" && password == "admin123")
	{
		cout<<GREEN<<"Admin login successful!"<<RESET<<endl;
		return true;
	}

	cout<<RED<<"Invalid admin credentials!"<<RESET<<endl;
	return false;
}

bool userLogin(vector<User>& users, User*& loggedInUser)
{
	clearScreen();
	titleBox("USER LOGIN");

	if(users.empty())
	{
		cout<<YELLOW<<"No users found. Please sign up first."<<RESET<<endl;
		loggedInUser = NULL;
		return false;
	}

	string username = getLineInput("Enter username: ");
	string password = getLineInput("Enter password: ");

	for(int i=0;i<(int)users.size();i++)
	{
		if(users[i].getUsername() == username && users[i].getPassword() == password)
		{
			loggedInUser = &users[i];
			cout<<GREEN<<"Login successful! Welcome "<<users[i].getName()<<RESET<<endl;
			return true;
		}
	}

	cout<<RED<<"Invalid username or password!"<<RESET<<endl;
	loggedInUser = NULL;
	return false;
}

void userSignup(vector<User>& users, DataManager& dm, User*& loggedInUser)
{
	if(dm.getCategories().empty())
	{
		clearScreen();
		titleBox("SIGN UP FAILED");
		cout<<RED<<"No categories available. Add categories first."<<RESET<<endl;
		loggedInUser = NULL;
		return;
	}

	User newUser = createUserFromInput(dm);

	if(dm.usernameExists(users, newUser.getUsername()))
	{
		clearScreen();
		titleBox("SIGN UP FAILED");
		cout<<RED<<"Username already exists!"<<RESET<<endl;
		loggedInUser = NULL;
		return;
	}

	users.push_back(newUser);
	dm.saveUsers("data/user.csv", users);

	loggedInUser = &users[(int)users.size()-1];

	clearScreen();
	titleBox("SIGN UP SUCCESSFUL");
	cout<<GREEN<<"Welcome, "<<loggedInUser->getName()<<"!"<<RESET<<endl;
}

// ---------- USER ACTIONS ----------
void addBookToWishlistUI(User& user,DataManager& dm)
{
	clearScreen();
	titleBox("ADD BOOK TO WISHLIST");

	if(dm.getBooks().empty())
	{
		cout<<YELLOW<<"No books available right now."<<RESET<<endl;
		return;
	}

	Book* chosenBook = chooseBook(dm);
	if(chosenBook == NULL)
		return;

	user.getWishlist().addBook(chosenBook);
	cout<<GREEN<<"Book added to wishlist successfully!"<<RESET<<endl;
}

void addReviewUI(User& user, DataManager& dm)
{
	clearScreen();
	titleBox("ADD REVIEW");

	if(dm.getBooks().empty())
	{
		cout<<YELLOW<<"No books available to review."<<RESET<<endl;
		return;
	}

	Book* chosenBook = chooseBook(dm);
	if(chosenBook == NULL)
		return;

	double rating = getValidatedDouble("Enter your rating (1.0 to 5.0): ",1.0,5.0);
	string comment = getLineInput("Enter your review comment: ");

	Review review(user.getUsername(), chosenBook->getBookId(), rating, comment);

	dm.getReviews().push_back(review);
	dm.addReviewToFile(review);
	dm.updateBookRating(chosenBook->getBookId());

	cout<<GREEN<<"Review added successfully!"<<RESET<<endl;
}

void updateUserProfile(User& user,DataManager& dm, vector<User>& users)
{
	clearScreen();
	titleBox("UPDATE USER PROFILE");

	if(dm.getCategories().empty())
	{
		cout<<RED<<"No categories available to update profile."<<RESET<<endl;
		return;
	}

	int readingLevel = getValidatedInt("Enter new reading level (1 to 10): ",1,10);
	int preferredLength = getValidatedInt("Enter new preferred book length (pages): ",50,2000);

	vector<Author*> favAuthors = chooseFavouriteAuthors(dm);
	vector<Category*> favGenres = chooseFavouriteGenres(dm);

	ReaderProfile updatedProfile(favAuthors,favGenres,readingLevel,preferredLength);
	user.setProfile(updatedProfile);

	dm.saveUsers("data/user.csv", users);

	cout<<GREEN<<"Profile updated successfully!"<<RESET<<endl;
}

// ---------- USER SESSION ----------
void runUserSession(User*& currentUser, vector<User>& users, DataManager& dm, RecommendationEngine& engine)
{
	if(currentUser == NULL)
		return;

	int userChoice;

	do
	{
		if(currentUser == NULL)
			break;

		showUserMenu(currentUser->getName());
		userChoice = getValidatedInt("Enter choice: ",0,9);

		switch(userChoice)
		{
			case 1:
				viewAllBooks(dm);
				break;

			case 2:
				searchBookByTitle(dm);
				break;

			case 3:
				showRecommendations(*currentUser,engine,dm);
				break;

			case 4:
				showWishlist(*currentUser);
				break;

			case 5:
				addBookToWishlistUI(*currentUser,dm);
				break;

			case 6:
				showRecommendationHistory(*currentUser);
				break;

			case 7:
				clearScreen();
				titleBox("MY PROFILE");
				showUserProfile(currentUser->getProfile());
				break;

			case 8:
				updateUserProfile(*currentUser,dm,users);
				break;

			case 9:
				addReviewUI(*currentUser,dm);
				break;

			case 0:
				cout<<GREEN<<"Logging out..."<<RESET<<endl;
				break;
		}

		if(userChoice != 0)
			pauseScreen();

	} while(userChoice != 0);

	currentUser = NULL;
}

// ---------- ADMIN SESSION ----------
void runAdminSession(DataManager& dm)
{
	int adminChoice;

	do
	{
		showAdminMenu();
		adminChoice = getValidatedInt("Enter choice: ",0,1);

		switch(adminChoice)
		{
			case 1:
			{
				clearScreen();
				titleBox("BOOK MANAGEMENT");

				cout<<"\n1. Add Book\n2. Delete Book\n";
				int subChoice = getValidatedInt("Choice: ",1,2);

				if(subChoice == 1)
				{
					clearScreen();
					titleBox("ADD BOOK");

					if(dm.getCategories().empty())
					{
						cout<<RED<<"No categories available. Add categories first."<<RESET<<endl;
						break;
					}

					string id = getLineInput("Enter Book ID: ");
					if(id.empty())
					{
						cout<<RED<<"Invalid Book ID"<<RESET<<endl;
						break;
					}

					vector<Book*>& books = dm.getBooks();
					bool bookExists = false;

					for(int i=0;i<(int)books.size();i++)
					{
						if(books[i]->getBookId() == id)
						{
							bookExists = true;
							break;
						}
					}

					if(bookExists)
					{
						cout<<RED<<"Book ID already exists"<<RESET<<endl;
						break;
					}

					string title = getLineInput("Enter Title: ");
					if(title.empty())
					{
						cout<<RED<<"Invalid Title"<<RESET<<endl;
						break;
					}

					string authorId = getLineInput("Enter Author ID: ");
					if(authorId.empty())
					{
						cout<<RED<<"Invalid Author ID"<<RESET<<endl;
						break;
					}

					Author* author = dm.findAuthorById(authorId);

					if(author == NULL)
					{
						string authorName = getLineInput("Enter Author Name: ");
						if(authorName.empty())
						{
							cout<<RED<<"Invalid Author Name"<<RESET<<endl;
							break;
						}

						author = new Author(authorId, authorName);
						dm.getAuthors().push_back(author);
						dm.addAuthorToFile(author);
					}
					else
					{
						cout<<YELLOW<<"Existing author found: "<<author->getName()<<RESET<<endl;
					}

					int pages = getValidatedInt("Enter Pages (>0): ",1,10000);
					int diff = getValidatedInt("Enter Difficulty Level (1-10): ",1,10);

					vector<Category*>& categories = dm.getCategories();

					cout<<"\nSelect Category:\n";
					for(int i=0;i<(int)categories.size();i++)
					{
						cout<<i+1<<". "<<categories[i]->getName()<<endl;
					}

					int cchoice = getValidatedInt("Enter category choice: ",1,(int)categories.size());

					vector<Category*> cats;
					cats.push_back(categories[cchoice-1]);

					Book* b = new Book(id,title,author,cats,0.0);
					b->setNumberOfPages(pages);
					b->setReadingDifficultyLevel(diff);
					b->buildFeatureVector();

					author->addBook(b);
					dm.addBookToFile(b);

					cout<<GREEN<<"Book added successfully!"<<RESET<<endl;
				}
				else if(subChoice == 2)
				{
					clearScreen();
					titleBox("DELETE BOOK");

					if(dm.getBooks().empty())
					{
						cout<<YELLOW<<"No books available to delete."<<RESET<<endl;
						break;
					}

					string id = getLineInput("Enter Book ID to delete: ");
					if(id.empty())
					{
						cout<<RED<<"Invalid Book ID"<<RESET<<endl;
						break;
					}

					dm.deleteBookFromFile(id);
				}

				break;
			}

			case 0:
				cout<<GREEN<<"Admin logged out."<<RESET<<endl;
				break;
		}

		if(adminChoice != 0)
			pauseScreen();

	} while(adminChoice != 0);
}