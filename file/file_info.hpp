#ifndef file_file_info_h
#define file_file_info_h

#include "dir_info.hpp"

#include <string>
#include <map>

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
			#ifndef ATC_FILE_INFO_DIR_DECLARED
				class Directory;
			#endif

			#define ATC_FILE_INFO_FILE_DECLARED
			class File
			{
				public:
					File(Directory* parent = NULL);
					~File(){}

					typedef std::map<std::string, File*> list;

					std::string& name();
					File* name(std::string n);

					std::string fullName();

					Directory* parent();
					bool hasParent();

					unsigned int& size();
					File* size(unsigned int s);

					std::string& hash();
					File* hash(std::string h);

				private:
					friend class boost::serialization::access;
					friend class Directory;

					Directory* m_parent;
					std::string m_name;
					unsigned int m_size;
					std::string m_hash;
			};
		}
	}
}

namespace boost
{
	namespace serialization
	{
		template<class Archive>
		void serialize(Archive & ar, ATC::File::Info::File & file, const unsigned int version)
		{
			ar & boost::serialization::make_nvp("name",file.name());
			ar & boost::serialization::make_nvp("hash",file.hash());
			ar & boost::serialization::make_nvp("size",file.size());
		}
	}
}

#endif
