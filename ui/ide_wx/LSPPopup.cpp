#include "LSPPopup.h"
#include "LSPIcons.h"
#include "LSPGuiImpl.h"
#include <wx/log.h> 
#include <wx/imaglist.h>
#include <wx/icon.h>
#include <wx/display.h>
#include <wx/recguard.h>
#include <wx/tokenzr.h>
#include <wx/timer.h>
#include <wx/tipwin.h>
#include <gtk/gtk.h>

#include <iostream>
#include <fstream>

#include <vector>

#define show_rect_info(x) wxMessageBox(wxString::Format("%dx%d %d-%d", x.GetX(), x.GetY(), x.GetWidth(), x.GetHeight()));
#define show_sz_info(sz) wxMessageBox(wxString::Format("%dx%d", sz.GetWidth(), sz.GetHeight()));

// This function used to convert element type(LM_MEMB_PUBLIC_FUNC) to image type(IMG_PUBLIC_FUNCTION).
int ElemTypeToImageType(int elemType);
using namespace stgcore::LSP;

/********************************************************************
*						List Box widget								*
********************************************************************/

// GPListBox event table declaration
BEGIN_EVENT_TABLE (GPListBox, wxListView)
	EVT_MOUSE_EVENTS (GPListBox::OnMouseMotion)
END_EVENT_TABLE()

