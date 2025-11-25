/*
** Copyright (C) Trillium A Division of LTX 2007
**               ALL RIGHTS RESERVED
**
** Author: Val  Greene
** Module: IdeStatusbar.h
** Created: Feb 26, 2007
*/

/**  
     This is the custom status bar with a completion bar (gauge)
     the status bar id == IDE_IDESTATUSBAR
     the status bar gauge id == IDE_IDESTATUSGAUGE

*/

#ifndef IDESTATUSBAR_H
#define IDESTATUSBAR_H

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef _WX_STATUSBR_H_BASE_
#include <wx/statusbr.h>
#endif
#ifndef _WX_GAUGE_H_BASE_
#include <wx/gauge.h>
#endif

#include <wx/statbmp.h>

// status fields
#define IDE_MESSAGE_FIELD  0
#define IDE_STATE_FIELD    1
#define IDE_DEBUGGER_FIELD 2  // reorganized SPR 127885 MEM
#define IDE_MODE_FIELD     3
#define IDE_GUAGE_FIELD    4

// SPR 127885 MEM defined messages for the debugger field
#define DBGGR_STATE_OFF   -1
#define DBGGR_STATE_ATTACH 0
#define DBGGR_STATE_ON     1

class IdeStatusBar : public wxStatusBar
{
 private:
  wxGauge *m_gauge;  // completion gauge
  //  wxStaticBitmap *m_debugstatus; // debugger status icons
  int m_debugvalue; // current debugger icon value
  int m_completion; // cached completion value


  int m_tp_state;// last test program state we moved to   SPR 127885 MEM
  bool m_locked; // state changes while in this mode are ignored   SPR 127885 MEM

 public:
  IdeStatusBar(wxWindow *parent, wxWindowID id);
  virtual ~IdeStatusBar();
  void OnSize(wxSizeEvent& event); // event handlers
  virtual wxGauge *getGauge() { return m_gauge; }
  virtual void SetValue ( int completion );

  // API to handle the various state fields including locking/unlocking the state.SPR 127885 MEM
  virtual void SetLockState(bool);
  virtual bool GetLockState() {return m_locked;}
  virtual void SetTestProgramState(int state);
  virtual int GetTestProgramState() {return m_tp_state;}
  virtual void SetDebuggerState(int db_state);
  
  virtual int GetValue(); // returns completion value
  virtual void PulseStatusGauge(); // api to call to make the ststus gauge animate

  DECLARE_EVENT_TABLE()
};

/*
** Local Variables:
** c-file-style: "Ellemtel"
** mode: c
** End:
*/
#endif
