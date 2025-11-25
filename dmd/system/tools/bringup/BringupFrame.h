// BringupFrame.h: interface for the CSCBringupFrame class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BRINGUPFRAME_H__023DA35F_6B71_47CD_A894_365C7DEC9789__INCLUDED_)
#define AFX_BRINGUPFRAME_H__023DA35F_6B71_47CD_A894_365C7DEC9789__INCLUDED_


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wx/mdi.h"
#include "wx/docview.h"
#include "wx/docmdi.h"
#include "wx/process.h"
#include "wx/txtstrm.h"
#include "wx/textctrl.h"
#include "wx/toolbar.h"
#include <wx/timer.h>

#include "InstDpin96.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/rtlib/dmd_addr.h"
#include "system/include/common/idTranslations.h"
#include "system/tools/bringup/BuCommon.h"
#include "ToolbarManager.h"

#include "wx/html/helpfrm.h"
#include "wx/html/helpctrl.h"
#include "wx/filesys.h"
#include "wx/fs_zip.h"

#include "wx/string.h"
#include "BringupDlgs.h"


class CSCBuTester;
class CSCDebugger;
class CSCBringupView;
class CSCDebugThread;
class CSCInstrument;
class CSCDpin96RegCmd;
class CSCDpin96Read;
class CSCDpin96Write;
class CSCTreeCtrl;
class CSCChanSelCombo;
class CSCRightPanel;
class CSCBringupFrame;
class CSCBottomPanel;
class CSCInteractView;
class CSCSpinCtrl;

class CSCOutputText;
class CSCPgTimer;
class CSCToolbarManager;

class wxStaticBitmap;
class CSCMenubarManager;
class wxSpinEvent;

enum EPgState
{
    PG_STOPPED,
    PG_RUNNING
};

struct SToolbarAttr
{
    int iIndex;
};

struct SZoomValue
{
    double dZStatus;
    const char *strZoomValue;
};

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxEVT_MY_CUSTOM_COMMAND, 7777)
END_DECLARE_EVENT_TYPES()



// Define a new frame
class CSCBringupFrame:public wxDocMDIParentFrame
{
    DECLARE_CLASS(CSCBringupFrame)
  public:
    void OnIdle(wxIdleEvent & event);

    enum eCommon
    {
        ID_COMBO_INSTRUMENTS = 100,
//    ID_COMBO_DPIN96_SECTIONS,
        ID_COMBO_READDATARADIX,
        ID_COMBO_CHANNELSELECTOR,
        ID_TREE,
        ID_BTN_BROADCAST,
        ID_BU_ABOUT,
        ID_BU_CONTENTS,
        ID_CLOSE,
        ID_RUN_OUTPUT
    };

    enum eFrameToolBar
    {
        // ID_SEND_TOOLBAR = 0,
        ID_DEBUG_MENU = 200,    //SB
        ID_BTN_DEBUGRUN,
        ID_BTN_DEBUGREPEAT,
        ID_BTN_DEBUGSTEP,
        ID_BTN_DEBUGSTOP,

        // ID_BRA_TOOLBAR = 1,
        ID_URAM_OFFSET = 207,

        // ID_COMWIZARD_TOOLBAR = 2,
        ID_BTN_COMMANDWIZARD,

		  ID_BTN_TEST_POINT,
        // ID_PG_TOOLBAR = 3,
        ID_PGBURST_MENU,
        ID_BTN_DPIN96_INIT, 
        ID_BTN_PGBURSTRUN,
        ID_BTN_PGBURSTSTOP,
        ID_BTN_PGBURSTSTOPINFLOOP,
        ID_BTN_DIAGRAMVIEW,
        ID_BTN_PPMUVIEW,
        ID_BTN_PATEDRIVERVIEW,
        ID_BTN_PATECOMPARATORVIEW,
        ID_BTN_PATEDIAGANDTEST,
        ID_BTN_CENTRALVIEW,
        ID_BTN_CLONEPATECHANNEL,
        // ID_ZOOM_TOOLBAR = 4,
        ID_COMBO_ZOOM,
        ID_BTN_ZOOMIN,
        ID_BTN_ZOOMOUT,
        // ID_TRANS_TOOLBAR = 5
        ID_TRANSFER_MENU,
        ID_BTN_TRANS_DATA_FROM,
        ID_BTN_TRANS_DATA_TO,
        //ID_COLSIZE_TOOLBAR = 6
        ID_BTN_COL_AUTO_SIZE,
		  //ID_DPS16_TOOLBAR = 7
        ID_BTN_DPS16_BLOCKDIAGRAM,
		  // ID_TOOLBARS = 8,

