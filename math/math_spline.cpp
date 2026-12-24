#include "spline.hpp"

#include "atc/string.hpp"

namespace ATC
{
	namespace Math
	{
		VectorSpline::VectorSpline() : Spline(ATC::Math::Vector::Null)
		{
		}

		FloatSpline::FloatSpline() : Spline(0.0f)
		{
		}

		FloatSpline FloatSpline::createFromString(std::string values)
		{
			typedef std::pair<float, float> Point;

			//Split ALL THE THINGS!!
			std::vector<std::string> parts = ATC::String::explode(",", ATC::String::trim(values));  //Coordinate pairs are separated by commas
			std::vector<Point> points;
			FOREACH(parts, part)
			{
				std::vector<std::string> coordinates = ATC::String::explode(":", ATC::String::trim(*part)); //XY coordinates are separated by colons
				std::pair<float, float> point;
				point.first = ATC::String::fromString<float>(ATC::String::trim(coordinates[0]));
				point.second = ATC::String::fromString<float>(ATC::String::trim(coordinates[1]));
				points.push_back(point);
			}
			
			//Create the spline
			FloatSpline spline;

			//Get the number of points
			unsigned int numPoints = points.size();

			//Add first point
			spline.addCorner(points[0].first, points[0].second);
			
			//Add middle points
			for(unsigned int i=1; i<numPoints-1; i++)
			{
				//Get the previous, current, and next points
				 Point p = points[i-1];
				 Point c = points[i];
				 Point n = points[i+1];

				 //Nasty math follows to calculate "average" slope of two lines intersecting at the current point

				 //Get the lengths of the two line segments
				 float L = sqrt(pow(c.second - p.second, 2.0f) + pow(c.first - p.first, 2.0f));			// L = Length of first line segment
				 float M = sqrt(pow(n.second - c.second, 2.0f) + pow(n.first - c.first, 2.0f));			// M = Length of second line segment

				 //Continue the second line segment back past the current point, and create a congruent
				 //right triangle with a hypotenuse of the same length as the first line segment
				 float d = (L/M) * (n.first - c.first);													// d = Length of bottom leg of congruent right triangle

				 //Then, find the endpoint of the congruent triangle's hypotenuse
				 float s = (n.second - c.second) / (n.first - c.first);									// s = Slope of the second line segment
				 float x = c.first - d;																	// x = X-coordinate of endpoint
				 float y = c.second - d * s;															// y = Y-coordinate of endpoint

				 //Average the found endpoint with the beginning endpoint of the first segment
				 //to get a point on the "median" line
				 float mx = (p.first + x) / 2.0f;														// mx = X-coordinate of point on median line
				 float my = (p.second + y) / 2.0f;														// my = Y-coordinate of point on median line

				 //Use median endpoint and current point to calculate slope of median line
				 float ms = (c.second - my) / (c.first - mx);											// ms = Slope of median line

				 //Add the point
				 spline.addBezier(c.first, c.second, ms);
			}

			//Add last point
			spline.addCorner(points[numPoints-1].first, points[numPoints-1].second);

			//Rebuild the spline
			spline.rebuild();

			return spline;
		}
	}
}