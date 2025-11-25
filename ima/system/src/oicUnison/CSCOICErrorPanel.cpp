#include "CSCOICErrorPanel.h"
#include "CSCOICHelper.h"
#include "CSCOICIO.h"
#include <string>
#include "CSCOICTesterObjects.h"
#include "CSCOICFrame.h"
#include "CSCOICControl.h"
#include <algorithm>

//for evx_err_msgrec structure

DEFINE_EVENT_TYPE(EVT_APPEND_ERR)
DEFINE_EVENT_TYPE(EVT_ERR_RESPONDED_BY_OTHER_TOOL)

// Declare window functions

using namespace CSC::OIC;

BEGIN_EVENT_TABLE(ErrorPanel,  wxPanel)
	EVT_SIZE(ErrorPanel::onSize)
	EVT_COMMAND(wxID_ANY, EVT_APPEND_ERR, ErrorPanel::onAppendError)
	EVT_COMMAND(wxID_ANY, EVT_ERR_RESPONDED_BY_OTHER_TOOL, ErrorPanel::onErrorResponedByOtherTool)
	EVT_BUTTON(IdButtonContinue, ErrorPanel::onButtonContinue)
	EVT_BUTTON(IdButtonYes, ErrorPanel::onButtonYes)
	EVT_BUTTON(IdButtonYesToAll, ErrorPanel::onButtonYesToAll)
	EVT_BUTTON(IdButtonNo, ErrorPanel::onButtonNo)
	EVT_BUTTON(IdButtonNoToAll, ErrorPanel::onButtonNoToAll)
	EVT_BUTTON(IdButtonReset, ErrorPanel::onButtonReset)
END_EVENT_TABLE()

ErrorPanel::ErrorPanel(wxWindow *parent, wxWindowID id,
			 const wxPoint& pos, const wxSize& size, signed int style)
  : wxPanel(parent, id, pos, size, style | wxFULL_REPAINT_ON_RESIZE)
{
	CreateControls(this);
	disableResponseButtons();
}

void ErrorPanel::onSize(wxSizeEvent& event)
{
	wxSize s = GetClientSize();
	if (Helper::isIma()) {
		if (m_notebook != 0) {
			m_notebook->SetMinSize(wxSize(s.GetWidth() - 10, s.GetHeight() - 10));
			m_genSizer->Layout();
		}
	}else
	{
		if(!m_errio.empty()) {
			m_ioPanel->SetMinSize(wxSize(s.GetWidth() - 10, s.GetHeight() - 10));
			m_genSizer->Layout();
		}
	}
}

void ErrorPanel::onAppendError(wxCommandEvent& event)
{
	evx_err_msgrec* data = (evx_err_msgrec*)event.GetClientData();
	if (data == NULL) {
		wxMessageBox("Received EVXA error, but the actual data is NULL!");
		return;
	}

	size_t ioID = (size_t)event.GetInt();
	if(ioID >= m_errio.size()) {
		wxMessageBox("Received EVXA error, but id of receiver window is invalid!");
		return;
	}

	IO* pIO = m_errio[ioID];
	pIO->AppendText(data->error_msg);
	pIO->AppendText("\n");

	BasicEvxioStreamClient *evxio = TesterObjects::getInstance()->m_pEvxio;

	//determine which buttons should be used
	EVX_ERR_SEVERITY severity;
	std::vector<std::string> buttonList;
	std::string severityText;
	evxio->ErrorButtons(data, severity, buttonList, severityText);

	if (severity != EVX_ERR_ADVISORY) {
		if (Helper::isIma() && m_notebook != 0) {
			m_notebook->ChangeSelection(ioID);
			m_notebook->SetPageText(ioID, wxString::Format("M%zd *", ioID));
		}
	}

	switch (severity) {
		case EVX_ERR_ADVISORY:
			processSeverityAdvisory(ioID);
			break;
		case EVX_ERR_WARNING:
			processSeverityWarning(ioID);
			break;
		case EVX_ERR_CRITICAL:
			processSeverityCritical(ioID);
			break;
		case EVX_ERR_FATAL:
			processSeverityFatal(ioID);
			break;
		case EVX_ERR_DIALOG_YES_NO:
			processSeverityYesNo(ioID);
			break;
		case EVX_ERR_DIALOG_OK:
			processSeverityDialogOk(ioID);
			break;
		default:
			wxMessageBox("Received unknown severity of error");
	}

	delete data;
}

