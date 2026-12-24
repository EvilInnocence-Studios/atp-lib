#ifndef POSER_FILE_NODE_H
#define POSER_FILE_NODE_H

#ifndef ATC_GRAPHICS_POSER_LIB_INC
	#define ATC_GRAPHICS_POSER_LIB_INC
	#ifndef ATC_GRAPHICS_POSER_SRC
		#pragma comment(lib,"Poser.lib")
	#endif
#endif

#include "atc/abstract/savable.hpp"
#include "atc/geometry.hpp"
#include "node.hpp"

#include <vector>

namespace ATC
{
	namespace Poser
	{
		class Cr2File : public ATC::Abstract::Savable
		{
			public:
				Cr2File();

				void save(std::ostream& outFile);
				void load(std::istream& inFile);

				Diff* getMorph(std::string name);
				Mesh* getObject();

				std::string getBasePath();
				std::string getObjPath();

			private:
				void readMorph(std::string name, Node* node = NULL, Diff* morph = NULL);
				void readBasePath();
				void readObjPath();

				Node* m_rootNode;

				std::string m_basePath;
				std::string m_objPath;

				std::map<std::string, ATC::Geometry::Diff*> m_morphs;
				std::auto_ptr<ATC::Geometry::Mesh> m_object;
		};
	}
}

#endif
