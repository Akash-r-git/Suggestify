#ifndef UI_H
#define UI_H

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

#include "Utils.h"
#include "DataManager.h"
#include "RecommendationEngine.h"
#include "ReaderProfile.h"
#include "RecommendationHistory.h"
#include "Wishlist.h"
#include "User.h"
#include "Admin.h"
#include "Review.h"

using namespace std;

// Basic UI
void titleBox(const string& title);
void sectionTitle(const string& title,const string& color=WHITE);

// Displays
void showDashboardStats(DataManager& dm);
void listAllCategories(DataManager& dm);
void listAllAuthors(DataManager& dm);
void showUserProfile(const ReaderProfile& profile);
void viewAllBooks(DataManager& dm);
void adminView(DataManager& dm);

// Menus
void showMainAuthMenu();
void showUserMenu(const string& name);
void showAdminMenu();

// Search / selection / display
Book* chooseBook(DataManager& dm);
bool isFavouriteAuthor(const ReaderProfile& profile, Author* author);
void searchBookByTitle(DataManager& dm);
void showWishlist(User& user);
void showRecommendationHistory(User& user);
void showRecommendations(User& user,RecommendationEngine& engine,DataManager& dm);

#endif