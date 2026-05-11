#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <iostream>
#include <vector>
#include <string>

#include "Author.h"
#include "Category.h"
#include "Book.h"
#include "Review.h"
#include "User.h"
#include "ReaderProfile.h"
#include "Wishlist.h"
#include "RecommendationHistory.h"

using namespace std;

class DataManager
{
private:
    vector<Author*> authors;
    vector<Category*> categories;
    vector<Book*> books;
    vector<Review> reviews;

public:
    // ---------- CONSTRUCTOR / DESTRUCTOR ----------
    DataManager();
    ~DataManager();

    // ---------- GETTERS ----------
    vector<Author*>& getAuthors();
    vector<Category*>& getCategories();
    vector<Book*>& getBooks();
    vector<Review>& getReviews();

    // ---------- FIND HELPERS ----------
    Author* findAuthorById(const string& authorId);
    Category* findCategoryById(const string& categoryId);

    // ---------- LOAD FUNCTIONS ----------
    void loadAuthors(const string& filename);
    void loadCategories(const string& filename);
    void loadBooks(const string& filename);
    void loadReviews(const string& filename);
    void loadUsers(const string& filename, vector<User>& users);

    // ---------- SAVE FUNCTIONS ----------
    void saveUsers(const string& filename, const vector<User>& users);

    // ---------- CHECK ----------
    bool usernameExists(const vector<User>& users, const string& username) const;

    // ---------- REVIEW ----------
    void addReviewToFile(const Review& review);
    void updateBookRating(const string& bookId);

    // ---------- ADD ----------
    void addAuthorToFile(Author* author);
    void addBookToFile(Book* book);

    // ---------- DELETE ----------
    void deleteBookFromFile(const string& bookId);
};

#endif