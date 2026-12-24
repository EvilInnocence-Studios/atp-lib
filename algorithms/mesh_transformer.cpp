#include <iostream>
#include <fstream>

#include "transformer.hpp"
#include "atc/geometry.hpp"
#include "atc/atc.hpp"
#include "atc/string.hpp"
#include "atc/logging.hpp"

namespace ATC
{
	namespace Algorithms
	{
		Transformer::Transformer(Geometry::Mesh* src, Geometry::Mesh* target)
		{
			m_nnAlgorithm = NULL;
			m_source = NULL;
			m_diff = NULL;
			m_algo = ALGO_CLOSEST;
			m_influenceMode = MODE_FIXED;

			initialize(src,target);
		}

		Transformer::Transformer(Geometry::Mesh* src, Geometry::Diff* d)
		{
			m_nnAlgorithm = NULL;
			m_source = NULL;
			m_diff = NULL;

			initialize(src);
			m_diff = d;
		}

		Transformer::~Transformer()
		{
			if(m_nnAlgorithm != NULL) delete m_nnAlgorithm;
			if(m_source != NULL) delete m_source;
			if(m_diff != NULL) delete m_diff;
		}

		void Transformer::initialize(Geometry::Mesh* src, Geometry::Mesh* target)
		{
			useFixedInfluences(10);
			falloff(0.5f);
			fade(999999999999.0f);
			m_convertRigidly = true;
			m_useSkirt = false;
			m_useRigidInTransform = true;

			m_source = new Math::PointList();
			if(src != NULL)
			{
				unsigned int i;
				for(i=0;i<src->vertices().size();i++)
				{
					m_source->push_back(src->vertex(i)->location());
				}
			}

			m_nnAlgorithm = new IncrementalNearestNeighbor(m_source);
			
			if(src != NULL && target != NULL)
			{
				m_diff = new Geometry::Diff(src,target);
			}
			else
			{
				m_diff = new Geometry::Diff();
			}
		}

		void Transformer::addVertices(std::vector<Math::Vector>& source)
		{
			unsigned int i;
			for(i=0;i<source.size();i++)
			{
				m_source->push_back(source[i]);
			}
		}

		void Transformer::addDiff(std::vector<Math::Vector>& source, std::vector<Math::Vector>& target)
		{
			std::auto_ptr<Geometry::Diff> diff(new Geometry::Diff());

			unsigned int curVertexCount = (unsigned int)(m_source->size());

			unsigned int i;
			for(i=0;i<source.size();i++)
			{
				diff->vertex(curVertexCount+i,target[i]-source[i]);
			}

			addDiff(diff.get());
			addVertices(source);
		}

		void Transformer::addDiff(Geometry::Diff* diff)
		{
			m_diff->add(diff);
		}

		ATC::Math::PointList Transformer::source()
		{
			return *m_source;
		}

		ATC::Math::PointList Transformer::target()
		{
			ATC::Math::PointList target = *m_source;
			for(unsigned i = 0; i< target.size(); i++)
			{
				target[i] += m_diff->vertex(i);
			}

			return target;
		}

		ATC::Geometry::Diff Transformer::diff()
		{
			return *m_diff;
		}

		void Transformer::rebuild()
		{
			if(m_nnAlgorithm != NULL) delete m_nnAlgorithm;
			m_nnAlgorithm = new IncrementalNearestNeighbor(m_source);
		}

		void Transformer::useFixedInfluences(unsigned int n)
		{
			m_influenceMode = MODE_FIXED;
			numFixedPoints(n);
		}

		void Transformer::numFixedPoints(unsigned int n)
		{
			m_numFixedPoints = n;
		}
		
		unsigned int Transformer::numFixedPoints()
		{
			return m_numFixedPoints;
		}

		void Transformer::useSkirt(bool s)
		{
			m_useSkirt = s;
		}

		bool Transformer::useSkirt()
		{
			return m_useSkirt;
		}