        ID_BTN_VIS16_MAIN,
        ID_BTN_VIS16_MEASUREMENT,
        ID_BTN_VIS16_COMPARATOR,
#ifdef VIS16_SELFTEST
        ID_BTN_VIS16_SELFTEST,
#endif
		  ID_BTN_10MHZCLKPWEN,
		  ID_BTN_400MHZCLKPWEN,

      ID_BPM_MENU,
      ID_BTN_EVENTROUTING,
      ID_BTN_EVENTCONFIG,
      ID_BTN_INCREMENT,
        ID_BTN_DECREMENT,
		ID_BTN_RELLOADBOARD,
        ID_MENU_SMB_STATE,
        ID_MENU_SMB_GENFAULT,
        ID_MENU_GENFAULT_F0,
        ID_MENU_GENFAULT_F1,
        ID_MENU_SMB_FAULT_LAST = ID_MENU_GENFAULT_F1,
    };


    enum eOptions
    {
        ID_DBGSETTINGS = 300    /*,
                                 * ID_COLORMODE */
    };
    enum EDebugState
    {
        DEBUG_STOPPED = 400,
        DEBUG_RUNNING
    };

    enum EPGBurst
    {
        ID_PGBURST = 600,
        ID_PG_OMNI0,
        ID_PG_OMNI1
    };

    enum eBIPage
    {
        ID_SAVE_REG = 700,
        ID_BI_STATE,
        ID_RESTORE_REG
    };


    enum EMenu
    {
        ID_SELECTALL = 1500,
        ID_UNDO,
        ID_REDO,
        ID_CUT,
        ID_COPY,
        ID_PASTE,
        ID_CLEAR
    };

    enum EStatusField
    {
        ST_COMMON,
        ST_SMB,
        ST_RUN,
        ST_EDIT,
        ST_LOOP,
        ST_REPEAT,
        ST_FIELDS
    };


	enum EDataRadix
	{
		DR_HEX,
		DR_DEC,
		DR_OCT,
		DR_BIN,
		DR_FLOAT,
		DATA_RADIXES
	};

      CSCBringupFrame(wxDocManager * pManager, wxFrame * pFrame,
                      const wxString & sTitle, const wxPoint & pos,
                      const wxSize & size, long lType, bool bStopOnFail = false);
     ~CSCBringupFrame();

    void OnStatusBar(wxCommandEvent& event);

    void InitToolBar(wxToolBar * toolBar);
    void InitStatusBar(wxStatusBar * pStatBar);

    void Run(bool bNewThread, bool bOneLine, int iRepeats);
    void OnIntrumentCombo(wxCommandEvent & WXUNUSED(event));
    void IntrumentChanged();

    void OnReadDataRadix(wxCommandEvent & WXUNUSED(event));
    void ChannelSelected(wxCommandEvent & event);

    void OnSize(wxSizeEvent & event);

    void OnRunOutput(wxCommandEvent & event);

    void OnDpin96Init(wxCommandEvent & WXUNUSED(event));
    void OnUpdateDpin96Init(wxUpdateUIEvent & event);
    void OnCommandWizard(wxCommandEvent & WXUNUSED(event));
    void OnUpdateCommandWizard(wxUpdateUIEvent & event);
    void OnBroadcast(wxCommandEvent & event);
    void OnAbout(wxCommandEvent & WXUNUSED(event));
    void OnContents(wxCommandEvent & WXUNUSED(event));
    void OnCloseView(wxCommandEvent & WXUNUSED(event));
    void OnUpdateCloseView(wxUpdateUIEvent & event);

    void OnTreeHide(wxCommandEvent & event);
    // void OnUpdateTree(wxUpdateUIEvent& event );
    void ShowNavigator(bool bShow);

    void ShowOutput(bool bShow, int iTab = 0);
    void OnOutputHide(wxCommandEvent & event);
    void OnClearOutput(wxCommandEvent & event);
    void OnUpdateClearOutput(wxUpdateUIEvent & event);

    void OnUpdateInstruments(wxUpdateUIEvent & event);

