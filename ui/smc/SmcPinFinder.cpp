#include "SmcPinFinder.h"

#ifndef _WX_FILEDLG_H_BASE
	#include <wx/filedlg.h>
#endif
#ifndef DEVICE_HXX
	#include <Device.hxx>
#endif
#ifndef EWOBJECTFINDER_H
	#include <ewObjectFinder.h>
#endif
#ifndef MULTILINETEXTDIALOG_H
#endif

#include <ev_motif_common.hxx>

#include "SmcGuiIDs.h"
using namespace SMC;

/// safely at a breakpoint (source or unison) or system state is EV_TP_READY
extern bool UnisonCanAccessSharedMemory() {return true;};


const char* ev_GetLibraryRevision(); // not in any header file

/******************************************************************************
 * pin_get_base_name                                                      *
 *                                                                            *
 * This frequently-used snippet has been factored out from code in this file. *
 ******************************************************************************/
void pin_get_base_name(wxString& baseName, const wxString& name)
{
	// get all characters after the first occurence of ch
	// (returns empty string if ch not found)
	baseName = name.AfterFirst(' ');
	if (baseName.IsEmpty()) {
		baseName = name;
	}
}

/***************************************************************************
 * pin_is_prefixed                                                     *
 *                                                                         *
 * This frequently-used test has been factored out from code in this file. *
 ***************************************************************************/
bool pin_is_prefixed(const wxString& name)
{
	return !name.IsEmpty() && ((name[0] == '+') || (name[0] == '-'));
}

/************************************************************************
 *                                                                      *
 * cycle_pin_name                                                 *
 *                                                                      *
 * Get the next name in the pin selection cycle:                        *
 *                                                                      *
 *   current     next                                                   *
 *   =======    =====                                                   *
 *     foo      + foo                                                   *
 *     + foo    - foo                                                   *
 *     - foo    foo                                                     *
 *                                                                      *
 ************************************************************************/
void cycle_pin_name(wxString& newName, wxString& oldName)
{
	if (oldName.IsEmpty()) {
		return;
	}
	wxString baseName;
	pin_get_base_name(baseName, oldName);
	if (oldName[0] == '+') {
		newName.sprintf("- %s", baseName.c_str());
	} else if (oldName[0] == '-') {
		newName = baseName;
	} else {
		newName.sprintf("+ %s", baseName.c_str());
	}

}

/// does not support Apply
int ewPinFinder( wxWindow * parent, wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& pin_expr_string) 
{
	// create the dialog from UnisonPinFinder subclass
	UnisonPinFinder dlg( parent, strSlotPinGrp, arrSlotPins, pin_expr_string);

	int answer = wxID_CANCEL;
	if (dlg.IsReady()) {
		answer = dlg.ShowModal();
		if (answer  == wxID_OK ) {
			pin_expr_string = dlg.GetSelectionText();
		}
	}

	return answer;  
}

bool verifySelPin(wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins, wxString& strError)
{
	wxString str = strSelPins;
	wxString strPin;

	str.Trim(false);
	str.Trim();

	for(;;) {
		int ind = str.Find('+');
		int indMinus = str.Find('-');
		if(ind==wxNOT_FOUND && indMinus==wxNOT_FOUND)
		{
			if( str!=strSlotPinGrp && arrSlotPins.Index(str)==wxNOT_FOUND)
			{
				strError = str;
				return false;
			}
			break;
		}
		else
		{
			ind = (     ind==wxNOT_FOUND ? indMinus : 
				  (indMinus==wxNOT_FOUND ? ind : 
				    (     ind < indMinus ? ind : indMinus)));


			strPin = str.Left(ind);
			strPin.Trim();

			if(strPin.IsEmpty())
			{
				if(str[ind] == '-')
				{
					strError = str;
					return false;
				}
			}
			else
			{
				if( strPin!=strSlotPinGrp && arrSlotPins.Index(strPin)==wxNOT_FOUND)
				{
					strError = strPin;
					return false;
				}
				strPin.Empty();
			}

			str = str.Mid(ind+1);
			str.Trim(false);
		}
	}
	return true;
}
/////////////////////////////////////////////////////////////////////////////////
////////////////////     U N I S O N   P I N   F I N D E R      /////////////////
/////////////////////////////////////////////////////////////////////////////////
// 
IMPLEMENT_CLASS ( UnisonPinFinder, wxDialog )

