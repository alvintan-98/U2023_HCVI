// ToolbarManager.h: interface for the CSCToolbarManager class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TOOLBARMANAGER_H__84F78D90_AEB7_4D3B_89B8_E5C994351263__INCLUDED_)
#define AFX_TOOLBARMANAGER_H__84F78D90_AEB7_4D3B_89B8_E5C994351263__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define TOOLBAR_ROW_CNT 1
#define TOOLBAR_IN_ROW_CNT 11
#define ZOOM_SCALE_COUNT 3

#include "BringupFrame.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/rtlib/dmd_addr.h"
#include "system/tools/bringup/BuCommon.h"


class CSCBringupFrame;
struct SToolbarAttr;


//---------------------------------------------------------------
//       CSCToolbarManager
//---------------------------------------------------------------
//

class CSCToolbarManager
{
  public:
    CSCToolbarManager(CSCBringupFrame * pMainFrame);

    ~CSCToolbarManager();

    enum EToolBar
    {
        ID_SEND_TOOLBAR = 0,
        ID_BRA_TOOLBAR,
        ID_COMWIZARD_TOOLBAR,
        ID_PG_TOOLBAR,
        ID_ZOOM_TOOLBAR,
        ID_TRANS_TOOLBAR,
        ID_COLSIZE_TOOLBAR,
		  ID_DPS16_TOOLBAR,
        ID_VIS16_TOOLBAR,
		  ID_DIBU_TOOLBAR,
        ID_TOOLBARS,
    };

    bool AddToolbar(wxToolBar * p_ToolBar);
    void LayoutToolbar();
    void ShowToolbar(int tbIndex);
    void HideToolbar(int tbIndex);
    void DeleteToolbar(int tbIndex);
    int GetLayoutY();
    wxToolBar *ToolBarPtr(int tbIndex)
    {
        return m_pToolbarPtr[tbIndex];
    };

    void CreateSendToolbar();
    void CreateWizardToolbar();
    void CreateBraToolbar();
    void CreateZoomToolbar();
    void CreatePGToolbar();
    void CreateTransToolbar();
    void CreateColSizeToolbar();
	 void CreateDps16Toolbar();
   void CreateVIS16Toolbar();
	void CreateDibuToolbar();

  private:
    static SToolbarAttr m_pToolbarAttr[TOOLBAR_ROW_CNT][TOOLBAR_IN_ROW_CNT];
    static wxToolBar *m_pToolbarPtr[ID_TOOLBARS];

    CSCBringupFrame *m_pMainFrame;
};


#endif // !defined(AFX_TOOLBARMANAGER_H__84F78D90_AEB7_4D3B_89B8_E5C994351263__INCLUDED_)
