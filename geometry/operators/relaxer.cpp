#include "relaxer.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			Relaxer::Relaxer()
			{
				m_force = 1.0f;
				m_delta = 0.0001f;
				m_iterations = 100;
				m_mode = CENTERS;
			}

			Relaxer::~Relaxer()
			{
			}

			void Relaxer::addVertex(ATC::Math::Vector* v)
			{
				m_vertices.insert(v);
			}

			void Relaxer::link(ATC::Math::Vector* v1, ATC::Math::Vector* v2, float stiffness)
			{
				LinkParams params;
				params.distance = ((*v1) - (*v2)).length();
				params.stiffness = stiffness;

				if(m_vertices.find(v1) != m_vertices.end())
				{
					m_links[v1][v2] = params;
				}

				if(m_vertices.find(v2) != m_vertices.end())
				{
					m_links[v2][v1] = params;
				}
			}

			void Relaxer::iterations(unsigned int i)
			{
				m_iterations = i;
			}

			unsigned int Relaxer::iterations()
			{
				return m_iterations;
			}

			void Relaxer::delta(float d)
			{
				m_delta = d;
			}

			float Relaxer::delta()
			{
				return m_delta;
			}

			void Relaxer::force(float f)
			{
				m_force = f;
			}

			float Relaxer::force()
			{
				return m_force;
			}

			void Relaxer::mode(Relaxer::Mode m)
			{
				m_mode = m;
			}

			Relaxer::Mode Relaxer::mode()
			{
				return m_mode;
			}

			void Relaxer::relaxByCenters()
			{
				Relaxer::Mode oldMode = m_mode;
				m_mode = CENTERS;
				relax();
				m_mode = oldMode;
			}

			void Relaxer::relaxByFaces()
			{
				Relaxer::Mode oldMode = m_mode;
				m_mode = FACES;
				relax();
				m_mode = oldMode;
			}

			void Relaxer::relax()
			{
				unsigned int iterations = 0;
				float deltaMax = m_delta + 1;

				while(iterations < m_iterations && deltaMax > m_delta)
				{
					VertexDeltas deltas;

					float deltaMax = 0.0f;
					switch(m_mode)
					{
						case CENTERS:	deltas = _relaxByCenters();	break;
						case FACES:		deltas = _relaxByFaces();	break;
					}

					FOREACH(deltas,delta)
					{
						float deltaMag = delta->second.length();
						if(deltaMag > deltaMax) deltaMax = deltaMag;
					}

					//Update the vertex positions
					FOREACH(deltas,delta)
					{
						(*(delta->first)) += delta->second;
					}

					iterations++;
				}
			}

			Relaxer::VertexDeltas Relaxer::_relaxByCenters()
			{
				VertexDeltas deltas;

				FOREACH(m_links,linkList)
				{
					ATC::Math::Vector* v1 = linkList->first;
					deltas[v1] = ATC::Math::Vector::Null;
					FOREACH(linkList->second,link)
					{
						ATC::Math::Vector* v2 = link->first;

						float stiffness = link->second.stiffness;
						//float distRef = link->second.distance;

						ATC::Math::Vector fullDelta = (*v2)-(*v1);
						//stiffness *= fullDelta.length()/distRef;
						//stiffness *= fullDelta.length();
						deltas[v1] += stiffness/(fabs(stiffness)+1.0f) * fullDelta;
					}
				}

				return deltas;
			}

			Relaxer::VertexDeltas Relaxer::_relaxByFaces()
			{
				VertexDeltas deltas;

				//Calculate the deltas
				FOREACH(m_links,linkList)
				{
					ATC::Math::Vector* v1 = linkList->first;
					deltas[v1] = ATC::Math::Vector::Null;

					//Calculate the scaling factor;
					float lengthTotalRef = 0.0f;
					float lengthTotalActual = 0.0f;
					FOREACH(linkList->second,link)
					{
						ATC::Math::Vector* v2 = link->first;
						lengthTotalActual += ((*v2)-(*v1)).length();

						lengthTotalRef += link->second.distance;
					}
					float scalingFactor = lengthTotalActual / lengthTotalRef;
					if(scalingFactor > 2.0f) scalingFactor = 2.0f;

					//Calculate the deltas
					FOREACH(linkList->second,link)
					{
						ATC::Math::Vector* v2 = link->first;

						float stiffness = link->second.stiffness;
						float distRef = link->second.distance * scalingFactor;

						ATC::Math::Vector desiredPos = (*v2) + ((*v1)-(*v2)).normalize()*distRef;
						ATC::Math::Vector fullDelta = desiredPos - (*v1);
						deltas[v1] += stiffness/(fabs(stiffness)+1.0f) * fullDelta;
					}
				}

				return deltas;
			}
		}
	}
}
