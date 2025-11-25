#ifndef _OIC_DLG_SUMMARY_SETUP_
#define _OIC_DLG_SUMMARY_SETUP_

#include <wx/radiobox.h>
#include <wx/checkbox.h>
#include "wx/dialog.h"

#include "evxa/EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>

class wxButton;
class wxRadioBox;

class DlgSummarySetup  :  public wxDialog
{
public:
	DlgSummarySetup(wxWindow* pParent);
	virtual ~DlgSummarySetup() {}

	bool InitData(wxString& strError);
	void UpdateGuiFromData();
	void UpdateButtonsState();
	bool SaveData(wxString& strError);

	EVXA::LOT_TYPE    GetDlgLotType()     const;
	EVXA::REPORT_TYPE GetDlgReportType()  const;
	bool			  GetBySiteChoice()  const  { return m_pcbBySite->GetValue(); }

	bool IsChanged();

	bool CheckProgramStatus(const char* szCommand, wxString& strError) const;


protected:
	// Event handlers
	void OnClose(wxCloseEvent& event);

	void OnBtnOutput(wxCommandEvent& event);
	void OnBtnApply(wxCommandEvent& event);
	void OnBtnClear(wxCommandEvent& event);
	void OnBtnDismiss(wxCommandEvent& event);

	void OnAnyChange(wxCommandEvent& event)  {  UpdateButtonsState();  }

	// tasatrya, SPR159442
    bool createWaitForSummaryNotificationThread();
    static void* WaitForSummaryNotificationThread(void* ptr);
	void KillWaitForSummaryNotificationThread();
	
protected:
	void SaveLayout();

	wxButton*   			m_pbtnOutput;
	wxButton*   			m_pbtnApply;
	wxButton*   			m_pbtnClear;
	wxButton*   			m_pbtnDismiss;

	wxRadioBox* 			m_prbxLotType;
	wxRadioBox* 			m_prbxReportType;

	wxCheckBox* 			m_pcbBySite;


	bool					m_bOrigBySite;
	EVXA::LOT_TYPE  		m_origLotType;
	EVXA::REPORT_TYPE   	m_origReportType;

	bool					m_bHasChanged;

	static wxPoint  		ms_WndPosition;
	static wxSize   		ms_WndSize;

    bool                    m_bWaitForSummaryNotification;

private:
	DECLARE_CLASS(DlgSummarySetup)

	DECLARE_EVENT_TABLE()
};


#endif  // _OIC_DLG_SUMMARY_SETUP_

