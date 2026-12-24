#include "regrouper.hpp"
#include "atc/atc.hpp"
#include "atc/string.hpp"
#include "atc/geometry/file formats/wavefront.hpp"
#include "atc/file.hpp"

#include <boost/serialization/string.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			void Regrouper::regroupFingers(bool regroup)
			{
				m_regroupFingers = regroup;
			}

			bool Regrouper::regroupFingers()
			{
				return m_regroupFingers;
			}

			void Regrouper::regroupOnly(std::string groupName)
			{
				std::set<std::string> groups;
				groups.insert(groupName);
				regroupOnly(groups);
			}

			void Regrouper::regroupOnly(std::set<std::string> groupNames)
			{
				m_allowedGroups = groupNames;
			}

			void Regrouper::useSkirt(bool useSkirt)
			{
				m_useSkirt = useSkirt;
			}

			bool Regrouper::useSkirt()
			{
				return m_useSkirt;
			}

			void Regrouper::skirtGroup(std::string group)
			{
				m_skirtGroup = group;
			}

			std::string Regrouper::skirtGroup()
			{
				return m_skirtGroup;
			}

			void Regrouper::allowSideSwaps(bool swap)
			{
				m_allowSideSwaps = swap;
			}

			bool Regrouper::allowSideSwaps()
			{
				return m_allowSideSwaps;
			}

			std::set<std::string> Regrouper::allowedGroups()
			{
				return m_allowedGroups;
			}
		}
	}
}
