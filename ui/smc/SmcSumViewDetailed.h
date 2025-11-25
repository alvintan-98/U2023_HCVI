#pragma once

#include <wx/splitter.h>
#include <wx/confbase.h>
#include "Grid.h"
#include "wx/defs.h"
#include <wx/grid.h>
#include <wx/notebook.h>
#include <wx/pen.h>
#include <wx/listctrl.h> // for wxListEvent
#include <wx/control.h>
#include <chrono>

#include "SmcGuiSignalMan.h"

class wxListCtrl;
class SmcTaskDef;
class CSCGrid;

class SmcSVDetailedWndBase : public wxPanel
{
public:
    SmcSVDetailedWndBase(wxWindow* parent, bool bIsPopup, wxWindowID id = -1, const wxSize& size = wxDefaultSize);
    virtual ~SmcSVDetailedWndBase();

    virtual void Update(const SmcTaskDef* pTaskDef = NULL) = 0;

    void SetWndToCheckShowState(const wxWindow* pWndToCheckShowState)  {  m_pWndToCheckShowState = pWndToCheckShowState; }
    bool IsReallyShown() {  if(m_pWndToCheckShowState)  return m_pWndToCheckShowState->IsShown(); return IsShown(); }

protected:
//    virtual void CreateGUI();
    void OnSize(wxSizeEvent& event);

    DECLARE_EVENT_TABLE()

protected:
    const SmcTaskDef*     m_pCurrTask;
    const wxWindow*       m_pWndToCheckShowState;
    bool                  m_bPopup;
};


class SmcSVDetailProperties : public SmcSVDetailedWndBase
{
public:
    SmcSVDetailProperties(wxWindow* parent, bool bIsPopup, wxWindowID id = -1, 
                          const wxSize& size = wxDefaultSize);
    virtual ~SmcSVDetailProperties();

    void CreateGUI();

    void Update(const SmcTaskDef* pTaskDef = NULL);

protected:
    void OnSize(wxSizeEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);

//    DECLARE_CLASS(SmcSVDetailProperties)
    DECLARE_EVENT_TABLE()

protected:

    // ATTENTION! When changing must also adjust in SmcSVDetailProperties::CreateGUI()
    enum teRows
    {
        rowType,
        rowHwType,
        rowAssocHwType,
        rowLoadboards,
        rowSelectedSlots,
        rowAttributes,
        rowLastStatus,
        rowExtName,
        rowIntName,
        rowIsGroup,
        rowIndex,
        rowOrder,
        rowClassName,
        rowLibrary,
        rowStdfName,
        rowCalInterval,
        rowDcvTestLib,
        rowDcvTestClass,
        rowTotal
    };


    wxGrid*  m_pGrid;
    wxListCtrl*     m_pList;
};


class SmcGridCellNumberEditor : public wxGridCellNumberEditor
{
public:
    SmcGridCellNumberEditor(int min = -1, int max = -1) :
        wxGridCellNumberEditor(min, max){}

    //If during characterization parameter editing start button is clicked
    //EndEdit function will reset the update of characterization parameter
    // and return false
    virtual bool EndEdit(int row, int col, wxGrid* grid);
};


class SmcGridCellTextEditor : public wxGridCellTextEditor
{
public:
    SmcGridCellTextEditor() :
        wxGridCellTextEditor(){}

    //If during characterization parameter editing start button is clicked
    //EndEdit function will reset the update of characterization parameter
    // and return false
    virtual bool EndEdit(int row, int col, wxGrid* grid);
};

class SmcGridCellFloatEditor : public wxGridCellFloatEditor
{
public:
    SmcGridCellFloatEditor(int width = -1, int precision = -1) :
        wxGridCellFloatEditor(width, precision){}

    //If during characterization parameter editing start button is clicked
    //EndEdit function will reset the update of characterization parameter
    // and return false
    virtual bool EndEdit(int row, int col, wxGrid* grid);
};

