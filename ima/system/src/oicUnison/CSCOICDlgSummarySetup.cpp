#include <wx/wxprec.h>

#ifndef WX_PRECOMP
	#include <wx/wx.h>
#endif

#include <wx/statline.h>
#include "CSCOICTesterObjects.h"
#include "CSCOICDlgSummarySetup.h"


// list of GYU IDs
enum
{
	ke_ID_dlg_SumSetup = 3100,
	ke_ID_rbxLotType,
	ke_ID_rbxReportType,
	ke_ID_cbxBySite,
	ke_ID_btn_Output,
	ke_ID_btn_Apply,
	ke_ID_btn_Clear,
	ke_ID_end
};

pthread_t NotificationThread;
static wxString g_strError;

wxPoint  DlgSummarySetup::ms_WndPosition = wxDefaultPosition;
wxSize   DlgSummarySetup::ms_WndSize = wxDefaultSize;

IMPLEMENT_CLASS(DlgSummarySetup, wxDialog)
BEGIN_EVENT_TABLE(DlgSummarySetup, wxDialog)
	EVT_CLOSE(DlgSummarySetup::OnClose)
	EVT_BUTTON(ke_ID_btn_Output,		DlgSummarySetup::OnBtnOutput)
	EVT_BUTTON(ke_ID_btn_Apply, 		DlgSummarySetup::OnBtnApply)
	EVT_BUTTON(ke_ID_btn_Clear, 		DlgSummarySetup::OnBtnClear)
	EVT_BUTTON(wxID_CANCEL, 			DlgSummarySetup::OnBtnDismiss)

	EVT_CHECKBOX(ke_ID_cbxBySite,   	DlgSummarySetup::OnAnyChange)
	EVT_RADIOBOX(ke_ID_rbxLotType,  	DlgSummarySetup::OnAnyChange)
	EVT_RADIOBOX(ke_ID_rbxReportType,   DlgSummarySetup::OnAnyChange)
END_EVENT_TABLE()


