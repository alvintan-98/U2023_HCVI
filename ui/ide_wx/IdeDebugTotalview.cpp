//
// Copyright (C) LTXC 2007,2009  ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeDebugTotalview.cpp
// Created: May 20, 2009
// Description:
//  debugger totalview integration  
// FYI after threads are killed, restarted, you 
// need to dhalt; dgo; otherwise the new threads get FP=0x00000000 and dont run well. 125695

// #define DEBUG_LEVEL1 1 
// #define DEBUG_ECHO_CMDS 1
// #define DEBUG_CLOSE 1

#define FLUX_MAX_COUNT 99  // this is a guess...

#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"
#endif
#ifndef DACLIENTMESSAGES_H
#endif
#include "DAHandle.h"

//1-14 for GetProgramControlPtr access
#ifndef PROGRAMCONTROL_HXX
#endif
#ifndef TESTPROG_HXX
#endif
#ifndef MULTILINETEXTDIALOG_H
#include "MultilineTextDialog.h"
#endif

#include "crash_handler/CrashHandler.h"
#include "uipc/TestToolInterface.h"
#include "uipc/Deserialize.h"

const char* runModeFlagName (evx_exec_modes foo ); // helper ...
const char* svTypeName ( SV_TYPE foo ); // helper ...
const char* resetModeName( evS_reset_modes rmn ); // 137088

////////////////////////////////////////////////////////////////////////////
//
//
// tvController derived from debuggerController 
// sends commands specifically to the TotalView CLI
//
//
////////////////////////////////////////////////////////////////////////////
tvController::tvController( debuggerProcessInterface *proci )
  : debuggerController(proci),
    m_current_focus()
{ 
}

tvController::~tvController() 
{
  m_proci = NULL;
  
#if 0
  // fprintf ( stderr, "tvController::~tvController() called \n" );
  wxLogMessage(wxT("%s tvController::~tvController() done "), 
	       wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
#endif
}
 

void tvController::send_interrupt()  //12-22
{
  debuggerProcessInterface *proc = get_proci();
  if (proc)
    {
      int k1=-1, k2=-2, dpid = proc->get_debugger_pid();
 
      k1 = kill ( dpid, 0 ); // 0=exists, -1=pid bad, errno tells why tvcli is still alive
      if ( k1 == 0 ) // 0=exists, -1=pid bad, errno tells why tvcli is still alive
	{
#if 0
	  wxLogMessage(wxT("tvController::send_interrupt() send SIGINT to process %d at %s"), dpid,
		       wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); //2-5 when?!
#endif
	  k2 = kill( dpid, SIGINT );
	  if ( k2 != 0 ) 
	    {
	      wxLogMessage(wxT("tvController::send_interrupt() SIGINT to process %d failed."), dpid );
	      // fail SIGINT  
	    }
	}
    }
}


// do a command by defined wxwidgets id
std::shared_ptr<CommandPackage>  tvController::menu_cmd( wxWindowID idx )  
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
    case DEBUG_STEPOVER_ID :
    case DEBUG_NEXT_ID:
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
      return getThreadStatus(); 
    case DEBUG_BRKPT_VIEW_ID:
     return getBreakpoints();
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
std::shared_ptr<CommandPackage> tvController::menu_cmd_int(wxWindowID idx, int num ) 
{
  switch ( idx )
    {
    case DEBUG_STEPOVER_ID :
      return step();
    case DEBUG_STEPINTO_ID :
      return next();
    default :
      return nullptr; //  command not implemnented
    }
  return nullptr; // didnt find a command
}

// with and additional int arg
std::shared_ptr<CommandPackage> tvController::menu_cmd_string(wxWindowID idx, const wxString &str ) 
{
  switch ( idx )
    {
    case DEBUG_PRINT_ID:
      return printVariable(str);  // print "something"
    case DEBUG_EXAMINE_ID:
      return nullptr;  // print "something"
    }
  return nullptr; // base class fails
}

std::shared_ptr<CommandPackage> tvController::user_command ( const wxString &str ) // user entered command  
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

// debugger execution control  12-21 command packaging
std::shared_ptr<CommandPackage>  tvController::attach(int target_pid) // halt the debugger
{
    std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
    if (cmd)
    {
        cmd->setCommand ( "dattach" );
        cmd->setArgs ( wxString::Format("utlrt %d", target_pid) );
        cmd->setReason ( IDQ_attach_utlrt );
        return cmd;
    }
    return nullptr;
}
std::shared_ptr<CommandPackage>  tvController::stop() // halt the debugger 
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dhalt" );
      cmd->setReason ( IDQ_set_stop );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage>  tvController::run()  // rerun the executable 
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::dgo" );  //1-28 moved in ltx_dgo
      cmd->setReason ( IDQ_set_cont );
      return cmd;
    }
  return nullptr; 
}
std::shared_ptr<CommandPackage>  tvController::cont() // resume program execution
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dcont" );
      cmd->setReason ( IDQ_set_cont );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::step() // execute to the next line of source (number of steps)
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::dstep" ); 
      cmd->setReason ( IDQ_set_step );
      cmd->setSync (true); // sync'd command...
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::next() // continue to next source line in the current stack frame
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::dnext" );  
      cmd->setReason ( IDQ_set_next );
      cmd->setSync (true); // sync'd command...
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::finish() // continue execution until just after the func in the sel stack frame
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      //1-20 now that we restart the non exec threads, doing a dout
      //make a flurry of thread stop signals and does not step out
      //we'll re-stop the threads, and then do the dout. 
      cmd->setCommand ( "dout" );
      cmd->setReason ( IDQ_set_finish );
      cmd->setSync (true); // sync'd command...
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::until(const wxString &until) //continue execution until a src line is reached past the current line
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::duntil" );
      cmd->setArgs( until );
      cmd->setReason (IDQ_set_until  );
      cmd->setSync (true); // sync'd command...
      return cmd;
    }
  return nullptr;
}
std::shared_ptr<CommandPackage> tvController::stepi() // execute one machine instruction
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dstepi" );
      cmd->setReason ( IDQ_set_stepi );
      cmd->setSync (true); // sync'd command...
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::nexti() // execute one machine instruction, if it is a func, proceed until func returns
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dnexti" );
      cmd->setReason ( IDQ_set_nexti );
      cmd->setSync (true); // sync'd command...
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::set_pc(const wxString &exec_thread, const wxString &untilLocation) // 126217 UTL TestTool move the execution pointer
{
  //12-21 command packaging

  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::set_pc" );
      cmd->setArgs ( exec_thread + " " +  untilLocation ); // 126006
      cmd->setReason ( IDQ_set_pc );
      cmd->setSync (true); // sync'd command...
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::stackup()   // move up in the stack
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dup" );
      cmd->setReason (IDQ_set_stack_up  );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::stackdown()   // move down in a stack
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "ddown" );
      cmd->setReason ( IDQ_set_stack_down );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::rev_threads() //1-18 rev up (restart) the non focused threads 
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::thread_restart" );  // 1-28 do we really need this??? yes
      cmd->setReason ( IDQ_rev_threads );         // otherwise you cant press reset on optool
      return cmd;                                 // and have it work.
    }
  return nullptr;   
}

// request information from debugger to databases
std::shared_ptr<CommandPackage> tvController::getThreadStatus() // returns debugger operational status 
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dstatus" );
      cmd->setReason (IDQ_get_status  );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::getThreads() // returns thread composition to db
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dstatus" );
      cmd->setReason ( IDQ_get_threads );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::getLocals() // returns local variables to db
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dwhere 1 -locals -noargs" );
      cmd->setReason ( IDQ_set_locals );
      return cmd;
    }
  return nullptr; 
}

//@HELP what do we REALLY do here...
std::shared_ptr<CommandPackage> tvController::unBreakpoint(int offon) // return from unison breakpoint experiment
{
  if (offon) 
    return start_service_loop();  //1-7 new service
  else
    {
      return stop_service_loop(); //1-8
     }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::getStack() // returns call stack(s) to db
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dwhere" );
      cmd->setReason ( IDQ_set_where );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::dumpStacks()
{
    std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
    if ( cmd )
    {
        cmd->setCommand ( "dfocus p1 dwhere");
        cmd->setReason ( IDQ_debug_stacks );
        return cmd;
    }
    return nullptr;
}

std::shared_ptr<CommandPackage> tvController::getBreakpoints() // returns breakpoints to db
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::bpactions" );
      cmd->setReason ( IDQ_get_breakpoints );
      return cmd;
    }
  return nullptr;
}
 
// debugger services
std::shared_ptr<CommandPackage> tvController::printVariable(const wxString &str)  // print "something"
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dprint -timeout 1 " );
      cmd->setArgs ( str );
      cmd->setReason ( IDQ_set_print );
      return cmd;
    }
  return nullptr; 
}

// debugger services
std::shared_ptr<CommandPackage> tvController::printDASVGet(int handle, const wxString &str)
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::" + str );
      //cmd->setArgs ( str );
      cmd->setReason ( IDQ_set_dasvget );
      cmd->setUserHook (handle);
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::setVariable(const wxString &var, const wxString &val )  //set "something" to "something"
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dassign " );
      cmd->setArgs (  var + " " + val );
      cmd->setReason ( IDQ_set_assign );
      return cmd;
    }
  return nullptr;
}

// set data from databases to debugger
std::shared_ptr<CommandPackage> tvController::setStackLevels ( const wxString &levels ) 
{  
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dset MAX_LEVELS " );
      cmd->setArgs ( levels );
      cmd->setReason ( IDQ_set_stack_levels );
      return cmd;
    }
  return nullptr;
}

// sets breakpoints 
std::shared_ptr<CommandPackage> tvController::setBreakpoint(int line, const wxString &file, const wxString &func, const wxString &cond )  
{
  if ( get_proci()->GetAttachState() < DATTACH_STATE6 ) // look at interface initialization state
    return nullptr;   // dont allow this during debugger initialization, it screws up the command sequencing.
                   // And the breakpoints specified at this time will be sync'd anyway at attachstate 6.

  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      wxString arg;

      if ( file.IsEmpty() )
	arg = wxString::Format ( "%s ", func.c_str() ); // no filename, do function
      else
	arg = wxString::Format ( "%s#%d ", file.c_str(), line ); // do file#line      


      if (!cond.IsEmpty()) // add condition, if supplied
	{
	  arg.Append (" -e { " );
	  arg.Append ( cond.c_str() );
	  arg.Append (  " }" );
	}
      else // if you add the -t, then the breakpoint will not become eval point, 
    	   // it is just an odd breakpoint that does not automagically process  
           // the eval terms. 4-8-2010
	arg.Append ( " -t" );  // added -t 1-16-09 VG, to do it on our thread.      

       
      cmd->setCommand ( "LTXC::bpbreak " );
      cmd->setArgs ( arg );
      cmd->setReason ( IDQ_add_breakpoint );
      return cmd;
    }

  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::setBreakFunction(const wxString &func, const wxString &file, const wxString &cond ) // sets brk by func, file 
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      wxString str;
      if (cond.IsEmpty()) 
	str = wxString::Format ( "%s#%s -t", file.c_str(), func.c_str() );  
      else 
	str = wxString::Format ( "%s#%s -e \"%s\" -t", file.c_str(), func.c_str(), cond.c_str() );
      
      cmd->setCommand ( "LTXC::bpbreak " );
      cmd->setArgs ( str );
      cmd->setReason ( IDQ_add_breakpoint );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::setBreakEnable ( int handle, int state )  // enable, disable breakpoints
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      wxString str;
      if ( handle > -1 ) str = wxString::Format ( "%d", handle ); // single handle
#if 0
      else str = "-a"; // do all actionpoints
#else
      else
	{
	  debuggerBreakpoints *brkii = get_parent()->GetBrkii();
	  if (brkii)
	    {
	      str = brkii->GetBreakHandles(); //3-5 128376
	      if ( str.IsEmpty())
		{
		  str = "-a"; // fallback
		}
	    }
	}
#endif

      if (state) // enable
	{
 	  cmd->setCommand ( "LTXC::bpenable " );
	  cmd->setArgs ( str );
	  cmd->setReason ( IDQ_enable_breakpoint );
	} 
      else // disable
	{
	  cmd->setCommand ( "LTXC::bpdisable " ); // disable all actionpoints
	  cmd->setArgs ( str );
	  cmd->setReason (IDQ_disable_breakpoint );
 	}
      return cmd;
    }
  return nullptr;
}

// a meta command to enable/disable breakpoints because if you 
// send the denable commands in sequentially, it skips every other one
std::shared_ptr<CommandPackage> tvController::setBreakCommand ( const wxString &str ) 
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( str );
      cmd->setReason ( IDQ_cmd_breakpoints );
      return cmd;
    }
  return nullptr;
}  

std::shared_ptr<CommandPackage> tvController::deleteBreakpoint ( int handle ) // delete breakpoint by "handle"
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      wxString str = "-a"; // fallback
      if (handle > -1 ) str = wxString::Format ( "%d", handle );  // single 
      else
	{
	  // does  this need to be pipelined?
	  debuggerBreakpoints *brkii = get_parent()->GetBrkii();
	  if (brkii)
	    {
	      str = brkii->GetBreakHandles(); //3-5 128376
	      if (str.IsEmpty())
		{
		  cmd.reset();  // 130195 if there are no breakpoints, do nothing as a fallbac
		  return nullptr;  // str = "-a"; // fallback
		}
	    }
	}
      cmd->setCommand ("LTXC::bpdelete " );
      cmd->setArgs ( str );
      cmd->setReason ( IDQ_delete_breakpoint );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::execThreadState() // exec thread state 125695
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {  
      // wxString str = wxString::Format ( "TV::thread get %s state", get_parent()->GetActiveThread().c_str() ); 
      cmd->setCommand ("TV::thread get " );
      cmd->setReason ( IDQ_exec_thread_state );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage>  tvController::execThreadMessage() // exec thread message 125695
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      wxString str = wxString::Format ( "TV::thread get %s stop_reason_message", get_parent()->GetActiveThread().c_str() ); 
      cmd->setCommand ( str );
      cmd->setReason ( IDQ_exec_thread_message );
      return cmd;
    }
   return nullptr;
}

std::shared_ptr<CommandPackage> tvController::loadBreakpointFile ( const wxString &pathname ) //125933 
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      wxString cache_file = pathname; // we passed in a file
      if ( cache_file.IsEmpty() ) // else default location
	cache_file = "/tmp/testtool_breakpoints.txt";
      wxString str = wxString::Format ( "-load %s", cache_file.c_str() ); 
      cmd->setCommand ( "LTXC::bpactions " );
      cmd->setArgs ( str );
      cmd->setReason ( IDQ_load_breakpoints );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::saveBreakpointFile ( const wxString &pathname ) //125933 
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      wxString cache_file = pathname; // we passed in a file
      if ( cache_file.IsEmpty() ) // else default location
	cache_file = "/tmp/testtool_breakpoints.txt";
      wxString str = wxString::Format ( "-save %s", cache_file.c_str() );  
      cmd->setCommand ( "LTXC::bpactions " );
      cmd->setArgs ( str );
      cmd->setReason ( IDQ_save_breakpoints );
      return cmd;
    }
  return nullptr;
} 

std::shared_ptr<CommandPackage>  tvController::syncBreakpoints ()  //125933 
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::bpactions" );
      cmd->setReason ( IDQ_sync_breakpoints );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage>  tvController::user_reset() // 126655 the user pressed reset on optool
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      //1-15 ltxc_dgo
      wxString str = wxString::Format ("{ ddisable -a ; LTXC::dgo }" ); //1-28 fixed ltxc_dgo
      cmd->setCommand ( str );
      cmd->setReason ( IDQ_user_reset );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::press_reset() //1-14 solicit reset in tool
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      //1-15 ltxc_dgo
      wxString str = wxString::Format ("{ ddisable -a ; LTXC::dgo }" ); //1-28 fixed ltxc_dgo
      cmd->setCommand ( str );  
      cmd->setReason ( IDQ_set_reset );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage>  tvController::set_paths(const wxString &pstr ) // 126931 fix paths in debugger  
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dset EXECUTABLE_PATH " );

      // 130195 IDE won't step next line after code modification
      wxString moreargs = pstr;
      moreargs.Append ( " ; dset SOURCE_SEARCH_PATH " );
      moreargs.Append ( pstr );
      cmd->setArgs ( moreargs );
      cmd->setReason ( IDQ_set_paths );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage>  tvController::warn_step_throw() // 126655 configure debugger capabilities
{                                   // 126655 piggy-back the ltxc-procs so we dont screw up the fragile init sequencing
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dset TV::warn_step_throw false " );
      cmd->setReason ( IDQ_warn_step_throw );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage>  tvController::custom_procs()  // install custom debugger commands 126655
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      wxString procfile = "ltxc-procs.tcl"; // temp location, we'll need a spot in the build or other solution
      if ( !wxFileExists(procfile ))
	wxLogMessage(wxT("tvController::custom_procs() file %s doesnt exist."), procfile.c_str() );
      
      cmd->setCommand ( "source " );
      cmd->setArgs ( procfile );
      cmd->setReason ( IDQ_custom_procs );
      return cmd;
    }
  return nullptr; 
}

// need to dhalt; dgo; otherwise the new threads get FP=0x00000000 and dont run well. 125695
std::shared_ptr<CommandPackage>  tvController::custom_focus ( pthread_t tid )  // custom thread id focus behavior 126655 
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      wxString str = wxString::Format ( "%lu", tid ); 
      cmd->setCommand ( "LTXC::ufocus" );
      cmd->setArgs ( str );
      cmd->setReason ( IDQ_custom_focus );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage>  tvController::custom_reset()  // custom reset behavior 126655
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "ureset" );
      cmd->setReason ( IDQ_custom_reset );
      return cmd;
    }
  return nullptr;
}

// attempt to make tvcli re-establish its thread PCs after a thread restart
std::shared_ptr<CommandPackage>  tvController::custom_sync()  // custom gui resync behavior 126655
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "{ dhalt; dwait; dstatus; dgo; dstatus }" );
      cmd->setReason ( IDQ_custom_sync );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::set_focus(const wxString &str )   //12-21
{
  //12-21 command packaging
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dfocus " );
      cmd->setArgs ( str );
      cmd->setReason ( IDQ_set_focus );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::execOutline(const wxString &libPath, const wxString &callbackName)
{
	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		cmd->setCommand ( "LTXC::execute_outline");
		cmd->setArgs(libPath + " " + callbackName);
		cmd->setReason ( IDQ_set_execout );
		cmd->setSync(false); // we dont need a reply to issue more commands
		return cmd;
	}
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::getLocalsOutline(IdeOutlineService *outlineService, const wxString &lib, const wxString &callback, bool unisonBreak)
{
	if(!m_proci->CanSetOutlineService())
	{
		return nullptr;
	}

	std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
	if (cmd)
	{
		m_proci->SetOutlineService(outlineService);
		m_proci->SetImmediateLib(lib, callback);
		cmd->setCommand ( unisonBreak ? "LTXC::print_locals_outline_unison_br" : "LTXC::print_locals_outline");
		cmd->setReason ( unisonBreak ? IDQ_set_locals_outline_ubr : IDQ_set_locals_outline );
		return cmd;
	}
	return nullptr;
}

//1-7 sv service to start service loop
std::shared_ptr<CommandPackage> tvController::start_service_loop() 
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      //cmd->setCommand ( "dprint UTL_IDE_Service() " );  
      //4-12 add in new command that wont suspend if utlrt is running!
      cmd->setCommand ( "LTXC::service_loop ");
      cmd->setReason ( IDQ_set_suspend );
      cmd->setSync(false); // we dont need a reply to issue more commands
      return cmd;
    }
  return nullptr; 
}

//1-8 pseudo command to stop suspend state in the command stream 
std::shared_ptr<CommandPackage> tvController::stop_service_loop() 
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dstatus " );
      cmd->setReason ( IDQ_end_suspend );
      return cmd;
    }
  return nullptr; 
}

std::shared_ptr<CommandPackage> tvController::restore_brkenable() //1-19 restore enable setting for brkpts after reset 
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "denable " ); // needs args provided...
      cmd->setReason ( IDQ_restore_breakpoints );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::statestack()  // 1-20 get the thread state and stack in one command
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::statestack " );  
      cmd->setReason ( IDQ_statestack );
      return cmd;
    }
  return nullptr;  
}

std::shared_ptr<CommandPackage> tvController::stepoff_enable() //3-5 stepoff to nowhere breakpoint enable
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::runpoint_enable " );  
      cmd->setReason (IDQ_stepoff_disable );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::stepoff_disable() //3-5 stepoff to nowhere breakpoint disable
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "LTXC::runpoint_disable " );  
      cmd->setReason (IDQ_stepoff_disable );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::stepoff_init(const wxString &funcname )  //3-5 intall magic breakpoint 
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  // 4-7-2010 
  if (cmd)
    {
      cmd->setCommand ( "LTXC::runpoint " );
      cmd->setArgs ( funcname );
      cmd->setReason ( IDQ_stepoff_install );
      debuggerBreakpoints *brkii = get_parent()->GetBrkii();
      if (brkii)
	{
	   brkii->AddMagicFunction ( funcname ); 
	}
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::lib_workaround()  //9-15-10 VG experiment for totalview workaround
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      // cmd->setCommand ( "cd ." );
      //   cmd->setCommand ( "exec rm -rf [glob ~/.totalview/lib_cache] ; cd . ; dcache -flush " );
      // valid in totalview.8S.8.0-2A
      cmd->setCommand ( "TV::Private::flush_cache all" );
      cmd->setReason ( IDQ_lib_workaround );
      return cmd;
    }
  return NULL;
}