class SmcGridCellChoiceEditor : public wxGridCellChoiceEditor
{
public:
    SmcGridCellChoiceEditor(size_t count = 0, const wxString choices[] = NULL, bool AllowOthers = false) :
        wxGridCellChoiceEditor(count, choices, AllowOthers){}

    SmcGridCellChoiceEditor(const wxArrayString& choices, bool AllowOthers = false) :
        wxGridCellChoiceEditor(choices, AllowOthers){}

    //If during characterization parameter editing start button is clicked
    //EndEdit function will reset the update of characterization parameter
    // and return false
    virtual bool EndEdit(int row, int col, wxGrid* grid);
};

class SmcCharParamGrid : public wxGrid
{
public:
    SmcCharParamGrid(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition,
                         const wxSize& size = wxDefaultSize, signed int style = wxLC_ICON);
    void LoadTaskCharParameters(int iTaskNdx);
    void ClearCharacParams();
    int  GetCurrentTaskIndex() {  return m_iTaskNdx;  }
#ifdef UNUSED_SMC_CODE
    void ResetEditState();
#endif // UNUSED_SMC_CODE
protected:
    void OnGridEditorShown( wxGridEvent& event );
    void OnGridCellChanged( wxGridEvent& event );
    void OnGridCellLeftClick( wxGridEvent& event );

    void SaveResults(int iRow);

    int m_iTaskNdx;
    std::chrono::high_resolution_clock::time_point m_commandStart;
    wxArrayInt m_arrDataTypes;
    DECLARE_EVENT_TABLE()
};


class SmcSVDetailCharParams : public SmcSVDetailedWndBase
{
public:
    SmcSVDetailCharParams(wxWindow* parent, bool bIsPopup, wxWindowID id = -1, const wxSize& size = wxDefaultSize);
    virtual ~SmcSVDetailCharParams();

    void LoadCharParameters(int iTaskNdx){ m_pgrdChrParams->LoadTaskCharParameters(iTaskNdx); }
    void ClearCharParameters(){ m_pgrdChrParams->ClearCharacParams(); }
#ifdef UNUSED_SMC_CODE
    void TaskCharParamsReady(int ndxTask);
#endif // UNUSED_SMC_CODE

    void Update(const SmcTaskDef* pTaskDef = NULL);

protected:
    void CreateGUI();
    static void WiseRequestCharParamInitialization(const SmcTaskDef* pTask);
    static bool RemoveTaskFromPendingInitialization(const SmcTaskDef* pTask); // returns true if found and removed
    static int  GetPendingInitTaskIndex(const SmcTaskDef* pTask);

    void OnSize(wxSizeEvent& event);
    void OnCharParamGridUi(wxUpdateUIEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);

//    DECLARE_CLASS(SmcSVDetailCharParams)
    DECLARE_EVENT_TABLE()

protected:
    SmcCharParamGrid*               m_pgrdChrParams;
    int                             m_ndxTask;

    static SmcArrayConstTaskDefs    ms_arrTasksPendingInit;
};


class SmcSVDetailPinResults : public SmcSVDetailedWndBase
{
public:
    SmcSVDetailPinResults(wxWindow* parent, bool bIsPopup, wxWindowID id = -1, const wxSize& size = wxDefaultSize, bool bShowPdbPins = true);
    virtual ~SmcSVDetailPinResults();

    void Update(const SmcTaskDef* pTaskDef = NULL);

protected:
    void CreateGUI();
    void UpdateSlot(const SmcTaskDef* pTask, const int ndx, SmcInventoryEntry* pSLot, int loop);

    void UpdatePdb(const SmcTaskDef* pTaskDef = NULL);
    void UpdatePdbSlot(const SmcTaskDef* pTask, const int ndx, SmcInventoryEntry* pSLot);

