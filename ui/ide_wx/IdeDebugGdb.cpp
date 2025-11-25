//
// Copyright (C) LTXC 2009  ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeDebugService.cpp
// Created: May 20, 2009
// Description:
//  debugger (incomplete) gdb integration  

#define FLUX_MAX_COUNT 99  // this is a guess...

#ifndef APPLIBEDITOR_H
#include "AppLibEditor.h"
#endif
#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"
#endif
#ifndef DACLIENTMESSAGES_H
#endif
#include "DAHandle.h"

// for GetProgramControlPtr access
#ifndef PROGRAMCONTROL_HXX
#endif
#ifndef TESTPROG_HXX
#endif
#ifndef MULTILINETEXTDIALOG_H
#include "MultilineTextDialog.h"
#endif

#include <wx/regex.h>

#include <limits.h>
#include <stdlib.h>
#include <fstream>

const char* runModeFlagName (evx_exec_modes foo ); // helper ...
const char* svTypeName ( SV_TYPE foo ); // helper ...
const char* resetModeName( evS_reset_modes rmn ); // 137088

// Helper function, wxStringTokenizer can only be tokenized with char
// This function tokenize string by word
void tokenizeString(wxString str, wxString word, wxArrayString &tokens)
{
	// Clear array's current content
	tokens.Clear();
	int offset = word.Len();
	if(offset != 0)
	{
		int firstPos = 0;
		int lastPos = 0;
		// We're here, so string is not empty

		while(firstPos != wxNOT_FOUND)
		{
			lastPos = str.SubString(firstPos, str.Len()).Find(word);
			if (lastPos == firstPos)
			{
				// We got it, first word in 'str' is a word we're looking for
				firstPos = lastPos + offset;
			}
			else
			{
				wxString token = wxEmptyString;
				if(lastPos == wxNOT_FOUND)
				{
					lastPos = str.Len();
					token = str.SubString(firstPos, lastPos);
					firstPos = wxNOT_FOUND;
				}
				else
				{
					token = str.SubString(firstPos, firstPos + lastPos - 1);
					firstPos += lastPos + offset;
				}
				tokens.Add(token);
			}
		}
	}
}

////////////////////////////////////////////////////////////////////////////
//
//
// gdbController derived from debuggerController 
// sends commands specifically to gdb
//
//
////////////////////////////////////////////////////////////////////////////
gdbController::gdbController( debuggerProcessInterface *proci )
: debuggerController(proci)
{ 
}

gdbController::~gdbController() 
{ 
	m_proci = NULL;
}

void gdbController::send_interrupt()
{
	debuggerProcessInterface *proc = get_proci();
	if (proc)
	{
		int k1=-1, k2=-2, dpid = proc->get_debugger_pid();

		k1 = kill ( dpid, 0 ); // 0=exists, -1=pid bad, errno tells why gdb is still alive
		if ( k1 == 0 ) // 0=exists, -1=pid bad, errno tells why gdb is still alive
		{
			k2 = kill( dpid, SIGINT );
			if ( k2 != 0 ) 
			{
				//fprintf(stderr, "gdbController::send_interrupt() SIGINT to process %d failed.\n", dpid );
			}
		}
	}
}

// do a command by defined wxwidgets id
std::shared_ptr<CommandPackage> gdbController::menu_cmd( wxWindowID idx )  
{
	switch ( idx )
	{
		case DEBUG_STOP_ID:
			return stop();
		case DEBUG_CONT_ID :
		case DEBUG_RUN_ID :
			return run();
		case DEBUG_STEP_ID:
		case DEBUG_STEPINTO_ID :
			return step();
		case DEBUG_NEXT_ID:
		case DEBUG_STEPOVER_ID :
			return next();
		case DEBUG_FINISH_ID:
		case DEBUG_STEPOUT_ID :
			return finish();
		case DEBUG_WHERE_ID :
			return getStack();
		case DEBUG_STACK_UP_ID:
			return stackup(); 
		case DEBUG_STACK_DOWN_ID:
			return stackdown(); 
		case DEBUG_THREAD_VIEW_ID:
			return getThreads();
		case DEBUG_BRKPT_VIEW_ID:
			return getBreakpoints();
		case DEBUG_WPT_VIEW_ID:
			return NULL;
		case DEBUG_SPARE1_ID :
			return getLocals();
		case DEBUG_SPARE2_ID :
			return unBreakpoint(true);
		case DEBUG_SPARE3_ID :
			return unBreakpoint(false);
		default :
			return nullptr; //  command not implemnented
	}
	return nullptr; // didnt find a command
}

// with and additional int arg
std::shared_ptr<CommandPackage> gdbController::menu_cmd_int(wxWindowID idx, int   ) 
{
	switch ( idx )
	{
		case DEBUG_STEPOVER_ID :
			return step();
		case DEBUG_STEPINTO_ID :
			return next( );
		default :
			return nullptr; //  command not implemnented
	}
	return nullptr; // didnt find a command
}

// with and additional string arg
std::shared_ptr<CommandPackage> gdbController::menu_cmd_string(wxWindowID idx, const wxString &str ) 
{
	switch ( idx )
	{
		case DEBUG_PRINT_ID:
			return printVariable(str);  // print "something"
		case DEBUG_EXAMINE_ID:
			return examineVariable(str);  // print "something"
		default:
			break;
	}
	return NULL;
}

std::shared_ptr<CommandPackage> gdbController::command ( const wxString &str, IdeDebuggerQuery reason ) // enter a command as on the debugger command line
{
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::user_command ( const wxString &str ) // enter a command as on the debugger command line
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( str );
		cmd->setReason ( IDQ_set_user );
		return cmd;
	}
	return nullptr;
}
// debugger execution control  
std::shared_ptr<CommandPackage>  gdbController::attach(int target_pid) // attach the debugger
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "attach_gdb" );
		cmd->setArgs ( wxString::Format("%d", target_pid) );
		cmd->setReason ( IDQ_attach_utlrt );
		return cmd;
	}
	return nullptr;
}
std::shared_ptr<CommandPackage> gdbController::stop() // halt the debugger
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "stopall" );
		cmd->setReason ( IDQ_set_stop );
		return cmd;
	}
	return nullptr;
}
std::shared_ptr<CommandPackage> gdbController::run()  // rerun the executable 
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "contall" );
		cmd->setReason ( IDQ_set_cont );
		return cmd;
	}
	return nullptr;
}
std::shared_ptr<CommandPackage> gdbController::cont() // resume program execution
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "contall" );
		cmd->setReason ( IDQ_set_cont );
		return cmd;
	}
	return nullptr; 
}
std::shared_ptr<CommandPackage> gdbController::step() // execute to the next line of source (number of steps)
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "execstepin" );
		cmd->setReason ( IDQ_set_step );
		return cmd;
	}
	return nullptr; 
}
std::shared_ptr<CommandPackage> gdbController::next() // continue to next source line in the current stack frame
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "execnext" );
		cmd->setReason ( IDQ_set_next );
		return cmd;
	}
	return nullptr; 
}
std::shared_ptr<CommandPackage> gdbController::finish() // continue execution until just after the func in the sel stack frame
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "execstepout" );
		cmd->setReason ( IDQ_set_finish );
		return cmd;
	}
	return nullptr;
}
std::shared_ptr<CommandPackage> gdbController::until(const wxString &until) //continue execution until a src line is reached past the current line
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "execrunto" );
		cmd->setArgs( "\"" + until + "\"" );
		cmd->setReason (IDQ_set_until  );
		cmd->setSync (true); // sync'd command...
		return cmd;
	}
	return nullptr;
}
std::shared_ptr<CommandPackage> gdbController::stepi() // execute one machine instruction
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "execstepi" );
		cmd->setReason ( IDQ_set_stepi );
		cmd->setSync (true); // sync'd command...
		return cmd;
	}
	return nullptr;
}
std::shared_ptr<CommandPackage> gdbController::nexti() // execute one machine instruction, if it is a func, proceed until func returns
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "execnexti" );
		cmd->setReason ( IDQ_set_nexti );
		cmd->setSync (true); // sync'd command...
		return cmd;
	}
	return nullptr; 
}
std::shared_ptr<CommandPackage>  gdbController::set_pc(const wxString &exec_thread, const wxString &untilLocation) // UTL TestTool move the execution pointer
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "execmovepc" );
		cmd->setArgs ( "\"" + untilLocation + "\"" );
		cmd->setReason ( IDQ_set_pc );
		cmd->setSync (true); // sync'd command...
		return cmd;
	}
	return nullptr; 
}

std::shared_ptr<CommandPackage> gdbController::stackup()   // move up in the stack
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "stackup" );
		cmd->setReason ( IDQ_set_stack_up );
		return cmd;
	}
	return nullptr;
}
std::shared_ptr<CommandPackage> gdbController::stackdown()   // move down in the stack
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "stackdown" );
		cmd->setReason ( IDQ_set_stack_down );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::rev_threads() //restart the non focused threads 
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "revthreads" );
		cmd->setReason ( IDQ_rev_threads );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::getSignals()// request information from debugger to databases
{
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::getThreads()//request thread information
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "info threads" );
		cmd->setReason ( IDQ_get_threads );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::getLocals()// request local variables for db
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "info locals" );
		cmd->setReason ( IDQ_set_locals );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::getStack()// request call stack
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "getstack" );
		cmd->setReason ( IDQ_set_where );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::getBreakpoints()// request breakpoints
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "brlist" );
		cmd->setReason ( IDQ_get_breakpoints );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::printVariable(const wxString &str)// request variable value
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "printvar " );
		cmd->setArgs( str.c_str() );
		cmd->setReason ( IDQ_set_print );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::printDASVGet(int handle, const wxString &str)
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( str );
		cmd->setReason ( IDQ_set_dasvget );
		cmd->setUserHook (handle);
		return cmd;
	}
	return nullptr; 
};

std::shared_ptr<CommandPackage> gdbController::setVariable(const wxString &var, const wxString &val )// Set variable value
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "setvar " );
		wxString valCopy = val;
		// When val is a string the following replacement will be done 
		// so that the debugger can change the value.
		valCopy.Replace("\"", "\\\"");
		cmd->setArgs( wxString::Format("%s = %s", var.c_str(), valCopy.c_str()) );
		cmd->setReason ( IDQ_set_assign );
		return cmd;
	}
	return nullptr;
}
std::shared_ptr<CommandPackage> gdbController::examineVariable(const wxString &) // examine "something"
{
	return nullptr;
}
std::shared_ptr<CommandPackage> gdbController::handleSignal(int,int,int,int) // signal, stop, print pass
{
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::setBreakFunction(const wxString &func, const wxString &file, const wxString &cond ) // sets brk by func, file 
{
	return setBreakpoint(-1, file, func, cond);
}

std::shared_ptr<CommandPackage> gdbController::setBreakEnable ( int handle, int state )  // enable, disable breakpoints
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd){
		wxString cmdStr;
		wxString args;
		IdeDebuggerQuery reason;
		if (state) // enable
		{
			cmdStr = "enabreak";
			reason = IDQ_enable_breakpoint;
		} 
		else // disable
		{
			cmdStr = "disbreak";
			reason = IDQ_disable_breakpoint;
		}
		if(handle > -1)
		{
			args = wxString::Format("%d", handle);
		}
		else
		{
			args = "";
		}
		cmd->setCommand ( cmdStr ); // disable all actionpoints
		cmd->setArgs ( args );
		cmd->setReason ( reason );

		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::deleteBreakpoint ( int handle ) // delete breakpoint by "handle"
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd){
		wxString str("");
		if (handle > -1 ) str = wxString::Format ( "%d", handle );  // delete single breakpoint
																    // else delete all breakpoints

		cmd->setCommand ("delbreak" );
		cmd->setArgs ( str );
		cmd->setReason ( IDQ_delete_breakpoint );

		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::execThreadState()
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{  
		cmd->setCommand ("threadinfo");
		cmd->setReason ( IDQ_exec_thread_state );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::setBreakpoint(int line, const wxString &file, const wxString &func, const wxString &cond ) // sets breakpoints 
{
	if ( get_proci()->GetAttachState() < DATTACH_STATE6 ) // look at interface initialization state
		return nullptr;   // dont allow this during debugger initialization, it screws up the command sequencing.
	// And the breakpoints specified at this time will be sync'd anyway at attachstate 6.


	bool fileEmpty = file.IsEmpty();
	bool funcEmpty = func.IsEmpty();
	bool lineValid = line > 0;
	if (line >= 0 || !funcEmpty)
	{
		wxString arg;
		if(!fileEmpty)
		{
			arg.append(file);
		}

		if(!funcEmpty)
		{
			if(!fileEmpty)
			{
				arg.append(":");
			}
			arg.append(func);
		}
		else if(lineValid && !fileEmpty)
		{
			arg.append(wxString::Format ( ":%d", line ));
		}
		else
		{
			arg.Clear();
		}

		if(!cond.IsEmpty() && !arg.IsEmpty())
		{
			arg.append(wxString::Format(" -c{%s}", cond.c_str()));
		}

		std::shared_ptr<CommandPackage> cmd;
		
		if(!arg.IsEmpty())
		{
			cmd = std::make_shared<CommandPackage>();
			if(cmd)
			{
				cmd->setCommand ( "insbreak" );
				cmd->setArgs ( arg );
				cmd->setReason ( IDQ_add_breakpoint );
			}
		}

		return cmd;
	}

	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::unBreakpoint(int offon) // return from unison breakpoint experiment
{
	if (offon)
	{
		return start_service_loop();
	}
	else
	{
		return stop_service_loop();
	}
}

std::shared_ptr<CommandPackage> gdbController::loadBreakpointFile ( const wxString &pathname )
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		wxString cache_file = pathname; // we passed in a file
		if ( cache_file.IsEmpty() ) // else default location
			cache_file = wxString::Format ("/tmp/savbrk_%d.gdb", getuid() );
		else if(cache_file.EndsWith(".tv"))
			cache_file = cache_file.BeforeLast('.') + ".gdb";

		cmd->setCommand ( "loadbreak" );
		cmd->setArgs ( wxString::Format("%s", cache_file.c_str()) );
		cmd->setReason ( IDQ_load_breakpoints );

		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::saveBreakpointFile ( const wxString &pathname )
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		wxString cache_file = pathname; // we passed in a file
		if ( cache_file.IsEmpty() ) // no file, save to default location
			cache_file = wxString::Format ("/tmp/savbrk_%d.gdb", getuid() );
		else if(cache_file.EndsWith(".tv"))
			cache_file = cache_file.BeforeLast('.') + ".gdb";

		cmd->setCommand ( "savebreak");
		cmd->setArgs ( wxString::Format("\"%s\"", cache_file.c_str()) );
		cmd->setReason ( IDQ_save_breakpoints );

		return cmd;
	}
	return nullptr;
} 

std::shared_ptr<CommandPackage>  gdbController::syncBreakpoints ()
{
	return nullptr;
}

std::shared_ptr<CommandPackage>  gdbController::user_reset() // User pressed reset on optool
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "reset_test" );
		cmd->setReason ( IDQ_user_reset );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::press_reset() // Solicit reset in tool
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "reset_test" );
		cmd->setReason ( IDQ_set_reset );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::set_paths(const wxString &pstr ) // 126931 fix paths in debugger  
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "set_paths " );
      cmd->setArgs ( pstr );
      cmd->setReason ( IDQ_set_paths );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::execOutline(const wxString &libPath, const wxString &callbackName) 
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "executeoutline");
		cmd->setArgs(libPath + " " + callbackName);
		cmd->setReason ( IDQ_set_execout );
		cmd->setSync(false); // we dont need a reply to issue more commands
		return cmd;
	}
  return nullptr; 
}

std::shared_ptr<CommandPackage> gdbController::getLocalsOutline(IdeOutlineService *outlineService, const wxString &lib, const wxString &callback, bool unisonBreak)
{
	if(!m_proci->CanSetOutlineService())
		return nullptr;

	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		m_proci->SetOutlineService(outlineService);
		m_proci->SetImmediateLib(lib, callback);
		cmd->setCommand ( unisonBreak ? "printlocalsoutline_ubr" : "printlocalsoutline");
		cmd->setReason ( unisonBreak ? IDQ_set_locals_outline_ubr : IDQ_set_locals_outline );
		return cmd;
	}
	return nullptr;
}
////////////////////////////////////////////////////////////////////////////////
//
//
// gdb specific process interface derived from debuggerProcessInterface
//
//
////////////////////////////////////////////////////////////////////////////////
//   int m_debugger_pid;       // debugger pid
//   wxString m_debugger_name; // debugger name
//   int m_target_pid;         // target pid
//   wxString m_target_name;   // target name
//   wxString m_target_args;   // target program arguments
//   int m_debugger_status;    // status for the interface to the debugger
//   IdeDebugDocument *m_parent; // parent document


gdbProcI::gdbProcI(IdeDebugDocument *doc, const wxString& debugger) 
: debuggerProcessInterface(doc),
	m_current_uresponse(NULL),
	m_current_sresponse(NULL),
	m_newResponse(true)
{
	SetSvPtr (NULL, "");
	m_utl_idedata = new(BASE_SHMINFO) UTL_IDEData; // create sv interface object
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if (frame)  // get debugger program from program (frame)config...
	{

	  struct stat xbuf;
	  if  ( !((stat ( debugger.c_str(), &xbuf) == 0) && (S_ISREG(xbuf.st_mode))) ) 
	  {
		  // There is no alternative for gdb debugger, using system default gdb debugger might bring to crash
		  wxLogMessage( "Autoconfigure failed for GDB" );
		  set_debugger_name ( wxEmptyString ); 
	  }
	  else
	  {
		  set_debugger_name ( debugger ); 
	  }

      IdeSettings *settings = frame->GetSettings();
      if (settings)
      {
          m_internal_debug = settings->GetLong("/Internal/DocMgr/ProciDebug");
          m_exit_timeout = settings->GetLong("/Internal/DocMgr/ExitTimeout");
          m_sync1_timeout = settings->GetLong("/Internal/DocMgr/Sync1Timeout");
          m_sync2_timeout = settings->GetLong("/Internal/DocMgr/Sync2Timeout");
          m_debuggerlog = settings->GetBool ( "/App/DebuggerLog" );
      }
	}  
	debuggerType = TYPE_GDB;
}

