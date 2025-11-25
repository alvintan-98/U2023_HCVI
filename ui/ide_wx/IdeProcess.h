/*
** Copyright (C) Trillium A Division of LTXC 2007
**               ALL RIGHTS RESERVED
**
** Author: Val  Greene
** Module: IdeProcess.h
** Created: Feb 26, 2007
*/
/** Description:
**
*/

#pragma once

#ifndef _WX_PROCESSH__
#include <wx/process.h>
#endif

#ifndef _WX_TXTSTREAM_H_
#include "wx/txtstrm.h"
#endif

#include <IdeFrame.h>

class IdeTranscript;
class CompileProcess;
class FocusTextCtrl;
class IdePsList;
class IdeDebugDocument;
class IdeCtagsDocument;

/// @warn if you add a new process type you MUST update
/// the method "bool IdeFrame::HandleProcessInput()". really.
/// its in IdeFrame.cpp


class IdeProcess : public wxProcess
{
  DECLARE_CLASS(IdeProcess)

 protected:
  IdeFrame *m_parent;
  wxString m_cmd;
  
 public:
  IdeProcess( IdeFrame *parent, const wxString& cmd)
    : wxProcess((wxEvtHandler*)parent, parent ? parent->GetId() : wxID_ANY ), 
    m_parent(parent),
    m_cmd(cmd)
    {
    }
  virtual ~IdeProcess() { m_parent = NULL; }
  // instead of overriding this virtual function we might as well process the
  // event from it in the frame class - this might be more convenient in some
  // cases
  virtual bool HasInput() = 0;
  virtual wxString *GetCmd(); 
  virtual IdeFrame *GetFrame() const { return m_parent; }
  virtual void LostGUI() { }  // tell process that the gui controls are going or gone
};

/** a command process executes a command, and routes
stdout, stderr to the console window.
*/
class CommandProcess : public IdeProcess
{
  DECLARE_CLASS(CommandProcess)

 protected:
 
 public:
  CommandProcess( IdeFrame *parent, const wxString& cmd)
    : IdeProcess( parent, cmd ) 
    {
      Redirect();
    }
  
  // instead of overriding this virtual function we might as well process the
  // event from it in the frame class - this might be more convenient in some
  // cases
  virtual void OnTerminate(int pid, int status);
  virtual bool HasInput();
};

/** a compile process executes a command and the expectation is
that the raw output is stuffed into a filter, so the output can be 
categorized and fed into a list, and the list can be used to interact
with the captured data.
*/
class CompileProcess : public IdeProcess
{
  DECLARE_CLASS(CompileProcess)

 protected:
   IdeTranscript *m_list;
   bool m_is_success;
   bool m_ensureVisible;
   
 public:
  CompileProcess( IdeFrame *parent, IdeTranscript *list, const wxString& cmd)
    : IdeProcess( parent, cmd ), m_is_success(true), m_ensureVisible(false),
    m_list(list)
    {
      Redirect();
    }
  
  virtual ~CompileProcess();// { m_list = NULL; }

  // ensureVisible set to true causes the transcript to keep the cursor at the bottom
  virtual void EnsureVisible(bool ensureVisible) { m_ensureVisible = ensureVisible;}

  // instead of overriding this virtual function we might as well process the
  // event from it in the frame class - this might be more convenient in some
  // cases
  virtual void OnTerminate(int pid, int status);
  virtual bool HasInput();
  virtual void LostGUI(); // tell process that the wxlist is going or gone
};

/** a listlog process executes a command and the expectation is
that the raw output is captured in a log (not the console) and is 
also stuffed into a filter, so the output can be categorized and fed 
into a list, and the list can be used to interact with the captured data.
*/
class ListLogProcess : public IdeProcess
{
  DECLARE_CLASS(ListLogProcess)

 protected:
   IdeTranscript *m_list;
   FocusTextCtrl *m_log;
   char m_buffer[8196];
   
 public:
  ListLogProcess( IdeFrame *parent, IdeTranscript *list, FocusTextCtrl *log, const wxString& cmd)
    : IdeProcess( parent, cmd ), 
    m_list(list),
    m_log(log)
    {
      memset ( m_buffer, 0, sizeof (m_buffer) );
      Redirect();
    }
   virtual ~ListLogProcess() { m_list = NULL; m_log = NULL; }
  // instead of overriding this virtual function we might as well process the
  // event from it in the frame class - this might be more convenient in some
  // cases
  virtual void OnTerminate(int pid, int status);
  virtual bool HasInput();
};


