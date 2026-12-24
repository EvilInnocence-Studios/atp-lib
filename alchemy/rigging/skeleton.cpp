#include "skeleton.hpp"
#include "bone.hpp"

#include "atc/atc.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Rigging
		{
			Skeleton::Skeleton()
			{
				m_baseBone = NULL;
			}

			Skeleton::~Skeleton()
			{

			}

			void Skeleton::setBaseBone(Bone* base)
			{
				clear();
				_addBone(base);
			}

			void Skeleton::clear()
			{
				m_bones.clear();
				if(m_baseBone != NULL) delete m_baseBone;
				m_baseBone = NULL;
			}

			Bone* Skeleton::bone(std::string name)
			{
				return m_bones.find(name) != m_bones.end() ? m_bones[name] : NULL;
			}

			void Skeleton::_addBone(Bone* bone)
			{
				m_bones[bone->name()] = bone;

				std::set<Bone*> children = bone->children();
				FOREACH(children, child)
				{
					_addBone(*child);
				}
			}
		}
	}
}
