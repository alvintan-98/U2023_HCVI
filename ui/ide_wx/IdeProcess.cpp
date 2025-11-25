//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeStatusbar.cpp
// Created: Jan 11, 2007
// Description:
//  custom status bar for the ide  

#include "IdeProcess.h"
#include "IdeDebugService.h"
#include "IdeCompileService.h"

#include <wx/tokenzr.h>

/** @warn if you add a new process type, you will have to 
edit IdeFrame.cpp bool IdeFrame::HandleProcessInput()
to make the process get i/o service
*/

/** @warn wxProcess::wxProcess information

wxProcess(wxEvtHandler *parent = NULL, int id = -1)  

  Constructs a process object. id is only used in the case you want to use 
wxWidgets events. It identifies this object, or another window that will 
receive the event. If the parent parameter is different from NULL, it will 
receive a wxEVT_END_PROCESS notification event (you should insert 
EVT_END_PROCESS macro in the event table of the parent to handle it) with 
the given id. (Unison uses this one.)

wxProcess(int flags)

  The second constructor creates an object without any associated parent 
(and hence no id neither) but allows to specify the flags which can have 
the value of wxPROCESS_DEFAULT or wxPROCESS_REDIRECT. Specifying the former 
value has no particular effect while using the latter one is equivalent 
to calling Redirect.

Parameters

   parent = The event handler parent.

   id = id of an event.

   flags  = either wxPROCESS_DEFAULT or wxPROCESS_REDIRECT

*/


IMPLEMENT_CLASS(IdeProcess, wxProcess)
IMPLEMENT_CLASS(CommandProcess, IdeProcess)
IMPLEMENT_CLASS(CompileProcess, IdeProcess)
IMPLEMENT_CLASS(ListLogProcess, IdeProcess)
IMPLEMENT_CLASS(PsProcess, IdeProcess)
IMPLEMENT_CLASS(StringProcess, IdeProcess)
IMPLEMENT_CLASS(DebuggerProcess, IdeProcess)
IMPLEMENT_CLASS(CscopeProcess, IdeProcess)
IMPLEMENT_CLASS(CtagsProcess, IdeProcess)

wxString *IdeProcess::GetCmd() 
{
  return &m_cmd;
}


