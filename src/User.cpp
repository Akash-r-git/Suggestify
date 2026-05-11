#include "../headers/User.h"

User::User()
	: Account("", "", "user"), profile(), recommendationHistory(), wishlist()
{
	name = "";
}

User::User(string username,string password,const ReaderProfile& profile,const RecommendationHistory& recommendationHistory,const Wishlist& wishlist)
	: Account(username,password,"user"), profile(profile), recommendationHistory(recommendationHistory), wishlist(wishlist)
{
	name = "";
}

User::User(string username,string password)
	: Account(username,password,"user"), profile(), recommendationHistory(), wishlist()
{
	name = "";
}

void User::setName(string name)
{
	this->name = name;
}

void User::setProfile(const ReaderProfile& profile)
{
	this->profile = profile;
}

void User::setRecommendationHistory(const RecommendationHistory& recommendationHistory)
{
	this->recommendationHistory = recommendationHistory;
}

void User::setWishlist(const Wishlist& wishlist)
{
	this->wishlist = wishlist;
}

string User::getName() const
{
	return name;
}

ReaderProfile& User::getProfile()
{
	return profile;
}

const ReaderProfile& User::getProfile() const
{
	return profile;
}

RecommendationHistory& User::getRecommendationHistory()
{
	return recommendationHistory;
}

const RecommendationHistory& User::getRecommendationHistory() const
{
	return recommendationHistory;
}

Wishlist& User::getWishlist()
{
	return wishlist;
}

const Wishlist& User::getWishlist() const
{
	return wishlist;
}

void User::displayWishlist()
{
	wishlist.displayWishlist();
}

void User::displayRecommendationHistory()
{
	recommendationHistory.displayHistory();
}