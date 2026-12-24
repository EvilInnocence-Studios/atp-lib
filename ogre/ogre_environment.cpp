#include "environment.hpp"

#include "atc/string.hpp"
#include "atc/file.hpp"
#include "atc/atc.hpp"

namespace ATC
{
	namespace Ogre3D
	{
		Environment::Environment()
		{
			std::string pluginsFile = ATC::File::fullPath("bin/plugins.cfg");
			std::string ogreFile = ATC::File::fullPath("bin/ogre.cfg");
			std::string logFile = ATC::File::fullPath("bin/ogre.log");
			_init(pluginsFile, ogreFile, logFile);

			m_isSetup = false;
		}

		Environment::~Environment()
		{
			m_ogreRoot->shutdown();
			delete m_ogreRoot;
		}

		void Environment::_init(std::string pluginsFile, std::string configFile, std::string logFile)
		{
			//Create ogre root
			m_ogreRoot = new Ogre::Root(pluginsFile, configFile, logFile);

			//Choose render system
			Ogre::RenderSystemList::const_iterator renderers = m_ogreRoot->getAvailableRenderers().begin();
			while(renderers != m_ogreRoot->getAvailableRenderers().end())
			{
				Ogre::String rendererName = (*renderers)->getName();
				if(rendererName.length() > 0) break;
				renderers++;
			}
			Ogre::RenderSystem* renderSystem = *renderers;
			m_ogreRoot->setRenderSystem(renderSystem);

			//Set screen dimensions
			//std::string dimensions = ATC::String::toString<>(this->width()) + "x" + ATC::String::toString<>(this->height());
			//renderSystem->setConfigOption("Video Mode", dimensions);

			//Initialize without creating a window
			m_ogreRoot->getRenderSystem()->setConfigOption("Full Screen", "No");
			m_ogreRoot->saveConfig();
			m_ogreRoot->initialise(false);

			//Initialize scene
			Ogre::SceneType sceneManagerType = Ogre::ST_GENERIC;
			m_sceneManager = m_ogreRoot->createSceneManager(sceneManagerType,"MainScene");
		}

		void Environment::setupScene()
		{
			if(m_isSetup) return;

			//Add resource path
			std::string base = "C:/Users/Andy/Documents/Programming/lib/ogre3d/media";
			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(base + "/materials/programs",	"FileSystem", "General");
			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(base + "/materials/scripts",		"FileSystem", "General");
			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(base + "/materials/textures",	"FileSystem", "General");
			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(base + "/models",				"FileSystem", "General");
			Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();

			m_isSetup = true;
		}

		void Environment::render()
		{
			m_ogreRoot->renderOneFrame();
		}

		Ogre::Root* Environment::root()
		{
			return m_ogreRoot;
		}

		Ogre::SceneManager* Environment::manager()
		{
			return m_sceneManager;
		}
	}
}