gdbProcI::~gdbProcI()
{
	if (m_utl_idedata)  delete m_utl_idedata;
	m_utl_idedata = NULL;

	m_parent = NULL;
	m_current_uresponse = NULL;
	m_current_sresponse = NULL;
}

/** sets the debugger interface status for internal
  and derived class usage
  @param  IdeDebuggerState to set the state to.
  @return returns 0 if the value was set, 1 if the call failed.
*/
int gdbProcI::set_debugger_status( IdeDebuggerState stx ) 
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::set_debugger_status(%s)\n", IdeDebuggerStateName(stx) );

	m_debugger_status = stx;
	return DFUNC_SUCCESS;
} 

/** detach debugger from target program and leave debugger running, 
  no questions asked. This call must make every effort to succeed.
  @return returns 0 for success, >0 indicates at what step the
  processing failed.
 */
int gdbProcI::detach_program_nq() 
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::detach_program_nq()\n" );

	detach_program();
	return DFUNC_SUCCESS;
} 

/** Kill debugger and clean up. This call must make every 
  effort to succeed.
  @return returns 0 for success, >0 indicates at what step the
  processing failed.
 */
int gdbProcI::kill_debugger_nq()  
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::kill_debugger_nq()\n" );

	kill_debugger();
	return DFUNC_SUCCESS;
} 


/** Do check on pid to see if the debugger is running
  @return returns true if the debugger is up, false if not.
 */
int gdbProcI::is_debugger_running()
{
	int wstatus=0;
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::is_debugger_running () m_debugger_pid = %d\n",
			m_debugger_pid );

	if ( m_debugger_pid <=0 ) return false; // were outta here

	// If waitpid returns the number of our child means it communicated
	// to as a termination status.
	if (waitpid(m_debugger_pid,&wstatus,WNOHANG)==m_debugger_pid)
	{
		if (internal_debug() > 0 )
			fprintf ( stderr, "gdbProcI::is_debugger_running () m_debugger_pid = %d, waitpid failed\n",
				m_debugger_pid );

		m_debugger_pid=0;  // stuff out pid, its bad
		return false;
	}

	return true; // the process is still running
}

/** Spawn debugger, connect up io
  @return returns 0 for success, >0 indicates at what step the
  processing failed.
 */
int gdbProcI::spawn_debugger()  
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::spawn_debugger() som\n" );

	set_debugger_status (EVM_DebuggerOff);

	if (access( m_debugger_name.c_str(), X_OK)) // check for valid gdb binary
	{
		set_debugger_status (EVM_DebuggerOff); 
		if (internal_debug() > 0 )
			fprintf ( stderr, "ERROR debugger '%s' not found.\n", m_debugger_name.c_str()  );
		return DFUNC_FAIL; // we failed on step 1 :(
	}

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	wxString cmd = wxString::Format("%s --interpreter=mi1 --quiet", 
			(char *)m_debugger_name.c_str()); // step up args

	wxString procpath = tr_find_file ( getenv("LTXPATH"), "ltxc-procs.gdb" );
	if ( !wxFileExists(procpath))
	{
		set_debugger_status (EVM_DebuggerOff);
		if (internal_debug() > 0 )
			fprintf ( stderr, "Debugger file %s can not be found, can not use source debugger\n", procpath.c_str() );
		return DFUNC_FAIL; // failed 
	}

	//load procs on command line
	cmd.Append (" -x ");
	cmd.Append ( procpath );
	cmd.Append (" " );

	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::spawn_debugger() command = %s\n", cmd.c_str() );

	m_parent->SetProcess ( new DebuggerProcess ( frame, m_parent, cmd, "quit" ) );
	int pidx = wxExecute( cmd, wxEXEC_ASYNC, m_parent->GetProcess() );
	if ( !pidx )
	{
		set_debugger_status (EVM_DebuggerOff);
		if (internal_debug() > 0 )
			fprintf(stderr, "Execution of '%s' failed\n", cmd.c_str() );
		delete m_parent->GetProcess();
		return DFUNC_FAIL;
	}
	else
	{
		//@WARNING In Linux, by default, the io streams are set to blocking. 
		// Their behavior is such that if you do a read (or getc, etc...) and 
		// there is 0 bytes, it will block until there is at least 1 byte there. 
		// It will not however block if you request more bytes then are present,
		// it will simply return the number of bytes read.
		//  One can change that using the fcntl command. So to make stdin non-blocking
		// (file-descriptor 0), I write:

		set_debugger_pid (pidx);
		{
			SharedMemory::lock shmLock;
			EV_CURTP->debugger_pid = m_debugger_pid;
		}

		frame->RegisterProcess( m_parent->GetProcess() );
		set_debugger_status (EVM_DebuggerOn);
	}

	if (internal_debug() > 0 )
		fprintf ( stderr, "The debugger %s, pid %d started at %s.\n", 
				m_debugger_name.c_str(), get_debugger_pid(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
	return DFUNC_SUCCESS; // we did it
} 


/** Attach to the session utlrt 
  @return returns 0 for success, >0 indicates at what step the
  processing failed.
 */
int gdbProcI::attach_utlrt()  
{
	if (internal_debug() > 0 )
		fprintf(stderr, "ERROR attach() unimplemented" );

	return DFUNC_FAIL;
} 

/** Attach to a specific pid instead of utlrt
  @param the pid to attach the debugger to
  @return returns 0 for success, >0 indicates at what step the
  processing failed.
 */
int gdbProcI::attach_pid (int pidx ) 
{
	set_debugger_status ( EVM_DebuggerTargetAttach );
	if ( !is_debugger_running() )
	{
		set_debugger_status ( EVM_DebuggerOff );
		return DFUNC_FAIL;
	}

	if ( pidx )
	{
		m_target_pid = pidx;

		// send down the command to do an attach
		wxString cmd = wxString::Format (" attach %d", 
				m_parent->GetClient().GetPid() );
		set_command ( cmd, IDQ_attach_pid );
		set_debugger_status ( EVM_DebuggerTargetStopped );
		return DFUNC_SUCCESS;
	}

	if (internal_debug() > 0 )
		fprintf(stderr, "ERROR attaching to utlrt (pid %d) failed.\n", pidx );

	return DFUNC_FAIL;
} 

/** Start a program from a command
  @param is the target program name (path?)
  @param are the arguments for the target program
  @return returns 0 for success, >0 indicates at what step the
  processing failed. 
 */
int gdbProcI::run_program ( const wxString &, const wxString & ) 
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::run_program().\n" );

	set_debugger_status ( EVM_DebuggerTargetAttach );
	return DFUNC_SUCCESS;
} 

/** Detach debugger from target program, debugger is still running 
  @return returns 0 for success, >0 indicates at what step the
  processing failed. 
 */
int gdbProcI::detach_program() 
{
	if ( !is_debugger_running() )
	{
		set_debugger_status ( EVM_DebuggerOff );
		return DFUNC_FAIL;
	}

	if ( m_target_pid > 0 )
	{

		bool autosavebrk = false;
		wxString brkfile = wxString::Format ("/tmp/savbrk_%d.gdb", getuid() );
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if (frame) // get debugger program from program (frame)config...
		{
			IdeSettings *settings = frame->GetSettings();
			if (settings)
			{
				autosavebrk = settings->GetBool ( "/App/Program/BreakpointsAutosave" );
				brkfile = settings->GetString("/App/Program/BreakpointsFile");
			}
		}

		if(autosavebrk)
		{
			std::shared_ptr<CommandPackage> cmdyb = get_controller()->saveBreakpointFile( brkfile );
			if ( cmdyb )
				IssueCommand( cmdyb );
		}

		std::shared_ptr<CommandPackage> cmdx = std::make_shared<CommandPackage>(); // get technology specific command structure
		if (cmdx)
		{
			cmdx->setCommand ( "detach" );
			cmdx->setReason ( IDQ_detach_target );

			IssueCommand (cmdx);  //issue command directly!  really stop tvcli 
		}
		set_debugger_status ( EVM_DebuggerOff );
		return DFUNC_SUCCESS;
	}
	return DFUNC_FAIL;
} 

std::shared_ptr<CommandPackage> gdbController::sean_dettach() //Sean detach scenerio
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "detach " );
		cmd->setReason ( IDQ_detach_target );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::sean_reattach( const wxString &target ) //Sean detach scenerio
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "attach " );
		cmd->setArgs ( target.BeforeFirst(' ') );// Target format is "pid pname", we need only pid
		cmd->setReason ( IDQ_start_target );
		return cmd;
	}
	return nullptr;
}


/** Kill target program, debugger is still running
  @return returns 0 for success, >0 indicates at what step the
  processing failed.
 */
int gdbProcI::kill_program() 
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::kill_program().\n" );

	set_debugger_status (EVM_DebuggerOn );
	return DFUNC_SUCCESS;
} 

int gdbProcI::kill_request() 
{
	// Need to detach from process before killing the debugger,otherwise we will get utlrt crash.
	// It is strange that this is not issue for TotalView.

	std::shared_ptr<CommandPackage> cmdx = std::make_shared<CommandPackage>(); 
	if (cmdx)
	{
		bool autosavebrk = false;
		wxString brkfile = wxString::Format ("/tmp/savbrk_%d.gdb", getuid() );
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if (frame) // get debugger program from program (frame)config...
		{
			IdeSettings *settings = frame->GetSettings();
			if (settings)
			{
				autosavebrk = settings->GetBool ( "/App/Program/BreakpointsAutosave" );
				brkfile = settings->GetString("/App/Program/BreakpointsFile");
			}
		}

		cmdx->setCommand ( "finalize_gdb" );
		cmdx->setArgs (wxString::Format("%s %s", (autosavebrk ? "true" : "false"), brkfile.c_str()) );
		cmdx->setReason ( IDQ_quit );
		get_document()->pushCommand (cmdx);
	}

	return DFUNC_SUCCESS;
}

/** Kill the debugger, clean up
  @return returns 0 for success, >0 indicates at what step the
  processing failed.
*/

int gdbProcI::kill_debugger() 
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::kill_debugger() debug pid = %d\n", get_debugger_pid() );

	int killprocess = get_debugger_pid();
	if ( killprocess > 0 )
	{ 
		// try interrupt first
		kill( killprocess, SIGINT );
		usleep(m_exit_timeout); // time to wait
		if ( kill( killprocess, 0) != 0 ) // -1 == process no longer exists 
		{
			set_debugger_pid(0); // clean up cached pids 
			if (internal_debug() > 0 )
				fprintf ( stderr, "gdbProcI::kill_debugger() postwait succeeded with SIGINT \n" );
		}

		// interrupt failed, close the terminal
		kill( killprocess, SIGHUP );
		usleep(m_exit_timeout); // time to wait
		if ( kill( killprocess, 0) != 0 ) // -1 == process no longer exists 
		{
			set_debugger_pid(0); // clean up cached pids 
			if (internal_debug() > 0 )
				fprintf ( stderr, "gdbProcI::kill_debugger() postwait succeeded with SIGHUP \n" );
		}

		// its stubborn one, kick it some
		kill( killprocess, SIGTERM );
		usleep(m_exit_timeout); // time to wait
		if ( kill( killprocess, 0) != 0 ) // -1 == process no longer exists 
		{
			set_debugger_pid(0); // clean up cached pids 
			if (internal_debug() > 0 )
				fprintf ( stderr, "gdbProcI::kill_debugger() postwait succeeded with SIGTERM \n" );
		}

		// nothing helped, kill it
		kill( killprocess, SIGKILL );
		usleep(m_exit_timeout); // time to wait
		if ( kill( killprocess, 0 ) != 0 ) // -1 == process no longer exists 
		{
			set_debugger_pid(0); // clean up cached pids
			if (internal_debug() > 0 )
				fprintf ( stderr, "gdbProcI::kill_debugger() postwait  succeeded with SIGKILL \n" );
		} 
	}
	 else
	 {
		 set_debugger_pid(0);
	 }

	 if (internal_debug() > 0 )
		 fprintf ( stderr, "gdbProcI::kill_debugger() doneish.\n" );

	if ( get_debugger_pid() == 0 ) // check again 
	{
		SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if ( tryShmLock ) // is the semaphore avaliable?
		{
			EV_CURTP->debugger_pid = 0;
			if (internal_debug() > 0 )
				fprintf ( stderr, "gdbProcI::kill_debugger() set >debugger_pid = 0\n" );
		}
		else
		{
			if (internal_debug() > 0 )
				fprintf ( stderr, "TestTool debugger pid skipped, shared memory access timeout.\n" );
		}
		set_debugger_status ( EVM_DebuggerOff );

		// clean up the debugdoc
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); 
		if (frame)
		{
			frame->StopSourceDebugging();
		}
		return DFUNC_SUCCESS;
	}

	return DFUNC_FAIL;
} 

/** Return the debugger interface status
  @return returns the IdeDebuggerState state 
 */
IdeDebuggerState gdbProcI::get_status()  
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::get_status() = %s\n", IdeDebuggerStateName(m_debugger_status) );
	return m_debugger_status; 
} 

/** Get search path for debugger
  @return returns a list of paths the debugger uses to 
  search for programs.
 */
wxString gdbProcI::get_paths() 
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::get_paths() unimplemented.\n" );

	return wxEmptyString;
}

/** Set search path for debugger
  @param is a string containing the complete paths, colon separated. 
  @return returns 0 for success, 1 method call failed
 */
int gdbProcI::set_paths(const wxString &)  
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::set_paths() unimplemented.\n" );

	return DFUNC_FAIL;
}

/** Get source code search path for debugger 
  @return returns a list of paths the debugger uses to 
  search for source files.
 */
wxString gdbProcI::get_directories() 
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::get_directories() unimplemented.\n" );

	return wxEmptyString;
}

/** Set source code search path for debugger
  @param is a string containing the complete paths, colon separated.  
  @return returns 0 for success, 1 method call failed
 */
int gdbProcI::set_directories(const wxString &)  
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::set_directories() unimplemented.\n" );

	return DFUNC_FAIL;
}

