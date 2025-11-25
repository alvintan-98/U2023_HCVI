//
//    speOptionsDlg.h
//

#ifndef _SPEOPTIONSDLG_H
#define _SPEOPTIONSDLG_H


// speOptionsDlg
// A dialog to edit Diag. Controller options;
class CDataManager;
class CTaskFlowManager;
class wxNotebook;
class wxTreeCtrl;
class wxTreeEvent;

class speOptionsDlg : public wxDialog
{
public:
    speOptionsDlg(wxWindow* parent, wxWindowID id, CTaskFlowManager* pFlowManager, 
        const wxString& title = wxT("System Maintenance Controller Options"), 
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);
    virtual ~speOptionsDlg();

    // wxWidgets' event handlers
    void OnClose(wxCloseEvent& event);
    void OnResetToDefButton(wxCommandEvent& event);
    void OnOKButton(wxCommandEvent& event);
    void OnCancelButton(wxCommandEvent& event);
    void OnBrowseTaskHierFile(wxCommandEvent& event);
    void OnBrowseParamSpecFile(wxCommandEvent& event);
    void OnBrowseTaskLibDir(wxCommandEvent& event);
    void OnBrowseLogToFile(wxCommandEvent& event);
    void OnBrowseLogFileName(wxCommandEvent& event);
    //void OnChangeTaskHierFile(wxCommandEvent& event);
    //void OnChangeParamSpecFile(wxCommandEvent& event);
    //void OnChangeTaskLibDir(wxCommandEvent& event);
    //void OnChangeLogToFileDir(wxCommandEvent& event);
    void OnSetEnableLogToFile(wxCommandEvent& event);
    void OnSetStdFilenaming(wxCommandEvent& event);
    void OnSetPassedFilter(wxCommandEvent& event);
    void OnSetFailedFilter(wxCommandEvent& event);
    void OnSetVerbose(wxCommandEvent& event);
    void OnSetExpanded(wxCommandEvent& event);
    void OnSetModerate(wxCommandEvent& event);
    void OnSetTerse(wxCommandEvent& event);

    int GetMaxFailCount() {  return m_nMaxFailCount;  }
    int GetPauseOnResultCmd() {  return m_cmdPauseOnResult;  }
    int GetLoopNumber() {  return m_nLoopNumber;  }
    int GetRepeatNumber() {  return m_nRepeatNumber;  }

    // Read data from m_pFlowManager to controls
    void Reset();
    bool AcceptChanges();

    void OnMaxFailCountCheck(wxCommandEvent& event);
    void OnLoopCheck(wxCommandEvent& event);
    void OnRepeatCheck(wxCommandEvent& event);
    void OnPauseOnCheck(wxCommandEvent& event);
    void OnLoopOnCheck(wxCommandEvent& event);
    void OnBtnClear(wxCommandEvent& event);
    void OnShowTotals(wxCommandEvent& event);
    void OnScrollSliderLow(wxScrollEvent& event);
    void OnScrollSliderHigh(wxScrollEvent& event);
    void OnEnterSliderLowValue(wxCommandEvent& event);
    void OnEnterSliderHighValue(wxCommandEvent& event);
    void OnChangeLowTxtCtrl(wxCommandEvent& event);
    void OnChangeHighTxtCtrl(wxCommandEvent& event);
    void OnBtnEditChannels(wxCommandEvent& event);
    void OnEnablePwrSwp(wxCommandEvent& event);

    void OnRdString(wxCommandEvent& event);
    void OnRdHex(wxCommandEvent& event);
    void OnRdAutomatic(wxCommandEvent& event);

    void OnCheckShowChannelsResult(wxCommandEvent& event);

    static int m_ActivePage;

private:
    CTaskFlowManager*   m_pFlowManager;

    void CloseDialog();
    void EnableLogFileDir(bool bEnable);
    void EnableLogFileNaming(bool bEnable);

    // Restore options initial values from Diag. Controller
    void LoadInitialValues();

    // Checks if given path exists
//    bool CheckPathValidity(wxString& strDirName);

