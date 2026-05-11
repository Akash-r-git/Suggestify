#include "../headers/Utils.h"

void line(char ch,int n)
{
	for(int i=0;i<n;i++)
		cout<<ch;
	cout<<endl;
}

void clearInputBuffer()
{
	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void pauseScreen()
{
	cout<<"\n"<<YELLOW<<"Press Enter to continue..."<<RESET;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}

void clearScreen()
{
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

int getValidatedInt(const string& prompt,int minVal,int maxVal)
{
	int value;
	while(true)
	{
		cout<<prompt;
		cin>>value;

		if(cin.fail())
		{
			cout<<RED<<"Invalid input. Enter a number only."<<RESET<<endl;
			clearInputBuffer();
			continue;
		}

		if(value < minVal || value > maxVal)
		{
			cout<<RED<<"Enter a value between "<<minVal<<" and "<<maxVal<<"."<<RESET<<endl;
			clearInputBuffer();
			continue;
		}

		clearInputBuffer();
		return value;
	}
}

double getValidatedDouble(const string& prompt,double minVal,double maxVal)
{
	double value;
	while(true)
	{
		cout<<prompt;
		cin>>value;

		if(cin.fail())
		{
			cout<<RED<<"Invalid input. Enter a valid number."<<RESET<<endl;
			clearInputBuffer();
			continue;
		}

		if(value < minVal || value > maxVal)
		{
			cout<<RED<<"Enter a value between "<<minVal<<" and "<<maxVal<<"."<<RESET<<endl;
			clearInputBuffer();
			continue;
		}

		clearInputBuffer();
		return value;
	}
}

string getLineInput(const string& prompt)
{
	string value;
	cout<<prompt;
	getline(cin, value);
	return value;
}

string toLowerCase(string s)
{
	for(int i=0;i<s.size();i++)
		s[i] = (char)tolower((unsigned char)s[i]);
	return s;
}