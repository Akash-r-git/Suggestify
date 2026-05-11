#ifndef VECTOR_H
#define VECTOR_H

#include<iostream>
#include<cmath>
using namespace std;

const int GENRE = 12;

class Vector
{
	private:
		int mathVector[GENRE];

	public:
		Vector();
		Vector(const int *MathVector);
		Vector(const Vector& v);

		int get(int index) const;
		void set(int index,int val);

		Vector& operator=(const Vector& v);
		double magnitude() const;

		friend int operator*(const Vector& v1,const Vector& v2);
};

#endif