    // GUI construction functions
    wxSizer* speOptionsNotebook( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
    wxSizer* GeneralTab( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
    wxSizer* LogsTab( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
    wxSizer* RunTab( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
    wxSizer* ChannelsTab( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
    wxWindow* CheckValidity(int& iTab, wxString& strError);
    bool SaveData();
    void NotifyAboutSpecialChanges();
    double GetSliderValue(int iValue);
    bool IsDouble(wxString& str, double& dNewValue);

public:
    int             m_nMaxFailCount;
    int             m_cmdPauseOnResult; // a bit mask of DO_ON_XXX values
    int             m_cmdLoopOnResult; // a bit mask of DO_ON_XXX values
    int             m_nLoopNumber;
    int             m_nRepeatNumber;
//    double          m_nSliderLow;
//    double          m_nSliderHigh;
    int             m_iSliderLow10;
    int             m_iSliderHigh10;

    int             m_iShowChannelsInSummary;
    int             m_iChnlsStrFormat;

    bool            m_bCallHardwareInit;
    bool            m_bSaveSession;
    bool            m_bEnablePerSwp;
    int             m_perSweepStart;
    int             m_perSweepEnd;
    int             m_perSweepStep;

protected:
    // Gui controls
    wxNotebook*     m_OptionNotebook;
// General tab
    wxTextCtrl*     m_TaskHierFile;
    wxTextCtrl*     m_ParamSpecFile;
    wxTextCtrl*     m_TaskLibPath;

    wxString        m_strTaskHierFile;
    wxString        m_strParamSpecFile;
    wxString        m_strTaskLibPath;

    wxCheckBox*     m_cbSaveSession;

// Log tab
    wxCheckBox*     m_CBEnableLogToFile;
    wxButton*       m_BtnBrowseLogToFile;
    wxTextCtrl*     m_LogFileDir;
    wxCheckBox*     m_cbUseStandardLigFileNaming;
    wxButton*       m_BtnBrowseLogFileName;
    wxCheckBox*     m_cbAppendToExistingFile;
    wxTextCtrl*     m_LogFileName;

    wxString        m_strLogFileDir;
    wxString        m_strLogFileName;

    wxCheckBox*     m_CBPassedFilter;
    wxCheckBox*     m_CBFailedFilter;

    wxCheckBox*     m_CBVerbose;
    wxCheckBox*     m_CBExpanded;
    wxCheckBox*     m_CBModerate;
    wxCheckBox*     m_CBTerse;

    wxCheckBox*     m_cbAddAbortedList;

// Run tab
    wxCheckBox*     m_cbMaxFail;
    wxTextCtrl*     m_edtMaxFailCnt;
    wxCheckBox*     m_cbLoop;
    wxTextCtrl*     m_edtLoopCnt;
    wxCheckBox*     m_cbRepeat;
    wxTextCtrl*     m_edtRepeatCnt;
    wxCheckBox*     m_cbPauseOn;
    wxCheckBox*     m_cbPauseOnPass;
    wxCheckBox*     m_cbPauseOnFail;
    wxCheckBox*     m_cbLoopOn;
    wxCheckBox*     m_cbLoopOnPass;
    wxCheckBox*     m_cbLoopOnFail;
    wxCheckBox*     m_cbShowTotals;

    wxSlider*       m_slLow;
    wxSlider*       m_slHigh;
    wxTextCtrl*     m_edtLow;
    wxTextCtrl*     m_edtHigh;

    wxCheckBox*     m_cbPerSwpEnable;
    wxTextCtrl*     m_edtPerSwpStart;
    wxTextCtrl*     m_edtPerSwpEnd;
    wxTextCtrl*     m_edtPerSwpStep;

// Channels tab
    wxTextCtrl*     m_edtChannels;

    wxRadioButton*  m_rdString;
    wxRadioButton*  m_rdHex;
    wxRadioButton*  m_rdAutomatic;

    wxCheckBox*     m_ckShowChannels;

    wxCheckBox*     m_cbCallHardwareInit;


    DECLARE_CLASS(speOptionsDlg)

    DECLARE_EVENT_TABLE()
};

#endif  //_SPEOPTIONSDLG_H
