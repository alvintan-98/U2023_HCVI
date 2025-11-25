#pragma once
#include "wx/wx.h"

#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#endif

#ifdef __WXGTK__
// Pizza ! from ./wxWidgets-2.8.0/contrib/src/mmedia
 #include <X11/Xlib.h>
#include <X11/Intrinsic.h>
#include <gtk/gtkwidget.h>
#include <gtk/gtkwindow.h>
#include <gdk/gdk.h>
#include <gdk/gdkx.h>
#include <gdk/gdkprivate.h>
#include <gtk/gtksignal.h>  // collect client messages...
#include <wx/gtk/win_gtk.h>

// X11 data structures to talk with enVision
extern Display *DisplayP; 
extern Window WindowID;

#endif

#include <wx/splitter.h>
#include "SmcGuiIDs.h"
#include "SmcSumViewDetailed.h"

class SmcGuiDataManager;
class SmcTaskSelWnd;
class SmcTasksSessionTreeCtrl;
class ProgramControl;
class wxConfigBase;

#define SMCP_FRAME SMC::ID_SMCP_FRAME

WX_DEFINE_ARRAY_PTR(wxWindow*, SmcArrayOfWindows);


// Define a new frame type: this is going to be our main frame
class SmcMainFrame : public UnisonFrame
{
public:
    // ctor(s)
    SmcMainFrame(const wxString& title, const wxPoint& pos, const wxSize& size, wxConfigBase* pCfg = NULL);
    virtual ~SmcMainFrame();

    static SmcMainFrame* GetInstance() {  return ms_pThis; }

    wxImageList* GetTreeImgList() { return m_pTskTreeImageList; }
    wxImageList* GetTreeImgListWBox() { return m_pTskTreeImageListWBox; }
    wxImageList* GetSessionTreeImgList() { return m_pSessionTskTreeImageList; }
    wxImageList* GetTreeImgListOfSelectedType();
    wxImageList* Get16x16ImgList() { return m_p16x16ImageList; }

    // Z-order-top dialogs' management
    const wxWindow* GetTopDlgCurrParent() const;
    void SetTopDialogsParent(wxWindow* pWnd, wxArrayInt& arrTopDlgIDs);
    int GetTopDialogIDs(wxArrayInt& arrTopDlgIDs) const;
    void SetFocusOnTree();

    const SmcArrayAttrRecordsPtrs* GetGlobalAttrFilter()  const {   return m_pAttrRecords; }
    void LoadInstrAndLbSelection();
    void LoadAssociatedPins(wxConfigBase* pConfig, const wxString& strRoleSection);
    void LoadSetupList(wxString& strFile, bool bResetOldSelection = true);
    void ResetRoleDependedData();

    // Below type corresponds to Preferences::EAutoSaveSummaryFormats values
    void SaveSummaryFile(const wxString& strFile, int fileType) const;
    wxString GetSummaryText() const;

	void DoAutosaveSummary(unsigned int optionalLoopNumber=0) const;

protected:
    void InitImages();
    void CreateGUI(wxConfigBase* pCfg);
    void InitToolBar();
    void InitMenu();
    void InitStatusBar();
    void CloseZOrderChildren();

    void LoadActions();

#ifdef UNUSED_SMC_CODE
    void CreateSimulationData();
#endif // UNUSED_SMC_CODE

    void SavePopupChildrenMask();
    void SaveLayoutCfg();

    void SaveRoleDependentConfig();
    void SaveInstrAndLbSelection();
    void SaveAssociatedPins(wxConfigBase* pConfig, const wxString& strRoleSection);
    wxString GetSetupListFileName();

    void OnClose(wxCloseEvent& event);
    void OnInitialize(wxCommandEvent& event);
    void OnReportBadSlotPins(wxCommandEvent& event);

    void OnShowTaskSelectionWindow(wxCommandEvent& event);
    void UI_ShowTaskSelectionWindow(wxUpdateUIEvent& event);
    void OnShowAddUtilityWindow(wxCommandEvent& event);
    void UI_ShowAddUtilityWindow(wxUpdateUIEvent& event);
    void OnChangeSummaryMode(wxCommandEvent& event);
    void UI_ChangeSummaryMode(wxUpdateUIEvent& event);
#ifdef UNUSED_SMC_CODE
    void OnToggleShowPdbData(wxCommandEvent& event);
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    void UI_ToggleShowPdbData(wxUpdateUIEvent& event);
#endif // UNUSED_SMC_CODE

    void OnRunStart(wxCommandEvent& event);
    void UI_RunStart(wxUpdateUIEvent& event);

	void OnRunStop(wxCommandEvent& event);
    void UI_RunStop(wxUpdateUIEvent& event);
	void OnRunReset(wxCommandEvent& event);
    void UI_RunReset(wxUpdateUIEvent& event);