DlgSummarySetup::DlgSummarySetup(wxWindow* pParent)
   : wxDialog(pParent, ke_ID_dlg_SumSetup, "Setup Summary", DlgSummarySetup::ms_WndPosition,
			  DlgSummarySetup::ms_WndSize, +wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
   , m_bHasChanged(false)
   , m_bWaitForSummaryNotification(false) 
{
	wxWindow* parent = this;

	wxBoxSizer* pszrMain = new wxBoxSizer(wxVERTICAL);

	wxString strError;

	if(InitData(strError))
	{
		// Create dialog objects
		wxBoxSizer* pszrPanel = new wxBoxSizer(wxHORIZONTAL);

		wxBoxSizer* pszrLeft = new wxBoxSizer(wxVERTICAL);


		wxString sarrLotTypes[2] = { "Sublot", "Lot" };
		m_prbxLotType = new wxRadioBox(parent, ke_ID_rbxLotType, "Lot Type",
									   wxDefaultPosition, wxSize(175, 70),
									   2, sarrLotTypes,
									   1, wxRA_SPECIFY_COLS);
		pszrLeft->Add(m_prbxLotType, 0, +wxALIGN_TOP|wxALL, 5);

		pszrPanel->Add(pszrLeft, 0, +wxALIGN_TOP|wxALL, 5);




		wxBoxSizer* pszrRight = new wxBoxSizer(wxVERTICAL);

		wxString sarrReportTypes[2] = { "Partial", "Final" };
		m_prbxReportType = new wxRadioBox(parent, ke_ID_rbxReportType, "Report Type",
									   wxDefaultPosition, wxSize(175, 70),
									   2, sarrReportTypes,
									   1, wxRA_SPECIFY_COLS);
		pszrRight->Add(m_prbxReportType, 0, +wxALIGN_TOP|wxALIGN_LEFT|wxALL, 5);


		m_pcbBySite = new wxCheckBox(parent, ke_ID_cbxBySite, "Summary By Site",
									 wxDefaultPosition, wxDefaultSize, 0);
		pszrRight->Add(m_pcbBySite, 0, +wxALIGN_TOP|wxALIGN_LEFT|wxALL, 5);

		pszrPanel->Add(pszrRight, 0, +wxALIGN_TOP|wxALL, 5);

		pszrMain->Add(pszrPanel, 0, wxALIGN_CENTER, 0);

		wxStaticLine* line = new wxStaticLine(parent, -1, wxDefaultPosition, wxSize(370, -1), wxLI_HORIZONTAL);
		pszrMain->Add(line, 0, wxALIGN_CENTER, 0);
	}
	else
	{
		wxStaticText* pTxtStatic = new wxStaticText(parent, -1, strError, wxDefaultPosition, wxDefaultSize, 0);
		pszrMain->Add(pTxtStatic, 0, +wxALIGN_CENTER|wxALL, 5);
	}

	// Create buttons bar
	wxBoxSizer* pszrButtons = new wxBoxSizer(wxHORIZONTAL);

	if(strError.IsEmpty())
	{
		m_pbtnOutput = new wxButton(parent, ke_ID_btn_Output, "Output", wxDefaultPosition, wxDefaultSize, 0);
		pszrButtons->Add(m_pbtnOutput, 0, +wxALIGN_CENTER|wxALL, 5);

		m_pbtnApply = new wxButton(parent, ke_ID_btn_Apply, "Apply", wxDefaultPosition, wxDefaultSize, 0);
		pszrButtons->Add(m_pbtnApply, 0, +wxALIGN_CENTER|wxALL, 5);

		m_pbtnClear = new wxButton(parent, ke_ID_btn_Clear, "Clear", wxDefaultPosition, wxDefaultSize, 0);
		pszrButtons->Add(m_pbtnClear, 0, +wxALIGN_CENTER|wxALL, 5);

		m_pbtnDismiss = new wxButton(parent, wxID_CANCEL, "Close", wxDefaultPosition, wxDefaultSize, 0);
		pszrButtons->Add(m_pbtnDismiss, 0, +wxALIGN_CENTER|wxALL, 5);

		SetDefaultItem(m_pbtnOutput);
	}
	else
	{
		wxButton* btn = new wxButton(parent, wxID_CANCEL, "Ok", wxDefaultPosition, wxDefaultSize, 0);
		pszrButtons->Add(btn, 0, +wxALIGN_CENTER|wxALL, 5);
	}

	pszrMain->Add(pszrButtons, 0, +wxALIGN_CENTER|wxALL, 5);

	// Adjust sizes
	parent->SetAutoLayout(TRUE);
	parent->SetSizer(pszrMain);
	pszrMain->Fit(parent);
	pszrMain->SetSizeHints(parent);

	if(strError.IsEmpty())
		parent->SetSize(ms_WndSize);
	//CenterOnParent();

	UpdateGuiFromData();
	UpdateButtonsState();
}

bool DlgSummarySetup::InitData(wxString& strError)
{
	strError.Empty();

	ProgramControl* program = TesterObjects::getProgram();

	// Check that ProgramControl is ready
	if(!CheckProgramStatus("Retrieving summary settings", strError))
	{
		program->clearStatus();
		return false;
	}

	EVXA::ON_OFF_TYPE state = program->getSummary(EVX_UpdateBreakout);

	m_bOrigBySite = (state != EVXA::OFF);

	m_origLotType = (EVXA::LOT_TYPE)program->getLotTypeSummary();
	m_origReportType = (program->getSummary(EVX_UpdateFinal)  ?  EVXA::FINAL  :  EVXA::PARTIAL);

	return true;
}


void DlgSummarySetup::UpdateGuiFromData()
{
	m_prbxLotType->SetSelection(m_origLotType == EVXA::SUBLOT   ?   0  : 1);
	m_prbxReportType->SetSelection(m_origReportType == EVXA::PARTIAL   ?	0  : 1);

	m_pcbBySite->SetValue(m_bOrigBySite);
}


bool DlgSummarySetup::SaveData(wxString& strError)
{
	strError.Empty();

	ProgramControl* program = TesterObjects::getProgram();

	program->clearStatus();

	program->setSummary(EVX_UpdateBreakout,  (GetBySiteChoice()   ?   EVXA::ON : EVXA::OFF));

	const char* szCommand = "Setting summary settings";
	if(!CheckProgramStatus(szCommand, strError))
	{
		return false;
	}
	m_bOrigBySite = GetBySiteChoice();

	// Update the lot type information
	// (araraty: don't like this mixing/using different enums EVXA::LOT_TYPE  and  EVX_LOT_TYPE_SUMMARY
	m_origLotType = GetDlgLotType();
	program->setLotTypeSummary((EVX_LOT_TYPE_SUMMARY)m_origLotType);
	// No CheckProgramStatus() after this? /aararaty/

	m_origReportType = GetDlgReportType();
	// --- The following comment is from optool/summary.cxx ---
	// WATCHOUT for overloading of Partial/Final terms.  In set_summary
	// "final" is used for what we're calling "lot" while "partial" is used for
	// what we're calling "sublot."  Don't confuse this with the partial and
	// final report types.
	if (m_origLotType == EVXA::LOT)
	{
		if (m_origReportType == EVXA::PARTIAL)
		{
			 program->setSummary(EVX_UpdateFinal, EVXA::OFF);
			 if(!CheckProgramStatus(szCommand, strError))
				 return false;

			 program->setSummary(EVX_ClearPartial, EVXA::OFF);
			 if(!CheckProgramStatus(szCommand, strError))
				 return false;

			 program->setSummary(EVX_ClearFinal, EVXA::OFF);
			 if(!CheckProgramStatus(szCommand, strError))
				 return false;
		 }
		 else // report_type == FINAL
		 {
			program->setSummary(EVX_UpdateFinal, EVXA::ON);
			if(!CheckProgramStatus(szCommand, strError))
				return false;

			program->setSummary(EVX_ClearPartial, EVXA::ON);
			if(!CheckProgramStatus(szCommand, strError))
				return false;

			program->setSummary(EVX_ClearFinal, EVXA::ON);
			if(!CheckProgramStatus(szCommand, strError))
				return false;
		}
	}
	else // lot_type == SUBLOT
	{
		program->setSummary(EVX_ClearFinal, EVXA::OFF);
		if(!CheckProgramStatus(szCommand, strError))
			return false;

		if (m_origReportType == EVXA::PARTIAL)
		{
			program->setSummary(EVX_UpdateFinal, EVXA::OFF);
			if(!CheckProgramStatus(szCommand, strError))
				return false;

			program->setSummary(EVX_ClearPartial, EVXA::OFF);
			if(!CheckProgramStatus(szCommand, strError))
				return false;

		}
		else // report_type == FINAL
		{
			program->setSummary(EVX_UpdateFinal, EVXA::ON);
			if(!CheckProgramStatus(szCommand, strError))
				return false;

			program->setSummary(EVX_ClearPartial, EVXA::ON);
			if(!CheckProgramStatus(szCommand, strError))
				return false;

		}
	}

	UpdateButtonsState();

	return true;
}

void DlgSummarySetup::SaveLayout()
{
	ms_WndPosition = GetPosition();
	ms_WndSize = GetSize();
}

bool DlgSummarySetup::CheckProgramStatus(const char* szCommand, wxString& strError) const
{
	strError.Empty();

	ProgramControl* program = TesterObjects::getProgram();

	// Check that ProgramControl is ready
	if(EVXA::OK != program->getStatus())
	{
		strError  = szCommand;
		strError += " failed:\n";
		strError += program->getStatusBuffer();
		program->clearStatus();
		return false;
	}

	return true;
}


bool DlgSummarySetup::IsChanged()
{
	if(!m_bHasChanged)
	{
		m_bHasChanged = ( !(m_bOrigBySite == GetBySiteChoice()
							&&   m_origLotType == GetDlgLotType()
							&&   m_origReportType == GetDlgReportType()) );
	}

	return m_bHasChanged;
}


EVXA::LOT_TYPE  DlgSummarySetup::GetDlgLotType() const
{
	return (1 == m_prbxLotType->GetSelection()  ?   EVXA::LOT  :  EVXA::SUBLOT);
}


EVXA::REPORT_TYPE DlgSummarySetup::GetDlgReportType()  const
{
	return (0 == m_prbxReportType->GetSelection()   ?   EVXA::PARTIAL  :  EVXA::FINAL);
}


void DlgSummarySetup::UpdateButtonsState()
{
	bool bIsChanged = IsChanged();

	m_pbtnApply->Enable(bIsChanged);
	m_pbtnClear->Enable(!bIsChanged);
}


void DlgSummarySetup::OnClose(wxCloseEvent& event)
{
	SaveLayout();

	EndModal(wxCANCEL);
}

// tasatrya, SPR159442
void* DlgSummarySetup::WaitForSummaryNotificationThread(void* ptr)
{
    DlgSummarySetup* pDlgSummarySetup = (DlgSummarySetup*)ptr;
	ProgramControl* program = TesterObjects::getProgram();

    const char* szCommand = NULL;

    if(pDlgSummarySetup->SaveData(g_strError))
    {
        wxASSERT(m_origLotType == GetDlgLotType());
        std::vector<EVX_PROGRAM_STATE> states1 {EVX_SUMMARY_COMPLETE};
        SNWaitObject::GetInstance().setupProgramNotification(states1);
        if(pDlgSummarySetup->m_origLotType == EVXA::LOT)
        {
            szCommand = "outputFinalSummary(EVXA::NO_WAIT)";
            program->outputFinalSummary(EVXA::NO_WAIT);
        }
        else // lot_type == SUBLOT
        {
            szCommand = "outputPartialSummary(EVXA::NO_WAIT)";
            program->outputPartialSummary(EVXA::NO_WAIT);
        }
        SNWaitObject::GetInstance().waitForNotification();

        // This resets the Lot Serial number to 1 after a final lot/sublot summary.
        // It has been moved to the outputXXXSummary calls in ProgramControl so that
        // it works the same way for all EVXA users...
        //if (report_type == EVXA::FINAL)
        //{
        //    program->clearStatus();
        //    program->setLotInformation(EVX_LotNextSerial, "1");
        //
        //}

        if(pDlgSummarySetup->CheckProgramStatus(szCommand, g_strError))
        {
            // If gem is running, we need to call endOfLot() to signify the end of lot event to
            // the tester.  Do this for final lot summary only.
            if(program->isGemRunning()
                 &&   pDlgSummarySetup->m_origLotType == EVXA::LOT
                 &&   pDlgSummarySetup->m_origReportType == EVXA::FINAL )
            {
                program->setEndOfLot();
                pDlgSummarySetup->CheckProgramStatus("setEndOfLot()", g_strError);
            }
        }
    }
    return (void*)0;
}

bool DlgSummarySetup::createWaitForSummaryNotificationThread()
{
    pthread_attr_t attr;
    if(pthread_attr_init(&attr) != 0)
    {
        return false;
    }
    if(pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) != 0)
    {
        return false;
    }
    m_bWaitForSummaryNotification = true;
    void* iThreadReturn;
    ::pthread_create(&NotificationThread, &attr, WaitForSummaryNotificationThread, this);
    return true;
}

