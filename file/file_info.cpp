#include "file_info.hpp"

namespace ATC
{
	namespace File
	{
		namespace Info
		{
			File::File(Directory* parent)
			{
				m_parent = parent;
			}

			std::string& File::name()
			{
				return m_name;
			}

			File* File::name(std::string n)
			{
				m_name = n;
				return this;
			}

			std::string File::fullName()
			{
				return  hasParent() ? name() + parent()->fullName() : name();
			}

			Directory* File::parent()
			{
				return m_parent;
			}

			bool File::hasParent()
			{
				return !(m_parent == NULL);
			}

			unsigned int& File::size()
			{
				return m_size;
			}

			File* File::size(unsigned int s)
			{
				m_size = s;
				return this;
			}

			std::string& File::hash()
			{
				return m_hash;
			}

			File* File::hash(std::string h)
			{
				m_hash = h;
				return this;
			}
		}
	}
}
