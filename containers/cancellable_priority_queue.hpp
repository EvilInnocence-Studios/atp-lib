#ifndef atc_cancellable_priority_queue_h
#define atc_cancellable_priority_queue_h

#include "atc/atc.hpp"

#include <vector>
#include <map>
#include <stack>
#include <queue>
#include <functional>

#include <boost/smart_ptr.hpp>

namespace ATC
{
	namespace Containers
	{
		template<class T, class PriorityCompare = std::less<T>, class ItemCompare = std::less<T> >
		class CancellablePriorityQueue
		{
			private:
				struct QueueItem
				{
					bool active;
					T item;
				};
				std::auto_ptr<std::stack<unsigned int> > m_availableSlots;
				std::auto_ptr<std::vector<QueueItem> > m_items;
				std::auto_ptr<std::map<T, unsigned int, ItemCompare> > m_itemIndexMap;
				std::auto_ptr<std::priority_queue<T, std::vector<T>, PriorityCompare> > m_queue;

			public:
				CancellablePriorityQueue()
				{
					clear();
				}

				bool empty()
				{
					return m_queue->empty();
				}

				size_t size()
				{
					return m_queue->size();
				}

				T top()
				{
					while(!m_queue->empty())
					{
						//Get the top item and its index
						T item = m_queue->top();
						unsigned int index = (*m_itemIndexMap)[item];
						QueueItem queueItem = (*m_items)[index];
						if(queueItem.active)
						{
							return queueItem.item;
						}
						pop();
					}

					return T();
				}

				void push(T item)
				{
					unsigned int index;
					if(m_availableSlots->empty())
					{
						index = m_items->size();
						m_items->push_back(QueueItem());
					}
					else
					{
						index = m_availableSlots->top();
						m_availableSlots->pop();
					}

					(*m_items)[index].active = true;
					(*m_items)[index].item = item;
					(*m_itemIndexMap)[item] = index;
					m_queue->push(item);
				}

				void pop()
				{
					if(empty()) return;

					//Get the index of the top item and remove it from the queue
					T item = m_queue->top();
					m_queue->pop();
					unsigned int index = (*m_itemIndexMap)[item];

					//The item's slot is now available
					m_availableSlots->push(index);

					//Don't need to keep track of its index any more
					m_itemIndexMap->erase(item);
				}

				void cancel(T item)
				{
					if(m_itemIndexMap->find(item) == m_itemIndexMap->end()) return;

					unsigned int index = (*m_itemIndexMap)[item];
					(*m_items)[index].active = false;
					m_itemIndexMap->erase(item);
				}

				void clear()
				{
					m_availableSlots.reset(new std::stack<unsigned int>());
					m_items.reset(new std::vector<QueueItem>());
					m_itemIndexMap.reset(new std::map<T, unsigned int, ItemCompare>());
					m_queue.reset(new std::priority_queue<T, std::vector<T>, PriorityCompare>());
				}

				void rebuild()
				{
					std::auto_ptr<std::priority_queue<T, std::vector<T>, PriorityCompare> > newQueue(
						new std::priority_queue<T, std::vector<T>, PriorityCompare>()
					);

					FOREACH((*m_itemIndexMap), item)
					{
						newQueue->push((*m_items)[item->second].item);
					}

					m_queue = newQueue;
				}
		};
	}
}

#endif
