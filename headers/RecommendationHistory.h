#ifndef RECOMMENDATIONHISTORY_H
#define RECOMMENDATIONHISTORY_H

#include <iostream>
#include <vector>
#include "Recommendation.h"

using namespace std;

class RecommendationHistory
{
	private:
		vector<Recommendation> history;

	public:
		RecommendationHistory();

		void addRecommendation(const Recommendation& recommendation);
		vector<Recommendation> getHistory() const;

		void displayHistory() const;
};

#endif