    void OnSize(wxSizeEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);

//    DECLARE_CLASS(SmcSVDetailPinResults)
    DECLARE_EVENT_TABLE()

protected:
    wxStaticBox* m_sbTitle;
    CSCGrid*      m_pGrid;//wxGrid*      m_pGrid;
    CSCGridVerticalHeader* m_pVertHeader;//AA.
    int          m_ndxRealLoop;
    bool         m_bShowPdbPins;
};


class SmcSVDetailLoopSlotResults : public wxPanel
{
public:
    SmcSVDetailLoopSlotResults(wxWindow* parent, wxWindowID id = -1, const wxSize& size = wxDefaultSize, wxConfigBase* pCfg = NULL);
    virtual ~SmcSVDetailLoopSlotResults();

    void UpdateAbortColumnSettings(bool bUpdateInGrid);  // see from preferences if we are going to have it or not

    void Update(const SmcTaskDef* pTaskDef = NULL);

    void SaveLayout(wxConfigBase* pCfg) const;

protected:
    void CreateGUI(wxConfigBase* pCfg);
    void UpdateRow(const SmcTaskDef* pTaskDef, const int row, size_t Loop, const SmcArraySlotEntries& arrpSlots);
    void SelectLoop(int row);
    void AdjustColumnsSize();
    int  CalculateSlotColSize(int nSlots);

    void OnSmcSignal(wxSmcSignalEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnLabelLeftClick(wxGridEvent& event);
    void OnCellLeftClick(wxGridEvent& event);

//    DECLARE_CLASS(SmcSVDetailLoopSlotResults)
    DECLARE_EVENT_TABLE()

public:
    static const char*  ms_szLayoutName;
protected:
    const SmcTaskDef*   m_pCurrTask;
    wxStaticBox*        m_sbTitle;
    wxGrid*             m_grdLoops;
    wxColor             m_clrNormal;
    int                 m_ndxAbortedColumn;
    int                 m_ndxFailedColumn;
    int                 m_ndxDurationColumn;
    int                 m_ndxSlotStartColumn;
};


class SmcSVDetailDescription : public SmcSVDetailedWndBase
{
public:
    SmcSVDetailDescription(wxWindow* parent, bool bIsPopup, wxWindowID id = -1, const wxSize& size = wxDefaultSize);
    virtual ~SmcSVDetailDescription();

    void Update(const SmcTaskDef* pTaskDef = NULL);
protected:
    void CreateGUI();
//    void OnSize(wxSizeEvent& event);

    DECLARE_EVENT_TABLE()

protected:
    wxTextCtrl*     m_pTextArea;
};


class SmcTaskPropertyWnd : public wxWindow
{
public:
    SmcTaskPropertyWnd(wxWindow* parent, wxWindowID id = -1, const wxSize& size = wxDefaultSize,
                       bool bIsPopup = true, wxConfigBase* pCfg = NULL); //size_t ndxActiveTab = 0);
    virtual ~SmcTaskPropertyWnd();

    bool Update(const SmcTaskDef* pTask);
    size_t GetActiveTab() const {   return m_pNotebook->GetSelection();  }

    void ResetSignals() const;

    void SaveLayout(wxConfigBase* pCfg) const;

    static int GetPageNdxFromName(const char* szName);
    static const char* GetPageNameFromNdx(const unsigned int ndx);

protected:
    void CreateGUI(bool bTabsAtBottom, wxConfigBase* pCfg);

    void OnSize(wxSizeEvent& event);
    void OnNotebookPageChanged(wxNotebookEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);

    DECLARE_EVENT_TABLE()

public:
    static const char*              ms_szLayoutName;
protected:
    static const char*              ms_szPageNames[];

    bool                            m_bIsPopup;
    wxNotebook*                     m_pNotebook;

    SmcSVDetailProperties*          m_pPropertyListWnd;
    SmcSVDetailDescription*         m_pDescriptionWnd; 
    SmcSVDetailCharParams*          m_pChrParamsWnd;
    SmcSVDetailPinResults*          m_pPinResultsWnd;