		void Transformer::useAdaptiveInfluences(float minDist, unsigned int minPoints, float maxDist, unsigned int maxPoints)
		{
			m_influenceMode = MODE_ADAPTIVE;
			minAdaptiveDistance(minDist);
			maxAdaptiveDistance(maxDist);
			minAdaptivePoints(minPoints);
			maxAdaptivePoints(maxPoints);
		}

		void Transformer::minAdaptiveDistance(float dist)
		{
			m_minAdaptiveDistance = dist;
		}

		float Transformer::minAdaptiveDistance()
		{
			return m_minAdaptiveDistance;
		}

		void Transformer::maxAdaptiveDistance(float dist)
		{
			m_maxAdaptiveDistance = dist;
		}

		float Transformer::maxAdaptiveDistance()
		{
			return m_maxAdaptiveDistance;
		}

		void Transformer::minAdaptivePoints(unsigned int n)
		{
			m_numMinAdaptivePoints = n;
		}

		unsigned int Transformer::minAdaptivePoints()
		{
			return m_numMinAdaptivePoints;
		}

		void Transformer::maxAdaptivePoints(unsigned int n)
		{
			m_numMaxAdaptivePoints = n;
		}

		unsigned int Transformer::maxAdaptivePoints()
		{
			return m_numMaxAdaptivePoints;
		}

		void Transformer::falloff(float f)
		{
			m_falloff = -f;
		}

		void Transformer::algorithm(Transformer::AlgorithmType algo)
		{
			m_algo = algo;
		}

		Transformer::AlgorithmType Transformer::algorithm()
		{
			return m_algo;
		}

		float Transformer::falloff()
		{
			return -m_falloff;
		}

		void Transformer::fade(float f)
		{
			m_fadeDist = f;
		}

		float Transformer::fade()
		{
			return m_fadeDist;
		}
		
		void Transformer::rebuildTree()
		{
			if(m_nnAlgorithm != NULL) delete m_nnAlgorithm;
			m_nnAlgorithm = new IncrementalNearestNeighbor(*m_source);
			m_nnAlgorithm->clearQueue();
		}

		std::auto_ptr<Geometry::Mesh> Transformer::convert(Geometry::Mesh* subject, std::set<std::string> signedGroups)
		{
			LOG_DEBUG("Copying mesh");
			std::auto_ptr<Geometry::Mesh> subjectConverted(new Geometry::Mesh(subject));

			LOG_DEBUG("Converting mesh");
			convertInPlace(subjectConverted.get(), signedGroups);

			LOG_DEBUG("Done converting mesh");
			return subjectConverted;
		}

		void Transformer::convertInPlace(Geometry::Mesh* subject, std::set<std::string> signedGroups)
		{
			int numVertices = 0;
			try {
				numVertices = subject->vertices().size();
			}
			catch(...) {
				LOG_ERROR("Could not get vertex count");
			}

			LOG_DEBUG("Converting mesh in place");

			#pragma omp parallel for
			for(int i = 0; i<numVertices; i++)
			{
				try {
					Geometry::Vertex* curVertex;
					Transformer::SideMode mode;
					Math::Vector newPoint;

					try {
						curVertex = subject->vertex(i);

						//TODO:  Set side mode
						mode = Transformer::SIDE_ALL;
						Geometry::Mesh::FaceList faces = curVertex->faces();
						FOREACH(faces,face)
						{
							std::string name = ATC::String::toLower((*face)->groupName());
							FOREACH(signedGroups,bone)
							{
								if(name == "r" + *bone) mode = Transformer::SIDE_RIGHT;
								if(name == "l" + *bone) mode = Transformer::SIDE_LEFT;
							}
						}
					}
					catch(...) {
						LOG_ERROR("Unkown error initializing conversion for mesh point");
					}

					try {
						newPoint = convert(curVertex->location(),mode);
					}
					catch(...) {
						LOG_ERROR("Unknown error converting mesh point");
					}

					try {
						curVertex->location(newPoint);
					}
					catch(...) {
						LOG_ERROR("Unknown error assigning transformed mesh point");
					}
				}
				catch(...) {
					LOG_ERROR("Unknown error");
				}
			}
		}
		
