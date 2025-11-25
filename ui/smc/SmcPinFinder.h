#pragma once

#ifndef _WX_VLBOX_H_
	#include <wx/vlbox.h>
#endif

#ifndef __WX__SIZERPROD__
	#include "guibuilder.h"  
#endif

#include <char_pointer.hxx>


/// This is a port of the enVision pin finder
extern int ewPinFinder( wxWindow * parent, wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& pin_expr_string);

extern bool verifySelPin(wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins, wxString& strError);

extern bool pin_is_prefixed(const wxString& name);
extern void cycle_pin_name(wxString& newName, wxString& oldName);
extern void pin_get_base_name(wxString& baseName, const wxString& name);

/// used in conjunction with the UnisonPinFinder dialog and is not intended to be 
/// separately.
class PinFinderListCtrl : public wxVListBox {
	DECLARE_CLASS(PinFinderListCtrl)
	DECLARE_EVENT_TABLE()

	wxArrayString _items; // this is the list's virtaul list

protected:

public:

	// ctor, dtors
	PinFinderListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,
					  const wxString& name, wxArrayString& listItems );///< constructor
	virtual ~PinFinderListCtrl(){};	///< destructor

	/// helper functions

	// set the controls' current to wxNOT_FOUND. needed to get repeat selections.
	void ClearCurrent(); 

	/// replace list's internal string with a copy of listItems.
	void SetItemList(wxArrayString& listItems);

#ifdef UNUSED_SMC_CODE
	/// replace list's internal string with a copy of listItems.
	void GetItemList(wxArrayString* listItems);
#endif // UNUSED_SMC_CODE

	/// replace an individual string with a copy of listItem
	void ReplaceItemString(signed int item, wxString& listItem);

	/// given a starting index, search the internal string list for itemString
	/// returns items' index if found, else wxNOT_FOUND
	int FindItem(int startRow, const wxString& itemString);

	/// given an index into the internal string list, return the string at that position.
	/// otherwise, return wxEmptyString
	wxString GetItem(size_t item);

	/// Draw the foreground of the item 
    /// 32_to_64_porting.
	virtual void OnDrawItem(wxDC&, const wxRect&, size_t) const;

	/// Draw the background of the item
	virtual void OnDrawBackground(wxDC& dc, const wxRect& rect, size_t n) const;

	/// return the height of the font in the control's default visual
    /// 32_to_64_porting.
	virtual wxCoord OnMeasureItem(size_t) const;

	/// event handlers
	void OnContextMenu(wxContextMenuEvent& event);
};

class UnisonPinFinder : public wxDialog {
	DECLARE_CLASS(UnisonPinFinder)
	DECLARE_EVENT_TABLE()

	char_pointer *m_pin_info_ptr; // used to determine the selection text string

	bool m_completedInit; // in the event that we attempted to initialize when not allowed, this will be false

	wxTextCtrl * m_pfSelectionText; 
	wxChoice   * m_pfAdapterBoardChoice;
	PinFinderListCtrl * m_pfGroupsList;
	PinFinderListCtrl * m_pfPinsList;

protected:
	/// get the list of pins out of the adapter board provided
	void getPinList(wxArrayString& pinList, const wxString& abname);
	/// get the list of all the pin group objects
	void getPinGroupList(wxArrayString& pinGroupList);
	/// copies this name into the appropriate position in the list
	void rename_list_item(wxString& name);

/**
 * renames a given pin or pin group to the selected value in the list
 * widgets and unhighlight this  * value then update the char_pointer
 * list by deleting this * value.  The selected pin expression in the
 * char_pointer  * list will then be displayed in the text field of the
 * dialog box.
 */ 
	void delete_pin1(wxString& name);

/**
 * renames a given pin or pin group to the selected value in the list 
 * widgets and then update the char_pointer list with this new value.  
 * The selected pin expression in the char_pointer list will then be 
 * displayed in the text field of the dialog box.
 */
	void add_pin1(wxString& name);
	/// determines the next state for this name and then calls set_pin_name
	void toggle_item(wxString& oldpinname);
	/// either adds or deletes the pin from the "selected" list depending upon its name
	void set_pin_name(wxString& newpinname);

public:
	UnisonPinFinder(wxWindow *parent, wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins);
	virtual ~UnisonPinFinder();

	/// call before trying to display in case the creation wasn't successful
	bool IsReady() {return m_completedInit;}
	/// returns the text that is in the selection text field
	wxString GetSelectionText();
	/// handler for the pop-up menu
	void OnCommand ( wxCommandEvent& event);
	/// user changed the adapterboard selection
	void OnChoiceChanged(wxCommandEvent& event);
	/// user has selected something in the pin list
	void OnSelectPin(wxCommandEvent& event);
	/// user has pressed the ENTER/CR with in the text control.
	void OnTextEnter(wxCommandEvent& event);

public:
#ifdef UNUSED_SMC_CODE
	void GetPinList(wxArrayString* arrPinList);
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
	void GetPinGroupList(wxString* pinGroupsList);
#endif // UNUSED_SMC_CODE

private:
	void GetPinTerms(wxArrayString& arrSelPins, wxString& strSelPin);

private:
	wxString m_strSlotPinGrp;
	wxArrayString m_arrSlotPins;
};