BEGIN_EVENT_TABLE(UnisonPinFinder, wxDialog )
EVT_MENU_RANGE (IDE_PINFINDER_FIRST, IDE_PINFINDER_LAST, UnisonPinFinder::OnCommand )
END_EVENT_TABLE()

#define LARGE_STRING 8192  

UnisonPinFinder::UnisonPinFinder(wxWindow* parent, wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins)
: wxDialog(parent, wxID_ANY, wxT("Pin Finder"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),
m_completedInit(false), m_pfAdapterBoardChoice(NULL), m_pfGroupsList(NULL), m_pfPinsList(NULL), m_pin_info_ptr(NULL),
m_strSlotPinGrp(strSlotPinGrp), m_arrSlotPins(arrSlotPins)
{
	bool bAppend = false;

	wxArrayString adapterChoices;
	m_pin_info_ptr = new char_pointer();
	wxArrayString tmpArray;
	wxString abname;
	{
		SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if (UnisonCanAccessSharedMemory() && tryShmLock ) { // is the semaphore avaliable?
			// fill in the names of the adapter boards
			ewObjectNames (adapterChoices, EV_LOADBOARD );

			Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
			if (lb && lb->GetName()) {
				abname = lb->GetName();
			}
		}
	}

	wxGuiBuilder gbf(
					"   V{ "
					"     %w>"
					"     H{$1+,1 }+  "
					"     H{%w>"
					"       'Pin Groups'+,1 'Pins'+,1}+"
					"     H{%w>"
					"        $2+,1:pfGroupsList $3+,1:pfPinsList }+,1	    "
					"     'Selected Pin Expression:'+         "
					"      [------------]+:pfSelectionText"
					"  	   H{ [_CANCEL_]:pfCancelButton[_APPLY_]:pfApplyButton [_OK_]:pfOkButton}	"
					"   }+,1																                                          "
					);

	m_pfAdapterBoardChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, adapterChoices, 
										  0, wxDefaultValidator, wxT("pfAdapterBoardChoice"));
	m_pfAdapterBoardChoice->Connect(m_pfAdapterBoardChoice->GetId(), wxEVT_COMMAND_CHOICE_SELECTED, 
									wxCommandEventHandler (UnisonPinFinder::OnChoiceChanged), NULL, this );

	m_pfAdapterBoardChoice->SetStringSelection(abname);


	getPinGroupList(tmpArray);
	m_pfGroupsList = new PinFinderListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
											 wxLC_REPORT | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN,  
											 wxString(wxT("pfGroupsList")), tmpArray); 
	m_pfGroupsList->Connect(m_pfGroupsList->GetId(), wxEVT_COMMAND_LISTBOX_SELECTED, 
							wxCommandEventHandler (UnisonPinFinder::OnSelectPin), NULL, this );

	getPinList(tmpArray, abname);
	m_pfPinsList = new PinFinderListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
										   wxLC_REPORT | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN,  
										   wxString(wxT("pfPinsList")), tmpArray); 
	m_pfPinsList->Connect(m_pfPinsList->GetId(), wxEVT_COMMAND_LISTBOX_SELECTED, 
						  wxCommandEventHandler (UnisonPinFinder::OnSelectPin), NULL, this );

	gbf << wxGbWindowStub( 1, m_pfAdapterBoardChoice );	 // Subsitute in the combo widget
	gbf << wxGbWindowStub( 2, m_pfGroupsList );	 // Subsitute in the object list
	gbf << wxGbWindowStub( 3, m_pfPinsList );  // Subsitute in the object list
	gbf << wxGbTextCtrl(wxT("pfSelectionText"), &m_pfSelectionText, wxID_ANY);
	if ( gbf.Build(this, wxID_ANY)) {
		SetSizer(gbf.GetSizer());
		SetMinSize ( wxSize(555,485) );	// dlg->GetClientSize() );
		Centre();
	}
	m_completedInit = true;

	if (m_pfSelectionText) {
		m_pfSelectionText->SetWindowStyle(wxTE_PROCESS_ENTER);
		m_pfSelectionText->Connect(m_pfSelectionText->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
								   wxCommandEventHandler(UnisonPinFinder::OnTextEnter), NULL, this);
	}
	if (!bAppend) {
		wxButton * appendButton = (wxButton*)FindWindowById(wxID_APPLY, this);
		if (appendButton && appendButton->IsKindOf(CLASSINFO(wxButton))) {
			appendButton->Enable(false);
		}
	}

	wxArrayString arrSelPins;
	GetPinTerms(arrSelPins, strSelPins);
	for (int index = 0; index < arrSelPins.GetCount(); index++) {
		add_pin1(arrSelPins[index]);
	}
}

