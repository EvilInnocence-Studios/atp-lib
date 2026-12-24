#include "figure_list.hpp"

#include <iostream>
#include <fstream>

#include "atc/logging.hpp"
#include "atc/file.hpp"
#include "atc/atc.hpp"
#include "atc/string.hpp"

#include "boost/filesystem.hpp"

namespace ATC
{
	namespace Poser
	{
		namespace CrossDresser
		{
			FigureList::FigureList()
			{
			}

			void FigureList::load(std::string figureDirectory)
			{
				LOG_DEBUG("Loading figure list");

				LOG_DEBUG("  Getting figure directory list");
				std::set<std::string> figureDirs = ATC::File::fileList(figureDirectory,ATC::File::ShowDirectories);
				FOREACH(figureDirs,figure)
				{
					LOG_DEBUG(std::string("  Loading figure ") + *figure);

					LOG_DEBUG("    Creating figure node");
					(*this)[*figure] = new ATC::Poser::CrossDresser::FigureInfo(figureDirectory);

					LOG_DEBUG("    Checking for XML file");
					std::string fileName = figureDirectory + "\\" + (*figure) + "\\figure_info.xml";
					if(!boost::filesystem::exists(fileName.c_str())) continue;

					LOG_DEBUG("    Opening XML file");
					std::ifstream inFile;
					inFile.open(fileName.c_str());

					LOG_DEBUG("    Loading XML file");
					boost::archive::xml_iarchive archive(inFile);
					archive >> boost::serialization::make_nvp("figure_info",(*this)[*figure]);
					(*this)[*figure]->setDirectory(figureDirectory);
					inFile.close();
				}
			}

			FigureList::~FigureList()
			{
				FOREACH((*this),info)
				{
					delete info->second;
				}
			}

			std::vector<std::string> FigureList::fromFigureNames()
			{
				std::vector<std::string> names;

				LOG_DEBUG("Getting from figure names");
				for(FigureList::iterator iter = begin(); iter != end(); iter++)
				{
					std::string name = iter->second->name;
					LOG_DEBUG(std::string("  Checking ") + name);
					if(name != "Intermediate Female" && name != "Intermediate Male" && name.length() > 0)
					{
						LOG_DEBUG(std::string("  Adding ") + name + " to list");
						names.push_back(name);
					}
				}

				return names;
			}

			std::vector<std::string> FigureList::toFigureNames()
			{
				std::vector<std::string> names;

				LOG_DEBUG("Getting to figure names");
				for(FigureList::iterator iter = begin(); iter != end(); iter++)
				{
					std::string name = iter->second->name;
					LOG_DEBUG(std::string("  Checking ") + name);
					if(name != "Intermediate Female" && name != "Intermediate Male" && iter->second->isLicensed())
					{
						LOG_DEBUG(std::string("  ") + name + " is licensed");
						names.push_back(name);
					}
				}

				return names;
			}

			FigureInfo* FigureList::byName(std::string name)
			{
				for(FigureList::iterator iter = begin(); iter != end(); iter++)
				{
					if(iter->second->name == name) return iter->second;
				}

				LOG_DEBUG(std::string("Could not find figure for ") + name);
				return NULL;
			}

			FigureInfo* FigureList::byGeomPath(std::string path)
			{
				path = ATC::String::toLower(path);

				LOG_DEBUG("Matching path: " + path);

				std::vector<std::string> parts = ATC::String::explode("_", path);
				if(parts.size() > 1) parts.pop_back();
				std::string fileName = ATC::String::implode("_", parts);

				for(FigureList::iterator iter = begin(); iter != end(); iter++)
				{
					LOG_DEBUG(iter->second->name + ": " + iter->second->geomPath);

					std::vector<std::string> geomPaths = ATC::String::explode(",", iter->second->geomPath);

					FOREACH(geomPaths, curPath)
					{
						std::string curPathLower = ATC::String::toLower(*curPath);

						//Check for exact math (path came from Poser)
						if(curPathLower == path) return iter->second;

						//Check for file name match (path came from D|S)
						if(path.find("runtime") == std::string::npos && curPathLower.find(fileName) != std::string::npos) return iter->second;
					}
				}

				LOG_DEBUG(std::string("Could not find figure to path ") + path);
				return NULL;
			}
		}
	}
}
