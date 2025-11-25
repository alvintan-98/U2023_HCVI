#ifndef _START_DIAGSDLG_H_
#define _START_DIAGSDLG_H_

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma interface "start_diagsDlg.h"
#endif


#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

#define ID_START_DIAGDLG 10000
#define ID_TEXT_STATE 10001
#define ID_BTN_ABORT  10002
#define ID_BTN_DUMMY  10003

#define SD_GAUGE_POS        8001
#define SD_WRITE_LOG        8002
#define SD_CLOSE_MAIN_DLG   8003
#define SD_ASK_UNLOAD       8004
#define SD_ASK_REVISIONS    8005
#define SD_ENABLE_ABORT_BTN 8006
#define SD_FORCE_ABORT      8007


class start_diagsDialog: public wxDialog
{    
    DECLARE_CLASS( start_diagsDialog )
    DECLARE_EVENT_TABLE()

public:
    start_diagsDialog( wxWindow* parent, const wxString& caption);

    bool Create( wxWindow* parent, const wxString& caption = _("starting SMC+"));

    ~start_diagsDialog(){}
    void CreateControls();

    void OnInitDialog(wxInitDialogEvent& event);
    void OnBtnAbort(wxCommandEvent& event);
    void OnSetGaugePos(wxCommandEvent& event);
    void OnWriteLog(wxCommandEvent& event);
    void OnCloseMainDlg(wxCommandEvent& event);
    void OnUnloadTestProgram(wxCommandEvent& event);
    void OnRevisionsMismatch(wxCommandEvent& event);
    void OnSetEnableAbortBtn(wxCommandEvent& event);
    void OnAskAbort(wxCommandEvent& event);

    void WriteLog(wxString strLog);
    void SetGaugePos(int iPos);

    wxGauge* m_pGauge;
    wxStaticText* m_TextLog;
    wxButton* m_BtnAbort;
    wxButton* m_BtnDummy;
private:
    void DoAbort(bool bAskAbort);
};

#endif //_START_DIAGSDLG_H_