	void OnRunPause(wxCommandEvent& event);
    void UI_RunPause(wxUpdateUIEvent& event);
	void OnRunResume(wxCommandEvent& event);

    void OnSplitChanged(wxSplitterEvent& event);
    void OnSplitChanging(wxSplitterEvent& event);

    // event handlers (these functions should _not_ be virtual)

	void OnQuit(wxCommandEvent& event);
#ifdef UNUSED_SMC_CODE
    void OnAbout(wxCommandEvent& event);
#endif // UNUSED_SMC_CODE

    void OnEditInstrSpecOptions(wxCommandEvent& event);
    void OnEditPreferences(wxCommandEvent& event);
//    void UI_Preferences(wxUpdateUIEvent& event);
    void OnSetAttributesFilter(wxCommandEvent& event);

	// Restore default state (i.e. all boards and tasks selected, and clear all filters). 
    void OnRestoreDefaults(wxCommandEvent& event);
    void UI_RestoreDefaults(wxUpdateUIEvent& event);

    void OnLoopsChange(wxCommandEvent& event);
    void UI_LoopsChange(wxUpdateUIEvent& event);

    void OnExtToolbarLoops(wxCommandEvent& event);

    void UI_InstrSpecOptions(wxUpdateUIEvent& event);
    void OnAttributesFilterUi(wxUpdateUIEvent& event);

    void OnMenuRole(wxCommandEvent& event);

    void OnPopupDlProp(wxCommandEvent& event);
    void UI_PopupDlProp(wxUpdateUIEvent& event);
    void OnDlgInfo(wxCommandEvent& event);
    void UI_OnDlgInfo(wxUpdateUIEvent& event);
    void OnPopupDlgCharPars(wxCommandEvent& event);
    void UI_PopupDlgCharPars(wxUpdateUIEvent& event);
    void OnPopupDlgPins(wxCommandEvent& event);
    void UI_PopupDlgPins(wxUpdateUIEvent& event);
    void OnPopupDlgLoopSlots(wxCommandEvent& event);
    void UI_PopupDlgLoopSlots(wxUpdateUIEvent& event);

    void UI_TasksSessionTree(wxUpdateUIEvent& event);

    void OnAddSetupList(wxCommandEvent& event);
    void UI_AddSetupList(wxUpdateUIEvent& event);
    void OnLoadSetupList(wxCommandEvent& event);
    void UI_LoadSetupList(wxUpdateUIEvent& event);
    void OnSaveSetupList(wxCommandEvent& event);
    void UI_SaveSetupList(wxUpdateUIEvent& event);

    void OnSaveSummary(wxCommandEvent& event);
    void UI_SaveSummary(wxUpdateUIEvent& event);

	void OnCloseStdfFiles(wxCommandEvent& event);
	void UI_CloseStdfFiles(wxUpdateUIEvent& event);

	void OnResetAllPins(wxCommandEvent& event);
	void UI_ResetAllPins(wxUpdateUIEvent& event);

    void OnCustomActionMenu(wxCommandEvent& event);
    void OnCustomActionMenuUi(wxUpdateUIEvent& event);

    void OnSmcSignal(wxSmcSignalEvent& event);

    void OnDatalogOff(wxCommandEvent& event);
    void OnDatalogAll(wxCommandEvent& event);
    void OnDatalogFailsOnly(wxCommandEvent& event);
    void OnExtToolbarDlog(wxCommandEvent& event);
    void SetDatalogLevel(UDS::DlogLevel dLevel);
    void OnLaunchBreakPoint(wxCommandEvent& event);
    void OnLaunchExaminator(wxCommandEvent& event);
    void OnLaunchGdt(wxCommandEvent& event);
    void OnLaunchXterm(wxCommandEvent& event);
    void OnRestartDiagSession(wxCommandEvent& event);
    void OnDataviewer(wxCommandEvent& event);
    void OnLaunchRFCalfileManager(wxCommandEvent& event);

    void UI_Datalog(wxUpdateUIEvent& event);
	void UI_Loops(wxUpdateUIEvent& event);

	wxString SessionCurrentStatus(unsigned int uiCurrLoop, wxString& strLoadboatd, wxString& strCages, int iCurrLbTask, unsigned int uiLbTasks);

    std::string getArchName();

public:
	int GetClientMessageDebug() const;  ///< 131473 internal client message debug text enable

    //save and load SMC+ settings
    void LoadConfiguration();
    void LoadLayoutConfiguration();
    void LoadRoleDependendConfig();
    void SaveConfiguration();

#define ON_IDLE
#ifdef ON_IDLE
	void OnIdle(wxIdleEvent& );  ///< Handle idle events
#endif

	BaseSymbol* ConvertClientMessageObjPtr(int16 message1, BaseSymbol * client_obj_ptr);
	wxString print_client_message(time_t timestamp, BaseSymbol * client_obj_ptr, int16 message1, int16 message2,
										int16 message3, int16 message4, int16 message5);