/** a ps process executes a command and the expectation is
that the raw output is stuffed into a list to select a
process by pid.
*/
class PsProcess : public IdeProcess
{
  DECLARE_CLASS(PsProcess)

 protected:
   IdePsList *m_list;
   char m_buffer[8196];
     
 public:
  PsProcess( IdeFrame *parent, IdePsList *list, const wxString& cmd )
    : IdeProcess( parent, cmd ), 
    m_list(list)
    {
      memset ( m_buffer, 0, sizeof (m_buffer) );
      Redirect();
    }
   virtual ~PsProcess() { m_list = NULL; }
  // instead of overriding this virtual function we might as well process the
  // event from it in the frame class - this might be more convenient in some
  // cases
  virtual void OnTerminate(int pid, int status);
  virtual bool HasInput();
};

/** a string process executes a command and the  
raw output is stuffed into a wxstring.
*/
class StringProcess : public IdeProcess
{
  DECLARE_CLASS(StringProcess)
 protected:
    wxString m_string;
 public:
  StringProcess( IdeFrame *parent, const wxString& cmd )
    : IdeProcess( parent, cmd ), m_string()
    {
      Redirect();
    }
  
  // instead of overriding this virtual function we might as well process the
  // event from it in the frame class - this might be more convenient in some
  // cases
  virtual void OnTerminate(int pid, int status);
  virtual bool HasInput();
  virtual wxString GetString() { return m_string; }
};


/** a ps process executes a command and the expectation is
that the raw output is stuffed into a list to select a
process by pid.
*/
class DebuggerProcess : public IdeProcess
{
  DECLARE_CLASS(DebuggerProcess)
  IdeDebugDocument * m_doc;
  wxString m_input;  // to send to process
  wxString m_output; // to get from process, <CR> terminated....
  wxString m_exit;   // destructor exit command, if not debugger process is still up
 
 protected:
      
 public:
  DebuggerProcess( IdeFrame *parent, IdeDebugDocument *doc, const wxString& cmd , const wxString& ecmd )
    : IdeProcess( parent, cmd ),
    m_doc(doc),
    m_input(),
    m_output(),
    m_exit(ecmd)
  {
    Redirect();
  }
  
  virtual ~DebuggerProcess();
  // instead of overriding this virtual function we might as well process the
  // event from it in the frame class - this might be more convenient in some
  // cases
  virtual void OnTerminate(int pid, int status);
  virtual bool HasInput();
  void SendCommand(const wxString& text) {       
      wxOutputStream *os = GetOutputStream();
      if ( os )
      {
	  wxTextOutputStream tos(*os);
	  tos.WriteString(text);
      }
  }
};



/** 125883 a process executes a command and the expectation is
    that the raw output is stuffed into a filter, so the output can be 
    categorized and fed into a list, and the list can be used to interact
    with the captured data.
*/
class CscopeProcess : public IdeProcess
{
  DECLARE_CLASS(CscopeProcess)
    
  protected:
  IdeFileResults *m_list;
  wxString m_string;
  
  const wxString &postprocess_line ( const wxString &resultx );
  

 public:
  CscopeProcess( IdeFrame *parent, IdeFileResults *list, const wxString& cmd)
    : IdeProcess( parent, cmd ), 
    m_list(list),
    m_string()
      {
	Redirect();
      }
  
    // instead of overriding this virtual function we might as well process the
    // event from it in the frame class - this might be more convenient in some
    // cases
    virtual void OnTerminate(int pid, int status);
    virtual bool HasInput();
};


/** 126092 Keep track of the ctags process. Invoke a function to
 *         read the output file when the process terminates.
*/
class CtagsProcess : public IdeProcess
{
  DECLARE_CLASS(CtagsProcess)
  protected:

    IdeCtagsDocument *m_doc;

 public:
  CtagsProcess( IdeFrame *parent, IdeCtagsDocument *doc, const wxString& cmd)
      : IdeProcess( parent, cmd ), 
        m_doc(doc)
      {
	Redirect();
      }
    virtual void OnTerminate(int pid, int status);
    virtual bool HasInput();
};


