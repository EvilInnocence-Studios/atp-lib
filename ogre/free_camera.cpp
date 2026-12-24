#include "free_camera.hpp"
#include "utility.hpp"

namespace ATC
{
	namespace Ogre3D
	{
		FreeCamera::FreeCamera(std::string name, Environment* env)
		{
			m_camera = env->manager()->createCamera(name);
			m_camera->setNearClipDistance(1);

			m_rootNode = env->manager()->getRootSceneNode()->createChildSceneNode((name + "RootNode").c_str());
			m_yawNode = m_rootNode->createChildSceneNode((name + "YawNode").c_str());
			m_pitchNode = m_yawNode->createChildSceneNode((name + "PitchNode").c_str());
			m_rollNode = m_pitchNode->createChildSceneNode((name + "RollNode").c_str());
			m_rollNode->attachObject(m_camera);
		}

		Ogre::Camera* FreeCamera::camera()
		{
			return m_camera;
		}

		void FreeCamera::yaw(float y)
		{
			m_yaw = y;
			_orient();
		}

		float FreeCamera::yaw()
		{
			return m_yaw;
		}

		void FreeCamera::pitch(float p)
		{
			m_pitch = p;
			_orient();
		}

		float FreeCamera::pitch()
		{
			return m_pitch;
		}

		void FreeCamera::roll(float r)
		{
			m_roll = r;
			_orient();
		}

		float FreeCamera::roll()
		{
			return m_roll;
		}

		void FreeCamera::location(ATC::Math::Vector l)
		{
			m_location = l;
			m_rootNode->setPosition(l.x, l.y, l.z);
		}

		ATC::Math::Vector FreeCamera::location()
		{
			return m_location;
		}

		void FreeCamera::moveForward(float d)
		{
			_translate(Ogre::Vector3::NEGATIVE_UNIT_Z, d);
		}

		void FreeCamera::moveBackwards(float d)
		{
			_translate(Ogre::Vector3::UNIT_Z, d);
		}

		void FreeCamera::moveLeft(float d)
		{
			_translate(Ogre::Vector3::NEGATIVE_UNIT_X, d);
		}

		void FreeCamera::moveRight(float d)
		{
			_translate(Ogre::Vector3::UNIT_X, d);
		}

		void FreeCamera::moveUp(float d)
		{
			_translate(Ogre::Vector3::UNIT_Y, d);
		}

		void FreeCamera::moveDown(float d)
		{
			_translate(Ogre::Vector3::NEGATIVE_UNIT_Y, d);
		}

		void FreeCamera::_translate(Ogre::Vector3 dir, float d)
		{
			dir = m_camera->getDerivedOrientation() * dir;
			location(location() + convert(dir) * d);
		}

		void FreeCamera::_orient()
		{
			m_yawNode->resetOrientation();
			m_pitchNode->resetOrientation();
			m_rollNode->resetOrientation();

			m_rollNode->roll(Ogre::Radian(m_roll));
			m_pitchNode->pitch(Ogre::Radian(m_pitch));
			m_yawNode->yaw(Ogre::Radian(m_yaw));
		}

		void FreeCamera::controllerEnabled(bool e)
		{
			m_enabled = e;
		}

		bool FreeCamera::controllerEnabled()
		{
			return m_enabled;
		}
	}
}