		std::vector<Math::Vector> Transformer::convert(std::vector<Geometry::Vertex*>& points)
		{
			std::vector<Math::Vector> converted;

			int numPoints = points.size();
			#pragma omp parallel for
			for(int i=0;i<numPoints;i++)
			{
				try {
					converted.push_back(convert(points[i]->location()));
				}
				catch(...) {
					LOG_ERROR("Unknown error converting point " + ATC::String::toString<>(i) + " in point list");
				}
			}

			return converted;
		}

		void Transformer::clearQueue()
		{
			m_nnAlgorithm->clearQueue();
		}

		ATC::Math::Vector Transformer::next(ATC::Math::Vector point)
		{
			return m_nnAlgorithm->next(point).object();
		}

		std::vector<ATC::DataStructures::KdTree::Point> Transformer::getInfluencePoints(ATC::Math::Vector point)
		{
			switch(m_algo)
			{
				case ALGO_DIRECTIONAL:
					return getInfluencePointsDirectional(point);
					break;
				case ALGO_CLOSEST:
				default:
					return getInfluencePointsClosest(point);
					break;
			}
		}

		std::vector<ATC::DataStructures::KdTree::Point> Transformer::getInfluencePointsClosest(ATC::Math::Vector point)
		{
			return getInfluencePointsInternal(point);
		}

		std::vector<ATC::DataStructures::KdTree::Point> Transformer::getInfluencePointsDirectional(ATC::Math::Vector point)
		{
			//Find closest point
			m_nnAlgorithm->clearQueue();
			ATC::Math::Vector closest = m_nnAlgorithm->next(point).object();

			//Determine reference radius
			float radius = (closest - point).length();

			//Calculate 14 reference points (6 faces + 8 corners)
			//Find closest point to each reference point
			std::vector<ATC::DataStructures::KdTree::Point> influencePoints;
			for(int x=-1; x<=1; x++)
			{
				for(int y=-1; y<=1; y++)
				{
					for(int z=-1; z<=1; z++)
					{
						if(x==0 && y==0 && z==0) continue;
						if(x==0 && y!=0 && z!=0) continue;
						if(x!=0 && y==0 && z!=0) continue;
						if(x!=0 && y!=0 && z==0) continue;

						ATC::Math::Vector refPoint = ATC::Math::Vector((float)x,(float)y,(float)z).normalize()*radius + point;

						std::vector<ATC::DataStructures::KdTree::Point> influencePointsTemp = getInfluencePointsInternal(refPoint);
						influencePoints.insert(influencePoints.end(),influencePointsTemp.begin(),influencePointsTemp.end());
					}
				}
			}

			return influencePoints;
		}

		std::vector<ATC::DataStructures::KdTree::Point> Transformer::getInfluencePointsInternal(ATC::Math::Vector point)
		{
			switch(m_influenceMode)
			{
				case MODE_ADAPTIVE:
					return getInfluencePointsInternalAdaptive(point);
					break;
				case MODE_FIXED:
				default:
					return getInfluencePointsInternalFixed(point);
					break;
			}
		}

		std::vector<ATC::DataStructures::KdTree::Point> Transformer::getInfluencePointsInternalFixed(ATC::Math::Vector point)
		{
			std::vector<ATC::DataStructures::KdTree::Point> influencePoints;
			m_nnAlgorithm->clearQueue();
			while(influencePoints.size() < m_numFixedPoints && !m_nnAlgorithm->empty())
			{
				ATC::DataStructures::KdTree::Point infPoint = m_nnAlgorithm->next(point);
				if(m_sideMode == SIDE_ALL
					|| m_sideMode == SIDE_RIGHT && infPoint.object().x <= 0.0f
					|| m_sideMode == SIDE_LEFT  && infPoint.object().x >= 0.0f
				)
				{
					influencePoints.push_back(infPoint);
				}
			}

			return influencePoints;
		}

