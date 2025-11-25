#ifndef _CSC_OIC_IO_ER_H_

#include <wx/wx.h>
#include <wx/notebook.h>
#include <vector>

#include "CSCOICStateNotification.h"

BEGIN_DECLARE_EVENT_TYPES()
DECLARE_LOCAL_EVENT_TYPE(EVT_APPEND_ERR, wxNewEventType())
DECLARE_LOCAL_EVENT_TYPE(EVT_ERR_RESPONDED_BY_OTHER_TOOL, wxNewEventType())
END_DECLARE_EVENT_TYPES();

namespace CSC {
namespace OIC {

class IO;

class ErrorPanel : public  wxPanel
{
public:
	ErrorPanel(wxWindow *parent, wxWindowID id,
	  const wxPoint& pos = wxDefaultPosition,
	  const wxSize& size = wxDefaultSize,
	  signed int style = 0 );

private:
	wxSizer *CreateControls( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
	wxSizer* CreateIOPage(int module, wxWindow* parent, bool call_fit = TRUE, bool set_sizer = TRUE);

	void onSize(wxSizeEvent& event);
	void onAppendError(wxCommandEvent& event);
	void onErrorResponedByOtherTool(wxCommandEvent& event);

	void onButtonContinue(wxCommandEvent& event);
	void onButtonYes(wxCommandEvent& event);
	void onButtonYesToAll(wxCommandEvent& event);
	void onButtonNo(wxCommandEvent& event);
	void onButtonNoToAll(wxCommandEvent& event);
	void onButtonReset(wxCommandEvent& event);

	void processSeverityAdvisory(int id);
	void processSeverityWarning(int id);
	void processSeverityCritical(int id);
	void processSeverityFatal(int id);
	void processSeverityYesNo(int id);
	void processSeverityDialogOk(int id);
	void setFrameErrorsTabFocus();
	void enableControlResetButton();
	void disableResponseButtons();
	void disableResponseButtons(int id);
	void sendErrorResponse(ErrorResponseType type, int id);

	int getResponseId();
	void removeAsteriskMarkAndGotoNextError(int id);
private:
	wxPanel *m_ioPanel;
	wxNotebook *m_notebook;
	std::vector<wxButton *> m_buttonsContinue;
	std::vector<wxButton *> m_buttonsYes;
	std::vector<wxButton *> m_buttonsYesToAll;
	std::vector<wxButton *> m_buttonsNo;
	std::vector<wxButton *> m_buttonsNoToAll;
	std::vector<wxButton *> m_buttonsReset;
	wxBoxSizer *m_genSizer;
	std::vector<IO*> m_errio;

	enum {
		IdErrorNotebook = wxID_HIGHEST + 1100,
		IdButtonContinue,
		IdButtonYes,
		IdButtonYesToAll,
		IdButtonNo,
		IdButtonNoToAll,
		IdButtonReset,
		IdErrorIo,
		IdErrorIoLast = IdErrorIo+16,
	};
private:

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_IO_ER_H_
#endif //_CSC_OIC_IO_ER_H_