    const SmcTaskDef*               m_pCurrentTask;  // Currently shown task
};


class SmcSVDetailedWnd : public wxWindow
{
public:
    SmcSVDetailedWnd(wxWindow* parent, wxWindowID id = -1, const wxSize& size = wxDefaultSize, wxConfigBase* pCfg = NULL);
    virtual ~SmcSVDetailedWnd();

    void Initialize();
    void Update(const SmcTaskDef* pTaskDef = NULL);
    void EnsureSplit();

    void SaveLayout(wxConfigBase* pCfg) const;

public:
    static const char*              ms_szLayoutName;
protected:
    void CreateGUI(wxConfigBase* pCfg);

    void OnSize(wxSizeEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);

    wxButton*                       m_btnTitle;
    SmcTaskPropertyWnd*             m_pStatusWnd;
    SmcSVDetailLoopSlotResults*     m_pLoopGridWnd;
    wxSplitterWindow*               m_pHSplitter;

//    DECLARE_CLASS(SmcSVDetailedWnd)
    DECLARE_EVENT_TABLE()
};


#include <wx/dialog.h>

// Consider deriving it from SmcSpecialDialog
class SmcTaskPropertyDialog    :   public wxDialog
{
public:
    SmcTaskPropertyDialog(const char* szTitle, wxWindow* pParent = NULL, wxWindowID id = -1,
                          bool bTempMagic = false, wxConfigBase* pCfg = NULL);

    virtual ~SmcTaskPropertyDialog();

    static SmcTaskPropertyDialog* GetInstance()  {  return  ms_ptrThis;  }
    static SmcTaskPropertyDialog* Create(wxWindow* pParent = NULL, bool bTempMagic = false);

    void CloseAndDestroy();

    virtual void Update(const SmcTaskDef* pTask);
    virtual void SaveLayout();

    void UpdateTitle(const SmcTaskDef* pTask);
protected:
    virtual void CreateGUI(wxConfigBase* pCfg);

    void OnInitDialog(wxInitDialogEvent& event);
    void OnClose(wxCloseEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);

    DECLARE_EVENT_TABLE()

public:
    static const char*              ms_szLayoutName;
protected:
    static SmcTaskPropertyDialog*   ms_ptrThis;
    const SmcTaskDef*               m_pCurrTask;
    SmcTaskPropertyWnd*             m_pTaskPropertyWnd;
    wxString                        m_strTitle;

