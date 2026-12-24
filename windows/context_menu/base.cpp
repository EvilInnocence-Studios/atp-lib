#include "base.hpp"

namespace ATC
{
	namespace Windows
	{
		namespace ContextMenu
		{
			MenuBase::MenuBase()
			{
				//TODO: create bitmap object
			}

			MenuBase::MenuBase(std::string text, std::string help, std::string verb)
			{
				m_text = text;
				m_help = help;
				m_verb = verb;
			}

			MenuBase::~MenuBase()
			{
				//TODO: delete bitmap
			}

			STDMETHODIMP MenuBase::createMenu(HMENU hMenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags, UINT idCmdCurrent)
			{
				if(idCmdCurrent == 0) idCmdCurrent = idCmdFirst;

				UINT idCmd = idCmdFirst;

				if (!(CMF_DEFAULTONLY & uFlags))
				{
					_createMenu(hMenu,indexMenu,idCmdFirst,idCmdLast,uFlags,idCmdCurrent);

					//TODO: SetMenuItemBitmaps(hMenu, indexMenu-1, MF_BITMAP | MF_BYPOSITION, hbmp, hbmp);

					return MAKE_HRESULT(SEVERITY_SUCCESS, 0, USHORT(0));
				}

				return MAKE_HRESULT(SEVERITY_SUCCESS, 0, USHORT(0));
			}

			void MenuBase::getCommandString(UINT uFlags, LPSTR pszName, UINT cchMax)
			{
				switch (uFlags) 
				{
					case GCS_HELPTEXT:		// fetch help text for display at the bottom of the explorer window
						strncpy_s(pszName, cchMax, help().c_str(), cchMax);
						break;

					case GCS_VERB:			// language-independent command name for the menu item 
						strncpy_s(pszName, cchMax, verb().c_str(), cchMax);
						break;
				}
			}

			bool MenuBase::isActive(ATC::Containers::FileList fileList)
			{
				return true;
			}

			std::string MenuBase::text()
			{
				return m_text;
			}

			void MenuBase::text(std::string text)
			{
				m_text = text;
			}

			std::string MenuBase::help()
			{
				return m_help;
			}

			void MenuBase::help(std::string help)
			{
				m_help = help;
			}

			std::string MenuBase::verb()
			{
				return m_verb;
			}

			void MenuBase::verb(std::string verb)
			{
				m_verb = verb;
			}

			UINT MenuBase::id()
			{
				return m_id;
			}

			void MenuBase::id(UINT id)
			{
				m_id = id;
			}
		}
	}
}