/** a command process executes a command, and routes
stdout, stderr to the console window.
*/
bool CommandProcess::HasInput()
{
  bool hasInput = false;
  static wxChar buffer[4096];
   
  if ( IsInputAvailable() )
    { 
      buffer[GetInputStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msgi(buffer);
      wxLogMessage( msgi );
      hasInput = true;
    }
  
  if ( IsErrorAvailable() )
    {
      buffer[GetErrorStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msge(buffer);
      wxLogMessage( msge );
      hasInput = true;
    }
  
  return hasInput;
}

void CommandProcess::OnTerminate(int pid, int status )  
{
  //  wxLogMessage( ("CommandProcess %s, pid=%d, status=%d has terminated" ), m_cmd.c_str(), pid, status );

  // removed 1-14-09, 
    // show the rest of the output
    // while ( HasInput() )
    //    ;
    // if (m_parent)
    //    m_parent->UnregisterProcess(this);
     
    delete this;
}



/** a compile process executes a command and the expectation is
that the raw output is stuffed into a filter, so the output can be 
categorized and fed into a list, and the list can be used to interact
with the captured data.
*/
bool CompileProcess::HasInput()
{
  bool hasInput = false;
  static wxChar buffer[4096*4];
  static wxChar ebuffer[4096*4];

  if( IsInputAvailable() )
  {  
    buffer[GetInputStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
    wxString msg(buffer);
    if( msg.Find ('\n') != wxNOT_FOUND ) // content has newlines in it...
    {         // newlines wacks out the listctrl, unroll them here
      wxStringTokenizer tkz(msg, wxT("\n"));
      while( tkz.HasMoreTokens() )
      { 
        wxString token = tkz.GetNextToken(); 
        if(m_list )
        {
          m_list->OnAppendItemText(token, true,  m_ensureVisible);
        }
      } 
    }
    else
    {
      if(m_list)
      {
        m_list->OnAppendItemText (msg, true,  m_ensureVisible);
      }
    }
    hasInput = true;
  }

  if( IsErrorAvailable() )
  {

    ebuffer[GetErrorStream()->Read(ebuffer, WXSIZEOF(ebuffer) - 1).LastRead()] = _T('\0');
    wxString msg(ebuffer);
    if( msg.Find ('\n') != wxNOT_FOUND ) // content has newlines in it...
    {         // newlines wacks out the listctrl, unroll them here
      wxStringTokenizer tkz(msg, wxT("\n"));
      while( tkz.HasMoreTokens() )
      { 
        wxString token = tkz.GetNextToken(); 
        if(m_list )
        {
          m_list->OnAppendItemText (token,  true, m_ensureVisible);
        }
      } 
    }
    else
    {
      if(m_list)
      {
        m_list->OnAppendItemText (msg,  true, m_ensureVisible);
      }
    }
    hasInput = true;
  }

  return hasInput;
}

void CompileProcess::LostGUI()  // tell it that the list is going, going, gone
{
  m_list = NULL;
}

void CompileProcess::OnTerminate(int pid, int status )
{
  // If this was a DCV, reload the libraries (163665)
  if (EV_CURTP->IsBoardDiagnostic())
  {
    UTL_IDEData* ideData = new(BASE_SHMINFO) UTL_IDEData; // create sv interface object
    ideData->SendCommand(UTL_IDE_DCV_COMPILE_FINISHED);
    delete ideData;
  }

  ewDocManager* docManager = NULL;
  IdeCompileDocument *compileme = NULL;
  bool doLoaded = false;

  if ( m_list )
    {
      // show the rest of the output
      while ( HasInput() )
	;
    }

  wxString currentLibraryName = wxEmptyString;
  if (m_parent)
  { 
  	docManager = m_parent->GetDocManager();
  	if(docManager)
  	{
  	  compileme = (IdeCompileDocument *)docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );
	  if (compileme == NULL) { // added in 08.07.2013, by LM, SPR126758
		  return;
	  }
  	  if(compileme && m_list )
  	  {
        doLoaded = compileme->IsReloaded();
	    m_is_success = m_list->GetNumError() == 0;
	    compileme->SetDone(true);
  	  }
  	}
  	m_parent->UnregisterProcess(this);
  }
  if (compileme == NULL) {	// added in 08.07.2013, by LM, SPR126758 
	  return;
  }
  if (!compileme->GetCancel()) { //check if Cancel button click   added in 08.07.2013, by LM, SPR126758
    wxString msg; 
    msg = currentLibraryName;
    msg += (doLoaded) ? wxT(" Reload Completed") : wxT(" Compile Completed" );
    if(m_list)
    {
      if( m_list->GetNumWarn() > 0 || m_list->GetNumError() > 0 ) // add report
      {  
        msg = wxString::Format ( "%s Compile Completed, %d Warnings, %d Errors", 
                               currentLibraryName.IsEmpty()? wxT("Library"):currentLibraryName.c_str(), 
                               m_list->GetNumWarn(), m_list->GetNumError() );
      }
      int last_item = m_list->OnAppendItemText (msg, false);
      m_list->EnsureVisible(last_item);

      // change the aui tab title -- eeek check it!
      // im using it in a dialog and this aint true!
      wxPanel *panel = dynamic_cast<wxPanel*>(m_list->GetParent());
	  wxAuiNotebook* ctrl = NULL;

	  if (panel) ctrl = dynamic_cast<wxAuiNotebook*>(panel->GetParent());
      if(ctrl && ctrl->IsKindOf(CLASSINFO(wxAuiNotebook)))
      {
        int page = ctrl->GetPageIndex(m_list->GetParent());
        if( page >= 0 )
        {
          if(m_list->GetNumWarn() <= 0 && m_list->GetNumError() <= 0)
          {
            ctrl->SetPageText(page, (doLoaded ? wxT("Reload Completed") : wxT("Compile Completed")));
          }
          else if((m_list->GetNumWarn() > 0 || m_list->GetNumError() > 0))
          {
            msg = wxString::Format ( "Compile Completed, %d Warnings, %d Errors", 
                                   m_list->GetNumWarn(), m_list->GetNumError() );
            ctrl->SetPageText(page, msg);
          }
          else
          {
            ctrl->SetPageText ( page, msg );
          }
        }
      }    
    }
  }
  if(m_list)
  {
    if (docManager) /// message to restore saved breakpoints 130656
    {
      docManager->UpdateAllViews ( (wxObject *)exVIEW_REASON_BRK_ADD );
    }
  }

  LostGUI();  // needed to prevent crashing from view close x
  delete this;
}


CompileProcess::~CompileProcess()
{
  m_list = NULL; // unreference the list ctrl
}



/** a listlog process executes a command and the expectation is
that the raw output is captured in a log (not the console) and is 
also stuffed into a filter, so the output can be categorized and fed 
into a list, and the list can be used to interact with the captured data.
*/
bool ListLogProcess::HasInput()
{
  bool hasInput = false;
  static wxChar buffer[4096];
   
  if ( IsInputAvailable() )
    {      
      buffer[GetInputStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msg(buffer);
      if (m_log) 
          m_log->AppendText(msg);

      if ( msg.Find ('\n') != wxNOT_FOUND ) // content has newlines in it...
	{         // newlines wacks out the listctrl, unroll them here
	  wxStringTokenizer tkz(msg, wxT("\n"));
	  while ( tkz.HasMoreTokens() ) 
	    { 
	      wxString token = tkz.GetNextToken(); 
	      if (m_list )  
		m_list->OnAppendItemText (token); // process token here 
	    } 
	}
      else
      if (m_list)
 	m_list->OnAppendItemText (msg);
 
      hasInput = true;
    }
  
  if ( IsErrorAvailable() )
    {
      buffer[GetErrorStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msg(buffer);
      //      msg.Replace(  "\n", "", true );  
      if (m_log) 
          m_log->AppendText(msg);
      if ( msg.Find ('\n') != wxNOT_FOUND ) // content has newlines in it...
	{         // newlines wacks out the listctrl, unroll them here
	  wxStringTokenizer tkz(msg, wxT("\n"));
	  while ( tkz.HasMoreTokens() ) 
	    { 
	      wxString token = tkz.GetNextToken(); 
	      if (m_list )  
		m_list->OnAppendItemText (token); // process token here 
	    } 
	}
      else
      if (m_list)
 	m_list->OnAppendItemText (msg);
 
      hasInput = true;
    }
  
  return hasInput;
}

void ListLogProcess::OnTerminate(int pid, int status )
{
  // show the rest of the output
  while ( HasInput() )
    ;
  
  if (m_parent)
    m_parent->UnregisterProcess(this);
   
  wxString msg("Compile Completed " );
  if (m_list)
  {
	wxString gwarn, gerror;
	if ( m_list->GetNumWarn() > 0 || m_list->GetNumError() > 0 )
		msg.Format ( "Compile Completed, %d Warnings, %d Errors", 
			m_list->GetNumWarn(), m_list->GetNumError() );

    m_list->OnAppendItemText (msg);

   // change the aui tab title -- 
   wxAuiNotebook* ctrl = (wxAuiNotebook*) m_list->GetParent();
   if (ctrl && ctrl->IsKindOf(CLASSINFO(wxAuiNotebook)) )
      {
	  int page = ctrl->GetPageIndex(m_list);
	  if ( page >= 0 )
	      ctrl->SetPageText ( page, msg );
      }
  }  
  wxLogMessage( ("%s, pid=%d completed with status %d" ), m_cmd.c_str(), pid, status );
  
  delete this;
}

/// one problem is when the buffer is read, it will process the text entotal, so
/// if the sending process is line orientated, and the buffer ends in the middle
/// of the line, it will be processed as an entire line.

bool PsProcess::HasInput()
{
  bool hasInput = false;
  static wxChar buffer[4096];
  char got;
   
  if ( IsInputAvailable() )
    { 

      // this replaces the buggy GetInputStream()->Read() which bisected lines...

      while ( (got = GetInputStream()->GetC()) != EOF )  // fill buffer
	{
	  if ( got == '\n' ) // flush string out to list
	    { // technically the string is terminated by virtue of the previous memset...
	      m_list->OnAppendItemText (m_buffer); // send it out
	      memset ( m_buffer, 0, sizeof (m_buffer) ); // and clear
	    }
	  else
	    strcat ( m_buffer, &got ); // accumulate lines
	}
      hasInput = true;
    }
  
  if ( IsErrorAvailable() )
    {
      buffer[GetErrorStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msg(buffer);
      //      msg.Replace(  "\n", "", true );  
       if ( msg.Find ('\n') != wxNOT_FOUND ) // content has newlines in it...
	{         // newlines wacks out the listctrl, unroll them here
	  wxStringTokenizer tkz(msg, wxT("\n"));
	  while ( tkz.HasMoreTokens() ) 
	    { 
	      wxString token = tkz.GetNextToken(); 
	      if (m_list )  
		m_list->OnAppendItemText (token); // process token here 
	    } 
	}
      else
      if (m_list)
  	m_list->OnAppendItemText (msg);
 
      hasInput = true;
    }
  
  return hasInput;
}

void PsProcess::OnTerminate(int, int )
{
  // show the rest of the output
  while ( HasInput() )
    ;
  
  // if (m_parent)
  //  m_parent->UnregisterProcess(this);
 
  // wxLogMessage( ("%s, pid=%d completed with status %d" ), m_cmd.c_str(), pid, status );
  
  delete this;
}

/// one problem is when the buffer is read, it will process the text entotal, so
/// if the sending process is line orientated, and the buffer ends in the middle
/// of the line, it will be processed as an entire line.

bool StringProcess::HasInput()
{
  bool hasInput = false;
  static wxChar buffer[4096];
   
  if ( IsInputAvailable() )
    { 
      buffer[GetInputStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msgi(buffer);
      // wxLogMessage( msgi );
      // m_string = m_string.Append( msgi );
      m_string.Append( msgi );
      hasInput = true;
    }
  
  if ( IsErrorAvailable() )
    {
      buffer[GetErrorStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msge(buffer);
      wxLogMessage( msge );
      hasInput = true;
    }
  
  return hasInput;
}

void StringProcess::OnTerminate(int pid, int status )  
{
    // show the rest of the output
    while ( HasInput() )
        ;

    //   if (m_parent)
    //    m_parent->UnregisterProcess(this);
    
    wxLogMessage( ("StringProcess %s, pid=%d, status=%d has terminated" ), m_cmd.c_str(), pid, status );
      
    delete this; 
}




//
//
// specialized destructor, if called, and the client
// process is still alive, send it a command to exit
//
//
DebuggerProcess::~DebuggerProcess() 
{
  m_doc = NULL;
}
  

/// one problem is when the buffer is read, it will process the text entotal, so
/// if the sending process is line orientated, and the buffer ends in the middle
/// of the line, it will be processed as an entire line.

bool DebuggerProcess::HasInput()
{
  bool hasInput = false;
  static wxString string;
  static wxChar buffer[1024*16];   //2-11 tried moving from 4096*4 to 4096*16, still crashed 
  static wxChar ebuffer[4096*4];  
  char got;
  int len = 0;

//   fprintf (stderr, " DebuggerProcess::HasInput() out=%s in=%s err=%s\n",
// 	   m_input.IsEmpty()?"N":"Y", 
// 	   IsInputAvailable()?"Y":"N", 
// 	   IsErrorAvailable()?"Y":"N" );
 
  if (m_doc == NULL) return hasInput; //shutdown protection, should be false
  
  if ( !m_input.IsEmpty() )
    {
      if ( GetOutputStream() )
	{
	  wxTextOutputStream os(*GetOutputStream());
	  os.WriteString(m_input);
	  m_input.Empty();
	  hasInput = true;
	}
     }
  
  if ( IsInputAvailable() )
    { 
#ifdef BLOCKINGARRRRRGGGG      
      // this replaces the buggy GetInputStream()->Read() which bisected lines...
      while ( (got = GetInputStream()->GetC()) != EOF )  // fill buffer
	{
	  if ( got == '\n' ) // flush string out to list
	    { // technically the string is terminated by virtue of the previous memset...
	      m_doc->GetProcI()->read_response( string ); 
	      string.Empty();
	    }
	  else
	    string.Append( &got ); // accumulate lines
	}

      //2-11 this blocks too...(solid)
      wxTextInputStream tis ( *GetInputStream() ); 
      const wxString msg = tis.ReadLine(); 
      m_output.Append(msg);
      m_doc->GetProcI()->read_stdout( m_output );
      m_output.Clear(); // were done.
#else

      

      wxString msgi;
      memset ( buffer, 0, sizeof(buffer) ); //2-11 try this....
      
      //fprintf (stderr, "1dp::hi buffer[%d]\n",  sizeof(buffer)  ); //2-11
 
      buffer[ GetInputStream()->Read(buffer, sizeof(buffer) - 1).LastRead()] = _T('\0');
      msgi.Append(buffer);

      // fprintf (stderr, "1dp::hi[%d][%d] = `%s`\n", strlen(buffer),sizeof(buffer), buffer ); //2-11
      //
      
//       fprintf (stderr, "dp::hi l[%d]s[%d]e[%d] = `%s`\n", 
// 	       strlen(buffer),sizeof(buffer),
// 	       (int)GetInputStream()->GetLastError(),  buffer ); //2-11

      
//      // if the last char isnt a newline, we need to append it on the current 
//       // capture instead of flushing it out.
//       len = strlen(buffer);
//       if ( len > 0 && buffer[len-1] != '\n' )
// 	{
// 	  m_output = msgi.AfterLast('\n'); 
// 	  msgi = msgi.BeforeLast('\n');  
// 	  //send out all, except the last incomplete line
// 	  m_doc->GetProcI()->read_response( msgi );
// 	}
//       else
	{
	  m_output.Append ( msgi );  // append to potential partial line
	  if (m_doc && m_doc->GetProcI()) m_doc->GetProcI()->read_stdout( m_output );
	  m_output.Clear(); // were done.
	}
 
	//	bool wtf = GetInputStream()->IsOk();
	//	fprintf (stderr, "1dp::hi isok = %s\n", wtf?"true":"false"   ); //2-11

#endif
      hasInput = true;
    }
  
  // fprintf ( stderr, "HasInput (STDERR = %s)\n", IsErrorAvailable() ? "Y" : "N" );
  
  if ( IsErrorAvailable() )
    {
      ebuffer[GetErrorStream()->Read(ebuffer, WXSIZEOF(ebuffer) - 1).LastRead()] = _T('\0');
      wxString msg(ebuffer);

//       fprintf ( stderr, "[STDERR] `%s`\n", ebuffer );
      
      if (m_doc && m_doc->GetProcI() ) m_doc->GetProcI()->read_stderr( ebuffer ); 
      hasInput = true;
    }
  
  return hasInput;
}

// 146644 MEM 02-19-2013 callback to the frame to clear out the debugger settings.
static void post_debugger_quit(IdeFrame* frame)
{
  if(frame)
  {
    frame->ClearDebugger();
  }
}
void DebuggerProcess::OnTerminate(int pid, int status )
{
  // fprintf ( stderr, "DebuggerProcess::OnTerminate(%d,%d) for %s\n", pid, status, m_cmd.c_str() );
  // Removed because this was showing a dialog at shut down.142488
  // wxLogMessage( ("%s, pid=%d completed with status %d" ), m_cmd.c_str(), pid, status );

  // show the rest of the output
  // while (  HasInput() )
  //  ;

  // 146644 MEM 03-05-2013 don't want this in production code
  //    wxLogMessage( wxT("DebuggerProcess::OnTerminate %s, pid=%d completed with status %d" ), 
  //                 m_cmd.c_str()? m_cmd.c_str() : "empty command string", pid, status );
  if ( m_doc && m_parent )
     {

      if ( m_parent->IsRegistered(this) )
	{
        // 146644 MEM 03-05-2013 don't want this in production code
        // wxLogMessage( wxT("DebuggerProcess::OnTerminate  is registered") );

        // 146644 MEM 02-19-2013 If the debugger started less than 1500 milliseconds ago, AND
        // this process is still registered (see if above), then we ASSUME that the debugger
        // went aways for a configuration problem. 
        if(m_parent->AssumeConnectionError(4000))// 146644 MEM 03-05-2013 upped the time 
        {
          wxString message = wxT("There is a problem with the debugger. Please check\n"
                                 "that your license is valid and that the debugger\n"
                                 "and license server are properly installed.");
          wxString title = wxT("Debugging Stopped");
          // 146644 MEM 02-19-2013 Queue delayed message. We don't to delay the OnTerminate sequence
          m_parent->SendDelayedMessage(message, title, post_debugger_quit, 2);
        }

	  // this will stop the idle events reading the bad pointer
	  m_parent->UnregisterProcess(this);
	  // tell the debugdoc to shut down elegantly
	  m_parent->StopSourceDebugging();
	  // turn off message that is missed
	  m_parent->SetStatusText( "Debugger OFF", IDE_DEBUGGER_FIELD );
       }
#if 0 // 146644 MEM 03-05-2013 don't want this in production code
      else
      {
        wxLogMessage( wxT("DebuggerProcess::OnTerminate  is NOT registered") );

      }
#endif
   }
   delete this;
}



/** a cscope process executes a command and the expectation is
that the raw output is stuffed into a filter, so the output can be 
categorized and fed into a list, and the list can be used to interact
with the captured data.
*/
bool CscopeProcess::HasInput()
{
  bool hasInput = false;
  static wxChar buffer[4096];
  
  if ( IsInputAvailable() )
    {      

#if 0  // old line chopping methodology -- suffers from truncated lines.

      buffer[GetInputStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msg(buffer);
      if ( msg.Find ('\n') != wxNOT_FOUND ) // content has newlines in it...
	{               // newlines wacks out the listctrl, unroll them here
	  wxStringTokenizer tkz(msg, wxT("\n"));
	  while ( tkz.HasMoreTokens() ) 
	    { 
	      wxString token = tkz.GetNextToken(); 
	      if (m_list)
		{
		  if (!token.IsEmpty())
		    m_list->OnAppendItemText (postprocess_line(token)); // process token here 
		}
	    } 
	}
      else
	if (m_list)
	  {
	    if (!msg.IsEmpty())
	      m_list->OnAppendItemText (postprocess_line(msg));
	  }

#else // need a new way of collecting lines 125883

      // samples/exec/exec.cpp instrumented 6-29-09 VG
      wxTextInputStream tis(*GetInputStream());
      
      // adding this while loop adds a buffering effect (and delay), 6-29-09
      // otherwise it fills the list incrementally, which looks good,
      // but you cant stop (cscope) and look at something else another token
      while( !GetInputStream()->Eof()) // added protection
      {
	// this assumes that the output is always line buffered <--- ASSUMES!
	wxString msg;
	msg  << tis.ReadLine();
	m_list->OnAppendItemText (postprocess_line( msg ));
      }

#endif

      hasInput = true;
    }
  
  if ( IsErrorAvailable() )
    {
      buffer[GetErrorStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msg(buffer);
      //      msg.Replace(  "\n", "", true );  
      // wxLogMessage( msg );
      if ( msg.Find ('\n') != wxNOT_FOUND ) // content has newlines in it...
	{         // newlines wacks out the listctrl, unroll them here
	  wxStringTokenizer tkz(msg, wxT("\n"));
	  while ( tkz.HasMoreTokens() ) 
	    { 
	      wxString token = tkz.GetNextToken(); 
	      if (m_list) 
		{
		  if (!token.IsEmpty())
		    m_list->OnAppendItemText (postprocess_line(token) ); // process token here 
		}
	    } 
	}
      else
	if (m_list)
	  {
	    if (!msg.IsEmpty())
	      m_list->OnAppendItemText (postprocess_line(msg) );
	  }
      hasInput = true;
    }
  
  return hasInput;
}

const wxString &CscopeProcess::postprocess_line ( const wxString &resultx )
{
  wxString original, file, line, func, rest;
  unsigned mm=0, t1=0, t2=0, t3=0;
  
  if ( resultx.IsEmpty() )
    {
      m_string.Empty();
      return m_string;
    }

  original = resultx; // copy string
  // find positions of tokens 1,2 plus t3= the rest which may have multiple tokens
  for ( mm=0; mm<original.Len(); mm++)
    {
      if (original.GetChar(mm) == ' ' ) // found a space
	{
	  if ( t1 == 0 ) t1 = mm;   // encode t1 location
	  else if ( t2 == 0 ) t2 = mm; // encode t2 location
	  else if ( t3 == 0 ) t3 = mm; // encode t3 location
	} // spaces after t3 we dont care about
    }
  file = original.Mid ( 0, t1); // collect file token
  func = original.Mid ( t1+1, t2-t1); // collect file token
  line = original.Mid ( t2+1, t3-t2); // collect file token 
  rest = original.Mid ( t3+1, original.Len()-t3 ); // collect rest of line
  
  m_string = wxString::Format ( "%s:%s %s %s", 
			      file.c_str(),
			      line.c_str(),
			      func.c_str(),
			      rest.c_str() );
  return m_string;
}



void CscopeProcess::OnTerminate(int pid, int status )
{
  // show the rest of the output
  while ( HasInput() )
    ;
  
  if (m_parent)
    m_parent->UnregisterProcess(this);
  
//  wxLogMessage( ("%s, pid=%d completed with status %d" ), m_cmd.c_str(), pid, status );
  
  delete this;
}


bool CtagsProcess::HasInput()
{
  bool hasInput = false;
  static wxChar buffer[4096];
   
  if ( IsInputAvailable() )
    { 
      buffer[GetInputStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msgi(buffer);
      if (!msgi.IsEmpty()) wxLogMessage( msgi ); // there shouldn't be any output normally
      hasInput = true;
    }
  
  if ( IsErrorAvailable() )
    {
      buffer[GetErrorStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
      wxString msge(buffer);
      // PAR - help, what is the proper way to deal with ctags errors?
      if (!msge.IsEmpty())wxLogMessage( msge ); // send error messages to the log
      hasInput = true;
    }
  
  return hasInput;
}

void CtagsProcess::OnTerminate(int pid, int status )
{
  // show the rest of the output
  while ( HasInput() )
    ;
  
  if (m_parent)
    m_parent->UnregisterProcess(this);

  if (m_doc && status == 0)  //Progect Tag Browser is full  SPR155597 Lidia 23.02.2015
      m_doc->LoadCtagsReffile();
  
 // wxLogMessage( ("%s, pid=%d completed with status %d" ), m_cmd.c_str(), pid, status );
  
  delete this;
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