    // Layout
    static wxPoint                  ms_Position;
    static wxSize                   ms_Size;
    static size_t                   ms_ndxActivePage;
};

/*
class SmcPopupTaskProperty    :   public SmcTaskPropertyDialog
{
public:
    SmcPopupTaskProperty(const char* szTitle, wxWindow* pParent = NULL, wxWindowID id = -1,
                         const wxPoint& pos = wxDefaultPosition,
                         const wxSize& size = wxDefaultSize);

    virtual ~SmcPopupTaskProperty();

    static SmcPopupTaskProperty* GetInstance()  {  return ms_pThis; }

    void Update(SmcTaskDef* pTask);
protected:
    void CreateGUI();

//    void OnInitDialog(wxInitDialogEvent& event);
//    void OnClose(wxCloseEvent& event);

    DECLARE_EVENT_TABLE()

protected:
    static SmcPopupTaskProperty*    ms_pThis;
    SmcSVDetailProperties*          m_pTaskPropertyWnd;
};


class SmcPopupCharParams    :   public SmcTaskPropertyDialog
{
public:
    SmcPopupCharParams(const char* szTitle, wxWindow* pParent = NULL, wxWindowID id = -1,
                       const wxPoint& pos = wxDefaultPosition,
                       const wxSize& size = wxDefaultSize);

    virtual ~SmcPopupCharParams();

    static SmcPopupCharParams* GetInstance()  {  return ms_pThis; }

    void Update(SmcTaskDef* pTask);
protected:
    void CreateGUI();

//    void OnInitDialog(wxInitDialogEvent& event);
//    void OnClose(wxCloseEvent& event);

    DECLARE_EVENT_TABLE()

protected:
    static SmcPopupCharParams*      ms_pThis;
    SmcSVDetailCharParams*          m_pCharParamWnd;
};


class SmcPopupPinResults    :   public SmcTaskPropertyDialog
{
public:
    SmcPopupPinResults(const char* szTitle, wxWindow* pParent = NULL, wxWindowID id = -1,
                       const wxPoint& pos = wxDefaultPosition,
                       const wxSize& size = wxDefaultSize);

    virtual ~SmcPopupPinResults();

    static SmcPopupPinResults* GetInstance()  {  return ms_pThis; }

    void Update(SmcTaskDef* pTask);
protected:
    void CreateGUI();

//    void OnInitDialog(wxInitDialogEvent& event);
//    void OnClose(wxCloseEvent& event);

    DECLARE_EVENT_TABLE()

protected:
    static SmcPopupPinResults*      ms_pThis;
    SmcSVDetailPinResults*          m_pPinResultsWnd;
};

*/
class SmcPopupLoopSlotResults    :   public SmcTaskPropertyDialog
{
public:
#ifdef UNUSED_SMC_CODE
    SmcPopupLoopSlotResults(const char* szTitle, wxWindow* pParent = NULL, wxWindowID id = -1,
                         const wxPoint& pos = wxDefaultPosition,
                         const wxSize& size = wxDefaultSize);
#endif // UNUSED_SMC_CODE

    virtual ~SmcPopupLoopSlotResults();

    static SmcPopupLoopSlotResults* GetInstance()  {  return ms_pThis; }


    void Update(const SmcTaskDef* pTask);
protected:
#ifdef UNUSED_SMC_CODE
    void CreateGUI();
#endif // UNUSED_SMC_CODE

//    void OnInitDialog(wxInitDialogEvent& event);
//    void OnClose(wxCloseEvent& event);

    DECLARE_EVENT_TABLE()

protected:
    static SmcPopupLoopSlotResults*     ms_pThis;
    SmcSVDetailLoopSlotResults*         m_pLoopSlotResultsWnd;
};


class SmcDlgFindByName    :   public wxDialog
{
public:
    SmcDlgFindByName(wxWindow* pParent = NULL, int source = 0);
    virtual ~SmcDlgFindByName();

    static const char* GetCurrentWildcard() {  return ms_strQuery.c_str();  }

protected:
    void CreateGUI();
    bool Save(bool bOnlyPosition);
    bool DoFind();

//    void OnInitDialog(wxInitDialogEvent& event);
    void OnClose(wxCloseEvent& event);
    void OnBtnFindFirst(wxCommandEvent& event);
    void OnBtnMakeBold(wxCommandEvent& event);
    void OnBtnSelectInTree(wxCommandEvent& event);
    void UI_EnableWhenNotEmpty(wxUpdateUIEvent& event);

    DECLARE_EVENT_TABLE()

public:
    enum teUserChoice
    {
        FindFirst = 0x000100,
        MakeBold,
        SelectInTree
    };

protected:
    static wxString                 ms_strQuery;
    static bool                     ms_bUseIntNames;
    static bool                     ms_bMatchCase;
    static bool                     ms_bIncludeGrpNames;
    // Layout
    static wxPoint                  ms_Position;

    int                             m_findSourceType;

    wxTextCtrl*                     m_pEditNameCtrl;
    wxCheckBox*                     m_pChkUseIntNames;
    wxCheckBox*                     m_pChkMatchCase;
    wxCheckBox*                     m_pChkIncludeGrpNames;
    wxButton*                       m_pBtnFindFirst;
    wxButton*                       m_pBtnMakeBold;
    wxButton*                       m_pBtnSelectInTree;
};



