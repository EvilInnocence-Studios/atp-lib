// MyTestSuite.h
#include <cxxtest/TestSuite.h>
#include <algorithm>

#include "atc/algorithms.hpp"

class INNTestSuite : public CxxTest::TestSuite 
{
	public:
		void testBasic( void )
		{
			//Assign a test point
			ATC::Math::Vector testPoint(0.0,0.0,0.0);

			//Create point lists
			ATC::Math::PointList pointsReference;
			ATC::Math::PointList pointsShuffled;
			ATC::Math::PointList pointsFound;

			//Allocate a random array of points with increasing distance from the test point
			TS_TRACE("Generating random points");
			double length;
			for(length=1.0;length<10000.0;length++)
			{
				pointsReference.push_back(testPoint + ATC::Math::VRandom(length));
			}

			//Shuffle the reference points
			TS_TRACE("Shuffling points");
			pointsShuffled = pointsReference;
			std::random_shuffle(pointsShuffled.begin(),pointsShuffled.end());

			//Assign the shuffled points to the nearest neighbor algorithm
			TS_TRACE("Creating INN object");
			ATC::Algorithms::IncrementalNearestNeighbor algo(pointsShuffled);

			//Find the points in order of increasing distance from the test point
			TS_TRACE("Finding points");
			algo.clearQueue();
			while(!algo.empty())
			{
				pointsFound.push_back(algo.next(testPoint).object());
			}

			TS_TRACE("Checking point lists for equality");

			//Make sure we found all of the points
			TS_ASSERT_EQUALS(pointsReference.size(),pointsFound.size());

			//Make sure we found them in the right order
			unsigned int i;
			for(i=0;i<pointsReference.size();i++)
			{
				TS_ASSERT_EQUALS(pointsReference[i],pointsFound[i]);
			}
		}
};
