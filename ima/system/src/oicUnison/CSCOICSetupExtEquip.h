#ifndef __CSCOICSetupExtEquip_H__
#define __CSCOICSetupExtEquip_H__

#include <wx/wx.h>

namespace CSC {
namespace OIC {

class CSCOICSetupExtEquip: public wxDialog
{
public:
	CSCOICSetupExtEquip(wxWindow *parent);

private:
	DECLARE_EVENT_TABLE()

	wxSizer* SetupDlg(wxWindow *parent, bool call_fit = TRUE,
		bool set_sizer = TRUE);

	void OnUpdateUI(wxUpdateUIEvent& event);
	void OnInsertObject(wxCommandEvent &event);
	void OnDeleteObject(wxCommandEvent &event);
	void OnInsertEquip(wxCommandEvent &event);
	void OnDeleteEquip(wxCommandEvent &event);
	void OnOptions(wxCommandEvent &event);

	void OnOk(wxCommandEvent &event);
	void OnCancel(wxCommandEvent &event);

	void OnObjectSelected(wxCommandEvent &event);

	void setObjectsFromEVXA();
	bool deleteEquipObjects();
	void setObjectsToEVXA();

	enum {
		ID_TEXT = wxID_HIGHEST + 2000,
		ID_LISTBOX_OBJ,
		ID_LISTBOX_EQUIP,
		ID_BUTTON_INSERT_OBJECT,
		ID_BUTTON_DELETE_OBJECT,
		ID_BUTTON_INSERT_EQUIP,
		ID_BUTTON_DELETE_EQUIP,
		ID_BUTTON_OPTIONS,
		ID_LINE,
	};

	wxListBox* m_lstObjects;
	wxListBox* m_lstEquip;

	wxButton* m_butInsertObject;
	wxButton* m_butDeleteObject;
	wxButton* m_butInsertEquip;
	wxButton* m_butDeleteEquip;
	wxButton* m_butOptions;
};

} // namespace OIC
} // namespace CSC

#endif
