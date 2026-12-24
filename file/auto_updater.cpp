#include "auto_updater.hpp"
#include "atc/file.hpp"
#include "atc/atc.hpp"
#include "atc/string.hpp"

#include <stdio.h>
#include <iostream>
#include <fstream>

namespace ATC
{
	namespace File
	{
		AutoUpdater::Options::Options()
		{
		}

		AutoUpdater::AutoUpdater()
		{
			m_filesToUpdate = 0;
			m_filesUpdated = 0;
		}
		
		AutoUpdater::AutoUpdater(Options options)
		{
			setOptions(options);
			m_filesToUpdate = 0;
			m_filesUpdated = 0;
		}

		AutoUpdater::~AutoUpdater()
		{
		}

		void AutoUpdater::setOptions(Options options)
		{
			m_options = options;
		}

		bool AutoUpdater::updateNeeded()
		{
			//Download new manifest from website
			LOG_INFO("Downloading manifest");
			_downloadFile(m_options.manifestFileName);

			//Parse old manifest into m_currentFiles
			LOG_INFO("Parsing old manifest");
			m_currentFiles = _parseManifest(m_options.manifestFileName);

			//Parse new manifest into m_newFiles
			LOG_INFO("Parsing new manifest");
			m_newFiles = _parseManifest(m_options.manifestFileName + ".new");

			m_filesToUpdate = m_newFiles.size();
			m_filesUpdated = 0;

			//Foreach file in m_newFiles
			FOREACH(m_newFiles,iter)
			{
				std::string fileName = iter->first;
				AutoUpdater::FileInfo info = iter->second;

				if(_updateNeeded(fileName)) return true;
			}

			return false;
		}

		bool AutoUpdater::_updateNeeded(std::string baseFileName)
		{
			LOG_INFO("Detecting changes: " + baseFileName);

			//If file doesn't exist in m_newFiles, return false
			if(m_newFiles.find(baseFileName) == m_newFiles.end()) return false;

			//If file exists in m_newFiles but not in m_currentFiles, return true
			if(m_currentFiles.find(baseFileName) == m_currentFiles.end()) return true;

			//If file version in m_newFiles is greater than in m_currentFiles, return true
			if(m_newFiles[baseFileName].version > m_currentFiles[baseFileName].version) return true;

			//If file hash is different, return true
			if(m_newFiles[baseFileName].hash != m_currentFiles[baseFileName].hash) return true;

			//Otherwise, return false
			return false;
		}

		void AutoUpdater::updateFiles()
		{
			if(m_newFiles.size() == 0) updateNeeded();

			LOG_INFO("Updating files");
			m_filesToUpdate = m_newFiles.size();
			m_filesUpdated = 0;
			FOREACH(m_newFiles,iter)
			{
				std::string fileName = iter->first;
				AutoUpdater::FileInfo info = iter->second;

				if(!_updateNeeded(fileName))
				{
					m_filesUpdated++;
					continue;
				}

				LOG_INFO("  Updating file:\n" + fileName);

				std::string oldFile = _localFileName(fileName);
				std::string newFile = oldFile + ".new";

				//Download file into temp file
				//  Repeat until it succeeds
				std::string hash;
				unsigned int tries = 0;
				do
				{
					//Something went wrong, try again.
					if(tries > 0)
					{
						LOG_INFO(fileName + " download failed:  Trying again(" + ATC::String::toString<>(tries) + ")");
						LOG_DEBUG("Old hash: " + info.hash);
						LOG_DEBUG("New hash: " + hash);
					}

					LOG_DEBUG("    Downloading");
					_downloadFile(fileName);

					//Calculate hash of downloaded file
					LOG_DEBUG("    Calculating hash");
					hash = _hash(newFile);

					tries++;
				} while(hash != info.hash);

				//Set new hash (for legacy files)
				info.hash = hash;

				//  Copy temp file over old file
				LOG_DEBUG("    Copying");
				ATC::File::copy(newFile,oldFile);

				//  Add file info into m_currentFiles
				LOG_DEBUG("    Updating file list");
				m_currentFiles[fileName] = info;

				//Save m_currentFiles to disk
				//  Save after every file so we don't have to re-download everything if the program crashes
				LOG_DEBUG("    Saving updated manifest");
				_saveManifest();

				//Delete temp file
				LOG_DEBUG("    Removing temp file");
				::remove(newFile.c_str());

				m_filesUpdated++;
			}

			//Delete new manifest file
			LOG_INFO("Removing temporary manifest");
			::remove((_localFileName(m_options.manifestFileName) + ".new").c_str());
		}

