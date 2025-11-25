#ifndef _CSC_OIC_YIELD_ALARM_DIALOG_H_

#include <wx/wx.h>

namespace CSC {
namespace OIC {

class YieldAlarmDialog : public wxDialog
{
public:
	typedef enum {
		SystemAlarm,
		EquipmentAlarm
	} Type;

	YieldAlarmDialog(wxWindow *parent, Type type, const wxString& message);
	virtual ~YieldAlarmDialog() {}

private:
	YieldAlarmDialog(const YieldAlarmDialog& source);
	YieldAlarmDialog& operator=(const YieldAlarmDialog& source);

	void onClear(wxCommandEvent& event);
	void onStop(wxCommandEvent& event);
	void onOK(wxCommandEvent& event);

	enum {
		IdClear = wxID_HIGHEST + 7500,
		IdClearRearm,
		IdStop,
	};

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_YIELD_ALARM_DIALOG_H_
#endif //_CSC_OIC_YIELD_ALARM_DIALOG_H_