std::shared_ptr<CommandPackage> tvController::sean_dettach() //10-22 Sean detach scenerio
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "ddetach " );
      cmd->setReason ( IDQ_detach_target );
      return cmd;
    }
  return nullptr;
}

std::shared_ptr<CommandPackage> tvController::sean_reattach( const wxString &target ) //10-22 Sean detach scenerio
{
  std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
  if (cmd)
    {
      cmd->setCommand ( "dattach " );
      cmd->setArgs ( target );
      cmd->setReason ( IDQ_start_target );
      return cmd;
    }
  return nullptr;
}


////////////////////////////////////////////////////////////////////////////////
//
//
// totalview specific process interface derived from debuggerProcessInterface
//
//
////////////////////////////////////////////////////////////////////////////////
//   int m_debugger_pid;       // debugger pid
//   wxString m_debugger_name; // debugger name
//   int m_target_pid;         // target pid
//   wxString m_target_name;   // target name
//   wxString m_target_args;   // target program arguments
//   int m_debugger_status;    // status for the interface to the debugger
//   wxArrayString m_from_lines; // lines of text from gdb
//   IdeDebugDocument *m_parent; // parent document

const char* tvProcI::m_arrBoolVarNames[BOOL_VAR_COUNT] = 
{
    "UTL::BoolS1D", 
    "UTL::BoolM1D", 
    "UTL::BoolS2D", 
    "UTL::BoolM2D", 
    "UTL::BoolS3D", 
    "UTL::BoolM3D",
    "UTL::BoolS", 
    "UTL::BoolM" 
};

tvProcI::tvProcI(IdeDebugDocument *doc, const wxString& debugger) 
  : debuggerProcessInterface(doc),
    m_current_uresponse(NULL),
    m_current_sresponse(NULL),
    tnum(0),
    fnum(-1)
{
  m_strBoolType.Empty();
  SetSvPtr (NULL, "");
  m_utl_idedata = new(BASE_SHMINFO) UTL_IDEData; // create sv interface object
  // this should be from config /App/Program/Debugger
  
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame)  // get debugger program from program (frame)config...
    {
      IdeSettings *settings = frame->GetSettings();
      if (settings)
	{

	  struct stat xbuf;
	  if  ( !((stat ( debugger.c_str(), &xbuf) == 0) && (S_ISREG(xbuf.st_mode))) ) 
	  {
		  // check first fallback location
		  wxString devTotalview = "/opt/totalview/bin/totalviewcli"; 
		  wxString debuggerTmp = wxEmptyString;
		  if ( (stat (devTotalview.c_str(), &xbuf) == 0) && (S_ISREG(xbuf.st_mode)) ) 
		  {
			  wxLogMessage( "Autoconfigure environment to use " +  devTotalview );
			  debuggerTmp = devTotalview; // we are using the dev fallack debugger
		  } else {
			  // try one more time
			  // 12/1/10 add fallback location for developers, do not update config
			  devTotalview = "/user/tools/LINUX/bin/totalviewcli"; 
			  if ( (stat (devTotalview.c_str(), &xbuf) == 0) && (S_ISREG(xbuf.st_mode)) ) 
			  {
				  wxLogMessage( "Autoconfigure environment to use " +  devTotalview );
				  debuggerTmp = devTotalview;
			  }
		  }

		  if(debuggerTmp.IsEmpty())
		  {
			  wxLogMessage( "Autoconfigure failed for Totalview" );
		  }
		  set_debugger_name ( debuggerTmp );
	  }
	  else
	  {
		  set_debugger_name ( debugger );
	  }

	  m_internal_debug = settings->GetLong("/Internal/DocMgr/ProciDebug");
	  m_exit_timeout = settings->GetLong("/Internal/DocMgr/ExitTimeout");
	  m_sync1_timeout = settings->GetLong("/Internal/DocMgr/Sync1Timeout");
	  m_sync2_timeout = settings->GetLong("/Internal/DocMgr/Sync2Timeout");
	  m_debuggerlog = settings->GetBool ( "/App/DebuggerLog" ); //1-25 tvcli logging 
 
	  if ( m_internal_debug > 0 || m_debuggerlog ) // do this under some circumstances.
	    {
	      // please note that opening a file like this and leaving it
	      // open is a little unsafe, if it crashes and such, info may
	      // be lost. 12-9-09 VG

	      m_echo_debug = 1;  // tell us that we are capturing
	      wxString fname = wxString::Format ( "/opt/ltx/testers/%s/log/TestTool-debugger.log",
						  EV_NS(tr_sp->tester_name) );
	      m_debug_chatter = fopen( fname.c_str(), "w" );  //1-15 only keep one session  , "a" );   
	      if ( m_debug_chatter )   // opened shared log file
		{
		  fprintf ( m_debug_chatter, "\n\n====== Starting %s session at %s ======\n\n", 
			    m_debugger_name.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );  
		  wxLogMessage(wxT("opened ") + fname );
		}
	      else // failed - dont know why, start local log file, one per session
		{
		  wxLogMessage(wxT("could not open ") + fname + wxT(", try local log file...")  );
		  fname = wxString::Format ( "ltxc-debug-%lu.txt", wxDateTime::GetTimeNow() );
		  m_debug_chatter = fopen( fname.c_str(), "w" );   
		  if ( m_debug_chatter )   // opened shared log file
		    {
		      fprintf ( m_debug_chatter, "\n\n====== Starting %s session at %s ======\n\n", 
				m_debugger_name.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );  
		      wxLogMessage(wxT("opened ") + fname );
		    }
		  else
		    {
		      wxLogMessage(wxT("can not open ") + fname + wxT(" logging disabled.")  );
		    }
		}
	    }
	}
    }
	debuggerType = TYPE_TV;
}

