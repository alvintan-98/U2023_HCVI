// MenubarManager.cpp: implementation of the CSCMenubarManager class.
//
//////////////////////////////////////////////////////////////////////

#include "MenubarManager.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"

#include <wx/menu.h>

//===============================================================
//       CSCMenubarManager
//===============================================================
//
/*CSCMenubarManager::SMenubarMenus CSCMenubarManager::
    sm_MenubarMenus[MB_MENUBARS] = {
    {
    MB_MAIN, MM_MAIN_MENUS}
    , {
    MB_SCRIPT, MM_SCRIPT_MENUS}
    , {
    MB_INTERACTIVE, MM_INTER_MENUS}
};*/

CSCMenubarManager::SMenubarId CSCMenubarManager::sm_MenuOders[MN_MENUS] = {
    {
    MN_FILE,  "&File", NULL, false}
    , {
    MN_OPTIONS,  "&Options", NULL, false}
    , {
    MN_TOOLS_DEBUG,  "&Tools", NULL, false}
    , {
    MN_TOOLS_TRANSFER,  "&Tools", NULL, false}
    , {
    MN_TOOLS_TRANSFER_COLSIZE,  "&Tools", NULL, false}
    , {
    MN_DPIN96,  "Dpin&96", NULL, false}
    , {
    MN_DPIN96_INCDEC,  "Dpin&96", NULL, false}
	, {
    MN_DPS16,  "Dps&16", NULL, false}
    , {
    MN_VIS16,  "&VIS16", NULL, false}
	 , {
    MN_DIBU,  "&DIBU", NULL, false}, 

#ifdef STATUS_MAILBOX
     {MN_SMB,  "&StatusMailbox", NULL, false}, 
#endif //STATUS_MAILBOX
    {
    MN_HELP,  "&Help", NULL, false}
};

/*CSCMenubarManager::EMenu CSCMenubarManager::sm_MainMbIds[MM_MAIN_MENUS] = {
MN_FILE, MN_OPTIONS, MN_DPIN96, MN_SMB, MN_HELP};

CSCMenubarManager::EMenu CSCMenubarManager::sm_ScriptMbIds[MM_SCRIPT_MENUS] = {
MN_FILE, MN_OPTIONS, MN_TOOLS_DEBUG, MN_DPIN96, MN_SMB, MN_HELP};

CSCMenubarManager::EMenu CSCMenubarManager::sm_InterMbIds[MM_INTER_MENUS] = {
MN_FILE, MN_OPTIONS, MN_TOOLS_TRANSFER, MN_DPIN96, MN_SMB, MN_HELP};*/

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCMenubarManager::CSCMenubarManager(CSCBringupFrame * pMainFrame):
m_pMainFrame(pMainFrame), m_pMenuBar(NULL)
{
}

CSCMenubarManager::~CSCMenubarManager()
{
#if 0
    /*
     * for(int i=0; i < MN_MENUS; i++)
     * {
     * if(!sm_MenuOders[i].m_bActive)
     * delete sm_MenuOders[i].m_pMenu;
     * }
     */
#endif
}

void
CSCMenubarManager::Append(EMenu eMenu)
{
    m_pMenuBar->Append(sm_MenuOders[eMenu].m_pMenu,
                       sm_MenuOders[eMenu].m_MenuName);
    sm_MenuOders[eMenu].m_bActive = true;
}

void
CSCMenubarManager::Remove(EMenu eMenu)
{
    int index = m_pMenuBar->FindMenu(sm_MenuOders[eMenu].m_MenuName);

    if (index == wxNOT_FOUND)
        return;
    wxMenu *pMenu = m_pMenuBar->Remove(index);

    sm_MenuOders[eMenu].m_bActive = false;
    delete pMenu;

    m_pMainFrame->Refresh();
}

void
CSCMenubarManager::AddMenu(EMenu eMenu)
{
    if (!sm_MenuOders[eMenu].m_bActive) {
        int i, index = 0;

        for (i = eMenu - 1; i >= 0; i--) {
            if (sm_MenuOders[i].m_bActive) {
                index = m_pMenuBar->FindMenu(sm_MenuOders[i].m_MenuName);
                if (index != wxNOT_FOUND)
                    break;
            }
        }
        m_pMenuBar->Insert(index + 1, CreaterMenu(eMenu),
                           sm_MenuOders[eMenu].m_MenuName);
        sm_MenuOders[eMenu].m_bActive = true;
    }
    m_pMainFrame->Refresh();
}