UnisonPinFinder::~UnisonPinFinder()
{
	if (m_pin_info_ptr) {
		delete m_pin_info_ptr;
		m_pin_info_ptr = NULL;
	}
}

/// returns the text that is in the selection text field
wxString UnisonPinFinder::GetSelectionText()
{
	if (m_pfSelectionText) {
		return m_pfSelectionText->GetValue();
	}
	return wxEmptyString;
}

/// handler for the pop-up menu
void UnisonPinFinder::OnCommand(wxCommandEvent& event)
{
	// caveat:
	// 
	// this is legacy behavior and may be reassessed in some future project. In which
	// case you might need to modify the motif version
	// 
	if (!UnisonCanAccessSharedMemory()) {
		return;
	}
	SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	switch (event.GetId()) {
	case IDE_PINFINDER_SELECT_ALL :
		{
			// the pins list only, walk and "select" each possible pin
			// get the selected load board
			if (tryShmLock) {	// is the semaphore avaliable?
				wxArrayString pinList;
				wxString abname = m_pfAdapterBoardChoice->GetStringSelection();
				getPinList(pinList, abname);
				int num_pins = pinList.GetCount();
				for (int ii = 0; ii < num_pins; ii++) {
					wxString selectedPin = wxString("+ ") + pinList[ii];
					set_pin_name(selectedPin);
				}
				m_pfPinsList->RefreshAll();
			}
		}
		break;
	case IDE_PINFINDER_INVERT :
		{
			// note legacy behavior cycles the states for all currently selected groups 
			// once the group is no longer selected, it stops cycling.
			// 
			// additionally, cycle for ALL pins regardless whether they are selected or not

			int num_groups = m_pfGroupsList->GetItemCount();
			for (int gg = 0; gg < num_groups; gg++) {
				wxString itemString = m_pfGroupsList->GetItem(gg);
				if (pin_is_prefixed(itemString)) { // only those already selected
					toggle_item(itemString);
				}
			}

			int num_pins = m_pfPinsList->GetItemCount();
			for (int ii = 0; ii < num_pins; ii++) {
				// note that in the pins list, we take all comers
				wxString itemString = m_pfPinsList->GetItem(ii);
				toggle_item(itemString);
			}

			m_pfPinsList->RefreshAll();
			m_pfGroupsList->RefreshAll();
		}   
		break;
	case IDE_PINFINDER_CLEAR :
		{
			// note legacy behavior cycles the states for all currently selected groups 
			// once the group is no longer selected, it stops cycling.
			// 
			// additionally, cycle for ALL pins regardless whether they are selected or not
			if (tryShmLock) {	// is the semaphore avaliable?
				// reset the groups
				wxArrayString tmpArray;
				getPinGroupList(tmpArray);
				int num_groups = tmpArray.GetCount();
				for (int gg = 0; gg < num_groups; gg++) {
					set_pin_name(tmpArray[gg]);
				}

				// reset the pins
				wxString abname = m_pfAdapterBoardChoice->GetStringSelection();
				getPinList(tmpArray, abname);
				int num_pins = tmpArray.GetCount();
				for (int ii = 0; ii < num_pins; ii++) {
					set_pin_name(tmpArray[ii]);
				}
				m_pfPinsList->RefreshAll();
				m_pfGroupsList->RefreshAll();
			}
		}
		break;
	}

}
/// user changed the adapterboard selection
void UnisonPinFinder::OnChoiceChanged(wxCommandEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if (eventobject && m_pfAdapterBoardChoice && 
		eventobject->IsKindOf(CLASSINFO(wxChoice)) 
		&& eventobject->GetId() == m_pfAdapterBoardChoice->GetId()
		&& m_pfPinsList) {
		if ( !UnisonCanAccessSharedMemory() ) {
			return;
		}


		wxArrayString pinList;

		// get the selected load board
		wxString abname = event.GetString();
		getPinList(pinList, abname);

		m_pfPinsList->SetItemList(pinList);
		m_pfPinsList->Refresh();
	}
}

