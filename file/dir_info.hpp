#ifndef file_dir_info_h
#define file_dir_info_h

#include "file_info.hpp"

#include <string>
#include <vector>
#include <map>

#include <boost/serialization/map.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/serialization/string.hpp>
#include <boost/serialization/nvp.hpp>
#include <boost/archive/xml_oarchive.hpp>
#include <boost/archive/xml_iarchive.hpp>

namespace ATC
{
	namespace File
	{
		namespace Info
		{
			#ifndef ATC_FILE_INFO_FILE_DECLARED
				class File;
			#endif

			#define ATC_FILE_INFO_DIR_DECLARED
			class Directory
			{
				public:
					Directory(Directory* parent = NULL);
					~Directory();

					std::string& name();
					void name(std::string n);

					std::string fullName();

					Directory* parent();
					bool hasParent();

					typedef std::map<std::string, Directory*> list;

					void readXML(std::string fileName);
					void readXML(std::istream& inFile);

					void writeXML(std::string fileName);
					void writeXML(std::ostream& outFile);

					File* getFile(std::string fileName);

					bool hasFile(std::string fileName);
					bool hasDirectory(std::string dirName);
					Directory* createDirectory(std::string dirName);
					File* createFile(std::string fileName);

					std::map<std::string,Directory*>& subDirectories();
					std::map<std::string,File*>& files();

					std::vector<File*> changedFiles(Directory* otherDirectory);
					std::vector<File*> newFiles(Directory* otherDirectory);
					std::vector<File*> missingFiles(Directory* otherDirectory);

				private:
					friend class boost::serialization::access;

					void resetParents();

					std::vector<File*> diffFiles(Directory* otherDirectory, std::string operation);

					Directory* m_parent;
					std::string m_name;
					std::map<std::string, Directory*> m_subDirectories;
					std::map<std::string, File*> m_files;
			};
		}
	}
}

namespace boost
{
	namespace serialization
	{
		template<class Archive>
		void serialize(Archive & ar, ATC::File::Info::Directory & dir, const unsigned int version)
		{
			ar & boost::serialization::make_nvp("name",dir.name());
			ar & boost::serialization::make_nvp("subdirectories",dir.subDirectories());
			ar & boost::serialization::make_nvp("files",dir.files());
		}
	}
}

#endif