		void AutoUpdater::_downloadFile(std::string baseFileName)
		{
			LOG_DEBUG("Downloading file");

			LOG_DEBUG("  Local file name: " + _localFileName(baseFileName) + ".new");
			std::string localFile = _localFileName(baseFileName) + ".new";

			LOG_DEBUG("  Remote file name: " + _remoteFileName(baseFileName));
			std::string remoteFile = _remoteFileName(baseFileName);

			remoteFile = ATC::String::str_replace(remoteFile," ","%20");

			ATC::File::createDirectory(localFile);

			LOG_DEBUG("  Downloading");
			ATC::File::download(m_options.host, remoteFile, localFile);

			LOG_DEBUG("...done");
		}

		std::string AutoUpdater::_remoteFileName(std::string baseFileName)
		{
			return "/" + m_options.remoteDir + "/" + ATC::String::str_replace(baseFileName,"\\","/");
		}

		std::string AutoUpdater::_localFileName(std::string baseFileName)
		{
			return m_options.localDir + "\\" + ATC::String::str_replace(baseFileName,"/","\\");
		}

		std::string AutoUpdater::_hash(std::string fileName)
		{
			return ATC::String::md5(fileName, true);
		}

		unsigned int AutoUpdater::filesToUpdate()
		{
			return m_filesToUpdate;
		}

		unsigned int AutoUpdater::filesUpdated()
		{
			return m_filesUpdated;
		}

		std::map<std::string, AutoUpdater::FileInfo> AutoUpdater::_parseManifest(std::string fileName)
		{
			LOG_DEBUG("Parsing manifest");

			//Open manifest file
			LOG_DEBUG("  Opening manifest file");
			std::ifstream inFile;
			inFile.open(_localFileName(fileName).c_str());

			LOG_DEBUG("  Creating manifest");
			std::map<std::string, AutoUpdater::FileInfo> manifest;

			//Parse file
			while(inFile)
			{
				std::string line;
				std::getline(inFile,line);
				if(line.length() == 0) continue;

				LOG_DEBUG("  Parsing line: " + line);

				std::vector<std::string> parts = ATC::String::explode(":",line);

				//Don't crash on invalid lines
				if(parts.size() < 3)
				{
					LOG_ERROR("  Invalid manifest line");
					continue;
				}

				LOG_DEBUG("  Extracting file info");
				AutoUpdater::FileInfo info;
				info.fileName = parts[0];
				info.version = ATC::String::fromString<unsigned int>(parts[1]);
				info.hash = parts[2];

				LOG_DEBUG("  Saving file info");
				manifest[info.fileName] = info;
			}

			//Close file
			LOG_DEBUG("  Closing manifest file");
			inFile.close();

			LOG_DEBUG("...done parsing");
			return manifest;
		}

		void AutoUpdater::_saveManifest()
		{
			LOG_DEBUG("Saving new manifest");

			std::string fileName = _localFileName(m_options.manifestFileName);

			//Save manifest
			ATC::File::createDirectory(fileName);

			std::ofstream outFile;
			outFile.open(fileName.c_str());

			//Output file
			FOREACH(m_currentFiles, iter)
			{
				AutoUpdater::FileInfo info = iter->second;

				outFile << info.fileName << ":" << info.version << ":" << info.hash << std::endl;
			}

			//Close file
			outFile.close();
		}
	}
}