void DlgSummarySetup::OnBtnOutput(wxCommandEvent& event)
{
    KillWaitForSummaryNotificationThread();
	if(EVXA::FINAL == GetDlgReportType()) // i.e. != EVXA_PARTIAL, i.e. ==  EVXA::FINAL
	{
		wxString strCaption = "Output ";
		wxString strMessage = "This operation will clear ";
		if(EVXA::LOT == GetDlgLotType())
		{
			strCaption += "Lot";
			strMessage += "lot and ";
		}
		else
		{
			strCaption += "Sublot";
		}
		strCaption += " Summary";
		strMessage += "sublot results and will reset NextSerial to '1'.\n\nContinue?";

		if(wxNO == ::wxMessageBox(strMessage, strCaption, wxYES_NO, this))
		{
			return;
		}
	}
    createWaitForSummaryNotificationThread();
	//if(!g_strError.IsEmpty())
	//{
	//	::wxMessageBox(g_strError, "Error", wxOK | wxICON_INFORMATION, this);

//  	EndModal(wxCANCEL);
	//}
//  else
//  	EndModal(wxOK);
}


void DlgSummarySetup::OnBtnApply(wxCommandEvent& event)
{
	wxString strError;

	if(SaveData(strError))
	{
		m_bHasChanged = false;
		UpdateButtonsState();
	}
	else
	{
		::wxMessageBox(strError, "Error", +wxOK | wxICON_INFORMATION, this);
	}
}


