#include "group.hpp"
#include "face.hpp"
#include "vertex.hpp"

#include <map>

namespace ATC
{
	namespace Geometry
	{
		std::string Group::name()
		{
			return m_name;
		}

		void Group::name(std::string name)
		{
			m_name = name;
		}

		std::vector<Face*>& Group::faces()
		{
			return m_faces;
		}

		Face* Group::face(unsigned int index)
		{
			return m_faces[index];
		}

		void Group::addFace(Face* face)
		{
			m_faces.push_back(face);
		}

		std::vector<Vertex*>& Group::vertices()
		{
			return m_vertices;
		}

		Vertex* Group::vertex(unsigned int index)
		{
			return m_vertices[index];
		}

		void Group::addVertex(Vertex* vertex)
		{
			m_vertexIndex[vertex] = m_vertices.size();
			m_vertices.push_back(vertex);
		}

		void Group::deleteVertex(Vertex* vertex)
		{
		}

		unsigned int Group::groupVertexIndex(Vertex* vertex)
		{
			return m_vertexIndex[vertex];
		}
	}
}
