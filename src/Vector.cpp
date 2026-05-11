#include "../headers/Vector.h"

Vector::Vector()
{
	for(int i=0;i<GENRE;i++)
	{
		mathVector[i] = 0;
	}
}

Vector::Vector(const int *MathVector)
{
	for(int i=0;i<GENRE;i++)
	{
		mathVector[i] = MathVector[i];
	}
}

Vector::Vector(const Vector& v)
{
	for(int i=0;i<GENRE;i++)
	{
		mathVector[i] = v.mathVector[i];
	}
}

int Vector::get(int index) const
{
	return mathVector[index];
}

void Vector::set(int index,int val)
{
	mathVector[index] = val;
}

Vector& Vector::operator=(const Vector& v)
{
	if(this != &v)
	{
		for(int i=0;i<GENRE;i++)
		{
			mathVector[i] = v.mathVector[i];
		}
	}
	return *this;
}

double Vector::magnitude() const
{
	double sum = 0;
	for(int i=0;i<GENRE;i++)
	{
		sum += mathVector[i] * mathVector[i];
	}
	return sqrt(sum);
}

int operator*(const Vector& v1,const Vector& v2)
{
	int dot = 0;
	for(int i=0;i<GENRE;i++)
	{
		dot += v1.mathVector[i] * v2.mathVector[i];
	}
	return dot;
}