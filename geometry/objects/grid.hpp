#ifndef ATC_GEOMETRY_GRID_LIB_INC
#define ATC_GEOMETRY_GRID_LIB_INC

#include "atc/geometry/mesh/mesh.hpp"
#include "atc/geometry/objects/object.hpp"
#include "atc/math.hpp"

#include "boost/shared_ptr.hpp"

#include <vector>

#include <boost/serialization/string.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			class Grid : public ATC::Geometry::Object
			{
				public:
					Grid();
					~Grid();

					void appendMesh(ATC::Geometry::Mesh* mesh);

					void setExtents(ATC::Math::Vector min, ATC::Math::Vector max);
					void setCellCount(unsigned int x, unsigned int y, unsigned int z);

					ATC::Math::Vector min();
					ATC::Math::Vector max();

					unsigned int xCells();
					unsigned int yCells();
					unsigned int zCells();

					ATC::Math::Vector cellSize();

					ATC::Math::Vector& vertex(unsigned int x, unsigned int y, unsigned int z);
					ATC::Math::Vector& operator()(unsigned int x, unsigned int y, unsigned int z);

					unsigned int vertexOffset(unsigned int x, unsigned int y, unsigned int z);

					template<class Archive>
					void serialize(Archive & ar, const unsigned int version)
					{
						ar & boost::serialization::make_nvp("extentsMin",m_extentsMin);
						ar & boost::serialization::make_nvp("extentsMax",m_extentsMax);
						ar & boost::serialization::make_nvp("xCells",m_xCells);
						ar & boost::serialization::make_nvp("yCells",m_yCells);
						ar & boost::serialization::make_nvp("zCells",m_zCells);
						ar & boost::serialization::make_nvp("vertices",m_vertices);
					}

				private:
					void _rebuild();

					ATC::Math::Vector m_extentsMin, m_extentsMax;
					unsigned int m_xCells, m_yCells, m_zCells;
					std::vector<ATC::Math::Vector> m_vertices;
			};
		}
	}
}

#endif
