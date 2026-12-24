#define ATC_GRAPHICS_POSER_SRC
#include "cr2.hpp"

namespace ATC
{
	namespace Poser
	{
		void Cr2File::save(std::ostream& outFile)
		{
			m_rootNode->save(outFile);
		}

		void Cr2File::load(std::istream& inFile)
		{
			m_rootFile->load(inFile);
		}

		Diff* Cr2File::getMorph(std::string name)
		{
			if(m_morphs.find(name) == m_morphs.end())
			{
				readMorph(name);
			}

			return m_morphs[name];
		}

		Mesh* Cr2File::getObject()
		{
			return m_object.get();
		}

		std::string Cr2File::getBasePath()
		{
			if(m_basePath.length()==0)
			{
				readBasePath();
			}

			return m_basePath;
		}

		std::string getObjPath()
		{
			if(m_objPath.length()==0)
			{
				readObjPath();
			}

			return m_objPath;
		}

		void Cr2File::readMorph(std::string name, Node* node, Diff* morph)
		{
			if(node==NULL)
			{
				node = m_rootNode;
			}

			if(morph==NULL)
			{
				morph = new ATC::Geometry::Diff();
				m_morphs[name] = morph;
			}


		}

		void Cr2File::readBasePath()
		{
		}

		void Cr2File::readObjPath()
		{
		}
	}
}
