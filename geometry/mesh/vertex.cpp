#include "vertex.hpp"
#include "face.hpp"

#include "atc/atc.hpp"

namespace ATC
{
	namespace Geometry
	{
		Vertex::Vertex()
		{
			m_element = NULL;
		}

		Vertex::Vertex(Vertex* src)
		{
			m_element = NULL;
			m_location = src->m_location;
		}

		Vertex::Vertex(Math::Vector loc)
		{
			m_element = NULL;
			m_location = loc;
		}

		Math::Vector& Vertex::location()
		{
			return m_location;
		}

		void Vertex::location(Math::Vector location)
		{
			m_location = location;
		}

		Group* Vertex::element()
		{
			return m_element;
		}

		void Vertex::element(Group* element)
		{
			m_element = element;
		}

		std::vector<Face*>& Vertex::faces()
		{
			return m_faces;
		}

		Face* Vertex::face(unsigned int index)
		{
			return m_faces[index];
		}

		void Vertex::addFace(Face* newFace)
		{
			unsigned int i;
			for(i=0;i<m_faces.size();i++)
			{
				if(newFace == m_faces[i]) return;
			}

			m_faces.push_back(newFace);
		}

		ATC::Math::Vector Vertex::averageNormal()
		{
			ATC::Math::Vector normal = ATC::Math::Vector::Null;

			FOREACH(m_faces, face)
			{
				Face* curFace = *face;
				for(unsigned int i=0; i< curFace->size(); i++)
				{
					Face::Point& curPoint = curFace->vertex(i);
					if(curPoint.vertex != this) continue;
					normal += curPoint.normal->location();
				}
			}

			return normal.normalize();
		}
	}
}
