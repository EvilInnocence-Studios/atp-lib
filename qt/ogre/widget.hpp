#ifndef atc_ogre_widget_h
#define atc_ogre_widget_h

#include <OGRE\Ogre.h>
#include <QGlWidget>

#include "atc/ogre/utility.hpp"
#include "atc/ogre/environment.hpp"

namespace ATC
{
	namespace Qt
	{
		namespace Ogre3D
		{
			class Widget : public QGLWidget
			{
				public:
					Widget(QWidget* parent = NULL);
					virtual ~Widget();

					void setEnvironment(ATC::Ogre3D::Environment* environ);

					void setCamera(Ogre::Camera* camera);

					Ogre::RenderWindow* renderWindow();

					void init();

				protected:
					virtual void initializeGL();
					virtual void resizeGL(int width, int height);
					virtual void paintGL();

					ATC::Ogre3D::Environment* m_environment;
					Ogre::Camera* m_camera;

					Ogre::RenderWindow* m_ogreWindow;
					Ogre::Viewport* m_viewPort;
			};
		}
	}
}

#endif