#ifndef ALGORITHMS_TRANSFORMER_H
#define ALGORITHMS_TRANSFORMER_H

#include <vector>
#include <string>
#include <map>
#include <iostream>
#include <fstream>

#include "atc/math.hpp"
#include "inn.hpp"

#include <boost/serialization/string.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Geometry
	{
		class Diff;
		class Mesh;
		class Vertex;
	}

	namespace Algorithms
	{
		class IncrementalNearestNeighbor;

		class Transformer
		{
			public:
				enum AlgorithmType {ALGO_CLOSEST, ALGO_DIRECTIONAL};
				enum InfluenceMode {MODE_FIXED, MODE_ADAPTIVE};
				enum SideMode {SIDE_ALL, SIDE_LEFT, SIDE_RIGHT};

				Transformer(Geometry::Mesh* src = NULL, Geometry::Mesh* target = NULL);
				Transformer(Geometry::Mesh* src, Geometry::Diff* d);
				~Transformer();

				void addVertices(std::vector<Math::Vector>& source);
				void addDiff(std::vector<Math::Vector>& source, std::vector<Math::Vector>& target);
				void addDiff(Geometry::Diff* diff);

				ATC::Math::PointList source();
				ATC::Math::PointList target();
				ATC::Geometry::Diff diff();

				void rebuild();

				void useFixedInfluences(unsigned int n = 10);
				void numFixedPoints(unsigned int n);
				unsigned int numFixedPoints();

				void useSkirt(bool s);
				bool useSkirt();

				void useAdaptiveInfluences(float minDist = 0.1f, unsigned int minPoints = 10, float maxDist = 10.0f, unsigned int maxPoints = 100);
				void minAdaptiveDistance(float dist);
				float minAdaptiveDistance();
				void maxAdaptiveDistance(float dist);
				float maxAdaptiveDistance();
				void minAdaptivePoints(unsigned int n);
				unsigned int minAdaptivePoints();
				void maxAdaptivePoints(unsigned int n);
				unsigned int maxAdaptivePoints();

				void falloff(float f);
				float falloff();

				void fade(float f);
				float fade();

				void algorithm(AlgorithmType algo);
				AlgorithmType algorithm();

				void serialize(std::string fileName);
				void unserialize(std::string fileName);

				void clearQueue();
				ATC::Math::Vector next(ATC::Math::Vector point);
				
				void rebuildTree();
				
				void convertInPlace(Geometry::Mesh* subject, std::set<std::string> signedGroups = std::set<std::string>());
				std::auto_ptr<Geometry::Mesh> convert(Geometry::Mesh* subject, std::set<std::string> signedGroups = std::set<std::string>());
				std::vector<Math::Vector> convert(std::vector<Geometry::Vertex*>& points);
				Math::Vector convert(Math::Vector point, SideMode side = SIDE_ALL);

				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					ar & m_nnAlgorithm;
					ar & m_source;
					ar & m_diff;
					ar & m_numFixedPoints;
					ar & m_numMinAdaptivePoints;
					ar & m_numMaxAdaptivePoints;
					ar & m_minAdaptiveDistance;
					ar & m_maxAdaptiveDistance;
					ar & m_falloff; 
					ar & m_convertRigidly; 
					ar & m_useRigidInTransform;
					ar & m_algo;
					ar & m_influenceMode;
					ar & m_fadeDist;
				}

			private:

				void initialize(Geometry::Mesh* src = NULL, Geometry::Mesh* target = NULL);

				float influenceValue(float dist, float distMax);

				std::vector<ATC::DataStructures::KdTree::Point> getInfluencePoints(ATC::Math::Vector point);
				std::vector<ATC::DataStructures::KdTree::Point> getInfluencePointsClosest(ATC::Math::Vector point);
				std::vector<ATC::DataStructures::KdTree::Point> getInfluencePointsDirectional(ATC::Math::Vector point);
				std::vector<ATC::DataStructures::KdTree::Point> getInfluencePointsInternal(ATC::Math::Vector point);
				std::vector<ATC::DataStructures::KdTree::Point> getInfluencePointsInternalFixed(ATC::Math::Vector point);
				std::vector<ATC::DataStructures::KdTree::Point> getInfluencePointsInternalAdaptive(ATC::Math::Vector point);

				IncrementalNearestNeighbor* m_nnAlgorithm;
				Math::PointList* m_source;
				Geometry::Diff* m_diff;
				unsigned int m_numFixedPoints, m_numMinAdaptivePoints, m_numMaxAdaptivePoints;
				float m_falloff, m_fadeDist, m_minAdaptiveDistance, m_maxAdaptiveDistance;
				bool m_convertRigidly;
				bool m_useSkirt;
				bool m_useRigidInTransform;
				AlgorithmType m_algo;
				InfluenceMode m_influenceMode;
				SideMode m_sideMode;
		};
	}
}

#endif
