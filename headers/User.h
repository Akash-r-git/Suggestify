#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
#include "Account.h"
#include "ReaderProfile.h"
#include "RecommendationHistory.h"
#include "Wishlist.h"

using namespace std;

class User : public Account
{
	private:
		string name;
		ReaderProfile profile;
		RecommendationHistory recommendationHistory;
		Wishlist wishlist;

	public:
		User();
		User(string username,string password,const ReaderProfile& profile,const RecommendationHistory& recommendationHistory,const Wishlist& wishlist);
		User(string username,string password);

		void setName(string name);
		string getName() const;
		void setProfile(const ReaderProfile& profile);
		void setRecommendationHistory(const RecommendationHistory& recommendationHistory);
		void setWishlist(const Wishlist& wishlist);

// CHANGE THIS
		ReaderProfile& getProfile();
		const ReaderProfile& getProfile() const;

		RecommendationHistory& getRecommendationHistory();
		const RecommendationHistory& getRecommendationHistory() const;

		Wishlist& getWishlist();
		const Wishlist& getWishlist() const;

		void displayWishlist();
		void displayRecommendationHistory();
};

#endif