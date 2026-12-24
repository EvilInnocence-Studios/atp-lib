#ifndef ATC_POSER_REGROUPER_H
#define ATC_POSER_REGROUPER_H

#include <string>
#include <map>
#include <vector>
#include <set>

#include "atc/algorithms.hpp"
#include "atc/geometry/mesh/mesh.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			class Regrouper
			{
				public:
					virtual std::auto_ptr<ATC::Geometry::Mesh> regroup(ATC::Geometry::Mesh* mesh) = 0;

					void regroupFingers(bool regroup);
					bool regroupFingers();
					void regroupOnly(std::string groupName);
					void regroupOnly(std::set<std::string> groupNames);

					void useSkirt(bool useSkirt);
					bool useSkirt();

					void skirtGroup(std::string group);
					std::string skirtGroup();

					void allowSideSwaps(bool swap);
					bool allowSideSwaps();

					std::set<std::string> allowedGroups();

				private:
					bool m_regroupFingers, m_useSkirt, m_allowSideSwaps;
					std::string m_skirtGroup;

					std::set<std::string> m_allowedGroups;
			};
		}
	}
}

#endif
