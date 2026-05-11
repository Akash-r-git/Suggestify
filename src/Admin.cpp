#include "../headers/Admin.h"

Admin::Admin()
	: Account("", "", "admin")
{
}

Admin::Admin(string username,string password)
	: Account(username,password,"admin")
{
}

void Admin::viewBooks(DataManager& dm) const
{
	vector<Book*>& books = dm.getBooks();

	if(books.empty())
	{
		cout<<"No books available."<<endl;
		return;
	}

	for(int i=0;i<books.size();i++)
	{
		books[i]->displayBook();
		cout<<endl;
	}
}