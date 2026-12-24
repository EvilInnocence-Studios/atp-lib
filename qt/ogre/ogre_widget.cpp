#include "widget.hpp"

#include "atc/file.hpp"

//#include <QtGui/qwidget.h>

namespace ATC
{
	namespace Qt
	{
		namespace Ogre3D
		{
			Widget::Widget(QWidget* parent) : QGLWidget(parent), m_ogreWindow(NULL)
			{
				m_camera = NULL;
				setFocusPolicy(::Qt::ClickFocus);
			}

			Widget::~Widget()
			{
				destroy();
			}

			void Widget::setEnvironment(ATC::Ogre3D::Environment* environ)
			{
				m_environment = environ;
			}

			void Widget::setCamera(Ogre::Camera* camera)
			{
				m_camera = camera;
			}

			Ogre::RenderWindow* Widget::renderWindow()
			{
				return m_ogreWindow;
			}

			void Widget::init()
			{
				initializeGL();
			}

			void Widget::initializeGL()
			{
				//Only initialize once
				static bool initialized = false;
				if(initialized) return;
				initialized = true;

				//Create render window
				Ogre::NameValuePairList params;
				Ogre::String winHandle = Ogre::StringConverter::toString((unsigned long)(this->parentWidget()->winId()));
				params["parentWindowHandle"] = winHandle;
				m_ogreWindow = m_environment->root()->createRenderWindow("Ogre Render Window", this->width(), this->height(), false, &params);
				m_ogreWindow->setActive(true);
				WId ogreWinId = 0x0;
				m_ogreWindow->getCustomAttribute("WINDOW", &ogreWinId);
				this->create(ogreWinId);

				//Create viewport
				this->resizeGL(this->width(), this->height());
				m_viewPort = m_ogreWindow->addViewport(m_camera);
				m_viewPort->setBackgroundColour(Ogre::ColourValue(0.8,0.8,1));

				m_environment->setupScene();
			}

			void Widget::paintGL()
			{
				m_environment->render();
			}

			void Widget::resizeGL(int width, int height)
			{
				if(m_camera) m_camera->setAspectRatio((float)this->width() / (float)this->height());
				m_ogreWindow->windowMovedOrResized();
			}
		}
	}
}
