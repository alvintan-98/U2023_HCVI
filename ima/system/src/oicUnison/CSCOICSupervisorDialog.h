#ifndef _CSC_OIC_SUPERVISOR_DIALOG_H_

#include <crypt.h>
#include <wx/wx.h>

namespace CSC {
namespace OIC {

class SupervisorDialog : public wxDialog
{
public:
	virtual ~SupervisorDialog() {};

	bool static isDmdSup(const std::string& userName = "");

private:
	SupervisorDialog(const SupervisorDialog& source);
	SupervisorDialog& operator=(const SupervisorDialog& source);

	void onEnter(wxCommandEvent& event);
	void onOK(wxCommandEvent& event);

	enum {
		IdSuper = wxID_HIGHEST + 7000,
		IdSuperName,
		IdSuperPass,
	};
	struct crypt_data m_cryptData;

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_SUPERVISOR_DIALOG_H_
#endif //_CSC_OIC_SUPERVISOR_DIALOG_H_
