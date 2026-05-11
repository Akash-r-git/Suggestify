#include "../headers/RecommendationEngine.h"

void RecommendationEngine::sortBooksBySimilarity(vector<Recommendation>& recommendations)
{
	for(int i=0;i<recommendations.size()-1;i++)
	{
		for(int j=i+1;j<recommendations.size();j++)
		{
			if(recommendations[i].getSimilarityScore() < recommendations[j].getSimilarityScore())
			{
				swap(recommendations[i],recommendations[j]);
			}
		}
	}
}

double RecommendationEngine::cosineSimilarity(const Vector& userVector,const Vector& bookVector) const
{
	double magUserVector = userVector.magnitude();
	double magBookVector = bookVector.magnitude();

	if(magUserVector == 0 || magBookVector == 0)
	{
		return 0.0;
	}

	return (userVector * bookVector) / (magUserVector * magBookVector);
}

vector<Recommendation> RecommendationEngine::generateRecommendations(const ReaderProfile& profile,const vector<Book*>& allBooks,int topN)
{
	vector<Recommendation> recommendations;

	for(int i=0;i<allBooks.size();i++)
	{
		Recommendation rec;
		rec.setBook(allBooks[i]);
		rec.setSimilarityScore(cosineSimilarity(profile.getUserPreferenceVector(),allBooks[i]->getFeatureVector()));
		recommendations.push_back(rec);
	}

	sortBooksBySimilarity(recommendations);

	if(topN > recommendations.size())
	{
		topN = recommendations.size();
	}

	vector<Recommendation> topRecommendations;
	for(int i=0;i<topN;i++)
	{
		topRecommendations.push_back(recommendations[i]);
	}

	return topRecommendations;
}