/************************************************************************
 *  function : toggle_item                                              * 
 *  Purpose:   This function will toggle a pin from '+' to '-' to delete*
 *             from each of the list widgets.                           *
 ************************************************************************/
void UnisonPinFinder::toggle_item(wxString& oldpinname)
{
	wxString newpinname;
	// wxLogMessage (wxT("wx_toggle_item (%s)"), oldpinname.c_str() );

	cycle_pin_name(newpinname, oldpinname); 
	set_pin_name(newpinname);
}
/************************************************************************
 *  function : set_pin_name                                             * 
 *  Purpose:   This function sets the pin to the new state              *
 ************************************************************************/
void UnisonPinFinder::set_pin_name(wxString& newpinname)
{
	if (pin_is_prefixed(newpinname)) {
		add_pin1(newpinname);
	} else {
		delete_pin1(newpinname);
	}
}

// these are the 3 different states that the pin can be in
#define NUM_PIN_NAME_VARIANTS 3
/***************************************************************************
 *  function : rename_list_item                                            * 
 *  Purpose:   This function will rename a given pin or pin group to the   *
 *             selected value in the list widgets.                         *
 *                                                                         *
 * This was originally written in motif. However, in wx, this is a virtual *
 * list. This means that the change needs to made to the wxArrayString not *
 * to the items in the list control.                                       *
 *                                                                         *
 ***************************************************************************/
void UnisonPinFinder::rename_list_item(wxString& name)
{
	wxString tmppinname = name;
	wxString nextpinname;
	PinFinderListCtrl *wgt[2];

	wgt[0] = m_pfGroupsList;
	wgt[1] = m_pfPinsList;

	// try each flavor of the string on each list: '+','-',''
	for (int variant = 0; variant < NUM_PIN_NAME_VARIANTS; ++variant) {
		for (int ww = 0; ww < 2; ++ww) {
			signed int item = wgt[ww]->FindItem(0, tmppinname);
			if (item != wxNOT_FOUND) {
				/// change the string in the controls internal storage
				wgt[ww]->ReplaceItemString(item, name);
				return;
			}
		}
		cycle_pin_name(nextpinname, tmppinname);
		tmppinname = nextpinname;
	}
}

/************************************************************************
 *  function : add_pin1                                                 * 
 *  Purpose:   This function will rename a given pin or pin group to the*
 *             selected value in the list widgets and then update the   *
 *             char_pointer list with this new value.  The selected pin *
 *             expression in the char_pointer list will then be         *
 *             displayed in the text field of the dialog box.           *
 ************************************************************************/
void UnisonPinFinder::add_pin1(wxString& name)
{
	wxString pinname;
	wxString pinfromlist;
	wxString tmpBuffer;

	rename_list_item(name);
	pin_get_base_name(pinname, name); 

	for (int ii=0; ii<m_pin_info_ptr->get_non_null(); ii++) {
		pin_get_base_name(pinfromlist, wxString(m_pin_info_ptr->get_string(ii))); 

		// if the 2 base names match
		if (pinname.Cmp(pinfromlist) == 0) {
			// then set this string to the modified string
			m_pin_info_ptr->set_string( ii, (char*)name.c_str() );
			// traverse the list of stored pin strings making 1 string
			tmpBuffer.sprintf(wxT("%s"), EV_NS(m_pin_info_ptr->print()));
			// set that as our string buffer
			m_pfSelectionText->SetValue(tmpBuffer);
			return;
		}
	}

	// in the event that our selected string storage doesn't conatin this string (also if empty)
	// then insert it into the pin storage container
	m_pin_info_ptr->insert_string( m_pin_info_ptr->get_non_null(), (char*)name.c_str());
	m_pin_info_ptr->compress_pins();
	// traverse the list of stored pin strings making 1 string
	tmpBuffer.sprintf(wxT("%s"), EV_NS(m_pin_info_ptr->print()));
	// set that as our string buffer
	m_pfSelectionText->SetValue(tmpBuffer);
}