tvProcI::~tvProcI()
{
  //1-25 experimentation 
  //  wxString wtf = "tvProcI::~tvProcI()\n";
  //  StatusReport(wtf);
  //  wxLogMessage( wtf );

  if (m_debug_chatter)
    {
      fclose (m_debug_chatter);
      m_debug_chatter = NULL;
      wxLogMessage(wxT("Closed debugger log file.")  );
    }
  
  if (m_utl_idedata)  delete m_utl_idedata;
  m_utl_idedata = NULL;
  
  m_parent = NULL;

  m_current_uresponse.reset();
  m_current_sresponse.reset();

#if 0
  wxLogMessage(wxT("%s tvProcI::~tvProcI() done "), 
	       wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
#endif
}



std::shared_ptr<ResponsePackage> tvProcI::GetUserResponse()
{
  return m_current_uresponse;
}

std::shared_ptr<ResponsePackage> tvProcI::AllocUserResponse()
{
  m_current_uresponse = std::make_shared<ResponsePackage>();
  m_current_uresponse->setTimestamp ( wxDateTime::UNow() );

  //12-22 look at issued command in parent.
  // because of the 1:1 cmd-resp mapping now, this
  // is a vlaid thing to do.
  std::shared_ptr<CommandPackage> cmdp = m_parent->GetSentCommand();
  if ( cmdp )
    {
      m_current_uresponse->setReason ( cmdp->getReason() );
    }
  else // use default value
    m_current_uresponse->setReason ( IDQ_set_user );

  return m_current_uresponse;
} 

void tvProcI::ClearUserResponse() 
{
  m_current_uresponse.reset();
}

std::shared_ptr<ResponsePackage> tvProcI::GetServiceResponse()
{
  return m_current_sresponse;
}

std::shared_ptr<ResponsePackage> tvProcI::AllocServiceResponse()
{
  m_current_sresponse = std::make_shared<ResponsePackage>();
  m_current_sresponse->setTimestamp ( wxDateTime::UNow() );
  m_current_sresponse->setReason ( IDQ_set_service );
  return m_current_sresponse;
} 

void tvProcI::ClearServiceResponse() 
{
  m_current_sresponse.reset();
}

signed int tvProcI::internal_debug() // are we adding assistive debugging?
{
  return m_internal_debug;
}

/** sets the debugger interface status for internal
    and derived class usage
    @param  IdeDebuggerState to set the state to.
    @return returns 0 if the value was set, 1 if the call failed.
*/
int tvProcI::set_debugger_status( IdeDebuggerState stx ) 
{
  m_debugger_status = stx;
  return DFUNC_SUCCESS;
} 

/** detach debugger from target program and leave debugger running, 
    no questions asked. This call must make every effort to succeed.
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int tvProcI::detach_program_nq() 
{
  // fprintf ( stderr, "tvProcI::detach_program_nq() ... unimplemented.\n" );
  return detach_program(); 
} 

/** Kill debugger and clean up. This call must make every 
    effort to succeed.
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int tvProcI::kill_debugger_nq()  
{
#ifdef DEBUG_CLOSE 
  fprintf ( stderr, "tvProcI::kill_debugger_nq()\n" );
#endif
  return kill_debugger();  
} 

/** Do check on pid to see if the debugger is running
    @return returns true if the debugger is up, false if not.
*/
int tvProcI::is_debugger_running()
{
  int wstatus=0;

  if ( get_debugger_pid() <= 0 ) return false; // simp check, were outta here
  
  if ( get_debugger_pid() > 0 ) // base process check
    {
      if ( kill ( get_debugger_pid(), 0 ) != 0 ) // 0=exists, -1=pid bad, errno tells why 
	{
	  // EINVAL = An invalid signal was specified.
	  // EPERM = The process does not have permission to send the signal to any of the target processes. 
	  // ESRCH = The pid or process group does not exist. 
	  set_debugger_pid(0);  // stuff out pid, its bad
	  return false;
	}
    }

  // If waitpid returns the number of our child means it communicated
  // to as a termination status.
  if ( waitpid( get_debugger_pid(), &wstatus, WNOHANG) == get_debugger_pid() )
    {
//       fprintf ( stderr, "tvProcI::is_debugger_running() m_debugger_pid = %d status = %d, waitpid failed\n",
// 		m_debugger_pid, wstatus );
      set_debugger_pid(0); // stuff out pid, its bad
      return false;
    }

  return true; // the process is still running
}

/** Spawn debugger, connect up io
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int tvProcI::spawn_debugger()  
{
  if (internal_debug() > 0 )
    fprintf ( stderr, "tvProcI::spawn_debugger() som\n" );
  
  set_debugger_status (EVM_DebuggerOff); 

  if ( access( m_debugger_name.c_str(), X_OK)) // check for valid binary
    {
      set_debugger_status (EVM_DebuggerOff); 
      wxLogError( _T("ERROR debugger '%s' not found."), m_debugger_name.c_str() );
      fprintf ( stderr, "ERROR debugger '%s' not found.\n", m_debugger_name.c_str()  );
      //12-16 need to close the debug doc here ...
      return DFUNC_FAIL; // we failed on step 1 :(
    }
  
  // need the frame to hold the debugger process, and route the I/O
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); 
  
  wxString cmd = m_debugger_name; // step up args
 
  // wxString procfile = "ltxc-procs.tcl"; // temp location, we'll need a spot in the build or other solution
  wxString rwProcPath = tr_find_file ( getenv("LTXPATH"), "ltxc-tv-procs.tcl" ); //1-12
  wxString ltxcProcPath = tr_find_file ( getenv("LTXPATH"), "ltxc-procs.tcl" ); //1-12
  if ( !wxFileExists(rwProcPath))
    {
      set_debugger_status (EVM_DebuggerOff); //12-22 
      wxLogError( wxT("Debugger file %s can not be found, can not use source debugger"), rwProcPath.c_str() );
      fprintf ( stderr, "Debugger file %s can not be found, can not use source debugger\n", rwProcPath.c_str() );
      //12-16 need to close the debug doc here ...
      return DFUNC_FAIL; // failed 
    }
  if ( !wxFileExists(ltxcProcPath))
    {
      set_debugger_status (EVM_DebuggerOff); //12-22 
      wxLogError( wxT("Debugger file %s can not be found, can not use source debugger"), ltxcProcPath.c_str() );
      fprintf ( stderr, "Debugger file %s can not be found, can not use source debugger\n", ltxcProcPath.c_str() );
      //12-16 need to close the debug doc here ...
      return DFUNC_FAIL; // failed 
    }

  //
  // 143724 stop processing totalview general preferences file
  // and route the feature into a directory we can control. 
  // Users were removing the libraries load in CentOS 5.4 so
  // they could use a debug build, but this affected TestTool   
  // in non-debug builds, causing it not to find UTL_IDE_Service
  // and DASVGetSyntaxModeList sockets.
  cmd.Append (" -tvhome " );
  // get the home account directory
  wxString homePath = getenv("HOME");
  homePath.Append ("/.TestToolDebugger ");
  cmd.Append ( homePath );

  // the default tv breakpoint files, we'll process them our way.
  // JD says you can -s ltxc-procs.tcl and get this in earlier that the 
  // way I do it now. 12-14-09, still need to get the ltxc-procs.tcl into the release...
  //
  cmd.Append (" -nlb "); // 125933 breakpoints messed up, dont allow tvcli it load in  
  cmd.Append (" -s ");     //12-14 load procs on command line  
  cmd.Append ( rwProcPath ); //1-12, 12-14 load RogueWave provided procs on command line - Remove later and update ltxc-procs.tcl if RW provides these under the TV:: namespace
  cmd.Append (" -s ");     //12-14 load procs on command line  
  cmd.Append ( ltxcProcPath ); //1-12, 12-14 load LTXC procs on command line  
  cmd.Append (" " );       //12-14 load procs on command line
  //  cmd.Append (" -x5"); //1-28 JD suggestion -- no apparent effect... try both...
  //  cmd.Append (" -x6"); //1-28 JD suggestion 

  if (internal_debug() > 0 )
    fprintf ( stderr, "tvProcI::spawn_debugger() command = %s\n", cmd.c_str() );
  
  m_parent->SetProcess ( new DebuggerProcess ( frame, m_parent, cmd, "TV::respond {y} {exit}" ) );
  int pidx = wxExecute( cmd, wxEXEC_ASYNC, m_parent->GetProcess() );
  if ( !pidx )
    {
      set_debugger_status (EVM_DebuggerOff); //12-22
      wxLogError( _T("Error execution of '%s' failed."), cmd.c_str() );
      delete m_parent->GetProcess();
      //12-16 need to close the debug doc here ...
      return DFUNC_FAIL; // failed 
    }
  else
    {           
      set_debugger_pid (pidx); // m_parent->GetProcess()->GetPid();
      { // put the value in shared memory, so it can get killed if it gets stuck,
	SharedMemory::lock shmLock;   // or from a restart tester....
	EV_CURTP->debugger_pid = get_debugger_pid();
      }
      frame->RegisterProcess( m_parent->GetProcess() );
      frame->SetDebugConnectionTime(); // 146644 MEM 02-19-2013 We're far enough along to have a process
                                       // so store the time.
      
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
int tvProcI::attach_utlrt()  
{
  // incoming state should be EVM_DebuggerOn
  wxLogError( _T("ERROR attaching to utlrt (pid %d) failed."), m_target_pid );
  return DFUNC_FAIL; // base class fails.
} 

/** Attach to a specific pid instead of utlrt
    @param the pid to attach the debugger to
    @return returns 0 for success, >0 indicates at what step the
    processing failed.

    @HELP deprecated : do not use.
*/
int tvProcI::attach_pid (int pidx ) 
{
  set_debugger_status (EVM_DebuggerTargetAttach );  // post start of attach of target
  if ( !is_debugger_running() )
    {
      set_debugger_status ( EVM_DebuggerOff );
      return DFUNC_FAIL;
    }
  if ( pidx )
    {
      // check to see if it process is REALLY running?
      m_target_pid = pidx;

      // send down the command to do an attach
      wxString args = wxString::Format (" %s %d", 
				       m_parent->GetClient().GetName().c_str(),
				       m_parent->GetClient().GetPid() );

	      
      // set_command ( cmd, IDQ_attach_pid );
      std::shared_ptr<CommandPackage> cmdx = std::make_shared<CommandPackage>(); // get technology specific command structure
      if (cmdx)
	{
	  cmdx->setCommand ( "dattach" );
	  cmdx->setArgs ( args );
	  cmdx->setReason ( IDQ_attach_pid );
	  
	  m_parent->pushCommand ( cmdx );  // issue command 
	}
    
 
      set_debugger_status ( EVM_DebuggerTargetStopped );
      return DFUNC_SUCCESS;
    }
   return DFUNC_FAIL; // base class fails.
} 

/** Start a program from a command
    @param is the target program name (path?)
    @param are the arguments for the target program
    @return returns 0 for success, >0 indicates at what step the
    processing failed. 
*/
int tvProcI::run_program ( const wxString &, const wxString & ) 
{
  if ( !is_debugger_running() )
    {
      set_debugger_status ( EVM_DebuggerOff );
      return DFUNC_FAIL;
    }
  set_debugger_status ( EVM_DebuggerOn );
  return DFUNC_FAIL; // base class fails.
} 

/** Detach debugger from target program, debugger is still running 
    @return returns 0 for success, >0 indicates at what step the
    processing failed. 
*/
int tvProcI::detach_program() 
{
#ifdef DEBUG_CLOSE 
  fprintf ( stderr, "tvProcI::detach_program()\n" );
#endif
  if ( !is_debugger_running() )
    {
      //    set_debugger_status ( EVM_DebuggerOff );
      return DFUNC_FAIL;
    }

  if ( m_target_pid > 0 )
    {
      //12-22 set_command ( "ddetach", IDQ_detach_target );
      std::shared_ptr<CommandPackage> cmdx = std::make_shared<CommandPackage>(); // get technology specific command structure
      if (cmdx)
	{
	  cmdx->setCommand ( "ddetach" );
	  cmdx->setReason ( IDQ_detach_target );
 
	  m_parent->pushCommand ( cmdx );  // issue command 
	}
       set_debugger_status ( EVM_DebuggerOn );
      return DFUNC_SUCCESS;
    }
   return DFUNC_FAIL; // base class fails.
} 

/** Kill target program, debugger is still running
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int tvProcI::kill_program() 
{
#ifdef DEBUG_CLOSE 
  fprintf ( stderr, "tvProcI::kill_program()\n" );
#endif

  if ( !is_debugger_running() )
    {
      set_debugger_status ( EVM_DebuggerOff );
      return DFUNC_FAIL;
    }

  if ( m_target_pid > 0 )
    {
      //12-22 set_command ( "dkill", IDQ_kill_target );
      std::shared_ptr<CommandPackage> cmdx = std::make_shared<CommandPackage>(); // get technology specific command structure
      if (cmdx)
	{
	  cmdx->setCommand ( "dkill" );
	  cmdx->setReason ( IDQ_kill_target );
 
	  m_parent->pushCommand ( cmdx );  // issue command 
	}
      set_debugger_status ( EVM_DebuggerOn );
      return DFUNC_SUCCESS;
    }
  
  return DFUNC_FAIL; // base class fails.
} 


//1-15 THIS IS TIME SENSITIVE CODE. Dont do things that take too 
// long, or else the tvcli will remain running after the debug  
// session is over and be still attached to utlrt
int tvProcI::kill_request() 
{
#if 0
  wxLogMessage(wxT("%s tvProcI::kill_request() pid = %d, status = %s "), 
	       wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
	       get_debugger_pid(),
	       IdeDebuggerStateName (m_debugger_status) );
#endif

  // tell tvcli to exit
  // set_command( "exit", IDQ_quit );
  // set_command ( "exit -force", IDQ_quit );
  // set_command ( "TV::respond {y} {exit}", IDQ_quit );

  std::shared_ptr<CommandPackage> cmdx = std::make_shared<CommandPackage>(); 
  if (cmdx)
    {
      cmdx->setCommand ( "dhalt; dwait; ddelete -a; dgo; exit -force" );
      cmdx->setReason ( IDQ_quit );
      //1-15 is this needed ?? doesnt look like it m_debugger_status = EVM_DebuggerQuit; // added 1-9-09 VG 
      // m_parent->pushCommand ( cmdx );  // issue command -- cant do this! it takes to long
      IssueCommand (cmdx);  //1-15 issue command directly!  really stop tvcli 
     }
  //1-15 dont do anything else here, this object will be destructed VERY soon...

  return DFUNC_SUCCESS; // base class fails.
}

/** Kill the debugger, clean up
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int tvProcI::kill_debugger() 
{
#ifdef DEBUG_CLOSE 
	fprintf ( stderr, "tvProcI::kill_debugger() debug pid = %d\n", get_debugger_pid() );
#endif

	 int killprocess = get_debugger_pid();

	 if ( killprocess > 0 )
	 { 
	   // its stubborn one, kick it some
	   kill( killprocess, SIGQUIT );
       int counter = 50;
       while (counter--)
       {
	        usleep(100000); // time to wait
	        if ( kill( killprocess, 0 ) == -1 ) // -1 == process no longer exists 
	        {
	            set_debugger_pid(0); // clean up cached pids 
#ifdef DEBUG_CLOSE 
	            fprintf ( stderr, "tvProcI::kill_debugger() postwait succeeded with SIGQUIT \n" );
#endif
                break;
	        } 
       } 
	   kill( killprocess, SIGKILL );
	   usleep(m_exit_timeout); // time to wait
	   if ( kill( killprocess, 0 ) == -1 ) // -1 == process no longer exists 
	     {
	       set_debugger_pid(0); // clean up cached pids
#ifdef DEBUG_CLOSE  
	       fprintf ( stderr, "tvProcI::kill_debugger() postwait  succeeded with SIGKILL \n" );
#endif
	     } 
	 }
	 else
	 {
		 set_debugger_pid(0);
	 }
       
#ifdef DEBUG_CLOSE  
       fprintf ( stderr, "tvProcI::kill_debugger() doneish.\n" );
#endif

   if ( get_debugger_pid() == 0 ) // check again 
     {
      
       SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
       if ( tryShmLock ) // is the semaphore avaliable?
       {
	 EV_CURTP->debugger_pid = 0;
#ifdef DEBUG_CLOSE  
       fprintf ( stderr, "tvProcI::kill_debugger() set >debugger_pid = 0\n" );
#endif
       }
       else // 1-14-09 VG
       {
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
   
   return DFUNC_FAIL; // base class fails.
} 

/** Return the debugger interface status
    @return returns the IdeDebuggerState state 
*/
IdeDebuggerState tvProcI::get_status()  
{
  // fprintf ( stderr, "tvProcI::get_status() = %s\n", IdeDebuggerStateName(m_debugger_status) );
  return m_debugger_status; 
} 

/** Get search path for debugger
    @return returns a list of paths the debugger uses to 
    search for programs.
*/
wxString tvProcI::get_paths() 
{
  //@HELP fprintf ( stderr, "tvProcI::get_paths() unimplemented.\n" );
  return wxEmptyString; // base class fails.
}

/** Set search path for debugger
    @param is a string containing the complete paths, colon separated. 
    @return returns 0 for success, 1 method call failed
*/
int tvProcI::set_paths(const wxString &)  
{
  //@HELP fprintf ( stderr, "tvProcI::set_paths() unimplemented.\n" );
  return DFUNC_FAIL; // base class fails.
}

/** Get source code search path for debugger 
    @return returns a list of paths the debugger uses to 
    search for source files.
*/
wxString tvProcI::get_directories() 
{
  //@HELP fprintf ( stderr, "tvProcI::get_directories() unimplemented.\n" );
  return wxEmptyString; // base class fails.
}

/** Set source code search path for debugger
    @param is a string containing the complete paths, colon separated.  
    @return returns 0 for success, 1 method call failed
*/
int tvProcI::set_directories(const wxString &)  
{
  //@HELP fprintf ( stderr, "tvProcI::set_directories() unimplemented.\n" );
  return DFUNC_FAIL; // base class fails.
} 


// output an sv, no, really.
// SV_TYPE is defined in /vobs/vars/include/user/UnisonGlobals.h 
// and also typedef double hdr_handle;

void tvProcI::writeSV( svTransport *svtx )
{
  if (internal_debug() > 0 )
    wxLogMessage(wxT("enter writeSV(0x%tX) run_mode_flag=%s, sem=%d svptr_interlock=%d"),
		 (uintptr_t)svtx, runModeFlagName( tr_sp->run_mode_flag),
		 SharedMemory::Locked(),svptr_interlock  );  
  
  //126655 take better care of this state
  if (tr_sp->run_mode_flag != EVx_EXEC_BREAKPOINT )  
    {
      if (internal_debug() > 0)
	wxLogMessage(wxT(" writeSV(0x%tX) bails, not at (src) breakpoint"), (uintptr_t)svtx  ); 

      setWriteSV ( NULL ); //1-29 also clear that stale pointer    
      
      return;  // no data get out 
    }
  
  if ( svtx == NULL )
    {
      if (internal_debug() > 0)
	wxLogMessage(wxT(" writeSV(0x%tX) bails, NULL object"), (uintptr_t)svtx );       
      return;
    }

  if ( svptr_interlock == true )
    {
      if (internal_debug() > 0)
	wxLogMessage(wxT(" writeSV(0x%tX) bails, interlock = true"), (uintptr_t)svtx );       
      return;
    }
  
  bool shmLocked = SharedMemory::Locked();
  if ( !shmLocked )
    {
      if (internal_debug() > 0)
	wxLogMessage(wxT(" writeSV(0x%tX) bails, qsem = %d"), (uintptr_t)svtx, shmLocked );       
      return;
    }
   
  UTL_IDEData* idedata = GetUtlIdedata(); 
  if (idedata) 
    {
      // FOR NOW, read the SV 1st, until we get some preconditing methods
      idedata->SetVarPtr ( svtx->getVarPtr() ); // put in the SV handle
      
      //1-7 instead of get_controller()->unBreakpoint(true); // start service loop in utlrt
      std::shared_ptr<CommandPackage> cmd = get_controller()->start_service_loop();
      get_document()->pushCommand ( cmd );  // issue command 

      svptr_interlock = true;
    }
  
}  

void tvProcI::writeSV2( svTransport *svtx )
{
  if (internal_debug() > 0)
    wxLogMessage(wxT("enter writeSV2(0x%tX) run_mode_flag=%s, sem=%d, svptr_interlock=%s"),
		 (uintptr_t)svtx, 
		 runModeFlagName (tr_sp->run_mode_flag), 
		 SharedMemory::Locked(), 
		 svptr_interlock?"true":"false" );  
  
  if (svtx == NULL)
    {
      if (internal_debug() > 0)
	wxLogMessage(wxT(" writeSV2(0x%tX) bails, NULL object"), (uintptr_t)svtx  );       
      return;
    }
  if ( svptr_interlock == false )
    {
      if (internal_debug() > 0)
	wxLogMessage(wxT(" writeSV2(0x%tX) bails, interlock = false"), (uintptr_t)svtx  );       
      return;
    }
 
  bool svtype_write_enable = true; // 126393 writing to unhanled SV types clears them
  wxString wr_message;
  UTL_IDEData* idedata = GetUtlIdedata(); 
  if (idedata) 
    {
      // FOR NOW, read the SV 1st, until we get some preconditing methods
      idedata->SetVarPtr ( svtx->getVarPtr() ); // put in the SV handle
      
      // we can continue now...
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if ( tryShmLock ) //1-29 == 0 )
	{
	  {	    
	    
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
	      wxLogMessage(wxT(" writeSV2() SetupData(%d,%d,%d,%d)"),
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

#if 0       //126393 getting random segfaults from SharedStringData::DecUsageCount
	    // lets try caching the SharedString array... 5-27-10 
	    SharedString *odata = NULL;
 	    if (idedata->GetType() == SV_STRING ) // create cache
	      {
		odata = new SharedString[nmax]; // create container
		for ( ii=0; ii<nmax; ii++)
		  {
		    const SharedString shstr( "", BASE_SHMINFO ); // add content
		    odata[ii] = shstr;  // and assign
		  }
	      }
#endif
	    for (ii = 0; ii <nsites; ii++)
	      {
		if (internal_debug() > 0)
		  wxLogMessage( wxT(" writeSV2() sites %d..%d doing site[%d], writing %d elements"), 0, nsites, ii, nmax );

		switch( svtx->getType() )
		  {
		  case SV_INT:
		    {
		      UTL_IDEIntSiteData *idata = idedata->GetIntData(ii);
		      if ( idata )// && idata->GetLength() == nmax )
			{
			  if ( svtx->readInt((SITE)(ii+1)) ) 
			    idata->SetData( nmax, svtx->readInt((SITE)(ii+1)) );
			}
		    }
		    break;
		  case SV_UINT:
		    {
		      UTL_IDEUnsignedSiteData *udata = idedata->GetUnsignedData (ii);
		      if (udata) // && udata->GetLength() == nmax)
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
		      if (bdata) // && bdata->GetLength() == nmax)
			{
			  if ( svtx->readBool ((SITE)(ii+1)) ) 
			    bdata->SetData( nmax, svtx->readBool((SITE)(ii+1) ) ); 
			}
		    }
		    break;
		  case SV_ENUM: // 126393 add enum write
		    {
		      UTL_IDEEnumSiteData *penum = idedata->GetEnumData (ii);
		      if (penum)
			{
			  if ( svtx->readInt((SITE)(ii+1)) ) 
			    penum->SetData( nmax, svtx->readInt((SITE)(ii+1)) );
			}
		    }
		    break;
#if 0    //126393 getting random segfaults, disable write back to SV
		  case SV_STRING:
		   {
		     // wxLogMessage(wxT(" writeSV2() SV_STRING (s%d,t%d,c%d,max%d) 0x%X"),
		     //    nsites+1, (int)svtx->getType(), (int)svtx->getConfig(), nmax, odata );
		     UTL_IDEStringSiteData *sdata = idedata->GetStringData(ii);
		     if (sdata && odata)
		       {
			 ent = 0; // reinit these per loop
			 row = 0;
			 col = 0;
			 if ( svtx->readString ((SITE)(ii+1)) )  // we have data in the svtransport
			   {
			     while ( ent < nmax ) // walk the array since we have to do the whole thing...
			      { 
				const char *strx = svtx->getString ( (SITE)(ii+1), row, col ); // location in svt
				odata[ent].SetString(strx,BASE_SHMINFO); 
				row++;
				if (row>=md1) // fix the row vs col primary indexing
				  {
				    row=0;
				    col++;
				  }
				ent++;
			      }
			   }
			 sdata->SetData( nmax, odata ); // send it into the SV
		       }
		   }
		   break;
#endif

		  default :
		    wr_message = wxString::Format( "Warning:  No data will be written to %s type", svTypeName(svtx->getType())  );
		    wxLogMessage( wr_message );
		    svtype_write_enable = false; // 126393 writing to unhanled SV types clears them
		    break;
		  }
	      } // for ii

#if 0       //126393 getting random segfaults from SharedStringData::DecUsageCount
	    // lets try caching the SharedString array... 5-27-10 
	    if (idedata->GetType() == SV_STRING ) // remove cache
	      {
		delete [] odata; 
		odata = NULL;
	      }
#endif

	  } // if sem  
	  
	  if (svtype_write_enable) // 126393
	    {
	      // copy the filled UTL_IDEData back into the SV
	      idedata->SendCommand(UTL_IDE_WRITE_VAR_ASYNC); 
	      if ( internal_debug() > 0)
		wxLogMessage(wxT(" writeSV2() wrsv 7sem=%d"), SharedMemory::Locked() );       
	    }
	  
	  usleep(m_sync1_timeout); // 666660); // wait some since were async now...
          for (int to_loop = 0; to_loop < 10; to_loop++) {
              if (idedata->GetVarPtr() == NULL)
                  break;
              usleep(10000);
          }
	  if ( internal_debug() > 0)
	    wxLogMessage(wxT(" writeSV2() sleep 8sem=%d"), SharedMemory::Locked() );       
          
	  
	  stop_suspend (true); //1-21 force suspend mode off
	  
	  if ( internal_debug() > 0)
	    wxLogMessage(wxT(" writeSV2() exitsrvc 9sem=%d"), SharedMemory::Locked() );       

 	  // now that we're "done" reading this SV, clear the context handle
	  idedata->SetVarPtr (NULL); // put in the SV handle
	  setWriteSV (NULL);
	  svptr_interlock = false;

	  if (!svtype_write_enable) // 126393 tell the user that it wont work...
	    {                       // until the string write back service works.
	      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); 
	      if(frame) frame->UnisonStatusText( wr_message, USTATUS_FOREVER );
	    }

	}// -- block 
    }
  //  else wxLogMessage(wxT(" writeSV2() idedata = NULL, sem=%d"), SharedMemory::Locked() );       
  if ( internal_debug() > 0)
    wxLogMessage(wxT(" writeSV2() end 10 sem=%d"), SharedMemory::Locked() );       
}  

// output an sv, no, really.
// SV_TYPE is defined in /vobs/vars/include/user/UnisonGlobals.h 
// and also typedef double hdr_handle;

void tvProcI::printSV()  
{
  if ( internal_debug() > 0) 
   wxLogMessage(wxT("tvProcI::printSV()entry rmf=%d,sem=%d"),
		tr_sp->run_mode_flag, SharedMemory::Locked()   ); 
  
  if (tr_sp->run_mode_flag != EVx_EXEC_BREAKPOINT )
    {
      if ( internal_debug() > 0) 
	wxLogMessage(wxT("tvProcI::printSV() not at EVx_EXEC_BREAKPOINT (%s) %s, get out at %s"),
		     runModeFlagName(EVx_EXEC_BREAKPOINT), runModeFlagName(tr_sp->run_mode_flag),
		     wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
      return;  // no data get out 
    }

  UTL_IDEData* idedata = GetUtlIdedata(); 
  if (idedata) 
  {	 
      UTL::BasicVar * ptr = GetSvPtr();
      
    if ( !ptr )  // is there a better way to determine this????
    {
        if ( internal_debug() > 0) 
            wxLogMessage(wxT("tvProcI::printSV() has valid idedata, but no ptr, returning ")  );
        return;  // no data get out 
    } 
      
    //idedata->SendCommand(UTL_IDE_READ_VAR_ASYNC);   // make utlrt read it ? yes async
    try
    {
    TestToolInterface &utlrtSV = TestToolInterface::instance();
    std::stringstream ss;
    ss << std::hex <<ptr;
    auto uicpSV = utlrtSV.basicVarCom->get(ss.str());
     
    if (!uicpSV.data.isVoid)
    {
            IdeDebugDocument *doc = get_document();
            if (doc)
            {
                doc->SetCDSerial ( (int) EV_CURTP->GetCurSerial() ); // 3-23-09
            }
            int ii = 0, nn = 0, dims = 0;
            const UTL::SV_TYPE &type  = LTXC::GetType(uicpSV.data.type); 
            const UTL::SV_CONFIG &cfg = LTXC::GetConfig(uicpSV.data.cfg);
            // need a svTransport factory... 
            svTransport *svtx = new svTransport;  // I got your factory right here.
            svtx->setSVName ( GetSvName().c_str() );
            svtx->setVarPtr(ptr); // so we know who it is... 
            svtx->setProperties(type, cfg, SV_RANGE_AUTO ); // idedata->SV_UNIT_RANGE, ??? only needed for SV_FLOAT
            svtx->setContext ( doc->GetCDFile().c_str(), doc->GetCDLine(), doc->GetCDSerial(), time(NULL) );
            int numd = 0; // first arg is num of dimensions (1 or 2?)
            int md0 = 0;  // 2nd arg is max num for D0
            int md1 = 0;  // 3nd arg is max num for D1
      
            int nsites = 0;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (ii = 0; ii < nsites || ii == 0; ++ii) 
            {
                md0 = uicpSV.data.dims.size()>=1?uicpSV.data.dims[0]:1;
                md1 = uicpSV.data.dims.size()>=2?uicpSV.data.dims[1]:0;
                if (md1>1) numd = 2;
                switch(type)
                {
                    case SV_ENUM:
                    case SV_INT:
                    {
                        svtx->setDimensions ( numd, md1, md0 );
                        if (!uicpSV.data.isVoid && !uicpSV.data.sites.size())
                        {
                            if(uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::iv)
                                svtx->setInt((SITE)(ii+1), md0*(md1+1), uicpSV.data.value.iv());
                            else if (uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::ia)
                                svtx->setInt((SITE)(ii+1), md0*(md1+1), &(uicpSV.data.value.ia()[0]));
                        }
                        else if (!uicpSV.data.sites[ii].isVoid && uicpSV.data.sites.size() > ii)
                        {
                            if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::iv)
                                svtx->setInt((SITE)(uicpSV.data.sites[ii].site), md0*(md1+1), uicpSV.data.sites[ii].value.iv());
                            else if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::ia)
                                svtx->setInt((SITE)(uicpSV.data.sites[ii].site), md0*(md1+1), &(uicpSV.data.sites[ii].value.ia()[0]));
                        }
                    }
                    break;
                    case SV_UINT:
                    {
                        svtx->setDimensions ( numd, md1, md0 );
                        if (!uicpSV.data.isVoid && !uicpSV.data.sites.size())
                        {
                            if (uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::uv)
                                svtx->setUnsigned((SITE)(ii+1), md0*(md1+1), uicpSV.data.value.uv());
                            else if (uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::ua)
                                svtx->setUnsigned((SITE)(ii+1), md0*(md1+1), &(uicpSV.data.value.ua()[0]));
                        }
                        else if (!uicpSV.data.sites[ii].isVoid && uicpSV.data.sites.size() > ii)
                        {
                            if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::uv)
                                svtx->setUnsigned((SITE)(uicpSV.data.sites[ii].site), md0*(md1+1), uicpSV.data.sites[ii].value.uv());
                            else if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::ua)
                                svtx->setUnsigned((SITE)(uicpSV.data.sites[ii].site), md0*(md1+1), &(uicpSV.data.sites[ii].value.ua()[0]));
                        }
                    }
                    break;
                    case SV_FLOAT:
                    {
                        svtx->setDimensions ( numd, md1, md0 );
                        if (!uicpSV.data.isVoid && !uicpSV.data.sites.size())
                        {
                            if (uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::dv)
                                svtx->setFloat((SITE)(ii+1), md0*(md1+1), uicpSV.data.value.dv());
                            else if (uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::da) 
                                svtx->setFloat((SITE)(ii+1), md0*(md1+1), &(uicpSV.data.value.da()[0]));
                        }
                        else if (!uicpSV.data.sites[ii].isVoid && uicpSV.data.sites.size() > ii)
                        {
                            if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::dv)
                                svtx->setFloat((SITE)(uicpSV.data.sites[ii].site), md0*(md1+1), uicpSV.data.sites[ii].value.dv());
                            else if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::da)
                                svtx->setFloat((SITE)(uicpSV.data.sites[ii].site), md0*(md1+1), &(uicpSV.data.sites[ii].value.da()[0]));
                        }
                    }
                    break;
                    case SV_BOOL:
                    {
                        svtx->setDimensions ( numd, md1, md0 );
                        if (!uicpSV.data.isVoid && !uicpSV.data.sites.size())
                        {
                            if (uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::bv)
                                svtx->setBool((SITE)(ii+1), md0*(md1+1), uicpSV.data.value.bv());
                            else if (uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::ba) 
                                svtx->setBool((SITE)(ii+1), md0*(md1+1), uicpSV.data.value.ba());
                        }
                        else if (!uicpSV.data.sites[ii].isVoid && uicpSV.data.sites.size() > ii)
                        {
                            if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::bv)
                                svtx->setBool((SITE)(uicpSV.data.sites[ii].site), md0*(md1+1), uicpSV.data.sites[ii].value.bv());
                            else if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::ba)
                                svtx->setBool((SITE)(uicpSV.data.sites[ii].site), md0*(md1+1), uicpSV.data.sites[ii].value.ba());
                        }
                    }
                    break;
                    case SV_PIN:
                    {
                        //Fix not working in U1709
                    }
                    break;
                    case SV_STRING:
                    {
                        svtx->setDimensions ( numd, md1, md0 );
                        if (!uicpSV.data.isVoid && !uicpSV.data.sites.size())
                        {
                            if (uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::sv)
                                svtx->setString((SITE)(ii+1), md0*(md1+1), uicpSV.data.value.sv());
                            else if (uicpSV.data.value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::sa)
                                svtx->setString((SITE)(ii+1), uicpSV.data.value.sa());
                        }
                        else if (!uicpSV.data.sites[ii].isVoid && uicpSV.data.sites.size() > ii)
                        {
                            if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::sv)
                                svtx->setString((SITE)(uicpSV.data.sites[ii].site),md0*(md1+1), uicpSV.data.sites[ii].value.sv());
                            else if (uicpSV.data.sites[ii].value.uipcGetWhichMember() == LTXC::Uipc::SVs::ValueUnion::UipcMember::sa)
                                svtx->setString((SITE)(uicpSV.data.sites[ii].site), uicpSV.data.sites[ii].value.sa());
                        }

                    }
                    break;
                    case SV_OBJECT: // ??? what to do 
                    case SV_TYPE_NONE:
                    case SV_MAX_TYPE:
                    default:
                    break;
                }// end switch
                // get current data history, get the dhb,
                DataHistoryBlob *blob = doc->GetDataHistory( doc->NumDataHistory()-1 );
                if ( blob )  // assign the svt
                    blob->setSvt ( svtx );

                //Only fill first site if its SingleSite
                if(cfg == UTL::SV_SCALAR_S ||
                   cfg == UTL::SV_ARRAY_S1D ||
                   cfg == UTL::SV_ARRAY_S2D ||
                   cfg == UTL::SV_ARRAY_S3D) break;
            } //end for

            stop_suspend (true);
            idedata->SetVarPtr (NULL);
            SetNullSvPtr ();
            std::shared_ptr<CommandPackage> cmd = get_controller()->rev_threads();
	        if (doc)
            {
                doc->pushCommand ( cmd );
	            DataHistoryBlob *blob = doc->GetDataHistory( doc->NumDataHistory()-1 );
    	        if ( blob )  // assign the svt
    		    {
    		        SVView *svv = (SVView*)doc->GetDebugView( "SVView" );
    		        if(svv)
    		        {
    		            svv->LoadSV ( blob->GetSvt() );
    		            if ( internal_debug() > 0) 
    			            wxLogMessage(wxT( "auto-examine-svt = 0x%tX "), (uintptr_t)(blob->GetSvt()) );
    		        }
    		    }
    	        doc->StartSuspendCount(IDQ_set_spare2); //126655 go back to suspending the system 
	        }
	    // ============== auto-examine-svt?
	} // data valid
    }
    catch (std::exception &e)
    {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction(std::string("printSV: ") + e.what());
    }
  }
}

