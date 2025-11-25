/////////////////////////////////////////////////////////////////////////////
// Name:        rts_list.cpp 
// Purpose:     wx version of real time stats
// Author:      
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_STATUS_H  
#endif
#ifndef RTS_MAIN_H
#include <rts_main.h>
#endif

#define RTS_SBAR_MAX 7

IMPLEMENT_CLASS( RtsStatusBar, wxStatusBar )

BEGIN_EVENT_TABLE ( RtsStatusBar, wxStatusBar )
EVT_SIZE(RtsStatusBar::OnSize)
END_EVENT_TABLE ()

RtsStatusBar::RtsStatusBar(wxWindow *parent, const wxWindowID id)
: wxStatusBar(parent, id), m_frame((MainFrame*)parent)
{
	const int _widths[RTS_SBAR_MAX] = {
						  24,    // status icon
						  200,   // status text
						  -1,    // general status bar text (autosize)
						  85,    // the envision icon
						  130,   // progress text
						  100,   // progress bar
						  25 };  // room for the gripper
	const int _styles[RTS_SBAR_MAX] = {
						  wxSB_FLAT, // status icon
						  wxSB_FLAT, // status text
						  wxSB_FLAT,   // general status bar text (autosize)
						  wxSB_FLAT,  // the envision icon
						  wxSB_FLAT,  // the progress text
						  wxSB_FLAT,  // the progress bar
						  wxSB_FLAT }; // room for the gripper

	SetFieldsCount (RTS_SBAR_MAX);
	SetStatusWidths(RTS_SBAR_MAX, _widths);
	SetStatusStyles(RTS_SBAR_MAX, _styles);

	wxBitmap defaultBitmap1(20,20);
	wxBitmap defaultBitmap2(82,20);
	wxRect rect;

	// Tester status icon
	GetFieldRect( 0, rect );
	m_status_icon = new wxStaticBitmap( this, wxID_ANY,defaultBitmap1,wxPoint(rect.x, rect.y),
								 wxSize(rect.width, rect.height) );

	//Tester status text
	GetFieldRect( 1, rect );
	m_status_text = new wxStaticText(this, wxID_ANY, wxEmptyString, wxPoint(rect.x, rect.y),
								 wxSize(rect.width, rect.height), wxALIGN_LEFT);

	// General status bar
	GetFieldRect( 2, rect );
	m_text = new wxStaticText(this, wxID_ANY, wxEmptyString, wxPoint(rect.x, rect.y),
								 wxSize(rect.width, rect.height), wxALIGN_CENTRE);

	// enVision icon
	GetFieldRect( 3, rect );
	m_envision_icon = new wxStaticBitmap( this, wxID_ANY, defaultBitmap2, wxPoint(rect.x, rect.y),
								 wxSize(rect.width, rect.height) );

	// Progress text
	GetFieldRect( 4, rect );
	m_progress_text = new wxStaticText(this, wxID_ANY, wxEmptyString, wxPoint(rect.x, rect.y),
								 wxSize(rect.width, rect.height), wxALIGN_RIGHT);

	// Progress bar
	GetFieldRect( 5, rect );
	m_gauge = new wxGauge ( this, wxID_ANY, 100, wxPoint(rect.x, rect.y),
								 wxSize(rect.width, rect.height), wxGA_SMOOTH|wxGA_HORIZONTAL|wxNO_BORDER );
}


RtsStatusBar::~RtsStatusBar()
{

}


void RtsStatusBar::HideProgressBar()
{
	wxRect rect;
	const int _widths[RTS_SBAR_MAX] = {
						  24,   // status icon
						  200,  // status text
						  -1,   // general status bar text (autosize)
						  85,   // the envision icon
						   0, 	// progress text
						   0,   // progress bar
						  25 }; // room for the gripper

	SetStatusWidths(RTS_SBAR_MAX, _widths);

	GetFieldRect( 0, rect ); // use position index, not id! -- light
	m_status_icon->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 1, rect ); // use position index, not id! -- text
	m_status_text->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 2, rect ); // use position index, not id! -- text
	m_text->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 3, rect ); // use position index, not id! -- icon
	m_envision_icon->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 4, rect ); // use position index, not id! -- gauge
	m_progress_text->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 5, rect ); // use position index, not id! -- gauge
	m_gauge->SetSize(rect.x, rect.y, rect.width, rect.height);

	m_progress_text->Hide();
	m_gauge->Hide();
//	m_envision_icon->Show();
	Connect(wxEVT_ENTER_WINDOW, wxMouseEventHandler(RtsStatusBar::OnLogoMouseEnter),(wxObject*) NULL, this);
	Connect(wxEVT_LEAVE_WINDOW, wxMouseEventHandler(RtsStatusBar::OnLogoMouseLeave),(wxObject*) NULL, this);
	Refresh(true);
	Update();
	m_envision_icon->Show();
}


