#include "../headers/RecommendationHistory.h"

RecommendationHistory::RecommendationHistory()
{
}

void RecommendationHistory::addRecommendation(const Recommendation& recommendation)
{
	history.push_back(recommendation);
}

vector<Recommendation> RecommendationHistory::getHistory() const
{
	return history;
}

void RecommendationHistory::displayHistory() const
{
	if(history.empty())
	{
		cout<<"Recommendation history is empty."<<endl;
		return;
	}

	cout<<"Recommendation History:"<<endl;
	for(int i=0;i<history.size();i++)
	{
		Book* book = history[i].getBook();

		cout<<"["<<i+1<<"] ";
		if(book != NULL)
		{
			cout<<book->getTitle();

			if(book->getAuthor() != NULL)
				cout<<" by "<<book->getAuthor()->getName();
		}
		else
		{
			cout<<"Unknown Book";
		}

		cout<<" | Score: "<<history[i].getSimilarityScore() * 100<<"%"<<endl;
	}
}