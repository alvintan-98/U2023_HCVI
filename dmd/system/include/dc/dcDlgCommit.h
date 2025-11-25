#ifndef __DC_DIALOG_COMMIT__H__
#define __DC_DIALOG_COMMIT__H__


class CDlgCommit    :    public wxDialog
{
public:
    CDlgCommit(wxWindow* pParent, const char* szCommitText);
    ~CDlgCommit() {}

    void OnClose(wxCloseEvent& event);
    void OnBtnYes(wxCommandEvent& event);
    void OnBtnNo(wxCommandEvent& event);
    void OnBtnCommitOnPass(wxCommandEvent& event);
    void OnBtnCancel(wxCommandEvent& event);

    DECLARE_CLASS(CDlgCommit)

    DECLARE_EVENT_TABLE()
};

class speFrame;

class CDlgPause    :    public wxDialog
{
    speFrame*       m_pFrame;
public:
    CDlgPause(speFrame* pFrame, const char* szMessageText);
    ~CDlgPause();

    void OnClose(wxCloseEvent& event);

    void OnBtnResume(wxCommandEvent& event);
    void OnBtnRepeat(wxCommandEvent& event);
    void OnBtnSkip(wxCommandEvent& event);
    void OnBtnStopAll(wxCommandEvent& event);

    DECLARE_CLASS(CDlgPause)

    DECLARE_EVENT_TABLE()
};

class CDlgProperty    :    public wxDialog
{
    speFrame*       m_pFrame;
//    int             m_dX;   // total to client width and
//    int             m_dY;   // height corrections
public:
    wxTextCtrl*               m_txtCtrl;

    static wxPoint   m_Pos;
    static wxSize    m_Size;

    CDlgProperty(speFrame* pParent);
    ~CDlgProperty();

    void SetText(const char* szText) { m_txtCtrl->SetValue(szText); }

    void OnClose(wxCloseEvent& event);
    void OnSize(wxSizeEvent& event);

    void Update();

    DECLARE_CLASS(CDlgProperty)

    DECLARE_EVENT_TABLE()
};

class CComponent;

class CDlgSlctChannels    :    public wxDialog
{
    speFrame*       m_pFrame;

    wxCheckBox*     m_cbSelect;
    wxTextCtrl*     m_edtSelection;

    static wxString  m_strSaveSelection;

    CComponent*     m_pComponent;
    unsigned int*   m_pBufChannels;
    int             m_iChnlsStrFormat;

public:
    CDlgSlctChannels(speFrame* pFrame, int format);
    ~CDlgSlctChannels();

    void Init();

    void OnClose(wxCloseEvent& event);

    void OnBtnApply(wxCommandEvent& event);
//    void OnBtnOk(wxCommandEvent& event);
    void OnBtnOK(wxCommandEvent& event);
    void OnSelectChannels(wxCommandEvent& event);

    bool ApplyChanges();

    DECLARE_CLASS(CDlgSlctChannels)

    DECLARE_EVENT_TABLE()
};



#endif  // __DC_DIALOG_COMMIT__H__
