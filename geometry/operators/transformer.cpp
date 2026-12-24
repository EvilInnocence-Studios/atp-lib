#include "transformer.hpp"

#include "atc/logging.hpp"
#include "atc/string.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			Transformer::Transformer()
			{
			}

			Transformer::~Transformer()
			{
			}

			void Transformer::transformMesh(Mesh* mesh)
			{
				int numVertices = mesh->vertices().size();
				#pragma omp parallel for
				for(int i=0; i<numVertices; i++)
				{
					try {
						ATC::Geometry::Vertex* curVertex = mesh->vertex(i);
						curVertex->location(this->transform(curVertex->location()));
					}
					catch(...) {
						LOG_ERROR("Unknown error transforming mesh vertex " + ATC::String::toString<>(i));
					}
				}
			}
		}
	}
}