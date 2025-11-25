//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeStatusbar.cpp
// Created: Jan 11, 2007
// Description:
//  custom status bar for the ide  

#define IDE_SBAR_MAX 6
 
#ifndef IDESTATUSBAR_H
#include "IdeStatusbar.h"
#endif

#ifndef IDEIDS_H
#endif

#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif

#ifndef IDEDEBUGSERVICE_H
#include <IdeDebugService.h>
#endif

static const char *dbug_ukwn[]={
"18 18 3 1",
". c None",
"a c #a0a0a0",
"# c #c3c3c3",
"..................",
".....########.....",
"....##########....",
"...############...",
"..##############..",
"..##############..",
".###############a.",
".###############a.",
".###############a.",
".###############a.",
".###############a.",
".###############a.",
"..#############a..",
"..#############a..",
"...###########a...",
"....#########a....",
".....aaaaaaaa.....",
".................."};

static const char *dbug_dcon[]={
"18 18 3 1",
". c None",
"a c #008080",
"# c #00c0c0",
"..................",
".....########.....",
"....##########....",
"...############...",
"..##############..",
"..##############..",
".###..###.....##a.",
".###..###.....##a.",
".###...###....##a.",
".###....###...##a.",
".###.....###..##a.",
".###.....###..##a.",
"..#############a..",
"..#############a..",
"...###########a...",
"....#########a....",
".....aaaaaaaa.....",
".................."};


static const char *dbug_conn[]={
"18 18 3 1",
". c None",
"a c #008080",
"# c #00c0c0",
"..................",
".....########.....",
"....##########....",
"...############...",
"..##############..",
"..##############..",
".####........###a.",
".####........###a.",
".####........###a.",
".####........###a.",
".####........###a.",
".####........###a.",
"..#############a..",
"..#############a..",
"...###########a...",
"....#########a....",
".....aaaaaaaa.....",
".................."};

static const char *dbug_targ[]={
"18 18 3 1",
". c None",
"a c #008080",
"# c #00c0c0",
"..................",
".....########.....",
"....##########....",
"...############...",
"..##############..",
"..##############..",
".#####......####a.",
".#####......####a.",
".#######..######a.",
".#######..######a.",
".#######..######a.",
".#######..######a.",
"..######..#####a..",
"..#############a..",
"...###########a...",
"....#########a....",
".....aaaaaaaa.....",
".................."};


static const char *dbug_run[]={
"18 18 3 1",
". c None",
"a c #008000",
"# c #00c000",
"..................",
".....########.....",
"....##########....",
"...############...",
"..##############..",
"..####.#########..",
".#####...#######a.",
".#####.....#####a.",
".#####.......###a.",
".#####.......###a.",
".#####.....#####a.",
".#####...#######a.",
"..####.########a..",
"..#############a..",
"...###########a...",
"....#########a....",
".....aaaaaaaa.....",
".................."};

static const char *dbug_stop[]={
"18 18 3 1",
". c None",
"a c #585858",
"# c #808080",
"..................",
".....########.....",
"....##########....",
"...############...",
"..##############..",
"..###...##...###..",
".####...##...###a.",
".####...##...###a.",
".####...##...###a.",
".####...##...###a.",
".####...##...###a.",
".####...##...###a.",
"..###...##...##a..",
"..#############a..",
"...###########a...",
"....#########a....",
".....aaaaaaaa.....",
".................."};










BEGIN_EVENT_TABLE(IdeStatusBar, wxStatusBar)
  EVT_SIZE(IdeStatusBar::OnSize)
END_EVENT_TABLE()

IdeStatusBar::IdeStatusBar(wxWindow *parent, wxWindowID id)
    : wxStatusBar(parent, id),
      m_gauge(NULL),
      // m_debugstatus(NULL),
      m_debugvalue(-1),
      m_completion(0),
      m_locked(false), // SPR 127885 MEM
      m_tp_state(0)    // SPR 127885 MEM
{
  static const int _widths[IDE_SBAR_MAX] = { -1,   // general status bar text (autosize)
               160,  // test program state // SPR 127885 MEM
               130,  // the debugger status // SPR 127885 MEM
					     150,  // text editor stats (row/col/owi)
 					     100,  // the gauge
  					     40 }; // room for the gripper
  SetFieldsCount(IDE_SBAR_MAX);
  SetStatusWidths(IDE_SBAR_MAX, _widths);
  m_gauge = new wxGauge( this, 
			 IDE_IDESTATUSGAUGE, 
			 100, 
			 wxDefaultPosition, 
			 wxDefaultSize, 
			 +wxGA_HORIZONTAL|wxNO_BORDER,
			 wxDefaultValidator,
		         "StatusGauge" );
  
  //  m_debugstatus = new wxStaticBitmap(this, IDE_IDESTATUSDEBUG, wxBitmap(dbug_ukwn));
}