    void OnRun(wxCommandEvent & WXUNUSED(event));
    void OnRepeat(wxCommandEvent & WXUNUSED(event));
    void OnStep(wxCommandEvent & WXUNUSED(event));
    void OnStop(wxCommandEvent & WXUNUSED(event));
    void OnPGRun(wxCommandEvent & WXUNUSED(event));
    void OnPGStop(wxCommandEvent & WXUNUSED(event));        
    void OnPGStopInfLoop(wxCommandEvent & WXUNUSED(event));
    void OnVenusDiagram(wxCommandEvent & WXUNUSED(event));
    void OnPpmuDiagram(wxCommandEvent & WXUNUSED(event));
    void OnPateDiagAndTestDiagram(wxCommandEvent & WXUNUSED(event));
    void OnPateDriverDiagram(wxCommandEvent & WXUNUSED(event));
    void OnPateComparatorDiagram(wxCommandEvent & WXUNUSED(event));
    void OnDiagramZoomOut(wxCommandEvent & WXUNUSED(event));
    void OnDiagramZoomIn(wxCommandEvent & WXUNUSED(event));
    void OnCentralDiagram(wxCommandEvent & WXUNUSED(event));
    void OnClonePateChannel(wxCommandEvent & WXUNUSED(event));
	 void OnTestPointDlg(wxCommandEvent & WXUNUSED(event));
    void Stop();
	 void OnDps16BlockDiagram(wxCommandEvent & WXUNUSED(event));

   void OnVIS16Main(wxCommandEvent & WXUNUSED(event));
   void OnVIS16Measurement(wxCommandEvent & WXUNUSED(event));
   void OnVIS16Comparator(wxCommandEvent & WXUNUSED(event));
#ifdef VIS16_SELFTEST
   void OnVIS16Selftest(wxCommandEvent & WXUNUSED(event));   
#endif
	void OnRelayLoadBoard(wxCommandEvent & WXUNUSED(event));
	void OnUpdateRelayLoadBoard(wxUpdateUIEvent & event);	

  void OnBPMLogicEventConfig(wxCommandEvent & WXUNUSED(event));
  void OnUpdateBPMLogicEventConfig(wxUpdateUIEvent & event);
  void OnBPMSlotEventRouting(wxCommandEvent & WXUNUSED(event));  
  void OnUpdateBPMSlotEventRouting(wxUpdateUIEvent & event);

    void OnUpdateRun(wxUpdateUIEvent & event);
    void OnUpdateRepeat(wxUpdateUIEvent & event);
    void OnUpdateStep(wxUpdateUIEvent & event);
    void OnUpdateStop(wxUpdateUIEvent & event);
    void OnUpdatePGRun(wxUpdateUIEvent & event);
    void OnUpdatePGStop(wxUpdateUIEvent & event);        
    void OnUpdatePGStopInfLoop(wxUpdateUIEvent & event);

    void OnDataFromHw(wxCommandEvent & WXUNUSED(event));
    void OnUpdateDataFromHw(wxUpdateUIEvent & event);

    void OnDataToHw(wxCommandEvent & WXUNUSED(event));
    void OnUpdateDataToHw(wxUpdateUIEvent & event);

    void OnColAutoSize(wxCommandEvent & WXUNUSED(event));
    void OnUpdateOnColAutoSize(wxUpdateUIEvent & event);

#ifndef BU_WXWIN_2_8
    void OnUramOffsetChanged(wxCommandEvent & event);
#else
    void OnUramOffsetChanged(wxSpinEvent & event);
#endif
    void OnUpdateUramOffset(wxUpdateUIEvent & event);

    void OnDebugSettings(wxCommandEvent & WXUNUSED(event));
    void OnUpdateDebugSettings(wxUpdateUIEvent & event);
    void OnUpdateReadDataRadix(wxUpdateUIEvent & event);

    void OnSavePageReg(wxString strValue);
    void OnRestorePageReg(wxString strValue);
    //void OnColorMode(wxCommandEvent& WXUNUSED(event));

    void ShowBraToolbar(bool bShow = true);


    void ShowInterToolbar(bool bShow = true);


    void SetLineColStatus(long lRow, long lCol);
    CSCChanSelCombo *GetChannelSelCombo();

    //unsigned int LoopCount(){return m_uiLoops;};
    unsigned int RepeatCount()
    {
        return m_uiRepeats;
    };
    void OnUndo(wxCommandEvent & event);
    void OnRedo(wxCommandEvent & event);

    void OnCut(wxCommandEvent & event);
    void OnCopy(wxCommandEvent & event);
    void OnPaste(wxCommandEvent & event);
    void OnClear(wxCommandEvent & event);

