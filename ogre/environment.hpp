#ifndef atc_ogre_environment_h
#define atc_ogre_environment_h

#include <OGRE\Ogre.h>

namespace ATC
{
	namespace Ogre3D
	{
		class Environment
		{
			public:
				Environment();
				~Environment();

				void setupScene();

				void render();

				Ogre::Root* root();
				Ogre::SceneManager* manager();

			private:
				void _init(std::string pluginsFile, std::string configFile, std::string logFile);

				Ogre::Root* m_ogreRoot;
				Ogre::SceneManager* m_sceneManager;
				bool m_isSetup;
		};
	}
}

#endif
