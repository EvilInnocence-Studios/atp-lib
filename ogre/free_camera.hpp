#ifndef atc_ogre_free_camera_h
#define atc_ogre_free_camera_h

#include <OGRE\Ogre.h>

#include "environment.hpp"
#include "atc/math/vector.hpp"

#include <string>

namespace ATC
{
	namespace Ogre3D
	{
		class FreeCamera
		{
			public:
				FreeCamera(std::string name, Environment* env);

				Ogre::Camera* camera();

				void yaw(float y);
				float yaw();

				void pitch(float p);
				float pitch();

				void roll(float r);
				float roll();

				void location(ATC::Math::Vector l);
				ATC::Math::Vector location();

				void moveForward(float d);
				void moveBackwards(float d);
				void moveLeft(float d);
				void moveRight(float d);
				void moveUp(float d);
				void moveDown(float d);

				void controllerEnabled(bool e);
				bool controllerEnabled();

			private:
				void _translate(Ogre::Vector3 dir, float d);
				void _orient();

				Ogre::SceneNode* m_rootNode;
				Ogre::SceneNode* m_yawNode;
				Ogre::SceneNode* m_pitchNode;
				Ogre::SceneNode* m_rollNode;
				Ogre::Camera* m_camera;

				ATC::Math::Vector m_location;
				float m_yaw, m_pitch, m_roll;

				bool m_enabled;
		};
	}
}

#endif
