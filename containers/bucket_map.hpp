#ifndef ATC_CONTAINER_BUCKET_MAP_H
#define ATC_CONTAINER_BUCKET_MAP_H

#ifndef ATC_CONTAINERS_LIB_INC
	#define ATC_CONTAINERS_LIB_INC
	#ifndef ATC_CONTAINERS_SRC
		#pragma comment(lib,"Containers.lib")
	#endif
#endif

#include <map>
#include <vector>

namespace ATC
{
	namespace Containers
	{
		template <class Key, class T>
		class BucketMap
		{
			public:
				BucketMap();

				T get(Key key, unsigned int index = 0)
				{
					return m_data[key][index];
				}

				std::vector<T> getAll(Key key)
				{
					return m_data[key];
				}

				void add(Key key, T obj)
				{
					m_data[key].push_back(obj);
				}

				void remove(Key key, unsigned int index = 0)
				{
					m_data[key].erase(index);
				}

				void removeAll(Key key)
				{
					m_data[key].clear();
				}

			private:
				std::map<Key, std::vector<T> > m_data;
		};
	}
}

#endif
