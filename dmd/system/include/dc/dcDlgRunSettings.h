#ifndef __DC_DLG__RUN_SETTINGS__H__
#define __DC_DLG__RUN_SETTINGS__H__

class CTaskFlowManager;

class CDlgRunSettings    :    public wxDialog
{
    CTaskFlowManager*   m_pFlowManager;
public:
    int                 m_nMaxFailCount;
    int                 m_cmdPauseOnResult; // a bit mask of DO_ON_XXX values
    int                 m_cmdLoopOnResult; // a bit mask of DO_ON_XXX values
    int                 m_nLoopNumber;
    int                 m_nRepeatNumber;

    wxCheckBox*         m_cbMaxFail;
    wxTextCtrl*         m_edtMaxFailCnt;
    wxCheckBox*         m_cbLoop;
    wxTextCtrl*         m_edtLoopCnt;
    wxCheckBox*         m_cbRepeat;
    wxTextCtrl*         m_edtRepeatCnt;
    wxCheckBox*         m_cbPauseOn;
    wxCheckBox*         m_cbPauseOnPass;
    wxCheckBox*         m_cbPauseOnFail;
    wxCheckBox*         m_cbLoopOn;
    wxCheckBox*         m_cbLoopOnPass;
    wxCheckBox*         m_cbLoopOnFail;


    CDlgRunSettings(wxWindow* pParent, CTaskFlowManager* pFlowManager);
    ~CDlgRunSettings() {}

    int GetMaxFailCount() {  return m_nMaxFailCount;  }
    int GetPauseOnResultCmd() {  return m_cmdPauseOnResult;  }
    int GetLoopNumber() {  return m_nLoopNumber;  }
    int GetRepeatNumber() {  return m_nRepeatNumber;  }

    // Read data from m_pFlowManager to controls
    void Reset();
    bool AcceptChanges();

    void OnClose(wxCloseEvent& event);

    void OnMaxFailCountCheck(wxCommandEvent& event);
    void OnLoopCheck(wxCommandEvent& event);
    void OnRepeatCheck(wxCommandEvent& event);
    void OnPauseOnCheck(wxCommandEvent& event);
    void OnLoopOnCheck(wxCommandEvent& event);

    void OnBtnOk(wxCommandEvent& event);

    DECLARE_CLASS(CDlgRunSettings)

    DECLARE_EVENT_TABLE()
};


#endif // __DC_DLG__RUN_SETTINGS__H__