void DlgSummarySetup::OnBtnClear(wxCommandEvent& event)
{
	ProgramControl* program = TesterObjects::getProgram();

	const char* szConfirmQuestion;
	const char* szCommand;

	if(EVXA::LOT == GetDlgLotType())
	{
		szConfirmQuestion = "Clear lot and sublot results?";
		szCommand = "clearFinalSummary()";
	}
	else
	{
		szConfirmQuestion = "Clear sublot results?";
		szCommand = "clearPartialSummary()";
	}

	wxString strError;
	if(wxOK == ::wxMessageBox(szConfirmQuestion, "Clear Summary", +wxOK | wxCANCEL | wxICON_QUESTION, this))
	{
		program->clearStatus();

		program->clearPartialSummary();

		wxString strError;
		if(CheckProgramStatus(szCommand, strError))
		{
			if (GetDlgLotType() == EVXA::LOT)
			{
				program->clearFinalSummary();
				CheckProgramStatus(szCommand, strError);
			}
		}

//  	  update_summary_status();
	}

	if(!strError.IsEmpty())
	{
		::wxMessageBox(strError, "Error", +wxOK | wxICON_INFORMATION, this);
	}
}


void DlgSummarySetup::OnBtnDismiss(wxCommandEvent& event)
{
	SaveLayout();

	EndModal(wxCANCEL);

    KillWaitForSummaryNotificationThread();
}

// tasatrya, SPR159442
void DlgSummarySetup::KillWaitForSummaryNotificationThread()
{
    if (!m_bWaitForSummaryNotification)
    {
        return;
    }
    void* iThreadReturn;
    pthread_join(NotificationThread, &iThreadReturn);
    m_bWaitForSummaryNotification = false;
}



