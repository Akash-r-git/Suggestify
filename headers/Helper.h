#ifndef HELPER_H
#define HELPER_H

#include<iostream>
#include<vector>
#include<string>

#include "DataManager.h"
#include "RecommendationEngine.h"
#include "User.h"
#include "Author.h"
#include "Category.h"
#include "Book.h"

using namespace std;

// ---------- USER PROFILE ----------
vector<Category*> chooseFavouriteGenres(DataManager& dm);
vector<Author*> chooseFavouriteAuthors(DataManager& dm);
User createUserFromInput(DataManager& dm);

// ---------- AUTH ----------
bool adminLogin();
bool userLogin(vector<User>& users, User*& loggedInUser);
void userSignup(vector<User>& users, DataManager& dm, User*& loggedInUser);

// ---------- USER ACTIONS ----------
void addBookToWishlistUI(User& user, DataManager& dm);
void addReviewUI(User& user, DataManager& dm);
void updateUserProfile(User& user, DataManager& dm, vector<User>& users);

// ---------- SESSIONS ----------
void runUserSession(User*& currentUser, vector<User>& users, DataManager& dm, RecommendationEngine& engine);
void runAdminSession(DataManager& dm);

#endif