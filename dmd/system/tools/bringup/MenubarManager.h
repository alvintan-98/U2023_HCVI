// MenubarManager.h: interface for the CSCMenubarManager class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MENUBARMANAGER_H__F6875F7A_7F2A_49B4_9CD9_278CD55B3EE3__INCLUDED_)
#define AFX_MENUBARMANAGER_H__F6875F7A_7F2A_49B4_9CD9_278CD55B3EE3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class wxMenu;
class wxMenuBar;
class CSCBringupFrame;

//---------------------------------------------------------------
//       CSCMenubarManager
//---------------------------------------------------------------
//

class CSCMenubarManager
{
  public:
    /*enum EMenubar
    {
        MB_MAIN,
        MB_SCRIPT,
        MB_INTERACTIVE,
        MB_MENUBARS
    };

    enum EMenubarMenus
    {
        MM_MAIN_MENUS = 5,
        MM_SCRIPT_MENUS = 6,
        MM_INTER_MENUS = 6,
    };*/
    enum EMenu
    {
        MN_FILE,
        MN_OPTIONS,
        MN_TOOLS_DEBUG,
        MN_TOOLS_TRANSFER,
        MN_TOOLS_TRANSFER_COLSIZE,
        MN_DPIN96,
        MN_DPIN96_INCDEC,
		MN_DPS16,
        MN_VIS16,
        MN_DIBU,

#ifdef STATUS_MAILBOX
        MN_SMB,
#endif
        MN_HELP,
        MN_MENUS
    };

    /*struct SMenubarMenus
    {
        EMenubar m_MenubarId;
        EMenubarMenus m_iMenus;
    };*/

    struct SMenubarId
    {
        EMenu m_MenuId;
        const char *m_MenuName;
        wxMenu *m_pMenu;
        bool m_bActive;
    };

  public:
      CSCMenubarManager(CSCBringupFrame * pMainFrame);

     ~CSCMenubarManager();

    void CreaterMenuBar();
    wxMenu *CreaterMenu(EMenu eMenu);

    void Append(EMenu eMenu);
    void Remove(EMenu eMenu);

    void AddMenu(EMenu eMenu);

#ifdef STATUS_MAILBOX
    void ChangeSMBState(bool check);
#endif //STATUS_MAILBOX

	 void Change10MHzClkPwEnState(bool check);
	 void Change400MHzClkPwEnState(bool check);
	 
  private:
//    static SMenubarMenus sm_MenubarMenus[MB_MENUBARS];
    static SMenubarId sm_MenuOders[MN_MENUS];

//    static EMenu sm_MainMbIds[MM_MAIN_MENUS];
//    static EMenu sm_ScriptMbIds[MM_SCRIPT_MENUS];
//    static EMenu sm_InterMbIds[MM_INTER_MENUS];

#ifdef STATUS_MAILBOX
  private:
      wxMenu * CSCMenubarManager::CreateSMBFaultsMenu();
#endif //STATUS_MAILBOX


  private:
      CSCBringupFrame * m_pMainFrame;
    wxMenuBar *m_pMenuBar;
};


#endif // !defined(AFX_MENUBARMANAGER_H__F6875F7A_7F2A_49B4_9CD9_278CD55B3EE3__INCLUDED_)