void RtsStatusBar::ShowProgressBar()
{
	wxRect rect;
	const int _widths[RTS_SBAR_MAX] = {
						  24,   // status icon
						  200,  // status text
						  -1,   // general status bar text (autosize)
						   0,	// the envision icon
						  130, 	// progress text
						  100,	// progress bar
						  25 }; // room for the gripper

	SetStatusWidths(RTS_SBAR_MAX, _widths);

	GetFieldRect( 0, rect ); // use position index, not id! -- light
	m_status_icon->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 1, rect ); // use position index, not id! -- text
	m_status_text->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 2, rect ); // use position index, not id! -- text
	m_text->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 3, rect ); // use position index, not id! -- icon
	m_envision_icon->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 4, rect ); // use position index, not id! -- gauge
	m_progress_text->SetSize(rect.x, rect.y, rect.width, rect.height);
	GetFieldRect( 5, rect ); // use position index, not id! -- gauge
	m_gauge->SetSize(rect.x, rect.y, rect.width, rect.height);

	m_envision_icon->Hide();
	m_progress_text->Show();
	m_gauge->Show();
    Disconnect(wxEVT_ENTER_WINDOW, wxMouseEventHandler(RtsStatusBar::OnLogoMouseEnter),(wxObject*) NULL, this);
    Disconnect(wxEVT_LEAVE_WINDOW, wxMouseEventHandler(RtsStatusBar::OnLogoMouseLeave),(wxObject*) NULL, this);
	Refresh(true);
	Update();
}


void RtsStatusBar::SetText(const wxString& msg)
{
  m_text->SetLabel(msg);
}


void RtsStatusBar::SetText(const wxString& msg,const wxColour& color)
{
	wxTextAttr 	style;
	wxFont 		font;
	font = GetFont(); 			// Get default font
	font.SetWeight(wxBOLD );	// Make it bold
	m_text->SetFont(font);

	SetTextColor(color);
	SetText(msg);
}


void RtsStatusBar::SetTextColor(const wxColour& color)
{
	m_text->SetForegroundColour(color);
}

void RtsStatusBar::SetStatusLight(wxBitmap& bitmap)
{
  if(bitmap.IsOk() && m_status_icon)
  {
    wxRect rect;
    GetFieldRect( 0, rect ); // use position index, not id! -- light
    m_status_icon->SetBitmap(bitmap);
    m_status_icon->SetSize(rect.x, rect.y, rect.width, rect.height);
    Refresh(true);
    Update();
  }
}


void RtsStatusBar::SetLogo(wxBitmap& bitmap)
{
  if(bitmap.IsOk() && m_envision_icon)
   {
      wxRect rect;
      GetFieldRect( 3, rect ); // use position index, not id! -- icon
      m_envision_icon->SetSize(rect.x, rect.y, rect.width, rect.height);
      m_envision_icon->SetBitmap(bitmap);
      Refresh(true);
      Update();
   }
}


/**
 * OnSize event handler
 * 
 * @param event
 */
void RtsStatusBar::OnSize(wxSizeEvent& event)
{
  wxRect rect;
  GetFieldRect( 0, rect ); // use position index, not id! -- light
  m_status_icon->SetSize(rect.x, rect.y, rect.width, rect.height);
  GetFieldRect( 1, rect ); // use position index, not id! -- text
  m_status_text->SetSize(rect.x, rect.y, rect.width, rect.height);
  GetFieldRect( 2, rect ); // use position index, not id! -- text
  m_text->SetSize(rect.x, rect.y, rect.width, rect.height);
  GetFieldRect( 3, rect ); // use position index, not id! -- icon
  m_envision_icon->SetSize(rect.x, rect.y, rect.width, rect.height);
  GetFieldRect( 4, rect ); // use position index, not id! -- gauge
  m_progress_text->SetSize(rect.x, rect.y, rect.width, rect.height);
  GetFieldRect( 5, rect ); // use position index, not id! -- gauge
  m_gauge->SetSize(rect.x, rect.y, rect.width, rect.height);
  Refresh(true);
  Update();
  //event.Skip();
}


/*
 * Logo fun
 */
void RtsStatusBar::OnLogoMouseEnter(wxMouseEvent& event)
{
	wxRect rect;
	wxString logo_path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "os_logo2.png" );
	if (logo_path != wxEmptyString){
		wxImage image (logo_path, wxBITMAP_TYPE_PNG);
		wxBitmap bm = (image);
		SetLogo(bm);
	}
}


/*
 * Logo fun
 */
void RtsStatusBar::OnLogoMouseLeave(wxMouseEvent& event)
{
	wxRect rect;
	wxString logo_path = m_frame->WxFindFile(getenv("BITMAP_PATH"), "rts_icons", "os_logo1.png" );
	if (logo_path != wxEmptyString){
		wxImage image (logo_path, wxBITMAP_TYPE_PNG);
		wxBitmap bm = (image);
		SetLogo(bm);
	}
}