IdeStatusBar::~IdeStatusBar()
{
  if (m_gauge)
    {
      delete m_gauge;
      m_gauge = NULL;
    }
//   if (m_debugstatus)
//     {
//       delete m_debugstatus;
//       m_debugstatus  = NULL;
//     }
}

void IdeStatusBar::OnSize(wxSizeEvent& event)
{
  //  fprintf ( stderr,  "IdeStatusBar::OnSize() m_gauge = 0x%X\n", m_gauge );
  if ( !m_gauge ) return;
  //if ( !m_debugstatus ) return;
  wxRect rect;
  GetFieldRect( IDE_MODE_FIELD, rect ); // yo! use position index, not id! --debug stats
  GetFieldRect( IDE_STATE_FIELD, rect ); // yo! use position index, not id!  --stc field
  GetFieldRect( IDE_DEBUGGER_FIELD, rect ); // yo! use position index, not id! --debug stats
  GetFieldRect( IDE_GUAGE_FIELD, rect ); // yo! use position index, not id! -- guage
  m_gauge->SetSize(rect.x + 2, rect.y + 2, rect.width - 4, rect.height - 3);
  // m_debugstatus->SetSize(rect.x + 2, rect.y + 2, rect.width - 4, rect.height - 3);
  event.Skip();
}

void IdeStatusBar::SetValue ( int completion )
{
  if (completion == PULSE_STATUS && m_completion != PULSE_STATUS  ) 
    {
      // tell the frame to turn on the pulse timer
      IdeFrame *frame = (IdeFrame *)GetParent();
      if (frame)
	frame->startPulseTimer();
    }
  else  if (completion > PULSE_STATUS && m_completion == PULSE_STATUS ) 
    {
      // tell frame to turn off pulse timer
      IdeFrame *frame = (IdeFrame *)GetParent();
      if (frame)
	frame->stopPulseTimer();
     }
  
  if (m_gauge)
    {
      m_completion = completion;
      if (completion == PULSE_STATUS) 
	m_gauge->SetValue ( 1 );
      else
	m_gauge->SetValue ( completion );
    }
}

// SPR 127885 MEM sets the debugger field to the message corresponding to 1 of the 3 states.
void IdeStatusBar::SetDebuggerState(int db_state)
{
  wxString db_state_string = wxEmptyString;

  m_debugvalue = db_state;
  switch(m_debugvalue)
  {
    case DBGGR_STATE_OFF:
      db_state_string = wxT("Debugger OFF");
      break;
    case DBGGR_STATE_ATTACH:
      db_state_string = wxT("Attaching debugger");
      break;
    case DBGGR_STATE_ON:
      db_state_string = wxT("Debugger ON");
       break;
  }
  SetStatusText(db_state_string, IDE_DEBUGGER_FIELD );

}

// SPR 127885 MEM lock (true) sets the status bar to ignore any incoming changes of the state
// this is used when the debugger is stopped at a breakpoint or during the dwell operation.
// otherwise, the test program will show as running.
void IdeStatusBar::SetLockState(bool lockIt)
{
  m_locked = lockIt;
  if(!m_locked)
  {
    IdeFrame *frame = (IdeFrame *)GetParent();
    if (frame) frame->SetSyncState(EV_CURTP->GetState());
  }
}

// SPR 127885 MEM if not locked, convert the test program state to a state string and display it.
void IdeStatusBar::SetTestProgramState(int state)
{
  if(!m_locked && state != m_tp_state)
  { 
    m_tp_state = state;
    m_locked = false; 
    // intrepret the value as a test progr state 
    wxString msg = EV_Name_TP_State((EV_TESTPROGSTATE)state);
    msg.Find("Fault") != wxNOT_FOUND? SetBackgroundColour(*wxRED): SetBackgroundColour(*wxLIGHT_GREY);
    SetStatusText(msg, IDE_STATE_FIELD);
  }
}


int IdeStatusBar::GetValue()  // returns (cached) completion value
{
  return m_completion;
}

void IdeStatusBar::PulseStatusGauge()  // api to call to make the ststus gauge animate
{
  if (m_gauge)
    {
      m_gauge->Pulse(); 
    }
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