		std::vector<ATC::DataStructures::KdTree::Point> Transformer::getInfluencePointsInternalAdaptive(ATC::Math::Vector point)
		{
			m_nnAlgorithm->clearQueue();
			float dist = (m_nnAlgorithm->next(point).object() - point).length();
			
			unsigned int oldFixedPoints = numFixedPoints();
			if(dist < minAdaptiveDistance())
			{
				numFixedPoints(minAdaptivePoints());
			}
			else if(dist > maxAdaptiveDistance())
			{
				numFixedPoints(maxAdaptivePoints());
			}
			else
			{
				float dy = (float)(maxAdaptivePoints() - minAdaptivePoints());
				float dx = maxAdaptiveDistance() - minAdaptiveDistance();
				float m = dy/dx;
				float b = (float)minAdaptivePoints() - m * minAdaptiveDistance();
				numFixedPoints((unsigned int)(m * dist + b));
			}
			std::vector<ATC::DataStructures::KdTree::Point> influencePoints = getInfluencePointsInternalFixed(point);
			numFixedPoints(oldFixedPoints);
			return influencePoints;
		}

		//TODO:  Add optimizations - same side only, etc.
		Math::Vector Transformer::convert(Math::Vector point, Transformer::SideMode mode)
		{
			try {
				unsigned int i;

				//Get influence points
				m_sideMode = mode;
				std::vector<ATC::DataStructures::KdTree::Point> influencePoints = getInfluencePoints(point);

				unsigned int numPoints = (unsigned int)influencePoints.size();

				//Bail out if we didn't get any influence points
				if(numPoints == 0) return point;

				//Quick calculation if we only have one point
				if(numPoints == 1) return point + m_diff->vertex(influencePoints[0].index());

				//Calculate influence amounts
				float distMax = (influencePoints[numPoints-1].object()-point).length();
				float distMin = (influencePoints[0].object()-point).length();

				float totalInfluenceValue = 0.0;
				std::vector<float> influenceValues;
				for(i=0;i<numPoints;i++)
				{
					float dist = (influencePoints[i].object()-point).length();
					float influenceAmount = influenceValue(dist,distMax);
					influenceValues.push_back(influenceAmount);
					totalInfluenceValue += influenceAmount;
				}

				//Calculate fade
				float fade = distMin < m_fadeDist
					? 1.0f - distMin/m_fadeDist
					: 0.0f;
				fade = fade*fade;

				//Normalize influences
				for(i=0;i<numPoints;i++)
				{
					influenceValues[i] *= fade / totalInfluenceValue;
				}

				//Convert point
				Math::Vector pointConverted = point;
				for(i=0;i<numPoints;i++)
				{
					pointConverted += influenceValues[i] * m_diff->vertex(influencePoints[i].index());
				}

				//Fix skirt pinching
				if(useSkirt())
				{
					bool origPositive = point.x > 0;
					bool dltaPositive = pointConverted.x - point.x > 0;
					if(origPositive != dltaPositive)
					{
						pointConverted.x = point.x;
					}
				}

				return pointConverted;
			}
			catch(...) {
				LOG_ERROR("Exception when converting mesh point");
			}

			return Math::Vector();
		}

		float Transformer::influenceValue(float dist, float distMax)
		{
			static float minDist = 0.000000000001f;
			if(dist < minDist) dist = minDist;
			if(distMax < minDist) distMax = minDist;

			return pow(dist,m_falloff) - pow(distMax,m_falloff);
		}

		void Transformer::serialize(std::string fileName)
		{
			std::ofstream outFile;
			outFile.open(fileName.c_str(),std::ios::binary);
			boost::archive::binary_oarchive archive(outFile);
			archive << *this;
			outFile.close();
		}

		void Transformer::unserialize(std::string fileName)
		{
			std::ifstream inFile;
			inFile.open(fileName.c_str(),std::ios::binary);
			boost::archive::binary_iarchive archive(inFile);
			archive >> *this;
			inFile.close();
		}
	}
}
