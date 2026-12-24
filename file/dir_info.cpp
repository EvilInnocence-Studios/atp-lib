#include "dir_info.hpp"

#include "atc/string.hpp"

#include <iostream>
#include <fstream>

namespace ATC
{
	namespace File
	{
		namespace Info
		{
			Directory::Directory(Directory* parent)
			{
				m_parent = parent;
			}

			std::string& Directory::name()
			{
				return m_name;
			}

			void Directory::name(std::string n)
			{
				m_name = n;
			}

			std::string Directory::fullName()
			{
				return  hasParent() ? name() + parent()->fullName() : name();
			}

			Directory* Directory::parent()
			{
				return m_parent;
			}

			bool Directory::hasParent()
			{
				return !(m_parent == NULL);
			}

			Directory::~Directory()
			{
				Directory::list::iterator iter;
				for(iter = m_subDirectories.begin(); iter != m_subDirectories.end(); iter++)
				{
					delete iter->second;
				}
			}

			File* Directory::getFile(std::string fileName)
			{
				if(hasFile(fileName))
				{
					if(fileName.find('/') == std::string::npos)
					{
						return m_files[fileName];
					}
					else
					{
						std::vector<std::string> parts = ATC::String::explode("/",fileName);
						std::string dirName = parts[0];
						return m_subDirectories[dirName]->getFile(ATC::String::implode("/",parts));
					}
				}

				return NULL;
			}

			bool Directory::hasFile(std::string fileName)
			{
				if(fileName.find('/') == std::string::npos)
				{
					return m_files.find(fileName) != m_files.end();
				}
				else
				{
					std::vector<std::string> parts = ATC::String::explode("/",fileName);
					std::string dirName = parts[0];
					if(hasDirectory(dirName))
					{
						parts.erase(parts.begin());
						return m_subDirectories[dirName]->hasFile(ATC::String::implode("/",parts));
					}
				}

				return false;
			}

			bool Directory::hasDirectory(std::string fileName)
			{
				return m_subDirectories.find(fileName) != m_subDirectories.end();
			}

			Directory* Directory::createDirectory(std::string dirName)
			{
				if(!hasDirectory(dirName))
				{
					m_subDirectories[dirName] = new Directory(this);
					m_subDirectories[dirName]->name(dirName);
				}

				return m_subDirectories[dirName];
			}

			File* Directory::createFile(std::string fileName)
			{
				if(!hasFile(fileName))
				{
					m_files[fileName] = new File(this);
					m_files[fileName]->name(fileName);
				}

				return m_files[fileName];
			}

			std::map<std::string,Directory*>& Directory::subDirectories()
			{
				return m_subDirectories;
			}

			std::map<std::string,File*>& Directory::files()
			{
				return m_files;
			}

			std::vector<File*> Directory::changedFiles(Directory* otherDirectory)
			{
				return diffFiles(otherDirectory,"changed");
			}

			std::vector<File*> Directory::newFiles(Directory* otherDirectory)
			{
				return diffFiles(otherDirectory,"new");
			}

			std::vector<File*> Directory::diffFiles(Directory* otherDirectory, std::string operation)
			{
				std::vector<File*> files;

				Directory::list::iterator dirIter;
				for(dirIter = m_subDirectories.begin(); dirIter != m_subDirectories.end(); dirIter ++)
				{
					Directory* newOtherDirectory = otherDirectory != NULL && otherDirectory->hasDirectory(dirIter->first)
						? otherDirectory->m_subDirectories[dirIter->first]
						: NULL;

					std::vector<File*> newFiles;
					newFiles = dirIter->second->changedFiles(newOtherDirectory);

					unsigned int i;
					for(i=0;i<newFiles.size();i++)
					{
						files.push_back(newFiles[i]);
					}
				}

				File::list::iterator fileIter;
				for(fileIter = m_files.begin(); fileIter != m_files.end(); fileIter ++)
				{
					if(
						otherDirectory == NULL ||
						!otherDirectory->hasFile(fileIter->first) ||
						operation == "changed" && otherDirectory->m_files[fileIter->first]->hash() != fileIter->second->hash()
					)
					{
						files.push_back(fileIter->second);
					}
				}

				return files;
			}

			std::vector<File*> Directory::missingFiles(Directory* otherDirectory)
			{
				return otherDirectory->newFiles(this);
			}

			void Directory::resetParents()
			{
				std::map<std::string, File*>::iterator fileIter;
				for(fileIter = m_files.begin(); fileIter != m_files.end(); fileIter ++)
				{
					fileIter->second->m_parent = this;
				}

				std::map<std::string, Directory*>::iterator dirIter;
				for(dirIter = m_subDirectories.begin(); dirIter != m_subDirectories.end(); dirIter ++)
				{
					dirIter->second->m_parent = this;
					dirIter->second->resetParents();
				}
			}

			void Directory::writeXML(std::string fileName)
			{
				std::ofstream outFile(fileName.c_str());
				writeXML(outFile);
				outFile.close();
			}

			void Directory::writeXML(std::ostream& outFile)
			{
				boost::archive::xml_oarchive xml(outFile);
				xml << boost::serialization::make_nvp("directory",*this);
			}

			void Directory::readXML(std::string fileName)
			{
				std::ifstream inFile(fileName.c_str());
				readXML(inFile);
				inFile.close();

				resetParents();
			}

			void Directory::readXML(std::istream& inFile)
			{
				boost::archive::xml_iarchive xml(inFile);
				xml >> boost::serialization::make_nvp("directory",*this);

				resetParents();
			}
		}
	}
}
