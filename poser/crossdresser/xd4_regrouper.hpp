#ifndef ATC_POSER_XD4_REGROUPER_H
#define ATC_POSER_XD4_REGROUPER_H

#include <string>
#include <map>
#include <vector>
#include <set>

#include "atc/algorithms.hpp"
#include "atc/geometry/mesh/mesh.hpp"

#include "atc/poser/crossdresser/regrouper.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			class XD4_Regrouper : public Regrouper
			{
				public:
					typedef std::map<std::string, std::vector<unsigned int> > SerializedGroupingInfo;
					typedef std::map<unsigned int, std::string> GroupingInfo;

					XD4_Regrouper(std::string meshFileName);
					XD4_Regrouper(std::string groupingFileName, std::string innFileName);
					XD4_Regrouper(SerializedGroupingInfo info, ATC::Math::PointList points);
					~XD4_Regrouper();

					std::auto_ptr<ATC::Geometry::Mesh> regroup(ATC::Geometry::Mesh* mesh);

					void save(std::string groupingFileName, std::string innFileName);

				private:
					void _initialize();

					void _generate(std::string meshFileName);
					void _generate();

					void _load(std::string groupingFileName, std::string innFileName);
					void _loadINN(std::string fileName);

					void _buildFaceGroupIndex();

					bool _isFingerBone(std::string group);
					bool _isLegBone(std::string group);
					bool _sameSide(std::string group1, std::string group2);
					std::string _swapSide(std::string group);

					SerializedGroupingInfo ms_groupingInfo;
					GroupingInfo m_groupingInfo;
					ATC::Algorithms::IncrementalNearestNeighbor* m_inn;
			};
		}
	}
}

#endif