    void OnSelectAll(wxCommandEvent & event);
    void OnUpdateSelectAll(wxUpdateUIEvent & event);
    void OnUpdateUndo(wxUpdateUIEvent & event);
    void OnUpdateRedo(wxUpdateUIEvent & event);
    void OnUpdateCut(wxUpdateUIEvent & event);
    void OnUpdateCopy(wxUpdateUIEvent & event);
    void OnUpdatePaste(wxUpdateUIEvent & event);
    void OnUpdateClear(wxUpdateUIEvent & event);
    void OnIncrement(wxCommandEvent & event);
    void OnDecrement(wxCommandEvent & event);
    void OnUpdateIncrement(wxUpdateUIEvent & event);
    void OnUpdateDecrement(wxUpdateUIEvent & event);    

	 void On10MHzClkPwEn(wxCommandEvent & event);
	 void On400MHzClkPwEn(wxCommandEvent & event);
	 void SetToolBarMenuClkPwEnButStates();

// void ChooseFont(wxCommandEvent& WXUNUSED(event) );


    CSCDebugger *GetDebugger()
    {
        return m_pDebugger;
    };
// CSCInstrument* GetSelectedIntrument();
    CSCInstrument *SelectedBoard();
    int SelectedInstInd();
    bool IsCurrInst(CSCBuCommon::EInstrumentType eInstType);

	void ReadDataRadixByActiveView(wxView *pActiveView);

    CSCBuCommon::EDataRadix GetReadDataRadix();

	void SetReadDataRadix(CSCBuCommon::EDataRadix iSel);

    void AppendFloatReadDataRadix();
    void RemoveFloatReadDataRadix();

    // void GetSelectedSection();
    bool BaskwardDpin128()
    {
        return m_bBackwardDPin128;
    }

    void SetDpin96BurstRW(bool bDpin96BurstRW)
    {
        m_bDpin96BurstRW = bDpin96BurstRW;
    }
    bool GetDpin96BurstRW()
    {
        return m_bDpin96BurstRW;
    }

    bool RunFromCursor()
    {
        return m_bRunFromCursor;
    };
    bool StopOnFail()
    {
        return m_bStopOnFail;
    }

    void SetDpin96RawAddrValid(bool bDpin96RawAddrValid)
    {
        m_bDpin96RawAddrValid = bDpin96RawAddrValid;
    }
    bool GetDpin96RawAddrValid()
    {
        return m_bDpin96RawAddrValid;
    }

    bool GetEnableBreakpoints()
    {
        return m_bEnableBreakpoints;
    };

    CSCBringupView *m_pDebugView;
    CSCDebugThread *m_pThread;

    CSCBuTester *GetTester()
    {
        return m_pTester;
    };

    void AppendWizardCmd(int &iValidRepCount);
    void ApplyWizardCmd(int &iValidRepCount);


    // int GetDpin96Section();
    CSCBringupView *IsActiveBringupView();
    CSCInteractView *IsActiveInteractView();
    EDebugState GetDebugState()
    {
        return m_eDebugState;
    };
    wxView *GetActiveView();
    void EnableDebug(bool bEnable)
    {
        m_bEnableDebug = bEnable;
    };
    bool GetEnableDebug()
    {
        return m_bEnableDebug;
    };
    int GetUramOff()
    {
        return m_iUramOff;
    };
    wxString SelBrdModuleSlot();

	CSCInstDpin96* FirstDpin96Inst();

    void OnBiPageDlg(wxCommandEvent & WXUNUSED(event));

    CSCOutputText *GetOutputTxtWnd()
    {
        return m_pTextWindow;
    };


    EOmniStatus m_eOmniStatus;
    int m_iBeforeAll;
    bool m_bInfLoop;
    bool m_bContinueInfLoop;

    int GetPgSelectedOmnis()
    {
        return m_eOmniStatus;
    };                          //  1 - Omni0, 2 - Omni1, 3 - Omni0 + Omni1 

    void FrmPgStop();
    void PgRun();



    CSCSpinCtrl *GetUramOffspCtrl()
    {
        return m_pUramOffSpCtrl;
    };
    void SetUramOffspCtrl(CSCSpinCtrl * pSpinCtrl)
    {
        m_pUramOffSpCtrl = pSpinCtrl;
    };

    void OnReadComboZoom(wxCommandEvent & WXUNUSED(event));
    void OnUpdateReadComboZoom(wxUpdateUIEvent & event);
    double GetScaleValue(int iSelection);
    wxComboBox *GetComboZoom()
    {
        return m_pComboZoom;
    };
    void SetComboZoom(wxComboBox * pCombo)
    {
        m_pComboZoom = pCombo;
    };
    int GetZoomSelection()
    {
        return m_iZoomSelection;
    };                          //SB
    void SetZoomSelection(int i);       //SB
    static SZoomValue m_sZoom[ZOOM_SCALE_COUNT];
    double m_dZoomValue;
    int m_iZoomSelection;
    wxFont m_Font;

