#ifndef CONTEXT_MENU_BASE_H
#define CONTEXT_MENU_BASE_H

#include "stdafx.h"
#include <direct.h>
#include <io.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <vector>
#include <string>

#include "atc/containers.hpp"

namespace ATC
{
	namespace Windows
	{
		namespace ContextMenu
		{
			class MenuBase
			{
				public:
					MenuBase();
					MenuBase(std::string text, std::string help, std::string verb);
					virtual ~MenuBase();

					STDMETHODIMP createMenu(HMENU hMenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags, UINT idCmdCurrent = 0);
					void getCommandString(UINT uFlags, LPSTR pszName, UINT cchMax);
					virtual MenuBase* getMenu(UINT_PTR idCmd) = 0;

					std::string text();
					void text(std::string text);

					std::string help();
					void help(std::string help);

					std::string verb();
					void verb(std::string verb);

					UINT id();
					void id(UINT id);

				protected:
					virtual void _createMenu(HMENU hMenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags,  UINT idCmdCurrent) = 0;
					virtual bool isActive(ATC::Containers::FileList fileList);

				private:
					UINT m_id,m_offset;
					std::string m_text,m_help,m_verb;
					//CBitmap m_image;
			};
		}
	}
}

#endif