// Constructor
GPListBox::GPListBox(wxWindow* parent, wxWindowID id,
					 const wxPoint& pos, const wxSize& size,
					 signed int style)
	: wxListView(parent, id, pos, size, style)
{
	int lineHeight = GetRowHeight();
	SetMinSize(wxSize(150, 4 * lineHeight /*4 lines*/));
	InsertColumn(0,"",wxLIST_FORMAT_LEFT);

	// WARNING: Do not delete *icons, because parent takes ownership!
	wxImageList *icons = new wxImageList(16,16);

	GpIcIndex[IMG_CLASS]				= icons->Add(wxMEMORY_BITMAP(classPublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_STRUCT]				= icons->Add(wxMEMORY_BITMAP(structPublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_ENUM]					= icons->Add(wxMEMORY_BITMAP(enumPublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_MACROS]				= icons->Add(wxMEMORY_BITMAP(macroPublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_TEMPLATE]				= icons->Add(wxMEMORY_BITMAP(templatePublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_TYPEDEF]				= icons->Add(wxMEMORY_BITMAP(typedefPublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_FUNCTION]				= icons->Add(wxMEMORY_BITMAP(methodPublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_VARIABLE]				= icons->Add(wxMEMORY_BITMAP(variablePublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_NAMESPACE]			= icons->Add(wxMEMORY_BITMAP(namespacePublic),wxColor(*wxWHITE));

	GpIcIndex[IMG_UNKNOWN]				= icons->Add(wxMEMORY_BITMAP(unknown),wxColor(*wxWHITE));

	GpIcIndex[IMG_PUBLIC_FUNCTION]		= icons->Add(wxMEMORY_BITMAP(methodPublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_PRIVATE_FUNCTION]		= icons->Add(wxMEMORY_BITMAP(methodPrivate),wxColor(*wxWHITE));
	GpIcIndex[IMG_PROTECTED_FUNCTION]	= icons->Add(wxMEMORY_BITMAP(methodProtected),wxColor(*wxWHITE));

	GpIcIndex[IMG_PUBLIC_VARIABLE]		= icons->Add(wxMEMORY_BITMAP(variablePublic),wxColor(*wxWHITE));
	GpIcIndex[IMG_PRIVATE_VARIABLE]		= icons->Add(wxMEMORY_BITMAP(variablePrivate),wxColor(*wxWHITE));
	GpIcIndex[IMG_PROTECTED_VARIABLE]	= icons->Add(wxMEMORY_BITMAP(variableProtected),wxColor(*wxWHITE));

	if(icons->GetImageCount() != 0){
		AssignImageList(icons, wxIMAGE_LIST_SMALL);
	}

	m_customRenderer = new GPRenderer();
	m_oldRenderer = NULL;
}

// Virtual destructor definition
GPListBox::~GPListBox(){
	wxRendererNative::Set(m_oldRenderer);
	if(m_customRenderer != NULL){
		delete m_customRenderer;
	}

	// Clearing Icon Index map, manually.
	GpIcIndex.clear();
}

// Get list row height, this function work even if no item insrted to the list
int GPListBox::GetRowHeight(){
	int rowHeight = 16 + GetItemSpacing().y;
	wxRect rect;
	if(GetItemRect(0,rect)){
		rowHeight = rect.GetHeight();
	}
	return rowHeight;
}

// Mouse left button down behaviour
void GPListBox::OnMouseMotion(wxMouseEvent &event){

	bool skip = true;

	if(event.Leaving()){
		GetParent()->CaptureMouse();
		skip = false;
	}else if(event.ButtonUp(wxMOUSE_BTN_LEFT)){
		wxRect rect = GetScreenRect();
		wxPoint pnt = ClientToScreen(event.GetPosition());
		if( (!rect.Contains(pnt)) ){
			GetParent()->CaptureMouse();
			skip = false;
		}
	}
	else if(event.ButtonDClick(wxMOUSE_BTN_LEFT)){
		((GPPopupListWindow*)GetParent())->GuiInitiateCompletion();
	}
	else if(event.ButtonDown(wxMOUSE_BTN_LEFT)){
		switch(wxControl::HitTest(event.GetPosition().x, event.GetPosition().y)){
			case wxHT_WINDOW_INSIDE:{
				signed int item = FindItem(0,event.GetPosition(),1);
				if(item >= 0){
					SelectItem(item);
				}
				skip = false;
				break;
			}
			default:{
				break;
			}
		}
		//}else if(event.Moving()){
		//((GPPopupListWindow*)GetParent())->StartToolTipTimer();
	}

	event.Skip(skip);
}

bool GPListBox::SelectItem(signed int index){
	bool ret = SetItemState(index, wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED, wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED);
	((GPPopupListWindow*)GetParent())->StartKbdToolTipTimer();
	return ret;
}

bool GPListBox::UnSelect(signed int index){
	bool ret = SetItemState(index, 0, wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED);
	return ret;
}

bool GPListBox::Show(bool show){
	if(show)
	{
		m_oldRenderer = wxRendererNative::Set(m_customRenderer);
	}
	else
	{
		wxRendererNative::Set(m_oldRenderer);
	}
	bool ret = wxListView::Show(show);
	return ret;

}

void GPListBox::SetScrollbar(int orient, int pos, int thumbSz, int range, bool refresh){
	wxListView::SetScrollbar(orient, 0, 5, 10, refresh);
}


/********************************************************************
*					End of List Box widget							*
********************************************************************/
/********************************************************************
*					ToolTip Window Class							*
********************************************************************/

GPToolTipWindow::GPToolTipWindow(wxWindow *parent, GuiImpl *gui, const wxString &tip, const wxPoint &pref_pos,
	const wxPoint &alt_pos, const wxColor &bgColor, const wxColor &fgColor) :
	wxPopupWindow(parent)
{
	wxDisplay currentDisplay(wxDisplay::GetFromPoint(pref_pos));
	wxRect  screenRect = currentDisplay.GetClientArea();
	//int maxWidth    = -1;
	int maxWidth    = screenRect.GetWidth() + screenRect.GetX() - 2 /* border = 1px */  - pref_pos.x;//  is a total border
	int maxWidthAlt = -1;
	if(alt_pos != wxDefaultPosition){
		maxWidthAlt = /*screenRect.GetWidth() +*/ screenRect.GetX() - 2 /* border = 1px */  + alt_pos.x;//  is a total border
	}

	int maxHeight    = screenRect.GetHeight() + screenRect.GetY() - 2 /* border = 1px */  - pref_pos.y;//  is a total border
	int maxHeightAlt = -1;
	if(alt_pos != wxDefaultPosition){
		maxHeightAlt = /*screenRect.GetHeight() +*/ - screenRect.GetY() - 2 /* border = 1px */  + alt_pos.y;//  is a total border
	}

	m_tip = new GPTextCtrl(this, wxID_ANY, "", wxPoint(0,0), wxDefaultSize, wxBORDER_SIMPLE | wxRE_READONLY | wxALIGN_LEFT | wxRE_MULTILINE,  maxWidth, maxWidthAlt,  maxHeight, maxHeightAlt);

	bool isRight = m_tip->SetLabel(tip, true);
	m_tip->SetBackgroundColour(bgColor);
	m_tip->SetForegroundColour(fgColor);

	wxBoxSizer *mainSizer;
	mainSizer = new wxBoxSizer(wxHORIZONTAL);
	mainSizer->Add( m_tip, 1, +wxALL|wxALIGN_CENTER_VERTICAL|wxEXPAND, 0 );

	this->SetSizerAndFit ( mainSizer );
	this->Layout();
	this->Centre( wxBOTH );
	
	//wxMessageBox(wxString::Format("%d %dx%d %dx%d", minPrefWidth ,pref_pos.x, pref_pos.y, alt_pos.x, alt_pos.y));

	wxPoint popupPos = pref_pos;

	if(!isRight){
		popupPos = alt_pos - wxSize(m_tip->GetSize().GetWidth(), 0);
	}

	int ttipYBot = popupPos.y + m_tip->GetSize().GetHeight();
	if(ttipYBot > (screenRect.GetY() + screenRect.GetHeight())){
		//int maxHeight = popupPos.y - gui->GetEditorLineHeight() - screenRect.GetY();
		//if(m_tip->GetSize().GetHeight() > maxHeight){
			//m_tip->/UpdateS
		//}else{
			//if(isRight)
				popupPos.y -= m_tip->GetSize().GetHeight() + gui->GetEditorLineHeight();
			//else
				//popupPos.y -= m_tip->GetPosition().y + m_tip->GetSize().GetHeight() - screenRect.GetY() - screenRect.GetHeight();
				//}
	}

	this->SetPosition(popupPos);
}

wxString GPToolTipWindow::GetTip(){
	wxString ret("");
	if(m_tip != NULL){
		ret = m_tip->GetRange(0, m_tip->GetLastPosition());
	}

	return ret;
}

/********************************************************************
*				End of ToolTip Box widget							*
********************************************************************/
/********************************************************************
*						List Window Class							*
********************************************************************/

BEGIN_EVENT_TABLE(GPPopupListWindow,wxPopupWindow)
	EVT_MOUSE_EVENTS (GPPopupListWindow::OnMouse)
	EVT_PAINT		 (GPPopupListWindow::OnPaint)
	EVT_TIMER		 (gpID_ARGL_TIMER, GPPopupListWindow::OnToolTipTimer)
	EVT_TIMER		 (gpID_ARGL_KBD_TIMER, GPPopupListWindow::OnKbdToolTipTimer)
	//EVT_IDLE		 (GPPopupListWindow::OnIdle)
END_EVENT_TABLE()

GPPopupListWindow::GPPopupListWindow( wxWindow *parent, GuiImpl *gui )
	:wxPopupWindow( parent, wxBORDER_SIMPLE),
	m_TTimer(this, gpID_ARGL_TIMER),
	m_KbdTTimer(this, gpID_ARGL_KBD_TIMER),
	m_ttip_enabled(true)
{
	m_gui = gui;
	m_listBox = new GPListBox(this, wxID_ANY, wxDefaultPosition, wxSize(-1,20), wxLC_REPORT | wxLC_NO_HEADER | wxLC_SINGLE_SEL | wxVSCROLL | wxHSCROLL );
	assert(m_listBox != NULL);

	m_listBox->InsertColumn(0,wxEmptyString,wxLIST_FORMAT_LEFT, wxLIST_AUTOSIZE);
	m_listBox->SetCursor(wxCursor(wxCURSOR_ARROW));

	wxBoxSizer* mainSizer;
	mainSizer = new wxBoxSizer( wxVERTICAL );

	// Help label to tell users how to re-launch GP
	wxPanel *gpHintPanel = new wxPanel( this );
	m_gpHintText = new wxStaticText(gpHintPanel, wxID_ANY, wxT(""),
                                    wxDefaultPosition, wxDefaultSize, wxALIGN_RIGHT);
	// Use a smaller font size
	wxFont myFont = m_gpHintText->GetFont();
	myFont.SetPointSize(myFont.GetPointSize()-1);
	m_gpHintText->SetFont(myFont);

	// Pack the help label at the bottom of the GP window
	mainSizer->Add(m_listBox , 1, +wxALL|wxALIGN_CENTER_VERTICAL|wxEXPAND, 1);
	mainSizer->Add(gpHintPanel, 0, +wxALL|wxALIGN_RIGHT|wxEXPAND, 1);

	this->SetSizerAndFit ( mainSizer );
	this->Layout();
	this->Centre( wxBOTH );


	m_Buddy = NULL;

	m_TTipWnd = NULL;
}

GPPopupListWindow::~GPPopupListWindow()
{
	ReleaseMouse();
	// No need to delete m_listBox in destructor, wxWidget will do it
	// when top parent will be destroyed!
}

// Set selection list
void GPPopupListWindow::SetSelectionList(const std::list<GPListElem> &lst){
	// Clearing all data in list box, also this will delete all columns
	// so we need to add column after ClearAll!
	ClearAllElements();

	// We don't need to show anything if there is noting in list
	if(!lst.empty()){
        int row = lst.size()-1;
		for(std::list<GPListElem>::const_reverse_iterator rit = lst.crbegin(); rit != lst.crend(); rit++){
			wxListItem *lstItem = new wxListItem();
			lstItem->SetText(rit->elemName);
			int imgIndex = ElemTypeToImageType(rit->elemType);

			lstItem->SetImage(m_listBox->GpIcIndex[imgIndex]);
			m_listBox->InsertItem(*lstItem);
			//SetToolTip(row, wxString::Format("Simple\n ToolTip %d", row));
			SetToolTip(row, rit->elemToolTip);
			row--;

			delete lstItem;
		}

		UpdateSizes();
		UpdatePosition();
	}
}

void GPPopupListWindow::ResetSelectionList(){
	// Clearing all data in list box, also this will delete all columns
	// so we need to add column after ClearAll!
	m_listBox->ClearAll();
	m_listBox->InsertColumn(0,wxEmptyString,wxLIST_FORMAT_LEFT, wxLIST_AUTOSIZE);
	UpdateSizes();
	UpdatePosition();
}
// Get selected item text, if any
wxString GPPopupListWindow::GetSelectedText()
{
	if(m_listBox->GetSelectedItemCount() > 1){
		// Multiple selection is not supported by GP, that's why
		// this will never happen, in theory
		return std::string("");
	}

	signed int item = -1;
	item = GetSelectedItemIndex();
	if (item < 0){
		return std::string("");
	}

	return m_listBox->GetItemText(item);
}

// Get selected item index, if any
int GPPopupListWindow::GetSelectedItemIndex(){
	if(m_listBox->GetSelectedItemCount() > 1){
		return -1;
	}

	return m_listBox->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
}

// Selecting first item in list, used to handle WXK_HOME event
bool GPPopupListWindow::SelectFirstItem(){
	m_listBox->EnsureVisible(0);
	return m_listBox->SelectItem(0);
}

// Selecting last item in list, used to handle WXK_END event
bool GPPopupListWindow::SelectLastItem(){
	int index = m_listBox->GetItemCount() - 1;
	m_listBox->EnsureVisible(index);
	return m_listBox->SelectItem(index);
}

// Selecting next item in list, used to handle WXK_DOWN event
bool GPPopupListWindow::SelectNextItem(int count){

	signed int index = GetSelectedItemIndex();

	int lines = 1;
	if(count != 0)
		lines = abs(count);

	index += lines;

	if(index >= m_listBox->GetItemCount() - 1 )
		index = m_listBox->GetItemCount() - 1;

	m_listBox->EnsureVisible(index);

	return m_listBox->SelectItem(index);
}

// Selecting prev. item in list, used to handle WXK_UP event
bool GPPopupListWindow::SelectPreviousItem(int count){
	signed int index = GetSelectedItemIndex();

	int lines = 1;
	if(count != 0)
		lines = abs(count);

	index -= lines;

	if(index <= 0)
		index = 0;

	m_listBox->EnsureVisible(index);

	return m_listBox->SelectItem(index);
}

// Selecting prev. (visible item - 1) item in list, used to handle WXK_PAGEUP event
bool GPPopupListWindow::SelectPageUp(){
	Scroll(1, GetVisibleRowsCount() - 1);
	int pos = m_listBox->GetTopItem();
	if(pos < 0)
		pos = 0;

	return m_listBox->SelectItem(pos);

}

// Selecting last visible item in list, used to handle WXK_PAGEDOWN event
bool GPPopupListWindow::SelectPageDown(){
	Scroll(-1, GetVisibleRowsCount() - 1);
	int pos = m_listBox->GetTopItem();
	if(pos < 0)
		pos = 0;

	return m_listBox->SelectItem(pos);
}

int GPPopupListWindow::GetItemCount(){
	return m_listBox->GetItemCount();
}

// Refresh list position, used to try to find typing word in list, and select it
// if word = "", then selection will be canceled and window will be scrolled to the begining
void GPPopupListWindow::RefreshList(std::string word){
	signed int item = m_listBox->FindItem(0, word, true);
	if(word.length() == 0){
		m_listBox->UnSelect(GetSelectedItemIndex());
		m_listBox->EnsureVisible(0);
		//Hide();
	}else if(item != wxNOT_FOUND){
		m_listBox->SelectItem(item);
		m_listBox->EnsureVisible(item);
	}else{
		for(int i = word.length() - 1; i > 0; i--){
			signed int item_sub = m_listBox->FindItem(0, word.substr(0,i), true);
			if(item_sub !=wxNOT_FOUND){
				item = item_sub;
				break;
			}
		}

		if(item != wxNOT_FOUND){
			m_listBox->SelectItem(item);
			m_listBox->EnsureVisible(item);
		}
	}
}

// Scroll window in given direction for given lines(count)
// Warning: this function will only scroll window, not select!
void GPPopupListWindow::Scroll(int scrollDirection, int count){
	int pos = m_listBox->GetTopItem();
	if(scrollDirection < 0){
		pos += m_listBox->GetCountPerPage() + count - 1;
		if(pos > m_listBox->GetItemCount() - 1)
			pos= m_listBox->GetItemCount() - 1;
	}else if(scrollDirection > 0){
		pos -= count;
		if(pos < 0)
			pos = 0;
	}
	m_listBox->EnsureVisible(pos);
}

// Get visible rows count for given window.
// Used to scroll window on PageUp/PageDown events
int GPPopupListWindow::GetVisibleRowsCount(){
	return m_listBox->GetCountPerPage();
}

// Send completion signal to interface
void GPPopupListWindow::GuiInitiateCompletion(){
//+     if(m_Buddy){
        wxString selTxt = GetSelectedText();
        if(selTxt.Len() != 0){
            m_gui->InitiateCompletion(std::string(selTxt));
        }
//+     }
}

void GPPopupListWindow::SetBuddy(GPPopupArgWindow *buddy){
	m_Buddy = buddy;
}


// Overriding parent's SetPosition to make it work as it should
// Warning: try to call this function before Show(), to avoid blinking
void GPPopupListWindow::SetPosition(const wxPoint &position){
	Move(position);
}

void GPPopupListWindow::DoGetPosition(int *x, int *y) const{
#ifdef _WINDOWS
	// MSW thinks that window's position in screen coordinates, but
	// the position of a "top level" window such as this should be in
	// client coordinates. To make this  window work correct under MSW
	// Popup's base class function sould be used!
	wxPopupWindowBase::DoGetPosition(x, y);
#else// Linux
	wxPopupWindow::DoGetPosition(x, y);
#endif
}

void GPPopupListWindow::Popup(wxWindow *focus){
	// WARNING: Don't delete this block
	//if(focus == NULL)
		//focus = GetParent();
	//if(IsShown()){
		//Dismiss();
	//}

	if(m_listBox->GetItemCount() < 1)
		return;

	GPPoint pnt = m_gui->GetListPopupPosition();
	wxPoint position(pnt.x, pnt.y);
	wxSize offset;
	if(m_Buddy != NULL){
		offset = wxSize(0, - GetSize().GetHeight());
	}else{
		offset = wxSize(0, + m_gui->GetEditorLineHeight());
	}

	position+=offset;
	if(position != GetPosition()){
		if(IsShown()){
			TemporaryReleaseMouse();
			Hide();
		}
		SetPosition( position );
	}

	Show();
	// Start capturing mouse!!!
	CaptureMouse();
}

void GPPopupListWindow::Dismiss(){
	// Release Mouse
	ReleaseMouse();
	Hide();
}

void GPPopupListWindow::CaptureMouse(){
	if(m_Buddy != NULL){
		if(HasCapture()){
			wxPopupWindow::ReleaseMouse();
		}
		if(!m_Buddy->HasCapture()){
			m_Buddy->CaptureMouse();
		}
		return;
	}

	if(!HasCapture()){
		SetCursor(*wxSTANDARD_CURSOR);
		wxPopupWindow::CaptureMouse();
	}
}

void GPPopupListWindow::TemporaryReleaseMouse(){
	if(m_Buddy != NULL){
		if(HasCapture()){
			wxPopupWindow::ReleaseMouse();
		}
		while(m_Buddy->HasCapture()){
			m_Buddy->TemporaryReleaseMouse();
		}
	}else{
		while(HasCapture()){
			wxPopupWindow::ReleaseMouse();
		}
	}
}

void GPPopupListWindow::ClearAllElements(){
	m_listBox->ClearAll();
	m_listBox->InsertColumn(0,wxEmptyString,wxLIST_FORMAT_LEFT, wxLIST_AUTOSIZE);

	m_tTip.clear();
}

void GPPopupListWindow::UpdateSizes(){
	if(m_listBox->GetItemCount() > 0){
		// Min size for column is 150, max is inf.
		m_listBox->SetColumnWidth(0,wxLIST_AUTOSIZE);

		wxRect tmp;
		m_listBox->GetItemRect(0,tmp);
		int elementWidth = tmp.GetWidth();
		if(elementWidth < GetMinWidth()){
			m_listBox->SetColumnWidth(0,GetMinWidth());
			elementWidth = GetMinWidth();
		}

		int rows = m_listBox->GetItemCount();
		int lineHeight = tmp.GetHeight();

		// Setting window size to match list size's view rect
		int extraWidth = wxSystemSettings::GetMetric(wxSYS_VSCROLL_X, m_listBox);
		int extraHeight = wxSystemSettings::GetMetric(wxSYS_HSCROLL_Y, m_listBox);

		wxSize sz(0,0);
		wxSize dummySize(0,0);

// This is temporary solution. In Windows there are some window styling, which doesn't calculated here, thats why scroll bars appear
#ifndef _WINDOWS
		if(rows < 2){
			rows = 2;
#else
		extraWidth += 4;
		extraHeight = 0;
		if(rows < 4){
			rows = 4;
#endif
		}else if(rows > 10){
			rows = 10;
			sz.SetWidth(extraWidth);
		}

		// wxWidget TRICK!, used to fool wxListCtrl to remove scrollbars.
		m_listBox->SetSize(wxSize(elementWidth,rows*lineHeight) + wxSize(extraWidth, extraHeight));

		sz += wxSize(elementWidth, rows*lineHeight);

		wxSize szBorders(2,2);

		//bool wasShown = IsShown();
		//Hide();
        
		// Get GP help label size and adjust GPPopupListWindow height to fit
		wxSize helpLabelSz = m_gpHintText->GetSize();
		helpLabelSz.SetWidth(0);
		helpLabelSz.SetHeight(helpLabelSz.GetHeight()+szBorders.GetHeight());
        
		this->SetSize(sz + szBorders + helpLabelSz);
		m_listBox->SetSize(sz);
        
		// Adjust GP help label width to fill window & re-layout
		m_gpHintText->SetSize(sz.GetWidth(), m_gpHintText->GetSize().GetHeight());
		this->Layout();

		// Show will automatically call update position
		//if(wasShown)
			//Show();
	}
}

void GPPopupListWindow::SetToolTip(int row,const wxString &tip){
	m_tTip[row] = tip;
}

wxString GPPopupListWindow::GetToolTip(int row){
	wxString tip = "";
	if(m_tTip.find(row) != m_tTip.end()){
		tip = m_tTip[row];
	}

	return tip;
}

bool GPPopupListWindow::ShowToolTip(bool show, wxPoint position){
	if(show){
		//wxTimer *tpTimer;
		wxTipWindow *tpWin;
		wxString tip = "";

		int flags = 0;
		int row = m_listBox->HitTest(m_listBox->ScreenToClient(position), flags);

		if(row > -1)
			tip = GetToolTip(row);


		if(tip.Length() > 0){
			wxRect itemRect;
			m_listBox->GetItemRect(row, itemRect);
			wxPoint itemPos = itemRect.GetPosition();
			m_listBox->ClientToScreen(itemPos);
			itemRect.SetX(itemPos.x);
			itemRect.SetY(itemPos.y);
			tpWin = new wxTipWindow(m_listBox, tip, 100, NULL, &itemRect);
			SetClientData(tpWin);
			wxPoint ttPos = GetPosition() + GetSize();
			tpWin->SetPosition(ttPos);
		}else{
			show = false;
		}

	}

	if(!show){
		wxTipWindow *tpWin = (wxTipWindow*)GetClientData();
		if(tpWin){
			SetClientData(NULL);
			tpWin->Destroy();
			CaptureMouse();
		}
	}

	return true;
}

bool GPPopupListWindow::ShowKbdToolTip(bool show, int row){
	if(show){
		wxString tip = "";

		int flags = 0;

		if(row > -1)
			tip = GetToolTip(row);

		if(tip.Length() > 0){
			if(m_TTipWnd != NULL){
				m_TTipWnd->Destroy();
				m_TTipWnd = NULL;
			}
			wxRect itemRect;
			m_listBox->GetItemRect(row, itemRect);

			//Calculating ToolTip popup position
			wxPoint ttPos = GetPosition() +  wxSize(GetSize().GetWidth(),itemRect.GetY());
			wxDisplay currentDisplay(wxDisplay::GetFromPoint(GetPosition()));
			//wxRect  screenRect = currentDisplay.GetClientArea();

			m_TTipWnd = new GPToolTipWindow(GetParent(), m_gui, tip, ttPos, (ttPos - wxSize(GetSize().GetWidth(), 0)), wxColor(255,255,225));
			//wxRect ttipRect = m_TTipWnd->GetRect();

			if(m_TTipWnd->GetTip() != "")
				m_TTipWnd->Show();
			else
				show = false;
		}else{
			show = false;
		}
	}

	if(!show){
		if(m_TTipWnd != NULL){
			m_TTipWnd->Destroy();
			m_TTipWnd = NULL;
		}
	}

	return true;
}


void GPPopupListWindow::StartKbdToolTipTimer(){
	if(m_Buddy == NULL && m_ttip_enabled)
		m_KbdTTimer.Start(100, wxTIMER_ONE_SHOT);
}

void GPPopupListWindow::SetToolTipEnabled(bool enable){
	m_ttip_enabled = enable;
}

void GPPopupListWindow::OnKbdToolTipTimer(wxTimerEvent &event){
	int index = GetSelectedItemIndex();
	ShowKbdToolTip(true, index);
}

void GPPopupListWindow::OnToolTipTimer(wxTimerEvent &event){
	wxPoint pnt = (wxGetMousePosition());
	if(GetScreenRect().Contains(pnt))
		ShowToolTip(true, pnt);
}

bool GPPopupListWindow::UpdatePosition(){
	wxPoint showPos(0,0);
	if(m_Buddy == NULL){
		GPPoint exitPoint = m_gui->GetListPopupPosition();
		int lineHeight = m_gui->GetEditorLineHeight();

		wxPoint lbPos = wxPoint(exitPoint.x, exitPoint.y);
		wxSize  lbSz = GetSize();
		wxPoint lbBottomRight = lbPos + lbSz;
		wxRect  lbRect(lbPos, lbBottomRight);
		wxDisplay currentDisplay(wxDisplay::GetFromPoint(GetPosition()));
		wxRect  screenRect = currentDisplay.GetClientArea();

		// Do not show anything if screen is not defined!
		// It is possible when cursor is out of screen.
		if(screenRect.GetWidth() == 0 || screenRect.GetHeight() == 0)
			return false;

		if(!screenRect.Contains(lbRect)){
			// If list window is out of screen, move it into!

			bool isRight = false, isBottom = false;

			if(screenRect.GetBottomRight().x < lbRect.GetBottomRight().x)
				isRight = true;

			if(screenRect.GetBottomRight().y < lbRect.GetBottomRight().y)
				isBottom = true;

			if(isRight){
				int deltaX = lbSz.GetWidth();
				lbPos += wxSize(-deltaX,0);
			}
			if(isBottom){
				int deltaY = lbRect.GetSize().GetHeight() + lineHeight;
				lbPos += wxSize(0,-deltaY);
			}
		}
		showPos = lbPos;
	}else{
		GPPoint pnt = m_gui->GetEnumPopupPosition();
		wxPoint enumPos(pnt.x, pnt.y);
		wxSize  enumSz = GetSize();

		wxPoint argPos = m_Buddy->GetPosition();
		wxSize  argSz  = m_Buddy->GetSize();

		GPPoint exitPoint = m_gui->GetArgListPopupPosition();
		int lineHeight = m_gui->GetEditorLineHeight();

		wxDisplay currentDisplay(wxDisplay::GetFromPoint(enumPos));
		wxRect  screenRect = currentDisplay.GetClientArea();

		if(screenRect.GetWidth() == 0 || screenRect.GetHeight() == 0)
			return false;

		int leftCorner = pnt.x;
		int rightCorner = leftCorner + enumSz.GetWidth();
		//int topCorner = exitPoint.y - enumSz.GetHeight();
		int topCorner = pnt.y - enumSz.GetHeight();
		int bottomCorner = exitPoint.y;

		if(exitPoint.y > argPos.y){
			//wxMessageBox(wxString::Format("EE %dx%d", exitPoint.y, argPos.y));
			topCorner = argPos.y - enumSz.GetHeight() - 1;;
			bottomCorner = argPos.y - 1;
		}


		int screenLeftCorner = screenRect.GetX();
		int screenRightCorner = screenRect.GetX() + screenRect.GetWidth();
		int screenTopCorner = screenRect.GetY();
		int screenBottomCorner = screenRect.GetY() + screenRect.GetHeight();

		if(topCorner < screenTopCorner){
			if(exitPoint.y < argPos.y){
				topCorner = argPos.y + argSz.GetHeight() + 1;
			}else{
				topCorner = exitPoint.y + lineHeight;
			}
		}else if(bottomCorner > screenBottomCorner){
			if(exitPoint.y <= argPos.y){
				topCorner = exitPoint.y - enumSz.GetHeight();
			}else{
				topCorner = argPos.x - enumSz.GetHeight() - 1;
			}
		}

		if(leftCorner < screenLeftCorner){
			leftCorner = screenLeftCorner;
		}else if(rightCorner > screenRightCorner){
			leftCorner += screenRightCorner - rightCorner;
		}
		showPos = wxPoint(leftCorner, topCorner);
	}

	if(showPos != GetPosition()){

		bool wasShown = IsShown();
		if(wasShown){
			TemporaryReleaseMouse();
			Hide();
		}

		SetPosition( showPos );

		if(wasShown){
			Show();
			CaptureMouse();
		}
	}

	return true;
}

void GPPopupListWindow::ReleaseMouse(){
	while(HasCapture()){
		wxPopupWindow::ReleaseMouse();
	}
	Hide();
}

// Overriding parent's Show to calculate window position
// TODO: Try a way to get window height from parent!
bool GPPopupListWindow::Show(bool show){
	m_TTimer.Stop();
	m_KbdTTimer.Stop();

	ShowToolTip(false);
	ShowKbdToolTip(false);
	if(m_gui != NULL && m_gpHintText != NULL && show)
	{
		wxString hint = wxString::Format("Press <%s> to re-open this window ", m_gui->GetHintKeyCombination().c_str());
		m_gpHintText->SetLabel(hint);
	}

	if(show){
		show = UpdatePosition();
	}
		
	return wxPopupWindow::Show(show);
}

void GPPopupListWindow::OnMouse(wxMouseEvent& event){
	static int sGuard = 0;
	wxRecursionGuard grd(sGuard);
	if(grd.IsInside()){
		return;
	}

	wxRect rect = GetScreenRect();
	wxPoint pnt = ClientToScreen(event.GetPosition());
	if(!rect.Contains(pnt)){
		if(event.Leaving()){
			CaptureMouse();
		}
		if(event.ButtonDown(wxMOUSE_BTN_LEFT)){
			ReleaseMouse();
		}else{
			Scroll(event.GetWheelRotation());
		}
		event.Skip(false);
	}else{
		TemporaryReleaseMouse();
		if(event.Moving()){
			//StartToolTipTimer();
		}
		event.Skip();
	}
}

void GPPopupListWindow::OnPaint(wxPaintEvent &event){
	wxPaintDC dc(this);
	wxPen oldPen = dc.GetPen();
	dc.SetPen(wxPen(*wxBLACK));
	dc.DrawRectangle(GetClientRect());
	dc.SetPen(oldPen);

	event.Skip(false);
}


//void GPPopupListWindow::OnIdle(wxIdleEvent &event){
	//wxRect rect = GetScreenRect();
	//wxPoint pnt = ClientToScreen(wxGetMousePosition());
	//if(!rect.Contains(pnt)){
		//if(!HasCapture() && IsShown())
			//CaptureMouse();
	//}
//}
/********************************************************************
*					End of List Window Class						*
********************************************************************/

/********************************************************************
*						Bitmap Button Class							*
********************************************************************/

BEGIN_EVENT_TABLE (GPBitmapBtn, wxBitmapButton)
	EVT_MOUSE_EVENTS (GPBitmapBtn::OnMouseAny)
END_EVENT_TABLE()

void GPBitmapBtn::OnMouseAny(wxMouseEvent &event){
	bool skip = true;
	if(event.ButtonUp(wxMOUSE_BTN_LEFT)){
		wxMouseEvent event2(event);
		ClientToScreen(&event2.m_x, &event2.m_y);
		event2.SetEventObject(GetParent());

		GPPopupArgWindow *wnd = (GPPopupArgWindow *)GetParent();
		wnd->HasMouseDragElement(event2);
		skip = !event.GetSkipped();
	}

	event.Skip(skip);
}

/********************************************************************
*					End of Bitmap Button Class						*
********************************************************************/

/********************************************************************
*						Text Ctrl Class								*
********************************************************************/

// GPPopupArgWindow event table declaration
BEGIN_EVENT_TABLE (GPTextCtrl, wxRichTextCtrl)
	EVT_MOUSE_EVENTS (GPTextCtrl::OnMouseAny)
END_EVENT_TABLE()

GPTextCtrl::GPTextCtrl(wxWindow *parent, wxWindowID id, const wxString &value,
	const wxPoint &pos, const wxSize &size, signed int style,
	int maxWidth, int maxWidthBackup,
	int maxHeight, int maxHeightBackup) :
	wxRichTextCtrl(parent, id, value, pos, size, style){

		SetCursor(*wxSTANDARD_CURSOR);
		m_xOffset = 2;
		m_yOffset = 3;
		m_maxHeight = maxHeight;
		m_maxHeightBackup = maxHeightBackup;
		m_maxWidth = maxWidth;
		m_maxWidthBackup = maxWidthBackup;
}

GPTextCtrl::~GPTextCtrl(){
	lineSz.clear();
}

bool GPTextCtrl::SetLabel(const wxString &text, bool smartResize){
	wxRichTextCtrl::ChangeValue("");
	lineSz.clear();

	if(text.Len() < 1)
		return false;
	bool ret = true;

	if(smartResize){
		if(!UpdateSize(text, m_maxWidth, (m_maxHeightBackup > m_maxHeight) ? m_maxHeightBackup : m_maxHeight,
					   ((m_maxWidthBackup > 0) && (m_maxWidth < m_maxWidthBackup)))){
			UpdateSize(text, m_maxWidthBackup, m_maxHeightBackup, false);
			ret = false;
		}
	}else{
		UpdateSize(text);
	}

	return ret;
}

void GPTextCtrl::AppendText(const wxString &text){
	if(text.Len() < 1)
		return;

	UpdateSize(text);
}

bool GPTextCtrl::UpdateSize(const wxString &text, int maxWidth, int maxHeight, bool force){
	wxClientDC dc(this);
	dc.SetMapMode(wxMM_TEXT);
	wxString text_normalized = text;

	// \n is special symbol, wxRichTextCtrl reserve space for it, so we should too,
	// averCharWidth used to initiate default width for every string
	int averCharWidth = GetCharWidth();
	int averCharHeight = GetCharHeight();

	// Variables used t ocalculate tokens dimensions
	wxCoord x, y;
	wxFont fnt = GetDefaultStyle().GetFont();

	// Add first empty string
	if(lineSz.empty()){
		AddLine(averCharWidth, averCharHeight);
	}

	if(!IsMultiLine()){
		// If text ctrl is not multiline (Actually looks like we don't need this code)
		dc.GetTextExtent(text_normalized, &x, &y, NULL, NULL, &fnt);
		y += m_yOffset;
		x += m_xOffset;

		// Add string dimension
		lineSz.back().first  += x;// width
		if(lineSz.back().second < y){// height
			lineSz.back().second = y;
		}
	}else{
		// Multiline

		// Some strings came from database, with corrupted \r and \n symbols.
		// TODO: Change this 2 lines with RegEx
		text_normalized.Replace("\n\r","\n");
		text_normalized.Replace("\r","\n");

		wxStringTokenizer token_total(text_normalized, "\n", wxTOKEN_RET_DELIMS);
		int tokensCount = token_total.CountTokens();

		if(tokensCount > 0){
			// Keep tracking of left tokens count
			int tokensLeft = tokensCount;
			bool breaked = false;
			while(token_total.HasMoreTokens()){
				tokensLeft--;

				wxString string_line = token_total.GetNextToken();

				// Tokenize every line with ' ', ',', ';' symbols, and keep them in tokens
				wxStringTokenizer token_line(string_line, "\t\x20;,", wxTOKEN_RET_DELIMS);
				while(token_line.HasMoreTokens()){
					wxString string_single = token_line.GetNextToken();

					if(string_single == "\n"){
						// If it is empty line, then just put default sizes there.
						y = averCharHeight + m_yOffset;
						x = averCharWidth + m_xOffset;
					}else{
						dc.GetMultiLineTextExtent(string_single, &x, NULL, &y, &fnt);
						y += m_yOffset;
						x += m_xOffset;
					}

					if(maxWidth > 0){
						// If maxWidth is set, then we should wrap text, if text exceeds given limits
						if(lineSz.back().first > averCharWidth && (x + lineSz.back().first) > maxWidth){
							// Adding '\n' and new line dimensionos
							wxRichTextCtrl::AppendText("\n");
							if(!AddLine(averCharWidth, averCharHeight, maxHeight)){
								wxRichTextCtrl::AppendText("...");
								breaked = true;
								break;
							}
						}
					}

					wxRichTextCtrl::AppendText(string_single);
					// Add calculated string dimension
					lineSz.back().first  += x;// width
					if(lineSz.back().second < y){// height
						lineSz.back().second = y;
					}
				}

				// We don't need last new line, to be seen on ctrl
				if(tokensLeft > 0 && !breaked){
					if(!AddLine(averCharWidth, averCharHeight, maxHeight)){
						wxRichTextCtrl::AppendText("...");
						breaked = true;
					}
				}

				if(breaked)
					break;
			}
		}
	}

	// DoGetBestSize, will be called after append text, but we need to call it here
	// to pass new size to SetSize function
	SetSize(DoGetBestSize());

	wxStringTokenizer token_nl(text_normalized, "\n");
	if(((GetSize().GetWidth() > maxWidth) || (2 * token_nl.CountTokens() < lineSz.size())) && force){
		wxRichTextCtrl::ChangeValue("");
		lineSz.clear();
		return false;
	}

	return true;
}

int GPTextCtrl::TotalHeight(wxString str){
	wxClientDC dc(this);
	dc.SetMapMode(wxMM_TEXT);
	int height = 0;

	wxCoord x,y;
	wxFont fnt = GetDefaultStyle().GetFont();

	if(!lineSz.empty() && !str.StartsWith("\n")){
		height = lineSz.back().second;
	}

	dc.GetTextExtent(str, &x, &y, NULL, NULL, &fnt);

	height += y;
	height += m_yOffset + /*border*/ 2;

	return height;
}

int GPTextCtrl::TotalWidth(wxString str){
	wxClientDC dc(this);
	dc.SetMapMode(wxMM_TEXT);
	int width = 0;

	wxCoord x,y;
	wxFont fnt = GetDefaultStyle().GetFont();

	if(!lineSz.empty() && !str.StartsWith("\n")){
		width = lineSz.back().first;
	}

	dc.GetTextExtent(str, &x, &y, NULL, NULL, &fnt);

	width += x;
	width += m_xOffset + /*border*/ 2;

	return width;
}

wxSize GPTextCtrl::DoGetBestSize() const{
	int width  = 0,
		height = 0;

	std::list< std::pair<int,int> >::const_iterator it = lineSz.begin();
	while( it != lineSz.end()){
		if( width < (*it).first){
			width = (*it).first;
		}
		height += (*it).second;
		it++;
	}

	width += m_xOffset + /*border*/ 2;
	height += m_yOffset + /*border*/ 2;

	return wxSize(width, height);
}

void GPTextCtrl::SetScrollbars(int pxPerUnitX, int pxPerUnitY,
		int noUnitsX, int noUnitY,
		int xPos, int yPos, bool refresh){
	wxRichTextCtrl::SetScrollbars(0,0,0,0,0,0);
	//wxRichTextCtrl::SetScrollbars(pxPerUnitX, pxPerUnitY, noUnitsX, noUnitY, xPos, yPos, refresh);
}

void GPTextCtrl::OnMouseAny(wxMouseEvent &event){
	if(event.GetWheelRotation() != 0){
		wxMouseEvent event2(event);
		ClientToScreen(&event2.m_x, &event2.m_y);
		event2.SetEventObject(GetParent());
		GetParent()->GetEventHandler()->ProcessEvent(event2);

		// Alternative method
		//GPPopupArgWindow *wnd = (GPPopupArgWindow *)GetParent();
		//wnd->ScrollArgList(event.GetWheelRotation());
	}
	if(event.ButtonUp(wxMOUSE_BTN_LEFT)){
		wxMouseEvent event2(event);
		ClientToScreen(&event2.m_x, &event2.m_y);
		event2.SetEventObject(GetParent());

		GPPopupArgWindow *wnd = (GPPopupArgWindow *)GetParent();
		wnd->HasMouseDragElement(event2);
	}
	event.Skip(false);
}

// Utilities
bool GPTextCtrl::AddLine(int defWidth, int defHeight, int maxHeight){
	bool stat = true;
	int finalHeight = DoGetBestSize().GetHeight() + 2 * (defHeight + m_yOffset);
	if((finalHeight > maxHeight) && maxHeight > 0)
		stat = false;
	//show_sz_info(wxSize(finalHeight, maxHeight))

	lineSz.push_back(std::pair<int,int>(defWidth, defHeight));

	return stat;

}
/********************************************************************
*						Text Ctrl Class								*
********************************************************************/

/********************************************************************
*					Start of Arg Window Class						*
********************************************************************/

// GPPopupArgWindow event table declaration
BEGIN_EVENT_TABLE (GPPopupArgWindow, wxWindow)
	EVT_MOUSE_EVENTS (GPPopupArgWindow::OnMouse)
	EVT_PAINT		 (GPPopupArgWindow::OnPaint)
END_EVENT_TABLE()

GPPopupArgWindow::GPPopupArgWindow( wxWindow* parent, GuiImpl * gui ) 
: wxPopupWindow( parent, wxBORDER_SIMPLE )
, m_nCurrentArg( 0xffffffff )
{
	m_nCurrentItem = -1;
	m_border = 2;
	m_strFName = "";
	m_gui = gui;

	m_lstEnumList = new GPPopupListWindow(parent, m_gui);
	m_lstEnumList->SetBuddy(this);
	
	this->SetSizeHints( wxSize( 250,150 ), wxDefaultSize );
	
	m_btnNextArgL = new GPBitmapBtn( this, gpID_ARG_NBTN, wxMEMORY_BITMAP(moveDown), wxDefaultPosition, wxSize( 20,20 ), wxNO_BORDER );
	m_btnNextArgL->SetToolTip( wxT("Previous") );
	m_btnNextArgL->SetMinSize( wxSize( 20,20 ) );
	m_btnNextArgL->SetMaxSize( wxSize( 20,20 ) );

	m_textSel = new GPStaticText( this, gpID_ARG_CNTR, wxT(wxString("0 of 0")), wxDefaultPosition, wxDefaultSize, +wxALIGN_CENTRE | wxBORDER_NONE );
	
	m_btnPrevArgL = new GPBitmapBtn( this, gpID_ARG_PBTN, wxMEMORY_BITMAP(moveUp), wxDefaultPosition, wxSize( 20,20 ), wxNO_BORDER );
	m_btnPrevArgL->SetToolTip( wxT("Next") );
	m_btnPrevArgL->SetMinSize( wxSize( 20,20 ) );
	m_btnPrevArgL->SetMaxSize( wxSize( 20,20 ) );

	// Fix GTK/wx issue that pads the inner image too much in U2023
	auto styleDown = gtk_widget_get_modifier_style(m_btnNextArgL->m_widget);
	styleDown->xthickness = 0;
	styleDown->ythickness = 0;
	gtk_widget_modify_style(m_btnNextArgL->m_widget, styleDown);

	auto styleUp = gtk_widget_get_modifier_style(m_btnPrevArgL->m_widget);
	styleUp->xthickness = 0;
	styleUp->ythickness = 0;
	gtk_widget_modify_style(m_btnPrevArgL->m_widget, styleUp);

	m_textArgLst = NULL;

	m_bIsHorizontal = false;

	//CreateVerticalLayout();
	CreateHorizontalLayout();

	this->Connect(gpID_ARG_NBTN, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction) &GPPopupArgWindow::OnBtnNext, NULL, this);
	this->Connect(gpID_ARG_PBTN, wxEVT_COMMAND_BUTTON_CLICKED, (wxObjectEventFunction) &GPPopupArgWindow::OnBtnPrev, NULL, this);

	SetBackgroundColour(*wxWHITE);
	SetPosition(wxDefaultPosition);
}

GPPopupArgWindow::~GPPopupArgWindow(){
	ReleaseMouse();
}

void GPPopupArgWindow::SetFuncList(const std::list<FuncDesc> &lst){
	m_lstArgs = lst;
	SetCurrentListIndex(0);
}

void GPPopupArgWindow::SetFuncName(const std::string &fname){
	m_strFName = fname;
}


void GPPopupArgWindow::SetCurrentArgIndex(int argIndex){
	if(m_lstArgs.size() < 1 || m_nCurrentItem < 0){
		// return if list is empty
		argIndex = -1;
	}else{
		std::list<FuncDesc>::iterator it = m_lstArgs.begin();
        int advanceCap = std::min(m_nCurrentItem, (int)m_lstArgs.size() - 1);
		advance(it, advanceCap);
		if(it->params.size() < 1 || argIndex < 0){
			argIndex = -1;
		}
        if (argIndex >= it->params.size())
            argIndex = it->params.size()-1;
	}

	m_nCurrentArg = argIndex;
	if(IsShown()){
		UpdateArgs();
	}
}

void GPPopupArgWindow::SetCurrentListIndex(int listIndex){
	if( listIndex > (int)m_lstArgs.size() || listIndex < 0){
		// drop list counter if list index is out of range
		listIndex = -1;
	}

	m_nCurrentItem = listIndex;

	if(IsShown())
		UpdateArgs();
}


int GPPopupArgWindow::GetCurrentArgIndex(){
	return m_nCurrentArg;
}

int GPPopupArgWindow::GetCurrentListIndex(){
	return m_nCurrentItem;
}

// Enum list interface
bool GPPopupArgWindow::ShowEnumList(bool show){
	if(show){
		if(!IsShown()){
			return false;
		}
		m_lstEnumList->Popup();
	}else{
		m_lstEnumList->Dismiss();
	}

	return true;
}

void GPPopupArgWindow::ResetEnumList(){
	m_lstEnumList->ResetSelectionList();
}

bool compareGPListElemCI(const GPListElem& lm1, const GPListElem& lm2)
{
	return std::lexicographical_compare(lm1.elemNameUpCs.begin(), lm1.elemNameUpCs.end(),
						lm2.elemNameUpCs.begin(), lm2.elemNameUpCs.end());
}

void GPPopupArgWindow::SetEnumList(const std::set<std::string> &enumList){
	// Sort list case insensitive
	std::list<GPListElem> sortedLst;
	for(std::set<std::string>::const_iterator it = enumList.begin(); it != enumList.end(); it++)
	{
		GPListElem elem( *it, LM_ENUM ); // need this, because std::set<T>::iterator is always const
		elem.elemNameUpCs = elem.elemName;
		std::transform(elem.elemNameUpCs.begin(), elem.elemNameUpCs.end(), elem.elemNameUpCs.begin(), ::toupper);
		sortedLst.push_back( elem );        
	}
	sortedLst.sort (compareGPListElemCI);

	m_lstEnumList->SetSelectionList(sortedLst);
}

void GPPopupArgWindow::HideEnumList(){
	ShowEnumList(false);
}

bool GPPopupArgWindow::IsEnumListShown(){
	if(m_lstEnumList == NULL)
		return false;

	return m_lstEnumList->IsShown();
}

wxString GPPopupArgWindow::GetSelectedEnum(){
	wxString selText = "";

	if(m_lstEnumList->IsShown()){
		selText = m_lstEnumList->GetSelectedText();
	}

	return selText;
}

void GPPopupArgWindow::RefreshEnumList(std::string word){
	m_lstEnumList->RefreshList(word);
}

void GPPopupArgWindow::SelectNextEnumElement(){
	if(m_lstEnumList->IsShown()){
		m_lstEnumList->SelectNextItem();
	}
}
void GPPopupArgWindow::SelectPrevEnumElement(){
	if(m_lstEnumList->IsShown()){
		m_lstEnumList->SelectPreviousItem();
	}
}
void GPPopupArgWindow::SelectFirstEnumElement(){
	if(m_lstEnumList->IsShown()){
		m_lstEnumList->SelectLastItem();
	}
}

void GPPopupArgWindow::SelectLastEnumElement(){
	if(m_lstEnumList->IsShown()){
		m_lstEnumList->SelectFirstItem();
	}
}

void GPPopupArgWindow::ShowPrevArgList(){
	if(m_nCurrentItem < 0 || m_lstArgs.size() < 1){
		if(m_textSel != NULL){
			m_textSel->SetLabel(wxString("0 of 0"));
			Layout();
		}
		return;
	}

	if(m_nCurrentItem < (int)m_lstArgs.size() - 1){
		m_nCurrentItem++;
	}

	if(IsShown())
		UpdateArgs();
}

void GPPopupArgWindow::ShowNextArgList(){
	if(m_nCurrentItem < 0 || m_lstArgs.size() < 1){
		if(m_textSel != NULL){
			m_textSel->SetLabel(wxString("0 of 0"));
			Layout();
		}
		return;
	}

	if(m_nCurrentItem > 0){
		m_nCurrentItem--;
	}

	if(IsShown())
		UpdateArgs();
}

void GPPopupArgWindow::ShowFirstArgList(){
	m_nCurrentItem = 0;

	if(IsShown())
		UpdateArgs();
}

void GPPopupArgWindow::ShowLastArgList(){
	m_nCurrentItem = m_lstArgs.size() - 1;
	if(m_nCurrentItem < 0)
		m_nCurrentItem = 0;

	if(IsShown())
		UpdateArgs();
}

void GPPopupArgWindow::ScrollArgList(int direction){
	if(direction > 0){
		if(IsEnumListShown()){
			SelectPrevEnumElement();
		}else if(IsShown()){
			ShowNextArgList();
		}
	}else{
		if(IsEnumListShown()){
			SelectNextEnumElement();
		}else if(IsShown()){
			ShowPrevArgList();
		}
	}
}

bool GPPopupArgWindow::UpdateArgs(){
	m_textSel->SetLabel(wxString::Format("%d of %lu", m_nCurrentItem + 1, m_lstArgs.size()));
	Layout();

	if(m_textSel == NULL || m_textArgLst == NULL)
		return true;

	wxString emptyStr(" ");
	wxString seperator = "";
	wxString newLine = "\n";
	if(!m_bIsHorizontal){
		seperator = ",\n" + emptyStr;
	}else{
		seperator += "," + emptyStr;
	}

	wxPoint position = GetPosition() + (m_textArgLst->GetPosition());
	wxDisplay currentDisplay(wxDisplay::GetFromPoint(GetPosition()));
	wxRect  screenRect = currentDisplay.GetClientArea();

	if(screenRect.GetWidth() == 0 || screenRect.GetHeight() == 0){
		return false;
	}

	int maxWidth = screenRect.GetWidth() + screenRect.GetX() - 2 * m_border - position.x;//  is a total border
	int maxHeight = screenRect.GetHeight() + screenRect.GetY() - 2 * m_border - position.y;

	TryToUpdateArgs(maxWidth, maxHeight,seperator, newLine, true);

	UpdateSizes(true);
	UpdateEnumList();

	m_gui->SetUserArgIdx(m_nCurrentItem);
	return true;//!needToRePosition;
}

bool GPPopupArgWindow::TryToUpdateArgs(int maxWidth, int maxHeight, wxString seperator, wxString newLine, bool force){
	
	if (m_lstArgs.size() < 1) return false; // what does the return value mean??
	std::list<FuncDesc>::iterator it = m_lstArgs.begin();
	if(m_nCurrentItem > 0 && m_nCurrentItem < (int)m_lstArgs.size())
		std::advance(it, m_nCurrentItem);

	m_textArgLst->SetLabel("");

	wxDisplay currentDisplay(wxDisplay::GetFromPoint(GetPosition()));
	//wxRect  screenRect = currentDisplay.GetClientArea();

	wxFont fntDef(9, wxFONTFAMILY_MODERN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
	wxFont fntSel(9, wxFONTFAMILY_MODERN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
	wxTextAttr attrDef(*wxBLACK, *wxWHITE, fntDef);

	wxTextAttr attrSel(*wxBLACK, *wxWHITE, fntSel);

	m_textArgLst->SetDefaultStyle(attrDef);
	wxString strFn = it->retval + " " + m_strFName + " ( ";

	if(it->params.empty()){
		strFn += ")";
	}

	bool wraped = false;

	if(m_textArgLst->TotalWidth(strFn)  >= maxWidth ||
	   m_textArgLst->TotalHeight(strFn) >= maxHeight){
		wraped = true;
	}

	m_textArgLst->AppendText(strFn);

	bool interrupted = false;

	unsigned int i = 0;

	for(std::list<std::string>::iterator itt  = it->params.begin();
										 itt != it->params.end();
										 itt++){

		wxString useSep = "";
		wxString nl = "";
		if(i != it->params.size() - 1){
			useSep = seperator;
		}else{
			useSep = " )";
		}

		if(m_nCurrentArg == (int)i){
			m_textArgLst->SetDefaultStyle(attrSel);
		}

		int txtWidth  = m_textArgLst->TotalWidth(*itt + useSep);
		int txtHeight = m_textArgLst->TotalHeight(*itt + useSep);

		if(txtWidth  >= maxWidth ||
		   txtHeight >= maxHeight){
			wraped = true;
			if((m_textArgLst->TotalWidth() > 0) && (txtWidth >= maxWidth)){
				nl = newLine;
			}
		}

		m_textArgLst->AppendText(nl + *itt + useSep);

		if(m_nCurrentArg == (int)i){
			m_textArgLst->SetDefaultStyle(attrDef);
		}

		i++;
		if(wraped && !force){
			interrupted = true;
			break;
		}
	}

	if(interrupted){
		m_textArgLst->SetLabel("");
	}

	return !wraped;
}

void GPPopupArgWindow::UpdateSizes(bool reposition){
	int totalWidth = 0;
	int totalHeight = 0;

	if(m_bIsHorizontal){
		totalWidth  = (4 + 2) * 2 * m_border;// 4 - total widgets + one spacer with double border, 2 - sides
		totalWidth += 2 * m_btnNextArgL->GetSize().GetWidth();// width for 2 buttons
		totalWidth += m_textSel->GetSize().GetWidth();
		totalWidth += m_textArgLst->GetSize().GetWidth();

		totalHeight = 4 * m_border;
		totalHeight += std::max(std::max(m_textSel->GetSize().GetHeight(), m_textArgLst->GetSize().GetHeight()),
								m_btnNextArgL->GetSize().GetHeight());// Max of widgets

	}else{
		int widthCnt = 0;// Control sizer width
		int widthLst = 0;// Arg list width

		widthCnt  = 3 * 2 * m_border;// 3 - total widgets, 2 - sides
		widthCnt += 2 * m_btnNextArgL->GetSize().GetWidth();// width for 2 buttons
		widthCnt += m_textSel->GetSize().GetWidth();

		widthLst  = 2 * m_border;
		widthLst += m_textArgLst->GetSize().GetWidth();

		totalWidth = std::max(widthCnt, widthLst);

		totalHeight = 4 * m_border;
		totalHeight += std::max(m_textSel->GetSize().GetHeight(), m_btnNextArgL->GetSize().GetHeight()); // Max of the control line
		totalHeight += m_textArgLst->GetSize().GetHeight(); // Arg list height
	}

	if(totalWidth < 100)
		totalWidth = 100;

	//Hide();
	SetSize(wxSize(totalWidth, totalHeight));
	if(reposition)
		UpdatePosition();

	//Show();
	Refresh();
}

void GPPopupArgWindow::UpdatePosition(){
	GPPoint startPoint = m_gui->GetArgListPopupPosition();
	GPPoint endPoint = m_gui->GetArgListPopupEndPosition();
	int lineHeight = m_gui->GetEditorLineHeight() + (endPoint.y - startPoint.y);

	wxPoint lbTopLeft = wxPoint(startPoint.x, startPoint.y + lineHeight);//GetPosition();
	wxSize  lbSz = GetSize() ;
	wxPoint lbBottomRight(lbTopLeft.x + lbSz.GetWidth(),lbTopLeft.y + lbSz.GetHeight());
	wxRect  lbRect(lbTopLeft, lbBottomRight);

	wxDisplay currentDisplay(wxDisplay::GetFromPoint(lbTopLeft));
	wxRect  screenRect = currentDisplay.GetClientArea();

	int leftCorner = lbTopLeft.x;
	int rightCorner = lbTopLeft.x + lbSz.GetWidth();
	int topCorner = lbTopLeft.y;
	int bottomCorner = lbTopLeft.y + lbSz.GetHeight();

	int screenLeftCorner = screenRect.GetX();
	int screenRightCorner = screenRect.GetX() + screenRect.GetWidth();
	int screenTopCorner = screenRect.GetY();
	int screenBottomCorner = screenRect.GetY() + screenRect.GetHeight();

	if(topCorner < screenTopCorner){
		if(startPoint.y > screenTopCorner){
			topCorner = startPoint.y;
		}else{
			topCorner = screenTopCorner;
		}
	}else if(bottomCorner > screenBottomCorner){
		if(startPoint.y < screenBottomCorner){
			topCorner = startPoint.y - (bottomCorner - topCorner);
		}else{
			topCorner -= screenBottomCorner - bottomCorner;
		}
	}

	if(leftCorner < screenLeftCorner){
		leftCorner = screenLeftCorner;
	}else if(rightCorner > screenRightCorner){
		leftCorner += screenRightCorner - rightCorner;
	}

	wxPoint showPos(leftCorner, topCorner);
	if(showPos != GetPosition())
		SetPosition( showPos );
}

void GPPopupArgWindow::UpdateEnumList(){
	std::list<FuncDesc>::iterator it = m_lstArgs.begin();
	if(m_nCurrentItem >= 0 && m_nCurrentItem < (int)m_lstArgs.size())
		std::advance(it, m_nCurrentItem);
	else
		return;

	std::list<std::string>::iterator itt = it->params.begin();
	if(m_nCurrentArg >= 0 && m_nCurrentArg < (int)it->params.size()){
		std::advance(itt, m_nCurrentArg);
	}else{
		if(m_lstEnumList->IsShown())
			ShowEnumList(false);
		ResetEnumList();
		return;
	}

	std::set<std::string> selLst;
	m_gui->GetEnumList(*itt, selLst);

	if(!selLst.empty()){
		SetEnumList(selLst);
		if(IsShown() && !(m_lstEnumList->IsShown())){
			ShowEnumList();
		}
	}else{
		if(m_lstEnumList->IsShown())
			ShowEnumList(false);
		ResetEnumList();
	}
}

void GPPopupArgWindow::DoGetPosition(int *x, int *y) const{
#ifdef _WINDOWS
	// MSW thinks that window's position in screen coordinates, but
	// the position of a "top level" window such as this should be in
	// client coordinates. To make this  window work correct under MSW
	// Popup's base class function sould be used!
	wxPopupWindowBase::DoGetPosition(x, y);
#else// Linux
	wxPopupWindow::DoGetPosition(x, y);
#endif
}

bool GPPopupArgWindow::Show(bool show){
	if (show)
	{
		wxDisplay currentDisplay(wxDisplay::GetFromPoint(GetPosition()));
		wxRect  screenRect = currentDisplay.GetClientArea();
		// Do not show anything if screen is not defined!
		// It is possible when text cursor is out of screen.
		if(screenRect.GetWidth() == 0 || screenRect.GetHeight() == 0 || m_lstArgs.empty())
			show = false;
	}
	bool ret = wxPopupWindow::Show(show);
	if(show && m_lstEnumList->GetItemCount()){
		ShowEnumList(true);
	}

	return ret;
}

void GPPopupArgWindow::Popup(wxWindow *focus){
	if(m_nCurrentItem < 0 && m_lstArgs.size() > 0){
		m_nCurrentItem = 0;
	}

	GPPoint pnt = m_gui->GetArgListPopupPosition();

	wxPoint position(pnt.x, pnt.y);
	wxSize offset(0, m_gui->GetEditorLineHeight());
	position += offset;

	if(IsShown()){
		ReleaseMouse();
		Hide();
	}

	if(position != GetPosition())
		SetPosition(position);

	if( UpdateArgs()){
		Show();
		if(!HasCapture()){
			if(IsShown()){
				CaptureMouse();
			}
		}
	}else{
		Dismiss();
	}
}

void GPPopupArgWindow::Dismiss(){
	if(m_lstEnumList->IsShown()){
		m_lstEnumList->Dismiss();
	}

	ReleaseMouse();
	Hide();
}

void GPPopupArgWindow::CaptureMouse(){
	if(!HasCapture()){
		SetCursor(*wxSTANDARD_CURSOR);
		wxPopupWindow::CaptureMouse();
	}
}

void GPPopupArgWindow::TemporaryReleaseMouse(){
	while(HasCapture())
		wxPopupWindow::ReleaseMouse();
}

void GPPopupArgWindow::ReleaseMouse(){
	Hide();
	while(HasCapture())
		wxPopupWindow::ReleaseMouse();
}

void GPPopupArgWindow::SetFocus(){
	//if(m_lstEnumList->IsShown()){
		//CaptureMouse();
	//}
}

void GPPopupArgWindow::SetPosition(const wxPoint &position){
	wxPopupWindow::SetPosition(position);
	if(IsEnumListShown()){
		m_lstEnumList->UpdatePosition();
	}
}

void GPPopupArgWindow::HasMouseDragElement(wxMouseEvent &event){
	static int sGuard = 0;
	wxRecursionGuard grd(sGuard);
	if(grd.IsInside()){
		return;
	}

	event.Skip();

	if(event.ButtonUp(wxMOUSE_BTN_LEFT)){
		wxRect rect = GetScreenRect();
		wxRect rectEnum(0,0,0,0);
		if(m_lstEnumList->IsShown()){
			rectEnum = m_lstEnumList->GetScreenRect();
		}

		wxPoint pnt = event.GetPosition();
		if( (!rect.Contains(pnt)) && (!rectEnum.Contains(pnt)) ){
			if(!HasCapture()){
				CaptureMouse();
			}
			event.Skip(false);
		}
	}
}

void GPPopupArgWindow::OnMouse(wxMouseEvent& event){
	static int sGuard = 0;
	wxRecursionGuard grd(sGuard);
	if(grd.IsInside()){
		return;
	}
	wxRect rect = GetScreenRect();
	wxRect rectEnum(0,0,0,0);
	if(m_lstEnumList->IsShown()){
		rectEnum = m_lstEnumList->GetScreenRect();
	}
	wxPoint pnt = ClientToScreen(event.GetPosition());

	if( (!rect.Contains(pnt)) && (!rectEnum.Contains(pnt)) ){
		wxMouseEvent event2(event);
		m_lstEnumList->ScreenToClient(&event2.m_x, &event2.m_y);
		event2.SetEventObject(m_lstEnumList);

		if(event.Leaving() || event2.Leaving() || event.ButtonUp(wxMOUSE_BTN_LEFT)){
			if(!HasCapture()){
				CaptureMouse();
			}
		}
		if(event.LeftDown() || event.RightDown() || event.MiddleDown()){
			Dismiss();
			return;
		}

		SetCursor(*wxSTANDARD_CURSOR);

	}else{
		TemporaryReleaseMouse();
	}

	if(event.GetWheelRotation() != 0){
		ScrollArgList(event.GetWheelRotation());
	}
	event.Skip();
}

void GPPopupArgWindow::OnPaint(wxPaintEvent &event){
	wxPaintDC dc(this);
	wxPen oldPen = dc.GetPen();
	dc.SetPen(wxPen(*wxBLACK));
	dc.DrawRectangle(GetClientRect());
	dc.SetPen(oldPen);

	event.Skip(false);
}

void GPPopupArgWindow::OnBtnNext(wxCommandEvent &event){
	ShowNextArgList();
}

void GPPopupArgWindow::OnBtnPrev(wxCommandEvent &event){
	ShowPrevArgList();
}


void GPPopupArgWindow::CreateHorizontalLayout(){
	wxBoxSizer* mainSizer;
	mainSizer = new wxBoxSizer( wxVERTICAL );
	
	wxBoxSizer* controlSizer;
	controlSizer = new wxBoxSizer( wxHORIZONTAL );
	
	controlSizer->Add( m_btnNextArgL, 0, wxALIGN_LEFT|wxALIGN_TOP|wxALL, m_border );
	controlSizer->Add( m_textSel, 0, wxALIGN_LEFT|wxALIGN_TOP|wxALL, m_border );
	controlSizer->Add( m_btnPrevArgL, 0, wxALIGN_LEFT|wxALIGN_TOP|wxALL, m_border );

	GPTextCtrl *temp = m_textArgLst;
	m_textArgLst = new GPTextCtrl( this, gpID_ARG_LST, wxT(""), wxDefaultPosition, wxDefaultSize, wxRE_READONLY | wxBORDER_NONE | wxALIGN_LEFT | wxRE_MULTILINE );

	if(temp != NULL)
		delete temp;

	controlSizer->Add( m_textArgLst, 1, +wxEXPAND|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, m_border );

	mainSizer->Add( controlSizer, 1, +wxALL|wxALIGN_CENTER_VERTICAL|wxEXPAND, 0 );
	
	// Old sizer will be deleted automatically, it is granded via SetSizer's
	// second argument which is true by default
	this->SetSizerAndFit ( mainSizer );
	this->Layout();
	this->Centre( wxBOTH );

	m_bIsHorizontal = true;
}

/********************************************************************
*					End of Arg Window Class							*
********************************************************************/


/********************************************************************
*					Other/Global Functions							*
********************************************************************/

// This function used to convert element type(LM_MEMB_PUBLIC_FUNC) to image type(IMG_PUBLIC_FUNCTION).
int ElemTypeToImageType(int elemType){
	int imgType = IMG_UNKNOWN;

	switch(elemType){
		case	LM_LOC_FUNC:
		{
			imgType = IMG_FUNCTION;
			break;
		}
		case	LM_GLB_FUNC:
		{
			imgType = IMG_FUNCTION;
			break;
		}
		case	LM_MEMB_PUBLIC_FUNC:
		{
			imgType = IMG_PUBLIC_FUNCTION;
			break;
		}
		case	LM_MEMB_PRIVATE_FUNC:
		{
			imgType = IMG_PRIVATE_FUNCTION;
			break;
		}
		case	LM_MEMB_PROTECTED_FUNC:
		{
			imgType = IMG_PROTECTED_FUNCTION;
			break;
		}

		case	LM_CLASS:
		{
			imgType = IMG_CLASS;
			break;
		}
		case	LM_NAMESPACE:
		{
			imgType = IMG_NAMESPACE;
			break;
		}
		case	LM_ENUM:
		{
			imgType = IMG_ENUM;
			break;
		}
		case	LM_STRUCT:
		{
			imgType = IMG_STRUCT;
			break;
		}
		case	LM_MACROS:
		{
			imgType = IMG_MACROS;// At this point there is no 
			break;
		}
		case	LM_TYPEDEF:
		{
			imgType = IMG_TYPEDEF;
			break;
		}
		case	LM_TEMPLATE:
		{
			imgType = IMG_MACROS;// At this point there is no 
			break;
		}

		case	LM_LOC_VAR:
		{
			imgType = IMG_VARIABLE;
			break;
		}
		case	LM_GLB_VAR:
		{
			imgType = IMG_VARIABLE;
			break;
		}
		case	LM_MEMB_PUBLIC_VAR:
		{
			imgType = IMG_PUBLIC_VARIABLE;
			break;
		}
		case	LM_MEMB_PRIVATE_VAR:
		{
			imgType = IMG_PRIVATE_VARIABLE;
			break;
		}
		case	LM_MEMB_PROTECTED_VAR:
		{
			imgType = IMG_PROTECTED_VARIABLE;
			break;
		}
		default:
		{
			break;
		}
	}

	return imgType;
}
