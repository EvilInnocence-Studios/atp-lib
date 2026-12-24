#ifndef GEOMETRY_FACE_H
#define GEOMETRY_FACE_H

#include <vector>

#include "atc/math/vector.hpp"

#include <boost/serialization/vector.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Geometry
	{
		class Group;
		class Vertex;
		
		class Face
		{
			public:
				class Point
				{
					public:
						Point() : vertex(NULL), texture(NULL), normal(NULL) {};
						void setFace(Face* face);

						Vertex* vertex;
						Vertex* texture;
						Vertex* normal;

						template<class Archive>
						void serialize(Archive & ar, const unsigned int version)
						{
							ar & vertex;
							ar & texture;
							ar & normal;
						}
				};

				Face();

				void addVertex(Point vertex);
				void reverseVertexOrdering();

				Group* group();
				void group(Group* group);
				std::string groupName();

				Group* material();
				void material(Group* group);
				std::string materialName();

				Group* element();
				void element(Group* element);
			
				Point& vertex(unsigned int index);
				unsigned int size();

				float area();
				ATC::Math::Vector center();

				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					ar & m_group;
					ar & m_material;
					ar & m_element;
					ar & m_vertices;
				}

			private:
				Group* m_group;
				Group* m_material;
				Group* m_element;
				std::vector<Point> m_vertices;
		};
	}
}

#endif
