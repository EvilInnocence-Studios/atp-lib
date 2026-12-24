#ifndef CONTEXT_MENU_SUBMENU_H
#define CONTEXT_MENU_SUBMENU_H

#include <direct.h>
#include <io.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <vector>
#include <map>
#include <string>
#include "base.hpp"

namespace ATC
{
	namespace Windows
	{
		namespace ContextMenu
		{
			class SubMenu : public MenuBase
			{
				public:
					SubMenu(){}
					SubMenu(std::string text, std::string help, std::string verb) : MenuBase(text,help,verb){};
					~SubMenu();

					void clearItems();

					MenuBase* getMenu(UINT_PTR idCmd);

					void addSubCommand(std::string id, MenuBase* item);
					MenuBase* getSubCommand(std::string id);
					bool hasSubCommand(std::string id);

				protected:
					void _createMenu(HMENU hMenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags,  UINT idCmdCurrent);

				private:
					std::map<std::string, MenuBase*> m_items;
			};
		}
	}
}

#endif