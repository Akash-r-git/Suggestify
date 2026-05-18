

# Suggestify

**Suggestify** is a C++ Object-Oriented Programming project that implements a **book recommendation oriented system**. The project recommends books to readers by converting both reader preferences and book categories into mathematical vectors and comparing them using **cosine similarity**.

This is not a traditional library issue/return system. The focus is on a personalized **book recommendation platform** with supporting utilities such as user login, signup, reader profile creation, wishlist, reviews, recommendation history, admin book management, and CSV-based storage.

---

## Project Overview

Suggestify allows a user to create a reading profile by selecting favourite genres, favourite authors, reading level, and preferred book length. Books are stored with details such as title, author, categories, rating, pages, and reading difficulty level.

The recommendation engine compares the user's preference vector with every book's feature vector and ranks books according to similarity score. The most relevant books are then shown as personalized recommendations.

---

## Features

### User Features

- User login and signup
- Reader profile creation
- Selection of favourite authors
- Selection of favourite genres
- Reading level preference
- Preferred book length
- View all books
- Search books by title
- Get personalized book recommendations
- Save books to wishlist
- View wishlist
- Add reviews and ratings
- View recommendation history
- Update reader profile

### Admin Features

- Admin login
- Add new books
- Add new authors while adding books
- Delete books
- View and manage book-related data

Default admin credentials:

```text
Username: admin
Password: admin123
```

---

## Linear Algebra Usage

The recommendation part of Suggestify is based on basic linear algebra.

### 1. Vector Representation

The project uses a fixed-size vector to represent both books and reader preferences.

```cpp
const int GENRE = 12;
```

Each vector position represents one book category. If a book or user preference belongs to a category, the corresponding value is set to `1`; otherwise, it remains `0`.

Example category vector format:

```text
[Thriller, Crime, Drama, Biography, Adventure, Fiction, Science, History, Philosophy, Romance, Fantasy, Comedy]
```

A book that belongs to `Thriller` and `Crime` can be represented as:

```text
[1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
```

### 2. Book Feature Vector

Each `Book` object builds its own feature vector from its assigned categories.

```cpp
void Book::buildFeatureVector();
```

This converts book category information into a numerical vector that can be used by the recommendation engine.

### 3. User Preference Vector

Each `ReaderProfile` object builds a user preference vector from the user's favourite genres.

```cpp
void ReaderProfile::buildPreferenceVector();
```

This converts the user's reading interests into the same vector format used for books.

### 4. Dot Product

The `Vector` class overloads the `*` operator to calculate dot product.

```cpp
int operator*(const Vector& v1, const Vector& v2);
```

The dot product counts how much overlap exists between the user preference vector and a book feature vector.

### 5. Magnitude

The `Vector::magnitude()` function calculates vector length.

```text
|A| = sqrt(a1² + a2² + a3² + ... + an²)
```

### 6. Cosine Similarity

The `RecommendationEngine` uses cosine similarity to measure how closely a book matches a user profile.

```text
cosine similarity = (A · B) / (|A| × |B|)
```

Where:

- `A` is the user preference vector
- `B` is the book feature vector
- `A · B` is the dot product
- `|A|` and `|B|` are vector magnitudes

In this project, similarity values usually range from `0` to `1`.

- `1` means a strong match
- `0` means no category match

The project displays recommendation scores as percentages.

---

## Recommendation Flow

```text
User selects favourite genres and authors
                ↓
ReaderProfile builds user preference vector
                ↓
Each Book builds its feature vector from categories
                ↓
RecommendationEngine computes cosine similarity
                ↓
Books are sorted by similarity score
                ↓
Top matching books are recommended
```

The system also displays useful matching information such as reading level, preferred book length, and author preference where applicable.

---

## Object-Oriented Programming Concepts Used

### Encapsulation

The project groups related data and behavior inside classes such as:

- `Book`
- `Vector`
- `ReaderProfile`
- `User`
- `Wishlist`
- `RecommendationEngine`
- `DataManager`

Each class manages its own internal data through member functions.

### Inheritance

The project uses inheritance for account-based roles.

```text
Account
 ├── User
 └── Admin
```

`User` and `Admin` inherit common account properties from the `Account` class.

### Composition

Strong ownership relationships are used where one object forms an essential part of another object.

### Aggregation

Some classes store or manage collections of other objects without fully owning their conceptual lifetime.


### Association

General relationships exist between objects.

### Operator Overloading

The `Vector` class overloads the `*` operator to perform dot product calculation.

```cpp
userVector * bookVector
```

This makes the vector computation closer to linear algebra notation.

### Modular Design