void ErrorPanel::onErrorResponedByOtherTool(wxCommandEvent& event)
{
	evx_err_recv_rec* data = (evx_err_recv_rec*)event.GetClientData();
	if (data == NULL) {
		wxMessageBox("Received error response, but the actual data is NULL!");
		return;
	}

	size_t ioID = (size_t)event.GetInt();
	if(ioID >= m_errio.size()) {
		wxMessageBox("Received error response, but id of receiver window is invalid!");
		return;
	}

	disableResponseButtons(ioID);
	removeAsteriskMarkAndGotoNextError(ioID);

	delete data;
}

int ErrorPanel::getResponseId()
{
	int id = 0;
	if (Helper::isIma() && m_notebook != 0) {
		id = m_notebook->GetSelection();
	}
	return id;
}

void ErrorPanel::removeAsteriskMarkAndGotoNextError(int id)
{
	if (Helper::isIma() && m_notebook != 0)
	{
		wxString pageText;
		m_notebook->SetPageText(id, wxString::Format("M%d", id));

		for (size_t i = 0; i < m_notebook->GetPageCount(); ++i) {
			pageText = m_notebook->GetPageText(i);
			if (pageText.Right(1) == "*") {
				m_notebook->ChangeSelection(i);
				break;
			}
		}
	}
}

void ErrorPanel::onButtonContinue(wxCommandEvent& event)
{
	//TODO: not sure what to send for Continue button
	sendErrorResponse(err_AckButton, getResponseId());
}

void ErrorPanel::onButtonYes(wxCommandEvent& event)
{
	sendErrorResponse(err_YesButton, getResponseId());
}

void ErrorPanel::onButtonYesToAll(wxCommandEvent& event)
{
	//TODO: what should we send for YesToAll?
	sendErrorResponse(err_YesButton, getResponseId());
}

void ErrorPanel::onButtonNo(wxCommandEvent& event)
{
	sendErrorResponse(err_NoButton, getResponseId());
}

void ErrorPanel::onButtonNoToAll(wxCommandEvent& event)
{
	//TODO: what should we send for NoToAll?
	sendErrorResponse(err_NoButton, getResponseId());
}

void ErrorPanel::onButtonReset(wxCommandEvent& event)
{
	sendErrorResponse(err_ResetButton, getResponseId());
}

void ErrorPanel::processSeverityAdvisory(int id)
{
	//Currently do nothing
}

void ErrorPanel::processSeverityWarning(int id)
{
	//Only set focus to Errors tab
	setFrameErrorsTabFocus();
	sendErrorResponse(err_NoneButton, id);
}

void ErrorPanel::processSeverityCritical(int id)
{
	enableControlResetButton();
	//Only set focus to Errors tab
	setFrameErrorsTabFocus();
	sendErrorResponse(err_NoneButton, id);
}

void ErrorPanel::processSeverityFatal(int id)
{
	//Set focus to Errors tab and enable Reset button
	setFrameErrorsTabFocus();
	m_buttonsReset[id]->Enable(true);
}

void ErrorPanel::processSeverityYesNo(int id)
{
	//Set focus to Errors tab and enable Yes/No/Reset buttons
	setFrameErrorsTabFocus();
	m_buttonsYes[id]->Enable(true);
	m_buttonsYesToAll[id]->Enable(true);
	m_buttonsNo[id]->Enable(true);
	m_buttonsNoToAll[id]->Enable(true);
	m_buttonsReset[id]->Enable(true);
}

void ErrorPanel::processSeverityDialogOk(int id)
{
	//Set focus to Errors tab and enable Continue buttons
	setFrameErrorsTabFocus();
	m_buttonsContinue[id]->Enable(true);
}

void ErrorPanel::setFrameErrorsTabFocus()
{
	wxNotebook* nb = Frame::getInstance()->GetNotebook();
	size_t errorsPageId = Frame::getInstance()->GetErrorsPageId();
	nb->ChangeSelection(errorsPageId);
}

void ErrorPanel::enableControlResetButton()
{
	Control::getInstance()->enableResetButton(true);	
}

void ErrorPanel::disableResponseButtons()
{
	int iTestheadCount = Helper::getTestheadCount();
	for (int i = 0; i < iTestheadCount; ++i) {
		disableResponseButtons(i);
	}
}

void ErrorPanel::disableResponseButtons(int id)
{
	m_buttonsContinue[id]->Enable(false);
	m_buttonsYes[id]->Enable(false);
	m_buttonsYesToAll[id]->Enable(false);
	m_buttonsNo[id]->Enable(false);
	m_buttonsNoToAll[id]->Enable(false);
	m_buttonsReset[id]->Enable(false);
}

