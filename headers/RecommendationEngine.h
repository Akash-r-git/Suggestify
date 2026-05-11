#ifndef RECOMMENDATIONENGINE_H
#define RECOMMENDATIONENGINE_H

#include<iostream>
#include<vector>
#include<algorithm>
#include"Recommendation.h"
#include"ReaderProfile.h"
using namespace std;

class RecommendationEngine
{
	public:
		void sortBooksBySimilarity(vector<Recommendation>& recommendations);
		double cosineSimilarity(const Vector& userVector,const Vector& bookVector) const;
		vector<Recommendation> generateRecommendations(const ReaderProfile& profile,const vector<Book*>& allBooks,int topN);
};

#endif