The project separates responsibilities across multiple classes and files. This makes the system easier to understand, maintain, and extend.

---

## Main Classes

### `Account`

Stores common account details such as username, password, and role.

### `User`

Represents a reader. A user has a reader profile, wishlist, and recommendation history.

### `Admin`

Represents the administrator who can view and manage books.

### `Book`

Represents a book in the recommendation catalog. A book stores its title, author, categories, rating, number of pages, reading difficulty level, and feature vector.

### `Author`

Represents an author and stores the books written by that author.

### `Category`

Represents a book genre/category.

### `Vector`

Represents the mathematical vector used in recommendation. It supports dot product and magnitude operations.

### `ReaderProfile`

Stores the user's reading preferences and builds the user preference vector.

### `Recommendation`

Stores a recommended book along with its similarity score.

### `RecommendationEngine`

Computes cosine similarity, sorts books based on similarity score, and returns the top recommended books.

### `RecommendationHistory`

Stores recommendations shown to the user.

### `Wishlist`

Stores books saved by the user.

### `Review`

Stores user review details such as username, book ID, rating, and comment.

### `DataManager`

Handles loading and saving project data using CSV files.

### `UI`, `Helper`, and `Utils`

Handle menu display, input validation, session flow, screen clearing, formatting, and other utility operations.

---

## Project Structure

```text
Suggestify/
│
├── data/
│   ├── author.csv
│   ├── book.csv
│   ├── category.csv
│   ├── review.csv
│   └── user.csv
│
├── headers/
│   ├── Account.h
│   ├── Admin.h
│   ├── Author.h
│   ├── Book.h
│   ├── Category.h
│   ├── DataManager.h
│   ├── Helper.h
│   ├── ReaderProfile.h
│   ├── Recommendation.h
│   ├── RecommendationEngine.h
│   ├── RecommendationHistory.h
│   ├── Review.h
│   ├── UI.h
│   ├── User.h
│   ├── Utils.h
│   ├── Vector.h
│   └── Wishlist.h
│
├── src/
│   ├── Account.cpp
│   ├── Admin.cpp
│   ├── Author.cpp
│   ├── Book.cpp
│   ├── Category.cpp
│   ├── DataManager.cpp
│   ├── Helper.cpp
│   ├── ReaderProfile.cpp
│   ├── Recommendation.cpp
│   ├── RecommendationEngine.cpp
│   ├── RecommendationHistory.cpp
│   ├── Review.cpp
│   ├── UI.cpp
│   ├── User.cpp
│   ├── Utils.cpp
│   ├── Vector.cpp
│   └── Wishlist.cpp
│
├── main.cpp
└── README.md
```

---

## Data Files

The project uses CSV files for persistent storage.

### `author.csv`

Stores author details.

```text
authorId,name
```

### `category.csv`

Stores book categories.

```text
categoryId,name
```

### `book.csv`

Stores book details.

```text
bookId,title,authorId,categories,rating,pages,difficulty
```

### `review.csv`

Stores user reviews.

```text
username,bookId,rating,comment
```

### `user.csv`

Stores user account and profile details.

```text
username,password,name,readingLevel,preferredBookLength,role
```

---

## How to Compile and Run

### Compile

From the project root folder:

```bash
g++ -std=c++17 main.cpp src/*.cpp -Iheaders -o suggestify
```

### Run on Linux/macOS

```bash
./suggestify
```

### Run on Windows

```bash
suggestify.exe
```

For Windows compilation:

```bash
g++ -std=c++17 main.cpp src/*.cpp -Iheaders -o suggestify.exe
```

---

## Example User Flow

```text
1. Sign up or log in as a user
2. Select favourite authors and genres
3. Enter reading level and preferred book length
4. Choose the recommendation option
5. View recommended books with similarity scores
6. Save books to wishlist or add reviews
7. View recommendation history
```

---

## Example Admin Flow

```text
1. Log in as admin
2. View available books
3. Add a new book
4. Add author details if required
5. Select categories for the book
6. Save book data into CSV files
7. Delete books if required
```

---

## Why This Project Is Useful

Suggestify demonstrates how a recommendation system can be built using C++ OOP and basic linear algebra. Instead of only storing and displaying books, the system models both books and user preferences mathematically, compares them using cosine similarity, and produces personalized suggestions.

The project demonstrates:

- Object-Oriented Programming design
- Role-based login
- File handling using CSV files
- Reader preference modeling
- Vector operations
- Cosine similarity
- Personalized recommendation generation
- Real-world use of linear algebra in software systems

---

## Contributors 
- Akash R (Akash-r-git)
- Naveen Kumar (Naveen-kumar14)
