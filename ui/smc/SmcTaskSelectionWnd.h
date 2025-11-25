#pragma once

#include <wx/splitter.h>
#include <wx/tglbtn.h>
#include "chkTreeListCtrl.h"
#include "SmcGuiSignalMan.h"


class SmcSpecialDialog  :  public wxDialog
{
public:
    SmcSpecialDialog(wxWindow* parent, wxWindowID id, 
                     const wxString& title, const wxPoint& pos = wxDefaultPosition, 
                     const wxSize& size = wxDefaultSize, signed int style = wxDEFAULT_DIALOG_STYLE);
    virtual ~SmcSpecialDialog();

    void MakeOn();
    void MakeOff();

    bool IsOn() const;

    virtual void Initialize(bool bOn) = 0;
//    virtual void OnAfterShow() {}
    virtual void CloseAndDestroy() {  SaveLayout(); MakeOff(); Destroy(); }
    virtual void SaveLayout() const = 0;

protected:
//    void OnSize(wxSizeEvent& event);
//    void OnMove(wxMoveEvent& event);
    void OnClose(wxCloseEvent& event);

    DECLARE_CLASS(SmcTaskSelWnd)

    DECLARE_EVENT_TABLE()

protected:
    wxSize          m_Size;
    wxPoint         m_Position;
};


class SmcTaskWndHeaderPanel  : public wxPanel
{
public:
    SmcTaskWndHeaderPanel(wxWindow* parent, wxWindowID id);
    virtual ~SmcTaskWndHeaderPanel() {}

    // If SmcTaskDef::NotSet is passed, then all check boxes have to be updated
    void UpdateStatus(SmcTaskDef::teTaskType whichCheckBox = SmcTaskDef::NotSet);

    // Enable / Disable conttrols
    void UpdateUI();

protected:
    void CreateGUI();

    void OnCbCalChanged(wxCommandEvent& event);
    void OnCbVrfChanged(wxCommandEvent& event);
    void OnCbChkChanged(wxCommandEvent& event);
    void OnBtnTools(wxCommandEvent& event);
    void UI_Tools(wxUpdateUIEvent& event);
    void OnBtnExecute(wxCommandEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);



    DECLARE_CLASS(SmcTaskWndHeaderPanel)

    DECLARE_EVENT_TABLE()

protected:
    wxCheckBox*     m_pcbCalibration;
    wxCheckBox*     m_pcbVerification;
    wxCheckBox*     m_pcbCheker;
    wxButton*       m_pBtnExecute;
    wxButton*       m_pBtnTools;

    // If clicked on mixed (wxCHK_UNDETERMINED) state SMC+ policy is to make selected
    // wxCheckBox behavior is the opposite - makes unselect.
    // These variables are to change this and bring in consistence with SMC+ policy.
    bool            m_bCalFromUndetermined;
    bool            m_bVrfFromUndetermined;
    bool            m_bChkFromUndetermined;
};


class SmcTaskSelWnd    : public SmcSpecialDialog
{
public:
    SmcTaskSelWnd(wxWindow* parent, wxWindowID id, wxConfigBase* pCfg = NULL);
    virtual ~SmcTaskSelWnd();

    static SmcTaskSelWnd* GetInstance() {  return ms_pThis; }

    static void SetNewParent(wxWindow* pNewParent);

    SmcHwCfgTreeCtrl*       GetHwCfgTreeCtrl() const {  return m_pTlstInventory;  }
    SmcTasksChoiceTreeCtrl* GetTasksChoiceTreeCtrl() const {  return m_pTlstTasks;  }
    SmcTaskWndHeaderPanel*  GetHeaderPanel() const {  return m_pHeaderPanel;  }

//    // Takes care about leaving other windows in correct Z-Order before closing
//    void CloseCorrectly();

    virtual void Initialize(bool bOn);
    virtual void RestoreScrollPositions();
    virtual void CloseAndDestroy();
    virtual void SaveLayout() const;

    static void ResetScrollPositions();

protected:
    void CreateGUI(wxConfigBase* pCfg);

    #if 0
    void CreateSimulationData();
    #endif

//    void OnInitDialog(wxInitDialogEvent& event);
//    void OnPostInitialize(wxCommandEvent& event);
    void OnIdle(wxIdleEvent& event);
    void OnClose(wxCloseEvent& event);
    void OnBtnCloseTSW(wxCommandEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);
    void OnLoadboardSplitChanging(wxSplitterEvent& event);
    void OnLoadboardSplitChanged(wxSplitterEvent& event);

public:
    static const char*          ms_szLayoutName;
protected:
    static SmcTaskSelWnd*       ms_pThis;
    // Layout data
    static wxPoint              ms_Position;
    static wxSize               ms_Size;

    wxSplitterWindow*           m_pSplitter;
    wxSplitterWindow*           m_pSplitter2;
    SmcHwCfgTreeCtrl*           m_pTlstInventory;
    SmcLoadbrdTreeCtrl*         m_pTlstLoadboards;
    SmcTasksChoiceTreeCtrl*     m_pTlstTasks;
    SmcTaskWndHeaderPanel*      m_pHeaderPanel;

    static SmcEtlcSavedState    ms_taskTreeStates[];
    static SmcEtlcSavedState    ms_loadboardsTreeStates[];
    static SmcEtlcSavedState    ms_hwCfgTreeStates[];
    static wxPoint              ms_tasksScrollPos;
    static wxPoint              ms_lbrdsScrollPos;
    static wxPoint              ms_hwCfgScrollPos;

    static int                  ms_posLoadbrdSplitrSash;

//  bool                        m_bIsDeviceBasedHierarchy;

    DECLARE_CLASS(SmcTaskSelWnd)

    DECLARE_EVENT_TABLE()
};


extern bool g_bUseZOrder;


