#ifndef ATC_POSER_XD3_REGROUPER_h
#define ATC_POSER_XD3_REGROUPER_h

#include <string>
#include <vector>
#include <set>

#include "atc/math.hpp"
#include "atc/poser/crossdresser/regrouper.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			struct JointPlane
			{
				std::string group;
				ATC::Math::Vector center,up,dir;
			};

			struct GroupBone
			{
				std::string name;
				std::vector<JointPlane> planes;
			};

			struct GroupSphere
			{
				ATC::Math::Vector center;
				float radius;
				std::string name;
				std::vector<GroupBone> groups;
			};

			class XD3_Regrouper : public Regrouper
			{
				public:
					std::auto_ptr<ATC::Geometry::Mesh> regroup(ATC::Geometry::Mesh* mesh);

					void setFileName(std::string fileName);

				private:
					void _load();
					int InSphere(ATC::Math::Vector point);
					std::string NewGroup(ATC::Math::Vector point, std::string oldGroup, int sphere=-1);
					void Output(std::string fileName);

					std::string m_fileName;

					std::set<std::string> m_groupList;
    				std::vector<GroupSphere> m_spheres;

					//For ungrouped faces
					std::vector<std::string> m_originSpheres;
					std::vector<std::string> m_finalGroups;
			};

		}
	}
}
#endif