wxMenu *
CSCMenubarManager::CreaterMenu(EMenu eMenu)
{
    wxMenu *pMenu = NULL;

    switch (eMenu) {
     case MN_TOOLS_DEBUG:
         {
             //Tools
             pMenu = sm_MenuOders[MN_TOOLS_DEBUG].m_pMenu = new wxMenu;

//#define TOOLS_SUBMEN
#if defined(TOOLS_SUBMEN)
             wxMenu *pDebugMenu = new wxMenu;

             pDebugMenu->Append(CSCBringupFrame::ID_BTN_DEBUGRUN, _T("&Run\tCtrl+R"), "", wxITEM_CHECK);
             pDebugMenu->Append(CSCBringupFrame::ID_BTN_DEBUGREPEAT,
                                _T("Re&peat\tCtrl+T"), "", wxITEM_CHECK);
             pDebugMenu->Append(CSCBringupFrame::ID_BTN_DEBUGSTEP,
                                _T("&Step\tCtrl+L"), "", wxITEM_CHECK);
             pDebugMenu->Append(CSCBringupFrame::ID_BTN_DEBUGSTOP,
                                _T("S&top\tCtrl+Q"));
             pMenu->Append(CSCBringupFrame::ID_DEBUG_MENU, _T("&Debug"),
                           pDebugMenu);
#else
             pMenu->Append(CSCBringupFrame::ID_BTN_DEBUGRUN, _T("&Run\tCtrl+R"), "", wxITEM_CHECK);
             pMenu->Append(CSCBringupFrame::ID_BTN_DEBUGREPEAT,
                           _T("Re&peat\tCtrl+T"), "", wxITEM_CHECK);
             pMenu->Append(CSCBringupFrame::ID_BTN_DEBUGSTEP, _T("&Step\tCtrl+L"), "", wxITEM_CHECK);
             pMenu->Append(CSCBringupFrame::ID_BTN_DEBUGSTOP, _T("S&top\tCtrl+Q"));
#endif

             break;
         }
     case MN_TOOLS_TRANSFER:
         {
             //Transfer
             pMenu = sm_MenuOders[MN_TOOLS_TRANSFER].m_pMenu = new wxMenu;

#if defined(TOOLS_SUBMEN)
             wxMenu *pTransferMenu = new wxMenu;

             pTransferMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_FROM,
                                   _T("&Data From HW"));
             pTransferMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_TO,
                                   _T("Data To &HW"));
             pMenu->Append(CSCBringupFrame::ID_TRANSFER_MENU, _T("&Transfer"),
                           pTransferMenu);
#else
             pMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_FROM,
                           _T("&Data From HW"));
             pMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_TO,
                           _T("Data To &HW"));
#endif
             break;
         }
     case MN_TOOLS_TRANSFER_COLSIZE:
         {
             //Transfer and col_size
             pMenu = sm_MenuOders[MN_TOOLS_TRANSFER_COLSIZE].m_pMenu = new wxMenu;

#if defined(TOOLS_SUBMEN)
             wxMenu *pTransferMenu = new wxMenu;

             pTransferMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_FROM,
                                   _T("&Data From HW"));
             pTransferMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_TO,
                                   _T("Data To &HW"));
             pMenu->Append(CSCBringupFrame::ID_TRANSFER_MENU, _T("&Transfer"),
                           pTransferMenu);
#else
             pMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_FROM,
                           _T("&Data From HW"));
             pMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_TO,
                           _T("Data To &HW"));
