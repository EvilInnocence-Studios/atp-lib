#include "coordinate_transformer.hpp"
#include "atc/geometry/mesh/mesh.hpp"

#include "atc/logging.hpp"
#include "atc/string.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			ATC::Math::CoordinateSystem& CoordinateTransformer::system()
			{
				return m_system;
			}

			void CoordinateTransformer::toAbsolute(Mesh* mesh)
			{
				//Convert vertices
				int numVertices = mesh->vertices().size();
				#pragma omp parallel for
				for(int i=0; i<numVertices; i++)
				{
					try {
						ATC::Geometry::Vertex* curVertex = mesh->vertex(i);
						curVertex->location(m_system.convertToAbsolute(curVertex->location()));
					}
					catch(...) {
						LOG_ERROR("Unknown error converting mesh vertex " + ATC::String::toString<>(i) + " to absolute coordinates");
					}
				}

				//Covert normals
				ATC::Math::Vector nullVector = m_system.convertToAbsolute(ATC::Math::Vector::Null);
				int numNormals = mesh->normals().size();
				#pragma omp parallel for
				for(int i=0; i<numNormals; i++)
				{
					try {
						ATC::Geometry::Vertex* curNormal = mesh->normal(i);
						curNormal->location(m_system.convertToAbsolute(curNormal->location()) - nullVector);
					}
					catch(...) {
						LOG_ERROR("Unknown error converting mesh normal " + ATC::String::toString<>(i) + " to absolute coordinates");
					}
				}
			}

			void CoordinateTransformer::toRelative(Mesh* mesh)
			{
				//Convert vertices
				int numVertices = mesh->vertices().size();
				#pragma omp parallel for
				for(int i=0; i<numVertices; i++)
				{
					try {
						ATC::Geometry::Vertex* curVertex = mesh->vertex(i);
						curVertex->location(m_system.convertToRelative(curVertex->location()));
					}
					catch(...) {
						LOG_ERROR("Unknown error converting mesh vertex " + ATC::String::toString<>(i) + " to relative coordinates");
					}
				}

				//Covert normals
				ATC::Math::Vector nullVector = m_system.convertToRelative(ATC::Math::Vector::Null);
				int numNormals = mesh->normals().size();
				#pragma omp parallel for
				for(int i=0; i<numNormals; i++)
				{
					try {
						ATC::Geometry::Vertex* curNormal = mesh->normal(i);
						curNormal->location(m_system.convertToRelative(curNormal->location()) - nullVector);
					}
					catch(...) {
						LOG_ERROR("Unknown error converting mesh normal " + ATC::String::toString<>(i) + " to relative coordinates");
					}
				}
			}
		}
	}
}
