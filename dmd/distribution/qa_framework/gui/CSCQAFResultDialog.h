#ifndef _CSCQAFRESULTDIALOG_H_

#include <wx/wx.h>
#include <wx/dialog.h>
#include <wx/filename.h>

//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------

// ResultDialog
//
// Dialog from Result->Tool for Link, make and dsc
class ResultDialog: public wxDialog {
public:

    ResultDialog(): wxDialog() {}

    ResultDialog ( wxWindow *parent, wxWindowID id, const wxString &title, 
		  const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
		  long style = wxDEFAULT_DIALOG_STYLE);

protected:
    wxTextCtrl*                 m_qafBaseTextCtrl;
    wxButton*			m_qafBaseBrowseButton;
    wxComboBox*                 m_qafDefComboBox;
    wxButton*			m_qafDefNewButton;
    wxButton*			m_qafNewGroupButton;

private:
    void onClose( wxCommandEvent &event );
    void OnQafBaseTextChange(wxCommandEvent &event);
    void OnQafBaseBrowse( wxCommandEvent &event );
    void OnQafNewDef( wxCommandEvent &event );
    void OnNewResult( wxCommandEvent &event );
    void OnNewGroup( wxCommandEvent &event );
    void OnMergeResults(wxCommandEvent &event);
 
    enum result
      {
	RESULT_CLOSE_ID = 18500,
	RESULT_NEW_ID,
	RESULT_MERGE_ID,
	RESULT_GROUP_ID,
	QAF_BASE_FILE_ID,
	QAF_BASE_BROWSE_ID,
	QAF_DEF_COMBO_ID,
      };

    DECLARE_EVENT_TABLE()
};

#define _CSCQAFRESULTDIALOG_H_
#endif // _CSCQAFRESULTDIALOG_H_


