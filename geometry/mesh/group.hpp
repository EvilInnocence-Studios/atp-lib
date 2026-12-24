//---------------------------------------------------------------------------

#ifndef MESH_GROUP_H
#define MESH_GROUP_H

#include <vector>
#include <map>
#include <string>

#include "atc/math/vector.hpp"

#include <boost/serialization/string.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Geometry
	{
		class Face;
		class Vertex;
		
		class Group
		{
			public:
				Group(){}

				std::string name();
				void name(std::string name);

				std::vector<Face*>& faces();
				Face* face(unsigned int index);
				void addFace(Face* face);

				std::vector<Vertex*>& vertices();
				Vertex* vertex(unsigned int index);
				void addVertex(Vertex* vertex);
				void deleteVertex(Vertex* vertex);

				unsigned int groupVertexIndex(Vertex* vertex);

				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					ar & m_name;
					ar & m_faces;
					ar & m_vertices;
				}

			private:
				std::string m_name;
				std::vector<Face*> m_faces;
				std::vector<Vertex*> m_vertices;
				std::map<Vertex*, unsigned int> m_vertexIndex;
		};
	}
}

#endif
