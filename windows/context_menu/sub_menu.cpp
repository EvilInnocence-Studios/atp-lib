#include "sub_menu.hpp"

namespace ATC
{
	namespace Windows
	{
		namespace ContextMenu
		{
			SubMenu::~SubMenu()
			{
				clearItems();
			}

			void SubMenu::clearItems()
			{
				std::map<std::string, MenuBase*>::iterator iter;
				for(iter = m_items.begin();iter != m_items.end();iter++)
				{
					delete iter->second;
				}
				m_items.clear();
			}

			void SubMenu::_createMenu(HMENU hMenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags, UINT idCmdCurrent)
			{
				HMENU hNewMenu = ::CreateMenu();
				if(hNewMenu)
				{
					InsertMenu(hMenu, indexMenu, MF_POPUP|MF_BYPOSITION, (UINT)hNewMenu, (LPCWSTR)text().c_str());

					std::map<std::string, MenuBase*>::iterator iter;
					for(iter = m_items.begin();iter != m_items.end();iter++)
					{
						iter->second->createMenu(hNewMenu, -1, idCmdFirst, idCmdLast, uFlags, idCmdCurrent+1);
					}
				}
			}

			MenuBase* SubMenu::getMenu(UINT_PTR idCmd)
			{
				if(id() == idCmd) return this;

				std::map<std::string, MenuBase*>::iterator iter;
				for(iter = m_items.begin();iter != m_items.end();iter++)
				{
					MenuBase* menuItem = iter->second->getMenu(idCmd);
					if(menuItem) return menuItem;
				}

				return NULL;
			}

			void SubMenu::addSubCommand(std::string id, MenuBase* item)
			{
				if(hasSubCommand(id))
				{
					delete m_items[id];
				}

				m_items[id] = item;
			}

			MenuBase* SubMenu::getSubCommand(std::string id)
			{
				return (hasSubCommand(id)) ? m_items[id] : NULL;
			}

			bool SubMenu::hasSubCommand(std::string id)
			{
				return m_items.find(id) != m_items.end();
			}
		}
	}
}
