//---------------------------------------------------------------------------

#ifndef MESH_VERTEX_H
#define MESH_VERTEX_H

#include <vector>

#include "atc/math/vector.hpp"

#include <boost/serialization/vector.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Geometry
	{
		class Face;
		class Group;
		
		class Vertex
		{
			public:
				Vertex();
				Vertex(Vertex* src);
				Vertex(Math::Vector loc);

				Math::Vector& location();
				void location(Math::Vector location);

				Group* element();
				void element(Group* element);

				std::vector<Face*>& faces();
				Face* face(unsigned int index);
				void addFace(Face* newFace);

				ATC::Math::Vector averageNormal();
				
				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					ar & m_location;
					ar & m_element;
					ar & m_faces;
				}

			private:
				Math::Vector m_location;
				Group* m_element;
				std::vector<Face*> m_faces;
		};
	}
}

#endif
