#include "face.hpp"
#include "vertex.hpp"
#include "group.hpp"

#include "atc/atc.hpp"

namespace ATC
{
	namespace Geometry
	{
		void Face::Point::setFace(Face* face)
		{
			if(vertex != NULL)  vertex->addFace(face);
			if(texture != NULL) texture->addFace(face);
			if(normal != NULL)  normal->addFace(face);
		}

		Face::Face()
		{
			m_group = NULL;
			m_material = NULL;
			m_element = NULL;
		}

		void Face::addVertex(Face::Point vertex)
		{
			vertex.setFace(this);
			m_vertices.push_back(vertex);
		}

		void Face::reverseVertexOrdering()
		{
			std::vector<Point> verticesReversed;

			FOREACH(m_vertices,curVertex)
			{
				verticesReversed.push_back(*curVertex);
			}
			m_vertices = verticesReversed;
		}

		Group* Face::group()
		{
			return m_group;
		}

		void Face::group(Group* group)
		{
			m_group = group;
		}

		std::string Face::groupName()
		{
			return m_group->name();
		}

		Group* Face::material()
		{
			return m_material;
		}

		void Face::material(Group* material)
		{
			m_material = material;
		}

		std::string Face::materialName()
		{
			return m_material->name();
		}

		Group* Face::element()
		{
			return m_element;
		}

		void Face::element(Group* element)
		{
			m_element = element;
		}

		Face::Point& Face::vertex(unsigned int index)
		{
			return m_vertices[index];
		}

		unsigned int Face::size()
		{
			return (unsigned int)(m_vertices.size());
		}

		float Face::area()
		{
			float areaTotal = 0.0f;
			for(unsigned i=2;i<size();i++)
			{
				ATC::Math::Vector p1 = m_vertices[ i ].vertex->location();
				ATC::Math::Vector p2 = m_vertices[i-1].vertex->location();
				ATC::Math::Vector p3 = m_vertices[i-2].vertex->location();

				float area = 0.5f * ((p2-p1)^(p3-p1)).length();
				if(area < 0.0f) area = -area;
				areaTotal += area;
			}

			return areaTotal;
		}

		ATC::Math::Vector Face::center()
		{
			ATC::Math::Vector avg;
			unsigned int numVertices = size();
			for(unsigned int i=0; i<numVertices; i++)
			{
				avg += vertex(i).vertex->location();
			}
			avg /= (float)numVertices;

			return avg;
		}
	}
}
