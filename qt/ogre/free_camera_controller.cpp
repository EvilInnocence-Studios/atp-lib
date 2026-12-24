#include "free_camera_controller.hpp"

namespace ATC
{
	namespace Qt
	{
		namespace Ogre3D
		{
			FreeCameraController::FreeCameraController()
			{
				m_camera = NULL;
				_deactivate();
				m_moveSpeed = 1.0f;
				m_turnSpeed = 0.01f;
			}

			void FreeCameraController::_activate(QMouseEvent* mouse)
			{
				m_active = true;
				m_forward = m_backwards = m_left = m_right = m_up = m_down = false;

				//Set the initial position
				m_xPrev = m_xCur = mouse->globalX();
				m_yPrev = m_yCur = mouse->globalY();
				
			}

			void FreeCameraController::_deactivate()
			{
				m_active = m_forward = m_backwards = m_left = m_right = m_up = m_down = false;
			}

			void FreeCameraController::moveSpeed(float s)
			{
				m_moveSpeed = s;
			}

			float FreeCameraController::moveSpeed()
			{
				return m_moveSpeed;
			}

			void FreeCameraController::turnSpeed(float s)
			{
				m_turnSpeed = s;
			}

			float FreeCameraController::turnSpeed()
			{
				return m_turnSpeed;
			}

			void FreeCameraController::setCamera(ATC::Ogre3D::FreeCamera* camera)
			{
				m_camera = camera;
			}

			bool FreeCameraController::eventFilter(QObject* obj, QEvent* evt)
			{
				QEvent::Type type = evt->type();

				QMouseEvent* mouse;
				QKeyEvent* key;
				switch(type)
				{
					case QEvent::MouseButtonPress:
						mouse = static_cast<QMouseEvent*>(evt);
						if(mouse->button() == ::Qt::LeftButton)
						{
							_activate(mouse);
						}
						return true;
						break;
					case QEvent::MouseButtonRelease:
						mouse = static_cast<QMouseEvent*>(evt);
						if(mouse->button() == ::Qt::LeftButton)
						{
							_deactivate();
						}
						return true;
						break;
					case QEvent::MouseMove:
						mouse = static_cast<QMouseEvent*>(evt);
						m_xCur = mouse->globalX();
						m_yCur = mouse->globalY();
						return true;
						break;
					case QEvent::KeyPress:
						key = static_cast<QKeyEvent*>(evt);
						switch(key->key())
						{
							case ::Qt::Key_W: m_forward = true;		break;
							case ::Qt::Key_S: m_backwards = true;	break;
							case ::Qt::Key_A: m_left = true;		break;
							case ::Qt::Key_D: m_right = true;		break;
							case ::Qt::Key_Q: m_up = true;			break;
							case ::Qt::Key_E: m_down = true;		break;
						}
						return true;
						break;
					case QEvent::KeyRelease:
						key = static_cast<QKeyEvent*>(evt);
						switch(key->key())
						{
							case ::Qt::Key_W: m_forward = false;	break;
							case ::Qt::Key_S: m_backwards = false;	break;
							case ::Qt::Key_A: m_left = false;		break;
							case ::Qt::Key_D: m_right = false;		break;
							case ::Qt::Key_Q: m_up = false;			break;
							case ::Qt::Key_E: m_down = false;		break;
						}
						return true;
						break;
				}

				return QObject::eventFilter(obj, evt);
			}

			bool FreeCameraController::frameRenderingQueued(const Ogre::FrameEvent& evt)
			{
				if(!m_active) return true;

				//Get time since last frame
				float time = evt.timeSinceLastFrame;

				//Calculate true move speed
				float speed = m_moveSpeed * time;

				//Update location
				if(m_forward)	m_camera->moveForward(speed);
				if(m_backwards)	m_camera->moveBackwards(speed);
				if(m_left)		m_camera->moveLeft(speed);
				if(m_right)		m_camera->moveRight(speed);
				if(m_up)		m_camera->moveUp(speed);
				if(m_down)		m_camera->moveDown(speed);

				//Calculat true turning speed
				speed = m_turnSpeed * time;

				//Update orientation
				float xDiff = (float)(m_xCur - m_xPrev) * m_turnSpeed;
				float yDiff = (float)(m_yCur - m_yPrev) * m_turnSpeed;
				m_camera->yaw(m_camera->yaw() - xDiff);
				m_camera->pitch(m_camera->pitch() - yDiff);

				//Set previous position
				m_xPrev = m_xCur;
				m_yPrev = m_yCur;

				return true;
			}
		}
	}
}