//handle reset in proci
void gdbProcI::handleReset() 
{
	if ( internal_debug() > 0) 
	{
		fprintf(stderr, "%s gdbProcI::handleReset() status is... \n", 
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
		get_document()->SystemStatusReport( 0, __FILE__, __LINE__ );

		fprintf(stderr, "%s gdbProcI::handleReset()1 cache brkpts \n", 
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
	}

	//cache the current breakpoints
	debuggerBreakpoints *brkii = get_document()->GetBrkii();
	if (brkii)
	{
		brkii->preResetAction();  // collect the enable states from the visible breakpoints
	}

	//check if we are sitting at a src breakpoint
	if ( get_status() == EVM_DebuggerTargetStopped       // at breakpoint
			||  get_status() == EVM_DebuggerTargetWalking   // or stepping....
			||  get_status() == EVM_DebuggerTargetSuspend ) // or suspend mode
	{
		// check and clear suspend mode ( or DebuggerTargetSuspend... )
		if (tr_sp->run_mode_flag == EVx_EXEC_BREAKPOINT ) 
		{
			if ( internal_debug() > 0)
			{
				fprintf(stderr, "%s gdbProcI::handleReset() tell UTL_IDE_EXIT_SERVICE to happen\n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

				fprintf(stderr, "%s gdbProcI::handleReset()2 stop suspend \n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
			}
			stop_suspend (true); //force suspend mode off
		}

		//  if there is a command in progress, send gdb a SIGINT to clear it
		if ( get_status() == EVM_DebuggerTargetWalking ) 
		{
			if ( internal_debug() > 0)
			{
				fprintf(stderr, "%s gdbProcI::handleReset() stop walk\n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
				fprintf(stderr, "%s gdbProcI::handleReset()3 walk completed \n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
			}
			get_document()->walkCompleted();// tell the debugdoc to cancel the waiting dialog
		}


		{
			if ( internal_debug() > 0) 	  
			{
				fprintf(stderr, "%s gdbProcI::handleReset()4  status[%s] suspend[%d] runmode[%s] reset[%s]\n", 
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
						IdeDebuggerStateName(get_status()), getInSuspend(),
						runModeFlagName(tr_sp->run_mode_flag),
						resetModeName(tr_sp->reset_flag) );
				fprintf(stderr, "%s gdbProcI::handleReset()4 stop suspend \n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
			}
			stop_suspend (true); //MEM force suspend mode off before sending more commands
		}

		// and let utlrt be free... push a command down to gdb
		std::shared_ptr<CommandPackage> cmd = get_controller()->user_reset();
		if ( internal_debug() > 0) 	  
			fprintf(stderr, "%s gdbProcI::handleReset()5 user_reset \n",
					wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
		if ( cmd ) get_document()->pushCommand ( cmd );

	}
	else
	{
		// check and clear suspend mode
		if (tr_sp->run_mode_flag == EVx_EXEC_BREAKPOINT ) 
		{
			if ( internal_debug() > 0) 
				fprintf(stderr, "%s gdbProcI::handleReset() --tell UTL_IDE_EXIT_SERVICE to happen\n", 
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

			stop_suspend (true); // force suspend mode off
		}
	}

	if ( internal_debug() > 0) 
		fprintf(stderr, "%s gdbProcI::handleReset()6 stop pulsing\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
	if (sob) sob->SetValue (0); // stop pulsing 
	if ( internal_debug() > 0) 
		fprintf(stderr, "%s gdbProcI::handleReset() done. \n", 
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
}

// handle reset in proci
void gdbProcI::handleResetFinish() 
{
	if ( internal_debug() > 0) 
		fprintf(stderr, "%s gdbProcI::handleResetFinish() rf[%s] rmf[%s] stat[%s] sus[%d] sem[%d] wlk[%d] inrst[%d]\n", 
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
				resetModeName(tr_sp->reset_flag),
				runModeFlagName(tr_sp->run_mode_flag),
				IdeDebuggerStateName(get_status()),
				getInSuspend(),
				SharedMemory::Locked(),
				getInWalk(),
				getInReset() );

	// clear walk state
	get_document()->walkCompleted();

	// clear the command stack 
	get_document()->zapCommands();

	// if we swatted the breakpoint enables, get the command that will restore them
	debuggerBreakpoints *brkii = get_document()->GetBrkii();
	if (brkii)
	{
		wxString restorecmd;
		int got = brkii->resetActionCommand ( restorecmd ); // get the args for the restore command
		if ( got > 0 ) // there are breakpoints we need to re-enable
		{
			std::shared_ptr<CommandPackage> cmd =  get_controller()->stop();
			if(cmd)
				get_document()->pushCommand ( cmd );  // issue command 

			cmd =  get_controller()->restore_brkenable();
			if (cmd)
			{
				cmd->setArgs ( restorecmd ); // add the args
				get_document()->pushCommand ( cmd );  // issue command 
			}

			cmd =  get_controller()->cont();
			if (cmd)
				get_document()->pushCommand ( cmd );  // issue command 
		}
	}
	// and clear the flag to process reset request
	SetResetRequested (false);


	// back to debugdoc cleanup
	if ( internal_debug() > 0) 
		fprintf(stderr, "%s gdbProcI::handleResetFinish() done \n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
}

/** Checks debugger for status changes, this method is to be
  used for polling, and if the state is different than the
  internal state, some interesting event has occured.
  @return returns the current IdeDebuggerState state   
 */
IdeDebuggerState gdbProcI::check_debugger()  
{
	if ( internal_debug() > 128 )
		fprintf(stderr, "%s  gdbProcI::check_debugger() state=%s, gas=%d, rs = %d, %d, sem=%d\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
				IdeDebuggerStateName(m_debugger_status), GetAttachState(), m_got_uresp, m_got_sresp,
				SharedMemory::Locked() );
	// EVM_DebuggerUnknown,        // we dont know what is going on, but its not planned.
	// EVM_DebuggerOff,            // debugger is off
	// EVM_DebuggerOn,             // debugger is running, no program is attached
	//  fast track these states, we dont process commands at this time
	//---------------------
	if ( m_debugger_status < EVM_DebuggerTargetAttach ) 
		return m_debugger_status;  
	else // weve transitioned over to normal debugger operation
	{
		//---------------------
		if ( internal_debug() > 63 ) // debug
			fprintf(stderr, "%s  gdbProcI::check_debugger(state=%s), gas=%d, rs=%d,%d nr=%d,%d posted=%tX piped=%d\n",
					wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
					IdeDebuggerStateName(m_debugger_status),  GetAttachState(),
					m_got_uresp, m_got_sresp,
					numUserResponses(), numServiceResponses(),
					(uintptr_t)GetPostedCommand().get(), m_parent->numCommands()  );

		//thread in flux counter
		int flux_delay = incFlux();  // thread flux delay mechanism
		//---------------------
		if ( flux_delay > FLUX_MAX_COUNT ) // we reached terminal count
		{
			setInFlux ( 0 ); // always stop it!
			//give a message
			IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
			if (frame) 
				frame->UnisonStatusText ( "Restart has been completed, you may continue debugging." );

			if ( tr_sp->utl_exec_thread_id != m_parent->get_exec_tid() ) //JUMP into action
			{
				if ( internal_debug() > 0 )
					fprintf(stderr, "gdbProcI::check_debugger(), enacting, flux_delay=%d, inreset=%d \n", 
							flux_delay, getInReset() );
				// turn off cylon 
				// clear the command stack...
				m_parent->zapCommands(); // to clear the command stack and current command
				//do the ufocus command dance ...
				m_parent->set_exec_tid( tr_sp->utl_exec_thread_id ); // and recache
				// fix debugger
				m_parent->handle_exec_thread( tr_sp->utl_exec_thread_id );  
				// execute command to set the focus
				std::shared_ptr<CommandPackage> cmdy2 = get_controller()->set_focus( "" ); // add in the arg at command execution time
				if ( cmdy2 ) 
					m_parent->pushCommand ( cmdy2 );  // issue command (pipeline)
				// make the stack pc better?
				std::shared_ptr<CommandPackage> cmdy3 = get_controller()->custom_sync();
				if ( cmdy3 ) 
					m_parent->pushCommand ( cmdy3 );  // issue command (pipeline)
			}
		}

		if ( ValidSvPtr() && m_debugger_status > EVM_DebuggerTargetAttach )
		{
			// @WARN do this check here, if it falls into the printSV method
			// then it will not sync up with the server loop that has been 
			// started to make the printSV work. Plus we dont want to poll
			// on it, or it will steal UI accessibility
			//126655 take better care of this state
			if ( tr_sp->run_mode_flag == EVx_EXEC_BREAKPOINT )
			{

				UTL_IDEData *utlidedata = GetUtlIdedata();
				if ( internal_debug() > 63 )
					fprintf(stderr, "gdbProcI::check_debugger() printSV 0x%tX starts at %s, sem=%d\n", 
							(uintptr_t)utlidedata, wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
							SharedMemory::Locked() );

				if ( utlidedata )
				{
					printSV(); // output an sv
				}
			}
		}

		if ( checkWriteSV() ) // to write SV back on semi-demand
		{
			if ( internal_debug() > 63 )
				fprintf(stderr, "gdbProcI::check_debugger() checkWriteSV() at %s qsem = %d\n", 
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
						SharedMemory::Locked() );
			SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
			if( tryShmLock )
			{
				if (checkWriteSVLock() == false )
				{
					writeSV( m_svptr );
				}
				else
				{
					writeSV2( m_svptr );
				}
			}
		}

		// cmd queue is empty, but the service loop isn't running.
		// restart service loop, so tools can operate
		if ( m_parent && m_parent->numCommands() == 0 && m_parent->IsCommandComplete() == 0)
		{
			if (getInSuspend() == IDE_SUSPEND_OFF && get_status() == EVM_DebuggerTargetStopped)
			{
				m_parent->RequestSuspend();   // request suspend mode 

				if ( internal_debug() > 31 )
					fprintf(stderr, "%s gdbProcI::check_debugger() cmd queue is empty, requesting suspend mode\n",
							wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
			}
		}
		else if ( m_parent && m_parent->numCommands() > 0 )
		{
			if ( internal_debug() > 63 )
				fprintf(stderr, "%s gdbProcI::check_debugger() posted cmd=%tX, %d commands, complete = %d, sem=%d status=%d inSuspend=%s run_mode=%d\n", 
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
						(uintptr_t)GetPostedCommand().get(),
						m_parent->numCommands(),
						m_parent->IsCommandComplete(),
						SharedMemory::Locked(),
						get_status() ,
						((getInSuspend() == IDE_SUSPEND_ON) ? "true" : "false"),
						tr_sp->run_mode_flag);
			//
			// we have commands and we are in suspend mode, stop suspend mode
			// so that these totalview commands can execute

			if ( getInSuspend() == IDE_SUSPEND_ON ) 
			{
				if ( internal_debug() > 31 )
					fprintf(stderr, "%s gdbProcI::check_debugger() stopping suspend mode to process cmd queue\n",
							wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
				stop_suspend();
			}

			if ( m_parent->IsCommandComplete() == 0 )
			{
				std::shared_ptr<CommandPackage> cmdn = m_parent->nextCommand(); //get pipelined command
				if ( internal_debug() > 63 )
				{
					fprintf(stderr, "gdbProcI::check_debugger() cmd = 0x%tX\n", (uintptr_t)cmdn.get() ); 
					if (cmdn) 
						cmdn->DebugDump();
				}
				// we have a command to send to gdb 
				if ( cmdn ) 
				{
					m_got_cmd++;  // inc count
					cmdn->setResponseHandle(m_got_cmd); // set the handle, so we dont repost

					// do a check to see if we need to add args for some commands.
					if ( cmdn->getReason() == IDQ_set_focus )
					{
						cmdn->setArgs ( m_parent->GetActiveThread() );
					}

					if ( cmdn->getReason() == IDQ_stepoff_disable
							|| cmdn->getReason() == IDQ_stepoff_enable )
					{
						wxString args;
						debuggerBreakpoints *brkii = m_parent->GetBrkii();
						if (brkii)
						{
							args = brkii->GetMagicHandles();
						}
						cmdn->setArgs ( args ); //re-get the magic breakpoint handle(s) 
					}

					wxString fake = wxString::Format("%s %s\n", 
							cmdn->getCommand().c_str(), cmdn->getArgs().c_str() );
					IssueCommand ( cmdn );  // send the command to gdb stdin
				}
			}
		}

		// we got a command response from gdb process stdio stream
		if ( numUserResponses() > 0 )  
		{
			if ( internal_debug() > 63 )
				fprintf(stderr, "gdbProcI::check_debugger() numUserResponses() = %d at %s\n", 
						numUserResponses(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
			std::shared_ptr<ResponsePackage> wrsp = nextUserResponse();
			if (m_parent && wrsp)
			{
				int nn=0, lines=wrsp->numLines();
				std::shared_ptr<CommandPackage> lastcmd = GetPostedCommand(); // what was issued last?
				if ( lastcmd )
				{		  
					if ( internal_debug() > 63 )
					{
						fprintf(stderr, "gdbProcI::check_debugger() numUserResponses() lastcmd \n" );
						lastcmd->DebugDump();
					}
					int got = DFUNC_FAIL; // collect results
					int cgot = wrsp->getCResult(); // command result id it failing too?
					wrsp->setUserHook (lastcmd->getUserHook()); // copy the user hook from command to response package
					got = handleResponse ( m_got_cmd-1, *lastcmd );
					if ( internal_debug() > 0 )
						fprintf(stderr, "%s gdbProcI::check_debugger() `%s` Command[%s] Response[%s] FluxCount[%d]\n",
								wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
								"lastcmd", // this crashes... lastcmd->getCommand().c_str(), //--this sometimes is odd...
								cgot?"PASS":"FAIL", got==DFUNC_FAIL?"FAIL":"PASS", getInFlux() );
					if (  got == DFUNC_FAIL ) 
					{

						if ( getInFlux() == 0)
						{
							m_parent->zapCommands(); // attampt to resync the debugger
							std::shared_ptr<CommandPackage> cmdy1 = get_controller()->custom_focus ( tr_sp->utl_exec_thread_id );
							if ( cmdy1 ) 
								m_parent->pushCommand ( cmdy1 ); 
							std::shared_ptr<CommandPackage> cmdy2 = get_controller()->set_focus( "" ); 
							if ( cmdy2 ) 
								m_parent->pushCommand ( cmdy2 ); 
						}
					}
				}
			}
			m_got_uresp++;
		}

		// we got a response from gdb process stderr stream
		// throw these away for now, its unhandled information.
		if ( numServiceResponses() > 0 )  
		{
			if ( internal_debug() > 63 )
				fprintf(stderr, "gdbProcI::check_debugger() numServiceResponses() = %d at %s\n", 
						numServiceResponses(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
			std::shared_ptr<ResponsePackage> wrsp = nextServiceResponse();
			if (wrsp)
			{
				if ( internal_debug() > 63 )
				{
					fprintf(stderr, "gdbProcI::check_debugger() stderr numServiceResponses() \n" );
					wrsp->DebugDump();
				}
			}
			m_got_sresp++;
		}
	}
	return m_debugger_status; // no change
} 

signed int gdbProcI::internal_debug() // are we adding assistive debugging?
{
	return m_internal_debug;
}

void gdbProcI::setDup(IdeDebugDocument * doc, int level)
{
    std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
    if ( cmd  && doc)
    {
        cmd->setCommand ( wxString("dup ") << level );
        cmd->setReason ( IDQ_empty );
        doc->pushCommand ( cmd );
    }
}

int gdbProcI::handleResponse ( int issue_number, CommandPackage const& cmd )
{ 
	IdeDebuggerQuery reason = cmd.getReason();
	static int timecnt = 0;

	IdeDebugDocument *doc = get_document();
	std::shared_ptr<ResponsePackage> wrsp = GetLastUserResponse();
	int nn = 0;

	clockStop(IdeDebuggerQueryName(reason), false);

	if ( internal_debug() > 0)
		fprintf(stderr, "%s gdbProcI::handleResponse (%d, %s (%d))  GAS=%d, doc=%p, wrsp=%p lines=%d\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
				issue_number, IdeDebuggerQueryName(reason), (int)reason,
				GetAttachState(), doc, wrsp.get(),
				wrsp.get() ? wrsp->numLines() : -1 );  

	int isok = DFUNC_SUCCESS; // was there a problem decoding the command

	if (doc == NULL)
	{
		return DFUNC_FAIL;
	}

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);

	const wxString threadstr = doc->GetThread();

	if (!wrsp)
	{
		if ( internal_debug() > 0) 
			fprintf(stderr, "gdbProcI::handleResponse (%d, %s (%d)) **FAILED** wrsp = NULL\n",
					issue_number, IdeDebuggerQueryName(reason), (int)reason ); 
		doc->walkCompleted(); // tell the debugdoc to cancel the waiting dialog
		return DFUNC_FAIL;
	}

	wrsp->setTimestamp ( wxDateTime::UNow() ); // set the time we start processing the response


	if (wrsp && wrsp->numLines() == 0
			// Exceptions
			&& reason != IDQ_set_cont
			&& reason != IDQ_set_stop
			&& reason != IDQ_set_finish
			&& reason != IDQ_disable_breakpoint
			&& reason != IDQ_delete_breakpoint
			&& reason != IDQ_enable_breakpoint
			&& reason != IDQ_save_breakpoints
			&& reason != IDQ_load_breakpoints
			&& reason != IDQ_restore_breakpoints
			&& reason != IDQ_stepoff_enable
			&& reason != IDQ_stepoff_disable
			&& reason != IDQ_detach_target
			&& reason != IDQ_start_target
			&& reason != IDQ_set_execout
			&& reason != IDQ_set_user )
	{
		fprintf(stderr, "gdbProcI::handleResponse (%d, %s (%d)) **FAILED** wrsp lines = 0\n",
				issue_number, IdeDebuggerQueryName(reason), (int)reason ); 
		wrsp->setResult ( DFUNC_FAIL );
		doc->walkCompleted(); // tell the debugdoc to cancel the waiting dialog
		return DFUNC_FAIL;
	}

	doc->walkCompleted(); // tell the debugdoc to cancel the waiting dialog

	switch ( reason )
	{
		case IDQ_set_nexti : // next instruction in program
		case IDQ_set_next :  // next line in program
		case IDQ_set_stepi : // stepi into function
		case IDQ_set_step :  // step into function
		case IDQ_set_finish : // finish with function
		case IDQ_set_until : // run to line function
		case IDQ_set_pc : // UTL TestTool move the execution pointer
		case IDQ_set_execout :
			//
			// all of the above commands executed some user code. Now refresh the user displays
			doc->DebuggerRefreshUserState();
			break;
		case IDQ_set_cont :
		case IDQ_set_stack_up :
		case IDQ_set_stop:
		case IDQ_set_stack_down  :
			break;

		// Working with breakpoints, continue is needed
		case IDQ_load_breakpoints :
		case IDQ_save_breakpoints :
		case IDQ_sync_breakpoints:
		case IDQ_restore_breakpoints :
		case IDQ_enable_breakpoint :
		case IDQ_disable_breakpoint :
		case IDQ_delete_breakpoint :
			{
				// Refresh breakpoint db
				std::shared_ptr<CommandPackage> cmd = get_controller()->getBreakpoints();   
				if ( cmd ) doc->pushCommand ( cmd );

				if (  tr_sp->run_mode_flag != EVx_EXEC_RUN )
				{
					std::shared_ptr<CommandPackage> cmd1 = get_controller()->cont();   
					if ( cmd1 ) doc->pushCommand ( cmd1 );
				}
			}
			break;

		// Working with breakpoints, continue is not needed
		case IDQ_cmd_breakpoints :
		case IDQ_install_breakpoint :
			{
				// Refresh breakpoint db
				std::shared_ptr<CommandPackage> cmd = get_controller()->getBreakpoints();   
				if ( cmd ) doc->pushCommand ( cmd );
			}
			break;

		case IDQ_add_breakpoint :
			{
				bool brSet = true;
				for(int line =0; line < wrsp->numLines(); line++)
				{
					if ( wrsp->getResponse(line).Find("No source") != wxNOT_FOUND )
					{
						brSet = false;
						if (internal_debug() > 0 )
							fprintf(stderr, "Can not set breakpoint, Source not compiled with debug.\n" );
						if (frame)
						{
							frame->UnisonStatusText("Can not set breakpoint, Source not compiled with debug." );
							wxBell();
						}
					}

					else if ( wrsp->getResponse(line).Find("No line") != wxNOT_FOUND )
					{
						brSet = false;
						if (internal_debug() > 0 )
							fprintf(stderr, "Can not set breakpoint in this line.\n" );
						if (frame)
						{
							frame->UnisonStatusText("Can not set breakpoint in this line." );
							wxBell();
						}
					}
				}

				if (brSet)
				{
					std::shared_ptr<CommandPackage> cmd = get_controller()->getBreakpoints();   
					if ( cmd ) doc->pushCommand ( cmd );
					if ( EV_CURTP->GetState() != EV_TP_RUNNING ) //SPR158580
					{
						std::shared_ptr<CommandPackage> cmd1 = get_controller()->cont();   
						if ( cmd1 ) doc->pushCommand ( cmd1 );
					}
				}
			}
			break;

		case IDQ_get_breakpoints: // number of defined breakpoints  == number varies
			{
				if ( internal_debug() > 0)
					fprintf(stderr, "gdbProcI::handleResponse(%s) entry\n", IdeDebuggerQueryName(reason) ); 

				debuggerBreakpoints *brkii = doc->GetBrkii();
				if ( wrsp && brkii )
				{
					brkii->Zap(EVDB_ALL); // clear the database
					brkii->AddMagicFunction ( "evNotifyServerEvent" ); // does this need to be done

					for (nn = 0; nn<wrsp->numLines(); nn++)
					{
						wxString myline = wrsp->getResponse(nn);

						{
							//Delete not used information from response
							int firstBd = myline.Find("body=[");
							if(firstBd != wxNOT_FOUND){
								myline = myline.SubString(firstBd + 6, myline.Len() - 3);
							}
						}


						wxString breakT("bkpt=");
						int firstPos = myline.Find(breakT);
						while(firstPos != wxNOT_FOUND)
						{
							// After the end scope is found make relative scope index absolute
							firstPos += breakT.Len();
							// This will hold scope end relative index
							int tmpFirst = firstPos;
							int tmpLast = myline.SubString(firstPos, myline.Len()).Find("}");

							wxString myBreakLine = wxEmptyString;
							if(tmpLast == wxNOT_FOUND)
							{
								// Get till the end of line (incomplete scope...)
								myBreakLine = myline.Mid(firstPos);
							}
							else
							{
								// After the end scope is found make relative scope index absolute
								tmpLast += firstPos;
								myBreakLine = myline.SubString(firstPos, tmpLast);

								// Shift to the start of next scope
								int tmp = myline.Mid(tmpLast).Find(breakT);
								if(tmp == wxNOT_FOUND)
									tmpLast = wxNOT_FOUND;
								else
									tmpLast += tmp;
							}
							// This will hold neither the position of next block or wxNOT_FOUND
							firstPos = tmpLast;

							myBreakLine.Replace("}", "");
							myBreakLine.Replace("{", "");

							wxArrayString tokens; 
							wxStringTokenizer tkz( myBreakLine, wxT(","));

							wxString tmp = wxEmptyString;
							while ( tkz.HasMoreTokens() ) // collect all the tokens at one time
							{
								tmp += tkz.GetNextToken();
								tmp.Replace("\"", "");
								tokens.Add(tmp);
								tmp = wxEmptyString;
							}

							wxString f_handle = wxEmptyString;
							wxString f_path = wxEmptyString;
							wxString f_funcLine = wxEmptyString;
							wxString f_ena = wxEmptyString;
							wxString f_condition = wxEmptyString;

							wxString tmpFuncName = wxEmptyString;
							wxString tmpLocation = wxEmptyString;
							wxString tmpLine = wxEmptyString;

							wxString originalLocation = wxEmptyString;
							wxString fullname = wxEmptyString;
							wxString fileLocation = wxEmptyString;
							for (int i = 0; i < tokens.GetCount(); i++)
							{
								wxStringTokenizer tkz( tokens[i], wxT("="));
								if(tkz.CountTokens() != 2)
									continue;

								wxString pName = tkz.GetNextToken();
								wxString pVal  = tkz.GetNextToken();

								if(pVal.IsEmpty())
									continue;

								if(pName == "number")
								{
									f_handle = pVal;
								}
								else if(pName == "enabled")
								{
									f_ena = (pVal == "y") ? "Enabled" : "Disabled";
								}
								else if(pName == "original-location")
								{
									originalLocation = pVal;
								}
								else if(pName == "func")
								{
									tmpFuncName = pVal;
								}
								else if(pName == "fullname")
								{
									fullname = pVal;
								}
								else if(pName == "line")
								{
									tmpLine = "#" + pVal;
								}
								else if(pName == "file")
								{
									fileLocation = pVal;
								}
								else if(pName == "cond")
								{
									// After setting the condition, breakpoint become invisible!
									f_condition = "";//pVal;
								}
							}
							// Location should be evaluated using one of this values (according to order)
							// fullname, fileLocation, originalLocation
							if(!fullname.IsEmpty())
							{
								tmpLocation = fullname;
								f_path = fullname.AfterLast('/');
							}

							if(tmpLocation.IsEmpty() && !fileLocation.IsEmpty())
							{
								tmpLocation = fileLocation;
							}

							if(tmpLocation.IsEmpty() && !originalLocation.IsEmpty())
							{
								if(originalLocation.Find(":") != wxNOT_FOUND)
								{
									tmpLocation = originalLocation.BeforeLast(':');
									if(tmpLine.IsEmpty())
									{
										long line = -1;
										wxString tmpStrLine = originalLocation.AfterLast(':');
										if(tmpStrLine.ToLong(&line, 10))
										{
											// It is regular multi break set like this - file:line
											tmpLine = wxString::Format("#%ld", line);
										}
										else
										{
											// This is the case when we have multi break with no line, example - file:function
											// This code is actually a hack, but there is no other way to solve this issue at this point!
											if(tmpLast != wxNOT_FOUND)
											{
												tmpStrLine = myline.SubString(tmpFirst, tmpLast);
											}
											else
											{
												tmpStrLine = myline.Mid(tmpFirst);
											}

											int lineIdx = tmpStrLine.Find(",line=\"");
											if(lineIdx != wxNOT_FOUND)
											{
												tmpStrLine = tmpStrLine.Mid(lineIdx).AfterFirst('"').BeforeFirst('"');
												if(tmpStrLine.ToLong(&line, 10))
												{
													tmpLine = wxString::Format("#%ld", line);
												}
											}

										}
									}
								}
								else
									tmpLocation = originalLocation;
							}

							if(tmpLocation.Find("/") != wxNOT_FOUND)
							{
								tmpLocation = tmpLocation.AfterLast('/');
							}

							if(f_path.IsEmpty())
							{
								f_path = tmpLocation;
							}

							// Looks like there is a bug in DebuggerSupport::AddBreakpoint
							// The field named File/Object read data from funcLine variable
							// also variable path is not showed!
							// should be like this : f_funcLine = tmpLocation + tmpLine, exapmle: fileName#line
							f_funcLine = tmpLocation + tmpLine;

							if(f_funcLine != "")
							{
								f_funcLine = "[" + f_funcLine + "]";
							}
							brkii->AddBreakpoint ( f_handle, f_path, f_funcLine, f_ena, f_condition ); 
						}
					}
					doc->GetBrkTable()->Rebuild(); 

					doc->UpdateAllViews( NULL, (wxObject*)exVIEW_REASON_BRK_ANY ); // and push out the changes
					doc->UpdateDocuments(); // push out doc breakpoint markers

					if ( internal_debug() > 64 )
						brkii->DebugDump();
				}
			}
			break;


		case IDQ_exec_thread_state : // gets the complete (active) stack == number varries
		{
			if (wrsp)
			{ 
				isok = DFUNC_SUCCESS;

				wxString threadState = "none";
				long currentThread = -1;

				for(int line = 0; line < wrsp->numLines(); line++)
				{
					wxString response = wrsp->getResponse(line);
					if(response.Find("^done,threads=") != wxNOT_FOUND)
					{
						if ( internal_debug() > 0)
							fprintf(stderr, "gdbProcI::handleResponse(%s) has %d lines `%s`\n",
									IdeDebuggerQueryName(reason), wrsp->numLines(), response.c_str() ); 

						// First Extract the current thread number
						int indexCT = response.Find("current-thread-id");
						if ( indexCT != wxNOT_FOUND )
						{
							if ( !(response.Mid(indexCT).AfterFirst('"').BeforeFirst('"').ToLong(&currentThread)) )
								currentThread = -1;
						}

						if (currentThread > 0)
						{
							int indexID = response.Find(wxString::Format("id=\"%ld\"", currentThread));
							if(indexID != wxNOT_FOUND)
							{
								wxString response2 = response.Mid(indexID);
								int indexTS = response2.Find("state=");
								if(indexTS != wxNOT_FOUND)
								{
									threadState = response2.Mid(indexTS).AfterFirst('"').BeforeFirst('"');
								}
							}
						}
						break;
					}
				}

				if ( threadState == "running" )
				{
					// Ok, UTLRT is running
					set_debugger_status ( EVM_DebuggerTargetRunning );
					doc->walkCompleted();
				}
				else if ( threadState == "stopped" )
				{
					// UTLRT is stopped
					set_debugger_status ( EVM_DebuggerTargetStopped );
					if (frame) frame->RaiseWindow(); 
				}
				else if (threadState == "none" )
				{
					// Error!
					doc->walkCompleted();
					set_debugger_status ( EVM_DebuggerTargetError );
					if (frame) frame->RaiseWindow(); 
				}
				else
				{
					//Unhandled situation!!! [Should never happen]
					set_debugger_status ( EVM_DebuggerTargetError ); // assume we are stopped
					if (frame) frame->RaiseWindow();
					if (internal_debug() > 0 )
						fprintf(stderr, "gdbProcI::handleResponse(%s) other\n", IdeDebuggerQueryName(reason)  ); 
					isok = DFUNC_FAIL;
				}
			}
		}
		break;

		case IDQ_set_where : // where are we  gets the stack
		case IDQ_statestack : // get the thread state and stack in one command
		{
			if ( internal_debug() > 0 )
				fprintf( stderr, "gdbProcI::handleResponse(%s) entry has %d lines, status = %s\n",
						IdeDebuggerQueryName(reason),wrsp->numLines(),
						IdeDebuggerStateName(get_status() ) );

			if(wrsp->numLines() > 0 && wrsp->getResponse(0).Find("Target is Running") == wxNOT_FOUND)
			{


				IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
				if (sob)
				{
					sob->SetValue (0); // stop pulsing
					sob->SetDebuggerState(DBGGR_STATE_ON);
				}

				debugStacks *stack = doc->GetStackArray(); // get the stack database

				if ( get_status() == EVM_DebuggerTargetRunning )
				{
					stack->Zap(); // clear the stack display
					doc->GetStkTable()->Rebuild(); 
					doc->SetCurrentDebugPosition ( "", -1, false ); // clear the current line pointer
					doc->UpdateAllViews();       // and push out the changes
				}
				else
				{
					if ( wrsp && stack)
					{

						stack->Zap(); // clear out the stack database

						{
							// GDB/CLI Parser
							long currentFrame = -1;

							for(int line =0; line < wrsp->numLines(); line++)
							{
								wxString cLine = wrsp->getResponse(line);

								if( cLine.IsEmpty() || (cLine.Find("done,stack=") == wxNOT_FOUND && cLine.Find("\"#")== wxNOT_FOUND ))
									continue;

								if( cLine.Find("\"#") != wxNOT_FOUND )
								{
									if( !(cLine.AfterFirst('#').BeforeFirst(' ')).ToLong(&currentFrame) )
										currentFrame = -1;

									continue;
								}

								wxArrayString tokens;
								tokenizeString(cLine, "frame=", tokens);

								for ( int count = 0; count < tokens.GetCount(); count++ )
								{
									// Got it, parse fingle frame state
									if ( internal_debug() > 32) //for debug, write out the tokens
									{
										fprintf(stderr, "gdbProcI::handleResponse(%s) token[%d]=`%s`\n" ,
												IdeDebuggerQueryName(reason), count, tokens[count].c_str() );
									}

									if( tokens[count].IsEmpty() || tokens[count].Find("level=") == wxNOT_FOUND )
										continue;

									wxArrayString stackParams;
									tokenizeString(tokens[count], "\",", stackParams);

									wxString level = wxEmptyString,
											 addr = wxEmptyString,
											 func = wxEmptyString,
											 from = wxEmptyString,
											 file = wxEmptyString,
											 line = wxEmptyString;

									for(int i = 0; i < stackParams.GetCount(); i++)
									{
										wxString currPair = stackParams[i];
										currPair.Replace("{", "");
										currPair.Replace("}", "");
										currPair.Replace("\"", "");

										currPair.Replace(",", "");
										wxStringTokenizer pair(currPair, "=");
										if(pair.CountTokens() != 2)
										{
											if (internal_debug() > 0 )
												fprintf(stderr, "gdbProcI::handleResponse(%s) pair tokens count != 2 (actual quantity %zu)\nPair: %s\n" ,
														IdeDebuggerQueryName(reason), pair.CountTokens(), currPair.c_str() );
											continue;
										}

										wxString param = pair.GetNextToken();
										wxString value = pair.GetNextToken();

										if(param == "level")
											level = value;
										else if(param == "addr")
											addr = value;
										else if(param == "func")
											func = value;
										else if(param == "from")
											from = value;
										else if(param == "fullname")
											file = value;
										else if(param == "line")
											line = value;
									}

									long lvl = -1;
									if(!level.ToLong(&lvl))
									{
										continue;
									}


									if( currentFrame >= 0 && currentFrame == lvl )
									{
										// Current frame
										stack->SetCurrentFrame ( stack->GetCurrentThread(), lvl );
										stack->AddString ( stack->GetCurrentThread(), lvl, IDE_STACK_CURRENT, ">" );
									}

									// what kind of token do we have ??? the choices are
									// a number = stack level
									// then string(s) = function name composite
									// then PC=HEX = program counter
									// then FP=HEX = function pointer
									// then [string] = file(#line) location

									// add stack level
									stack->AddString ( stack->GetCurrentThread(), lvl, IDE_STACK_LEVEL, level );
									stack->AddString ( stack->GetCurrentThread(), lvl, IDE_STACK_ADDRESS, addr );
									stack->AddString ( stack->GetCurrentThread(), lvl, IDE_STACK_FUNCTION, func );

									// encode function name between count and pci...
									if(file != wxEmptyString)
									{
										stack->AddString ( stack->GetCurrentThread(), lvl, IDE_STACK_FILE, file );
									}
									if(line != wxEmptyString)
										stack->AddString ( stack->GetCurrentThread(), lvl, IDE_STACK_LINE, line );
									else if(from != wxEmptyString)
										stack->AddString ( stack->GetCurrentThread(), lvl, IDE_STACK_FUNCADDR, from );
								}
							}

							// If this location is reached, then the target is stopped!
							set_debugger_status ( EVM_DebuggerTargetStopped );
						}

						wxString throwreport;
						if ( stack->ThrowCheck ( throwreport ) )  // capture throw info
						{
							if (frame) frame->UnisonStatusText ( "A throw was issued, check the console for more information",USTATUS_FOREVER );
							wxLogMessage( wxString::Format("\nThrow stack generated at %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str()) );
							wxLogMessage( throwreport );
						}
						// update stack table here instead of in OnUpdate()
						doc->GetStkTable()->Rebuild(); 

						if ( isok == DFUNC_SUCCESS)
						{
							// find the current stack frame 
							if ( get_status() == EVM_DebuggerTargetRunning ) // remove pointer
							{
								doc->SetCurrentDebugPosition ( "", -1, false );
							}
							else
							{
								stop_suspend(); // stop going into suspend

								int act_frame = -1;
								act_frame = stack->GetCurrentFrame ( stack->GetCurrentThread() );
								if ( act_frame > -1 )
								{
									const char *linenum = stack->GetStr ( stack->GetCurrentThread(), act_frame, IDE_STACK_LINE );
									if (linenum) // if the frame has a line number and is a source code file
									{
										int line = atoi( linenum );
										if ( line > 0 )
										{
										char *filename = realpath(stack->GetStr(stack->GetCurrentThread(), act_frame, IDE_STACK_FILE), NULL);

											if (filename) 
											{
											// Lets try to find breakpoint file
											ewDocManager *docman = doc->GetDocumentManager();
											if(docman)
											{
												wxString filenameResolved = resolveFile(wxString(filename));

												// and attempt to place the current position marker in the file...
												if ( evm_is_source_file(filenameResolved) ) // providing the file is source code 
												{
													if (docman) 
														docman->CreateDocument( filenameResolved, NULL, wxDOC_SILENT, line ); 
												}
												// and providing that its in the docmanager
												// and make it the active tab, and ensure line is 
												// visible
												doc->SetCurrentDebugPosition ( filenameResolved, line, true );
											}
											}
										}
									}
									else  // let downstream know that weve stopped
										doc->SetCurrentDebugPosition ( "", 0, true );
								}
							}
						}
						doc->UpdateAllViews(); // and push out the changes into the stack view
					}
				}
			}
		}
		break;

		case IDQ_custom_focus :
		{
			if (wrsp)
			{ 
				if ( internal_debug() > 0)
					fprintf(stderr, "gdbProcI::handleResponse(%s) %d gets %s \n",
							IdeDebuggerQueryName(reason), wrsp->numLines(), 
							wrsp->numLines() > 0 ? wrsp->getResponse(0).c_str(): "blah" );

				if ( wrsp->numLines() > 0 )	 
				{
					wxString theline = "";
					for(int line =0; line < wrsp->numLines(); line++)
					{
						wxString tmp = wrsp->getResponse(line);
						if(tmp.Find("=thread-selected,id") != wxNOT_FOUND)
						{
							theline = tmp;
							break;
						}
					}
					wxString tstr = theline.AfterFirst('\"').BeforeLast('\"'); // Leave this for debug
					int tnum = atoi( tstr.c_str() );
					doc->SetActiveThread ( theline );  // update the debug doc
				} 
			}
		}
		break;

		case IDQ_attach_utlrt:  // we completed attaching
		{
			bool attach_passed = true;

			for(int i = 0; i < wrsp->numLines() ; i++)
			{
				if( wrsp->getResponse(i).Find("No such process") != wxNOT_FOUND )
				{
					attach_passed = false;
					break;
				}
			}

			if (attach_passed)
			{

				if (sob)
				{
					if (internal_debug() > 0 )
						fprintf(stderr, "the debugger is ready at %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
					sob->SetValue (0); // stop pulsing
				}
				SetAttachState( DATTACH_STATE7 );
				set_debugger_status (EVM_DebuggerTargetRunning );
				doc->walkCompleted(); // let the debug doc know we reached the destination code
				doc->DebuggerIsReady();	// called when the debugger finishes setting up
				if (frame) frame->UnisonStatusText ( "Debugger Ready." );
			}
			else //stop the madness
			{
				SetAttachState( DATTACH_STATE7 );
				set_debugger_status ( EVM_DebuggerTargetError );

				if (sob)
					sob->SetValue (0); // stop pulsing
				
				if (internal_debug() > 0 )
					fprintf(stderr, "Can not attach the debugger is another debugger already in use?\n" );
				if (frame)
				{
					frame->UnisonStatusText("Can not attach the debugger is another debugger already in use?", USTATUS_FOREVER );
					wxBell();
				}
			}
		}
		break;

		case IDQ_set_dasvget :
		{
			for (int i = 0; i < wrsp->numLines(); ++i)
			{
				if (wrsp->getResponse(i).Find("Error") != wxNOT_FOUND ) // command failed
			{
				DARequestQueue::DeleteResponse (wrsp->getUserHook()); // cancel it from the response queue
				if ( internal_debug() > 0)
					fprintf( stderr, "gdbProcI::handleResponse() IDQ_set_dasvget aborted\n" );
			}
			}

			if ( internal_debug() > 0)
			{
				fprintf( stderr, "%s  gdbProcI::handleResponse(%s) gas=%d, print debug,  %d lines.\n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
						IdeDebuggerQueryName(reason),
						GetAttachState(), wrsp->numLines() );
				for ( nn=0; nn<wrsp->numLines(); nn++)
					if (internal_debug() > 0 )
						fprintf( stderr, "      (%s) line[%d] = `%s` \n",
							IdeDebuggerQueryName(reason), nn, wrsp->getResponse(nn).c_str() );
			}
		}
		break;

		case IDQ_set_print :
		{ // here we need to examine what was returned to see if it is SV-centric
			if ( internal_debug() > 0)
			{
				fprintf( stderr, "%s  gdbProcI::handleResponse(%s) gas=%d, print debug,  %d lines.\n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
						IdeDebuggerQueryName(reason),
						GetAttachState(), wrsp->numLines() );
				for ( nn=0; nn<wrsp->numLines(); nn++)
					if (internal_debug() > 0 )
						fprintf( stderr, "      (%s) line[%d] = `%s` \n",
							IdeDebuggerQueryName(reason), nn, wrsp->getResponse(nn).c_str() );
			}

			int do_display = true;  // does the end result need to be displayed in the debugdataview?                  
			if ( GetAttachState() > DATTACH_STATE6 ) // dont try to print things during LONG initialization time...
			{
				// SV recogonizer 
				//   Must have HD = 1 (or more times for array syntax), otherwise is not an SV 
				//   1st line = "name = {", we will need to capture that name
				//   1st (or n) "HD = d.ddde-ddd <denormalized>" is the magic key

				wxString prospectName;
				if ( !wrsp->getResponse(0).IsEmpty() )
					prospectName = wrsp->getResponse(0).BeforeFirst('=');

				int nn=0, hd_line = -1;
				bool is_global_var = false;
				bool is_user_base_class = false;

				for ( nn=0; nn< wrsp->numLines(); nn++) // scan the response for SV content
				{
					if ( wrsp->getResponse(nn).Find("HD = ") != wxNOT_FOUND && hd_line == -1 ) // Found an HD
						hd_line = nn; // capture only the 1st HD line 
					if (( is_global_var == false) && (wrsp->getResponse(nn).Find("BaseGlobalVar") != wxNOT_FOUND ))
						is_global_var = true;
					if (( is_user_base_class == false) && (wrsp->getResponse(nn).Find("UserBaseClass") != wxNOT_FOUND )) // User is overriding UserBaseClass
						is_user_base_class = true;
				}

				if ( internal_debug() > 0)
					fprintf( stderr, "      (%s)1 prospect %s HD line = %d %s\n",
							IdeDebuggerQueryName(reason), prospectName.c_str(), hd_line, is_global_var ? "(global var)" : "" );

				if ( hd_line >= 0 ) // do SV print processing
				{
					if ( ( hd_line != 1 ) || wrsp->getResponse(hd_line).Find("HD = 0") == wxNOT_FOUND )  // HD = 0 means no context
					{
						// clean up name, trimming spaces from both sides
						prospectName.Replace("\"","");
						prospectName.Replace("~","");
						prospectName.Replace("\\n","");
						prospectName.Replace("&","");
						prospectName.Replace("printvar ","");
						prospectName.Trim(false); // Removes spaces from the left
						prospectName.Trim(true); // Removes spaces from the right

						if(!prospectName.IsEmpty())
						{
							// The following uses an extern "C" function so that libvars.so doesn't need to be compiled debug
							wxString BasicVarToolTip = "(char*)(UTL_SvGuiToolTip(&" + prospectName;
							if ( is_global_var )
								BasicVarToolTip += ".Var.HD))";
							else if ( is_user_base_class )
								BasicVarToolTip = prospectName + ".GetTextPrivate()"; // Fetch the private get text method from UserBaseClass 138353 RM
							else
								BasicVarToolTip += ".HD))"; 
							debuggerController *ctrl = get_controller();
							if (ctrl)                                  // issue new print to
							{
								std::shared_ptr<CommandPackage> cmd = ctrl->printVariable( BasicVarToolTip ); 
								if ( cmd ) doc->pushCommand ( cmd );
							}

							// The following uses an extern "C" function so that libvars.so doesn't need to be compiled debug
							wxString BasicVarDisplay = "&" + prospectName + "";
							if (ctrl)                                  // issue new dprint to
							{
								// get print back online
								std::shared_ptr<CommandPackage> cmd = ctrl->printVariable(BasicVarDisplay ); 
								if ( cmd ) doc->pushCommand ( cmd );
							}
						}
					}
					do_display = false; // dont print out a general tooltip for this information
				}
				else if(is_global_var)
				{
					// GDB does not print HD field for globals, that's why this code tries to print basic var member of global uvar

					// clean up name, trimming spaces from both sides
					prospectName.Replace("\"","");
					prospectName.Replace("~","");
					prospectName.Replace("\\n","");
					prospectName.Replace("&","");
					prospectName.Replace("printvar ","");
					prospectName.Trim(false); // Removes spaces from the left
					prospectName.Trim(true); // Removes spaces from the right

					if(!prospectName.IsEmpty())
					{
						// The following uses an extern "C" function so that libvars.so doesn't need to be compiled debug
						wxString BasicVarToolTip = prospectName + ".Var";
						debuggerController *ctrl = get_controller();
						if (ctrl)                                  // issue new print to
						{
							std::shared_ptr<CommandPackage> cmd = ctrl->printVariable( BasicVarToolTip ); 
							if ( cmd ) doc->pushCommand ( cmd );
						}
					}
					do_display = false; // dont print out a general tooltip for this information
				}
				else // it wasnt an SV, just print it
				{
					do_display = true;

					if ( wrsp->numLines() > 1 ) // possible error
					{ 
						for (int n = 0; n < wrsp->numLines(); n++) // scan the response for SV content
						{
							if ( wrsp->getResponse(n).Find("error") != wxNOT_FOUND )
							{
								do_display = false; // bail without doing any further processing
							}
						}
					}
				}
	    
				if ( internal_debug() > 0)
					fprintf( stderr, "      (%s)2 prospect %s HD line = %d, do_display = %s \n",
							IdeDebuggerQueryName(reason), prospectName.c_str(), hd_line, do_display?"T":"F" );

				if ( prospectName.Find("printvar  &") != wxNOT_FOUND && do_display)
				{
					// We don't want to printvar "printvar &var" like tooltips
					if(wrsp->getResponse(1).Find(" 0x") != wxNOT_FOUND )  // handle SV tooltip 
					{
						// may be a request to view a structured variable
						if ( internal_debug() > 0)
							fprintf( stderr, "      (%s)2 prospect %s found UTL_SvGuiDisplay, take it apart \n",
									IdeDebuggerQueryName(reason), prospectName.c_str() );

						wxString magic_sv_number = wrsp->getResponse(1);
						magic_sv_number = magic_sv_number.Mid(magic_sv_number.Find("0x"));
						magic_sv_number.Replace("\n", "");
						magic_sv_number.Replace("\"", "");

						// 64-bit value for later 64-bit pointers
						long long unsigned unsignedVal = 0;
						sscanf(magic_sv_number.c_str(), "%Lx",&unsignedVal);
						UTL::BasicVar * ptr = (UTL::BasicVar*)unsignedVal;

						if ( ptr ) // its not initialized -- do nothing else
						{
							wxString svnamex = prospectName;
							svnamex.Replace("\"","");
							svnamex.Replace("~","");
							svnamex.Replace("\\n","");
							svnamex.Replace("printvar  &","");
							svnamex.Trim(false); // Removes spaces from the left
							svnamex.Trim(true); // Removes spaces from the right

							SetSvPtr ( ptr, svnamex ); 

							if ( internal_debug() > 0)
								fprintf( stderr, "IDQ_set_print %s, push 2nd serviceloop at %s\n",
											  svnamex.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

							std::shared_ptr<CommandPackage> cmd = get_controller()->start_service_loop(); 
							doc->pushCommand ( cmd );  // issue command 
						}
					}
					do_display = false; // bail without doing any further processing
				}
			}

			if ( internal_debug() > 0)
				fprintf( stderr, "      (%s)3 do_display = %s of %d lines \n",
							IdeDebuggerQueryName(reason),  do_display?"T":"F", wrsp->numLines() );

			wxString tipString = wxEmptyString; // the tip string

			if (do_display)
			{
				if ( wrsp->numLines()-1 > TIP_LINE_LIMIT ) // limit the number of lines to stuff into a tooltip
				{
					if (internal_debug() > 0 )
						fprintf(stderr, "gdbProcI::handleResponse() tooltip string has %d lines, limit is %d \n",
							wrsp->numLines(), TIP_LINE_LIMIT );

					bool oneLine = true;
					for (nn=0; nn<wrsp->numLines()-1; nn++)
					{
						wxString tmp =  wrsp->getResponse(nn).AfterFirst('=');

						if( tmp.Find("^done") == wxNOT_FOUND &&
							tmp.Find("gdb") == wxNOT_FOUND &&
							tmp.Find("printvar") == wxNOT_FOUND )
						{
							wxRegEx reg("[\\\n]");
							reg.Replace(&tmp, wxEmptyString);

							tmp.Trim(false); // Removes spaces from the left
							tmp.Trim(true); // Removes spaces from the right

							if(!tmp.IsEmpty())
							{
								if ( nn < TIP_LINE_LIMIT/2 ) 
								{
									tipString = tipString.Append( tmp );
								}
								else if ( nn == TIP_LINE_LIMIT/2 )
								{
									tipString = tipString.Append( " ...");
								}
								else if ( nn > wrsp->numLines() - (TIP_LINE_LIMIT/2) )
								{
									tipString = tipString.Append( tmp );
								}

								if (nn < wrsp->numLines()-1 && !oneLine) 
									tipString = tipString.Append( "\n" );

								oneLine = false;
							}

						}
					}
				}
				else  // just get the string(s)
				{
					if ( internal_debug() > 0)
						fprintf(stderr, "      compose tooltip string from lines %d to %d\n",
								0, wrsp->numLines() );

					for (nn=0; nn<wrsp->numLines(); nn++)
					{
						wxString tmp =  wrsp->getResponse(nn);

						if( tmp.Find("^done") == wxNOT_FOUND &&
							tmp.Find("gdb") == wxNOT_FOUND &&
							tmp.Find("print") == wxNOT_FOUND )
						{
							tmp = tmp.AfterFirst('=').RemoveLast();

							if(!tmp.IsEmpty())
							{
								wxRegEx reg("[\\\n]");
								reg.Replace(&tmp, wxEmptyString);

								tmp.Replace("\\n", "");
								tmp = tmp.Trim(false); // Removes spaces from the left
								tmp = tmp.Trim(true); // Removes spaces from the right
							}

							if(!tmp.IsEmpty())
							{
								if (!tipString.IsEmpty()) 
								{
									tipString = tipString.Append( "\n" ); // does this make the tooltip better? yes.
								}

								tipString = tipString.Append( tmp );
							}
						}
					}
				} 

				// Get the name of printed variable
				wxString objName = wrsp->getResponse(0);
				objName.Replace("&\"printvar  ", "");
				objName.RemoveLast(3);

				// GDB doesn't know what it is printing, i.e.a variable name, function name, constant value........
				// So wee need to have some control before printing
				if( objName != tipString && // GDB tries to print constant
					tipString.Find("no debug info") == wxNOT_FOUND &&// GDB tries to print function
					tipString != wxEmptyString ) // GDB tries to print empty string
				{
					if ( internal_debug() > 0)
						fprintf(stderr, "gdbProcI::handleResponse() send tooltip string = `%s`\n",
								tipString.c_str() );
					
					tipString.Prepend(objName + " = ");

					if( tipString.Find("SvGuiToolTip") != wxNOT_FOUND )
						tipString.Prepend("\n \n \n "); // Trick, to fool PushDebugTip

					doc->PushDebugTip( tipString ); // push it to the stc, if !do_display it gets turned off
					doc->StartSuspendCount(IDQ_set_print);  // suspend after a pod viewing
				}
			}
		}
		break;

		case IDQ_user_reset : // handle cleanup after reset action
		{
			// we dont know for a fact that this is true.... is there a way to confirm it?
			set_debugger_status( EVM_DebuggerTargetRunning ); 
			if (sob) 
			{
				sob->SetTestProgramState(sob->GetTestProgramState());
			}
			std::shared_ptr<CommandPackage> cmd = get_controller()->getBreakpoints();   
			if ( cmd ) doc->pushCommand ( cmd );  // boom.
		} 
		break;

		case IDQ_set_reset : // new reset model
		{
			doc->UpdateAllViews(); // and push out the changes into the stack view
		} 
		break;


		case IDQ_stepoff_install:
		{
			// the response for the GDB's insrunpoint
		}
		break;

		case IDQ_set_suspend : //handle the response for when
		{  // we do not enter suspend mode because utlrt is running
			if ( wrsp->numLines() > 0 )
			{	   
				if ( !wrsp->getResponse(0).IsEmpty() ) // we got some thing
				{
					wxString tmp = wrsp->getResponse(0);
					if ( wrsp->getResponse(0).Cmp ("Running") == 0 ) // its our keyword
					{
						if (internal_debug() > 0 )
							fprintf(stderr, "IDQ_set_suspend is Running, update tool\n" );
					}
				}
			}
		}
		break;

		// weve issued the command that starts the service loop AND received 
		// a reply, set the modes so we are officially suspended
		// UNFORTUNATELY ... this command does not have to return, and the
		// IDQ_end_suspend can make it return.
		case IDQ_stepoff_enable :  // stepoff to nowhere breakpoint enable
		case IDQ_stepoff_disable : // stepoff to nowhere breakpoint disable
		case IDQ_set_focus :  // explict set focus
		case IDQ_rev_threads : // restart threads at step, next
		case IDQ_set_paths: // reintegrate paths
		case IDQ_find_exec_thread: // deprecated query all threads to find the exec thread 125695
		case IDQ_set_active_thread: //  deprecated set the thread we want to work on 
		case IDQ_set_stack_levels:
		case IDQ_set_utlrt_up:
		case IDQ_set_utlrt_down:
		case IDQ_start_target: //sean reattach
		case IDQ_set_assign : // assign scalar  
		case IDQ_get_sv: // get SV data meta command
		case IDQ_set_sv: // set SV data meta command
		case IDQ_set_user : // dont do anything with the user commands...
		case IDQ_set_jump : // jump args are handled in gdb
		case IDQ_get_status:  // get debugger status
		case IDQ_warn_step_throw : // configure capabilities 
		case IDQ_custom_procs : // install custom debugger commands
		case IDQ_custom_reset:  // custom reset behavior
		case IDQ_custom_sync:   // custom gui resync behavior
		case IDQ_thread_appear: // unsolicited thread appears message
		case IDQ_thread_exit:   // unsolicited thread exit message
		// moved to event 
		case IDQ_event_msg :   //base event if we dont know...
		case IDQ_event_segflt :  // segmentation fault
		case IDQ_event_brkpt :  // breakpoint hit
		case IDQ_event_tappear : // thread appears
		case IDQ_event_texit :  // thread exits
		case IDQ_event_tstop  :  // thread stopped
		case IDQ_event_newlib  :  // new library
		case IDQ_event_attach:    // attach process while running
		case IDQ_event_detach:    // detach process while running
		//should never get here, routed to handleEvent() 
		case IDQ_empty :  // no command was posted
		break; 

		case IDQ_detach_target: //sean detach
		break;

		case IDQ_quit :  // should never happen, but when it does, do the right thing.
		break; 

		case IDQ_set_locals_outline_ubr :
		{
			bool runImmediate = false;
			if(m_outlineService && wrsp->numLines() > 0 && doc)
			{
				wxString firstLine = wrsp->getResponse(1);
				if(firstLine.Find("Target is Running") == wxNOT_FOUND)
				{
					wxString filename = firstLine.AfterFirst('"').BeforeFirst(':');
					std::map< wxString, std::pair <wxString, wxString> > varMap;
					// Parse local variables (lv)
					for (int line = 2; line < wrsp->numLines(); line++)
					{
						wxString currentLine = wrsp->getResponse(line);
						wxString name, type, address;
						if(currentLine.Find("LOCALS") != wxNOT_FOUND)
						{
							currentLine.Replace("{\\\"", "{");
							currentLine.Replace("\\\", \\\"", ",");
							currentLine.Replace("\\\"}", "}");
							name = currentLine.AfterFirst('{').BeforeFirst(',').ToAscii();
							type = currentLine.AfterFirst(',').BeforeFirst(',').ToAscii();
							address = currentLine.AfterLast(',').BeforeFirst('}').ToAscii();

							varMap[name] = std::pair < wxString, wxString > (type, address);
						}
					}
					runImmediate = (m_outlineService->BuildLibrary(varMap, filename) == 0);
				}
			}

			runImmediate = runImmediate && m_outlineLib != "" && m_outlineCallback != "";
			doc->DebugExecuteOutlineCode(m_outlineLib, m_outlineCallback, true, runImmediate);

			ResetOutlineService();
			break;
		}
		case IDQ_set_locals_outline :
		{
			bool runImmediate = false;
			if(m_outlineService && wrsp->numLines() > 0 && doc)
			{
				if(wrsp->getResponse(0).Find("Target is Running") == wxNOT_FOUND)
				{
					std::map< wxString, std::pair <wxString, wxString> > varMap;
					// Parse local variables (lv)
					for (int line = 0; line < wrsp->numLines(); line++)
					{
						wxString currentLine = wrsp->getResponse(line);
						wxString name, type, address;
						if(currentLine.Find("LOCALS") != wxNOT_FOUND)
						{
							currentLine.Replace("{\\\"", "{");
							currentLine.Replace("\\\", \\\"", ",");
							currentLine.Replace("\\\"}", "}");
							name = currentLine.AfterFirst('{').BeforeFirst(',').ToAscii();
							type = currentLine.AfterFirst(',').BeforeFirst(',').ToAscii();
							address = currentLine.AfterLast(',').BeforeFirst('}').ToAscii();

							varMap[name] = std::pair < wxString, wxString > (type, address);
						}
					}
					runImmediate = (m_outlineService->BuildLibrary(varMap, doc->GetCDFile()) == 0);
				}
			}

			runImmediate = runImmediate && m_outlineLib != "" && m_outlineCallback != "";
			doc->DebugExecuteOutlineCode(m_outlineLib, m_outlineCallback, false, runImmediate);

			ResetOutlineService();
			break;
		}

		default :
		if (internal_debug() > 0 )
			fprintf(stderr, "gdbProcI::handleResponse( (%d) %s) issue %d is unhandled\n",
				(int)reason, IdeDebuggerQueryName(reason), issue_number ); 
		break;
	}

	wrsp->setResult( isok ); // set response result.
	doc->SetCommandRecv (wrsp); // tell parental unit 

	sob->SetTestProgramState(EV_CURTP->GetState());

	if ( isok == DFUNC_FAIL ) // was there a problem processing the command ???
	{
		if ( internal_debug() > 0 ) // stop the crutch.
		{
			// print out the bad stuff...
			if (internal_debug() > 0 )
				fprintf(stderr, "\ngdbProcI::handleResponse(%s) Error lines 0..%d \n",
					IdeDebuggerQueryName(reason), wrsp->numLines() ); 
			for (nn=0; nn< wrsp->numLines(); nn++)
			{
				if (internal_debug() > 0 )
					fprintf(stderr, "[%d] `%s`\n", nn, wrsp->getResponse(nn).c_str() );
			}
		}
	}
	else  // cleanup, so we can handle chained actions 
	{
		if (m_parent && m_parent->IsCommandComplete() == 2 )
		{
			m_parent->ResetCommands(); // clear up everything
			m_post_command = NULL;
			m_parent->StartSuspendCount(reason); // command completed, start timer to suspend
		}
	}

	if ( internal_debug() > 63 )
		fprintf(stderr, "Completed handing response `%s` at %s\n",
				IdeDebuggerQueryName(reason), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	return isok;
}

/** read a terminated response from gdb, it may be
  multiple lines.
  @return returns 0 for success, 1 method call failed
 */
int gdbProcI::read_stdout( const wxString &from_line ) 
{
	IdeDebugDocument *doc = get_document();
	if (doc == NULL ) return 1;

	{
		const  char* dbgCloneOut = getenv("TEST_TOOL_DBG_CLONE_FILE");
		if(dbgCloneOut != NULL && strlen(dbgCloneOut) > 0)
		{
			std::ofstream cloneOut(dbgCloneOut, std::ofstream::out | std::ofstream::app);
			if(cloneOut.is_open())
			{
				cloneOut << from_line;
				cloneOut.close();
			}
		}
	}

	const wxString threadstr = doc->GetThread();
	int dopush = 0;

	wxString my_response = ""; // cache string

	wxArrayString my_lines; // divide and conquer 
	wxStringTokenizer tkz( from_line, wxT("\n"));

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

	int line = 0;
	while ( tkz.HasMoreTokens() ) // parse lines to an array
	{
		my_lines.Add( tkz.GetNextToken() ); 
	}

	// Tracking command begin with & and ^ symbols
	static bool commandStarted = false;

	// Used to tack async commands like attach process begin/end
	static bool attachStarted  = false;
	static bool attachFinished = false;
	// Used to fool the parser, because it is NOT POSSIBLE TO TURN OFF GDB LOGGING, sorry
	static bool revThreads  = false;

	{
		// Checking is there any unfinished response
		static wxString split = wxEmptyString;

		if(split != wxEmptyString && my_lines.Count() > 0)
		{
			// Previous response is not empty!
			my_lines[0] = split + my_lines[0];
			split = wxEmptyString;
		}
		// Detecting splitted response!
		if(!from_line.EndsWith("\n") && my_lines.Count() > 0)
		{
			split = my_lines.Last();
			my_lines.RemoveAt(my_lines.Count() - 1);
		}
	}

	for ( line = 0; line< my_lines.GetCount(); line++)
	{
		wxString token = my_lines[line]; 
		if(token.StartsWith("&\"interpreter") || token.StartsWith("&\"warning"))
		{
			// Skipping, this kind of commands executed from proc file, or to trap UTLRT
			// Both doesn't processed in TestTool
			continue;
		}

		char tks = token[0];
		if ( tks == '&' )
		{
			if(attachStarted && !commandStarted)
			{
				// Something wrong, attach process is not finished
				attachStarted = false;
			}

			if(commandStarted && !m_responseArray.IsEmpty())
			{
				// It's BAD! previous command not finished properly!
				if(false) // Loose the output!
				{
					std::shared_ptr<ResponsePackage> r1 = GetUserResponse(); // get the current response buffer
					if (!r1)
						r1 = AllocUserResponse();  // start new response block

					if(r1)
					{
						r1->setCResult(true);

						for ( int iline = 0; iline< m_responseArray.GetCount(); iline++)
						{
							r1->setResponse (m_responseArray[iline], iline);
						}

						pushUserResponse(r1);  // send command result text
						ClearUserResponse(); // prepare for new command
						check_debugger(); // handle response
					}
				}
				ClearUserResponse(); // prepare for new command
				m_responseArray.empty();
			}

			revThreads = false;
			if(token.StartsWith("&\"attach"))
			{
				// Attach process started
				// This process is not ending with ^done, that's why we need to track the attach process manually
				// The attach is finished when TestTool recive the following message from GDB - "[Thread debugging using..."
				// TIP : GDB thinks that attach process doesn't include library loading and thread listing processes
				attachStarted = true;
			}
			else if(token.StartsWith("&\"revthreads"))
			{
				revThreads = true;
			}

			// We get the command response start!
			commandStarted = true;
			// Preparing for new response block!
			m_newResponse = true;
		}
		else if ( tks == '^' && commandStarted)
		{

			if(token == "^done")
			{
				// Attach process is not ending by ^done, we are waiting for "[Thread debugging using..."
				if(!attachStarted)
					commandStarted = false;
			}
			else if (token == "^running")
			{
				commandStarted = false;
				if(!revThreads)
				{
					set_debugger_status ( EVM_DebuggerTargetRunning );
					doc->walkCompleted();
				}

			}
			else if(token.StartsWith("^error"))
			{
				commandStarted = false;
				doc->walkCompleted();
				//set_debugger_status ( EVM_DebuggerTargetError ); // DebuggerTargetStopped
				//if (frame) frame->RaiseWindow();
				wxString errorMsg = "";
				int errPos = token.Find("msg=");
				if(errPos != wxNOT_FOUND)
				{
					errorMsg = "Error: " + token.Mid(errPos + 4, token.Len()) . AfterFirst('"').BeforeLast('"');
					if (frame) frame->UnisonStatusText ( errorMsg , USTATUS_FOREVER);
				}
			}
		}
		else if ( tks == '=' )
		{
			// GDB can send some info during debug, like loading library or stopping on breakpoints
			// We dont want to send it to issued command interpreter
			if ( token.StartsWith("=library-loaded") )
			{
				// Show library symbol loading process
				IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
				if (frame)
				{
					wxString libSr = "target-name=\"";
					wxString libnam("Reading ");
					libnam.Append(token.Mid(token.Find(libSr)).AfterFirst('"').BeforeFirst('"'));
					frame->UnisonStatusText ( libnam, USTATUS_VSHORT );
				}

				// Don't do anything with this info! Code already did what we need.
				continue;
			}
			else if ( token.StartsWith("=library-unloaded") )
			{
				// Show library symbol loading process
				IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
				if (frame)
				{
					wxString libSr = "target-name=\"";
					wxString libnam("Unloading ");
					libnam.Append(token.Mid(token.Find(libSr)).AfterFirst('"').BeforeFirst('"'));
					frame->UnisonStatusText ( libnam, USTATUS_VSHORT );
				}

				// Don't do anything with this info! Code already did what we need.
				continue;
			}
		}
		else if ( tks == '*' )
		{
			// When GDB stops because of some reasons, like breakpoint, interrupt signal, segmentation signal...
			// it return "*stopped,..." response, it is not a response for a command, so we don't want to handle it
			// in check_debugger()!
			if ( token.StartsWith("*stopped") )
			{
				bool stepRangeEnded = token.Find("end-stepping-range")			!= wxNOT_FOUND;
				bool functionFinished = token.Find("function-finished")			!= wxNOT_FOUND;
				bool signalRecived = token.Find("signal-received")				!= wxNOT_FOUND;
				bool breakpointHitted = token.Find("breakpoint-hit")			!= wxNOT_FOUND;
				bool breakpointModified = token.Find ("breakpoint-modified")	!= wxNOT_FOUND;
				bool checkState = token.Find ("signal-meaning=\"Signal 0\"")	!= wxNOT_FOUND;


				if( breakpointHitted || signalRecived || stepRangeEnded || functionFinished )
				{
					clockStop("Breakpoint", false);
					wxString currLine = token;
					currLine.Replace("\"", "", true);
					currLine.Replace("}", "", true);

					wxStringTokenizer br_details( currLine, wxT(","));
					long brLine = -1, brNum = 0;
					wxString fName = wxEmptyString;

					while ( br_details.HasMoreTokens() )
					{
						wxString currToken = br_details.GetNextToken();
						if(currToken.Find("fullname") != wxNOT_FOUND)
						{
							currToken.Replace("fullname=","");
							fName = currToken;
						}
						else if(currToken.Find("bkptno") != wxNOT_FOUND)
						{
							currToken.Replace("bkptno=","");
							if(!currToken.ToLong(&brNum))
							{
								brNum = 0;
							}
						}
						else if(currToken.Find("line") != wxNOT_FOUND)
						{
							currToken.Replace("line=","");
							if(!currToken.ToLong(&brLine))
							{
								brLine = -1;
							}
						}
						else if( (token.Find("stopped,frame=") != wxNOT_FOUND ))
						{
							// GDB attch is complete when all library symbols are loaded, BUT
							// GDB says that it is attached after the command issued.
							// using 'attach' variable, some part of the parser is disabled
							// during attach process and enabled after it finishes!
							// After loading all symbols we need to fool the TestTool to 'SEE'
							// that attach is completed!
						}
					}
					if ( breakpointHitted )
					{
						m_parent->DebuggerEventBreakpoint( (int)brNum);
					}

					if ( breakpointModified )
					{
						std::shared_ptr<CommandPackage> cmd = get_controller()->getBreakpoints();
						if(cmd) m_parent->pushCommand ( cmd );

						if (  tr_sp->run_mode_flag != EVx_EXEC_RUN )
						{
							std::shared_ptr<CommandPackage> cmd1 = get_controller()->cont();   
							if ( cmd1 ) doc->pushCommand ( cmd1 );
						}
					}

					if(!checkState)
					{
						if (frame) frame->RaiseWindow();
						set_debugger_status ( EVM_DebuggerTargetStopped );
					}
					continue;
				}
			}
		}
		else if ( tks == '~' )
		{
			if(attachStarted && token.StartsWith("~\"[Thread debugging using"))
			{
				// Thats it, attach finished!
				attachStarted = false;
				commandStarted= false;
			}
		}
		else if ( tks == '(' )
		{
			if ( token == "(gdb)" )
			{
				// Suppress unnecessary output
				continue;
			}
		}

		if(m_newResponse)
		{
			m_responseArray.Empty();
			m_newResponse = false;
		}

		if(commandStarted)
		{
			m_responseArray.Add(token);
			// Right Place to Append Debug Console Text!
			my_response.Append(token);
			my_response.Append("\n");
		}

		if(!commandStarted && !m_responseArray.IsEmpty())
		{
			std::shared_ptr<ResponsePackage> r1 = GetUserResponse(); // get the current response buffer
			if (!r1)
				r1 = AllocUserResponse();  // start new response block

			if ( token == wxString("^running") )
			{
				doc->SetCurrentDebugPosition ( "", -1, false );  //clear the current line pointer		
			}

			if (r1)
			{
				r1->setCResult(true); 

				for ( int iline = 0; iline< m_responseArray.GetCount(); iline++)
				{
					r1->setResponse (m_responseArray[iline], iline); 
				}

				pushUserResponse(r1);  // send command result text
				ClearUserResponse(); // prepare for new command
				check_debugger(); // handle response
			}

			m_responseArray.Empty();
			m_newResponse = true;

		}
	}

	if (m_parent && !my_response.IsEmpty())
	{
		DebugCommandView *vw3 = (DebugCommandView*)m_parent->GetDebugView( "DebugCommandView" );
		if (vw3)  // if its created 
		{
			if (vw3->GetEditor() ) // send it the text
			{
				vw3->GetEditor()->AppendText( "[USER] " );
				vw3->GetEditor()->AppendText( my_response );
				vw3->GetEditor()->AppendText( "\n" );
				return DFUNC_SUCCESS;  // and return
			}
		} 
	} // else let it default to the ide console
	return DFUNC_FAIL;
}

/** read response from gdb, it may be multiple lines.
  @return returns 0 for success, 1 method call failed
 */
int gdbProcI::read_stderr( const wxString &from_line ) 
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::read_stderr(`%s`) som\n", from_line.c_str() );

	// decompose lines into possible responses
	wxString  my_response = from_line; // cache string
	wxStringTokenizer tkz( my_response, wxT("\n"));
	while ( tkz.HasMoreTokens() )
	{
		wxString token = tkz.GetNextToken(); 

		if (token.Cmp ("(gdb)") == 0 || strlen (token) <= 1 ) // this is also the end of a command
		{
			// were done
			std::shared_ptr<ResponsePackage> r2 = GetServiceResponse();
			if (r2)
			{
				r2->setResponse (token, r2->numLines());
				pushServiceResponse(r2);
				ClearServiceResponse();
			} 
			else 
			{
				r2 = AllocServiceResponse();
				r2->setResponse (token, r2->numLines());
				pushServiceResponse(r2);
				ClearServiceResponse();
			}
		}
		else // didnt fit these two categories, its some kind of 
		{  // info that will have to be evaluated to see what it is
			std::shared_ptr<ResponsePackage> r3 = GetServiceResponse();
			if (r3)
			{
				r3->setResponse (token, r3->numLines());
			} 
			else 
			{
				r3 = AllocServiceResponse();
				r3->setResponse (token, r3->numLines());
			}
		}
	}

	if ( tkz.GetLastDelimiter() == '\n' ) 
	{
		std::shared_ptr<ResponsePackage> rx = GetServiceResponse();
		if (rx)
		{
			pushServiceResponse(rx);
			ClearServiceResponse();
		} 
	}
	return DFUNC_SUCCESS;
}

/** send a command string into the debugger process
  @return returns 0 if successful, 1 if it did not accept it
 */
int gdbProcI::set_command ( const wxString &str, IdeDebuggerQuery why )
{
	if (internal_debug() > 0 )
		fprintf ( stderr, "gdbProcI::set_command (`%s`) som\n", str.c_str() );

	wxString fake = wxString::Format ("%s\n", str.c_str() );

	std::shared_ptr<CommandPackage> cpkg = std::make_shared<CommandPackage>();
	cpkg->setCommand ( str );
	cpkg->setTimestamp ( wxDateTime::UNow() );
	cpkg->setReason ( why );
	cpkg->setResponseHandle ( getUserResponseHandle()  ); // set in milliseconds?

	// get the debugger process and forward the string
	if (m_parent) 
	{
		DebuggerProcess *proc = m_parent->GetProcess();
		if (proc)
		{
			wxString strClk;
			strClk = "SendCommand1::";
			strClk.Append(IdeDebuggerQueryName(why));
			clockSplit(strClk, false);
			proc->SendCommand(fake);
			DebugCommandView *vw3 = (DebugCommandView*)m_parent->GetDebugView( "DebugCommandView" );
			if (vw3)  // if its created 
			{
				if (vw3->GetEditor() ) // send it the text
				{
					vw3->GetEditor()->AppendText( "[CMD] " );
					vw3->GetEditor()->AppendText( str  );
					vw3->GetEditor()->AppendText( "\n" );
                    cpkg.reset();
					return DFUNC_SUCCESS;  // and return
				}
			}

            cpkg.reset();
			return DFUNC_SUCCESS;
		}
	}

    cpkg.reset();
	return DFUNC_FAIL;
}


std::shared_ptr<ResponsePackage> gdbProcI::GetUserResponse()
{
	return m_current_uresponse;
}

std::shared_ptr<ResponsePackage> gdbProcI::AllocUserResponse()
{
	m_current_uresponse = std::make_shared<ResponsePackage>();
	m_current_uresponse->setTimestamp ( wxDateTime::UNow() );
	m_current_uresponse->setReason ( IDQ_set_user );
	return m_current_uresponse;
} 

void gdbProcI::ClearUserResponse() 
{
	m_current_uresponse.reset();
}

std::shared_ptr<ResponsePackage> gdbProcI::GetServiceResponse()
{
	return m_current_sresponse;
}

std::shared_ptr<ResponsePackage> gdbProcI::AllocServiceResponse()
{
	m_current_sresponse = std::make_shared<ResponsePackage>();
	m_current_sresponse->setTimestamp ( wxDateTime::UNow() );
	m_current_sresponse->setReason ( IDQ_set_service );
	return m_current_sresponse;
} 

void gdbProcI::ClearServiceResponse() 
{
	m_current_sresponse.reset();
}

// issue a command from the fifo to the debugger
void gdbProcI::IssueCommand ( std::shared_ptr<CommandPackage> cpkg )  
{

	clockStart(cpkg->getCommand().c_str());

	// get the debugger process and forward the string
	if (m_parent && cpkg) 
	{
		cpkg->setTimestamp ( wxDateTime::UNow() );           // encode real current time      
		DebuggerProcess *proc = m_parent->GetProcess();
		if (proc)
		{
			// THREAD FLUX HANDLING - this is when the exec thread is stopped, killed
			// and then restarted as a new threadid. When it is in the middle of 
			// this process, you should not ( can not ) send command at gdb for
			// a duration, especially those commands that reference a specific thread id
			// because it is in the process of changing that id. If you do send
			// gdb commands, it will block out the stdin comm channel.

			if ( m_thread_flux == true 
					&&  !( cpkg->getReason() == IDQ_custom_focus 
						|| cpkg->getReason() == IDQ_set_focus
						|| cpkg->getReason() == IDQ_set_reset) )
			{  
				if (internal_debug() > 0 )
					fprintf(stderr, "%s [cmd] gdbProcI::IssueCommand(%s) dequeuing command because of thread flux \n",
						cpkg->getTimestamp().Format("%H:%M:%S.%l").c_str(),
						IdeDebuggerQueryName( cpkg->getReason()) );	 
			} 

			if (cpkg->getReason() == IDQ_add_breakpoint         ||
					cpkg->getReason() == IDQ_load_breakpoints   ||
					cpkg->getReason() == IDQ_save_breakpoints   ||
					cpkg->getReason() == IDQ_sync_breakpoints   ||
					cpkg->getReason() == IDQ_delete_breakpoint  ||
					cpkg->getReason() == IDQ_disable_breakpoint ||
					cpkg->getReason() == IDQ_enable_breakpoint  ||
					cpkg->getReason() == IDQ_quit  )
			{
				trapUtlrt();
			}

			wxString fake = wxString::Format("%s %s\n",cpkg->getCommand().c_str(), cpkg->getArgs().c_str());
			if ( internal_debug() > 0 )
			{
				fprintf(stderr, "%s [cmd] gdbProcI::IssueCommand(%s) `%s %s` status=%s sync=%s, suspend=%d, walk=%d, reset=%d , flux=%d sem=%d\n",
						cpkg->getTimestamp().Format("%H:%M:%S.%l").c_str(),
						IdeDebuggerQueryName( cpkg->getReason()),
						cpkg->getCommand().c_str(), 
						cpkg->getArgs().c_str(), 
						IdeDebuggerStateName( get_status()),
						cpkg->getSync() ?"true":"false",
						getInSuspend(),
						getInWalk(),
						getInReset(), m_thread_flux, SharedMemory::Locked() );
			}

			// reset -- could be at a breakpoint
			// so send gdb and INT to wake it up and clear the comm path
			if ( cpkg->getReason() == IDQ_set_reset )
			{
				m_parent->walkCompleted(); //let the debug doc know were interrupting 
				stop_suspend(); // we want control back
				m_parent->zapCommands(); // to clear the command stack and current command
				int k1=-1, k2=-1;
				int dpid = get_debugger_pid();
				k1 = kill ( dpid, 0 );
				if ( k1 == 0 ) // 0=exists, -1=pid bad, errno tells why gdb is still alive
				{
					k2 = kill( dpid, SIGINT );
					if ( k2 != 0 ) 
						return; // fail SIGINT  
				}
				if ( internal_debug() > 0 )
					fprintf(stderr, "%s [cmd] gdbProcI::IssueCommand(%s) sent SIGINT to %d, k=%d,%d\n",
							cpkg->getTimestamp().Format("%H:%M:%S.%l").c_str(),
							IdeDebuggerQueryName( cpkg->getReason()), dpid, k1, k2 );	 
			}

			// pseudo commands that are not subject to the "walking" behavior
			// but still need to be executed in the stream of commands


			// make suspend processing client local, so if we attempt to
			// issue another command, 
			if ( getInSuspend() == IDE_SUSPEND_OFF && cpkg->getReason() == IDQ_set_suspend )
			{
				//once we execute the suspend command, we will start the 2nd
				//command input in utlrt and we will be in suspend mode,
				//so we set the suspend mode flag here 
				setInSuspend( IDE_SUSPEND_ON );
				if ( internal_debug() > 0 )
					fprintf(stderr, "Suspend Source Breakpoint, Unison is in control.\n" );
			}

			// Walk behavior -- this enforces that every gdb command MUST
			// return a reply. This is mainly for the synchronous commands like
			// dstep, dnext, duntil that do not return until some state in the 
			// gdb or utlrt occurs and it then spits out a reply.
			// it also serves to notify, well, everyone when gdb stdin is blocked
			// or gdb not able to respond for unknown reasons.
			if ( cpkg->getSync() )  // there are some commands we dont do this for...
				m_parent->startWalkAction( cpkg->getReason());

			clockSplit("SendCommand2_before");
			proc->SendCommand(fake); // send command down to gdb 
			clockSplit("SendCommand2_after");
			m_post_command = cpkg; // tell ourselves about it
			m_parent->SetCommandSent (cpkg);  // and tell the parental unit

			DebugCommandView *vw3 = (DebugCommandView*)m_parent->GetDebugView( "DebugCommandView" );
			if (vw3)  // if its created 
			{
				if (vw3->GetEditor() ) // send it the text
				{
					wxString cmd_wrapper = cpkg->getCommand();
					{
						cmd_wrapper = wxString::Format("%s %s\n", cpkg->getCommand().c_str(), cpkg->getArgs().c_str());
					}
					//generate raw debugger transcript
					if (m_echo_debug > 0 && m_debug_chatter != NULL )
					{
						fprintf ( m_debug_chatter, "[stdin] %s %s\n", cmd_wrapper.c_str(), cpkg->getArgs().c_str() );
					} 
					vw3->GetEditor()->AppendText( "[CMD] " );
					vw3->GetEditor()->AppendText( cmd_wrapper );
					vw3->GetEditor()->AppendText( "\n" );
				}
			} 

			// note if we issued a IDQ_quit command, we will not be expecting any
			// further communication with the process. And we should start 
			// dismantling the debug doc/views/process once we are sure that the
			// debuggger process has terminated.
			if ( cpkg->getReason() == IDQ_quit )
			{
				if ( internal_debug() > 0 )
					fprintf(stderr, "gdbProcI::IssueCommand(IDQ_quit) final is_debugger_running = %s\n",
							is_debugger_running() ? "YES" : "NO" );
			}
		}
	}
}

std::shared_ptr<CommandPackage>  gdbController::custom_focus ( pthread_t tid )  // custom thread id focus behavior
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		wxString str = wxString::Format ( "0x%lx", tid ); 
		cmd->setCommand ( "cfocus" );
		cmd->setArgs ( str );
		cmd->setReason ( IDQ_custom_focus );
		return cmd;
	}
	return nullptr;
}

// sv service to start service loop
std::shared_ptr<CommandPackage> gdbController::start_service_loop() 
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		// add in new command that wont suspend if utlrt is running!
		cmd->setCommand ( "service_loop");
		cmd->setReason ( IDQ_set_suspend );
		cmd->setSync(false); // we dont need a reply to issue more commands
		return cmd;
	}
	return nullptr; 
}

// pseudo command to stop suspend state in the command stream 
std::shared_ptr<CommandPackage> gdbController::stop_service_loop() 
{
	return nullptr; 
}

std::shared_ptr<CommandPackage> gdbController::restore_brkenable() // restore enable setting for brkpts after reset 
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "enabreak" ); // needs args provided...
		cmd->setReason ( IDQ_restore_breakpoints );

		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::statestack()  // get the thread state and stack in one command
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "statestack " );  
		cmd->setReason ( IDQ_statestack );
		return cmd;
	}
	return nullptr;  
}

std::shared_ptr<CommandPackage> gdbController::stepoff_enable() // stepoff to nowhere breakpoint enable
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "enarunpoint" );  
		cmd->setArgs ( "evNotifyServerEvent" );
		cmd->setReason (IDQ_stepoff_disable );
		return cmd;
	}
	return nullptr;
}

std::shared_ptr<CommandPackage> gdbController::stepoff_disable() // stepoff to nowhere breakpoint disable
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "disrunpoint" );  
		cmd->setArgs ( "evNotifyServerEvent" );
		cmd->setReason (IDQ_stepoff_disable );
		return cmd;
	}
	return NULL;
}

std::shared_ptr<CommandPackage> gdbController::stepoff_init(const wxString &funcname )  // intall magic breakpoint 
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "insrunpoint" );
		cmd->setArgs ( funcname );
		cmd->setReason ( IDQ_stepoff_install );
		debuggerBreakpoints *brkii = get_parent()->GetBrkii();
		if (brkii)
		{
			brkii->AddMagicFunction ( funcname ); 
		}
		return cmd;
	}
	return NULL;
}

// output an sv, no, really.
// SV_TYPE is defined in /vobs/vars/include/user/UnisonGlobals.h 
// and also typedef double hdr_handle;

void gdbProcI::writeSV( svTransport *svtx )
{

	if (tr_sp->run_mode_flag != EVx_EXEC_BREAKPOINT )  
	{
		if (internal_debug() > 0)
			fprintf(stderr, " writeSV(0x%tX) bails, not at (src) breakpoint\n", (uintptr_t)svtx  ); 

		setWriteSV ( NULL ); // also clear that stale pointer    

		return;  // no data get out 
	}

	if ( svtx == NULL )
	{
		if (internal_debug() > 0)
			fprintf(stderr, " writeSV(0x%tX) bails, NULL object\n", (uintptr_t)svtx );       
		return;
	}

	if ( svptr_interlock == true )
	{
		if (internal_debug() > 0)
			fprintf(stderr, " writeSV(0x%tX) bails, interlock = true\n", (uintptr_t)svtx );       
		return;
	}

	bool shmLocked = SharedMemory::Locked();
	if ( !shmLocked )
	{
		if (internal_debug() > 0)
			fprintf(stderr, " writeSV(0x%tX) bails, qsem = %d\n", (uintptr_t)svtx, shmLocked );       
		return;
	}

	UTL_IDEData* idedata = GetUtlIdedata(); 
	if (idedata) 
	{
		// FOR NOW, read the SV 1st, until we get some preconditing methods
		idedata->SetVarPtr ( svtx->getVarPtr() ); // put in the SV handle

		std::shared_ptr<CommandPackage> cmd = get_controller()->start_service_loop();
		get_document()->pushCommand ( cmd );  // issue command 

		svptr_interlock = true;
	}

}  

void gdbProcI::writeSV2( svTransport *svtx )
{
	if (svtx == NULL)
	{
		if (internal_debug() > 0)
			fprintf(stderr, " writeSV2(0x%tX) bails, NULL object\n", (uintptr_t)svtx  );       
		return;
	}
	if ( svptr_interlock == false )
	{
		if (internal_debug() > 0)
			fprintf(stderr, " writeSV2(0x%tX) bails, interlock = false\n", (uintptr_t)svtx  );       
		return;
	}

	bool svtype_write_enable = true; // writing to unhanled SV types clears them
	wxString wr_message;
	UTL_IDEData* idedata = GetUtlIdedata(); 
	if (idedata) 
	{
		// FOR NOW, read the SV 1st, until we get some preconditing methods
		idedata->SetVarPtr ( svtx->getVarPtr() ); // put in the SV handle

		// we can continue now...
		SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if ( tryShmLock )
		{
			{	    
				// get a UTL_IDEData and fill it up

				idedata->SetVarPtr ( svtx->getVarPtr() ); // put in the SV handle 

				int nsites=0; // HACK HACK HACK  find out how many sites in the transport
				for ( nsites=1; nsites<(int)MAX_SUPPORTED_SITES; nsites++)
					if ( svtx->isSiteOk( (SITE)nsites ) == false )  
						break;

				if ( nsites-1 != 0 ) nsites-=1; // dont go to 0. really.

				int numd = 0; // first arg is num of dimensions (1 or 2?)
				int md0 = svtx->maxDimension0(); // 2nd arg is max num for D0
				int md1 = svtx->maxDimension1(); // 3nd arg is max num for D1
				int nmax = ( md0 > 0 ? md0 : 1 ) * ( md1 > 0 ? md1 : 1 );

				if (internal_debug() > 0)
					fprintf(stderr, " writeSV2() SetupData(%d,%d,%d,%d)\n",
							nsites+1, (int)svtx->getType(), (int)svtx->getConfig(), nmax );

				if ( svtx->getConfig() == SV_SCALAR_S ) // an exception... scalar value, single site
				{
					idedata->SetupData ( NO_SITES, svtx->getType(), svtx->getConfig(), nmax );  // glory init
					nsites=1;
				}
				else
					idedata->SetupData ( nsites+1, svtx->getType(), svtx->getConfig(), nmax );  // glory init

				// copy the svt into the UTL_IDEData
				int ii = 0, nn = 0, dims = 0;
				int row=0, col=0, ent=0;

				for (ii = 0; ii <nsites; ii++)
				{
					if (internal_debug() > 0)
						fprintf(stderr, " writeSV2() sites %d..%d doing site[%d], writing %d elements\n", 0, nsites, ii, nmax );

					switch( svtx->getType() )
					{
						case SV_INT:
							{
								UTL_IDEIntSiteData *idata = idedata->GetIntData(ii);
								if ( idata )
								{
									if ( svtx->readInt((SITE)(ii+1)) ) 
										idata->SetData( nmax, svtx->readInt((SITE)(ii+1)) );
								}
							}
							break;
						case SV_UINT:
							{
								UTL_IDEUnsignedSiteData *udata = idedata->GetUnsignedData (ii);
								if (udata)
								{
									if ( svtx->readUnsigned ((SITE)(ii+1)) ) 
										udata->SetData( nmax, svtx->readUnsigned((SITE)(ii+1)) );
								}
							}
							break;
						case SV_FLOAT:
							{
								UTL_IDEFloatSiteData *fdata = idedata->GetFloatData (ii);
								if (fdata )
								{
									if ( svtx->readFloat((SITE)(ii+1)) ) 
										fdata->SetData( nmax, svtx->readFloat((SITE)(ii+1)) ); 
								}
							}
							break;
						case SV_BOOL:
							{
								UTL_IDEBoolSiteData *bdata = idedata->GetBoolData (ii);
								if (bdata)
								{
									if ( svtx->readBool ((SITE)(ii+1)) ) 
										bdata->SetData( nmax, svtx->readBool((SITE)(ii+1) ) ); 
								}
							}
							break;
						case SV_ENUM: // add enum write
							{
								UTL_IDEEnumSiteData *penum = idedata->GetEnumData (ii);
								if (penum)
								{
									if ( svtx->readInt((SITE)(ii+1)) ) 
										penum->SetData( nmax, svtx->readInt((SITE)(ii+1)) );
								}
							}
							break;
						default :
							wr_message = wxString::Format( "Warning:  No data will be written to %s type", svTypeName(svtx->getType())  );
							if (internal_debug() > 0 )
								fprintf(stderr, wr_message.c_str() );
							svtype_write_enable = false; // writing to unhanled SV types clears them
							break;
					}
				} // for ii
			} // if sem  

			if (svtype_write_enable)
			{
				// copy the filled UTL_IDEData back into the SV
				clockSplit("SendCommand3");
				idedata->SendCommand(UTL_IDE_WRITE_VAR_ASYNC); 
				if ( internal_debug() > 0)
					fprintf(stderr, " writeSV2() wrsv 7sem=%d\n", SharedMemory::Locked() );       
			}

			usleep(m_sync1_timeout); // wait some since were async now...
			if ( internal_debug() > 0)
				fprintf(stderr, " writeSV2() sleep 8sem=%d\n", SharedMemory::Locked() );       

			stop_suspend (true); // force suspend mode off

			if ( internal_debug() > 0)
				fprintf(stderr, " writeSV2() exitsrvc 9sem=%d\n", SharedMemory::Locked() );       

			// now that we're "done" reading this SV, clear the context handle
			idedata->SetVarPtr (NULL); // put in the SV handle
			setWriteSV (NULL);
			svptr_interlock = false;

			if (!svtype_write_enable) // tell the user that it wont work...
			{                       // until the string write back service works.
				IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); 
				if(frame) frame->UnisonStatusText( wr_message, USTATUS_FOREVER );
			}

		}
	}
	if ( internal_debug() > 0)
		fprintf(stderr, " writeSV2() end 10 sem=%d\n", SharedMemory::Locked() );       
}  

// output an sv, no, really.
// SV_TYPE is defined in /vobs/vars/include/user/UnisonGlobals.h 
// and also typedef double hdr_handle;

void gdbProcI::printSV()  
{
	if ( internal_debug() > 0) 
		fprintf(stderr, "gdbProcI::printSV()entry rmf=%d,sem=%d\n",
				tr_sp->run_mode_flag, SharedMemory::Locked()   ); 

	if (tr_sp->run_mode_flag != EVx_EXEC_BREAKPOINT )
	{
		return;  // no data get out 
	}

	UTL_IDEData* idedata = GetUtlIdedata(); 
	if (idedata) 
	{	 
		if ( internal_debug() > 0) 
			fprintf(stderr, "gdbProcI::printSV() has valid idedata sem=%d\n", SharedMemory::Locked()   );

		UTL::BasicVar * ptr = GetSvPtr();

		if ( !ptr )  // is there a better way to determine this????
		{
			if ( internal_debug() > 0) 
				fprintf(stderr, "gdbProcI::printSV() has valid idedata, but no ptr, returning \n"  );
			return;  // no data get out 
		} 

		idedata->SetVarPtr (ptr); // put in the SV ptr, will set valid to false internally.
		if ( internal_debug() > 0) 
			fprintf(stderr, "gdbProcI::printSV()SendCommand UTL_IDE_READ_VAR_ASYNC sem=%d\n", SharedMemory::Locked() );
 
		clockSplit("SendCommand4");
		idedata->SendCommand(UTL_IDE_READ_VAR_ASYNC);   // make utlrt read it ? yes async

		bool have_sem = SharedMemory::Locked();

		if ( internal_debug() > 0) 
		  fprintf(stderr, "gdbProcI::printSV() issued UTL_IDE_READ_VAR_ASYNC() dvalid=%s,dsites=%d,sem=%d,sus=%d in ide at %s\n",
			  idedata->IsValid()?"T":"F", idedata->GetNumSites(),
			  have_sem, getInSuspend(),  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

		usleep(m_sync2_timeout); // wait some since were async now...

		// Note: if valid is false, and num sites == 0, that means that UTL_IDE_READ_VAR_ASYNC/ReadVar failed, it will not tell you why.
		// THIS IS THE CASE. 
		// 150224 add handler for this condition, otherwise utlrt crashes when viewing SV that returns UTL_VOID 
		if ( ! idedata->IsValid() && idedata->GetNumSites() == 0 )
		  {
		    if ( internal_debug() > 0) 
		      wxLogMessage(wxT("gdbProcI::printSV() SV not valid handler,  idedata valid=%s, sites=%d, sem=%d, sus=%d at %s"), 
				   idedata->IsValid()?"T":"F",  idedata->GetNumSites(), have_sem,  getInSuspend(),  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
		    
		    // now that we're so "done" reading this SV, clear the context handle
		    if (idedata) idedata->SetVarPtr (NULL); // put in the SV handle
		    SetNullSvPtr();  
		    
		    std::shared_ptr<CommandPackage> cmd = get_controller()->rev_threads();
		    get_document()->pushCommand ( cmd );  // issue command 
		    
		    IdeDebugDocument *ddoc = get_document();
		    if (ddoc)
		      {
			ddoc->StartSuspendCount(IDQ_set_spare2); // go back to suspending the system 
			SVView *svv = (SVView*)ddoc->GetDebugView( "SVView" );
			if (svv) svv->LoadSV ( NULL );  // clear viewer too
		      }
		    return;
		  }

		if ( idedata->IsValid() )
		{
			SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
			if ( idedata->GetNumSites() > 0 && tryShmLock )
			{
				// if we hit this and utlrt hasnt got to its service loop, we are done!	  
				IdeDebugDocument *doc = get_document();
				if (doc)
				{
					doc->SetCDSerial ( (int) EV_CURTP->GetCurSerial() );
				}

				int ii = 0, nn = 0, dims = 0;
				UTL::BasicVar * ot_ptr = idedata->GetVarPtr();

				if ( internal_debug() > 0) 
					fprintf(stderr, "gdbProcI::printSV(%p) dh[%d] sem=%d valid=%s numsites=%d at %s\n",
							ot_ptr, doc->NumDataHistory(),
							SharedMemory::Locked(),
							idedata->IsValid()?"T":"F",
							idedata->GetNumSites(),
							wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

				// need a svTransport factory... 
				svTransport *svtx = new svTransport;  // I got your factory right here.
				svtx->setSVName ( GetSvName().c_str() );
				svtx->setVarPtr(ot_ptr); // so we know who it is... 
				svtx->setProperties( idedata->GetType(),
						idedata->GetConfig(),  
						SV_RANGE_AUTO ); // idedata->SV_UNIT_RANGE, ??? only needed for SV_FLOAT
				svtx->setContext ( doc->GetCDFile().c_str(), doc->GetCDLine(), doc->GetCDSerial(), time(NULL) );
				int numd = 0; // first arg is num of dimensions (1 or 2?)
				int md0 = 0;  // 2nd arg is max num for D0
				int md1 = 0;  // 3nd arg is max num for D1

				for (ii = 0; ii <idedata->GetNumSites(); ii++) 
				{
					switch( idedata->GetType())
					{
						case SV_INT:
							{
								const UTL_IDEIntSiteData *idata = idedata->GetIntData(ii);
								if (idata)
								{
									md0 = (int)idata->GetDimensionSize(0);
									md1 = (int)idata->GetDimensionSize(1);  // hardcode hack
									if (md1>1) numd = 2;
									svtx->setDimensions ( numd, md0, md1 ); // tell it how big
									svtx->setInt( (SITE)(ii+1), idata->GetLength(), idata->GetData() );
								}
							}
							break;
						case SV_UINT:
							{
								const UTL_IDEUnsignedSiteData *udata = idedata->GetUnsignedData (ii);
								if (udata)
								{
									md0 = (int)udata->GetDimensionSize(0);
									md1 = (int)udata->GetDimensionSize(1);  // hardcode hack
									if (md1>1) numd = 2; 
									svtx->setDimensions ( numd, md0, md1 ); // tell it how big
									svtx->setUnsigned ( (SITE)(ii+1), udata->GetLength(), udata->GetData() );
								}
							}
							break;
						case SV_FLOAT:
							{
								const UTL_IDEFloatSiteData *fdata = idedata->GetFloatData (ii);
								if (fdata)
								{
									md0 = (int)fdata->GetDimensionSize(0);
									md1 = (int)fdata->GetDimensionSize(1);  // hardcode hack
									if (md1>1) numd = 2;
									svtx->setDimensions ( numd, md0, md1 ); // tell it how big
									svtx->setFloat ( (SITE)(ii+1), fdata->GetLength(), fdata->GetData() );
								}
								else
								{
									if ( internal_debug() > 0) 
										fprintf(stderr, "readSV() float[%d] float data 0x%tX\n" , ii, (uintptr_t)fdata ); 
								}
							}
							break;
						case SV_BOOL:
							{
								const UTL_IDEBoolSiteData *bdata = idedata->GetBoolData (ii);
								if (bdata)
								{
									md0 = (int)bdata->GetDimensionSize(0);
									md1 = (int)bdata->GetDimensionSize(1);  // hardcode hack
									if (md1>1) numd = 2;
									svtx->setDimensions ( numd, md0, md1 ); // tell it how big
									svtx->setBool ( (SITE)(ii+1), bdata->GetLength(), bdata->GetData() );
								}
							}
							break;
						case SV_PIN:
							{
								const UTL_IDEPinSiteData *pdata = idedata->GetPinData (ii);
								if (pdata)
								{
									md0 = (int)pdata->GetDimensionSize(0);
									md1 = (int)pdata->GetDimensionSize(1);  // hardcode hack
									if (md1>1) numd = 2;
									svtx->setDimensions ( numd, md0, md1 ); // tell it how big
									svtx->setInt ( (SITE)(ii+1), pdata->GetLength(), pdata->GetData() );
								}
							}
							break;
						case SV_ENUM:
							{
								const UTL_IDEEnumSiteData *penum = idedata->GetEnumData (ii);
								if (penum)
								{
									md0 = (int)penum->GetDimensionSize(0);
									md1 = (int)penum->GetDimensionSize(1);  // hardcode hack
									if (md1>1) numd = 2;
									svtx->setDimensions ( numd, md0, md1 ); // tell it how big
									svtx->setInt ( (SITE)(ii+1), penum->GetLength(), penum->GetData() );
								}
							}
							break;
						case SV_STRING:
							{
								const UTL_IDEStringSiteData *sdata = idedata->GetStringData(ii);
								if (sdata)
								{
									md0 = (int)sdata->GetDimensionSize(0);
									md1 = (int)sdata->GetDimensionSize(1);  // hardcode hack 2D MAX
									if (md1>1) numd = 2;
									svtx->setDimensions ( numd, md0, md1 ); // tell it how big
									int row=0, col=0, ent=0, nmax=0;
									nmax = ( md0 > 0 ? md0 : 1 ) * ( md1 > 0 ? md1 : 1 );
									const char *sval = NULL;
									while ( ent < nmax )
									{ 
										sval = (const char *) sdata->GetData()[ent]; 
										if(sval)
											svtx->setString ( (SITE)(ii+1), row, col, sval );
										row++;
										if (row>=md1)
										{
											row=0;
											col++;
										}
										ent++;
									}
								}
							}
							break;
						case SV_OBJECT:
						case SV_TYPE_NONE:
						case SV_MAX_TYPE:
						default:
							break;
					}

					// get current data history, get the dhb,
					DataHistoryBlob *blob = doc->GetDataHistory( doc->NumDataHistory()-1 );
					if ( blob )  // assign the svt
						blob->setSvt ( svtx );
				}
			} // num sites > 0, if sites 0, then the feature is unimplemented ???

			if ( internal_debug() > 0) 
				fprintf(stderr, "gdbProcI::printSV() pre issued UTL_IDE_EXIT_SERVICE() in ide at %s sem=%d\n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), SharedMemory::Locked() );

			stop_suspend (true); // force suspend mode off

			if ( internal_debug() > 0) 
				fprintf(stderr, "gdbProcI::printSV() issued UTL_IDE_EXIT_SERVICE() in ide at %s sem=%d\n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), SharedMemory::Locked() );

			// now that we're "done" reading this SV, clear the context handle
			idedata->SetVarPtr (NULL); // put in the SV handle
			SetNullSvPtr ();  

			// fix the threads, this operation can stop the non-exec threads
			std::shared_ptr<CommandPackage> cmd = get_controller()->rev_threads();
			get_document()->pushCommand ( cmd );  // issue command 

			if ( internal_debug() > 0) 
				fprintf(stderr, "gdbProcI::printSV() success, clearing handles at %s sem=%d\n\n",
						wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), SharedMemory::Locked() );
			// =============== auto-examine-svt? (hack)
			IdeDebugDocument *ddoc = get_document();
			if (ddoc)
			{
				DataHistoryBlob *blob = ddoc->GetDataHistory( ddoc->NumDataHistory()-1 );
				if ( blob )  // assign the svt
				{
					SVView *svv = (SVView*)ddoc->GetDebugView( "SVView" );
					if ( svv )
					{
						svv->LoadSV ( blob->GetSvt() );
						if ( internal_debug() > 0) 
							fprintf( stderr, "auto-examine-svt = 0x%tX \n", (uintptr_t)(blob->GetSvt()) );
					}
				}
				;
				ddoc->StartSuspendCount(IDQ_set_spare2); // go back to suspending the system 
			}
			// ============== auto-examine-svt?

		} // data valid
	}

	if ( internal_debug() > 0) 
		fprintf(stderr, "gdbProcI::printSV() end sem=%d\n",
				SharedMemory::Locked() );
}

wxString gdbProcI::FormatUntilLocationString(const wxString &fName, int line){
	return fName + wxString::Format(":%d", line);
}

void gdbProcI::trapUtlrt()
{
	if (EV_CURTP->ghost_pid < 0)
		return;

	DebuggerProcess *proc = m_parent->GetProcess();
	if (proc)
	{
		proc->SendCommand("interpreter-exec mi1 -exec-interrupt\n");  // this is 'hidden' command, send it directly to gdb
		usleep(5000);
	}
}

wxString gdbProcI::resolveFile(const wxString &filename)
{
	wxString filenameResolved = wxEmptyString;
	// Lets try to find breakpoint file
	IdeDebugDocument *doc = get_document();
	ewDocManager *docman = NULL;
	if(doc)
	{
		docman = doc->GetDocumentManager();
	}
	if(docman)
	{
		wxFileName fnStack(filename);// Resoved and absolute file path
		std::set<wxString> files;

		// 1. Look in opened documents
		int numDocs = docman->GetCount();
		for(int ii = numDocs -1; ii >= 0; ii--)
		{
			wxList::compatibility_iterator docNode = docman->GetDocumentNode(ii);
			if(docNode)
			{
				ewDocument *currentDoc = (ewDocument *)docNode->GetData();
				if (currentDoc &&
						currentDoc->GetDocumentTemplate()->GettemplateType() == ewDOCVIEW_FILE)
				{
					wxString filenameFull = wxEmptyString;
					wxString filenameDoc = currentDoc->GetFilename();
					wxFileName fn(filenameDoc);

					if(fn.GetFullName().CmpNoCase(fnStack.GetFullName()) == 0)
					{
						//Filename matches
						char* cfTemp = realpath(filenameDoc.c_str(), NULL);

						if(cfTemp != NULL)
						{
							filenameFull = cfTemp;
						}

						if(!filenameFull.IsEmpty())
						{
							wxFileName fnFile(filenameFull);
							if(fnFile.GetFullPath().CmpNoCase(fnStack.GetFullPath()) == 0)
							{
								filenameResolved = filenameDoc;
								//break;
							}
							// Create array of similar files
							files.insert(filenameDoc);
						}
					}
				}
			}
		}


		// 2. Look in AppLib
		if(filenameResolved.IsEmpty())
		{
			wxArrayString fn;
			globalAppLibCache.GetAllFileNames(fn);

			int size = fn.GetCount();
			for(int i = 0; i<size; i++)
			{
				wxString filenameFull = wxEmptyString;
				wxString filenameDoc = fn[i];
				wxFileName fn(filenameDoc);

				if(fn.GetFullName().CmpNoCase(fnStack.GetFullName()) == 0)
				{
					//Filename matches
					char* cfTemp = realpath(filenameDoc.c_str(), NULL);

					if(cfTemp != NULL)
					{
						filenameFull = cfTemp;
					}

					if(!filenameFull.IsEmpty())
					{
						wxFileName fnFile(filenameFull);
						if(fnFile.GetFullPath().CmpNoCase(fnStack.GetFullPath()) == 0)
						{
							filenameResolved = filenameDoc;
							//break;
						}
						// Create array of similar files
						files.insert(filenameDoc);
					}
				}
			}
		}

		// 3. Look in similar objects
		if(filenameResolved.IsEmpty())
		{
			int maxPaths = -1;
			int maxIndex = -1;
			wxStringTokenizer stackTkz(fnStack.GetPath(), "/");
			std::vector<wxString> stackPaths;
			while ( stackTkz.HasMoreTokens() )
			{
				stackPaths.push_back(stackTkz.GetNextToken());
			}
			int stackPathsSize = stackPaths.size();

			for(int idx =0; idx < files.size(); idx++)
			{
				// List of similar files, compare paths and find most suitable one!
				std::set<wxString>::iterator it = files.begin();
				std::advance(it, idx);
				wxFileName fn(*it);
				wxStringTokenizer localTkz(fn.GetPath(), "/");

				std::vector<wxString> localPaths;
				while ( localTkz.HasMoreTokens() )
				{
					localPaths.push_back(localTkz.GetNextToken());
				}
				int localPathsSize = localPaths.size();

				// Get min size of both path arrays
				int sz = stackPathsSize > localPathsSize ? localPathsSize : stackPathsSize;
				int totalPathsMatched = 0;

				for(int i = 1; i <= sz; i++)
				{
					wxString topStack = stackPaths[stackPathsSize - i];
					wxString topLocal = localPaths[localPathsSize - i];

					if(topStack.CmpNoCase(topLocal) == 0)
					{
						totalPathsMatched++;
					}
					else
					{
						break;
					}
				}

				if(totalPathsMatched > maxPaths)
				{
					maxPaths = totalPathsMatched;
					maxIndex = idx;
				}
			}

			if(maxIndex >= 0)
			{
				std::set<wxString>::iterator it = files.begin();
				std::advance(it, maxIndex);
				filenameResolved = *it;
			}
		}

		// 4. This file is not listed in any applib and TT doesn't know about it!
		if(filenameResolved.IsEmpty())
		{
			filenameResolved = wxString(filename);
		}
	}
	return filenameResolved;
}
