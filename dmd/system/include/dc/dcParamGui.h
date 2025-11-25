#ifndef __SMC_PARAMETER_GUI_CONTROLS_AND_DLG__H__
#define __SMC_PARAMETER_GUI_CONTROLS_AND_DLG__H__


class wxTreeCtrl;
class wxTreeEvent;
class CParamsDlg;
class CParameterNode;
class wxTreeItemId;
class wxStaticText;
class wxStaticBox;


class CParGUI : public wxPanel
{
protected:
    CParamsDlg*       m_pParent;
public:
    CParGUI(CParamsDlg* parent, wxWindowID id = -1, 
                       const wxPoint& pos = wxDefaultPosition);
    virtual ~CParGUI() {}

    // Checks if the 'str' matches originalType (which should be (CParameter::teValType) in fact
    // Return value means:
    //    0 - no or legal type mismatch;
    //   -1 - there is a mismatch and the value should be retyped;
    // positive - 'originalType' should be changed to (teValType) return value;
    int  CheckEnteredValueType(wxString& str, int originalType, const char* szValname);
//    static  bool CheckForBeingNonEmpty(wxString& str, const char* szValName, wxString* pStrErr);

    virtual void EnableCtrls(bool bEnable) = 0;


    virtual bool SetParameter(CParameterNode* pParNode) = 0;
    virtual int  GetParameter(CParameterNode* pParNode, wxWindow** pCtrlPtr, wxString* pStrErr) = 0;

protected:
//    virtual void CreateGUI(const wxSize&) {  wxASSERT(false);    }

    DECLARE_EVENT_TABLE()
};

class speSimpleParGUI : public CParGUI
{
    wxTextCtrl*     m_edtVal;
    wxStaticText*   m_txtUnits;
public:
    speSimpleParGUI(CParamsDlg* parent, wxWindowID id = -1, 
                       const wxPoint& pos = wxDefaultPosition);
//                       const wxSize& size = wxDefaultSize);
    virtual ~speSimpleParGUI() {}

    virtual bool SetParameter(CParameterNode* pParNode);
    virtual int  GetParameter(CParameterNode* pParNode, wxWindow** pCtrlPtr, wxString* pStrErr);
    virtual void EnableCtrls(bool bEnable);

protected:
    void CreateGUI(const wxSize& size);

    DECLARE_EVENT_TABLE()
};

class speLimitedParGUI : public CParGUI
{
public:
    speLimitedParGUI(CParamsDlg* parent, wxWindowID id = -1, 
                       const wxPoint& pos = wxDefaultPosition);
//                       const wxSize& size = wxDefaultSize);
    virtual ~speLimitedParGUI() {}

    virtual bool SetParameter(CParameterNode* pParNode);
    virtual int  GetParameter(CParameterNode* pParNode, wxWindow** pCtrlPtr, wxString* pStrErr);

    virtual void EnableCtrls(bool bEnable);

    int GetParameterIntValue(){return m_pValSlider->GetValue();}
    double GetParameterDoubleValue(){return m_dbParamValue;}

    void CreateGUI(const wxSize& size);
protected:
    CParameterNode* m_pParNode;
    wxTextCtrl*     m_edtVal;
    wxSlider*       m_pValSlider;
    wxStaticText*   m_statTxtMin;
    wxStaticText*   m_statTxtMax;
    wxStaticText*   m_statTxtUnits;

    double          m_dPrecisionFactor;

    double          m_dbMin;
    double          m_dbMax;
    double          m_dbParamValue;

    int             m_iSliderPos;

    bool            m_bIsSliderModified;

    void OnSliderChanged(wxScrollEvent& event);
    void OnValueEntered(wxCommandEvent& event);

    wxString GetStringFromDouble(double dValue);
    bool IsDouble(wxString& str, double& dNewValue);
    int GetPrecisionMultiplier(int iMultiplier);
    int GetTextLenth(wxString& strNm);
//    bool IsValueInRange(int iVal);
    bool IsValueInRange(double dbVal);

    DECLARE_EVENT_TABLE()
};

class speIteratorParGUI : public CParGUI
{
    wxTextCtrl*         m_edtMin;
    wxTextCtrl*         m_edtMax;
    wxTextCtrl*         m_edtStep;
    wxStaticText*       m_txtUnitsMin;
    wxStaticText*       m_txtUnitsMax;
    wxStaticText*       m_txtUnitsStep;
public:
    speIteratorParGUI(CParamsDlg* parent, wxWindowID id = -1, 
                       const wxPoint& pos = wxDefaultPosition);
//                       const wxSize& size = wxDefaultSize);
    virtual ~speIteratorParGUI() {}

    virtual bool SetParameter(CParameterNode* pParNode);
    virtual int  GetParameter(CParameterNode* pParNode, wxWindow** pCtrlPtr, wxString* pStrErr);
    
    virtual void EnableCtrls(bool bEnable);

protected:
    void CreateGUI(const wxSize& size);

    DECLARE_EVENT_TABLE()
};


class CParamsDlg    : public wxDialog
{
    CParameterNode*     m_pOriginalParamRoot;
public:
    static wxSize       m_sizeParGuiCtrl;

    wxTreeCtrl*         m_treeParams;

    CParGUI*            m_pCurrParEditGUI;

    wxStaticText*       m_pJustParGuiCtrlPlaceHolder;
    wxStaticText*       m_pTxtParDescription;

    wxStaticBox*        m_pStbParEdit;
    wxStaticBox*        m_pStbParDescription;

    speSimpleParGUI*    m_pSimpleEdit;
    speLimitedParGUI*   m_pLimitedEdit;
    speIteratorParGUI*  m_pIteratorEdit;

    CParameterNode*     m_pParamRootNode;
    CParameterNode*     m_pSelectedParNode;

    CParamsDlg(wxWindow* parent, wxWindowID id, CParameterNode* pParRootNode, 
        const wxString& title = wxT("View/Edit Parameters"), 
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);
    virtual ~CParamsDlg();

    void ClearParamRootNode();
    void SetParamEditCtrl(CParameterNode* pParRootNode);
    void Init();    // CParameterNode* pParRootNode);
    void SetParameter(CParameterNode* pParamNode);
    bool ValidateChange(bool bShowDlgOnError);
    bool SaveChanges();

    void FillParametersTree();
    void SetTreeItems(CParameterNode* pItemSon, wxTreeItemId& itemID);

    // wxWidgets' event handlers
    void OnClose(wxCloseEvent& event);
    void OnBtnOK(wxCommandEvent& event);
    void OnBtnSave(wxCommandEvent& event);
    void OnBtnCancel(wxCommandEvent& event);
    void OnInit(wxCommandEvent& event);
    void ReturnFocus(wxCommandEvent& event);

    void OnParamSelectionChanging(wxTreeEvent& event);
    void OnParamSelectionChanged(wxTreeEvent& event);

protected:
    void CreateGUI();

    DECLARE_CLASS(speOptionsDlg)

    DECLARE_EVENT_TABLE()
};


#endif
