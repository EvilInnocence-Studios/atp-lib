#ifndef atc_ogre_utility_h
#define atc_ogre_utility_h

#include <OGRE\Ogre.h>

#include "atc/geometry.hpp"

namespace ATC
{
	namespace Ogre3D
	{
		Ogre::ManualObject* convert(ATC::Geometry::Mesh* mesh, Ogre::SceneManager* scene, std::string name);
		Ogre::Vector3 convert(ATC::Math::Vector v);
		ATC::Math::Vector convert(Ogre::Vector3 v);
	}
}

#endif
