#ifndef file_auto_updater_h
#define file_auto_updater_h

#include <string>
#include <map>

#include "atc/logging.hpp"

namespace ATC
{
	namespace File
	{
		class AutoUpdater
		{
			public:
				class Options
				{
					public:
						Options();

						std::string host;
						std::string remoteDir;
						std::string localDir;
						std::string manifestFileName;
				};

				struct FileInfo
				{
					std::string fileName;
					std::string hash;
					unsigned int version;
				};

				AutoUpdater();
				AutoUpdater(Options options);
				~AutoUpdater();

				void setOptions(Options options);

				bool updateNeeded();
				void updateFiles();

				unsigned int filesToUpdate();
				unsigned int filesUpdated();

			private:
				bool _updateNeeded(std::string baseFileName);
				void _downloadFile(std::string baseFileName);
				std::string _remoteFileName(std::string baseFileName);
				std::string _localFileName(std::string baseFileName);

				std::string _hash(std::string fileName);

				std::map<std::string, FileInfo> _parseManifest(std::string fileName);
				void _saveManifest();

				Options m_options;
				std::map<std::string, FileInfo> m_currentFiles;
				std::map<std::string, FileInfo> m_newFiles;

				unsigned int m_filesToUpdate, m_filesUpdated;
		};
	}
}

#endif
