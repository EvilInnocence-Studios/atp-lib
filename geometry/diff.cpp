#include <assert.h>

#include "diff.hpp"
#include "mesh/mesh.hpp"
#include "mesh/vertex.hpp"

namespace ATC
{
	namespace Geometry
	{
		Diff::Diff()
		{
		}

		Diff::Diff(Diff& src)
		{
			m_points = src.m_points;
		}

		Diff::Diff(Mesh* src, Mesh* target)
		{
			assert(src->vertices().size() == target->vertices().size());

			m_points.clear();

			unsigned int i;
			for(i=0;i<src->vertices().size();i++)
			{
				m_points[i] = (target==NULL)
					? src->vertex(i)->location()
					: target->vertex(i)->location() - src->vertex(i)->location();
			}
		}

		Math::Vector& Diff::vertex(unsigned int index)
		{
			return m_points[index];
		}

		void Diff::vertex(unsigned int index, Math::Vector point)
		{
			m_points[index] = point;
		}

		void Diff::add(Diff& d)
		{
			add(&d);
		}

		void Diff::add(Diff* d)
		{
			DiffIterator iter;
			for(iter = d->m_points.begin();iter!=d->m_points.end();iter++)
			{
				m_points[iter->first] += iter->second;
			}
		}
	}
}