/************************************************************************
 *  function : delete_pin1                                          * 
 *  Purpose:   This function will rename a given pin or pin group to the*
 *             selected value in the list widgets and unhighlight this  *
 *             value then update the char_pointer list by deleting this *
 *             value.  The selected pin expression in the char_pointer  *
 *             list will then be displayed in the text field of the     *
 *             dialog box.                                              *
 ************************************************************************/
void UnisonPinFinder::delete_pin1(wxString& name)
{
	wxString pinfromlist;
	wxString tmpBuffer;
	// wxLogMessage(wxT("delete_pin1 (%s), m_pin_info_ptr = 0x%X"), name.c_str(), (int)m_pin_info_ptr );

	rename_list_item(name);
	for (int ii=0; ii<m_pin_info_ptr->get_non_null(); ii++) {
		pin_get_base_name(pinfromlist, m_pin_info_ptr->get_string(ii));	// 115513 AE 12-06-07
		if (pinfromlist.Cmp(name) == 0) {
			m_pin_info_ptr->set_string( ii, (char*)NULL );
			break;
		}
	}
	m_pin_info_ptr->compress_pins();
	// traverse the list of stored pin strings making 1 string
	tmpBuffer.sprintf(wxT("%s"), EV_NS(m_pin_info_ptr->print()));
	// set that as our string buffer
	m_pfSelectionText->SetValue(tmpBuffer);
}


void UnisonPinFinder::OnSelectPin(wxCommandEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if (eventobject && eventobject->IsKindOf(CLASSINFO(PinFinderListCtrl))) {
		PinFinderListCtrl* pflist = (PinFinderListCtrl*)eventobject;

		int index = event.GetInt();
		wxString itemString = pflist->GetItem(index);
		toggle_item(itemString);
		pflist->DeselectAll();
		pflist->ClearCurrent();
		Refresh();
	}
}

void UnisonPinFinder::OnTextEnter(wxCommandEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if (eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl))) {
		// just tell the dialog to close, nothing else needs to be done here
		EndModal(wxID_OK);
	}
}


void UnisonPinFinder::getPinList(wxArrayString& pinList, const wxString& abname)
{

	pinList.Empty();
	pinList = m_arrSlotPins;
}

void UnisonPinFinder::getPinGroupList(wxArrayString& pinGroupsList)
{
	pinGroupsList.Empty();
	pinGroupsList.Add(m_strSlotPinGrp);
}

#ifdef UNUSED_SMC_CODE
void UnisonPinFinder::GetPinList(wxArrayString* arrPinList)
{
	m_pfPinsList->GetItemList(arrPinList);
}
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
void UnisonPinFinder::GetPinGroupList(wxString* pinGroupsList)
{
	wxArrayString* listItems;
	m_pfGroupsList->GetItemList(listItems);
	*pinGroupsList = (*listItems)[0];

}
#endif // UNUSED_SMC_CODE

void UnisonPinFinder::GetPinTerms(wxArrayString& arrSelPins, wxString& strSelPin)
{
	const wxChar* tmp = strSelPin.c_str();
	int len  = strSelPin.Len();
	wxChar* start = 0;
	wxString sign('+'); 
	wxChar* p;

	for(p = (wxChar*) tmp; p < tmp + len; p++) {
		if(*p=='+' || *p=='-') {
			if(start){ 
				arrSelPins.Add(sign + " " + wxString(start, p-start));
				start = 0;
			}
			sign = *p;
		}
		else if(!start)
			start = p;
	}
	if(start) 
		arrSelPins.Add(sign + " " + wxString(start, p-start));
}
///////////////////////////////////////////////////////////////////
//////////////    P I N    F I N D E R   L I S T     //////////////
///////////////////////////////////////////////////////////////////

IMPLEMENT_CLASS( PinFinderListCtrl, wxVListBox )
BEGIN_EVENT_TABLE ( PinFinderListCtrl, wxVListBox )
//EVT_LIST_ITEM_ACTIVATED( wxID_ANY,    PinFinderListCtrl::OnListDClick) 
EVT_CONTEXT_MENU( PinFinderListCtrl::OnContextMenu)
END_EVENT_TABLE ()



PinFinderListCtrl::PinFinderListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,
									 const wxSize& size,signed int style, const wxString& name, wxArrayString& listItems ) 
: wxVListBox (parent, id, pos, size, style, name)
{
	_items = listItems;
	SetItemCount(_items.GetCount());
}