//1-18 handle reset in proci
void tvProcI::handleReset() 
{
  if ( internal_debug() > 0) 
    {
      wxLogMessage( wxT("%s tvProcI::handleReset() status is... "), 
		    wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); //2-5 when?!
      get_document()->SystemStatusReport( 0, __FILE__, __LINE__ ); //1-25
    }

  if ( internal_debug() > 0) 
    wxLogMessage( wxT("%s tvProcI::handleReset()1 cache brkpts "), 
		  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
  
  //1-19 cache the current breakpoints
  debuggerBreakpoints *brkii = get_document()->GetBrkii();
  if (brkii)
    {
      brkii->preResetAction();  // collect the enable states from the visible breakpoints
      //brkii->DebugDump();  //debug it
    }

  //1-18 check if we are sitting at a src breakpoint
  if ( get_status() == EVM_DebuggerTargetStopped       // at breakpoint
       ||  get_status() == EVM_DebuggerTargetWalking   // or stepping....
       ||  get_status() == EVM_DebuggerTargetSuspend ) // or suspend mode
    {
      // check and clear suspend mode ( or DebuggerTargetSuspend... )
      if (tr_sp->run_mode_flag == EVx_EXEC_BREAKPOINT ) 
	{
	  if ( internal_debug() > 0) 
	    wxLogMessage(wxT("%s tvProcI::handleReset() tell UTL_IDE_EXIT_SERVICE to happen"), 
		    wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	  if ( internal_debug() > 0) 
	    wxLogMessage( wxT("%s tvProcI::handleReset()2 stop suspend "), 
			  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
	  stop_suspend (true); //1-21 force suspend mode off
	}
      
      //  if there is a command in progress, send tvcli a SIGINT to clear it
      if ( get_status() == EVM_DebuggerTargetWalking ) 
	{
 	  if ( internal_debug() > 0) 
	    wxLogMessage( wxT("%s tvProcI::handleReset() stop walk"), 
			  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
	  if ( internal_debug() > 0) 
	    wxLogMessage( wxT("%s tvProcI::handleReset()3 walk completed "),
			  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
	  get_document()->walkCompleted(); //126655 tell the debugdoc to cancel the waiting dialog
	  //2-5 debug	  get_controller()->send_interrupt(); //1-26
 	}


      if ( internal_debug() > 0) 
	wxLogMessage( wxT("%s tvProcI::handleReset()4  status[%s] suspend[%d] runmode[%tu] reset[%tu]"), 
		      wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
		      IdeDebuggerStateName(get_status()), getInSuspend(),
		      (uintptr_t)runModeFlagName(tr_sp->run_mode_flag),
		      (uintptr_t)resetModeName(tr_sp->reset_flag) );

	{
	  if ( internal_debug() > 0) 	  
	    wxLogMessage( wxT("%s tvProcI::handleReset()4 stop suspend "),
			  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
	  stop_suspend (true); //127478 MEM force suspend mode off before sending more commands
	}
 
      // and let utlrt be free... push a command down to tvcli
      std::shared_ptr<CommandPackage> cmd = get_controller()->user_reset();   
      if ( internal_debug() > 0) 	  
	wxLogMessage( wxT("%s tvProcI::handleReset()5 user_reset "),
		      wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
      if ( cmd ) get_document()->pushCommand ( cmd );  // boom.
      
    }
  else  // if no, check to see if we have a second loop started
    {   //        and if so clear it
      
      // check and clear suspend mode
      if (tr_sp->run_mode_flag == EVx_EXEC_BREAKPOINT ) 
	{
	  if ( internal_debug() > 0) 
	    wxLogMessage(wxT("%s tvProcI::handleReset() --tell UTL_IDE_EXIT_SERVICE to happen"), 
		    wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	  stop_suspend (true); //1-21 force suspend mode off
	}
    }
  
  if ( internal_debug() > 0) 
    wxLogMessage( wxT("%s tvProcI::handleReset()6 stop pulsing"),
		  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

  //1-18 why do we do this? shouldnt we we starting the cylon?
  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  if (sob) sob->SetValue (0); // stop pulsing 
  if ( internal_debug() > 0) 
    wxLogMessage( wxT("%s tvProcI::handleReset() done. "), 
		  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); //2-5 when?!
}

//1-19 handle reset in proci
void tvProcI::handleResetFinish() 
{
  if ( internal_debug() > 0) 
    wxLogMessage( wxT("%s tvProcI::handleResetFinish() rf[%s] rmf[%s] stat[%s] sus[%d] sem[%d] wlk[%d] inrst[%d]"), 
		  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
		  resetModeName(tr_sp->reset_flag),
		  runModeFlagName(tr_sp->run_mode_flag),
		  IdeDebuggerStateName(get_status()),
		  getInSuspend(), //1-8
		  SharedMemory::Locked(),
		  getInWalk(),
		  getInReset() );
  
  // clear walk state
  get_document()->walkCompleted(); //126655 tell the debugdoc to cancel the waiting dialog
  
  // clear the command stack 
  get_document()->zapCommands(); // 1-7 to clear the command stack and current command
  
  //1-19 if we swatted the breakpoint enables, get the command that will restore them
  debuggerBreakpoints *brkii = get_document()->GetBrkii();
  if (brkii)
    {
      wxString restorecmd;
      int got = brkii->resetActionCommand ( restorecmd ); // get the args for the restore command
      if ( got > 0 ) // there are breakpoints we need to re-enable
	{
	  std::shared_ptr<CommandPackage> cmd =  get_controller()->restore_brkenable();
	  if (cmd)
	    {
	      cmd->setArgs ( restorecmd ); // add the args
	      get_document()->pushCommand ( cmd );  // issue command 
	    }
	}
    }
  // and clear the flag to process reset request
  SetResetRequested (false);


  // back to debugdoc cleanup
  if ( internal_debug() > 0) 
    wxLogMessage( wxT("%s tvProcI::handleResetFinish() done "),
		  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
}

//12-14 process the asynchronous events from tvcli
// decode and process a event
int tvProcI::handleEvent ( int issue_number, IdeDebuggerQuery reason, const wxString &str )  
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  
  if ( internal_debug() > 0) 
    wxLogMessage(wxT("%s  tvProcI::handleEvent(%d, %s (%d), `%s` ) entry"),
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
		 issue_number, IdeDebuggerQueryName(reason), 
		 (int)reason, str.c_str() ); 
  
  switch (reason )
    {
    case IDQ_event_brkpt :   // breakpoint hit
      {
	long number = -1;
	// parse string for instigator actionpoint number 3-31-2010 VG
	// re: Thread 1.3 hit breakpoint 1 at 0xf33e0be0
	wxArrayString atokens; 
	wxStringTokenizer atkz( str, wxT(" "));
	while ( atkz.HasMoreTokens() ) // collect all the tokens at one time
	  {
	    atokens.Add(atkz.GetNextToken());
	  }
	int nn = 0;
	for ( nn=0; nn<atokens.GetCount(); nn++) // walk thru tokens
	  {
	    if (atokens[nn].Cmp("breakpoint") == 0 ) // found "breakpoints
	      {
		if ( nn+1 < atokens.GetCount()) // if there is a next token...
		  {
		    atokens[nn+1].ToLong (&number);  // convert the next token ( the action  
		  }                                  // point number) to an integer 
	      }
	  }
 	m_parent->DebuggerEventBreakpoint( (int)number ); //12-22 what to do at a breakpoint event
      }
      break;
    case IDQ_event_segflt :   // segmentation fault
      {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction(str.c_str()); // log the message in the crash handler
        fnum = atoi( str.AfterLast('.').c_str() );
	    m_parent->DebuggerEventError (); //12-22 what to do at a error event
	    frame->UnisonStatusText( str, USTATUS_FOREVER ); //12-15 make a lasting impression
      }
      break;
    case IDQ_event_init: //12-16 initialization failures
      {
	frame->UnisonStatusText( str, USTATUS_FOREVER ); //12-15 make a lasting impression
	wxLogMessage(wxT("Debugger initialization failed, the message is `%s` "), str.c_str() ); 
	frame->UnisonStatusText( "Event :" + str, USTATUS_FOREVER );
      }
      break;
    case IDQ_event_tappear :  // thread appears
      {
	// a thread has appeared, this means something bad has occured
	// and tvcli is reporting the new conditions...
	//we *might* check the cached execthread id vs the current execthread id
	// and see if we need to attempt to refocus...
	// ... be aware that this often blocked the tvcli stdin ...
	m_parent->DebuggerThreadAppear();
      }
      break;
    case IDQ_event_texit:     // thread exits
      {
	// we dont care if thread 1.1 exits... can we check for this?
	wxArrayString tokens; 
	wxStringTokenizer tkz( str, wxT(" "));
	while ( tkz.HasMoreTokens() ) // collect all the tokens at one time
	  {
	    tokens.Add(tkz.GetNextToken());
	  }
	
	if ( tokens.GetCount() > 2 )
	  {
	    if ( tokens[0].Cmp( "Thread" ) == 0 ) // we got that ...
	      {
		//1-19 get the string for the active thread...
		wxString mythread = m_parent->GetThread().AfterFirst ( 'd' );
		// if ( tokens[1].Cmp( "1.1" ) != 0 )
		if ( tokens[1].Cmp( mythread ) == 0 ) // only care when the exec thread dies (kind of )
		  {
		    IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
		    if (sob)
		      {
			sob->SetValue (PULSE_STATUS); // pulse the guage
		      }
		    //1-13 by setting this to 1, we start the auto-counting to  
		    // complete the de-fluxing action in check_debugger.
		    setInFlux (1); // DONT ISSUE ANY MORE COMMANDS UNTIL THE THREADS COME BACK
		    if ( internal_debug() > 0) 
		      wxLogMessage(wxT("Debugger event `%s` thread_flux = %d at %s"), 
				   str.c_str(), getInFlux(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
		  }
	      }
	  }
        }
      break;
    case IDQ_event_tstop :    // thread stopped
      //1-19 remove this message, its now hi-volume because of the non-exec
      // thread restart policy...
      if ( internal_debug() > 0) 
	wxLogMessage(wxT("%s  tvProcI::handleEvent(%d, %s (%d), `%s` ) "),
		     wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
		     issue_number, IdeDebuggerQueryName(reason), (int)reason, str.c_str() ); 
      
      break;
    case IDQ_event_newlib: // new library
    {
        if (internal_debug() > 0)
            wxLogMessage(wxT("Debugger event `%s` at %s  sem=%d "),
                         str.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
                         SharedMemory::Locked());
    }
    break;
    case IDQ_event_attach: // attach process while running
    {
        SetAttachState(DATTACH_STATE7);
        if (internal_debug() > 0)
            wxLogMessage(wxT("Debugger event `%s` at %s  sem=%d "),
                         str.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
                         SharedMemory::Locked());
    }
    break;
    case IDQ_event_detach: // detach process while running
    {
        SetAttachState(DATTACH_STATE6);
        if (internal_debug() > 0)
            wxLogMessage(wxT("Debugger event `%s` at %s  sem=%d "),
                         str.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
                         SharedMemory::Locked());
    }
    break;
      
    case IDQ_event_msg :      //12-14-09  base event if we dont know...
    default :
      //#if 0  //1-7
      wxLogMessage(wxT("Debugger unhandled event `%s` at %s  sem=%d "), 
		   str.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
		     SharedMemory::Locked() ); 
      //#endif 
      // frame->UnisonStatusText( "Event :" + str );
      if ( internal_debug() > 0) 
	wxLogMessage(wxT("%s  tvProcI::handleEvent(%d, %s (%d), `%s` )"),
		     wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
		     issue_number, IdeDebuggerQueryName(reason), (int)reason, str.c_str()   ); 
      break;
    }
  return DFUNC_SUCCESS; //DFUNC_FAIL; // base class fails.
}


void tvProcI::setDup(IdeDebugDocument * doc, int level)
{
    std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
    if ( cmd  && doc)
    {
        cmd->setCommand ( "ddown 9000; dup " + std::to_string((long long)level) );
        cmd->setReason ( IDQ_empty );
        doc->pushCommand ( cmd );
    }
}

// process tvcli command responses
int tvProcI::handleResponse ( int issue_number, CommandPackage const& cmd )
{ 
  IdeDebuggerQuery reason = cmd.getReason();
  clockStop(IdeDebuggerQueryName(reason)); // End Statistic

  IdeDebugDocument *doc = get_document();
  std::shared_ptr<ResponsePackage> wrsp = GetLastUserResponse();
  int nn = 0;
  if ( internal_debug() > 0) //12-14-debug 
    wxLogMessage(wxT("%s tvProcI::handleResponse (%d, %s (%d))  GAS=%d, doc=0x%tX, wrsp=0x%tX lines=%d"),
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
		 issue_number, IdeDebuggerQueryName(reason), (int)reason,
 		 GetAttachState(), (uintptr_t)doc, (uintptr_t)wrsp.get(),
		 wrsp?wrsp->numLines() :-1 );  
  
   int isok = DFUNC_SUCCESS; // was there a problem decoding the command
 
  if (doc == NULL)
    return DFUNC_FAIL;

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);

  const wxString threadstr = doc->GetThread();
  
  if ( wrsp == 0 ) // what was THIS trying to do! 125540
    {
      if ( internal_debug() > 0) 
	wxLogMessage(wxT("tvProcI::handleResponse (%d, %s (%d)) **FAILED** wrsp = NULL"),
		     issue_number, IdeDebuggerQueryName(reason), (int)reason ); 
      doc->walkCompleted(); //126655 tell the debugdoc to cancel the waiting dialog
      return DFUNC_FAIL;
    }
  
   wrsp->setTimestamp ( wxDateTime::UNow() ); //12-18 set the time we start processing the response

  if (wrsp && wrsp->numLines() == 0  // what was THIS trying to do! 125540
      && reason != IDQ_set_cont  //12-16 exception for dgo, which can return no output
      && reason != IDQ_set_stop //1-20 dout handling
      && reason != IDQ_set_finish   //1-20 dout handling
      && reason != IDQ_disable_breakpoint //1-6 exception for ddisable, which can return no output
      && reason != IDQ_delete_breakpoint  //1-6 exception for ddisable, which can return no output
      && reason != IDQ_enable_breakpoint  //1-6 exception for denable, which can return no output 
      && reason != IDQ_save_breakpoints 
      && reason != IDQ_lib_workaround //9-15-10 VG experiment for totalview workaround -- has no response
      && reason != IDQ_load_breakpoints 
      && reason != IDQ_restore_breakpoints //1-19
      && reason != IDQ_stepoff_enable      //3-5 stepoff to nowhere breakpoint enable
      && reason != IDQ_stepoff_disable     //3-5 stepoff to nowhere breakpoint disable
      && reason != IDQ_detach_target //sean detach
      && reason != IDQ_start_target //sean detach
      && reason != IDQ_set_execout   // empty user entry...
      && reason != IDQ_set_user ) // 1-6 empty user entry...
    {
// 4-19 if ( internal_debug() > 0) 
	wxLogMessage(wxT("tvProcI::handleResponse (%d, %s (%d)) **FAILED** wrsp lines = 0"),
		     issue_number, IdeDebuggerQueryName(reason), (int)reason ); 
      wrsp->setResult ( DFUNC_FAIL ); //12-18 
      doc->walkCompleted(); //126655 tell the debugdoc to cancel the waiting dialog
      return DFUNC_FAIL; //3-31-2010 is fail the right thing to return here?
    }
  
#if 0
  if ( wrsp && wrsp->getCResult() == false ) // 4-9 command result 
    {
      //4-12      if ( internal_debug() > 0) 
      wxLogMessage(wxT("tvProcI::handleResponse (%s) command failed..."),
  		   IdeDebuggerQueryName(reason) );  
    }
  // experimentation ...
  for ( nn=0; nn<wrsp->numLines(); nn++)
    wxLogMessage( wxT( "tvProcI::handleResponse(%s) line[%d] = `%s` "),
		  IdeDebuggerQueryName(reason), nn, wrsp->getResponse(nn).c_str() );
#endif
  
  
  //12-23 we should add a field in the command package to 
  //see if this should happen, for now we'll just set it.
  //if ( wrsp->getwalk() )
  if(get_status() != EVM_TargetSegVError)
      doc->walkCompleted(); //126655 tell the debugdoc to cancel the waiting dialog

  switch ( reason )
    {    
      // dnext known responses (2 lines) :
      // n "text for source line"
      // d1.3> 
      // [CMD] dnext -- when the target thread has been restarted and has a new number
      // [USER] dnext: Couldn't find designated thread
      //  d1.3>
      // [CMD] dnext
      // [USER] Can't find the source for thread 1.3, at address 0x0039c815
    case IDQ_set_nexti : // next instruction in program -- we'll do the same thing for now
    case IDQ_set_next :  // next line in program
      
      // dstep responses (2 lines) :
      // n "text for source line"
      // d1.3> 
      // [CMD] dstep
      // [USER] dstep: Couldn't find designated thread
      // d1.3> 
    case IDQ_set_stepi : // stepi into function -- we'll do the same thing for now...
    case IDQ_set_step :  // step into function      
    case IDQ_set_finish : // finish with function
    case IDQ_set_until : // 126006
    case IDQ_set_pc : // 126217 UTL TestTool move the execution pointer
    case IDQ_set_execout :
      //
      // all of the above commands executed some user code. Now refresh the user displays
      doc->DebuggerRefreshUserState();
      break;
      // dhalt responses (1 line) :
      // d1.3> , 123340 now threadstr + "> "
      // ( or d1.3> blah blah blah, need more info to characterize ) 
      // response ( 2 lines )
      // Thread 1.4 stopped: Stop Signal
      // d1.3> 
    case IDQ_set_stop: // "dhalt"
    case IDQ_set_cont :  // dgo
    case IDQ_set_stack_up :
    case IDQ_set_stack_down  :
    case IDQ_save_breakpoints :   // save breakpoints, no further processing required
      break;
      
    case IDQ_restore_breakpoints : //1-19 restore enables after a reset operation
    case IDQ_enable_breakpoint :  // enable a breakpoint
    case IDQ_disable_breakpoint : // disable a breakpoint
    case IDQ_cmd_breakpoints :    // cmd breakpoints, no further processing required 125069 
    case IDQ_load_breakpoints :   //125933  
    case IDQ_delete_breakpoint :  // delete a breakpoint
    case IDQ_sync_breakpoints:    // take the set of breakpoints defined in TV and 
    case IDQ_install_breakpoint : // ie breakpoint overlay when debugger starts
      {
	//1-6 force daction sync
	std::shared_ptr<CommandPackage> cmd = get_controller()->getBreakpoints();   
	if ( cmd ) doc->pushCommand ( cmd );  // boom.
      }
      break;
     
     case IDQ_add_breakpoint :
      {
	// issued as : dbreak /vobs/ui/ide_wx/unit_test/IDETestLib.cpp#21
	// Successful response (2 lines) :
	// n  ( where n is the handle it is assigned, 1-???? )
	// d1.3>
	// bad response (2 lines)... when source file is in dll that isnt loaded yet or file isnt in executable
	// dbreak /vobs/ui/ide_wx/unit_test/IDETestLib.cpp#27
	// dbreak: Failed, creating a breakpoint in process 1
	// d1.3>  
	// badish response  (2 lines):
	// dbreak: There is already an action point in process 1 at this location
	// d1.3> 
	// good reaction 126006 ...
	// dbreak __cxa_throw  -t
	// 1
	// d1.3> 
	if (wrsp->numLines() > 1 ) 
	  {
	    // check to make sure the 2 lines are :
	    
	    // 125451
	    // from the [CMD] dbreak /u/vgreene/EVA/unison/function1.cpp#88 -t
	    // gets this message packet here... no indication of which dbreak it refers to, grrrrr 
	    // `dbreak: There is already an action point in process 1 at this location`
	    // `d1.3> `
	    if ( wrsp->getResponse(0).Find("already") != wxNOT_FOUND ) // found "There is already an action..."
	      {
		// relay this to the caller by an abby-normal status 125451
		wxLogMessage( wxT("Can not set breakpoint, no source at line or there is already a breakpoint that services that line.") );
		if (frame)
		  {
		    frame->UnisonStatusText("Can not set breakpoint, no source at line." );
		    wxBell();
		  }
		//12-15 debug doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_DEL ); // and push out the changes
		// nope, that doesnt work, we'll have to see if it can get a handle from the debugger :(
		// isok = DFUNC_FAIL; // if we set this, it forces a retry loop
	      }
	    // 2 line response ... when source file is in dll that isnt loaded yet or 
	    // file isnt in executable, the user should be informed.
	    // dbreak /vobs/ui/ide_wx/unit_test/IDETestLib.cpp#27
	    // dbreak: Failed, creating a breakpoint in process 1
	    // d1.3>  
	    else if ( wrsp->getResponse(0).Find("Failed") != wxNOT_FOUND )
	      {
		wxLogMessage( wxT("Can not set breakpoint, Source not compiled with debug.") );
		if (frame)
		  {
		    // sob->SetStatusText( wrsp->getResponse(1).AfterFirst(':') );
		    frame->UnisonStatusText("Can not set breakpoint, Source not compiled with debug." );
		    wxBell();
		  }
		//12-15 debug 	    doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_DEL ); // and push out the changes
		// isok = DFUNC_FAIL;// if we set this, it forces a retry loop  
	      }
	    // is this when we crashed our exec thread and started a new thread??
	    //0= "No matching breakpoints were found" 
	    //1= "d1.3>", 123340 now threadstr + "> "
	  }
	
	if (isok == DFUNC_SUCCESS )
	  {
	    //1-6 force daction sync
	    std::shared_ptr<CommandPackage> cmd = get_controller()->getBreakpoints();   
	    if ( cmd ) doc->pushCommand ( cmd );  // boom.
 	  }     
      }
      break;
      
    case IDQ_get_breakpoints: // number of defined breakpoints  == number varies
      {
	if ( internal_debug() > 0)
	  wxLogMessage( wxT("tvProcI::handleResponse(%s) entry"), IdeDebuggerQueryName(reason) ); 
	
	//1-5
	debuggerBreakpoints *brkii = doc->GetBrkii(); //1-5
	if ( wrsp && brkii )
	  {
	    brkii->Zap(EVDB_ALL); // clear the database
	    //1-13 brkii->AddMagicFunction ( "__cxa_throw" ); // hack one for now
	    brkii->AddMagicFunction ( "evNotifyServerEvent" ); // does this need to be done 3-31

	    //0th line (if good) == [USER] 
	    for (nn=1; nn<wrsp->numLines(); nn++)
	      {
		int count = 0;
		wxString f_handle, f_file, f_ena, f_condition; // per line info
		wxString myline = wrsp->getResponse(nn);
		wxArrayString tokens; 
		wxStringTokenizer tkz( myline, wxT(" \n"));
		while ( tkz.HasMoreTokens() ) // collect all the tokens at one time
		  {
		    tokens.Add(tkz.GetNextToken());
		    count++;
		  }
		
		if ( count > 0 ) f_handle = tokens[0];
		if ( count > 1 ) f_file = tokens[1];
		if ( count > 2 ) f_ena = tokens[2];
		if ( count > 2 ) // append the rest into the condition?
		  {
		    int nc = 0; 
		    for ( nc=3; nc<count; nc++) // dont know what it will be, but append it...
		      f_condition.Append ( tokens[nc] ); 
		  }
		brkii->AddBreakpoint ( f_handle, wxEmptyString, f_file, f_ena, f_condition ); 
	      }
	    doc->GetBrkTable()->Rebuild(); 
	    
	    doc->UpdateAllViews( NULL, (wxObject*)exVIEW_REASON_BRK_ANY ); // and push out the changes
	    doc->UpdateDocuments(); // push out doc breakpoint markers

	    if ( internal_debug() > 64 )
	      brkii->DebugDump();
	  }
      }
      break;
      
    
      // [CMD] TV::thread get 1.3 state_values
      // [USER] Breakpoint Error Kernel Nonexistent Running Loose Stopped Watchpoint {In Breakpoint} {In Watchpoint}
      // [CMD] TV::thread get 1.33 state
      // [USER] get: Can't find thread 1.33
      // d1.3> 
      // [CMD] TV::thread get 1.3 state
      // [USER] Breakpoint
      // d1.3> 
    case IDQ_exec_thread_state : // gets the complete (active) stack == number varries
      {
 	if (wrsp)
	  { 
	    isok = DFUNC_SUCCESS;
	    
 	    if ( internal_debug() > 0)
	      wxLogMessage( wxT("tvProcI::handleResponse(%s) has %d lines `%s`"),
			    IdeDebuggerQueryName(reason), wrsp->numLines(), wrsp->getResponse(0).c_str() ); 
 	    
	    if ( wrsp->getResponse(0).Find("Can't") != wxNOT_FOUND )
	      {
            set_debugger_status ( EVM_DebuggerTargetError );
		wxLogMessage( wxT("tvProcI::handleResponse(%s) error line = `%s`"),
			      IdeDebuggerQueryName(reason), wrsp->getResponse(0).c_str() ); 
		// error cant find thread! need to go looking for the exec thread ? 
		isok = DFUNC_FAIL; // we have a problem ...
	      }
	    else if ( wrsp->getResponse(0).Find("Running") != wxNOT_FOUND ) // Running response
	      {
		set_debugger_status ( EVM_DebuggerTargetRunning );
		doc->walkCompleted(); //126655
	      }
	    else if ( wrsp->getResponse(0).Find("Stopped") != wxNOT_FOUND ) // Stopped response
	      {
		set_debugger_status ( EVM_DebuggerTargetStopped );
		//Demo 1 Requirement - When the debugger stops at a breakpoint, the TestTool 
		//should pop to the top and the tab containing the editor showing the file 
		//containing the breakpoint should be made the active tab. 125418
		// later we should make this configurable...
		if (frame) frame->RaiseWindow(); 
	      }
	    else if (wrsp->getResponse(0).Find("Breakpoint") != wxNOT_FOUND ) //breakpoint response
	      {
		set_debugger_status ( EVM_DebuggerTargetStopped );
    //Demo 1 Requirement - When the debugger stops at a breakpoint, the TestTool 
		//should pop to the top and the tab containing the editor showing the file 
		//containing the breakpoint should be made the active tab. 125418
		// later we should make this configurable...
		if (frame) frame->RaiseWindow(); 
 	      }
	    else if ( wrsp->getResponse(0).Find("Error") != wxNOT_FOUND ) // error response
	      {
		doc->walkCompleted(); //126655

		if (frame) frame->RaiseWindow();
	      }
	    else  // something unexpected has happened, handle it-ish 1-14-09 VG
	      {
        set_debugger_status ( EVM_DebuggerTargetError );
		//Demo 1 Requirement - When the debugger stops at a breakpoint, the TestTool 
		//should pop to the top and the tab containing the editor showing the file 
		//containing the breakpoint should be made the active tab. 125418
		if (frame) frame->RaiseWindow(); 
		// later we should make this configurable...
		wxLogMessage( wxT("tvProcI::handleResponse(%s) other"), IdeDebuggerQueryName(reason)  ); 
		isok = DFUNC_FAIL; //12-15 stop the system....
            
	      }
	  }
      }
      break;
      
    case IDQ_set_where : // where are we  gets the stack         
      {
	if ( internal_debug() > 0 )
	  wxLogMessage( wxT( "tvProcI::handleResponse(%s) entry has %d lines, status = %s"),
			IdeDebuggerQueryName(reason),wrsp->numLines(),
			IdeDebuggerStateName(get_status() ) );
	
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
 	    if ( wrsp && stack )
	      { 
 		
		stack->Zap(); // clear out the stack database
		
		// [CMD] dwhere
		// [USER] dwhere: Process 1 not found
		// d1.3> 
		if ( wrsp->numLines() == 1 ) 
		  {  
		    if ( wrsp->getResponse(0).Find("dwhere") != wxNOT_FOUND ) // does it say this???
		      {
			if ( internal_debug() > 0)
			  wxLogMessage( wxT( "tvProcI::handleResponse(%s) Process 1 not found - seek it "),
					IdeDebuggerQueryName(reason) );
			isok = DFUNC_FAIL; // we have a problem, clean it up at a higher level
		      }
		  }
		else
		  {
		    for (nn=0; nn< wrsp->numLines(); nn++)
		      {
			// has base form:
			// ?  "0-n" "funcname" "PC=0xXXXXXXXX," "FP=0xXXXXXXXX" "[pathname#linenum]"
			// 1st char can be ">" or "=" or nothing (or "d" for the terminal, or alpha if error? )
			// Or can be the "d1.3>"
			
			// db wants  "Level","Current","Address","Function","File","Line","Results"
			int count = 0, funci=0, pci=0;
			wxString myfunc, myline = wrsp->getResponse(nn);
			wxArrayString tokens; // single pass tokenize 127339
			wxStringTokenizer tkz( myline, wxT(" \n"));
			while ( tkz.HasMoreTokens() )
			  {
			    tokens.Add(tkz.GetNextToken());
			    count++;
			  }
			
			if ( internal_debug() > 32) //for debug, write out the tokens
			  {
			    for ( count = 0; count < tokens.GetCount(); count++ )
			      {
				wxLogMessage( wxT("tvProcI::handleResponse(%s) report line[%d] token[%d]=`%s`" ),
					      IdeDebuggerQueryName(reason), nn, count, tokens[count].c_str() );
			      }
			  }
			
			// token[0] can be
			// d1.<> or dn.x>  = the end of the stack trace
			// >  = frame 0 pointer
			// =  = frame non-0 pointer
			// number = stack frame number
			// ??? = error message of some sort?
			count = 0;
			
			if (tokens[count].Find("1.<>") != wxNOT_FOUND
			    || tokens[count].Find( threadstr + ">") != wxNOT_FOUND ) // these are terminal lines
			  {                                             // indicating the stack is completed
			    continue; //1-13 mylene solution
			  }
			else if ( tokens[count].GetChar(0) == '>' || tokens[0].GetChar(0) == '=' )
			  // If the 1st token is a '>' then it the frame 0 pointer or
			  // if its a '=' then its a non frame 0 frame pointer
			  {
			    stack->SetCurrentFrame ( stack->GetCurrentThread(), nn );
			    stack->AddString ( stack->GetCurrentThread(), nn, IDE_STACK_CURRENT, ">" );
			    count++; // go to next token
			  }
			else if ( nn == 0 && !isdigit( tokens[count].GetChar(0) ) ) //else some error
			  {   // we got an error message of some sort...
			    wxLogMessage( wxT("tvProcI::handleResponse(%s) failed token[%d] `%s` check"),
					  IdeDebuggerQueryName(reason), count, tokens[count].c_str() );
			    isok = DFUNC_FAIL; // we have a problem ....
			  }
			
			// and process the other tokens
			
			// what kind of token do we have ??? the choices are
			// a number = stack level
			// then string(s) = function name composite
			// then PC=HEX = program counter
			// then FP=HEX = function pointer
			// then [string] = file(#line) location
			if (count < tokens.GetCount())
			  {
			    // add stack level
			    stack->AddString ( stack->GetCurrentThread(), nn, IDE_STACK_LEVEL, tokens[count] );
			    count ++;
			    
			    for ( pci = count; pci < tokens.GetCount(); pci++ ) // find token that has PC=HEX
			      if ( tokens[pci].BeforeFirst('=').Cmp ("PC") == 0 ) break;
			    
			    // encode function name between count and pci...
			    for ( funci = count; funci < pci; funci++ ) // make the function name
			      myfunc.Append ( tokens[funci] );
			    stack->AddString ( stack->GetCurrentThread(), nn, IDE_STACK_FUNCTION, myfunc );
			    
			    wxString pc = tokens[pci]; //PC, send it to db[2]
			    if ( !pc.IsEmpty())
			      {
				pc = pc.AfterFirst('=');
				pc = pc.RemoveLast();
			      }
			    stack->AddString ( stack->GetCurrentThread(), nn, IDE_STACK_ADDRESS, pc );
			    
			    if (pci+1< tokens.GetCount())
			      {
				wxString fp = tokens[pci+1]; //  got FP, send it to db[?]
				if ( !fp.IsEmpty())
				  {
				    fp = fp.AfterFirst('=');
				    fp = fp.RemoveLast();
				  }
				stack->AddString ( stack->GetCurrentThread(), nn, IDE_STACK_FUNCADDR, fp );
				if (pci+2< tokens.GetCount())
				  {
				    // got pathname[#linenum] , send it to db[4],[5]
				    wxString f1 = tokens[pci+2]; // string before # is the file name
				    if ( !f1.IsEmpty())
				      {
					f1 = f1.BeforeFirst('#');
					if ( f1.Cmp(tokens[pci+2]) == 0 ) // they are equal, there is no #
					  {
					    f1 = f1.AfterFirst('['); // remove "["
					    f1 = f1.RemoveLast();   // remove "]"
					    stack->AddString ( stack->GetCurrentThread(), nn, IDE_STACK_FILE, f1 );
					  }
					else // is file and line number
					  {
					    f1 = f1.AfterFirst('['); // remove "["
					    stack->AddString ( stack->GetCurrentThread(), nn, IDE_STACK_FILE, f1 );
					    wxString l1 = tokens[pci+2];  // string after # is line number
					    l1 = l1.AfterFirst('#');
					    l1 = l1.RemoveLast();   // remove ]
					    stack->AddString ( stack->GetCurrentThread(), nn, IDE_STACK_LINE, l1 );
					  }
				      }
				  }
			      }
			  }
		      }
		  }
 		wxString throwreport;
		if ( stack->ThrowCheck ( throwreport ) )  //2-11 capture throw info
		  {
		    if (frame) frame->UnisonStatusText ( "A throw was issued, check the console for more information",USTATUS_FOREVER );
		    wxLogMessage( wxString::Format("\nThrow stack generated at %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() )  );
		    wxLogMessage( throwreport );
 		  }
 		// update stack table here instead of in OnUpdate() 1-7-09 VG
 		doc->GetStkTable()->Rebuild(); 
		
		if ( isok == DFUNC_SUCCESS)
		  {
		    // find the current stack frame 
		    if ( get_status() == EVM_DebuggerTargetRunning ) // remove pointer
		      {
			doc->SetCurrentDebugPosition ( "", -1, false ); // fyi genuis, this is never called... check in IDQ_get_status
		      }
		    else
		      {
			stop_suspend(); //12-18 stop going into suspend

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
				    const char *filename = stack->GetStr ( stack->GetCurrentThread(), act_frame, IDE_STACK_FILE );
				    if (filename) 
				      {
					// and attempt to place the current position marker in the file...
					if ( evm_is_source_file(filename) ) // providing the file is source code 
					  {
					    ewDocManager *docman = doc->GetDocumentManager();
					    if (docman) 
					      docman->CreateDocument( filename, NULL, wxDOC_SILENT, line ); //SPR147611 
					  }
					// and providing that its in the docmanager
					// and make it the active tab, and ensure line is 
					// visible
					doc->SetCurrentDebugPosition ( filename, line, true );
				      }
				  }
			      }
			    else  // let downstream know that weve stopped...126006
			      doc->SetCurrentDebugPosition ( "", 0, true );
			  }
		      }
		  }
		doc->UpdateAllViews(); // and push out the changes into the stack view
	      }
	  }
      }
      break;

    case IDQ_debug_stacks :
    {
        debugStacks *stack = doc->GetStackArray();
        if ( stack )
            stack->Zap();
        set_debugger_status( EVM_TargetSegVError );
        if(sob)
        {
             sob->SetTestProgramState(EV_TP_BREAK_FAULT);
             sob->SetLockState(true);
        }
        if(doc)
        {
            doc->GetDocumentManager()->UpdateMenu();
            doc->GetDocumentManager()->UpdateToolbars();
        }
    }
    break;
    
    case IDQ_statestack : // 1-20 get the thread state and stack in one command
    {
 	if (wrsp)
	{ 
	    debugStacks *stack = doc->GetStackArray(); // get the stack database
	    isok = DFUNC_SUCCESS;
	    if ( internal_debug() > 0)
	      wxLogMessage( wxT("tvProcI::handleResponse(%s) has %d lines `%s`"),
			    IdeDebuggerQueryName(reason), wrsp->numLines(), wrsp->getResponse(0).c_str() ); 
	    
	    // --the 1st line is the thread state,
 	    if ( wrsp->getResponse(0).Find("Can't") != wxNOT_FOUND )
	    {
            set_debugger_status ( EVM_DebuggerTargetError );
    		wxLogMessage( wxT("tvProcI::handleResponse(%s) error line = `%s`"),
            IdeDebuggerQueryName(reason), wrsp->getResponse(0).c_str() ); 
    		// error cant find thread! need to go looking for the exec thread ? 
		    isok = DFUNC_FAIL; // we have a problem ...
	    }
	    else if ( wrsp->getResponse(0).Find("Running") != wxNOT_FOUND ) // Running response
	    {
    		set_debugger_status ( EVM_DebuggerTargetRunning );
    		doc->walkCompleted(); //126655
    		stack->Zap(); // clear the stack display
    		doc->GetStkTable()->Rebuild(); 
    		doc->SetCurrentDebugPosition ( "", -1, false ); // clear the current line pointer		
		    doc->UpdateAllViews();       // and push out the changes
     		if (sob) 
            {
                sob->SetDebuggerState(DBGGR_STATE_ON);
                // SPR 127885 MEM 
                // we unlock the state here so we can start showing test prog states
                sob->SetLockState(false);
            }
	    }
        else if ( get_status() == EVM_TargetSegVError )
        {
            if(fnum != tnum) 
            {
                //Error is not in exec thread
                set_debugger_status ( EVM_DebuggerTargetError);
                if (frame) frame->RaiseWindow();
                break;
            }
            if (frame) frame->RaiseWindow();
        }
	    else if ( wrsp->getResponse(0).Find("Stopped") != wxNOT_FOUND ) // Stopped response
	    {
		    set_debugger_status ( EVM_DebuggerTargetStopped );
		
		    //Demo 1 Requirement - When the debugger stops at a breakpoint, the TestTool 
	    	//should pop to the top and the tab containing the editor showing the file 
    		//containing the breakpoint should be made the active tab. 125418
    		// later we should make this configurable...
            if (frame) frame->RaiseWindow(); 
	    }
	    else if (wrsp->getResponse(0).Find("Breakpoint") != wxNOT_FOUND ) //breakpoint response
	    {
		    set_debugger_status ( EVM_DebuggerTargetStopped );
		    if (sob) 
            {
                /// There is a delay between when Totalview sees the bp and when the system sends the message.
                /// cut to the chase and fake it out here
                sob->SetTestProgramState(EV_TP_CADENCE_BREAK);
                sob->SetLockState(true);
            }
    		//Demo 1 Requirement - When the debugger stops at a breakpoint, the TestTool 
    		//should pop to the top and the tab containing the editor showing the file 
    		//containing the breakpoint should be made the active tab. 125418
    		// later we should make this configurable...
		    if (frame) frame->RaiseWindow(); 
 	    }
	    else if ( wrsp->getResponse(0).Find("Error") != wxNOT_FOUND ) // error response
	    {
		    doc->walkCompleted(); //126655
            set_debugger_status ( EVM_DebuggerTargetError);
    		if (frame) 
                frame->RaiseWindow(); 
            break;
	    }
	    else  // something unexpected has happened, handle it-ish 1-14-09 VG
	    {			     
            set_debugger_status ( EVM_DebuggerTargetError );
		    //Demo 1 Requirement - When the debugger stops at a breakpoint, the TestTool 
    		//should pop to the top and the tab containing the editor showing the file 
	    	//containing the breakpoint should be made the active tab. 125418
    		if (frame) 
                frame->RaiseWindow(); 
    		// later we should make this configurable...
    		wxLogMessage( wxT("tvProcI::handleResponse(%s) other"), IdeDebuggerQueryName(reason)  ); 
    		isok = DFUNC_FAIL; //12-15 stop the system....
	    }
	    
	    // --the remaining lines is the current stack (if not running)
  	    if ( stack )
	    {
		    stack->Zap(); // clear out the stack database
    		int row = 0;
    		for (nn=1; nn < wrsp->numLines(); nn++) // walk the lines
	        {
		        row = nn-1;
    		    // has base form:
    		    // ?  "0-n" "funcname" "PC=0xXXXXXXXX," "FP=0xXXXXXXXX" "[pathname#linenum]"
    		    // 1st char can be ">" or "=" or nothing (or "d" for the terminal, or alpha if error? )
    		    // Or can be the "d1.3>"
		    
    		    // db wants  "Level","Current","Address","Function","File","Line","Results"
    		    int count = 0, funci=0, pci=0;
    		    wxString myfunc, myline = wrsp->getResponse(nn);
    		    wxArrayString tokens; // single pass tokenize 127339
    		    wxStringTokenizer tkz( myline, wxT(" \n"));
	    	    while ( tkz.HasMoreTokens() )
		        {
        			tokens.Add(tkz.GetNextToken());
		        	count++;
		        }
		    
    		    if ( internal_debug() > 32) //for debug, write out the tokens
	 	        {
			        for ( count = 0; count < tokens.GetCount(); count++ )
                    {
        			    wxLogMessage( wxT("tvProcI::handleResponse(%s) report line[%d] token[%d]=`%s`" ),
		                IdeDebuggerQueryName(reason), nn, count, tokens[count].c_str() );
			        }
		        }
		    
		        // token[0] can be
    		    // d1.<> or dn.x>  = the end of the stack trace
    		    // >  = frame 0 pointer
    		    // =  = frame non-0 pointer
    		    // number = stack frame number
    		    // ??? = error message of some sort?
    		    count = 0;
		    
	    	    if ( tokens.GetCount() == 0 ) //2-5 error condition
		        {
			        continue; 
		        }
		        else if (tokens[count].Find("1.<>") != wxNOT_FOUND
			                || tokens[count].Find( threadstr + ">") != wxNOT_FOUND ) // these are terminal lines
    		    {   
                    // indicating the stack is completed
			        continue; //1-13 mylene solution
		        }
		        else if ( tokens[count].GetChar(0) == '>' || tokens[0].GetChar(0) == '=' )
		        // If the 1st token is a '>' then it the frame 0 pointer or
		        // if its a '=' then its a non frame 0 frame pointer
		        {
			        stack->SetCurrentFrame ( stack->GetCurrentThread(), row );
        			stack->AddString ( stack->GetCurrentThread(), row, IDE_STACK_CURRENT, ">" );
        			count++; // go to next token
		        }
		        else if ( row == 0 && !isdigit( tokens[count].GetChar(0) ) ) //else some error
		        {   // we got an error message of some sort...
			        wxLogMessage( wxT("tvProcI::handleResponse(%s) failed token[%d] `%s` check"),
				        IdeDebuggerQueryName(reason), count, tokens[count].c_str() );
        			isok = DFUNC_FAIL; // we have a problem ....
		        }
		    
    		    // and process the other tokens
    		    
    		    // what kind of token do we have ??? the choices are
    		    // a number = stack level
    		    // then string(s) = function name composite
    		    // then PC=HEX = program counter
    		    // then FP=HEX = function pointer
    		    // then [string] = file(#line) location
    		    if (count < tokens.GetCount())
	            {
    			    // add stack level
        			stack->AddString ( stack->GetCurrentThread(), row, IDE_STACK_LEVEL, tokens[count] );
        			count ++;
			
	    		    for ( pci = count; pci < tokens.GetCount(); pci++ ) // find token that has PC=HEX
			            if ( tokens[pci].BeforeFirst('=').Cmp ("PC") == 0 ) break;
			
			        // encode function name between count and pci...
        			for ( funci = count; funci < pci; funci++ ) // make the function name
			            myfunc.Append ( tokens[funci] );
			        stack->AddString ( stack->GetCurrentThread(), row, IDE_STACK_FUNCTION, myfunc );
			
        			wxString pc = tokens.size() > pci? tokens[pci]:""; //PC, send it to db[2]
			        if ( !pc.IsEmpty())
        		    {
			            pc = pc.AfterFirst('=');
        			    pc = pc.RemoveLast();
		            }
			        stack->AddString ( stack->GetCurrentThread(), row, IDE_STACK_ADDRESS, pc );
			
        			if (pci+1< tokens.GetCount())
		            {
        			    wxString fp = tokens[pci+1]; //  got FP, send it to db[?]
			            if ( !fp.IsEmpty())
			            {
            				fp = fp.AfterFirst('=');
				            fp = fp.RemoveLast();
			            }
			            stack->AddString ( stack->GetCurrentThread(), row, IDE_STACK_FUNCADDR, fp );
			            if (pci+2< tokens.GetCount())
			            {
				            // got pathname[#linenum] , send it to db[4],[5]
				            wxString f1 = tokens[pci+2]; // string before # is the file name
				            if ( !f1.IsEmpty())
				            {
				                f1 = f1.BeforeFirst('#');
            				    if ( f1.Cmp(tokens[pci+2]) == 0 ) // they are equal, there is no #
			        	        {
                					f1 = f1.AfterFirst('['); // remove "["
                					f1 = f1.RemoveLast();   // remove "]"
                					stack->AddString ( stack->GetCurrentThread(), row, IDE_STACK_FILE, f1 );
             			        }
				                else // is file and line number
				                {
                					f1 = f1.AfterFirst('['); // remove "["
                					stack->AddString ( stack->GetCurrentThread(), row, IDE_STACK_FILE, f1 );
                                    wxString l1 = tokens[pci+2];  // string after # is line number
                					l1 = l1.AfterFirst('#');
                					l1 = l1.RemoveLast();   // remove ]
	                				stack->AddString ( stack->GetCurrentThread(), row, IDE_STACK_LINE, l1 );
    				            }
				            }
                        }
                    }
                }
		    }
	    }
	    wxString throwreport;
	    if ( stack->ThrowCheck ( throwreport ) )  //2-11 capture throw info
	    {
		    if (frame) 
                frame->UnisonStatusText ( "A throw was issued, check the console for more information",USTATUS_FOREVER );
     		wxLogMessage( wxString::Format("\nThrow stack generated at %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() )  );
 		    wxLogMessage( throwreport );
 	    }
 	    // update stack table here instead of in OnUpdate() 1-7-09 VG
    	doc->GetStkTable()->Rebuild(); 
	    
	    if ( isok == DFUNC_SUCCESS)
	    {
  		    // find the current stack frame 
    		if ( get_status() == EVM_DebuggerTargetRunning ) // remove pointer
            {
		        doc->SetCurrentDebugPosition ( "", -1, false ); // fyi genuis, this is never called... check in IDQ_get_status
		    }
            else if ( get_status() == EVM_TargetSegVError )
            {
                stop_suspend();
                int act_frame = stack->GetCurrentFrame ( stack->GetCurrentThread() );
                if ( act_frame > -1 )
                {
                    bool found = false;
                    for(; act_frame < stack->NumRows(stack->GetCurrentThread()) && !found; ++act_frame)
                    {
                        const std::string linenum = stack->GetStr ( stack->GetCurrentThread(), act_frame, IDE_STACK_LINE )?:"";
                        if (!linenum.empty())
                        {
                            int line = atoi( linenum.c_str() );
                            if ( line > 0 )
                            {
                                const char *filename = stack->GetStr ( stack->GetCurrentThread(), act_frame, IDE_STACK_FILE );
                                if (filename)
                                {
                                    if ( evm_is_source_file(filename) ) // providing the file is source code 
                                    {
                                        ewDocManager *docman = doc->GetDocumentManager();
                                        if (docman)
                                            docman->CreateDocument( filename, NULL, wxDOC_SILENT, line );
                                        doc->SetCurrentDebugPosition ( filename, line, true );
                                        found = true;
                                    }
                                }
                            }
                        }
                    }
                    if ( found ) setDup(doc, --act_frame);
                    else doc->SetCurrentDebugPosition ( "", 0, true );
                }
            }
    		else
            {
		        stop_suspend(); //12-18 stop going into suspend
		    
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
        				    const char *filename = stack->GetStr ( stack->GetCurrentThread(), act_frame, IDE_STACK_FILE );
         				    if (filename) 
        				    {
        				        // and attempt to place the current position marker in the file...
            				    if ( evm_is_source_file(filename) ) // providing the file is source code 
            				    {
            					    ewDocManager *docman = doc->GetDocumentManager();
            					    if (docman) 
            					        docman->CreateDocument( filename, NULL, wxDOC_SILENT, line ); // SPR147611
            				    }
            				    // and providing that its in the docmanager
            				    // and make it the active tab, and ensure line is 
            				    // visible
            				    doc->SetCurrentDebugPosition ( filename, line, true );
                                if(sob)
                                {
                                      /// There is a delay between when Totalview sees the bp and when the system sends the message.
                                      /// cut to the chase and fake it out here
                                      sob->SetTestProgramState(EV_TP_CADENCE_BREAK);
                                      sob->SetLockState(true);
                                }
                            }
    			        }
			        }
	    		    else  // let downstream know that weve stopped...126006
		    	        doc->SetCurrentDebugPosition ( "", 0, true );
		        }
		    }
	    }
	    doc->UpdateAllViews(); // and push out the changes into the stack view
	  }
      }
      break;

      // 126655 - we've issued the ufocus <tid> command, and we need to
      // grab the result to feed back to the system, re:
      // [CMD] ufocus 3939814304
      // [USER] d1.3  << grab this and parse.
      // d1.3> 
    case IDQ_custom_focus :
      {
 	if (wrsp)
	  { 
	    if ( internal_debug() > 0) //1-15
	      wxLogMessage(wxT("tvProcI::handleResponse(%s) %d gets %s "),
			   IdeDebuggerQueryName(reason), wrsp->numLines(), 
			   wrsp->numLines() > 0 ? wrsp->getResponse(0).c_str(): "blah" );
	    
	    if ( wrsp->numLines() > 0 )	 
	      {
		wxString theline = wrsp->getResponse( 0 );
		wxString tstr = theline.AfterLast('.');
		tnum = atoi( tstr.c_str() );
		doc->SetActiveThread ( theline );  // update the debug doc
	      } 
	  }
      }
      break;
      
    case IDQ_set_sync : // sync command grrrr
      {
	if (wrsp)
	  { 
	    // expecting "d1.3>" or "d1.<>"
	    if (wrsp->numLines() == 1 ) // so far, so good
	      {
		wxString myline = wrsp->getResponse(0);
		wxStringTokenizer tkz( myline, wxT(" \n"));
		while ( tkz.HasMoreTokens() )
		  {
		    wxString token = tkz.GetNextToken(); 
		    
		    if (token.Find("1.<>") != wxNOT_FOUND 
			|| token.Find(threadstr+">") != wxNOT_FOUND ) // could be a terminal line
		      {
			// keep the status status quo...
		      }
		    else // we got something else ...
		      {
//1-15  wxLogMessage( wxT("tvProcI::handleResponse(%s) failed d1.3> check as `%s`"), 
// IdeDebuggerQueryName(reason), wrsp->getResponse(0).c_str() ); 
			isok = DFUNC_FAIL; // we have a problem ....  
		      }
		  }
	      }
	    else // its spewing! take action to figure out why 
	      {
//1-15  wxLogMessage( wxT("tvProcI::handleResponse(%s) failed line num check %d vs 1"),
// IdeDebuggerQueryName(reason), wrsp->numLines() ); 
		isok = DFUNC_FAIL; // we have a problem ....  
	      }
	  }
      }
      break; 
      
    case IDQ_lib_workaround: 
      {
	wxLogMessage( wxT("IDQ_lib_workaround response at %s"), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
      }
      break;

    case IDQ_attach_utlrt:  // we completed attaching...
      {
	bool attach_passed = true;
	if (wrsp->numLines() > 0 )
	  {
	    if( wrsp->getResponse(0).Find("Couldn't attach to pid") != wxNOT_FOUND )
	      {
		attach_passed = false;
 	      }
	  }
	
	if (attach_passed)
	  {

	    if (sob)
	      {
		wxLogMessage( wxT("the debugger is ready at %s"), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
		sob->SetValue (0); // stop pulsing
	      }
	    SetAttachState( DATTACH_STATE7 );
	    set_debugger_status (EVM_DebuggerTargetStopped ); //12-23
	    doc->walkCompleted(); //126655 let the debug doc know we reached the destination code
	    doc->DebuggerIsReady();	// called when the debugger finishes setting up 124506 VG 
	    if (frame) frame->UnisonStatusText ( "Debugger Ready." );
	  }
	else //4-8-2010 stop the madness, shut it down?
	  {
	    SetAttachState( DATTACH_STATE7 );
	    set_debugger_status ( EVM_DebuggerTargetError ); //12-23
	    sob->SetValue (0); // stop pulsing
	    //kill_debugger(); //doc->DisengageDebugger(); //hamma time.
	    wxLogMessage( wxT("Can not attach the debugger is another debugger already in use?") );
	    if (frame)
	      {
		frame->Enable();
		frame->UnisonStatusText("Can not attach the debugger is another debugger already in use?", USTATUS_FOREVER );
		wxBell();
	      }
	  }
      }
      break;
      
  case IDQ_set_dasvget :
      {
          if (wrsp->getResponse(0).Find("Aborted") != wxNOT_FOUND ) // command failed
	    {
              DARequestQueue::DeleteResponse (wrsp->getUserHook()); // cancel it from the response queue
	      if ( internal_debug() > 0)
		wxLogMessage( wxT( "tvProcI::handleResponse() IDQ_set_dasvget aborted") );
     	    }

          if ( internal_debug() > 0)
          {
              wxLogMessage( wxT( "%s  tvProcI::handleResponse(%s) gas=%d, print debug,  %d lines."),
                            wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
                            IdeDebuggerQueryName(reason),
                            GetAttachState(), wrsp->numLines() );
              for ( nn=0; nn<wrsp->numLines(); nn++)
                  wxLogMessage( wxT( "      (%s) line[%d] = `%s` "),
                                IdeDebuggerQueryName(reason), nn, wrsp->getResponse(nn).c_str() );
          }
      }
      break;

  case IDQ_set_print :
      { // here we need to examine what was returned to see if it is SV-centric
	if ( internal_debug() > 0)
	  {
	    wxLogMessage( wxT( "%s  tvProcI::handleResponse(%s) gas=%d, print debug,  %d lines."),
			  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
			  IdeDebuggerQueryName(reason),
			  GetAttachState(), wrsp->numLines() );
	    for ( nn=0; nn<wrsp->numLines(); nn++)
	      wxLogMessage( wxT( "      (%s) line[%d] = `%s` "),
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
	    if ( !wrsp->getResponse(0).IsEmpty() ) // 125451 fix ide crash
	      prospectName = wrsp->getResponse(0).BeforeFirst('=');
	    
 	    int nn=0, hd_line = 0;
	    bool is_global_var = false;
	    bool is_user_base_class = false;

	    for ( nn=0; nn< wrsp->numLines(); nn++) // scan the response for SV content
	      {
		if ( wrsp->getResponse(nn).Find("HD = ") != wxNOT_FOUND && hd_line == 0 ) // Found an HD
		  hd_line = nn; // capture only the 1st HD line 
		if (( is_global_var == false) && (wrsp->getResponse(nn).Find("BaseGlobalVar =") != wxNOT_FOUND ))
                  is_global_var = true;
		if (( is_user_base_class == false) && (wrsp->getResponse(nn).Find("UserBaseClass") != wxNOT_FOUND )) // User is overriding UserBaseClass
                  is_user_base_class = true;
	      }
	    
	    if ( internal_debug() > 0)
	      wxLogMessage( wxT( "      (%s)1 prospect %s HD line = %d %s"),
			    IdeDebuggerQueryName(reason), prospectName.c_str(), hd_line, is_global_var ? "(global var)" : "" );
	    
	    if ( hd_line > 0 ) // do SV print processing
	      {
		if ( wrsp->getResponse(hd_line).Find("HD = 0") == wxNOT_FOUND  // HD = 0 means no context
		     || ( hd_line != 1 ) )                                     // only 1 HD (iterator) not handled
		  {
 		    // clean up name, trimming spaces from both sides
		    prospectName.Trim(false); // Removes spaces from the left
		    prospectName.Trim(true); // Removes spaces from the right

                    // Moved to extern "C" methods with no user header definitions 2-24-09 Sean Hunter
                    // The following uses an extern "C" function so that libvars.so doesn't need to be compiled debug
                    wxString BasicVarToolTip = "\"(\\$string)*((\\$char*)UTL_SvGuiToolTip(&" + prospectName;
		    if ( is_global_var )
   		       BasicVarToolTip += ".Var.HD))\"";
		    else if ( is_user_base_class )
   		       BasicVarToolTip = prospectName + ".GetTextPrivate()"; // Fetch the private get text method from UserBaseClass 138353 RM
		    else
   		       BasicVarToolTip += ".HD))\""; 
 		    debuggerController *ctrl = get_controller(); 

		      // The following uses an extern "C" function so that libvars.so doesn't need to be compiled debug
		      wxString BasicVarDisplay = "\"&" + prospectName + "\"";
		    if (ctrl)                                  // issue new dprint to
		      //    ctrl->printVariable ( BasicVarDisplay ); // chain the command get sv handle
		    {
		      //1-7 get print back online
		      std::shared_ptr<CommandPackage> cmd = ctrl->printVariable(BasicVarDisplay ); 
		      if ( cmd ) doc->pushCommand ( cmd );
		    }
		    if (ctrl)                                  // issue new dprint to
		      //  ctrl->printVariable ( BasicVarToolTip ); // chanin the command get tooltip string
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
		
		//@HELP this functionality should be done by the dprint command failing...
		// 12-17 moved here to p1 
		// if lines > 1, and has "Error" on both lines, do nothing
		if ( wrsp->numLines() > 1 ) // possible error
		  { 
		    if ( wrsp->getResponse(0).Find("Error") != wxNOT_FOUND )
		      {
			if ( wrsp->getResponse(1).Find("Error") != wxNOT_FOUND ) 
			  {
			    do_display = false; // bail without doing any further processing
			  }
		      }
		  }
	      }
	    
	    if ( internal_debug() > 0)
	      wxLogMessage( wxT( "      (%s)2 prospect %s HD line = %d, do_display = %s "),
			    IdeDebuggerQueryName(reason), prospectName.c_str(), hd_line, do_display?"T":"F" );
	    
	    // if ( wrsp->numLines() == 2 && wrsp->getResponse(0).Find("UTL_SvGuiDisplay") != wxNOT_FOUND )  // handle SV 
 	    if ( prospectName.Find("&") != wxNOT_FOUND && wrsp->getResponse(0).Find(prospectName + "= 0x") != wxNOT_FOUND )  // handle SV tooltip 
	      { // may be a request to view a structured variable
		
		if ( internal_debug() > 0)
		  wxLogMessage( wxT( "      (%s)2 prospect %s found UTL_SvGuiDisplay, take it apart "),
				IdeDebuggerQueryName(reason), prospectName.c_str() );
		
		wxString magic_sv_number = wrsp->getResponse(0).AfterFirst ('=' );
		magic_sv_number = magic_sv_number.BeforeFirst('-' );
                // 64-bit value for later 64-bit pointers
                long long unsigned unsignedVal = 0;
                sscanf(magic_sv_number.c_str(), "%Lx",&unsignedVal);
                UTL::BasicVar * ptr = (UTL::BasicVar*)unsignedVal;
		
		if ( ptr ) // its not initialized -- do nothing else
		  {
		    wxString svnamex = prospectName;
		    svnamex = svnamex.AfterLast('(');
		    svnamex = svnamex.AfterFirst('&');
		    svnamex = svnamex.BeforeFirst('.'); // clean off the stuff...
		    SetSvPtr ( ptr, svnamex ); 
		    
		    if ( internal_debug() > 0)
		      wxLogMessage( wxT( "IDQ_set_print %s, push 2nd serviceloop at %s"),
				    svnamex.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

		    std::shared_ptr<CommandPackage> cmd = get_controller()->start_service_loop(); 
		    doc->pushCommand ( cmd );  // issue command 

 		  }
		do_display = false; // bail without doing any further processing
	      }
	  }
	
	if ( internal_debug() > 0)
	  wxLogMessage( wxT( "      (%s)3 do_display = %s of %d lines "),
			IdeDebuggerQueryName(reason),  do_display?"T":"F", wrsp->numLines() );
	
	wxString tipString; // the tip string
	if (do_display)
	  {
      if (wrsp->getResponse(0).Find("dprint: Command timed out") != wxNOT_FOUND)
      {
        tipString = "Variable '" + cmd.getArgs() + "' too large to display.";
      }
 	    else if ( wrsp->numLines()-1 > TIP_LINE_LIMIT ) // limit the number of lines to stuff into a tooltip 125451
	      {
		wxLogMessage( wxT("tvProcI::handleResponse() tooltip string has %d lines, limit is %d "),
			      wrsp->numLines(), TIP_LINE_LIMIT );
		
		for (nn=0; nn<wrsp->numLines()-1; nn++) // always has a d1.3> on last line...
		  {
		    if ( nn < TIP_LINE_LIMIT/2 ) 
		      {
			tipString = tipString.Append( wrsp->getResponse(nn) );
			tipString = tipString.Append( "\n" );
		      }
		    else if ( nn == TIP_LINE_LIMIT/2 )
		      {
			tipString = tipString.Append( " ...\n"); // here's youre data...
		      }
		    else if ( nn > wrsp->numLines() - (TIP_LINE_LIMIT/2) )
		      {
			tipString = tipString.Append( wrsp->getResponse(nn) );
			tipString = tipString.Append( "\n" );
		      }
		    // else if (nn < wrsp->numLines()-2 ) 
		    //  tipString = tipString.Append( "\n" ); // does this make the tooltip better? yes.
		  }
	      }
	    else  // just get the string(s)
	      {
		if ( internal_debug() > 0)
		  wxLogMessage( wxT("      compose tooltip string from lines %d to %d"),
				0, wrsp->numLines() );
		for (nn=0; nn<wrsp->numLines(); nn++) // always has a d1.3> on last line...
		  {
		    tipString = tipString.Append( wrsp->getResponse(nn) );
		    if (nn<wrsp->numLines()-1) 
		      tipString = tipString.Append( "\n" ); // does this make the tooltip better? yes.
		  }
 	      } 
	    
	    if ( internal_debug() > 0)
	      wxLogMessage( wxT("tvProcI::handleResponse() send tooltip string = `%s`"),
			    tipString.c_str() );
	    
	    doc->PushDebugTip( tipString ); // push it to the stc, if !do_display it gets turned off
	    doc->StartSuspendCount(IDQ_set_print);  //126655 suspend after a pod viewing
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
	//1-15 doc->UpdateAllViews(); // and push out the changes into the stack view
	std::shared_ptr<CommandPackage> cmd = get_controller()->getBreakpoints();   
	if ( cmd ) doc->pushCommand ( cmd );  // boom.
       } 
      break;
      
    case IDQ_set_reset : // 137088 new reset model
      {
	doc->UpdateAllViews(); // and push out the changes into the stack view
      } 
      break;

      
    case IDQ_stepoff_install:
      {
        //4-07-2010 the response for the LTXC::runpoint <funcname>
	// tvcli command is the breakpoint handle. Get this,
	// convert it to an int ( it may be 0 ) and feed it
	// into the brkii structure.
// 	if ( wrsp->numLines() > 0)
// 	  {
// 	    long hlong = 0;
// 	    if ( wrsp->getResponse(0).ToLong(&hlong) )
// 	      {
// //   wxLogMessage(wxT("IDQ_stepoff_install runpoint handle = %d"), hlong );
// //hmmm we cant directly encode this handle :(
// // 		debuggerBreakpoints *brkii = m_parent->GetBrkii();
// // 		if (brkii)
// // 		  {
// // 		     brkii->GetMagicHandles(); //3-5 128376
// // 		  }
// 	      }
// 	  }
      }
      break;

    case IDQ_set_suspend : //4-14-2010 handle the response for when
      {  // we do not enter suspend mode because utlrt is running
	if ( wrsp->numLines() > 0 )
	  {	   
	    if ( !wrsp->getResponse(0).IsEmpty() ) // we got some thing
	      {
                wxString tmp = wrsp->getResponse(0);
		if ( wrsp->getResponse(0).Cmp ("Running") == 0 ) // its our keyword
                { // update the tool
                    wxLogMessage(wxT("IDQ_set_suspend is Running, update tool") );
                }
            }
        }
      }
      break;

      //1-8 weve issued the command that starts the service loop AND received 
      // a reply, set the modes so we are officially suspended
      // UNFORTUNATELY ... this command does not have to return, and the
      // IDQ_end_suspend can make it return.
    case IDQ_stepoff_enable :  //3-5 stepoff to nowhere breakpoint enable
    case IDQ_stepoff_disable : //3-5 stepoff to nowhere breakpoint disable
    case IDQ_set_focus :  // 12-15 explict set focus
    case IDQ_rev_threads : //1-18 restart threads at step, next
    case IDQ_set_paths: //1-13 reintegrate paths
    case IDQ_find_exec_thread: //1-6 deprecated query all threads to find the exec thread 125695
    case IDQ_set_active_thread: //1-6  deprecated set the thread we want to work on 
    case IDQ_set_stack_levels: //2-11
    case IDQ_set_utlrt_up:
    case IDQ_set_utlrt_down:
    case IDQ_detach_target: //sean detach
    case IDQ_start_target: //sean reattach
    case IDQ_set_assign : // assign scalar  
    case IDQ_get_sv: // get SV data meta command
    case IDQ_set_sv: // set SV data meta command
    case IDQ_set_user : // dont do anything with the user commands...
    case IDQ_set_jump : // jump args are handled in tvcli
    case IDQ_get_status:  // get debugger status ::  expected 7 lines
    case IDQ_warn_step_throw : // 126655 configure capabilities 
    case IDQ_custom_procs : // install custom debugger commands 126655
    case IDQ_custom_reset:  // custom reset behavior 126655
    case IDQ_custom_sync:   // custom gui resync behavior 126655 
    case IDQ_thread_appear: // unsolicited thread appears message 123340
    case IDQ_thread_exit:   // unsolicited thread exit message 123340
      // moved to event 
    case IDQ_event_msg :   //12-14-09  base event if we dont know...
    case IDQ_event_segflt :  // segmentation fault
    case IDQ_event_brkpt :  // breakpoint hit
    case IDQ_event_tappear : // thread appears
    case IDQ_event_texit :  // thread exits
    case IDQ_event_tstop  :  // thread stopped
    case IDQ_event_newlib  :  // new library
    case IDQ_event_attach:    // attach process while running
    case IDQ_event_detach:    // detach process while running
      //12-15, should never get here, routed to handleEvent() 
    case IDQ_empty :  // no command was posted -- could be a rogue, find out the execution state, stack
      //12-21 get_controller()->execThreadState(); // 125695 set_command ( "dstatus", IDQ_get_status ); // get new status
      break; 

    case IDQ_quit :  // should never happen, but when it does, do the right thing.
      if ( internal_debug() > 0)
	wxLogMessage( wxT("tvProcI::handleResponse((%d) %s ) issue %d is accepted, killing debugger"),
		      (int)reason, IdeDebuggerQueryName(reason), issue_number ); 
      
	  // It is done from the outside!
	  //kill_debugger();
      break; 
      
    case IDQ_set_locals_outline_ubr :
    {
		bool runImmediate = false;
		if(m_outlineService && wrsp->numLines() > 0 && doc)
		{
			wxString firstLine = wrsp->getResponse(0);
			if ( firstLine.Find("Running") == wxNOT_FOUND )
			{
				wxString filename = firstLine.BeforeFirst('#');
				std::map< wxString, std::pair <wxString, wxString> > varMap;
				// Parse local variables (lv)
				for (int line = 1; line < wrsp->numLines(); line++)
				{
					wxString currentLine = wrsp->getResponse(line);
					wxString name, type, address;
					if(currentLine.StartsWith("LOCALS"))
					{
						currentLine.Replace("{\"", "{");
						currentLine.Replace("\", \"", ",");
						currentLine.Replace("\"}", "}");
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
			if ( wrsp->getResponse(0).Find("Running") == wxNOT_FOUND )
			{
				std::map< wxString, std::pair <wxString, wxString> > varMap;
				// Parse local variables (lv)
				for (int line = 0; line < wrsp->numLines(); line++)
				{
					wxString currentLine = wrsp->getResponse(line);
					wxString name, type, address;
					if(currentLine.StartsWith("LOCALS"))
					{
						currentLine.Replace("{\"", "{");
						currentLine.Replace("\", \"", ",");
						currentLine.Replace("\"}", "}");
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
      wxLogMessage( wxT("tvProcI::handleResponse( (%d) %s) issue %d is unhandled"),
		    (int)reason, IdeDebuggerQueryName(reason), issue_number ); 
      break;
    }

  wrsp->setResult( isok ); //12-18 set response result.
  doc->SetCommandRecv (wrsp); //12-21  tell parental unit 

  /// There is a delay between when Totalview sees the bp and when the system sends the message.
  /// cut to the chase and fake it out here
  sob->SetTestProgramState(EV_CURTP->GetState());
//  sob->SetLockState(true);
   
  if ( isok == DFUNC_FAIL ) // was there a problem processing the command ???
    {
      //       wxLogMessage(wxT("Command %s(%d) did not complete successfully."),
      // 		   IdeDebuggerQueryName(reason), issue_number ); 
      //
      if ( internal_debug() > 0 ) //4-13 stop the crutch.
	{
	  // print out the bad stuff...
	  wxLogMessage( wxT("\ntvProcI::handleResponse(%s) Error lines 0..%d "),
			IdeDebuggerQueryName(reason), wrsp->numLines() ); 
	  for (nn=0; nn< wrsp->numLines(); nn++)
	    {
	      wxLogMessage( wxT("[%d] `%s`"), nn, wrsp->getResponse(nn).c_str() );
	    }
	}
    }
  else  //12-23 cleanup, so we can handle chained actions 
    {
      if (m_parent && m_parent->IsCommandComplete() == 2 )
	{
	  //	  wxLogMessage(wxT("Completed handing response `%s`, clearing command at %s"),
	  //	       IdeDebuggerQueryName(reason), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
	  m_parent->ResetCommands(); // clear up everything
	  m_post_command = NULL;
	  m_parent->StartSuspendCount(reason); //1-8 command completed, start timer to suspend
 	}
    }
  
  if ( internal_debug() > 63 )
    wxLogMessage(wxT("Completed handing response `%s` at %s"),
		 IdeDebuggerQueryName(reason), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

   return isok;
}


/** Checks debugger for status changes, this method is to be
    used for polling, and if the state is different than the
    internal state, some interesting event has occured.
    @return returns the current IdeDebuggerState state   
*/
IdeDebuggerState tvProcI::check_debugger()  
{
  if ( internal_debug() > 128 )
    wxLogMessage(wxT("%s  tvProcI::check_debugger() state=%s, gas=%d, rs = %d, %d, sem=%d"),
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
		 IdeDebuggerStateName(m_debugger_status), GetAttachState(), m_got_uresp, m_got_sresp,
		 SharedMemory::Locked() );
  // EVM_DebuggerUnknown,        // we dont know what is going on, but its not planned.
  // EVM_DebuggerOff,            // debugger is off
  // EVM_DebuggerOn,             // debugger is running, no program is attached
  //  fast track these states, we dont process commands at this time
  if ( m_debugger_status < EVM_DebuggerTargetAttach ) return m_debugger_status;  
  else // weve transitioned over to normal debugger operation
    {
      if ( internal_debug() > 63 ) //12-14-debug
	wxLogMessage(wxT("%s  tvProcI::check_debugger(state=%s), gas=%d, rs=%d,%d nr=%d,%d posted=%tX piped=%d"),
		     wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
		     IdeDebuggerStateName(m_debugger_status),  GetAttachState(),
		     m_got_uresp, m_got_sresp,
		     numUserResponses(), numServiceResponses(),
		     (uintptr_t)GetPostedCommand().get(), m_parent->numCommands()  );

      //thread in flux counter
      int flux_delay = incFlux();  //1-13 thread flux delay mechanism
      if ( flux_delay > FLUX_MAX_COUNT ) // we reached terminal count
	{
	  setInFlux ( 0 ); // always stop it!
	  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
	  if (sob)
	    {
	      sob->SetValue (0); // stop pulsing
      }
	  //give a message
	  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	  if (frame) frame->UnisonStatusText ( "Restart has been completed, you may continue debugging." );

	  if ( tr_sp->utl_exec_thread_id != m_parent->get_exec_tid() ) //JUMP into action
	    {
	      if ( internal_debug() > 0 )
		wxLogMessage(wxT("tvProcI::check_debugger(), enacting, flux_delay=%d, inreset=%d "), 
			     flux_delay, getInReset() );
  	      // turn off cylon 
  	      // clear the command stack...
	      m_parent->zapCommands(); // 1-7 to clear the command stack and current command
	      //do the ufocus command dance ...
	      m_parent->set_exec_tid( tr_sp->utl_exec_thread_id ); // and recache
	      // fix debugger
	      m_parent->handle_exec_thread( tr_sp->utl_exec_thread_id );  
	      // execute command to set the focus
	      std::shared_ptr<CommandPackage> cmdy2 = get_controller()->set_focus( "" ); //12-23 add in the arg at command execution time
	      if ( cmdy2 ) m_parent->pushCommand ( cmdy2 );  // issue command (pipeline)
	      // make the stack pc better?
	      std::shared_ptr<CommandPackage> cmdy3 = get_controller()->custom_sync(); //1-13
	      if ( cmdy3 ) m_parent->pushCommand ( cmdy3 );  // issue command (pipeline)

	      //1-19 and sync the breakpoints -- hangs input, why?
	      // std::shared_ptr<CommandPackage> cmdy4 = get_controller()->getBreakpoints();  
	      // if ( cmdy4 ) m_parent->pushCommand ( cmdy4 );  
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
	      if ( internal_debug() > 63 )//12-14-debug
		wxLogMessage(wxT("tvProcI::check_debugger() printSV 0x%tX starts at %s, sem=%d"), 
			     (uintptr_t)utlidedata, wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
			 SharedMemory::Locked() );
	      if ( utlidedata )
		{
		  printSV(); // output an sv
		}
	    }
	  // else
	  // {
	  //   fprintf ( stderr, "tvProcI::check_debugger() ValidSvPtr but tr_sp->run_mode_flag not at brk  %s\n", 
	  // 	wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
	  // }
	}
      
      if ( checkWriteSV() ) // to write SV back on semi-demand 3-11-2009
	{
	  if ( internal_debug() > 63 ) //12-14-debug	   
	    wxLogMessage(wxT("tvProcI::check_debugger() checkWriteSV() at %s qsem = %d"), 
			 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
			 SharedMemory::Locked() );
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	    if( tryShmLock ) //1-29 0 ) //1-28 out wait -- something?
	      {
		if (checkWriteSVLock() == false )
		  {
		    writeSV( m_svptr );
		  }
		else
		  {
		    //1-26 needs to have the 2nd command loop started here to succeed? 	  
		    writeSV2( m_svptr );
		  }
	      }
	}
      
      // check to see if there are any chained commands
      // and see if we can issue a command to tvcli process stdin stream 
      // since we've serialized command issue.
      //
      // cmd queue is empty, but the service loop isn't running.
      // restart service loop, so tools can operate
      if ( m_parent && m_parent->numCommands() == 0 && m_parent->IsCommandComplete() == 0)
      {
          if (getInSuspend() == IDE_SUSPEND_OFF && get_status() == EVM_DebuggerTargetStopped)
          {
	    m_parent->RequestSuspend();   // 139376 request suspend mode 
	    
              if ( internal_debug() > 31 )
                  wxLogMessage(wxT("%s tvProcI::check_debugger() cmd queue is empty, requesting suspend mode"),
                               wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
          }
      }
      else if ( m_parent && m_parent->numCommands() > 0 ) //12-22
	{
	  if ( internal_debug() > 63 ) //12-14-debug //12-21  	   
	    wxLogMessage(wxT("%s tvProcI::check_debugger() posted cmd=%tX, %d commands, complete = %d, sem=%d status=%d inSuspend=%s run_mode=%d"), 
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
                  wxLogMessage(wxT("%s tvProcI::check_debugger() stopping suspend mode to process cmd queue"),
                               wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
  		stop_suspend();
          }
	  
	  if ( m_parent->IsCommandComplete() == 0 )
	    {
	      std::shared_ptr<CommandPackage> cmdn = m_parent->nextCommand(); //12-22 get pipelined command
	      if ( internal_debug() > 63 ) //12-14-debug	 
		{
		  wxLogMessage(wxT("tvProcI::check_debugger() cmd = 0x%tX"), (uintptr_t)cmdn.get() ); 
		  if (cmdn) cmdn->DebugDump();
		}
	      //12-23 we have a command to send to tvcli 
	      if ( cmdn ) 
		{
 		  m_got_cmd++;  //12-22 inc count
		  cmdn->setResponseHandle(m_got_cmd); // 12-22 set the handle, so we dont repost
		  

// PIPELINED COMMAND ARGUMENTS need to be adjusted here 3-31-2010


		  // do a check to see if we need to add args for some commands.
		  if ( cmdn->getReason() == IDQ_set_focus )
		    {
		      //wxString arg = wxString::Format ( "1.%d", m_parent->GetActiveThread() );
		      cmdn->setArgs ( m_parent->GetActiveThread() );
		    }
		  else if ( cmdn->getReason() == IDQ_exec_thread_state ) // need this pipelined
		    {
		      cmdn->setArgs ( m_parent->GetActiveThread() + " state" );

		    }

		  if ( cmdn->getReason() == IDQ_stepoff_disable  //3-31-2010
		       || cmdn->getReason() == IDQ_stepoff_enable ) //4-1-2010
		    {
		      wxString args;
		      debuggerBreakpoints *brkii = m_parent->GetBrkii();
		      if (brkii)
			{
			  args = brkii->GetMagicHandles(); //3-5 128376
			}
		      cmdn->setArgs ( args ); //re-get the magic breakpoint handle(s) 
		    }
	
		  IssueCommand ( cmdn );  // send the command to tvcli stdin
 		}
	    }
	}

      // we got a command response from tvcli process stdio stream
      if ( numUserResponses() > 0 )  
	{
	  if ( internal_debug() > 63 ) //12-14-debug//12-21 	  
	    wxLogMessage(wxT("tvProcI::check_debugger() numUserResponses() = %d at %s"), 
			 numUserResponses(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
	  std::shared_ptr<ResponsePackage> wrsp = nextUserResponse();
	  if (m_parent && wrsp)
	    {
	      int nn=0, lines=wrsp->numLines();
	      std::shared_ptr<CommandPackage> lastcmd = GetPostedCommand(); // what was issued last?
        if ( lastcmd )
		{
          if(lastcmd->getReason() == IDQ_set_pc && !wrsp->getCResult() && wrsp->numLines() > 0)//Only show warning when moving the PC fails
          {
            std::string response = wrsp->getResponse(0).mb_str();
            std::string msg;
            if (response.find("Could not find source code to set the execution pointer") != std::string::npos)
                msg = "Couldn't find source code to set the execution pointer to.";
            else if (response.find("All possible locations to set the execution pointer are not in the current function's scope:") != std::string::npos)
                msg = "Couldn't find location to set the execution pointer to that's in the current function's scope.";
            else
                msg = "Debugger command failed. See debug console for specific details.";
            wxMessageBox(wxT(msg), wxT("Moving Execution Pointer"), wxOK | wxICON_INFORMATION | wxSTAY_ON_TOP | wxCENTRE);
          }		  
		  if ( internal_debug() > 63 ) //12-14-debug 
		  {
		    wxLogMessage(wxT("tvProcI::check_debugger() numUserResponses() lastcmd ") );
		    lastcmd->DebugDump();
		  }
		  int got = DFUNC_FAIL; // collect results
		  int cgot = wrsp->getCResult(); // 4-9 command result id it failing too?
                  wrsp->setUserHook (lastcmd->getUserHook()); // copy the user hook from command to response package
		  got = handleResponse ( m_got_cmd-1, *lastcmd );
          if ( internal_debug() > 0 ) //4-14 
		  wxLogMessage(wxT("%s tvProcI::check_debugger() `%s` Command[%s] Response[%s] FluxCount[%d]"),
				   wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
							   "lastcmd", // this crashes... lastcmd->getCommand().c_str(), //--this sometimes is odd...
				   cgot?"PASS":"FAIL", got==DFUNC_FAIL?"FAIL":"PASS", getInFlux() ); //4-13
		  if (  got == DFUNC_FAIL ) 
		    {
		      //12-14 remove command retry
// 		      wxLogMessage(wxT("tvProcI::check_debugger()`%s` Command %s, Response %s, resync for %d"),
// 				   lastcmd->getCommand().c_str(), 
// 				   cgot?"PASSED":"FAILED", got?"PASSED":"FAILED", getInFlux() );
		           
		      if ( getInFlux() == 0)
			{
			  m_parent->zapCommands(); //2-10 attampt to resync the debugger
			  std::shared_ptr<CommandPackage> cmdy1 = get_controller()->custom_focus ( tr_sp->utl_exec_thread_id );
			  if ( cmdy1 ) m_parent->pushCommand ( cmdy1 ); 
			  std::shared_ptr<CommandPackage> cmdy2 = get_controller()->set_focus( "" ); 
			  if ( cmdy2 ) m_parent->pushCommand ( cmdy2 ); 
			  //4-13 SHOULD look at the runpoint situation also
			}
		    }
		  // its ok, we can clear the old command, so pending commands can be issued 
		  // wxLogMessage(wxT("tvProcI::check_debugger() clearing Command(%s) %s "), 
		  //	       IdeDebuggerQueryName( lastcmd->getReason()), lastcmd->getCommand().c_str() );
		}
	    }
	  m_got_uresp++;
	}
      
      // we got a response from tvcli process stderr stream
      // throw these away for now, its unhandled information.
      if ( numServiceResponses() > 0 )  
	{
	  if ( internal_debug() > 63 ) //12-14-debug	  
	    wxLogMessage(wxT("tvProcI::check_debugger() numServiceResponses() = %d at %s"), 
			 numServiceResponses(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
	  std::shared_ptr<ResponsePackage> wrsp = nextServiceResponse();
	  if (wrsp)
	    {
	      if ( internal_debug() > 63 ) //12-14-debug 
		{
		  wxLogMessage(wxT("tvProcI::check_debugger() stderr numServiceResponses() ") );
		  wrsp->DebugDump();
		}
	    }
	  m_got_sresp++;
	}
    }
  return m_debugger_status; // no change
} 


/** read a terminated response from tv, it may be multiple lines.
    @return returns 0 for success, 1 method call failed
*/

// 12-14-09 change in the way the output is formatted :
// the sequence will be :
//
//   issue_tvcli { cmd }
//0     ...possible event text...
//1   "%SUCCESS%" | "%FAILURE%"
//0     ...possible event text...
//2   %RETVAL%
//4      cmd result text 
//3   %ENDCMD%
//0     ...possible event text... 
// 
// We'll need to strip out the %SUCCESS%, %FAILURE%, %RETVAL%, %ENDCMD% 
// tokens and pass on pure cmd result text to handleResponse(), and
// see where the possible event text comes in and is processed.
// be aware that the "%RETVAL% cmd result text %ENDCMD%" can span multiple
// read_response()s because of the wxWidgets i/o buffering.
// Also - if a possible event text occurs, they better only be a single 
//   line!

int tvProcI::read_stdout( const wxString &from_line ) 
{
  IdeDebugDocument *doc = get_document();
  if ( internal_debug() > 63 )
    wxLogMessage(wxT("%s  [stdio] tvProcI::read_stdout() doc=%tX, gas=%d `%s`"),
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), 
		 (uintptr_t)doc, GetAttachState(), from_line.c_str() );
  
  //generate raw debugger transcript 12-8-09 VG
  if (m_echo_debug > 0 && m_debug_chatter != NULL )
    {
      fprintf ( m_debug_chatter, "[stdout] %s", from_line.c_str() );
    } 

  if (doc == NULL ) return 1;
  
  const wxString threadstr = doc->GetThread();
  int dopush = 0;
  
  // decompose lines into possible responses
  wxString my_response = from_line; // cache string
  wxArrayString my_lines; // 12-14-09 divide and conquer 
  wxStringTokenizer tkz( my_response, wxT("\n"));
  while ( tkz.HasMoreTokens() ) // 12-14-09 parse lines to an array
    {
      my_lines.Add( tkz.GetNextToken() ); 
    }
  
  if ( internal_debug() > 63 )
    wxLogMessage(wxT("tvProcI::read_stdout() has %zu lines"),  my_lines.GetCount() );

  int got_passfail = false;
  int line = 0;
  for ( line = 0; line< my_lines.GetCount(); line++)
    {
      if ( internal_debug() > 63 )
	wxLogMessage(wxT("tvProcI::read_stdout() [%d] %s"), line, my_lines[line].c_str() );
      
      // categorize line 
      if ( my_lines[line].Find("%SUCCESS%") != wxNOT_FOUND ) // found a result 
	{
 	  got_passfail = true;
	  //wxLogMessage(wxT("tvProcI::read_stdout() PASS at line %d"), line );  
 	}
    else if ( my_lines[line].Find("%FAILURE%") != wxNOT_FOUND ) // found a result
    {
 	    got_passfail = false;
	    //wxLogMessage(wxT("tvProcI::read_stdout() FAIL at line %d"), line ); 
	}
      else if ( my_lines[line].Find("%RETVAL%") != wxNOT_FOUND ) // start command response
	{
	  // close any open service responses... shouldnt ever happen, but you never know
	  std::shared_ptr<ResponsePackage> sx = GetServiceResponse();
	  if (sx)
	    {
	      sx->setCResult(got_passfail); // 4-12
	      pushServiceResponse(sx);  // send command result text
	      ClearServiceResponse(); // prepare for new command
	    } 
	  
	  std::shared_ptr<ResponsePackage> r1 = GetUserResponse(); // get the current response buffer
	  if (r1.get() == nullptr)
	      r1 = AllocUserResponse();  // start new response block
	  // r1->setResponse (token, r1->numLines()); // we dont wanna encode %RETVAL%
	}
      else if ( my_lines[line].Find("%ENDCMD%") != wxNOT_FOUND ) // end command response
	{
	  std::shared_ptr<ResponsePackage> r2 = GetUserResponse(); // get the current response buffer

	  if (r2)
	    {
	      r2->setCResult(got_passfail); // 4-12
	      pushUserResponse(r2);  // send command result text
	      ClearUserResponse(); // prepare for new command
              check_debugger(); // handle response
	    }
	}
      else // accululate or its an event
	{
      if (m_strBoolType.IsEmpty())
          IsBoolS(my_lines[line]);
      else
          ReplaceBoolTipValues(my_lines[line]);

	  std::shared_ptr<ResponsePackage> r3 = GetUserResponse(); // get the current response buffer
	  if (r3)
	    {
	      r3->setResponse ( my_lines[line], r3->numLines()); 
	    }
	  else // categorize possible event type, if its real, synthesize an event
	    {
	      // Process 1 has loaded the library /tmp/EVSO.vgreene_125934_KG_sim.31/UntitledAppLib.unso
	      if ( my_lines[line].Find("Process") != wxNOT_FOUND
		   && my_lines[line].Find("has loaded the library") != wxNOT_FOUND )
		{
		  handleEvent ( -1, IDQ_event_newlib, my_lines[line] ); // IDQ_event_newlib == new library 
		}
	      // invalid command name "issue_tvcli" 
	      // you get this message when the ltxc-procs.tcl file is empty.
	      else if ( my_lines[line].Find("invalid command name") != wxNOT_FOUND
			&& my_lines[line].Find("issue_tvcli") != wxNOT_FOUND )
		{
		  handleEvent ( -1, IDQ_event_init, my_lines[line] ); // IDQ_event_segflt == segmentation fault
		}
	      // Attaching to pid 3008: Couldn't allocate process object 
	      // you get this message when totalview is a script instead of an executable.
	      else if ( my_lines[line].Find("allocate process object") != wxNOT_FOUND )
		{
		  handleEvent ( -1, IDQ_event_init, my_lines[line] ); // IDQ_event_segflt == segmentation fault
		}
	      else if ( my_lines[line].Find("Detached") != wxNOT_FOUND )
		{
		  handleEvent ( -1, IDQ_event_detach, my_lines[line] );
		}
	      else if ( my_lines[line].Find("Attached") != wxNOT_FOUND )
		{
		  handleEvent ( -1, IDQ_event_attach, my_lines[line] ); 
		}
	      
	      // handle the event messages that include the Thread token
	      // they usally have it as the 1st token, should we mandate that?
	      else if ( my_lines[line].Find("Thread") != wxNOT_FOUND ) // do thread based events
		{
		  // Thread 1.3 hit breakpoint 2 at line 33 in "UTL::Connections::Execute(void)"
		  // Thread 1.3 hit breakpoint 3 at 0xf494d2bc
		  if ( my_lines[line].Find("hit breakpoint") != wxNOT_FOUND )
		    {
		      handleEvent ( -1, IDQ_event_brkpt, my_lines[line] ); // IDQ_event_brkpt == breakpoint hit
		    }
		  // Thread 1.4 stopped: Stop Signal
		  else if ( my_lines[line].Find("stopped:") != wxNOT_FOUND )
		    {
		      handleEvent ( -1, IDQ_event_tstop, my_lines[line] ); // IDQ_event_tstop == thread stopped
		    }
		  // Thread 1.6 has appeared
		  else if ( my_lines[line].Find("has appeared") != wxNOT_FOUND )
		    {
		      handleEvent ( -1, IDQ_event_tappear, my_lines[line] ); // IDQ_event_tappear == thread appears
		    }
		  //   Thread 1.6 has exited
		  else if ( my_lines[line].Find("has exited") != wxNOT_FOUND )
		    {
		      handleEvent ( -1, IDQ_event_texit, my_lines[line] ); // IDQ_event_texit == thread exits
		    }
		  //   Thread 1.3 received a signal (Segmentation violation)
		  else if ( my_lines[line].Find("received a signal") != wxNOT_FOUND )
		    {
		      handleEvent ( -1, IDQ_event_segflt, my_lines[line] ); // IDQ_event_segflt == segmentation fault
		    }
 		  else // unknown thread message - fallback to base message
		    {
		      handleEvent ( -1, IDQ_event_msg, my_lines[line] );  //12-14 tag it so we cas see it
		    }
		}
	      else // IDQ_event_msg is used if we dont know what it is...
		{
		  // does this have any value ??
		  wxString culled = my_lines[line].Trim();//12-17 clear out crap
		  if ( !culled.IsEmpty() ) //12-15 cull the empties... otherwise ignore it
		    handleEvent ( -1, IDQ_event_msg, culled );  //12-14 tag it so we can see it
		}
	    }
	}
    }
  
    if (m_parent)
    {
        DebugCommandView *vw3 = (DebugCommandView*)m_parent->GetDebugView( "DebugCommandView" );
        if (vw3)  // if its created 
        {
            if (vw3->GetEditor() ) // send it the text
            {
                if(stgcore::CommUtils::CrashHandler::getInstance()->isCrashReportingEnabled())
                {
                    std::ofstream TotalViewLogFile;
                    TotalViewLogFile.open ("/tmp/ltxc_crash_logs/"+std::string(tr_sp->tester_name)+"_TotalView.txt", ios::out | ios::app);
                    if(TotalViewLogFile.is_open())
                    {
                        TotalViewLogFile << stgcore::CommUtils::CrashHandler::getInstance()->timeStamp() 
                                         << "[USER] " << from_line << "\n";
                        TotalViewLogFile.close();
                    }
                }
                vw3->GetEditor()->AppendText( "[USER] " );
                vw3->GetEditor()->AppendText( from_line );
                vw3->GetEditor()->AppendText( "\n" );
                if ( internal_debug() > 63 )
                    wxLogMessage(wxT("tvProcI::read_stdout() returning 0 (success)\n") );			     
                return 0;  // and return
            }
        } 
    } // else let it default to the ide console
    if ( internal_debug() > 63 )
        wxLogMessage(wxT(" tvProcI::read_stdout() eom\n") );
    return DFUNC_FAIL;
}

/** read response from tv, it may be multiple lines.
    @return returns 0 for success, 1 method call failed
*/
int tvProcI::read_stderr( const wxString &from_line ) 
{
  if ( internal_debug() > 8 )
    wxLogMessage(wxT("%s [stderr] tvProcI::read_stderr() `%s`"), 
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), from_line.c_str() );
  
  //generate raw debugger transcript 12-8-09 VG
  //#if 0
  if (m_echo_debug > 0 && m_debug_chatter != NULL )
    {
      fprintf ( m_debug_chatter, "[stderr] %s\n", from_line.c_str() );
    }
  //#endif

  IdeDebugDocument *doc = get_document();
  if (doc == NULL ) return DFUNC_FAIL;

  const wxString threadstr = doc->GetThread();
  
  // decompose lines into possible responses
  wxString  my_response = from_line; // cache string
  wxStringTokenizer tkz( my_response, wxT("\n"));
  while ( tkz.HasMoreTokens() )
    {
      wxString token = tkz.GetNextToken(); 
      
      if ( token.Find ("Skimming") != wxNOT_FOUND ) // better activity monitor 1-6-09 VG
	{
	  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	  if (frame)
	    {
	      wxString libnam = token.AfterLast('/');
	      libnam = libnam.BeforeLast('\'');
	      libnam.Prepend (" Reading ");
	      frame->UnisonStatusText ( libnam, USTATUS_FOREVER );
	    }
	}
      else if (token.Find("1.<>") != wxNOT_FOUND   // could be a terminal line
	       || token.Find(threadstr +">") != wxNOT_FOUND )  // 123340 now threadstr + "> "
	{
	  //	  fprintf ( stderr, "tvProcI::read_stderr(`%s`) line contains EOM1\n", from_line.c_str() );
	  std::shared_ptr<ResponsePackage> r1 = GetServiceResponse();
	  if (r1)
	    {
	      r1->setResponse (token, r1->numLines());
	      pushServiceResponse(r1);
	      ClearServiceResponse();
	    } 
	  else 
	    {
	      r1 = AllocServiceResponse();
	      r1->setResponse (token, r1->numLines());
	      pushServiceResponse(r1);
	      ClearServiceResponse();
	    }
	}
      else if (token.Cmp (" ") == 0  || strlen (token) <= 1 ) // this is also the end of a command
	{
	  //	  fprintf ( stderr, "tvProcI::read_stderr(`%s`)line contains EOM2\n", from_line.c_str() );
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
    return DFUNC_SUCCESS;
}

// put src breakpoints into the debugger - new philosophy, make TV do it. 125933
// 1-25 moved to engagedebugger
void tvProcI::queue_pending_breakpoints()  
{
}


// issue a command from the fifo to the debugger
void tvProcI::IssueCommand ( std::shared_ptr<CommandPackage> cpkg )  
{
  clockStart(cpkg->getCommand().c_str()); // Start Statistics

  // get the debugger process and forward the string
  if (m_parent && cpkg) 
    {
      //12-22 cpkg->setResponseHandle ( getUserResponseHandle() ); // encode next response handle
      cpkg->setTimestamp ( wxDateTime::UNow() );           // encode real current time      
      DebuggerProcess *proc = m_parent->GetProcess();
      if (proc)
	{
	  // THREAD FLUX HANDLING - this is when the exec thread is stopped, killed
	  // and then restarted as a new threadid. When it is in the middle of 
	  // this process, you should not ( can not ) send command at tvcli for
	  // a duration, especially those commands that reference a specific thread id
	  // because it is in the process of changing that id. If you do send
	  // tvcli commands, it will block out the stdin comm channel.

	  if ( m_thread_flux == true 
	       &&  !( cpkg->getReason() == IDQ_custom_focus 
		      || cpkg->getReason() == IDQ_set_focus
		      || cpkg->getReason() == IDQ_set_reset) ) //1-13  
	    {  
	      wxLogMessage( wxT("%s [cmd] tvProcI::IssueCommand(%s) dequeuing command because of thread flux "),
			    cpkg->getTimestamp().Format("%H:%M:%S.%l").c_str(),
			    IdeDebuggerQueryName( cpkg->getReason()) );	 
	    } 
	  
	  //wxString fake = wxString::Format ("%s %s\n", cpkg->getCommand().c_str(), cpkg->getArgs().c_str() );
	  //12-11-09  wrap the command if weve installed the wrap proc  
	  wxString fake = wxString::Format("issue_tvcli { %s %s }\n", 
					   cpkg->getCommand().c_str(), cpkg->getArgs().c_str() );
	  
	  
	  if ( internal_debug() > 0 )
	    {
	      wxLogMessage(  wxT("%s [cmd] tvProcI::IssueCommand(%s) `%s %s` status=%s sync=%s, suspend=%d, walk=%d, reset=%d , flux=%d sem=%d"),
			     cpkg->getTimestamp().Format("%H:%M:%S.%l").c_str(),
			     IdeDebuggerQueryName( cpkg->getReason()),
			     cpkg->getCommand().c_str(), 
			     cpkg->getArgs().c_str(), 
			     IdeDebuggerStateName( get_status()),
			     cpkg->getSync() ?"true":"false",
			     getInSuspend(),
			     getInWalk(),
			     getInReset(), m_thread_flux, SharedMemory::Locked() );
	      
	      //1-7 cpkg->DebugDump(); 
	    }

	  //1-14 reset -- could be at a breakpoint
	  // so send tvcli and INT to wake it up and clear the comm path
	  if ( cpkg->getReason() == IDQ_set_reset )
	    {
	      m_parent->walkCompleted(); //let the debug doc know were interrupting 
	      stop_suspend(); // 126655 we want control back
	      m_parent->zapCommands(); // 1-7 to clear the command stack and current command
	      int k1=-1, k2=-1;
	      int dpid = get_debugger_pid();
	      k1 = kill ( dpid, 0 );
	      if ( k1 == 0 ) // 0=exists, -1=pid bad, errno tells why tvcli is still alive
		{
		  k2 = kill( dpid, SIGINT );
		  if ( k2 != 0 ) 
		    return; // fail SIGINT  
		}
	      if ( internal_debug() > 0 )
		wxLogMessage( wxT("%s [cmd] tvProcI::IssueCommand(%s) sent SIGINT to %d, k=%d,%d"),
			      cpkg->getTimestamp().Format("%H:%M:%S.%l").c_str(),
			      IdeDebuggerQueryName( cpkg->getReason()), dpid, k1, k2 );	 
	    }
	  
	  //1-8 pseudo commands that are not subject to the "walking" behavior
	  // but still need to be executed in the stream of commands

 
	  //1-7 make suspend processing client local, so if we attempt to
	  // issue another command, 
	  if ( getInSuspend() == IDE_SUSPEND_OFF && cpkg->getReason() == IDQ_set_suspend ) //1-8
	    {
	      //once we execute the suspend command, we will start the 2nd
	      //command input in utlrt and we will be in suspend mode,
	      //so we set the suspend mode flag here 
	      setInSuspend( IDE_SUSPEND_ON );
	      if ( internal_debug() > 0 ) //126393remove crutch
		wxLogMessage(wxT("Suspend Source Breakpoint, Unison is in control.") );
	    }

	  //12-23 Walk behavior -- this enforces that every tvcli command MUST
	  // return a reply. This is mainly for the synchronous commands like
	  // dstep, dnext, duntil that do not return until some state in the 
	  // tvcli or utlrt occurs and it then spits out a reply.
	  // it also serves to notify, well, everyone when tvcli stdin is blocked
	  // or tvcli not able to respond for unknown reasons.
	  if ( cpkg->getSync() )  // there are some commands we dont do this for...
	    m_parent->startWalkAction( cpkg->getReason());
	  
	  // wxLogMessage( wxT("%s [cmd] tvProcI::IssueCommand(%s) now "),
	  //   cpkg->getTimestamp().Format("%H:%M:%S.%l").c_str(),
	  //   IdeDebuggerQueryName( cpkg->getReason()) );
	  
 	  proc->SendCommand(fake);  // send command down to tvcli 
	  m_post_command = cpkg; //12-22 tell ourselves about it
	  m_parent->SetCommandSent (cpkg);  //12-21 and tell the parental unit

	  //echoechoecho?
	  DebugCommandView *vw3 = (DebugCommandView*)m_parent->GetDebugView( "DebugCommandView" );
	  if (vw3)  // if its created 
	    {
	      if (vw3->GetEditor() ) // send it the text
		{
		  wxString cmd_wrapper = cpkg->getCommand();
		  // if ( GetAttachState() > DATTACH_STATE6 ) // wrap the command if weve installed the wrap proc
		    {
		      cmd_wrapper = wxString::Format("issue_tvcli { %s %s }", 
						     cpkg->getCommand().c_str(), cpkg->getArgs().c_str() );
		    }
		  //generate raw debugger transcript 12-8-09 VG
		    if (m_echo_debug > 0 && m_debug_chatter != NULL )
		    {
			    fprintf ( m_debug_chatter, "[stdin] %s %s\n", cmd_wrapper.c_str(), cpkg->getArgs().c_str() );
		    }

            if(stgcore::CommUtils::CrashHandler::getInstance()->isCrashReportingEnabled())
            {
                std::ofstream TotalViewLogFile;
                TotalViewLogFile.open ("/tmp/ltxc_crash_logs/"+std::string(tr_sp->tester_name)+"_TotalView.txt", ios::out | ios::app);
                if(TotalViewLogFile.is_open())
                {
                    TotalViewLogFile << stgcore::CommUtils::CrashHandler::getInstance()->timeStamp()  
                                     <<"[CMD] " << cmd_wrapper << "\n";
                    TotalViewLogFile.close();
                }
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
		wxLogMessage(wxT("tvProcI::IssueCommand(IDQ_quit) final is_debugger_running = %s"),
			     is_debugger_running() ? "YES" : "NO" );
	      // It is done from the outside!
	      //kill_debugger(); // kill debugger, clean up
	    }
	}
    }
}

void tvProcI::IsBoolS(const wxString& strLine)
{
    for (int i = 0; i < BOOL_VAR_COUNT; ++i)
    {
        if (strLine.Find(m_arrBoolVarNames[i]) != wxNOT_FOUND)
        {
            int iNdx = strLine.Find("&");
            if (iNdx != wxNOT_FOUND)
            {
                wxString str = strLine.Mid(iNdx + 1);
                iNdx = str.Find("=");
                if (iNdx != wxNOT_FOUND)
                {
                    wxString strLineN = str.Mid(0, iNdx);
                    strLineN.Trim();
                    strLineN.Trim(false);

                    m_strBoolType = strLineN;

                    break;
                }
            }
        }
    }
}

void tvProcI::ReplaceBoolTipValues(wxString& strLine)
{
    if (strLine.Find(m_strBoolType) == wxNOT_FOUND)
        return;

    m_strBoolType.Empty();

    int iPos = strLine.Find("=");
    if (iPos == wxNOT_FOUND)
        return;

    wxString strTip = strLine.Left(iPos + 1);
    wxString strValues = strLine.Mid(iPos + 1);
    wxString ch, nmAccumulated;
    long iValue;
    bool bString = false;
    bool bBrackets = false;
    for (size_t i = 0; i < strValues.Len(); ++i)
    {
        ch = strValues[i];
        if ((ch == " " || 
             ch == "," || 
             ch == "\t" || 
             ch == "=" || 
             ch == "\n" || 
             ch == "\"" || 
             ch == ".") && !bBrackets)
        {
            if (!nmAccumulated.IsEmpty())
            {
                if (!nmAccumulated.ToLong(&iValue))
                    return;
                else
                {
                    strTip += (iValue == 0) ? "false" : "true";
                    strTip += "(";
                    strTip += nmAccumulated;
                    strTip += ")";
                }
                nmAccumulated.Empty();
            }
            bString = false;
            strTip += ch;
        }
        else if (ch.ToLong(&iValue) && !bString && !bBrackets)
            nmAccumulated += ch;
        else
        {
            strTip += ch;
            bString = true;
            if (ch == "[")
                bBrackets = true;
            else if (ch == "]")
                bBrackets = false;
        }
    }
    strLine = strTip;
}
wxString tvProcI::FormatUntilLocationString(const wxString &fName, int line){
  return fName + wxString::Format("#%d", line);
}

