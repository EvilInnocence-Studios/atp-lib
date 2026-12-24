#ifndef atc_alchemy_rigging_skeleton
#define atc_alchemy_rigging_skeleton

#include <map>
#include <string>
namespace ATC
{
	namespace Alchemy
	{
		namespace Rigging
		{
			class Bone;

			class Skeleton
			{
				public:
					Skeleton();
					~Skeleton();

					void setBaseBone(Bone* base);
					void clear();

					Bone* bone(std::string name);

				private:
					void _addBone(Bone* bone);

					Bone* m_baseBone;
					std::map<std::string, Bone*> m_bones;
			};
		}
	}
}

#endif
