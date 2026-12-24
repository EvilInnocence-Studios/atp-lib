#ifndef atc_ogre_free_camera_controller_h
#define atc_ogre_free_camera_controller_h

#include <qobject.h>
#include <QtGui/qevent.h>

#include "atc/ogre/free_camera.hpp"

namespace ATC
{
	namespace Qt
	{
		namespace Ogre3D
		{
			class FreeCameraController : public QObject, public Ogre::FrameListener
			{
				Q_OBJECT

				public:
					FreeCameraController();

					void moveSpeed(float s);
					float moveSpeed();

					void turnSpeed(float s);
					float turnSpeed();

					void setCamera(ATC::Ogre3D::FreeCamera* camera);

					virtual bool frameRenderingQueued(const Ogre::FrameEvent& evt);

				protected:
					virtual bool eventFilter(QObject* obj, QEvent* evt);

				private:
					void _activate(QMouseEvent* mouse);
					void _deactivate();

					ATC::Ogre3D::FreeCamera* m_camera;
					bool m_active;
					float m_moveSpeed, m_turnSpeed;
					bool m_forward, m_backwards, m_left, m_right, m_up, m_down;
					int m_xPrev, m_xCur, m_yPrev, m_yCur;
			};
		}
	}
}

#endif