void PinFinderListCtrl::OnContextMenu(wxContextMenuEvent& event)
{
	wxMenu menu(wxT("Pin Selection Options"));
	/*wxMenuItem* item =*/ menu.Append( IDE_PINFINDER_SELECT_ALL, _T("Select All"));
	/*item =*/ menu.Append( IDE_PINFINDER_INVERT, _T("Invert Selections"));
	/*item =*/ menu.Append( IDE_PINFINDER_CLEAR, _T("Clear"));

	wxPoint point = event.GetPosition();
	// If from keyboard
	if (point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	} else {
		point = ScreenToClient(point);
	}

	PopupMenu(&menu, point.x, point.y);
	event.Skip(true);
}

/// total replacement. note that the pin char_pointer is not updated with this.
void PinFinderListCtrl::SetItemList(wxArrayString& listItems)
{
	_items = listItems;
	SetItemCount(_items.GetCount());
}

#ifdef UNUSED_SMC_CODE
/// total replacement. note that the pin char_pointer is not updated with this.
void PinFinderListCtrl::GetItemList(wxArrayString* listItems)
{
	*listItems = _items;
}
#endif // UNUSED_SMC_CODE

void PinFinderListCtrl::ReplaceItemString(signed int item, wxString& listItem)
{
	if (item >= 0 && item < _items.GetCount()) {
		_items[item] = listItem;
	}
}
/// we need to be able to clear the current "cell" so that additional clicks to the same item
/// will work as expected
void PinFinderListCtrl::ClearCurrent()
{
	DoSetCurrent(wxNOT_FOUND);
}
int PinFinderListCtrl::FindItem(int startRow, const wxString& itemString)
{
	for (int item = startRow; item < _items.GetCount(); item++) {
		if (_items[item].Cmp(itemString) == 0) {
			return item;
		}
	}
	return wxNOT_FOUND;
}

void PinFinderListCtrl::OnDrawBackground(wxDC& dc, const wxRect& rect, size_t item) const
{
	PinFinderListCtrl* non_const_this = (PinFinderListCtrl*)this;

	wxColour selectionBackground = non_const_this->GetSelectionBackground();

	// I promise not to modify the string!
	wxString itemString = non_const_this->GetItem(item);
	if (!itemString.IsEmpty()) {
		if (pin_is_prefixed(itemString)) {
			dc.SetBrush(wxBrush(selectionBackground, wxSOLID));
			dc.SetPen(wxPen(selectionBackground));
		} else {
			wxVisualAttributes attr = non_const_this->GetClassDefaultAttributes();
			wxColor background = attr.colBg.IsOk()?attr.colBg : *wxWHITE;
			dc.SetBrush(wxBrush(background, wxSOLID));
			dc.SetPen(*wxWHITE_PEN);
		}
		dc.DrawRectangle(rect);
	}
}

// 32_to_64_porting.
void PinFinderListCtrl::OnDrawItem(wxDC& dc, const wxRect& rect, size_t item) const
{
	PinFinderListCtrl* non_const_this = (PinFinderListCtrl*)this;

	// I promise not to modify the string!
	wxString itemString = non_const_this->GetItem(item);
	if (!itemString.IsEmpty()) {
		if (pin_is_prefixed(itemString)) {
			dc.SetBrush(*wxTRANSPARENT_BRUSH);
			dc.SetPen(*wxWHITE_PEN);
			dc.SetTextForeground(*wxWHITE);
		} else {
			dc.SetBrush(*wxTRANSPARENT_BRUSH);
			dc.SetPen(*wxBLACK_PEN);
			dc.SetTextForeground(*wxBLACK);
		}
		dc.DrawLabel(itemString, rect);
	}
}
// 32_to_64_porting.
wxCoord PinFinderListCtrl::OnMeasureItem(size_t) const
{
	wxVisualAttributes vAttr = GetDefaultAttributes();
	wxCoord height = vAttr.font.GetPixelSize().GetHeight();
	// wxLogMessage(wxT("PinFinderListCtrl::OnMeasureItem height is: %d\n"), height);
	return height;
}

wxString PinFinderListCtrl::GetItem(size_t item)
{
	if ( item < 0 || item >= _items.GetCount())	return(wxEmptyString);
	return _items[item];
}


