#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <cctype>

using namespace std;

// ---------- ANSI COLORS ----------
#define RESET   "\033[0m"
#define BOLD    "\033[1m"

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_CYAN    "\033[96m"
#define BRIGHT_RED     "\033[91m"

void line(char ch='=', int n=78);
void clearInputBuffer();
void pauseScreen();
void clearScreen();
int getValidatedInt(const string& prompt,int minVal,int maxVal);
double getValidatedDouble(const string& prompt,double minVal,double maxVal);
string getLineInput(const string& prompt);
string toLowerCase(string s);

#endif