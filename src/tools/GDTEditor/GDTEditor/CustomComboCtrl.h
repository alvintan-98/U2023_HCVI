#pragma once

#include "GDTEditorDefinitions.h"

#include "vector"

#include "wx/combo.h"
#include "wx/listctrl.h"

/*
typedef std::vector<wxString> ItemsCont_t;
typedef ItemsCont_t::iterator ItemsContIter_t;
typedef ItemsCont_t::const_iterator ItemsContConstIter_t;
*/

class CustomComboCtrlPopup : public wxListView, public wxComboPopup
{
public:
	CustomComboCtrlPopup();

	~CustomComboCtrlPopup();

	// Initialize member variables.
	virtual void Init();

	// Create popup control.
	virtual bool Create( wxWindow *a_pParent );

	// Return pointer to the created control.
	virtual wxWindow* GetControl();

	// Translate string into a list selection.
	virtual void SetStringValue( const wxString &a_strValue );

	// Get list selection as a string.
	virtual wxString GetStringValue() const;

	// Process popup action.
	void OnPopup();

	// Do mouse hot-tracking.
	void OnMouseMove( wxMouseEvent &a_Event );

	// On mouse left down, set the value and close the popup.
	void OnMouseDown( wxMouseEvent &WXUNUSED( a_Event ) );

	// Process key events.
	void OnKeyDown( wxKeyEvent &a_Event );

protected:
	int m_iValue;
	int m_iItemHere;

private:
	DECLARE_EVENT_TABLE()
};

class CustomComboCtrl : public wxComboCtrl
{
public:
	// Constructor.
	CustomComboCtrl( wxWindow *a_pParent, wxWindowID a_ID,
					 const wxString &a_strValue = GDT_EMPTY_WX_STRING,
					 const wxPoint &a_Pos = wxDefaultPosition, const wxSize &a_Size = wxDefaultSize,
					 signed int a_Style = wxCB_READONLY, const wxValidator &a_Validator = wxDefaultValidator,
					 const wxString &a_strName = _("comboCtrl") );
	// Destructor.
	~CustomComboCtrl();

	// Appends new item into popup control.
	void AppendItem( const wxString &a_strItem );

	// Sets cursor on control.
	bool SetCursor( const wxCursor &a_Cursor );

	// Process mouse event.
	void OnMouseDown( wxMouseEvent &a_Event );

	// Process key events.
	void OnKeyDown( wxKeyEvent &a_Event );

	// Process focus lost event.
	void OnKillFocus( wxFocusEvent &a_Event );

private:
	CustomComboCtrlPopup *m_pPopupCtrl;
};