    void InitHelp();

    void CreateMainFrameMenuBar();
    void UpdateMenuBar();


#ifdef STATUS_MAILBOX
    void OnStatusMailBoxState(wxCommandEvent & event);
    void OnGenFault(wxCommandEvent & event);

    void OnUpdateSmbState(wxUpdateUIEvent & event);
    void OnUpdateGenFault(wxUpdateUIEvent & event);

    wxTextCtrl *getStatusMailboxTextCtrl();

    void UpdateSMBStatusBar();
#endif //STATUS_MAILBOX

    CSCToolbarManager *GetToolbarManager()
    {
        return m_pTbManager;
    };
    CSCMenubarManager *GetMenubarManager()
    {
        return m_pMenuBarMan;
    };
  private:
    wxStaticBitmap * m_statbmp;
    CSCToolbarManager *m_pTbManager;
    CSCMenubarManager *m_pMenuBarMan;

    EPgState m_ePgState;
    CSCPgTimer *m_pPgTimer;

  private:
    CSCDebugger * m_pDebugger;
    CSCBuTester *m_pTester;

    unsigned int m_uiRepeats;
    bool m_bBackwardDPin128;

    bool m_bDpin96BurstRW;
    bool m_bDpin96BurstRWTmp;

    bool m_bStopOnFail;

    bool m_bDpin96RawAddrValid;
    bool m_bDpin96RawAddrValidTmp;

    CSCOutputText *m_pTextWindow;

    CSCSpinCtrl *m_pUramOffSpCtrl;
    int m_iUramOff;

    EDebugState m_eDebugState;
    eFrameToolBar m_eDebugging;
    bool m_bEnableDebug;

    bool m_bIsBTSfile;

    CSCRightPanel *m_pRightPanel;
    CSCBottomPanel *m_pBottomPanel;

    wxComboBox *m_pCmbInstr;
    int m_iInstSel;
    wxComboBox *m_pCmbReadDataRadix;

    int m_iDpin96Cmd;
    CSCDpin96RegCmd *m_pDpin96RegCmd;

    bool m_bRunFromCursor;
    int m_iChannel;
    wxComboBox *m_pComboZoom;

    bool m_bEnableBreakpoints;

    unsigned int m_uiBurstStartAddr;

  private:
    wxHtmlHelpController * m_pHelp;


    DECLARE_EVENT_TABLE()
};

//---------------------------------------------------------------
//       CSCPgTimer
//---------------------------------------------------------------
//
class CSCPgTimer:public wxTimer
{
  public:
    CSCPgTimer(CSCBringupFrame * pMainFrame):m_pMainFrame(pMainFrame)
    {
    };

  private:
    virtual void Notify();

  private:
    CSCBringupFrame * m_pMainFrame;
};

//---------------------------------------------------------------
//       CSCDocMDIChildFrame
//---------------------------------------------------------------

class CSCDocMDIChildFrame:public wxDocMDIChildFrame
{
  public:
    CSCDocMDIChildFrame(wxDocument * doc, wxView * view,
                        wxMDIParentFrame * frame, wxWindowID id,
                        const wxString & title, const wxPoint & pos =
                        wxDefaultPosition, const wxSize & size =
                        wxDefaultSize, long type =
                        wxDEFAULT_FRAME_STYLE, const wxString & name =
                        wxT("frame"))
  :    wxDocMDIChildFrame(doc, view, frame, id, title, pos, size, type,
                           name) {
    };

#ifdef __WXGTK__
    void SetTitle_Tooltip(wxString title, wxString tooltip = "");
    char *GetTooltip();
#endif

  private:
    DECLARE_CLASS(CSCDocMDIChildFrame)
};

#ifdef __WXGTK24__
//---------------------------------------------------------------
//       CSCArtProvider
//---------------------------------------------------------------

#include <wx/artprov.h>

class CSCArtProvider : public wxArtProvider
{
protected:
    virtual wxBitmap CreateBitmap(const wxArtID& id, 
								  const wxArtClient& client,
                                  const wxSize& size);

};
#endif

#endif // !defined(AFX_BRINGUPFRAME_H__023DA35F_6B71_47CD_A894_365C7DEC9789__INCLUDED_)