void ErrorPanel::sendErrorResponse(ErrorResponseType type, int id)
{
	BasicEvxioStreamClient *evxio = TesterObjects::getInstance()->m_pEvxio;

	if(evxio)
	{
		if (Helper::isIma()) {
			evxio->ErrorResponseAndModule(type, id);
			disableResponseButtons(id);
		}
		else {
			evxio->ErrorResponse(type);
			disableResponseButtons();
		}
	}

	removeAsteriskMarkAndGotoNextError(id);
}

wxSizer *ErrorPanel::CreateControls( wxWindow *parent, bool call_fit, bool set_sizer )
{
	m_genSizer = new wxBoxSizer( wxVERTICAL );

	if (Helper::isIma()) {

		m_notebook = new wxNotebook( parent, IdErrorNotebook, wxDefaultPosition, wxSize(200,160), 0 );

#if !wxCHECK_VERSION(2,5,2)
		wxNotebookSizer *item1 = new wxNotebookSizer( m_notebook );
#else
		wxWindow *item1 = m_notebook;
#endif
		int iTestheadCount = Helper::getTestheadCount();

		for (int iTh = 0; iTh < iTestheadCount; ++iTh) {
			wxPanel* item3 = new wxPanel(m_notebook, -1);
			CreateIOPage(iTh, item3, FALSE);
			m_notebook->AddPage( item3, wxString::Format("M%d", iTh ));
		}

		m_genSizer->Add( item1, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	} else {
		m_ioPanel= new wxPanel(parent, -1);
		CreateIOPage(0, m_ioPanel, FALSE);
		m_genSizer->Add(m_ioPanel , 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
	}

	if (set_sizer)
	{
		parent->SetSizer( m_genSizer );
		if (call_fit)
			m_genSizer->SetSizeHints( parent );
	}

	return m_genSizer;
}

wxSizer* ErrorPanel::CreateIOPage(int module, wxWindow* parent, bool call_fit, bool set_sizer)
{
	wxFlexGridSizer* item0 = new wxFlexGridSizer(1, 0, 0);
	item0->AddGrowableCol(0);
	item0->AddGrowableRow(0);

	IO *io = new IO(parent, IdErrorIo + module, "", wxDefaultPosition,
		wxDefaultSize, +wxTE_MULTILINE | wxTE_READONLY);
	m_errio.push_back(io);

	item0->Add(io, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

	wxBoxSizer *item3 = new wxBoxSizer( wxHORIZONTAL );

	wxButton* buttonContinue = new wxButton( parent, IdButtonContinue, wxT("Continue"), wxDefaultPosition, wxDefaultSize, 0 );
	item3->Add( buttonContinue, 0, +wxALIGN_CENTER|wxALL, 5 );
	m_buttonsContinue.push_back(buttonContinue);

	wxButton* buttonYes = new wxButton( parent, IdButtonYes, wxT("Yes"), wxDefaultPosition, wxDefaultSize, 0 );
	item3->Add( buttonYes, 0, +wxALIGN_CENTER|wxALL, 5 );
	m_buttonsYes.push_back(buttonYes);

	wxButton* buttonYesToAll = new wxButton( parent, IdButtonYesToAll, wxT("Yes to all"), wxDefaultPosition, wxDefaultSize, 0 );
	item3->Add( buttonYesToAll, 0, +wxALIGN_CENTER|wxALL, 5 );
	m_buttonsYesToAll.push_back(buttonYesToAll);

	wxButton* buttonNo = new wxButton( parent, IdButtonNo, wxT("No"), wxDefaultPosition, wxDefaultSize, 0 );
	item3->Add( buttonNo, 0, +wxALIGN_CENTER|wxALL, 5 );
	m_buttonsNo.push_back(buttonNo);

	wxButton* buttonNoToAll = new wxButton( parent, IdButtonNoToAll, wxT("No to all"), wxDefaultPosition, wxDefaultSize, 0 );
	item3->Add( buttonNoToAll, 0, +wxALIGN_CENTER|wxALL, 5 );
	m_buttonsNoToAll.push_back(buttonNoToAll);

	wxButton* buttonReset = new wxButton( parent, IdButtonReset, wxT("Reset"), wxDefaultPosition, wxDefaultSize, 0 );
	item3->Add( buttonReset, 0, +wxALIGN_CENTER|wxALL, 5 );
	m_buttonsReset.push_back(buttonReset);

	item0->Add( item3, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	if (set_sizer)
	{
		parent->SetSizer(item0);
		if (call_fit)
			item0->SetSizeHints(parent);
	}

	return item0;
}
