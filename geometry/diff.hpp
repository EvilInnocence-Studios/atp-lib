#ifndef GEOMETRY_DIFF_H
#define GEOMETRY_DIFF_H

#include <map>
#include <iostream>
#include <fstream>

#include "atc/math.hpp"

#include <boost/serialization/map.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Geometry
	{
		class Mesh;

		typedef std::map<unsigned int, Math::Vector>::iterator DiffIterator;

		class Diff
		{
			public:
				Diff();
				Diff(Diff& src);
				Diff(Mesh* src, Mesh* target = NULL);

				Math::Vector& vertex(unsigned int index);
				void vertex(unsigned int index, Math::Vector point);

				void add(Diff* d);
				void add(Diff& d);

				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					ar & m_points;
				}
			private:
				friend class boost::serialization::access;

				std::map<unsigned int, Math::Vector> m_points;
		};
	}
}

#endif