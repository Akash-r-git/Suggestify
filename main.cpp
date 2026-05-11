#include<iostream>
#include<vector>
#include<string>

#include"headers/DataManager.h"
#include"headers/RecommendationEngine.h"
#include"headers/Helper.h"
#include"headers/Utils.h"
#include"headers/UI.h"

using namespace std;

int main()
{
#ifdef _WIN32
	system("chcp 65001 > nul");
#endif

	DataManager dm;
	dm.loadAuthors("data/author.csv");
	dm.loadCategories("data/category.csv");
	dm.loadBooks("data/book.csv");
	dm.loadReviews("data/review.csv");

	RecommendationEngine engine;

	vector<User> users;
	dm.loadUsers("data/user.csv", users);

	User* currentUser = NULL;
	int mainChoice;

	do
	{
		showMainAuthMenu();
		mainChoice = getValidatedInt("Enter choice: ",0,3);

		if(mainChoice == 1)
		{
			if(userLogin(users, currentUser))
			{
				pauseScreen();
				runUserSession(currentUser, users, dm, engine);
			}
			else
			{
				pauseScreen();
			}
		}
		else if(mainChoice == 2)
		{
			userSignup(users, dm, currentUser);
			pauseScreen();

			if(currentUser != NULL)
				runUserSession(currentUser, users, dm, engine);
		}
		else if(mainChoice == 3)
		{
			if(adminLogin())
			{
				pauseScreen();
				runAdminSession(dm);
			}
			else
			{
				pauseScreen();
			}
		}

	} while(mainChoice != 0);

	clearScreen();
	cout<<GREEN<<"Exiting Suggestify..."<<RESET<<endl;
	return 0;
}