	void SmcCmdDone();

	void ExecTaskDone(int iLoop, int iTaskInd, time_t taskStart, UDS::DiagStatus diagStatus, struct timeval& execTime,
					  wxArrayInt arrCages);

	void ExecTask();

	void ResumeToPause();

	void RunStart();

	void LoadTaskCharParams(int iTaskInd);

	void UpdateTaskCharParams(int iTaskInd);

	void SetUserRole();

	void ExecCustomAction(int iCustomAction);

	void SessionStart(wxArrayInt& arrExecTaskInds, wxArrayInt& arrNotInitTaskInds);

	bool IsTesterBusy(){return m_eSmcGuiCmd != SMC_NC;};

    void SetUserSetupList(wxString strUserSL){ m_strUserSetupList = strUserSL; }

	void ExecEventTaskDone();

	void Quit(bool ask = true);

	bool ExitQuestion(bool canVeto);

	void PrintToDataViewer(const char* txt, bool bPrintFirst=true);

	void EventTaskDone();

    bool SetDatalogOutputToFile(const char* szFileName, wxString* pStrErr, bool appendCBChanged = false);
    bool UpdateDatalogOutputFileClient(bool appendCBChanged = false);

    void SetDetailedMode(bool bOn);
    bool IsDetailedModeOn() const {    return m_bIsDetailedMode;   }

    static wxConfigBase* GetConfig();

    void AppendRolesMenu();

    void SetAutoStartStop(bool enable){ m_autoStartStop = enable; }

private:
    DECLARE_CLASS(SmcMainFrame)
    // any class wishing to process wxWidgets events must use this macro
    DECLARE_EVENT_TABLE()

public:
    static const char*          ms_szLayoutName;
private:
	Window        m_xid;  // window to focus client messages to  
	bool          m_init_launch; // similar to the m_xid, however, this does the Unison/Envision initialization

	int  m_frame_debug; ///< 125695 internal debug text enable

    SmcGuiDataManager*          m_pDataManager;
    // GUI controls
    wxSplitterWindow*           m_pSplitter;
    int                         m_posSplitrSash;  // HwConfig/TaskTree sash position

    wxChoice*                   m_ExtToolbarDlog;
    wxChoice*                   m_ExtToolbarLoops;

    SmcTasksSessionTreeCtrl*    m_pTaskTreeCtrl;

    wxStatusBar*                m_pStatusBar;
	wxToolBarToolBase*          m_pBtnPauseResume;
    wxImageList*                m_pTskTreeImageList;
    wxImageList*                m_pTskTreeImageListWBox; // With outlined check boxes
    wxImageList*                m_pSessionTskTreeImageList; // With breakpoint image instead of check mark
    wxImageList*                m_p16x16ImageList;
    static SmcMainFrame*        ms_pThis;

    SmcTaskSelWnd*              m_pTaskSelectWnd;
    SmcSVDetailedWnd*           m_pDetailedWnd;
    bool                        m_bIsDetailedMode;

    SmcArrayAttrRecordsPtrs*    m_pAttrRecords;

    wxMenu*                     m_mnuActions;
    wxMenu*                     m_mnuRun;

	int							m_posPause;
	wxMenuItem* 				m_mitPause;
	wxMenuItem* 				m_mitResume;

	ESmcGuiCmd m_eSmcGuiCmd;

    int m_tmpTaskNdx;  // Temporarilly var to contain task index (in glob.list) of the task related to SMC_LAOD_TASK_CHAR_PARAMS

	//test program last state
	int m_tpState;

	// The number of selected tasks in the session
	unsigned int m_uiSessionTasks;

	wxArrayInt m_arrExecTaskInds;

    wxString    m_strLastSetupListPath;
    wxString    m_strLastSetupListFile;
    wxString    m_strLastSummaryPath;
    wxString    m_strLastSummaryFile;
	ProgramControl*  m_pProgramControl;
    wxString    m_strUserSetupList;
    wxString    m_strDatalogOutpFile;

	int m_eTaskSeqState;

    enum teMaskChildWnds
    {
        enNone                = 0,
        enDetailedViewPane    = 0x0001,
        enTaskSelectionWnd    = 0x0002,
        enUtilitySelectionWnd = 0x0004,
        enPropetyDialog       = 0x0008
    };

    unsigned int m_maskChildWindows;
    bool m_InstrSpecOptionsAvailable;

    static wxConfigBase* m_pCfg;
    std::string m_rfCalManagerLocation;

	// Default user setup list XML file
    static const char* m_chDefUserSetupList;

	// buffer for collecting the text to be printed in DataViewer 
	wxString m_strPrnDtViewBuf;

    // Indicates whether SMC+ is exiting for restart_tester, or exiting
    // completely.
    bool m_restart_tester;

    UDS::DlogLevel m_dlogLevel;
    bool m_autoStartStop;
};


