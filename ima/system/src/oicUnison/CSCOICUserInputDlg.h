#ifndef _CSC_OIC_USER_INPUT_H_

#include <vector>
#include <map>
#include <wx/wx.h>



namespace CSC {
namespace OIC {

class IO;

class UserInputDlg : public  wxDialog
{
public:
	UserInputDlg(wxWindow *parent);
	UserInputDlg(wxWindow *parent, const int iModuleNum);

private:
	wxSizer *CreateControls( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
	void UpdateSendToAllChkb();

	void onButtonOk(wxCommandEvent& event);
	void onUpdateOk(wxUpdateUIEvent& event);
	void onTesthCheckClick(wxCommandEvent& event);
	void onSendToAllCheckClick(wxCommandEvent& event);

	void onButtonCancel(wxCommandEvent& event);
	void OnClose(wxCloseEvent& event);
	void EvxioResponse(const wxString& str);

private:
	std::map<unsigned int, wxString> m_modText;
	wxCheckBox* m_SendToAllCheck;
	std::vector<wxCheckBox*> m_thCheck;//checkboxes for modules
	wxTextCtrl *m_userInput;

	enum {
		IdCheckSendToAll = wxID_HIGHEST + 1100,
		IdCheckModule0,
		IdCheckModuleLast = IdCheckModule0 + 16,
		IdTextctrlUserText,
	};

	bool m_bResponse;
	int m_iModuleNum;

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_USER_INPUT_H_
#endif //_CSC_OIC_USER_INPUT_H_