#endif
             pMenu->Append(CSCBringupFrame::ID_BTN_COL_AUTO_SIZE,                             
                             _T("Auto Size Columns"));

             break;
         }

     case MN_DPIN96:
         {
             //Dpin96
             pMenu = sm_MenuOders[MN_DPIN96].m_pMenu = new wxMenu;


             pMenu->Append(CSCBringupFrame::ID_BTN_DPIN96_INIT,
                           _T("I&nitialization \tCtrl+I"));
             pMenu->Append(CSCBringupFrame::ID_BI_STATE,
                           _T("&BI Page State...\tCtrl+B"));
             pMenu->Append(CSCBringupFrame::ID_BTN_TEST_POINT,
                           _T("&Test Point"));
             pMenu->AppendSeparator();
             pMenu->Append(CSCBringupFrame::ID_BTN_DIAGRAMVIEW,
                           _T("&Venus Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PATEDRIVERVIEW,
                           _T("&Driver Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PATECOMPARATORVIEW,
                           _T("C&omparator Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PPMUVIEW,
                           _T("&PPMU Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PATEDIAGANDTEST,
                           _T("&Diag and Test Mux Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_CENTRALVIEW,
                           _T("&Central Resources Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_CLONEPATECHANNEL,
                           _T("C&lone Channel"));
             pMenu->AppendSeparator();
#if 0
             wxMenu *pPGBurstMenu = new wxMenu;

             pPGBurstMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTRUN,
                                  _T("&RunPG"));
             pPGBurstMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTSTOP,
                                  _T("&StopPG"));
             pPGBurstMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTSTOPINFLOOP,
                                  _T("&StopPG Infinite Loop"));

             pMenu->Append(CSCBringupFrame::ID_PGBURST_MENU, _T("&PG Burst"),
                           pPGBurstMenu);
#else

             pMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTRUN,
                                  _T("&RunPG"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTSTOP,
                                  _T("&StopPG"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTSTOPINFLOOP,
                                  _T("&StopPG Infinite Loop"));
#endif

   			 pMenu->AppendSeparator();
			 pMenu->Append(CSCBringupFrame::ID_BTN_RELLOADBOARD,
                                  _T("Relay Load Board"));

             break;
         }
     case MN_DPIN96_INCDEC:
         {
             //Dpin96
             pMenu = sm_MenuOders[MN_DPIN96_INCDEC].m_pMenu = new wxMenu;


             pMenu->Append(CSCBringupFrame::ID_BTN_DPIN96_INIT,
                           _T("I&nitialization \tCtrl+I"));
             pMenu->Append(CSCBringupFrame::ID_BI_STATE,
                           _T("&BI Page State...\tCtrl+B"));
             pMenu->Append(CSCBringupFrame::ID_BTN_TEST_POINT,
                           _T("&Test Point"));
             pMenu->AppendSeparator();
             pMenu->Append(CSCBringupFrame::ID_BTN_DIAGRAMVIEW,
                           _T("&Venus Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PATEDRIVERVIEW,
                           _T("&Driver Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PATECOMPARATORVIEW,
                           _T("C&omparator Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PPMUVIEW,
                           _T("&PPMU Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PATEDIAGANDTEST,
                           _T("&Diag and Test Mux Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_CENTRALVIEW,
                           _T("&Central Resources Diagram"));
             pMenu->Append(CSCBringupFrame::ID_BTN_CLONEPATECHANNEL,
                           _T("C&lone Channel"));
             pMenu->AppendSeparator();
#if 0
             wxMenu *pPGBurstMenu = new wxMenu;

             pPGBurstMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTRUN,
                                  _T("&RunPG"));
             pPGBurstMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTSTOP,
                                  _T("&StopPG"));
             pPGBurstMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTSTOPINFLOOP,
                                  _T("&StopPG Infinite Loop"));

             pMenu->Append(CSCBringupFrame::ID_PGBURST_MENU, _T("&PG Burst"),
                           pPGBurstMenu);
#else

             pMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTRUN,
                                  _T("&RunPG"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTSTOP,
                                  _T("&StopPG"));
             pMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTSTOPINFLOOP,
                                  _T("&StopPG Infinite Loop"));
#endif

			 pMenu->AppendSeparator();
			 pMenu->Append(CSCBringupFrame::ID_BTN_RELLOADBOARD,
                                  _T("Relay Load Board"));

             pMenu->AppendSeparator();
             pMenu->Append(CSCBringupFrame::ID_BTN_INCREMENT,
                                  _T("Increment Cal Value \tCtrl+P"));
             pMenu->Append(CSCBringupFrame::ID_BTN_DECREMENT,
                                  _T("Decrement Cal Value \tCtrl+M"));
             
             break;
         }

#ifdef STATUS_MAILBOX
     case MN_SMB:
         //StatusMailbox
         pMenu = sm_MenuOders[MN_SMB].m_pMenu = new wxMenu;
         pMenu->AppendCheckItem(CSCBringupFrame::ID_MENU_SMB_STATE,
                                "&Bus Master");
         pMenu->Check(CSCBringupFrame::ID_MENU_SMB_STATE,
                      m_pMainFrame->SelectedBoard()->getBusMasteringState());
         pMenu->Append(CSCBringupFrame::ID_MENU_SMB_GENFAULT,
                       _T("&Generate Fault..."), CreateSMBFaultsMenu());
         break;
#endif //STATUS_MAILBOX
     case MN_DPS16:
       {
         //DPS16
         pMenu = sm_MenuOders[MN_DPS16].m_pMenu = new wxMenu;
         pMenu->Append(CSCBringupFrame::ID_BTN_DPS16_BLOCKDIAGRAM,
           "&Dps16 Block Diagram");
         break;
       }
     case MN_VIS16:
       {
         //VIS16
         pMenu = sm_MenuOders[MN_VIS16].m_pMenu = new wxMenu;
         pMenu->Append(CSCBringupFrame::ID_BTN_VIS16_MAIN,"&Main Panel");
         pMenu->Append(CSCBringupFrame::ID_BTN_VIS16_MEASUREMENT,"M&easurement Panel");
         pMenu->Append(CSCBringupFrame::ID_BTN_VIS16_COMPARATOR,"&Comparator Panel");
#ifdef VIS16_SELFTEST
         pMenu->Append(CSCBringupFrame::ID_BTN_VIS16_SELFTEST,"&Selftest Panel");
#endif
         break;
       }
    case MN_DIBU:
      {
        //DIBU
        pMenu = sm_MenuOders[MN_DIBU].m_pMenu = new wxMenu;
#if 0
        wxMenu *pBPMMenu = new wxMenu;
        
        pBPMMenu->Append(CSCBringupFrame::ID_BTN_EVENTROUTING,
          _T("Event &Routing by Slot"));
        pBPMMenu->Append(CSCBringupFrame::ID_BTN_EVENTCONFIG,
          _T("Logic Event &Configuration"));
        
        pMenu->Append(CSCBringupFrame::ID_BPM_MENU, _T("&BPM"),
          pBPMMenu);
#else
        pMenu->Append(CSCBringupFrame::ID_BTN_EVENTROUTING,
          _T("BPM Event &Routing by Slot"));
        pMenu->Append(CSCBringupFrame::ID_BTN_EVENTCONFIG,
          _T("BPM Logic Event &Configuration"));
		  pMenu->AppendSeparator();

		  pMenu->AppendCheckItem(CSCBringupFrame::ID_BTN_10MHZCLKPWEN,
                                "&10 MHz Clock Power Enable");        
		  
		  pMenu->AppendCheckItem(CSCBringupFrame::ID_BTN_400MHZCLKPWEN,
                                "&400 MHz Clock Power Enable");
#endif
      }

     default:
       break;
    }
    return pMenu;
}

void
CSCMenubarManager::CreaterMenuBar()
{
    m_pMenuBar = new wxMenuBar;

    wxMenu *pMenu = NULL;

    //File
    pMenu = sm_MenuOders[MN_FILE].m_pMenu = new wxMenu;
    pMenu->Append(wxID_NEW, _T("&New...\tCtrl-N"));
    pMenu->Append(wxID_OPEN, _T("&Open...\tCtrl-O"));
    pMenu->Append(wxID_SAVE, _T("&Save\tCtrl-S"));
    pMenu->Append(wxID_SAVEAS, _T("Save &As..."));
    pMenu->AppendSeparator();
    pMenu->Append(wxID_EXIT, _T("E&xit\tAlt-X"));
    wxGetApp().GetDocManager()->FileHistoryUseMenu(pMenu);

    //Options
    pMenu = sm_MenuOders[MN_OPTIONS].m_pMenu = new wxMenu;
    pMenu->Append(CSCBringupFrame::ID_DBGSETTINGS, _T("&Debug Settings"));

#if 0
    /*
     * //Debug
     * pMenu = sm_MenuOders[MN_DEBUG].m_pMenu = new wxMenu;
     * pMenu->Append(CSCBringupFrame::ID_RUN, _T("&Run"));
     * pMenu->Append(CSCBringupFrame::ID_LOOP, _T("&Loop"));
     * pMenu->Append(CSCBringupFrame::ID_REPEAT, _T("Re&peat"));
     * pMenu->Append(CSCBringupFrame::ID_STEP, _T("&Step"));
     * pMenu->Append(CSCBringupFrame::ID_STOP, _T("S&top"));
     * 
     * //Transfer
     * pMenu = sm_MenuOders[MN_TRANSFER].m_pMenu = new wxMenu;    
     * pMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_TO , _T("&Data From HW"));
     * pMenu->Append(CSCBringupFrame::ID_BTN_TRANS_DATA_FROM , _T("Data To &HW"));
     * 
     * //BiPage
     * pMenu = sm_MenuOders[MN_BI_PAGE].m_pMenu = new wxMenu;
     * pMenu->Append(CSCBringupFrame::ID_BI_STATE , _T("&State...\tCtrl-B"));
     * 
     * //Dpin96
     * pMenu = sm_MenuOders[MN_DPIN96].m_pMenu = new wxMenu;
     * pMenu->Append(CSCBringupFrame::ID_BTN_DIAGRAMVIEW, _T("&Venus Diagram"));
     * pMenu->Append(CSCBringupFrame::ID_BTN_PPMUVIEW, _T("&PPMU Diagram"));
     * pMenu->Append(CSCBringupFrame::ID_BTN_CENTRALVIEW, _T("&Central Resources Diagram"));
     * pMenu->AppendSeparator();
     * 
     * wxMenu *pPGBurstMenu = new wxMenu;;
     * pPGBurstMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTRUN, _T("&Run"));
     * pPGBurstMenu->Append(CSCBringupFrame::ID_BTN_PGBURSTSTOP, _T("&Stop"));
     * 
     * pMenu->Append(CSCBringupFrame::ID_PGBURST_MENU, _T("&PG Burst"), pPGBurstMenu);
     * 
     * //StatusMailbox
     * pMenu = sm_MenuOders[MN_SMB].m_pMenu = new wxMenu;
     * pMenu->AppendCheckItem(CSCBringupFrame::ID_MENU_SMB_STATE, "&Bus Master");
     */
#endif

    //Help
    pMenu = sm_MenuOders[MN_HELP].m_pMenu = new wxMenu;
    pMenu->Append(CSCBringupFrame::ID_BU_CONTENTS, _T("&Contents\tF1"));
    pMenu->Append(CSCBringupFrame::ID_BU_ABOUT, _T("&About"));

    ////
    Append(MN_FILE);
    Append(MN_OPTIONS);
#if 0
    /* Append(MN_TRANSFER);
     * Append(MN_DEBUG);
     * Append(MN_BI_PAGE);
     * Append(MN_DPIN96);
     * Append(MN_SMB);
     */
#endif
    Append(MN_HELP);

    m_pMainFrame->SetMenuBar(m_pMenuBar);
}

#ifdef STATUS_MAILBOX

wxMenu *
CSCMenubarManager::CreateSMBFaultsMenu()
{
    CSCInstrument *pInstr = m_pMainFrame->SelectedBoard();

    const char **pFaultsNames = NULL;
    int iNamesCount = 0;

    pInstr->FaultNamesArr(pFaultsNames, iNamesCount);

    wxMenu *menu = new wxMenu;
    int iCurrID = CSCBringupFrame::ID_MENU_SMB_GENFAULT;

    for (int i = 0; i < iNamesCount; ++i) {
        const char *pName = *(pFaultsNames + i);

        menu->Append(++iCurrID, pName);
    }

    return menu;
}

void
CSCMenubarManager::ChangeSMBState(bool check)
{
    sm_MenuOders[MN_SMB].m_pMenu->Check(CSCBringupFrame::ID_MENU_SMB_STATE,
                                        check);
}
#endif //STATUS_MAILBOX

void
CSCMenubarManager::Change10MHzClkPwEnState(bool check)
{
	sm_MenuOders[MN_DIBU].m_pMenu->Check(CSCBringupFrame::ID_BTN_10MHZCLKPWEN,
                                        check);
}

void
CSCMenubarManager::Change400MHzClkPwEnState(bool check)
{
	sm_MenuOders[MN_DIBU].m_pMenu->Check(CSCBringupFrame::ID_BTN_400MHZCLKPWEN,
                                        check);
}
