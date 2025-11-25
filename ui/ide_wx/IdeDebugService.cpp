//
// Copyright (C) LTXC 2007,2009  ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeDebugService.cpp
// Created: May 24, 2007
// Description:
//  debugger integration  

// #define DEBUG_LEVEL1 1 
// #define DEBUG_ECHO_CMDS 1
// #define DEBUG_CLOSE 1

#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"
#endif
#ifndef IDEAPPLICATION_H
#include "IdeApplication.h"
#endif
#ifndef IDEPLOTTER_H
#endif
#include <DAMessageClasses.h>

#include <boost/filesystem.hpp>
#include "crash_handler/CrashHandler.h"
#include "encryption/EncryptionInterface.h"
#include <string>

#include "encryption/EncryptionInterface.h"

#define WALKTIME_REGULAR 5000  // in ms
#define SUSPENDTIME_REGULAR 5000  // in ms
#define SUSPENDTIME_SHORT   1000  // in ms

// SPR 162503

#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!

/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically. Use it or get vtable
    issues linking.
 */
IMPLEMENT_DYNAMIC_CLASS(IdeDebugDocument, ewDocument)
IMPLEMENT_DYNAMIC_CLASS(IdeDebugView, ewView)
IMPLEMENT_DYNAMIC_CLASS(DebugCommandView, ewView)


//+//////////////////////////////////////////////////////
#include <unistd.h>
#include <sys/time.h>
#include "uipc/TestToolInterface.h"
//+//////////////////////////////////////////////////////


//  #    #   #####     #    #          #     #####   #   #
//  #    #     #       #    #          #       #      # #
//  #    #     #       #    #          #       #       #
//  #    #     #       #    #          #       #       #
//  #    #     #       #    #          #       #       #
//   ####      #       #    ######     #       #       #

const char* resetModeName( evS_reset_modes rmn ) // 137088
{
  switch (rmn)
    {
    case EVs_RUN_MODE : return ("EVs_RUN_MODE");
    case EVs_SOFT_RESET: return ("EVs_SOFT_RESET");
    case EVs_HARD_RESET: return ("EVs_HARD_RESET");
    case EVs_RESET_TEST_MODE: return ("EVs_RESET_TEST_MODE");
    case EVs_CADENCE_FAULT: return ("EVs_CADENCE_FAULT");
    case EVs_CADENCE_STOP: return ("EVs_CADENCE_STOP");
    case EVs_CADENCE_HALT: return ("EVs_CADENCE_HALT");
    case EVs_RUNTIME_ERROR: return ("EVs_RUNTIME_ERROR");
    case EVs_TERM_CLAMP_FAULT: return ("EVs_TERM_CLAMP_FAULT");
    case EVs_DPRO_INT_FIFO_OVRFL: return ("EVs_DPRO_INT_FIFO_OVRFL");
    case EVs_DPRO_EXT_FIFO_OVRFL: return ("EVs_DPRO_EXT_FIFO_OVRFL");
    case EVs_GLOBAL_FAIL_FAULT: return ("EVs_GLOBAL_FAIL_FAULT");
    case EVs_PATGEN_DISCREPANCY_FAULT: return ("EVs_PATGEN_DISCREPANCY_FAULT");
    case EVs_ECPS_HIGH_TEMPERATURE_FAULT: return ("EVs_ECPS_HIGH_TEMPERATURE_FAULT");
    default : return "evS_reset_modes_default";
    } 
  return "evS_reset_modes_unknown";
}

const char* runModeFlagName ( evx_exec_modes foo ) // helper ...
{
  switch(foo)
    {
    case EVx_EXEC_RUN: return ("EVx_EXEC_RUN");	
    case EVx_EXEC_BREAKPOINT: return ("EVx_EXEC_BREAKPOINT");
    case EVx_EXEC_IDLE : return ("EVx_EXEC_IDLE");
    }
  return "";
}


const char* svConfigName ( SV_CONFIG cfg )
{
  switch ( cfg)
    {
    case SV_SCALAR_S: return "SV_SCALAR_S";  break;
    case SV_SCALAR_M: return "SV_SCALAR_M";  break;
    case SV_ARRAY_S1D: return "SV_ARRAY_S1D";  break;
    case SV_ARRAY_M1D: return "SV_ARRAY_M1D";  break;
    case SV_ARRAY_S2D: return "SV_ARRAY_S2D";  break;
    case SV_ARRAY_M2D: return "SV_ARRAY_M2D";  break;
    case SV_LIST_S: return "SV_LIST_S";  break;
    case SV_LIST_M: return "SV_LIST_M";  break;
    case SV_ARRAY_S3D: return "SV_ARRAY_S3D";  break;
    case SV_ARRAY_M3D: return "SV_ARRAY_M3D";  break;
    }
 return "UNKNOWN";
}

const char* svTypeName ( SV_TYPE foo ) // helper ...
{
  switch(foo)
    {
    case SV_TYPE_NONE: return ("NONE");			// uninitialized type
    case  SV_INT: return ("INT");			// Int variations
    case  SV_UINT: return ("UINT");			// Unsigned variations
    case  SV_FLOAT: return ("FLOAT");			// Float variations
    case  SV_BOOL: return ("BOOL");			// Bool variations
    case  SV_STRING: return ("STRING");			// String variations
    case  SV_PIN: return ("PIN");			// Pin variations
    case  SV_OBJECT: return ("OBJECT");			// Object variations
    case  SV_ENUM: return ("ENUM");			// Enum variations
    case SV_ARRAY_OF: return ( "ArrayOf");             // ArrayOf structured variables
    case  SV_MAX_TYPE:
    default :
      return ("");
    }   
  return ("");
}
  

// factory functions to make different debuggers happen
debuggerProcessInterface *DPIFactory ( const wxString &debuggername, IdeDebugDocument *doc ) 
{
  // get debugger path name, split off executable name...
  wxString path, name, ext;
  wxSplitPath(debuggername.c_str(), &path, &name, &ext);

  if ( name.Cmp ("totalviewcli") == 0 && doc ) 
    return new tvProcI(doc, debuggername);
  
  wxLogError( _T("Error, debugger '%s' not handled"), name.c_str() );
//   fprintf (stderr, "DPIFactory() can not create a debuggerProcessInterface for %s\n",
// 	debuggername.c_str() );
  return NULL;
}

debuggerController *DCFactory ( const wxString &debuggername, debuggerProcessInterface *inf ) 
{
  // get debugger path name, split off executable name...
  wxString path, name, ext;
  wxSplitPath(debuggername.c_str(), &path, &name, &ext);

  if ( name.Cmp ("totalviewcli") == 0 && inf ) 
    return new tvController(inf);
  
  wxLogError( _T("Error, debugger '%s' not handled"), name.c_str() );
  //  fprintf (stderr, "DCFactory() can not create a debuggerController for %s\n",
  //	debuggername.c_str() );
  return NULL;
}

IdeDebuggerState IdeDebuggerStateValue ( const char *str )
{
  if ( str == NULL ) return EVM_DebuggerUnknown;
  else if ( strcmp (str, "EVM_DebuggerOff" ) == 0 ) return EVM_DebuggerOff;
  else if ( strcmp (str, "EVM_DebuggerOn" ) == 0 ) return  EVM_DebuggerOn;
  else if ( strcmp (str, "EVM_DebuggerTargetAttach" ) == 0 ) return EVM_DebuggerTargetAttach;
  else if ( strcmp (str, "EVM_DebuggerTargetStopped" ) == 0 ) return EVM_DebuggerTargetStopped;
  else if ( strcmp (str, "EVM_DebuggerTargetSuspend" ) == 0 ) return EVM_DebuggerTargetSuspend;
  else if ( strcmp (str, "EVM_DebuggerTargetWalking" ) == 0 ) return EVM_DebuggerTargetWalking;
  else if ( strcmp (str, "EVM_DebuggerTargetRunning" ) == 0 ) return EVM_DebuggerTargetRunning;
  else if ( strcmp (str, "EVM_DebuggerTargetError" ) == 0 ) return EVM_DebuggerTargetError;
  else if ( strcmp (str, "EVM_DebuggerSpare" ) == 0 ) return EVM_DebuggerSpare; //1-15
  else if ( strcmp (str, "EVM_DebuggerQuit" ) == 0 ) return EVM_DebuggerQuit;  //1-15
  return EVM_DebuggerUnknown;
}

const char *IdeDebuggerStateName ( IdeDebuggerState ids ) 
{
  if (ids == EVM_DebuggerTargetError)  return (const char *) "EVM_DebuggerTargetError";
  else if (ids == EVM_DebuggerOff)  return (const char *) "EVM_DebuggerOff";
  else if (ids == EVM_DebuggerOn)  return (const char *) "EVM_DebuggerOn";
  else if (ids == EVM_DebuggerTargetAttach)  return (const char *) "EVM_DebuggerTargetAttach";
  else if (ids == EVM_DebuggerTargetStopped)  return (const char *) "EVM_DebuggerTargetStopped";
  else if (ids == EVM_DebuggerTargetSuspend ) return (const char *) "EVM_DebuggerTargetSuspend";
  else if (ids == EVM_DebuggerTargetWalking)  return (const char *) "EVM_DebuggerTargetWalking";
  else if (ids == EVM_DebuggerTargetRunning)  return (const char *) "EVM_DebuggerTargetRunning";
  else if (ids == EVM_DebuggerSpare ) return (const char *) "EVM_DebuggerSpare"; //1-15
  else if (ids == EVM_DebuggerQuit) return (const char *) "EVM_DebuggerQuit";  //1-15
  return (const char *) "EVM_DebuggerUnknown";
}

const char *IdeDebuggerQueryName(IdeDebuggerQuery idx )
{
  switch (idx)
    {
    case IDQ_none : return "no_command";
    case IDQ_attach_utlrt : return "attach_utlrt";
    case IDQ_attach_pid : return "attach_pid";
    case IDQ_start_target : return "start_target";
    case IDQ_run_target : return "run_target";
    case IDQ_detach_target : return "detach_target";
    case IDQ_kill_target : return "kill_target";
    case IDQ_kill_debugger : return "kill_debugger";
    case IDQ_quit : return "quit";
    case IDQ_warn_step_throw  : return "warn_step_throw"; // 126655 configure capabilities
    case IDQ_set_libmode : return "set_libmode"; 
    case IDQ_get_status : return "get_status";
    case IDQ_get_threads : return "get_threads";
    case IDQ_get_num_threads : return "get_num_threads";
    case IDQ_get_active_thread : return "get_active_thread";
    case IDQ_set_active_thread : return "set_active_thread";
    case IDQ_find_exec_thread :  return "find_exec_thread"; // query all threads to find the exec thread
    case IDQ_exec_thread_state :  return "exec_thread_state"; // what is the exec thread doing  
    case IDQ_exec_thread_message :  return "exec_thread_message"; // why the exec thread is stopped  
    case IDQ_thread_appear : return "thread_appear"; // unsolicited thread appears message 123340
    case IDQ_thread_exit:  return "thread_exit"; // unsolicited thread exit message 123340
    case IDQ_get_num_stack_levels : return "get_num_stack_levels";
    case IDQ_set_stack_levels : return "set_stack_levels";
    case IDQ_set_stack_current : return "set_stack_current";
    case IDQ_set_stack_up : return "set_stack_up";
    case IDQ_set_stack_down : return "set_stack_down";
    case IDQ_debug_stacks : return "debug_stacks";
    case IDQ_statestack : return "statestack";   // 1-20 get the thread state and stack in one command
    case IDQ_get_num_breakpoints : return "get_num_breakpoints";
    case IDQ_get_breakpoints : return "get_breakpoints";
    case IDQ_add_breakpoint : return "add_breakpoint";
    case IDQ_add_watchpoint : return "add_watchpoint";
    case IDQ_enable_breakpoint : return "enable_breakpoint";
    case IDQ_disable_breakpoint : return "disable_breakpoint";
    case IDQ_delete_breakpoint : return "delete_breakpoint";
    case IDQ_install_breakpoint: return "install_breakpoint";
    case IDQ_validate_breakpoint : return "validate_breakpoint";
    case IDQ_sync_breakpoints : return "sync_breakpoints"; 
    case IDQ_cmd_breakpoints : return "cmd_breakpoints"; // 125933
    case IDQ_load_breakpoints : return "load_breakpoints"; // load TV formatted breakpoint file 125933
    case IDQ_save_breakpoints : return "save_breakpoints"; // save TV formatted breakpoint file 125933
    case IDQ_restore_breakpoints : return "restore_breakpoints"; //1-19
    case IDQ_stepoff_enable : return "stepoff_enable"; //3-5 stepoff to nowhere breakpoint enable
    case IDQ_stepoff_disable : return "stepoff_disable"; //3-5 stepoff to nowhere breakpoint disable
    case IDQ_set_where : return "set_where";
    case IDQ_set_stop : return "set_stop";
    case IDQ_set_cont : return "set_cont";
    case IDQ_set_step : return "set_step";
    case IDQ_set_next : return "set_next";
    case IDQ_set_finish : return "set_finish";
    case IDQ_set_until : return "set_until";
    case IDQ_set_stepi : return "set_stepi";
    case IDQ_set_nexti : return "set_nexti";
    case IDQ_set_pc : return "set_pc"; // 126217 move execution pointer
    case IDQ_set_focus :  return "set_focus"; // 12-15 explict set focus
    case IDQ_set_jump :  return "set_jump"; // 12-8 Jump to a function and run 132560
    case IDQ_set_eval : return "set_eval";
    case IDQ_set_print : return "set_print";
    case IDQ_set_dasvget : return "set_dasvget";
    case IDQ_set_assign : return "set_assign";
    case IDQ_set_what : return "set_what";
    case IDQ_set_mem : return "set_mem";
    case IDQ_set_locals : return "set_locals";
    case IDQ_set_globals : return "set_globals";
    case IDQ_set_dlls : return "set_dlls";
    case IDQ_set_newlibs : return "set_newlibs";
    case IDQ_set_paths: return "set_paths"; // set paths so debugger can find source files 126931
    case IDQ_set_sv : return "set_sv";
    case IDQ_get_sv : return "get_sv";
    case IDQ_custom_procs: return "custom_procs"; // install custom debugger commands 126655
    case IDQ_custom_focus: return "custom_focus"; // custom thread id focus behavior 126655 
    case IDQ_custom_reset: return "custom_reset"; // custom reset behavior 126655
    case IDQ_custom_sync: return "custom_sync"; // custom gui resync behavior 126655
    case IDQ_event_msg : return "event_msg";    //12-14-09  base event if we dont know...
    case IDQ_event_segflt : return "event_segflt"; // segmentation fault
    case IDQ_event_brkpt : return "event_brkpt"; // breakpoint hit
    case IDQ_event_tappear : return "event_tappear"; // thread appears
    case IDQ_event_texit : return "event_texit"; // thread exits
    case IDQ_event_tstop  : return "event_tstop"; // thread stopped
    case IDQ_event_newlib  : return "event_newlib"; // new library
    case IDQ_event_init : return "event_init";      //12-16 initialization failures
    case IDQ_set_spare1 : return "set_spare1";
    case IDQ_set_spare2 : return "set_spare2";
    case IDQ_set_spare3 : return "set_spare3";
    case IDQ_set_spare4 : return "set_spare4";
    case IDQ_set_spare5 : return "set_spare5";
    case IDQ_set_spare6 : return "set_spare6";
    case IDQ_set_spare7 : return "set_spare7";
    case IDQ_set_spare8 : return "set_spare8";
    case IDQ_set_spare9 : return "set_spare9";
    case IDQ_get_spare1 : return "get_spare1";
    case IDQ_get_spare2 : return "get_spare2";
    case IDQ_get_spare3 : return "get_spare3";
    case IDQ_get_spare4 : return "get_spare4";
    case IDQ_get_spare5 : return "get_spare5";
    case IDQ_get_spare6 : return "get_spare6";
    case IDQ_get_spare7 : return "get_spare7";
    case IDQ_get_spare8 : return "get_spare8";
    case IDQ_get_spare9 : return "get_spare9";
    case IDQ_rev_threads: return "rev_threads"; //1-18 rev up (restart) the non focused threads
    case IDQ_user_reset :  return "user_reset"; //126655 user pressed reset
    case IDQ_set_reset :  return "set_reset";  //1-14 reset requested from within the tool
    case IDQ_set_user : return "set_user";
    case IDQ_set_execout : return "set_execout";
    case IDQ_set_locals_outline: return "set_locals_outline";
    case IDQ_set_suspend : return "set_suspend"; //126655 suspend unison 
    case IDQ_end_suspend :  return "end_suspend"; //1-8 pseudo command to stop suspend state in stream
    case IDQ_set_service : return "set_service";
    case IDQ_set_sync : return "set_sync";
    case IDQ_set_utlrt_up : return "set_utlrt_up";
    case IDQ_set_utlrt_down: return "set_utlrt_down";
    case IDQ_empty : return "empty";
    case IDQ_unknown : return "unknown";
    default : return "default";
    }  
  return "";
}



CommandPackage::CommandPackage() 
  :
  m_reason (IDQ_unknown),
  m_timestamp(),
  m_command(),
  m_args(),
  m_response_handle (0),     // the current response handle, our response 
  m_sync(false),
  m_user_hook(-1)
{
}

CommandPackage::~CommandPackage() 
{
}

const CommandPackage& CommandPackage::operator= (const CommandPackage  &other)  // assign operator 
{
  // Check for self-assignment!
  if (this == &other) // Same object?
    return *this;     // Yes, so skip assignment, and just return *this.

  m_reason = other.m_reason;
  m_timestamp = other.m_timestamp;
  m_command = other.m_command;
  m_args = other.m_args;
  m_response_handle = other.m_response_handle;
  m_sync = other.m_sync;
  m_user_hook = other.m_user_hook;
  return *this;
}

void CommandPackage::DebugDump()   // 12-14
{
  wxLogMessage(wxT("     CommandPackage::DebugDump() reason=%s (%d)"), IdeDebuggerQueryName(m_reason), m_reason ); 
  wxLogMessage(wxT("     CommandPackage::DebugDump() command=%s"), m_command.c_str() ); 
  wxLogMessage(wxT("     CommandPackage::DebugDump() args=%s"), m_args.c_str() ); 
  wxLogMessage(wxT("     CommandPackage::DebugDump() m_sync = %d"), m_sync ); 
  wxLogMessage(wxT("     CommandPackage::DebugDump() m_response_handle = %d"), m_response_handle ); 
  wxLogMessage(wxT("     CommandPackage::DebugDump() time started=%s"), m_timestamp.Format("%H:%M:%S.%l").c_str() ); 
  wxLogMessage(wxT("     CommandPackage::DebugDump() m_user_hood=%d"), m_user_hook );
}

void CommandPackage::setCommand ( const wxString &cmd ) 
{
  m_command = cmd; 
}

const wxString &CommandPackage::getCommand() const
{
  return m_command; 
}

void CommandPackage::setArgs ( const wxString &arrg ) 
{
  m_args = arrg; 
}

const wxString &CommandPackage::getArgs() const
{
  return m_args; 
}


void CommandPackage::setTimestamp  ( const wxDateTime &tsx ) 
{
  m_timestamp = tsx; 
}

const wxDateTime &CommandPackage::getTimestamp() const
{ 
  return m_timestamp;
}

void CommandPackage::setReason ( IdeDebuggerQuery reason ) 
{ 
  m_reason = reason; 
}

IdeDebuggerQuery CommandPackage::getReason() const
{
  return m_reason;
}

void CommandPackage::setResponseHandle (int value ) 
{
  m_response_handle = value;
}


void CommandPackage::setSync (int syncr )
{
  m_sync = syncr;
}

int CommandPackage::getSync() const
{
  return m_sync;
}



ResponsePackage::ResponsePackage()
  :
  m_reason (IDQ_unknown),
  m_timestamp(),
  m_response(),
  m_cresult((int)false),                //4-9-10 what the command resultwas  
  m_rresult((int)false ),                //12-18 what the response result was  
  m_user_hook(-1)
{
}

ResponsePackage::~ResponsePackage()
{
  m_response.Empty();
}

void ResponsePackage::DebugDump()   // 12-14
{
  wxLogMessage(wxT("      ResponsePackage::DebugDump() reason=%s (%d)"), IdeDebuggerQueryName(m_reason), m_reason ); 
  wxLogMessage(wxT("      ResponsePackage::DebugDump() cmdresult=%d, respresult=%d"), m_cresult, m_rresult); 
  wxLogMessage(wxT("      ResponsePackage::DebugDump() time completed=%s"), m_timestamp.Format("%H:%M:%S.%l").c_str() ); 
  wxLogMessage(wxT("      ResponsePackage::DebugDump() %zu lines :"), m_response.GetCount() ); 
  wxLogMessage(wxT("      ResponsePackage::DebugDump() m_user_hood=%d"), m_user_hook );

  int nn = 0;
  for ( nn=0; nn< m_response.GetCount(); nn++)
    wxLogMessage( wxT( "      ResponsePackage::DebugDump() line[%d] = `%s` "),
		  nn, m_response[nn].c_str() );
}

void ResponsePackage::setResponse ( const wxString &str, int num ) 
{
  m_response.Insert(str, num);
}

const wxString &ResponsePackage::getResponse( int num ) 
{
  return m_response.Item(num);  
}

int ResponsePackage::numLines() 
{
  return m_response.GetCount();  
}

void ResponsePackage::setTimestamp  ( const wxDateTime  &tsx ) 
{
  m_timestamp = tsx; 
} 


void ResponsePackage::setReason ( IdeDebuggerQuery reason ) 
{
  m_reason = reason; 
} 

IdeDebuggerQuery ResponsePackage::getReason()
{
  return m_reason;
}

void ResponsePackage::setResult ( int res ) //12-18
{
  m_rresult = res;
}


void  ResponsePackage::setCResult ( int res )  // 4-9 command result
{
  m_cresult = res;
}

int ResponsePackage::getCResult()  // 4-9 command result
{
  return m_cresult;
}

//  #####      #      ##    #        ####    ####    ####
//  #    #     #     #  #   #       #    #  #    #  #
//  #    #     #    #    #  #       #    #  #        ####
//  #    #     #    ######  #       #    #  #  ###       #
//  #    #     #    #    #  #       #    #  #    #  #    #
//  #####      #    #    #  ######   ####    ####    ####

/** creates the debug rinning process dialog box, which lists the 
    current programs running on the local workstation and lists
    the process id, program name and arguments. the user selects
    one and presses ok to debug that process.
    @param parent is the parent window needed to spawn the dialog from
    @param client is a IdeDebugClient that will fill in the name,pid and
    argument from a successful selection.
    @return returns a valid pid or 0 if they cancel or closed the dialog 
    without making a selection.
*/
int make_debug_other_dialog( IdeFrame *parent, IdeDebugClient *client )
{	   
  int returncode = wxID_ANY;  // the results of the dialog box interaction

  // + Means expand the control / sizer
  // ',' digit Means grow with a proportion size
  // <  Align sizer or window to the left
  // >  Align sizer or window to the right 
  // _  	Align sizer or window to the bottom
  // ^  	Align sizer or window to the top
  // |  Align sizer or window centered, vertically
  // -  Align sizer or window centered, horizontally
  // '%w' {SIZERFLAGS} default window sizer flags are altered for the sizer it is in only!
  // '%s' {SIZERFLAGS} The default sizer flags are altered for the sizer it is in only! 
  // '#' [ {QUOTED_TEXT} ] [ {SIZERFLAGS} ] '=' {SIZER}  panel 
  // 'T{' [ {PANEL}+ ] '}' [ {SIZERFLAGS} ] wxNotebook is a collection of panels, each having a sizer.
  // '$'{NUMBER} [ {SIZERFLAGS} ] window substitute for controls not in guibuilder
  // .tlrb  = border on top, left, right, bottom  a=all, number in front of .[ablrt] = width
  // []:token = get handle to control
 
  IdePsList *myps = new IdePsList ( parent, wxID_ANY, wxDefaultPosition, wxDefaultSize,  
				    wxLC_REPORT | wxLC_NO_HEADER | wxLC_VIRTUAL );
  wxGuiBuilder gbf(           
  "  V{                                                                         "
  "    H{                                                                       "
  "        $1+,2                                                                "
  "     }+,2                                                                    "
  "    H{ [_CANCEL_][_OK_] }                                                   "
  "   }+,2                                                                      "
  );    
    
  gbf << wxGbWindowStub(1, myps );
 
  signed int def_x = -1, def_y = -1, def_w = 640, def_h = 400; // do dialog size, pos
  if ( parent->GetSettings()->IsOk ("/DebugOtherDialog/x") == wxConfigBase::Type_Integer )
    def_x = parent->GetSettings()->GetLong ( "/DebugOtherDialog/x" );
  if ( parent->GetSettings()->IsOk ("/DebugOtherDialog/y") == wxConfigBase::Type_Integer )
    def_y = parent->GetSettings()->GetLong ( "/DebugOtherDialog/y" );
  if ( parent->GetSettings()->IsOk ("/DebugOtherDialog/w") == wxConfigBase::Type_Integer )
    def_w = parent->GetSettings()->GetLong ( "/DebugOtherDialog/w" );
  if ( parent->GetSettings()->IsOk ("/DebugOtherDialog/h") == wxConfigBase::Type_Integer )
    def_h = parent->GetSettings()->GetLong ( "/DebugOtherDialog/h" );

  wxDialog *dlg = new wxDialog( parent, -1, 
				wxT("Debug Other Program"),
				wxPoint(def_x,def_y),
				wxSize(def_w,def_h),
				wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );
  if( gbf.Build(dlg, wxID_ANY))
    {
      //no, this overrides the sizes we set, grrrr  dlg->SetSizerAndFit(gbf.GetSizer());
      dlg->SetSizer(gbf.GetSizer());
      dlg->SetMinSize ( wxSize(640,400) );  //no. dlg->GetClientSize() );
      if (def_x == -1 && def_y == -1 ) // center it, if it has not been touched
	      dlg->Centre(); 

      //
      // this is equivelent to the "map" function ... fill in the controls states/data
      //      

      wxString cmd = "ps -xo pid,cmd --no-heading"; // command, fish in config for changes

      if ( parent->GetSettings()->IsOk ("/DebugOtherDialog/cmd") == wxConfigBase::Type_String )
	     cmd = parent->GetSettings()->GetString ( "/DebugOtherDialog/cmd" );

      PsProcess *cprocess = new PsProcess ( parent, myps, cmd );
      if (cprocess)
	{
	  int pidx = wxExecute( cmd, wxEXEC_ASYNC, cprocess );
	  if ( !pidx )
	    {
	      wxLogError( _T("Execution of '%s' failed."), cmd.c_str() );
	      delete cprocess;
	    }
	  else parent->RegisterProcess(cprocess);
	}
 
      //
      // end "map" function ...
      //

      {
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      returncode = dlg->ShowModal();  // show dialog and capture results 
      }
       
      wxSize xsize = dlg->GetSize();
      wxPoint xpos = dlg->GetPosition();
      parent->GetSettings()->ObtainLong ("/DebugOtherDialog/x", 0, xpos.x );
      parent->GetSettings()->ObtainLong ("/DebugOtherDialog/y", 0, xpos.y );
      parent->GetSettings()->ObtainLong ("/DebugOtherDialog/w", 0, xsize.GetWidth() );
      parent->GetSettings()->ObtainLong ("/DebugOtherDialog/h", 0, xsize.GetHeight() );
        
      if ( returncode == wxID_CANCEL || returncode == wxID_ANY ) // cancel or escape
	return 0; // do nothing
      else if ( returncode == wxID_OK ) // let it fall thru to the text control's value
	{
	  // take entered data and do the job. 
	  wxListItem xinfo; 
	  signed int item = -1; 
	  item = myps->GetNextItem( item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED); 
	  // wxLogMessage(wxT("item = %d"), item  );
	  if (item > -1 )
	    {
	      xinfo.SetId( item ); // set the index
	      xinfo.SetColumn(0); // set the duration column
	      xinfo.SetMask( wxLIST_MASK_TEXT ); // enable GetText()
	      myps->GetItem(xinfo); // get the item from the list 

	      // wxLogMessage(wxT("selection = %s"),xinfo.GetText().c_str() );
	      int nn = myps->decode_pid_line ( xinfo.GetText() );
	      // wxLogMessage(wxT("picked pid %d "), nn );

	      //stuff IdeDebugClient
	      if (client)
		{
		  client->SetPid( nn );
		  // get this from the xinfo.GetText() 
		  int count = 0;
		  wxString str = xinfo.GetText();

		  // wxLogMessage(wxT("str1 = %s"), str.c_str() ); 

		  wxStringTokenizer tkz( str, wxT(" ")); 
		  while ( tkz.HasMoreTokens() ) 
		    { 
		      wxString token = tkz.GetNextToken();  // process token here 
		      if (count == 0 ) // ignore pid, we already have that
			{ 
			  str.Replace( token, "", false ); // remove it from string
			  //  wxLogMessage(wxT("str2 = %s"), str.c_str() ); 
			}  
		      else if (count == 1)  // 1 = program name
			{ 
			  client->SetName(token);
			  str.Replace( token, "", false ); // remove it from string
			  //  wxLogMessage(wxT("str3 = %s"), str.c_str() ); 
			}
		      else if (count == 2) // 2+ the command string
			{
			  str.Trim(false);
			  client->SetCommand (str); 
			  //  wxLogMessage(wxT("str4 = %s"), str.c_str() ); 
			}
		      count++; // everything else doesnt matter
		    }
 		 
		  // calc this with a system call???
// 		  wxArrayString results;
// 		  wxString cmd;
// 		  cmd.Printf ( "`which %s`", client->GetName().c_str() );
// 		  wxLogMessage(wxT("cmd = %s"), cmd.c_str() ); 
// 		  if ( wxExecute( cmd, results, 0 ) )
// 		    if (results.GetCount() > 0 )
// 		      {
// 			wxLogMessage(wxT("cmdres= %s"), results[0].c_str() ); 
// 			client->SetPath ( results[0] );
// 		      }
// 		    wxLogMessage(wxT("client path = %s"), client->GetPath().c_str()  ); 

#ifdef DEBUGSPAM
		    wxLogMessage(wxT("make_debug_other_dialog clientname = %s"), client->GetName().c_str()); 
 		    wxLogMessage(wxT("make_debug_other_dialog clientcmd = %s"), client->GetCommand().c_str()); 
		    wxLogMessage(wxT("make_debug_other_dialog clientpid = %d"), client->GetPid()); 
#endif
		}
	      return nn;
	    }
	}
    }
  return 0; // failed
}


// ============================================================
//
// DataHistoryBlob class
//
// ============================================================

DataHistoryBlob::DataHistoryBlob(const wxString &name,
		   const wxString &value,
		   const wxString &contxt,
		   svTransport *svp )  ///< DataHistoryBlob ctor
: m_name(name),
  m_value(value),
  m_context(contxt),
  m_timestamp(0), // encode NOW
  m_fresh(0),
  m_data_type(0),
  m_svptr(svp)
{
  // SOME GENIUS is passing in the encoded "var = value" string
  // instead of them separated, take them apart here.... HACK
  // EVEN though the genius may have the correct things cached somewhere.
  m_value = m_name.AfterFirst ('=');
  m_name = m_name.BeforeFirst ('='); 
  m_name = m_name.Trim(); 
  m_name = m_name.Trim(false); 
  
  if ( m_svptr )
    {
      m_timestamp = m_svptr->getTimestamp();
    }  
}

DataHistoryBlob::~DataHistoryBlob()  ///< DataHistoryBlob dtor
{
  if (m_svptr)
    delete m_svptr;
  m_svptr = NULL;
}
 
// string for DataHistoryList row, later this will
// grow up to be an insightful display
const wxString &DataHistoryBlob::GetAnyString()  
{
  m_context = m_name;
  return m_context;
}




////////////////////////////////////////////////////////////////////////////
//
//
//  debuggerController 
//
//
////////////////////////////////////////////////////////////////////////////
debuggerController::debuggerController(debuggerProcessInterface *procintf )
  : m_proci (procintf) 
{ 
}

debuggerController::~debuggerController() 
{ 
  m_proci = NULL;
  
#if 0
  // fprintf ( stderr, "debuggerController::~debuggerController() called\n");
  wxLogMessage(wxT("%s debuggerController::~debuggerController()  done "), 
	       wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
#endif
}
 
debuggerProcessInterface *debuggerController::get_proci()
{
  return m_proci;
}

// set parent document
IdeDebugDocument *debuggerController::get_parent()  
{
  if (m_proci) return m_proci->get_document();
  return NULL;
}
void debuggerController::send_interrupt()  //12-22
{
}
// do a command by defined wxwidgets id
std::shared_ptr<CommandPackage> debuggerController::menu_cmd( wxWindowID )  
{
  return NULL; // base class fails
}
// with and additional int arg
std::shared_ptr<CommandPackage>  debuggerController::menu_cmd_int(wxWindowID, int ) 
{
  return NULL; // base class fails
}
// with and additional int arg
std::shared_ptr<CommandPackage>  debuggerController::menu_cmd_string(wxWindowID, const wxString & ) 
{
  return NULL; // base class fails
}
// enter a command as on the debugger command line
std::shared_ptr<CommandPackage>  debuggerController::user_command ( const wxString & )  
{
  return NULL; // base class fails
}

// debugger execution control  
std::shared_ptr<CommandPackage>  debuggerController::attach(int target_pid) // halt the debugger
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::stop() // halt the debugger
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::run()  // rerun the executable 
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::cont() // resume program execution
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::step() // execute to the next line of source (number of steps)
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::next() // continue to next source line in the current stack frame
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::finish() // continue execution until just after the func in the sel stack frame
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::until(const wxString &until) //continue execution until a src line is reached past the current line
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::stepi() // execute one machine instruction
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::nexti() // execute one machine instruction, if it is a func, proceed until func returns
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::set_pc(const wxString &exec_thread, const wxString &untilLocation) // 126217 UTL TestTool move the execution pointer
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::stackup()   // move up in the stack
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::stackdown() // move down in a stack
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::getThreads() // returns thread composition to db
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::getLocals() // returns local variables to db
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::getStack() // returns call stack(s) to db
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::dumpStacks() // dumps all of utlrt stacks
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::getBreakpoints() // returns breakpoints to db
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::unBreakpoint(int) // return from unison breakpoint experiment
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::printVariable(const wxString &)  // print "something"
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::printDASVGet(int handle, const wxString &str)
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::setVariable(const wxString &,const wxString & )  // set "something" to "something"
{
  return NULL; // base class fails
}

std::shared_ptr<CommandPackage>  debuggerController::setBreakpoint(int, const wxString &, const wxString &, const wxString &) // sets breakpoints line, file
{
  return NULL; // base class fails
}

std::shared_ptr<CommandPackage> debuggerController::getThreadStatus() // returns debugger operational status
{
  return NULL; // base class fails
}

std::shared_ptr<CommandPackage>  debuggerController::setBreakFunction(const wxString &, const wxString &, const wxString &) // sets breakpoints by func, file
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::setBreakEnable ( int, int )  // enable, disable breakpoints handle,state
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::deleteBreakpoint ( int ) // delete breakpoint by "handle"
{
  return NULL; // base class fails
}
// a meta command to enable/disable breakpoints because if you 
// send the denable commands in sequentially, it skips every other one
std::shared_ptr<CommandPackage>  debuggerController::setBreakCommand ( const wxString & ) 
{
  return NULL; // base class fails
}  
std::shared_ptr<CommandPackage>  debuggerController::loadBreakpointFile (  const wxString & ) //125933 
{
  return NULL; // base class fails
}  
std::shared_ptr<CommandPackage>  debuggerController::saveBreakpointFile (  const wxString & )  //125933 
{
  return NULL; // base class fails
}  
std::shared_ptr<CommandPackage>  debuggerController::syncBreakpoints ()  //125933 
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::findExecThread()  // process to find exec thread 125695
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::execThreadState()  // exec thread state 125695
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::execThreadMessage()  // exec thread message 125695
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::user_reset() // 126655 the user pressed reset on optool
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage> debuggerController::press_reset() //1-14 solicit reset in tool
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::set_paths(const wxString &)  // 126931 fix paths in debugger  
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::warn_step_throw() // 126655 configure debugger capabilities
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::custom_procs()  // install custom debugger commands 126655
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::custom_focus ( pthread_t )  // custom thread id focus behavior 126655 
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::custom_reset()  // custom reset behavior 126655
{
  return NULL; // base class fails
}
std::shared_ptr<CommandPackage>  debuggerController::custom_sync()  // custom gui resync behavior 126655
{
  return NULL; 
}
std::shared_ptr<CommandPackage> debuggerController::setStackLevels ( const wxString &levels ) 
{
  return NULL; 
}
std::shared_ptr<CommandPackage> debuggerController::set_focus(const wxString &)
{
  return NULL;
}
std::shared_ptr<CommandPackage> debuggerController::execOutline(const wxString &libPath, const wxString &callbackName)
{
  return NULL;
}
std::shared_ptr<CommandPackage> debuggerController::getLocalsOutline(IdeOutlineService *outlineService, const wxString &lib, const wxString &callback, bool unisonBreak)
{
  return NULL;
}
std::shared_ptr<CommandPackage> debuggerController::start_service_loop ()  //1-7  
{
  return NULL;
}
//1-8 pseudo command to stop suspend state in the command stream 
std::shared_ptr<CommandPackage> debuggerController::stop_service_loop() 
{
  return NULL; 
} 
std::shared_ptr<CommandPackage> debuggerController::rev_threads() //1-18 rev up (restart) the non focused threads 
{
  return NULL;
}
std::shared_ptr<CommandPackage> debuggerController::restore_brkenable() //1-19 restore enable setting for brkpts after reset 
{
  return NULL;
}
std::shared_ptr<CommandPackage> debuggerController::statestack()  // 1-20 get the thread state and stack in one command
{
  return NULL;
}
std::shared_ptr<CommandPackage> debuggerController::stepoff_enable() //3-5 stepoff to nowhere breakpoint enable
{
  return NULL;
}
std::shared_ptr<CommandPackage> debuggerController::stepoff_disable() //3-5 stepoff to nowhere breakpoint disable
{
  return NULL;
}
std::shared_ptr<CommandPackage> debuggerController::stepoff_init(const wxString &)  //3-5 intall magic breakpoint 
{
  return NULL;
}

/////////////////////////////////////////////////////////////////////
//
//
//  debuggerProcessInterface
//
//
////////////////////////////////////////////////////////////////////////////
//   int m_debugger_pid;       // debugger pid
//   wxString m_debugger_name; // debugger name
//   int m_target_pid;         // target pid
//   wxString m_target_name;   // target name
//   wxString m_target_args;   // target program arguments
//   int m_debugger_status;    // status for the interface to the debugger

/** sets the debugger interface status for internal
    and derived class usage
    @param  IdeDebuggerState to set the state to.
    @return returns 0 if the value was set, 1 if the call failed.
*/
int debuggerProcessInterface::set_debugger_status( IdeDebuggerState ) 
{
  return DFUNC_FAIL; // base class fails.
} 

/** detach debugger from target program and leave debugger running, 
    no questions asked. This call must make every effort to succeed.
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int debuggerProcessInterface::detach_program_nq() 
{
  return DFUNC_FAIL; // base class fails.
} 

/** Kill debugger and clean up. This call must make every 
    effort to succeed.
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int debuggerProcessInterface::kill_debugger_nq()  
{
  return DFUNC_FAIL; // base class fails.
} 

debuggerProcessInterface::debuggerProcessInterface(IdeDebugDocument *doc) 
  :
  m_debugger_pid (-1),  // debugger pid
  m_debugger_name(),    // debugger name
  m_target_pid(-1),     // target pid
  m_target_name(),      // target name
  m_target_args(),      // target program arguments
  m_debugger_status(EVM_DebuggerOff), // status for the interface to the debugger
  m_from_lines(),       // line collection from debugger stdout
  m_parent(doc),        // parent document
  // m_commands(),         // command fifo 
  m_uresponses(),        // user response fifo  
  m_sresponses(),        // service response fifo  
  m_post_command(NULL),
  m_last_uresponse(),
  m_last_sresponse(),
  m_got_cmd(0), 
  m_got_uresp(0), 
  m_got_sresp(0),
  m_attach_state(0),
  m_utl_idedata(NULL),
  m_basicvar_ptr(NULL),
  m_sv_handle_name(""),
  m_echo_debug(0),
  m_svptr(NULL),
  svptr_interlock(false),
  m_internal_debug(0), // for internal debugging 125621
  m_exit_timeout(106000),     
  m_sync1_timeout(666660),  
  m_sync2_timeout(666660),
  m_stack_levels(6),     // limit the numbers for better thruput.  125621
  m_debug_chatter(NULL),  // 126655 make transcript file of debugger io 12-8-09 VG
  m_in_suspend(IDE_SUSPEND_INIT), //1-7 flag to see if we have set the utlrt service loop,
  m_in_reset(IDE_RESET_OFF),     //1-7 in reset flag -do nothing while in this state, besides get out of the way
  m_walk_code(REACH_CODE_OFF),   //1-7 flag to trace debugger command until it reaches the code
  m_thread_flux (0), // 1-19
  m_debuggerlog(false), //1-25 log input and output from controlled debugger
  m_reset_requested (false), // 137088, true when a reset request is detected by the TestTool.
  m_outlineService(NULL),
  m_outlineLib(""),
  m_outlineCallback(""),
  m_iTimerValNum (0),
  debuggerType(TYPE_NONE)
{
}

debuggerProcessInterface::~debuggerProcessInterface()
{
  stop_suspend(); //126655  stop service loop, if not already stopped
 
  kill_debugger_nq();
   
  if (m_utl_idedata) delete m_utl_idedata;
  m_utl_idedata = NULL;
  
  m_parent = NULL;
  if (m_debugger_pid != 0)
    stgcore::Encryption::DisallowPid(m_debugger_pid);

#if 0
  //fprintf ( stderr, "debuggerProcessInterface::~debuggerProcessInterface() called\n");
  wxLogMessage(wxT("%s debuggerProcessInterface::~debuggerProcessInterface() done "), 
	       wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
#endif
}

// returns pointer to controller
debuggerController *debuggerProcessInterface::get_controller()   
{
  if (m_parent) 
    return m_parent->GetController();
  return NULL;
}

int debuggerProcessInterface::getInSuspend() const  //1-7
{
  return m_in_suspend;
}
int debuggerProcessInterface::getInReset() const //1-7
{
  return m_in_reset;
}
int debuggerProcessInterface::getInWalk() const //1-7
{
  return m_walk_code;
}
void debuggerProcessInterface::setInSuspend(int nn)  //1-7
{
  m_in_suspend = nn;
}
void debuggerProcessInterface::setInReset(int nn)  //1-7
{
  m_in_reset = nn;
}
void debuggerProcessInterface::setInWalk(int nn)  //1-7
{
  m_walk_code = nn;
}

//126655 initiate service loop, if not already set
//12-23 hey, genius... if the debugger state is NOT EVM_DebuggerTargetStopped
// then do not go into suspend
void debuggerProcessInterface::set_suspend()  
{
  if( get_document()->getDebugDebug() > 0 )
    wxLogMessage(wxT("debuggerProcessInterface::set_suspend() suspend state = %d at %s"), 
		 getInSuspend(),
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str()  );
  
  IdeDebuggerState dstat = get_status(); 
  if ( (getInSuspend() != IDE_SUSPEND_ON ) &&
       (dstat == EVM_DebuggerTargetStopped))
    {
#if 0 //1-22 no evidence this fixes the issue
      //1-22 rev up (restart) the non focused threads 
      std::shared_ptr<CommandPackage> cmdr = get_controller()->rev_threads();  
      if ( cmdr ) get_document()->pushCommand ( cmdr );  // issue command 
#endif

      //1-7 stream command to start service loop
      std::shared_ptr<CommandPackage> cmd = get_controller()->start_service_loop();
      if (cmd) get_document()->pushCommand ( cmd );  // push the command
    } 
  if( get_document()->getDebugDebug() > 0 )
    wxLogMessage(wxT("debuggerProcessInterface::set_suspend() suspend state = %d at %s sem = %d"), 
		 getInSuspend(),
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),SharedMemory::Locked()  );
}

void debuggerProcessInterface::stop_suspend( bool force ) //126655  stop service loop, if not already stopped
{ 
   if( get_document() && get_document()->getDebugDebug() > 0 )
    wxLogMessage(wxT("debuggerProcessInterface::stop_suspend(%s) suspend state = %d trsp = %d sem=%d "), 
		 force?"true":"false", getInSuspend(), tr_sp->run_mode_flag, SharedMemory::Locked());
  
   IdeDebuggerState dstat = get_status(); 
   if ( (getInSuspend() != IDE_SUSPEND_OFF)                // internal state
       || ((dstat == EVM_DebuggerTargetStopped) && 
	   (tr_sp->run_mode_flag == EVx_EXEC_BREAKPOINT) && //1-21 tr_sp state
           (EV_CURTP->GetState() == EV_TP_CADENCE_BREAK))   // only at ide breakpoint
       || force                                          // programmer just wants it to stop
       )
    { 
      UTL_IDEData* idedata = GetUtlIdedata(); 
      if (idedata)
	{  
 	  if( get_document() && get_document()->getDebugDebug() > 0 )
	    wxLogMessage( wxT("%s ** calling UTL_IDE_EXIT_SERVICE in debuggerProcessInterface::stop_suspend()"), 
			 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	  idedata->SendCommand( UTL_IDE_EXIT_SERVICE ); // shut down ide service breakpoint
	  setInSuspend (IDE_SUSPEND_OFF);
 	}
    }
  if( get_document() && get_document()->getDebugDebug() > 0 )
    wxLogMessage(wxT("debuggerProcessInterface::stop_suspend(%s)end sem=%d "), 
		 force?"true":"false", SharedMemory::Locked());

}

void debuggerProcessInterface::setDup(IdeDebugDocument * doc, int level)
{
    
    std::shared_ptr<CommandPackage> cmd = std::make_shared<CommandPackage>();
    if ( cmd  && doc)
    {
        wxString comm= wxString("dup ") << level; 
        cmd->setCommand (comm);
        cmd->setReason ( IDQ_empty );
        doc->pushCommand ( cmd );
    }
}

// decode and process a response 
int debuggerProcessInterface::handleResponse ( int, CommandPackage const& )
{
  return DFUNC_FAIL; // base class fails.
}
//12-14
int debuggerProcessInterface::handleEvent ( int, IdeDebuggerQuery, const wxString & )  // decode and process a event
{
  return DFUNC_FAIL; // base class fails.
}
// issue a command from the fifo to the debugger
void debuggerProcessInterface::IssueCommand ( std::shared_ptr<CommandPackage>  ) 
{
}
int debuggerProcessInterface::getUserResponseHandle()
{
  return m_got_uresp;
}
// for debugger initialization sequencing
void debuggerProcessInterface::SetAttachState( int state )   
{
  m_attach_state = state;
}
// attach sequencing status
int debuggerProcessInterface::GetAttachState()  
{
  return m_attach_state;
}


// Debug Functions
int debuggerProcessInterface::clockG(){
	if (m_internal_debug > 0)
	{
		timeval a;
		gettimeofday (&a,0);
		int time = a.tv_sec * 1000000 + a.tv_usec;
		return time/1000;
	}
	return 0;
}		

int clockG();
void debuggerProcessInterface::clockStart(const wxString& strTitle)
{
	if (m_internal_debug > 0)
	{
		m_iTimerValNum = 0;
		m_clockTitles.Empty(); 
		m_clockTitles.Add(strTitle);
		m_iTimerValue[m_iTimerValNum] = clockG();
	}
}
void debuggerProcessInterface::clockSplit(const wxString& strTitle, bool tv)
{
	if (m_internal_debug > 0)
	{
		if(m_iTimerValNum == -1)
		{
			fprintf(stderr, "clockSplit(%s) ERROR - Timer is not started <<<<<<<<<<<<<<<<<<<\n", strTitle.c_str());
			return;
		}

		m_iTimerValNum++;
		m_iTimerValue[m_iTimerValNum] = clockG();
		m_clockTitles.Add(strTitle);
	}
}
void debuggerProcessInterface::clockStop(const wxString& strTitle, bool tv)
{
	if(m_internal_debug > 0)
	{
		if(m_iTimerValNum == -1)
		{
			fprintf(stderr, "clockStop(%s) ERROR - Timer is not started <<<<<<<<<<<<<<<<<<<\n", strTitle.c_str());
			return;
		}

		int diffmsProcMs;
		int iHours;
		int iMinutes;
		int iSeconds;
		int iMseconds;
		wxString token1;
		wxString token2;

		m_iTimerValNum++;
		m_iTimerValue[m_iTimerValNum] = clockG();
		m_clockTitles.Add(strTitle);

		for(int i = 0; i < m_iTimerValNum; i++)
		{
			diffmsProcMs   = (m_iTimerValue[i+1] - m_iTimerValue[i]);
			token1 = m_clockTitles[i]; 
			token2 = m_clockTitles[i+1]; 

			iHours = diffmsProcMs / (1000*60*60);
			iMinutes = (diffmsProcMs % (1000*60*60)) / (1000*60);
			iSeconds = ((diffmsProcMs % (1000*60*60)) % (1000*60)) / 1000;
			iMseconds = ((diffmsProcMs % (1000*60*60)) % (1000*60)) % 1000;

			fprintf(stderr, "%s - %s = %.2d:%.2d:%.2d:%.3d  ( %d ms )\n", token1.c_str(), token2.c_str(), iHours, iMinutes, iSeconds, iMseconds, diffmsProcMs);
		}

		diffmsProcMs   = (m_iTimerValue[m_iTimerValNum] - m_iTimerValue[0]);
		token1 = m_clockTitles[0]; 
		token2 = m_clockTitles[m_iTimerValNum]; 

		iHours = diffmsProcMs / (1000*60*60);
		iMinutes = (diffmsProcMs % (1000*60*60)) / (1000*60);
		iSeconds = ((diffmsProcMs % (1000*60*60)) % (1000*60)) / 1000;
		iMseconds = ((diffmsProcMs % (1000*60*60)) % (1000*60)) % 1000;

		fprintf(stderr, "summary -----------------\n");
		fprintf(stderr, "%s - %s = %.2d:%.2d:%.2d:%.3d  ( %d ms )\n", token1.c_str(), token2.c_str(), iHours, iMinutes, iSeconds, iMseconds, diffmsProcMs);
		fprintf(stderr, "-------------------------\n");
    // SPR 162300
    //fprintf(stderr, "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n");
    fprintf(stderr, "=======================================================================================\n");

		m_iTimerValNum = -1;
		m_clockTitles.Empty(); 
	}
}
// End Debug Functions


// object that interfaces to SVs and gates semaphore in utlrt
UTL_IDEData *debuggerProcessInterface::GetUtlIdedata()  
{
  return m_utl_idedata;
}

// cache sv of interest
void debuggerProcessInterface::SetSvPtr ( UTL::BasicVar * ptr, const wxString &name ) 
{
  m_basicvar_ptr = ptr;
  m_sv_handle_name = name;
}

// cache sv of interest
void debuggerProcessInterface::SetNullSvPtr () 
{
  m_basicvar_ptr = NULL;
  m_sv_handle_name.Empty();
}

// get sv handle of interest
UTL::BasicVar * debuggerProcessInterface::GetSvPtr( ) 
{
  return m_basicvar_ptr;
}

const wxString &debuggerProcessInterface::GetSvName()
{
  return m_sv_handle_name;
}

bool debuggerProcessInterface::ValidSvPtr() // is cached sv handle valid ?
{
  return (m_basicvar_ptr != NULL);
}


/** Sets the parent IdeDebugDocument reference 
    @param iddoc ia a pointer to the parent IdeDebugDocument
    @return returns 0 for success, 1 method call failed
*/
int debuggerProcessInterface::register_document ( IdeDebugDocument *iddoc )
{
  m_parent = iddoc;
  if (iddoc == NULL) return DFUNC_FAIL; 
  return DFUNC_SUCCESS;
}

/** sets the name of the debugger (path?)
    @param dname is the name of the debugger
    @return returns 0 for success, 1 method call failed
*/
int debuggerProcessInterface::set_debugger_name ( const wxString &dname ) 
{
  m_debugger_name = dname;
  return DFUNC_SUCCESS; // base class succeeds
} 

/** Sets the target name (path?)
    @param dname is the name of the target process to debug
    @return returns 0 for success, 1 method call failed
    @return 
*/
int debuggerProcessInterface::set_target_name ( const wxString &dname ) 
{
  m_target_name = dname;
  return DFUNC_SUCCESS; // base class succeeds
} 

/** Sets the targets arguments
    @param dname is the string containing the target programs command line args
    @return returns 0 for success, 1 method call failed
    @return 
*/
int debuggerProcessInterface::set_target_args ( const wxString &dname )  
{
  m_target_args = dname; 
  return DFUNC_SUCCESS; // base class succeeds
} 

void debuggerProcessInterface::set_debugger_pid( int pidn )  //12-23 set debugger pid
{
  if (pidn == 0)
    stgcore::Encryption::DisallowPid(m_debugger_pid);
  else
    stgcore::Encryption::AllowPid(pidn);
  m_debugger_pid = pidn;
}

/** Return debugger pid
    @return returns the debugger pid or 0 if it is not started.
*/
int debuggerProcessInterface::get_debugger_pid() 
{
  return m_debugger_pid;
}

void debuggerProcessInterface::set_target_pid( int pidn )  //12-23 target program pid
{
  m_target_pid = pidn;
}

/** Return target program (process) pid
    @return returns the target processes pid or 0 if it is not started.
*/
int debuggerProcessInterface::get_target_pid() 
{
  return m_target_pid;
} 

/** Spawn debugger, connect up io
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int debuggerProcessInterface::spawn_debugger()  
{
  return DFUNC_FAIL; // base class fails.
} 

/** Attach to the session utlrt 
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int debuggerProcessInterface::attach_utlrt()  
{
  return DFUNC_FAIL; // base class fails.
} 

/** Attach to a specific pid instead of utlrt
    @param the pid to attach the debugger to
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int debuggerProcessInterface::attach_pid (int) 
{
  return DFUNC_FAIL; // base class fails.
} 

/** Start a program from a command
    @param is the target program name (path?)
    @param are the arguments for the target program
    @return returns 0 for success, >0 indicates at what step the
    processing failed. 
*/
int debuggerProcessInterface::run_program ( const wxString &, const wxString & ) 
{
  return DFUNC_FAIL; // base class fails.
} 

/** Detach debugger from target program, debugger is still running 
    @return returns 0 for success, >0 indicates at what step the
    processing failed. 
*/
int debuggerProcessInterface::detach_program() 
{
  return DFUNC_FAIL; // base class fails.
} 

/** Kill target program, debugger is still running
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int debuggerProcessInterface::kill_program() 
{
  return DFUNC_FAIL; // base class fails.
} 

/** Kill the debugger request 
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int debuggerProcessInterface::kill_request() 
{
  return DFUNC_FAIL; // base class fails.
} 

/** Kill the debugger, clean up
    @return returns 0 for success, >0 indicates at what step the
    processing failed.
*/
int debuggerProcessInterface::kill_debugger() 
{
  return DFUNC_FAIL; // base class fails.
} 

/** Return the debugger interface status
    @return returns the IdeDebuggerState state 
*/
IdeDebuggerState debuggerProcessInterface::get_status()  
{
  return m_debugger_status; 
} 

/** Get search path for debugger
    @return returns a list of paths the debugger uses to 
    search for programs.
*/
wxString debuggerProcessInterface::get_paths() 
{
  return wxEmptyString; // base class fails.
}

/** Set search path for debugger
    @param is a string containing the complete paths, colon separated. 
    @return returns 0 for success, 1 method call failed
*/
int debuggerProcessInterface::set_paths(const wxString &)  
{
  return DFUNC_FAIL; // base class fails.
}

/** Get source code search path for debugger 
    @return returns a list of paths the debugger uses to 
    search for source files.
*/
wxString debuggerProcessInterface::get_directories() 
{
  return wxEmptyString; // base class fails.
}

/** Set source code search path for debugger
    @param is a string containing the complete paths, colon separated.  
    @return returns 0 for success, 1 method call failed
*/
int debuggerProcessInterface::set_directories(const wxString &)  
{
  return DFUNC_FAIL; // base class fails.
}

/** Checks debugger for status changes, this method is to be
    used for polling, and if the state is different than the
    internal state, some interesting event has occured.
    @return returns the current IdeDebuggerState state   
*/
IdeDebuggerState debuggerProcessInterface::check_debugger()  
{
  return EVM_DebuggerUnknown; // base class fails.
} 
 
/** Do check on pid to see if the debugger is running
    @return returns true if the debugger is up, false if not.
*/
int debuggerProcessInterface::is_debugger_running()
{
  return false; // base class fails.
}


// how many responses have been received
int debuggerProcessInterface::numUserResponses()  
{
  return m_uresponses.size();  
}  

// how many responses have been received 
int debuggerProcessInterface::numServiceResponses()  
{
  return m_sresponses.size();  
}  

// push a new response into the fifo
void debuggerProcessInterface::pushUserResponse(std::shared_ptr<ResponsePackage> rpkg)
{ 
    m_uresponses.push_back(std::move(rpkg)); 
}

// push a new response into the fifo
void debuggerProcessInterface::pushServiceResponse(std::shared_ptr<ResponsePackage> rpkg)  
{ 
    m_sresponses.push_back(std::move(rpkg)); 
}

 
// takes response out of the fifo and puts it in m_last_response
std::shared_ptr<ResponsePackage> debuggerProcessInterface::nextUserResponse()
{
    if (m_uresponses.size() > 0) 
    {
        m_last_uresponse = m_uresponses.front(); // get top of fifo
        m_uresponses.erase(m_uresponses.begin());

        // TODO valgrind
        // now shuffle up others
        // int len =  m_uresponses.size();
        // for (int nn = 0; nn<len; nn++)
        //     m_uresponses[nn] = m_uresponses[nn+1];
    }

    return m_last_uresponse;
}

// takes response out of the fifo and puts it in m_last_response
std::shared_ptr<ResponsePackage> debuggerProcessInterface::nextServiceResponse()
{
    if (m_sresponses.size() > 0) 
    {
        m_last_sresponse = m_sresponses.front(); // get top of fifo
        m_sresponses.erase(m_sresponses.begin());

        // TODO valgrind
        // m_sresponses.Detach(0);
        // int nn = 0, len =  m_sresponses.GetCount();  // now shuffle up others
        // for ( nn = 0; nn<len; nn++)
        //     m_sresponses[nn] = m_sresponses[nn+1];
    }

    return m_last_sresponse;
}

// meta command to install breakpoint database
// in debugger once it comes online.
void debuggerProcessInterface::queue_pending_breakpoints()  
{
}

// intent to writeSV and clear 3-11-2009
void debuggerProcessInterface::setWriteSV ( svTransport *ptr )  
{
  m_svptr = ptr;
}

// check write intent 3-11-2009
bool debuggerProcessInterface::checkWriteSV() 
{
  if ( m_svptr == NULL )
    return false;
  return true;
}

bool debuggerProcessInterface::checkWriteSVLock() // check write intent 3-11-2009
{
  return svptr_interlock;
}

// returns the number of stack levels to view 125695
int debuggerProcessInterface::GetStackLevels() const   
{
  return m_stack_levels;
}

void debuggerProcessInterface::setInFlux(int nn)   //1-13 thread flux
{
  m_thread_flux = nn;
}

int debuggerProcessInterface::getInFlux()   //1-13 thread flux
{
  return m_thread_flux;
}

int debuggerProcessInterface::incFlux()  //1-13 thread flux delay mechanism
{
  if ( m_thread_flux > 0 ) m_thread_flux++;
  return m_thread_flux;
}

void debuggerProcessInterface::handleReset() //1-18 handle reset in proci
{
}
void debuggerProcessInterface::handleResetFinish() //1-19 handle reset in proci
{
}
  
void debuggerProcessInterface::StatusReport ( wxString &content )  //1-25 get data for report
{
  content.Append( "debuggerProcessInterface::StatusReport()\n" );
  content.Append ( wxString::Format (" m_debugger_pid[%d]\n", m_debugger_pid ) );
  content.Append ( wxString::Format (" m_debugger_name[%s]\n",m_debugger_name.c_str()) );
  content.Append ( wxString::Format (" m_target_pid[%d]\n", m_target_pid) );
  content.Append ( wxString::Format (" m_debugger_status[%s]\n", IdeDebuggerStateName(m_debugger_status)) );
  content.Append ( wxString::Format (" m_attach_state[%d]\n", m_attach_state) );
  content.Append ( wxString::Format (" m_in_suspend[%d]\n", m_in_suspend) );
  content.Append ( wxString::Format (" m_in_reset[%d]\n", m_in_reset) );
  content.Append ( wxString::Format (" m_walk_code[%d]\n", m_walk_code) );
  content.Append ( wxString::Format (" m_thread_flux[%d]\n", m_thread_flux) );
}

wxString debuggerProcessInterface::FormatUntilLocationString(const wxString &fName, int line)
{
  return wxString("");
}

void debuggerProcessInterface::SetOutlineService(IdeOutlineService* outlineService)
{
	m_outlineService = outlineService;
}
void debuggerProcessInterface::SetImmediateLib(const wxString &libPath, const wxString &callbackName)
{
	m_outlineLib = libPath;
	m_outlineCallback = callbackName;
}
void debuggerProcessInterface::ResetOutlineService()
{
	m_outlineService = NULL;
	m_outlineLib = wxEmptyString;
	m_outlineCallback = wxEmptyString;
}

bool debuggerProcessInterface::CanSetOutlineService()
{
	return true;//m_outlineService == NULL;// You can set new OutlineService if the pointer is NULL
}

DBG_TYPE debuggerProcessInterface::getDebuggerType()
{
	return debuggerType;
}

//   ###                   ######                                  ######
//    #     #####   ###### #     #  ######  #####   #    #   ####  #     #   ####
//    #     #    #  #      #     #  #       #    #  #    #  #    # #     #  #    #
//    #     #    #  #####  #     #  #####   #####   #    #  #      #     #  #    #
//    #     #    #  #      #     #  #       #    #  #    #  #  ### #     #  #    #
//    #     #    #  #      #     #  #       #    #  #    #  #    # #     #  #    #
//   ###    #####   ###### ######   ######  #####    ####    ####  ######    ####  CUMENT


/** constructor for the IdeDebugDocument. it creates some 
    child objects and fetches some items from program config
    "/home/val/tools/gdb-6.6.50.20070911/gdb/gdb"  -crashes utlrt at exit
    "/user/tools/LINUX/Development/gdb-6.5/bin/gdb" -crashes utlrt while running
*/
IdeDebugDocument::IdeDebugDocument():
  ewDocument(),
  m_stktable(NULL),     ///< stack data interface
  m_client(),           ///< all info about target to debug 
  m_cdpos_file(),       ///< cached current debug position file 
  m_cdpos_line(-1),     ///< cached current debug position file
  m_cdpos_sn(-1),       ///< cached current test program serial number
  m_numthreads(1),      ///< number of threads in the target program, 1 = default
  m_exec_thread(""),     ///< exec thread in the target program
  m_threadstr("d1"),    ///< string that is the exec thread handle 123340
  m_stop_message(),     ///< long form of stop message for console
  m_stop_status(),      ///< short form of stop message for status bar
  m_stack_db(NULL),     ///< stack database
  m_controller(NULL),   ///< controller to issue commands to connected debugger
  m_interface(NULL),    ///< debugger interface 
  m_process(NULL),      ///< debugger-ide process interface
  m_tip_file(),         ///< what file a debug tip was requested from
  m_tip_line(0),        ///< what line a debug tip was requested from
  m_tip_var(),          ///< the debug var requested
  m_tip_string(),       ///< the debug tip requested
  m_tip_stc(NULL),      ///< tip instigator editor pointer
  m_data_history(),     ///< debugger data history = debugDataHistory
  m_data_watch(),        ///< debugger reimplementation of watched variables = debugDataWatch
  m_debugger_inited(false),
  m_debug_debug(0),     ///< 125695 tooltips missing on tester  
  m_until_location(),   ///< 126006 run to location, can be file#line or function?
  m_suspendTimer (this, IDE_DEBUG_TIMER1),
  m_walkTimer(this, IDE_DEBUG_TIMER2), ///< 126655 countdown to warning the debugger has not reached code
  m_cmd_sent(NULL),
  m_cmd_recv(NULL),
  m_brkii(NULL),    //1-5 integrate new breakpoint subsystem
  m_brktable(NULL),  //1-6 breakpoint data interface back
  m_exec_thread_id(0), //126655
  m_suspend_time( SUSPENDTIME_REGULAR ) // 147474 initialize to default suspend mode time
{ 
  // create these objects early, they are expandable
  m_stktable = new stackTable (this);
  if (m_stktable) //1-13 turn on verbose as default for now.
    m_stktable->setVerbose(1);
  m_stack_db = new debugStacks(2);
  m_brkii = new debuggerBreakpoints; // 1-5

  set_exec_tid ( tr_sp->utl_exec_thread_id ); // 126655 monitor thread id during debug

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);  // 125695

  m_brktable = new breakpointTable (frame);
  if (frame && frame->GetSettings())
    {
      m_debug_debug = frame->GetSettings()->GetLong("/Internal/DocMgr/DebugdocDebug");
      m_suspend_time = frame->GetSettings()->GetLong("/App/Program/DebugToolTimeout"); // 147474 get configured value.
      if ( m_suspend_time < 10 ) m_suspend_time = 10;       // 147474 limit low range to 10ms
      if ( m_suspend_time > 30000 ) m_suspend_time = 30000; // 147474 limit hi range to 30s
    }

  // suspend timer is the duration after a debugger command completes to switch over to unison
  Connect( IDE_DEBUG_TIMER1, wxEVT_TIMER, wxTimerEventHandler(IdeDebugDocument::OnSuspendTimer),  NULL, this ); 
  // walk timer is how long to wait for a debugger command to complete.
  Connect( IDE_DEBUG_TIMER2, wxEVT_TIMER, wxTimerEventHandler(IdeDebugDocument::OnWalkTimer), NULL, this ); 
  
  // Go ahead and negotiate the SV server (SPR183438)
  TestToolInterface::instance();
}


/** destructor for the IdeDebugDocument. it attempts to
    shut down a debugging process if one is active.
*/
IdeDebugDocument::~IdeDebugDocument() 
{
  
  // SystemStatusReport( 0, __FILE__, __LINE__ ); //1-24 try
 
  // make sure the target is detatched, and the debugger is shut down (or killed)
  if (getDebugDebug() > 0 )
    wxLogMessage(wxT("IdeDebugDocument::~IdeDebugDocument() entry") ); 

  //126655 Its crashing if were suspended when the ide exits 
  if ( GetProcI())
    GetProcI()->stop_suspend();
  
  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  if (sob) sob->SetValue (0); // stop pulsing, if necessary

  m_suspendTimer.Stop();
  m_walkTimer.Stop();

  // get rid of the process interface
  if (m_process) 
    {
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
      if (frame) 
	if (frame->UnregisterProcess(m_process)) // unregister it 
	  SetProcess( NULL); // clear the reference! 1-13-09 VG
    }
  
  m_process = NULL;
  
  // get rid of the command interface
  if (m_interface) 
    {
      if ( m_interface->get_debugger_pid() > 0 ) // still breathing?
	{
	  if ( kill ( m_interface->get_debugger_pid(), 0) == -1 ) // clean up this mess
	    {
         SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	       if ( tryShmLock ) // is the semaphore avaliable?
		 {
		   EV_CURTP->debugger_pid = 0;
		   //   fprintf ( stderr, "tvProcI::kill_debugger() sm pid cleared.\n" );
		 }
	       else 
		 {
		   fprintf ( stderr, "TestTool debugger pid skipped, shared memory access timeout.\n" );
		 }
	    }
	}
      delete m_interface;
    }
  m_interface = NULL;
  
  if ( m_controller )  delete m_controller;
  m_controller = NULL;
  
  if (m_stack_db) delete m_stack_db;
  m_stack_db = NULL;
 
  if (m_brkii) delete m_brkii;
    m_brkii = NULL;

    m_cmdfifo.clear();
    m_cmd_sent.reset();
    m_cmd_recv.reset();
 
#if 0
   // fprintf ( stderr, "IdeDebugDocument::~IdeDebugDocument() called\n");  
    wxLogMessage(wxT("%s IdeDebugDocument::~IdeDebugDocument() done "), 
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
#endif
}

int IdeDebugDocument::getDebugDebug() const // 125695
{
  return m_debug_debug;
}

void IdeDebugDocument::set_exec_tid( pthread_t tid ) // 126655 monitor exec thread id for debugger 
{
  m_exec_thread_id = tid;
}

pthread_t IdeDebugDocument::get_exec_tid() const  // 126655 monitor exec thread id for debugger 
{
  return m_exec_thread_id;
}


void IdeDebugDocument::SetCommandSent(std::shared_ptr<CommandPackage> cmdp) 
{
  m_cmd_sent = cmdp;
  if (getDebugDebug() > 0 )
    {
      wxLogMessage(wxT("IdeDebugDocument::SetCommandSent(0x%tX) "), (uintptr_t)cmdp.get()  );
      cmdp->DebugDump();
    }
}

void IdeDebugDocument::SetCommandRecv(std::shared_ptr<ResponsePackage> cmdr)
{
   m_cmd_recv = cmdr;
   if (getDebugDebug() > 0 )
     {
       wxLogMessage(wxT("IdeDebugDocument::SetCommandRecv (0x%tX) "), (uintptr_t)cmdr.get() );
       cmdr->DebugDump();
     }
}

void IdeDebugDocument::ResetCommands() // inconsistant data, restart command processing
{
    m_cmd_sent.reset(); 
    m_cmd_recv.reset();
}


// 0 = no command is running
// 1 = a command has started
// 2 = there is a command and a response
int IdeDebugDocument::IsCommandComplete() // have we got a response?
{
  int what = 0;
  if ( m_cmd_sent != NULL ) what++;
  if ( m_cmd_recv != NULL ) what++; 
  return what;
}

//12-22  how many commands are piplined
int IdeDebugDocument::numCommands()   
{ 
  return m_cmdfifo.size();  
}  

//12-22 takes command out of the fifo and puts it in m_last_command 
std::shared_ptr<CommandPackage> IdeDebugDocument::nextCommand() 
{
  static std::shared_ptr<CommandPackage> ptrx;

  ptrx.reset();
  if ( m_cmdfifo.size() > 0 ) 
  {
      ptrx = m_cmdfifo.front(); // get top of fifo
      m_cmdfifo.erase(m_cmdfifo.begin());
  }

  if (getDebugDebug() > 0 )//12-23 
    {
      wxLogMessage(wxT("IdeDebugDocument::nextCommand(%tX) %zu total"), (uintptr_t)ptrx.get(),  m_cmdfifo.size() );
      if (ptrx)
	{
	  ptrx->DebugDump();
	}
    }
  
  return ptrx;
}

void IdeDebugDocument::pushCommand ( std::shared_ptr<CommandPackage> cpkg ) // push a new command into the fifo
{ 
  if (cpkg)
    {
      stgcore::CommUtils::CrashHandler::getInstance()->addAction( std::string(cpkg->getCommand().mb_str()) + ":" + std::string(cpkg->getArgs().mb_str()));
      m_cmdfifo.push_back(cpkg);
      if (getDebugDebug() > 0 )//12-23 
	{
	  wxLogMessage(wxT("IdeDebugDocument::pushCommand ( 0x%tX ) %zu total"), (uintptr_t)cpkg.get(),  m_cmdfifo.size() );
	  cpkg->DebugDump();
	}
    }
} 

void IdeDebugDocument::zapCommands() // 1-7 to clear the command stack and current command
{
  // TODO valgrind
  m_cmdfifo.clear();
  ResetCommands(); // and clear the command that is being processed
}
 
//
//
// magic that starts the source breakpoint suspend feature,
// i.e. that lets the enVision debug tools operate even though
// the execution thread is stopped at a breakpoint 9-16-09 VG 
//
//
void IdeDebugDocument::OnSuspendTimer ( wxTimerEvent &event )  //126655 
{
  if (getDebugDebug() > 0 )
    wxLogMessage(wxT("IdeDebugDocument::OnSuspendTimer() id = %d expired at %s sem=%d"), event.GetId(),
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), SharedMemory::Locked() ); 

  if (event.GetId() == IDE_DEBUG_TIMER1 )  // suspend happened
    { 
      IdeDebuggerState dstat = GetProcI()->get_status();  
      if (getDebugDebug() > 0 )
	wxLogMessage(wxT("IdeDebugDocument::OnSuspendTimer() expired, proci status = %s"), IdeDebuggerStateName(dstat) ); 
      
      // tell the controller to start the service loop in utlrt (maybe)  
      if ( dstat == EVM_DebuggerTargetStopped )
	{
	  if (getDebugDebug() > 0 )
	    wxLogMessage(wxT("IdeDebugDocument::OnSuspendTimer() expired, call set_suspend() sem=%d, gis=%d"), SharedMemory::Locked(), GetProcI()->getInSuspend()  ); 
	  GetProcI()->set_suspend();
	}
    }
}

void IdeDebugDocument::StartSuspendCount( IdeDebuggerQuery instagator )  //126655  
{
  if (getDebugDebug() > 0 )
    wxLogMessage(wxT("IdeDebugDocument::StartSuspendCount(%s) at %s, timer is %s, gis = %d"),
		 IdeDebuggerQueryName(instagator),
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(),
		 m_suspendTimer.IsRunning()?"running":"stopped", GetProcI()->getInSuspend() );
  
  if ( instagator == IDQ_set_suspend ) //1-21 dont restart if it WAS the restart command
    {
      if (getDebugDebug() > 0 )
	wxLogMessage(wxT("IdeDebugDocument::StartSuspendCount() ignore, instagator = set suspend. %s"),
		     m_suspendTimer.IsRunning()?"running":"stopped" );
      if ( m_suspendTimer.IsRunning())  //1-21
	m_suspendTimer.Stop();
      return; 
    }
  
  //126655 while the whole system is resetting, dont attempt to go into suspend mode.
  if ( tr_sp->reset_flag == EVs_SOFT_RESET || tr_sp->reset_flag == EVs_HARD_RESET ||  GetProcI()->getInReset())
    {
      if (getDebugDebug() > 0 )
	wxLogMessage(wxT("IdeDebugDocument::StartSuspendCount() ignore, the system is resetting. %s."),
		     m_suspendTimer.IsRunning()?"running":"stopped" );
      if ( m_suspendTimer.IsRunning())  //1-21
	m_suspendTimer.Stop();
      return; 
    }
  
  // dont go into suspend if we are waiting to reach some code...
  if ( GetProcI() && GetProcI()->getInWalk() > REACH_CODE_OFF ) 
    {
      if (getDebugDebug() > 0 )
	wxLogMessage(wxT("IdeDebugDocument::StartSuspendCount() ignore, waiting to reach code. %s."),
		     m_suspendTimer.IsRunning()?"running":"stopped" );
      if ( m_suspendTimer.IsRunning())  //1-21
	m_suspendTimer.Stop();
      return;  
    }
  
  if ( GetProcI()->get_status() != EVM_DebuggerTargetStopped ) 
    {
      if (getDebugDebug() > 0 )
	wxLogMessage(wxT("IdeDebugDocument::StartSuspendCount() ignore, not at source breakpoint. %s."),
		     m_suspendTimer.IsRunning()?"running":"stopped" );
      if ( m_suspendTimer.IsRunning())  //1-21
	m_suspendTimer.Stop();
      return;  
    }
  
  //1-21 if we make it here, (re)start the timer SUSPENDTIME_SHORT=1s, SUSPENDTIME_REGULAR=5s
  //m_suspendTimer.Start( SUSPENDTIME_SHORT, true ); // true means one-shot, 1000 = 1 Seconds
   m_suspendTimer.Start( m_suspend_time, true ); // 147474 add configurable suspend mode time
}

// request suspend mode happen, will look to see 
// if there is a request in progress, if there is,
// it wont re-request and zap the counter
void IdeDebugDocument::RequestSuspend()   // 139376 request suspend mode
{
  if ( !PendingSuspend() ) 
    StartSuspendCount( IDQ_none );  
}

bool IdeDebugDocument::PendingSuspend() const  // 139376 is the suspend timer running
{
  return m_suspendTimer.IsRunning();
}

//
//
// 126655 magic walk watchdog functionality.
//   Like TVCLI, give a warning when step/go does not reach code in time
//
//

// event handler for when the step takes longer than 3 seconds...
void IdeDebugDocument::OnWalkTimer ( wxTimerEvent &event ) 
{
  if (getDebugDebug() > 0 )
    wxLogMessage(wxT("IdeDebugDocument::OnWalkTimer() id = %d, m_walk_code = %d, sem=%d"),
		 event.GetId(), GetProcI()->getInWalk(), SharedMemory::Locked() ); 
  if ( event.GetId() == IDE_DEBUG_TIMER2 )  // reach timer id happened
    {
      if ( GetProcI()->getInWalk() == REACH_CODE_SET ) // did we fire for a good reason?
	{	
	  GetProcI()->setInWalk( REACH_CODE_WARN ); // the debugger is taking too long!
	  issueWalkMessage( true );  // gotta walk before you run...
	  // showWalkDialog();                // time to haul up the dialog
	}
    }
}

int IdeDebugDocument::startWalkAction(IdeDebuggerQuery instagator ) //126655 put in the calls go, step, next, until, pc ...
{
  if (getDebugDebug() > 0 )
    wxLogMessage(wxT("IdeDebugDocument::startWalkAction (%s) at %s sem=%d"),
		 IdeDebuggerQueryName(instagator),
		 wxDateTime::UNow().Format("%H:%M:%S.%l").c_str(), SharedMemory::Locked() );
  
  //1-21 cancel a pending suspend action, if necessary 
  if ( m_suspendTimer.IsRunning())  //1-21
    {
      if (getDebugDebug() > 0 )
	wxLogMessage(wxT("IdeDebugDocument::startWalkAction(%s) cancelled pending suspend count."),
		     IdeDebuggerQueryName(instagator) );
      m_suspendTimer.Stop();
    }
  
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if ( GetProcI()->getInWalk() == REACH_CODE_SET ) // we already ARE walking
    {
      wxBell();
      // IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
      if (frame)  // tell them that the debugger is walking, click interrupt to cancel...    
	frame->UnisonStatusText ("The debugger is processing a command. Please wait or press Reset to cancel.", USTATUS_FOREVER); 
      return false;
    }
  else if ( GetProcI()->getInWalk() == REACH_CODE_WARN ) // we already ARE walking
    {
      wxBell();
      if (frame)  // tell them that the debugger is walking, click interrupt to cancel...    
	frame->UnisonStatusText ("The debugger has not reached a stopping point. Please wait or press Reset to cancel.", USTATUS_FOREVER); 
      //      wxLogMessage(wxT("IdeDebugDocument::startReachCount() failed, m_walk_code = %d timer is %s"),
      //       m_walk_code, m_walkTimer.IsRunning()? "running":"stopped" ); 
      return false;
    }
  
  ClearCurrentDebugPosition(); // clear the CLP pointer moved here
  GetProcI()->set_debugger_status ( EVM_DebuggerTargetWalking ); // set EVM_DebuggerTargetWalking
  GetProcI()->setInWalk( REACH_CODE_SET);    // weve requested the debugger to take action
  m_walkTimer.Start( WALKTIME_REGULAR, true ); // start the timer, true means one-shot, 3000 = 3 Seconds
  
  if (getDebugDebug() > 0 )//12-15 debug    
    wxLogMessage(wxT("IdeDebugDocument::startReachCount() m_walk_code = %d timer is %s sem=%d"),
		 GetProcI()->getInWalk(), m_walkTimer.IsRunning()? "running":"stopped", SharedMemory::Locked() ); 
  
  return true;
}

void IdeDebugDocument::walkCompleted() //126655 put in the responses for go, step, next, until, pc ...
{
  GetProcI()->setInWalk( REACH_CODE_OFF);  // clear the flag
  m_walkTimer.Stop(); // stop the timer
  // closeReachDialog();  // close the bad news
  issueWalkMessage( false ); //clear the message
  
   if ( GetProcI()->get_status() == EVM_DebuggerTargetStopped ) 
     StartSuspendCount(IDQ_set_spare1); //1-8 (1);  

   if (getDebugDebug() > 0 )//12-15 debug   
    wxLogMessage(wxT("IdeDebugDocument::walkCompleted() m_walk_code = %d, timer is %s sem=%d"), 
		 GetProcI()->getInWalk(), m_walkTimer.IsRunning()? "running":"stopped", SharedMemory::Locked() ); 
}

int IdeDebugDocument::getWalkState() //126655 return step (reached code) state
{
  return GetProcI()->getInWalk();
}

void IdeDebugDocument::showWalkDialog()
{
  wxDialog *rdialog = (wxDialog *)wxWindow::FindWindowById( IDE_DEBUG_RDIALOG );
  if (getDebugDebug() > 0 )
    wxLogMessage(wxT("IdeDebugDocument::showWalkDialog () 0x%tX"), (uintptr_t)rdialog  ); 
  if (rdialog == NULL) 
    {
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
      if (frame) 
	{	  
	  wxDialog *dlgx = new wxDialog(frame, IDE_DEBUG_RDIALOG, 
					"Debugger", 
					wxDefaultPosition, 
					wxSize(176,30), 
					wxDEFAULT_DIALOG_STYLE | wxSTAY_ON_TOP );
	  if (dlgx) // add the informative text
	    {
	      wxStaticText* message = new wxStaticText ( dlgx, 
							 wxID_ANY,
							 _("  Waiting to reach code"), 
							 wxDefaultPosition, 
							 wxDefaultSize, 0 );
	      dlgx->Show(true);
	    }
 	}
    }
  else // already created, 
    {
      rdialog->Show(true);
    }

}

void IdeDebugDocument::closeWalkDialog()
{
  wxDialog *rdialog = (wxDialog *)wxWindow::FindWindowById( IDE_DEBUG_RDIALOG );
  if (getDebugDebug() > 0 )
    wxLogMessage(wxT("IdeDebugDocument::closeWalkDialog() 0x%tX"), (uintptr_t)rdialog ); 
  if (rdialog)
    {
      rdialog->Show(false);
    }
}

void IdeDebugDocument::issueWalkMessage( bool got_there ) // gotta walk before you run...
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  
  if (  got_there)
    {
      // tell them that the debugger is walking, click interrupt to cancel...    
      // wxLogMessage(wxT("The debugger is working and has not reached a stopping point. press interrput to cancel.")); 
      if (frame) frame->UnisonStatusText ("The debugger has not stopped. Please wait or press Reset to cancel.",
					  USTATUS_FOREVER ); 
      if (sob)sob->SetValue (PULSE_STATUS); // pulse the guage
      
    }
  
  // or clear the statusbar
  else
    {
      //  wxLogMessage(wxT(" ") );
      /// 127478 Added IsToolIssuedReset so we can can intermediate UnisonStatustext during reset
      if ( frame && !frame->IsToolIssuedReset()) frame->UnisonStatusText ( " " );
      if (sob) sob->SetValue (0); // stop pulsing 
    }
}

 
const wxString &IdeDebugDocument::GetThread()  // 123340 
{
  return m_threadstr;
}

void IdeDebugDocument::SetActiveThread (const wxString &value)
{
  m_exec_thread = value;
  m_threadstr = wxString::Format ( "d%s", m_exec_thread.c_str() );
}

wxString IdeDebugDocument::GetActiveThread () const
{
  return m_exec_thread;
}

//126655 fix debugger for exec thread changes
// does it not get called if its in response to a throw???
void IdeDebugDocument::handle_exec_thread( pthread_t etid ) 
{
   debuggerController *ctrl = GetController();
  if (ctrl)
    {
      wxLogMessage(wxT("IdeDebugDocument::handle_exec_thread(%lu)"), etid );
      std::shared_ptr<CommandPackage> cmd = ctrl->custom_focus ( etid );
      if ( cmd ) pushCommand ( cmd );  // issue command (pipeline)
    }
}



// wxSTD ostream& IdeDebugDocument::SaveObject(wxSTD ostream& stream)
// wxSTD istream& IdeDebugDocument::LoadObject(wxSTD istream& stream)
/** part of the exDocView system, this method is not used, because
    debug is a service, but must be handled.
*/
bool IdeDebugDocument::OnSaveDocument(const wxString& )
{
  return false;
}

/** part of the exDocView system, Constructs the debug service
    document, and calls LoadObject (which is empty). If LoadObject 
    returns true (which it will, as a service), the document is set 
    to unmodified; otherwise, an error message box is displayed. 
    Since this document has multiple views, it creates the non-template
    views at this time and all the views are updated.
    @return always returns true
*/
bool IdeDebugDocument::OnOpenDocument(const wxString& )
{
  // search views for DebugBreakpointView:
#ifdef DEBUGSPAM
  wxLogMessage(wxT("IdeDebugDocument::OnOpenDocument() ") ); 
#endif
  
  ewView *dview = NULL;
  wxClassInfo *viewClassInfo = NULL;
    
  // create stack view 
  if ( GetDebugView("DebugStackView") == NULL ) 
    {
      viewClassInfo = CLASSINFO(DebugStackView);
      if (viewClassInfo)
	{
	  dview = (ewView *)viewClassInfo->CreateObject();
	  if (dview) 
	    {
	      if (dview->OnCreate(this, 0))
		; // 	AddView(dview);
	    }
	}
    }
  
  // create data view 
  if ( GetDebugView("DebugDataView") == NULL ) 
    {
      viewClassInfo = CLASSINFO(DebugDataView);
      if (viewClassInfo)
	{
	  dview = (ewView *)viewClassInfo->CreateObject();
	  if (dview) 
	    {
	      if (dview->OnCreate(this, 0))
		{
		  ; // AddView(dview);
		}
	    }
	}
    }

  // create debug send view 
  if ( GetDebugView("SVView") == NULL ) 
    {
      viewClassInfo = CLASSINFO(SVView);
      if (viewClassInfo)
	{
	  dview = (ewView *)viewClassInfo->CreateObject();
	  if (dview) 
	    {
	      if (dview->OnCreate(this, 0))
	 	;  
	    }
	}
    }

  // create debug send view 
  if ( GetDebugView("DebugCommandView") == NULL ) 
    {
      viewClassInfo = CLASSINFO(DebugCommandView);
      if (viewClassInfo)
	{
	  dview = (ewView *)viewClassInfo->CreateObject();
	  if (dview) 
	    {
	      if (dview->OnCreate(this, 0))
		; //AddView(dview);
	    }
	}
    }

  //1-6 debug doc view again
  if ( GetDebugView("DebugBreakpointView") == NULL ) 
    {
      viewClassInfo = CLASSINFO( DebugBreakpointView );
      if (viewClassInfo)
	{
	  dview = (ewView *)viewClassInfo->CreateObject();
	  if (dview) 
	    {
	      if (dview->OnCreate(this, 0))
		;  
	    }
	}
    }

 //1-6 debug doc view again
 
  UpdateAllViews();
  return true;
}
 
// called when the debugger finishes setting up 124506 VG
void IdeDebugDocument::DebuggerIsReady()
{
  SetDebuggerOn(true);

  GetDocumentManager()->UpdateMenu();
  GetDocumentManager()->UpdateToolbars();

  IdeFrame *frame = static_cast<IdeFrame *>(wxWindow::FindWindowById(IDE_IDEFRAME));

  if (frame)
      frame->Enable();
}


/** Called just after the document object is created to 
    give it a chance to initialize itself. The default implementation 
    uses the template associated with the document to create an 
    initial view. If this function returns false, the document is 
    deleted.
    @param path unused
    @param userflags  if userflags is not 0, it is assumed to be a valid
    process ID and it will attempt to attach the debugger to that process.
    @return true if the templated view is created successfully, false if
    the view is not created, and the document will be deleted.
*/
bool IdeDebugDocument::OnCreate(const wxString& WXUNUSED(path), signed int userflags)
{
  if (GetDocumentTemplate()->CreateView(this, userflags))
    return true;
  else
    return false;
}

/** user flag handler, if userflags is not 0, it is assumed 
    to be a valid process ID and it will attempt to attach 
    the debugger to that process with the DebugTarget method.
    @param userflags the value passed in from the document creation
    @return always returns true
*/
bool IdeDebugDocument::OnUserFlags( signed int userflags )
{
#ifdef DEBUGSPAM
  wxLogMessage( wxT("3. IdeDebugDocument::OnUserFlags (%d)"), userflags );
#endif
	  
  if (userflags > 0 )
    DebugTarget ( userflags );
  return true;
}

/** part of the exDocView system, this method is not used, 
    because debug is a service, but must be handled.
    @return always returns false
*/
bool IdeDebugDocument::IsModified(void) const
{
  return false;
}

/** part of the exDocView system, this method is not used, 
    because debug is a service, but must be handled.
*/
void IdeDebugDocument::Modify(bool mod )
{
  ewDocument::Modify(mod);
}

/** enhancement to the exDocView system, this method is used
    to seek a specific type of view in a multiview system. The typical
    document often has only one view, where this service supports
    a number of views, and this will find a view by view type name
    @param viewname view type name wanted
    @return returns the view pointer requested or NULL if not found.
*/
ewView *IdeDebugDocument::GetDebugView(const wxString &viewname ) 
{
  const wxList::iterator end = m_documentViews.end();
  for ( wxList::iterator ii = m_documentViews.begin(); ii != end; ++ii )
    {
      ewView *view = (ewView *)*ii;
      //   if (view) wxLogMessage(wxT("IdeDebugDocument view = %s"), view->GetViewName().c_str() ); 
      if (view &&  viewname.Cmp(view->GetViewName()) == 0 )
	return view;
    }
  return NULL;
}

// #include "unistd.h"

/** SetClient gets a copy of a IdeDebugClient and copies the
    data into the IdeDebugDocument internal variable. this is
    often ued by the debug process by id dialig box.
    @param an externally filled IdeDebugClient
*/
void IdeDebugDocument::SetClient (const IdeDebugClient &client ) 
{
#ifdef DEBUGSPAM
  wxLogMessage( wxT("3. IdeDebugDocument::SetClient()") );
#endif
	    
  //  m_client = client;
  
  //   // get exe full pathname from /proc !!!
  //   char buffer[1024];
  //   wxString full = wxString::Format ( "/proc/%d/exe", client.GetPid() );
  //   int got = readlink ( full.c_str(), buffer, sizeof(buffer) );
  //   if ( got == -1 )
  //     {
  //       wxLogMessage( wxT("readlink of %s failed %d"), full.c_str(), errno );	    
  //     }
  //   else
  //     {
  //       buffer[got] = '\0';  // terminate it
  //       wxLogMessage( wxT("read %s from proc "), buffer, errno );	    
  //     }
  
  m_client.SetName (client.GetName() ); // buffer ); // client.GetName() );
  m_client.SetCommand ( client.GetCommand() );
  m_client.SetArgs ( client.GetCommand() ); // client.GetArgs() );
  m_client.SetPid (client.GetPid() );
  
  //   if ( m_client.GetPid() == 0 && !m_client.GetName().IsEmpty() ) // we have a name but no pid,  
  //     {                                                            // try to run it
  //       DebugProgram(); // use passed in client info
  //     }  
}

/**  
    @return returns IdeDebugDocument's IdeDebugClient values
 */
IdeDebugClient &IdeDebugDocument::GetClient() 
{
  return m_client;
}


/**
   using the CLP file:line information, it finds the doc that holds the
   CLP, and clears the current position marker, but does not clear
   the CLP data. If the CLP does not reference a file, then clear
   all the STCs.
   This is solely for better feedback to the user. 125451
   @param cdp flag to clear the (cdp) current debug position ( green arrow) in the stc
   @param tip flag to clear the tooltip that may be present 127884
*/
void IdeDebugDocument::ClearCurrentDebugPosition( int cdp, int tip )  
{
  unsigned int ii=0, nn=1;
  ewDocManager *docman = GetDocumentManager();
  ewDocument* currentDoc = NULL;
  
  if (docman)
    {
      unsigned int count = docman->GetDocuments().GetCount();
      for (ii = 0; ii < count; ++ii) // extract data from docmgr
	{
	  currentDoc = (ewDocument*)( docman->GetDocuments().Item(ii)->GetData());
	  if (currentDoc)
	    {
	      if ( currentDoc->GetDocumentTemplate()->GettemplateType() == ewDOCVIEW_FILE )
		{
		  IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(currentDoc);
		  if (stcd)
		    {
		      if (cdp)
		    {
                            namespace fs = boost::filesystem;
                            fs::path dbgPath = fs::weakly_canonical(GetCDFile().c_str());
                            fs::path docPath = fs::weakly_canonical(stcd->GetFilename().c_str());

		      if ( GetCDFile().IsEmpty() )
			stcd->current_position_marker (-1);  			
                            else if ( dbgPath == docPath )
			stcd->current_position_marker (-1);  
		    }
		      if (tip)
			stcd->debug_tip_cancel(); // 127884 
		    }
		}
	    }
	}
    } 
}


/**
   display the current position of the debugger in a source file, line.
   if the old file is a source file, the old current position marker
   is removed. Then, if the file is determined to contain source code, 
   by using the is_source_file() method, the file is displayed, and
   the cureent position marker is placed at the line number.
   @param file  file to find and display
   @param line  line number to scroll to in the file
   @param make_active  flag to make this editor the active editor.
   @return 0 on success, 1 if the docmanager is not valid
*/
int IdeDebugDocument::SetCurrentDebugPosition ( const wxString &file, int line, int make_active ) 
{ 
  unsigned int ii=0, nn=1;
  ewDocManager *docman = GetDocumentManager();
  unsigned int count = docman->GetDocuments().GetCount();
  ewDocument* currentDoc = NULL;
  
  if (getDebugDebug() > 0 )
    wxLogMessage(wxT("IdeDebugDocument::SetCurrentDebugPosition (%s,%d,%s), dman=%tX, docs=%d"),
		 file.c_str(), line, make_active?"true":"false", (uintptr_t)docman, (int)count );
	 
  SetCDFile ( file );  // 125451 fix current line pointer 
  SetCDLine ( line );  // 125451 fix current line pointer 

  DebugStackView *dsv = (DebugStackView *)GetDebugView("DebugStackView");  
  if (dsv) // show progress in stack tab 125451
    {
      if ( line > 0 )
	dsv->ChangeAuiTitle ( wxString::Format ("Stack @%d", line ) );
      else if ( file.IsEmpty() && line == 0 ) // special case for breaking on a non-source file 126006
        dsv->ChangeAuiTitle (  "Stack Breakpoint" );
      else
	dsv->ChangeAuiTitle ( "Stack - Running" );
    }

  if (docman)
    {
      ewView *cview = docman->GetCurrentView(); // get the current view, in case we have to change it 

       for (ii = 0; ii < count; ++ii) // extract data from docmgr
	{
	  currentDoc = (ewDocument*)( docman->GetDocuments().Item(ii)->GetData());
	  if (currentDoc)
	    {
	      if ( currentDoc->GetDocumentTemplate()->GettemplateType() == ewDOCVIEW_FILE )
		{
		  IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(currentDoc);
		  if (stcd)
		    {
		      stcd->current_position_marker (-1);  //NO! htis clears the break markers too!  stcd->clear_markers();  

                        namespace fs = boost::filesystem;
                        fs::path dbgPath = fs::weakly_canonical(file.c_str());
                        fs::path docPath = fs::weakly_canonical(currentDoc->GetFilename().c_str());              
                        if ( dbgPath == docPath )
                        {
			  stcd->current_position_marker (line);
			  // and move the stc 
			  IdeStcView *sview = dynamic_cast<IdeStcView*>( stcd->GetFirstView() );
			  if (sview)
			    sview->GotoLineCentered (line);
			}
		      if ( make_active ) // make it pop to the top...
			{
			  if ( cview == stcd->GetFirstView() ) // we are not the active view
			    {  // make it so...
			      docman->ActivateView ( stcd->GetFirstView(), true );
			    }
			} 
		    }
		}
	    }
	}
      return DFUNC_SUCCESS;
    }
  return DFUNC_FAIL;
}

/** PushDebugTip is a method that pushes a string out to a stc
    view. If the tip string has an embedded "SvGuiToolTip" in
    the string, the string is managed.
    @param tip the string to display in the editor tooltip
*/
void IdeDebugDocument::PushDebugTip ( const wxString &tip ) 
{
  if (getDebugDebug() > 0 )
    wxLogMessage( wxT("IdeDebugDocument::PushDebugTip( `%s` ) "), tip.c_str() );

  wxString var_name, var_value, use_tip;

  use_tip = tip; // copy it, its const

  if (!tip.IsEmpty()) // check it for SvGuiToolTip, 1-26-09 VG
    {
      if ( tip.Find ("SvGuiToolTip") != wxNOT_FOUND ) // found it, simplify tooltip string
	{
	  // need to check for a "\n " to see if crap got prepended!
	  // Like an async, unterminated tvcli message. 
	  if ( tip.Find ("\n ") != wxNOT_FOUND )
	    {
	      use_tip = tip.AfterFirst ('\n'); // chop off the 1st line -- this is failing
	                                       // because there is more tha 1 line prepended!
	      if ( use_tip.Find ("\n ") != wxNOT_FOUND )
		use_tip = use_tip.AfterFirst ('\n'); // do it some more... 125451 
	      if ( use_tip.Find ("\n ") != wxNOT_FOUND )
		use_tip = use_tip.AfterFirst ('\n'); // do it some more... 125451
            }

            // Example return value:  "UTL_SvGuiToolTip(&myStruct.myFloatAry.HD)) = "blah ... blah" "
            var_name  = use_tip.AfterFirst('p').AfterFirst('(').BeforeFirst(')').BeforeLast('.');
            var_name  = var_name.AfterFirst('&');
	      var_value = use_tip.AfterFirst ('\"' );
	      var_value = var_value.BeforeFirst ('\"' );
	      use_tip = var_name + " = " + var_value;
	    }
    }


  // HACK the string into the data history display
  // HACK the string into the data history display
  
  wxString with_crs = use_tip;
  int nnl = use_tip.Replace ( "\\n", " ", true ); // swat <cr>, or list goes haywire 
  
  // convert embedded newlines into real newlines... ( for limit struct at least )
  wxString tipx = with_crs;
  if ( tipx.Find( "\\n" ) != wxNOT_FOUND && !tipx.IsEmpty()  )
    {
      char *composer = new char [ tipx.Len()+1 ]; // make writable string 
      strcpy ( composer, tipx.c_str() );
      int nn = 0, mless = tipx.Len()-1;
      for ( nn=0; nn<mless; nn++ )
	{ 
	  if ( composer[nn] == 92 && composer[nn+1] == 110 ) // which are the ascii codes for \n
	    {
	      composer[nn] = ' ';
	      composer[nn+1] = '\n';
	    }
	}
      with_crs = composer;
      delete [] composer;
      composer=NULL;
    }
  

  AddDataHistory ( new DataHistoryBlob( use_tip, " ", " ", NULL ) );
  if (getDebugDebug() > 0 )
    wxLogMessage( wxT("IdeDebugDocument::PushDebugTip(`%s`) DataHistory[%d] at %s"),
		      use_tip.c_str(), NumDataHistory(),  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
		  
  DebugDataView *ddv = (DebugDataView*)GetDebugView( "DebugDataView" );
  if (ddv)
    {
      DebugDataTable *ddt = ddv->GetDDTable();
      if (ddt)
	ddt->Rebuild();  // rebuild view...
    }
  
  // HACK the string into the data history display
  // HACK the string into the data history display

  ewDocManager *docman = GetDocumentManager();
  if (docman)
    {
      int ii=0;
      unsigned int count = docman->GetDocuments().GetCount();
      ewDocument* currentDoc = NULL;
      for (ii = 0; ii < count; ++ii) // extract data from docmgr
	{
	  currentDoc = (ewDocument*)( docman->GetDocuments().Item(ii)->GetData());
	  if (currentDoc)
	    {
	      if ( currentDoc->GetDocumentTemplate()->GettemplateType() == ewDOCVIEW_FILE )
		{
		  IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(currentDoc);
		  if (stcd == m_tip_stc)
		    {
		      if (getDebugDebug() > 0 )
			wxLogMessage( wxT("IdeDebugDocument::PushDebugTip( `%s` ) to file %s"),
				       with_crs.c_str(), m_tip_file.c_str() ); 
		      if (use_tip.IsEmpty()) // no tip, clear all
			{
			  stcd->debug_tip_cancel(); 
			}
		      else // else set the tip
			stcd->debug_tip_reply (m_tip_var, with_crs); //use_tip);
		    }
		}
	    }
	}
    }
}

/** fix breakpoint and curpos marker on all open documents
with the message type exVIEW_REASON_BRK_ANY
 */
void IdeDebugDocument::UpdateDocuments()   
{
  ewDocManager *docman = GetDocumentManager();  
  if ( docman == NULL ) return;
  
  docman->UpdateAllViews( (wxObject*)exVIEW_REASON_BRK_ANY );

}

bool IdeDebugDocument::OnClientMessage( void* client_obj_ptr, // 127884 add EOT handling
					int16 message1, 
					int16 message2, 
					int16 message3, 
					int16 message4, 
					int16 message5 )
{
  if( !UnisonCanAccessSharedMemory())
    {
      if(message1 == EV_TEST_PROG && message2 == EV_END_OF_TEST )
	{
	  // wxLogMessage(wxT("TIMING ISSUE !!!!!!!!!!!!!!!!!!!!!!!!!!!!"));
	}
      return(false);
    }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock ) // is the semaphore avaliable?
    {
      switch(message1)
	{
	case EV_TEST_PROG:
          switch( message2)
	    {
            case EV_END_OF_TEST:
	      {
		ClearCurrentDebugPosition(false,true); // clear tips on EOT
		return true;
	      }
              break;
	    }
	  break;
	default :
	  break;
	}
    }
  return false;
}


/** PollState is a method to interrogate the state of the
    debugger interpreter. If the state has transitioned 
    to a stop, then fill in the current stack frame information
    @return  returns an int version of the debugger state
*/
int IdeDebugDocument::PollState()  // what is going on!
{
  debuggerProcessInterface *proci = GetProcI();
  if (proci == NULL) 
    return DFUNC_FAIL;

  // 126655 add check for Reset
  // currently, EVs_SOFT_RESET == 1, EVs_HARD_RESET == 2
  // these are the flag(s) which tell us the system has requested a reset
  if ( tr_sp->reset_flag == EVs_SOFT_RESET || tr_sp->reset_flag == EVs_HARD_RESET )
    {
      if (getDebugDebug() > 0 )
	wxLogMessage( wxT("PollState(RESET) rf[%s] rmf[%s] gs[%s] gas[%d] insuspend[%d] sem[%d] inreset[%d] wlk[%d]"), 
		      resetModeName(tr_sp->reset_flag), 
		      runModeFlagName(tr_sp->run_mode_flag),
		      IdeDebuggerStateName( GetProcI()->get_status()),
		      GetProcI()->GetAttachState(),
		      GetProcI()->getInSuspend(), //1-8
		      SharedMemory::Locked(),
		      getInReset(), GetProcI()->getInWalk() );
      
      if (proci->GetResetRequested() == false ) // we have not acknowledged the request yet
	{
	  // a debug request has been asserted, make the debugger be able to comply
	  // if it is at a breakpoint
	  debuggerController *ctrl = GetController();
	  if (ctrl && GetProcI()->get_status() == EVM_DebuggerTargetStopped )
	    {
	      std::shared_ptr<CommandPackage> cmdy0 = ctrl->press_reset();
	      if ( cmdy0 ) pushCommand ( cmdy0 ); 
	      proci->SetResetRequested(true); // weve taken the step to process the request
	      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	      if (frame) // get debugger program from program (frame)config...
		frame->UnisonStatusText( "Reset Requested." );
	    }
	}
    
    }

   if (proci) 
    {
      IdeDebuggerState now = proci->get_status(); // return target program pid
      if (getDebugDebug() > 128 ) // fyi this is hi-volume so gate it somewhat...
	wxLogMessage( wxT("IdeDebugDocument::PollState() = %d "), now );
      if ( now > EVM_DebuggerOn ) // if we are connected to the target, check what is going on
	return proci->check_debugger();
      else return (int)proci->get_status();
    }
  return DFUNC_FAIL;
}


/** method to attach the debugger to a running program
    it requires the m_client to be filled out before entering
    this method in order to succeed, not just the pid of the process.
    @param target_pid is the pid of the program to connect the debugger to.
    @return 0 = failure, 1 = success
*/
int IdeDebugDocument::DebugTarget ( int ) 
{
  wxLogMessage( wxT("IdeDebugDocument::DebugTarget () not implemented") );
  return DFUNC_FAIL;
}


/**
   find utlrt, and connect the debugger to it in one easy step.
   this checks the state of the IdeDebugDocument components,
   if any exist, then just continue operation.
*/

namespace
{
	wxString ResolveCustomerDir(const char * path)
	{
		if(path == NULL || strlen(path) == 0)
		{
			return wxEmptyString;
		}

		wxString pathStr = wxString(path).Trim(true).Trim(false);// Remove white spaces at start and end
		if(pathStr.StartsWith("$CUSTOMER_DIR"))
		{
			const char *cdEnv  = getenv("CUSTOMER_DIR");
			if(cdEnv == NULL || strlen(cdEnv) == 0)
			{
				return wxEmptyString;
			}

			pathStr.Replace("$CUSTOMER_DIR", cdEnv, false /*remove first occurrence*/);
		}

		return pathStr;
	}
}
bool IdeDebugDocument::EngageDebugger()  
{
  wxString debugger = wxEmptyString; // get debugger name from config 
  wxString mypaths;  //1-13 126931 fix paths in debugger --ALERT! requires semaphore
  int use_paths = false; //1-13 126931 fix paths in debugger 
  bool autoloadbrk = False; //1-25 
  wxString brkfile;
  int stack_levels = 0; //2-11 stack stdout overflow issue
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  struct stat xbuf;

  if (frame) // get debugger program from program (frame)config...
  {
    IdeSettings *settings = frame->GetSettings();
    if (settings)
	{
	  wxString debuggerEnv = ResolveCustomerDir(getenv("UTLRT_DEBUGGER"));
	  bool envDebuggerExists = false;
	  if(!debuggerEnv.IsEmpty())
	  {
		  // Try to find the UTLRT_DEBUUGER
		  if  ( (stat ( debuggerEnv.c_str(), &xbuf) == 0) && (S_ISREG(xbuf.st_mode)) ) 
		  {
			debugger = debuggerEnv;
			envDebuggerExists = true;
		  }
	  }

	  if(!envDebuggerExists)
	  {
          debugger = ResolveCustomerDir("$CUSTOMER_DIR/vendor/totalview/bin/totalviewcli");
	  }

	  autoloadbrk = settings->GetBool ( "/App/Program/BreakpointsAutoload" ); // 125933
	  brkfile = settings->GetString("/App/Program/BreakpointsFile");
	  stack_levels = (int)settings->GetLong("/Internal/DocMgr/StackLevels"); //2-11

	  if  ( !((stat ( debugger.c_str(), &xbuf) == 0) && (S_ISREG(xbuf.st_mode))) ) 
	  {
		  // check first fallback location
		  wxString devTotalview = "/opt/totalview/bin/totalviewcli"; 
		  if ( (stat (devTotalview.c_str(), &xbuf) == 0) && (S_ISREG(xbuf.st_mode)) ) 
		  {
			  wxLogMessage( "Autoconfigure environment to use " +  devTotalview );
			  debugger = devTotalview; // we are using the dev fallack debugger
		  } else {
			  // try one more time
			  // 12/1/10 add fallback location for developers, do not update config
			  devTotalview = "/user/tools/LINUX/bin/totalviewcli"; 
			  if ( (stat (devTotalview.c_str(), &xbuf) == 0) && (S_ISREG(xbuf.st_mode)) ) 
			  {
				  wxLogMessage( "Autoconfigure environment to use " +  devTotalview );
				  debugger = devTotalview;
			  }
		  }
	  }
	}
  }
  
  // wxLogMessage( wxT("IdeDebugDocument::EngageDebugger() ") + debugger ); //12-22
  
  if ( GetProcI() == NULL )  // see if there is a debugger process interface object
  {
    SetProcI ( DPIFactory ( debugger, this) ); // use factory to create i/o interface
    debuggerProcessInterface *proci = GetProcI(); // get the created object
    if (proci)
	{
	  SetController ( DCFactory ( debugger, proci) ); // insert a debugger controller object

	  int sval = proci->spawn_debugger(); // spawn wxprocess and debugger 
	  if ( sval > 0 )
	    wxLogError( _T("Error, can not execute '%s'."), debugger.c_str() );
	  else
      {
	    SharedMemory::lock shmLock;
	    EV_CURTP->debugger_pid = proci->get_debugger_pid();
	    SetCDSerial ( (int) EV_CURTP->GetCurSerial() ); // 3-23-09
	  }
 	  
	  //12-21 tvcli startup from attach_utlrt()
	  //	  if ( proci->attach_utlrt() == 1 ) // attach to utlrt
	  if ( !proci->is_debugger_running() ) // this is bad...
	  {
	    proci->set_debugger_status ( EVM_DebuggerOff );
	    wxLogError( _T("ERROR the Debugger process is not running.") );

		// Why we should do anything if there is no debugger?
		proci->kill_debugger(); // this will close debugging windows
		return false;
	  }

	  int target_pid = 0; // get ghost_pid from testprog
	  {
      SharedMemory::lock shmLock;
	    target_pid = EV_CURTP->ghost_pid;  // get utlrt pid from shared memory
	    m_client.SetName ( "utlrt" );  // ok, this is a guess...
	    m_client.SetPid ( target_pid );
	    proci->set_target_pid (target_pid); //12-23

	    //1-13 fetch the program paths - requires semaphore
	    use_paths = getAloFilePaths(mypaths);
	  }
	  
	  // were good. continue.
	  if ( target_pid > 0 ) // send down the command to do an attach
	  {
	    // should we check to see if it utlrt is REALLY running? (maybe later)
 	    
	    // 12-15 use common command process, instead of custom
	    proci->set_debugger_status ( EVM_DebuggerTargetAttach ); // starting utlrt attach processing
 	      
	    // set_command ( cmd, IDQ_attach_utlrt );
	    IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
	    if (sob)
		{
		  // SPR 127885 MEM sob->SetDebugStatus ( -1, "Attaching debugger" );
          sob->SetDebuggerState(DBGGR_STATE_ATTACH);
          // SPR 127885 MEM 
          // we lock the state here so that we don't show the transitory test prog states
          sob->SetLockState(true);

		  sob->SetValue (PULSE_STATUS); // pulse the guage
		}

		debuggerController *ctrl = GetController();

        if (!ctrl)
            return false;

		{
		  std::shared_ptr<CommandPackage> cmdx = ctrl->attach(target_pid);
		  if(cmdx)
			  pushCommand ( cmdx );  // issue command 
		} 

		if (use_paths) //1-13 set paths 
		{
			std::shared_ptr<CommandPackage> cmdy0 = ctrl->set_paths ( mypaths );
			if ( cmdy0 ) pushCommand ( cmdy0 );  // issue command (pipeline)
		}

		// execute command to turn the threadid into the debuggerid
		std::shared_ptr<CommandPackage> cmdy1 = ctrl->custom_focus ( tr_sp->utl_exec_thread_id );
		if ( cmdy1 ) pushCommand ( cmdy1 );  // issue command (pipeline)

		// execute command to set the focus
		std::shared_ptr<CommandPackage> cmdy2 = ctrl->set_focus( "" ); //12-23 add in the arg at command execution time
		if ( cmdy2 ) pushCommand ( cmdy2 );  // issue command (pipeline)

		//3-5 setup the magic functions
		std::shared_ptr<CommandPackage> cmdy5 = ctrl->stepoff_init ("evNotifyServerEvent"); //3-5
		if ( cmdy5 ) pushCommand ( cmdy5 );  

		if (autoloadbrk)
		{
			std::shared_ptr<CommandPackage> cmdyb = ctrl->loadBreakpointFile( brkfile ); //1-25
			if ( cmdyb ) pushCommand ( cmdyb );  
		}

		std::shared_ptr<CommandPackage> cmdy3 = ctrl->getBreakpoints(); //1-5
		if ( cmdy3 ) pushCommand ( cmdy3 );  

		//4-7 work moved this into debugger	    
		// 	  //stepoff_disable is now pipeline enabled 4-1-2010
		//   	  cmdy5 = ctrl->stepoff_disable(); //3-5 disable magic breakpoints by default
		//   	  if ( cmdy5 ) pushCommand ( cmdy5 );  

		DebuggerGetState(); // get state of the debugger (pipeline)

		//2-11 stack stdout overflow issue 
		if (stack_levels > 0)
		{
			wxString levels = wxString::Format ("%d", stack_levels );
			std::shared_ptr<CommandPackage> cmdy4 = ctrl->setStackLevels ( levels ); 
			if ( cmdy4 ) pushCommand ( cmdy4 );  
		}

		bool autostart = true;
		if (frame) // get debugger program from program (frame)config...
		{
			IdeSettings *settings = frame->GetSettings();
			if (settings)
				autostart = settings->GetBool("/App/AutostartDebugger"); // from config...
		}

		if (autostart)
		{
			DebugRun(); // (pipeline)
		}
		else
		{
			DebuggerGetStack(); // get the current stack (pipeline)
		}
		  return true;
	  }
	}
    else
      wxLogError( _T("Error, Can not debug source code, check debugger pathname in configuration.") ); 
  }
  else
  {
    wxLogMessage(wxT("IdeDebugDocument::EngageDebugger() already created a debugger interface") );  
	return true;
  }

  return false;
}

// Ghost is setting a flag for us while the UTL_IDE_Service loop is in place so that we know whether it's
// safe to detach the debugger. The dc_up_to_date field of TestProg is a recycled field that we use so that
// we don't have to change the size of TestProg in the middle of a long term release.
bool InServiceLoop()
{
    return (EV_CURTP->dc_up_to_date == TRUE);
}

/** disconnect from the attached program in one easy step
 */
void IdeDebugDocument::DisengageDebugger() 
{
  if ( getDebugDebug() > 0 )
    fprintf ( stderr, "IdeDebugDocument::DisengageDebugger()\n");

  m_suspendTimer.Stop();

  bool autosavebrk = False; //1-25 
  wxString brkfile;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame) // get debugger program from program (frame)config...
    {
      IdeSettings *settings = frame->GetSettings();
      if (settings)
	{
	  autosavebrk = settings->GetBool ( "/App/Program/BreakpointsAutosave" ); // 125933
	  brkfile = settings->GetString("/App/Program/BreakpointsFile");
	}
    }

  //1-25 does this get called ????
  if (autosavebrk)
    {
      std::shared_ptr<CommandPackage> cmdyb = GetController()->saveBreakpointFile( brkfile ); //1-25
      if ( cmdyb ) pushCommand ( cmdyb );
    }

  {
    // GDB leave breakpoints(int3) in program code after detach.
    // It is the reason of 'corrupting' utlrt in some cases.
    // Here is workaround of that issue.
    std::shared_ptr<CommandPackage> cmdrm = GetController()->deleteBreakpoint(-1); // -1 means delete all breakpoints  
    if ( cmdrm ) pushCommand ( cmdrm );
  }

  debuggerProcessInterface *proci = GetProcI();
  
  //126655 Its crashing if were suspended when the ide exits  
  if (proci)
    {
        proci->stop_suspend(true);
        // if we exit the debugger while still processing a command in the service loop then
        // utlrt will crash when it exits the service loop, so
        // wait for exit from suspend loop (up to 10 seconds) before exiting debugger
        auto start = chrono::high_resolution_clock::now();
        while (InServiceLoop() && std::chrono::duration_cast<std::chrono::seconds>(chrono::high_resolution_clock::now() - start).count() < 60)
        {
            if (getDebugDebug() > 0)
               wxLogMessage(wxT("Waiting for Ide Service loop to exit before exiting debugger"));
            ::wxSafeYield();
        }
        if (std::chrono::duration_cast<std::chrono::seconds>(chrono::high_resolution_clock::now() - start).count() >= 60)
            wxLogMessage(wxT("Ide Service loop timed out"));

      proci->kill_request(); // ask nicely
      
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); 
      if (frame)
	{
          wxLogMessage(wxT("debugging has disengaged...") ); 
	}
    }
  else 
    wxLogMessage(wxT("Warning : No debugger to stop...") ); 
}



void IdeDebugDocument::KillDebugger()
{
	debuggerProcessInterface *proci = GetProcI();
	if (proci)
	{
		proci->kill_debugger();
	}
}


int IdeDebugDocument::canIssueCommand() 
{
  debuggerProcessInterface *proci = GetProcI(); //1-21 thwart suspend
  if (proci && proci->getInSuspend() == IDE_SUSPEND_ON )
    { //1-21 if suspend is on, this will (asynchronously) make the IDQ_set_suspend
      // command complete, generate a response and finsih the command processing
      proci->stop_suspend();  
    }
  
  std::shared_ptr<CommandPackage> cmd = GetSentCommand();
  // put in cases where it should stop commands from being requested
  // -like in a sync command
  // -like in a regular command that fires off the walk watchdog

  if ( getDebugDebug() > 0 ) 
    wxLogMessage(wxT("IdeDebugDocument::canIssueCommand () is waiting for %s to complete "),
		 cmd? IdeDebuggerQueryName( cmd->getReason()): "NULL" );
  
  if ( cmd != NULL ) 
    {
      if (cmd->getReason() != IDQ_set_suspend) //1-21 its OK to queue up over this command
	return false;                          // it may still be completing since it in the
    }                                          // debug server (tvcli)

  return true;
}



/** gui control method to perform a Run (as a RunOrContinue) */
void IdeDebugDocument::DebugRun() 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
  if (sob) 
  {
    // SPR 127885 MEM 
    // we unlock the state here so we can start showing test prog states
    sob->SetLockState(false);
  }


  if(ctrl && proci)
    {

      if (proci->get_status() == EVM_DebuggerTargetRunning ) //1-26 dont issue run commands while running
	{
	  if (frame) frame->UnisonStatusText( "The debugger is already running." ); 
	  return; 
	}

      if ( canIssueCommand() )
	{
	  ClearCurrentDebugPosition( false, true ); // 127884

	  std::shared_ptr<CommandPackage> cmdx = ctrl->run(); // get technology specific command structure
	  if ( cmdx )
	    {
 	       pushCommand ( cmdx );  // issue command 
 	    }
	  else
	    {
	      if (frame) frame->UnisonStatusText( "Next Break command invalid." ); 
	    }
 
	  // and do post commands ...
	  std::shared_ptr<CommandPackage> cmdc = ctrl->statestack(); //1-20 combo command
	  if ( cmdc ) pushCommand ( cmdc ); 
	}
      else
	{
	  if (frame) frame->UnisonStatusText( "Can not issue Next Break until the current command completes" ); 
	}
    }
}

/** gui control method to perform run to line or function */
void IdeDebugDocument::DebugUntil() 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  if(ctrl && proci)
    {
      if (proci->get_status() == EVM_DebuggerTargetRunning ) //1-26 dont issue run commands while running
	{
	  if (frame) frame->UnisonStatusText( "The debugger is already running." ); 
	  return; 
	}

      if ( canIssueCommand() )
	{
	  std::shared_ptr<CommandPackage> cmdx = ctrl->until(GetUntilLocation()); // get technology specific command structure
	  if ( cmdx )
	    {
	      // add the args
	      pushCommand ( cmdx );  // issue command 
 	    }
	  else
	    {
	      if (frame) frame->UnisonStatusText( "Run To Line command invalid." ); 
	    }
	  std::shared_ptr<CommandPackage> cmdc = ctrl->statestack(); //1-20 combo command
	  if ( cmdc ) pushCommand ( cmdc ); 
 	  //DebuggerGetState();  // get state of the debugger
	  //DebuggerGetStack(); // get the current stack
	  std::shared_ptr<CommandPackage> cmdr = ctrl->rev_threads(); //1-18 rev up (restart) the non focused threads 
	  if ( cmdr ) pushCommand ( cmdr );  // issue command 
 	}
      else
	{
	  if (frame) frame->UnisonStatusText( "Can not issue Run To Line until the current command completes" ); 
	}
    }
}


/** gui control method to perform a step over */
void IdeDebugDocument::DebugStepOver() 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  if(ctrl && proci)
    {
      if (proci->get_status() == EVM_DebuggerTargetRunning ) //1-26 dont issue run commands while running
	{
	  if (frame) frame->UnisonStatusText( "The debugger is already running." ); 
	  return; 
	}

      if ( canIssueCommand() )
	{
        // SPR 127885 MEM 
        // we lock the state here so that we don't show the transitory test prog states
        IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
        if (sob) sob->SetLockState(false);

	  //3-5 steppoff to nowhere integration
//4-7 	  std::shared_ptr<CommandPackage> cmds1 = ctrl->stepoff_enable();  //3-5 stepoff to nowhere breakpoint enable 
//4-7 	  if ( cmds1 )  pushCommand ( cmds1 );  // issue command 
	  std::shared_ptr<CommandPackage> cmdx = ctrl->next(); // get technology specific command structure
	  if ( cmdx )  pushCommand ( cmdx );  // issue command 
	  //3-5 steppoff to nowhere integration
//4-7	  std::shared_ptr<CommandPackage> cmds2 = ctrl->stepoff_disable();  //3-5 stepoff to nowhere breakpoint disable 
//4-7	  if ( cmds2 )  pushCommand ( cmds2 );  // issue command 
	  std::shared_ptr<CommandPackage> cmdc = ctrl->statestack(); //1-20 combo command
	  if ( cmdc ) pushCommand ( cmdc ); 
	  std::shared_ptr<CommandPackage> cmdr = ctrl->rev_threads(); //1-18 rev up (restart) the non focused threads 
	  if ( cmdr ) pushCommand ( cmdr );  // issue command 
 	}
      else
	{
	  if (frame) frame->UnisonStatusText( "Can not issue Next Line until the current command completes" ); 
	}
    }
}

/** gui control method to perform a step into */
void IdeDebugDocument::DebugStepInto() 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  if(ctrl && proci)
    {

      if (proci->get_status() == EVM_DebuggerTargetRunning ) //1-26 dont issue run commands while running
	{
	  if (frame) frame->UnisonStatusText( "The debugger is already running." ); 
	  return; 
	}

      if ( canIssueCommand() )
	{
//4-7	  std::shared_ptr<CommandPackage> cmds1 = ctrl->stepoff_enable();  //3-5 stepoff to nowhere breakpoint enable 
//4-7	  if ( cmds1 )  pushCommand ( cmds1 );  // issue command 
	  std::shared_ptr<CommandPackage> cmdx = ctrl->step(); // get technology specific command structure
	  if ( cmdx ) pushCommand ( cmdx );  // issue command 
//4-7	  std::shared_ptr<CommandPackage> cmds2 = ctrl->stepoff_disable();  //3-5 stepoff to nowhere breakpoint disable 
//4-7	  if ( cmds2 )  pushCommand ( cmds2 );  // issue command 
	  std::shared_ptr<CommandPackage> cmdc = ctrl->statestack(); //1-20 combo command
	  if ( cmdc ) pushCommand ( cmdc ); 
	  std::shared_ptr<CommandPackage> cmdr = ctrl->rev_threads(); //1-18 rev up (restart) the non focused threads 
	  if ( cmdr ) pushCommand ( cmdr );  // issue command 

    // SPR 127885 MEM 
    // we lock the state here so that we don't show the transitory test prog states
    IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
    if (sob) sob->SetLockState(false);

 	}
      else
	{
	  if (frame) frame->UnisonStatusText( "Can not issue Step until the current command completes" ); 
	}
    }
}

/** gui control method to perform a step out */
void IdeDebugDocument::DebugStepOut() 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  if(ctrl && proci)
    {

      if (proci->get_status() == EVM_DebuggerTargetRunning ) //1-26 dont issue run commands while running
	{
	  if (frame) frame->UnisonStatusText( "The debugger is already running." ); 
	  return; 
	}

      if ( canIssueCommand() )
	{
		if(proci->getDebuggerType() != TYPE_GDB)
		{
			std::shared_ptr<CommandPackage> cmdx = ctrl->stop(); //1-20 MUST stop before the dout command
			if ( cmdx )  pushCommand ( cmdx );  // issue command 
	 	}
	  std::shared_ptr<CommandPackage> cmdy = ctrl->finish(); // get technology specific command structure
	  if ( cmdy )  pushCommand ( cmdy );  // issue command 
	  std::shared_ptr<CommandPackage> cmdc = ctrl->statestack(); //1-20 combo command
	  if ( cmdc ) pushCommand ( cmdc ); 
	  std::shared_ptr<CommandPackage> cmdr = ctrl->rev_threads(); //1-18 rev up (restart) the non focused threads 
	  if ( cmdr ) pushCommand ( cmdr );  // issue command 

    // SPR 127885 MEM 
    // we lock the state here so that we don't show the transitory test prog states
    IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
    if (sob) sob->SetLockState(false);

 	}
      else
	{
	  if (frame) frame->UnisonStatusText( "Can not issue Step out until the current command completes" ); 
	}
    }
}

/**126217 UTL TestTool move the execution pointer */
void IdeDebugDocument::DebugMovePC() 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();

  // Log the action with the crash handler
  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Debugger - moving execution ptr");

  if(ctrl && proci)
    {

      if (proci->get_status() == EVM_DebuggerTargetRunning ) //1-26 dont issue run commands while running
	{
	  if (frame) frame->UnisonStatusText( "The debugger is already running." ); 
	  return; 
	}

      if ( canIssueCommand() )
	{
	  std::shared_ptr<CommandPackage> cmdx = ctrl->set_pc(m_exec_thread, GetUntilLocation()); // get technology specific command structure
	  if ( cmdx )
	    {
	      // const wxString &currentFocusStr(); //12-16 returns the string "dfocus 1.n " to prepend on commands
	      int line = GetCDLine();
	      stgcore::CommUtils::CrashHandler::getInstance()->addAction("Execution ptr - moved to " + std::string(GetUntilLocation().mb_str()) + " from line " + std::to_string(static_cast<long long>(line)) + " ");
	      pushCommand ( cmdx );  // issue command 
 	    }
	  else
	    {
	      if (frame) frame->UnisonStatusText( "Move Execution Pointer command invalid." ); 
	    }
	  std::shared_ptr<CommandPackage> cmdc = ctrl->statestack(); //1-20 combo command
	  if ( cmdc ) pushCommand ( cmdc ); 
	  std::shared_ptr<CommandPackage> cmdr = ctrl->rev_threads(); //1-18 rev up (restart) the non focused threads 
	  if ( cmdr ) pushCommand ( cmdr );  // issue command 
 	}
      else
	{
	  if (frame) frame->UnisonStatusText( "Can not issue Move Execution Pointer until the current command completes" ); 
	}
    }
}

// focus TestTool to current debug line location.
// if there is no position, ignore the directive
void IdeDebugDocument::DebugActiveLine()  // 134657 
{
  ewDocManager *docman = GetDocumentManager();
  const wxString &file = GetCDFile();
  int line = GetCDLine();
  if (docman && line > 0 )
    {
      docman->CreateDocument( file, NULL, wxDOC_SILENT, (int)line ); 
    }
}

// build outline Immediate code
void IdeDebugDocument::DebugInitOutlineCode(IdeOutlineService *outlineService)
{
  std::shared_ptr<CommandPackage> cmd = GetController()->getLocalsOutline(outlineService, "", "");
  if (cmd)
    pushCommand ( cmd );  // push the command

  std::shared_ptr<CommandPackage> cmd3 = GetController()->statestack();
  if ( cmd3 )
    pushCommand ( cmd3 );
}

// build outline Immediate code
void IdeDebugDocument::DebugBuildOutlineCode(IdeOutlineService *outlineService, const wxString &libPath, const wxString &callbackName, bool unisonBreak)
{
  debuggerProcessInterface *proci = GetProcI();
  if(proci == NULL || outlineService == NULL)
    return;

  if(unisonBreak)
  {
      std::shared_ptr<CommandPackage> cmdStop = GetController()->stop();
      if (cmdStop)
          pushCommand ( cmdStop );  // push the command
  }
  else
  {
      proci->stop_suspend (true);
  }

  std::shared_ptr<CommandPackage> cmdGetLocals = GetController()->getLocalsOutline(outlineService, libPath, callbackName, unisonBreak);
  if ( cmdGetLocals )
      pushCommand ( cmdGetLocals );  // push the command
}

// build outline Immediate code
void IdeDebugDocument::DebugExecuteOutlineCode(const wxString &libPath, const wxString &callbackName, bool unisonBreak, bool runImmediate)
{
  if(runImmediate)
  {
      std::shared_ptr<CommandPackage> cmdExec = GetController()->execOutline(libPath, callbackName);
      if ( cmdExec )
        pushCommand ( cmdExec );
  }

  if(unisonBreak)
  {
      std::shared_ptr<CommandPackage> cmdRun = GetController()->run();
      if (cmdRun)
          pushCommand ( cmdRun );  // push the command
  }

}



void IdeDebugDocument::DebugCmdId ( wxWindowID id ) // forward ids
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  if(ctrl && proci)
    {

      if (proci->get_status() == EVM_DebuggerTargetRunning ) //1-26 dont issue run commands while running
	{
	  if (frame) frame->UnisonStatusText( "The debugger is already running." ); 
	  return; 
	}

      if ( canIssueCommand() )
	{
	  std::shared_ptr<CommandPackage> cmdx = ctrl->menu_cmd(id) ; // get technology specific command structure
	  if ( cmdx )
	    {
	      pushCommand ( cmdx );  // issue command 
 	    }
	  else
	    {
	      if (frame) frame->UnisonStatusText( "Menu command invalid." ); 
	    }
	  std::shared_ptr<CommandPackage> cmdc = ctrl->statestack(); //1-20 combo command
	  if ( cmdc ) pushCommand ( cmdc ); 
 	}
      else
	{
	  if (frame) frame->UnisonStatusText( "Can not issue command until the current command completes" ); 
	}
    }
}




void IdeDebugDocument::DebugCmdStrId ( wxWindowID id, const wxString &str )  // forward ids
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  if(ctrl && proci)
    {
      if ( canIssueCommand() )
	{
	  std::shared_ptr<CommandPackage> cmdx = ctrl->menu_cmd_string (id, str); // get technology specific command structure
	  if ( cmdx )  pushCommand ( cmdx );  // issue command 
	}
      else
	{
	  if (frame) frame->UnisonStatusText( "Can not issue command until the current command completes" ); 
	}
    }
}
 
//2-3 some local commands to effect the testtool+debugger
// returns true if they were processed, false if they should
// be passed on to the debugger
// commands:
//  ltxc-SIGINT - command to SIGINT to tvcli
//  ltxc-resync - command that gets the staestack, breakpoints
//  ltxc-quit - does the debugger quit menu command?
//  ltxc-debug - turns on the internal logmessages
//  ltxc-log - turns on the logfile 
//  ltxc-status - emits SystemStatusReport 


bool IdeDebugDocument::handleLocalCommands ( const wxString &cmd )
{
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  if ( cmd.Cmp ("ltxc-sigint") == 0 ) 
    {
      //2-3 hmmm this should get handled like a reset, because if
      //you have a breakpoint in your future, youre gonna hit it.

      proci->stop_suspend (false); //1-21 force suspend mode off
      walkCompleted(); // tell the debugdoc to cancel the waiting dialog
      ctrl->send_interrupt();  //12-22
      
      //this trashes utlrt, restart_tester time...
      //2-3 and once again, we have to IMMEDIATELY dgo or else
      // utlrt finds something different to do (like die)
      // its still a little iffy...

      //zap commands? yes, needed
      zapCommands(); // 1-7 to clear the command stack and current command

      //push dgo, yes needed
      std::shared_ptr<CommandPackage> cmdx = ctrl->run(); // get technology specific command structure
      if ( cmdx ) pushCommand ( cmdx );  // issue command 
   
      // push statestack? well ok, just for feedback
      std::shared_ptr<CommandPackage> cmdc = ctrl->statestack(); //1-20 combo command
      if ( cmdc ) pushCommand ( cmdc ); 
      wxLogMessage(wxT("executed command %s"), cmd.c_str());

      return true;
    }
  else if ( cmd.Cmp ("ltxc-zapcommands") == 0 ) //2-4
    {
      proci->stop_suspend (); //1-21 force suspend mode off
      zapCommands(); // 1-7 to clear the command stack and current command
      wxLogMessage(wxT("executed command %s"), cmd.c_str());
      return true;
    }
  else if ( cmd.Cmp ("ltxc-quit") == 0 ) 
    {
      DisengageDebugger();
      wxLogMessage(wxT("executed command %s"), cmd.c_str());
      return true;
    }
  else if ( cmd.Cmp ("ltxc-status") == 0 ) 
    {
      SystemStatusReport ( 0, __FILE__, __LINE__ );  //1-25 issue a report to console or stdout
      wxLogMessage(wxT("executed command %s"), cmd.c_str());
      return true;
    }
  else if ( cmd.Cmp ("ltxc-stopsuspend") == 0 ) 
    {
      proci->stop_suspend (true); //1-21 force suspend mode off
      wxLogMessage(wxT("executed command %s"), cmd.c_str());
      return true;
    }
  else if ( cmd.Cmp ("ltxc-help") == 0 ) 
    {
      wxLogMessage(wxT("command:") );
      wxLogMessage(wxT("ltxc-help, show the avaliable commands ") );
      wxLogMessage(wxT("ltxc-quit, quits the debugger") );
      wxLogMessage(wxT("ltxc-resync, fetch current TOI, breakpoints and status ") );
      wxLogMessage(wxT("ltxc-sigint, sends a SIGINT to tvcli") );
      wxLogMessage(wxT("ltxc-status, issue a report to console") );
      wxLogMessage(wxT("ltxc-stopsuspend,  stops suspend mode. ") );
      wxLogMessage(wxT("ltxc-zapcommands clears the command stack") );
      wxLogMessage(wxT("executed command %s"), cmd.c_str());
      return true;
    }
  else if ( cmd.Cmp ("ltxc-resync") == 0 ) 
    {
      proci->stop_suspend(); //1-21 turn suspend mode off
      walkCompleted(); // cancel the waiting dialog

      // execute command to turn the threadid into the debuggerid
      std::shared_ptr<CommandPackage> cmdy1 = ctrl->custom_focus ( tr_sp->utl_exec_thread_id );
      if ( cmdy1 ) pushCommand ( cmdy1 );  // issue command (pipeline)
      
      // execute command to set the focus
      std::shared_ptr<CommandPackage> cmdy2 = ctrl->set_focus( "" ); //12-23 add in the arg at command execution time
      if ( cmdy2 ) pushCommand ( cmdy2 );  // issue command (pipeline)
      
      std::shared_ptr<CommandPackage> cmdy3 = ctrl->getBreakpoints(); //1-5
      if ( cmdy3 ) pushCommand ( cmdy3 );  

      std::shared_ptr<CommandPackage> cmd4 = ctrl->statestack(); //1-20 combo command
      if ( cmd4 ) pushCommand ( cmd4 ); 
      
      wxLogMessage(wxT("executed command %s"), cmd.c_str());
      return true;
    }


  return false;
}


/** gui control method to send a a command line string to hte debugger
    @param str string to send to the debugger as if typed in a terminal window
*/
void IdeDebugDocument::SetDebuggerCommand ( const wxString &str ) // entered command
{
  if (getDebugDebug() > 0 ) 
    wxLogMessage(wxT("IdeDebugDocument::SetDebuggerCommand(`%s`)"), str.c_str());
    
  if ( !handleLocalCommands(str) )
    {     
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
      debuggerController *ctrl = GetController();
      debuggerProcessInterface *proci = GetProcI();
      if(ctrl && proci)
	{
	  proci->stop_suspend(); //1-21 maunally stop suspend
	  
	  std::shared_ptr<CommandPackage> cmdx =  ctrl->user_command (str); // get technology specific command structure
	  if ( cmdx ) pushCommand ( cmdx );  // issue command  
	}
    }
}


//12-21 debugger services 
void IdeDebugDocument::DebuggerGetState()  // get state of the debugger
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  if(ctrl && frame && proci )
    {
      if (getDebugDebug() > 0 ) 
	wxLogMessage(wxT("IdeDebugDocument::DebuggerGetState() pre status = %s"), IdeDebuggerStateName(proci->get_status()) );
      
      proci->stop_suspend(); //1-21 maunally stop suspend
      
      std::shared_ptr<CommandPackage> cmdx = ctrl->execThreadState(); // get technology specific command structure
      if ( cmdx ) pushCommand ( cmdx );  // issue command 
    }
}
void IdeDebugDocument::DebuggerGetStack() // get the current stack
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();
  
  if(ctrl && proci)
    {
      if (getDebugDebug() > 0 ) 
	wxLogMessage(wxT("IdeDebugDocument::DebuggerGetStack (%s)"),
		     IdeDebuggerStateName (proci->get_status() )  );

      proci->stop_suspend(); //1-21 maunally stop suspend
      
      std::shared_ptr<CommandPackage> cmdx = ctrl->getStack(); // get technology specific command structure
      if ( cmdx ) pushCommand ( cmdx );  // issue command 
      else
	{
	  if (frame) frame->UnisonStatusText( "GetStack command invalid." ); 
	}
    }
}

//
// Control has been transferred to the test program and returned to the debugger
// Refresh all data concerning the state of the user's test program
void IdeDebugDocument::DebuggerRefreshUserState() // refresh user displays
{
      DARequestQueue::ClearPendingRequests();     // wipe out all pending requests
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
      new DASyntaxModeGetRequest (frame);   // syntax mode request, the response handler will delete
      DAHandle::RequestAllData();                 // update variable data for data analysis tool
      if (getDebugDebug() > 0)
      {
          ostringstream logMsg;
          logMsg << (wxDateTime::UNow().Format("%H:%M:%S.%l").c_str()) << ": Sending DAHandle Requests";
          wxLogMessage (logMsg.str().c_str());
      }
}

void IdeDebugDocument::DebuggerEventBreakpoint ( int actionnumber)  //12-22 what to do at a breakpoint event
{ 
  if (getDebugDebug() > 0 ) 
    wxLogMessage(wxT("IdeDebugDocument::DebuggerEventBreakpoint(%d)"), actionnumber );
  
  // if the breakpoint number is a magic breakpoint number, then do a dgo, statestack 3-31
  if ( m_brkii && m_brkii->IsMagicHandle ( actionnumber ) ) 
    {
      if (getDebugDebug() > 0 ) 
	wxLogMessage(wxT("IdeDebugDocument::DebuggerEventBreakpoint(%d) magic handle detected"), actionnumber );
      walkCompleted(); //3-10 tell the debugdoc to cancel the waiting dialog

      std::shared_ptr<CommandPackage> cmdgo = GetController()->run(); // do a dgo 
      if ( cmdgo ) pushCommand ( cmdgo );
      cmdgo = GetController()->statestack(); // and housekeep it OR ELSE.
      if ( cmdgo ) pushCommand ( cmdgo );
    }
  else // else do normal breakpoint processing...
    {
      walkCompleted(); //3-10 tell the debugdoc to cancel the waiting dialog
      std::shared_ptr<CommandPackage> cmdgo = GetController()->statestack(); // and housekeep it OR ELSE.
      if ( cmdgo ) pushCommand ( cmdgo );

      DebuggerRefreshUserState(); // refresh user displays
  }
}

void IdeDebugDocument::DebuggerEventError () //12-22 what to do at a error event
{
  // clear suspend,
  GetProcI()->stop_suspend(); //1-21 maunally stop suspend
  // clear walk
  // clear command in progress?
  zapCommands(); // 1-7 to clear the command stack and current command

  std::shared_ptr<CommandPackage> cmdc = GetController()->dumpStacks();
  if ( cmdc ) pushCommand ( cmdc ); 

  cmdc = GetController()->statestack();
  if ( cmdc ) pushCommand ( cmdc );
  //Need to put a 2nd stackstack call 
  //incase we get get a next command failing
  cmdc = GetController()->statestack();
  if ( cmdc ) pushCommand ( cmdc );
}


// a thread has appeared, this means something bad has occured
// and tvcli is reporting the new conditions...
//we *might* check the cached execthread id vs the current execthread id
// and see if we need to attempt to refocus...
// ... be aware that this often blocked the tvcli stdin ...
void IdeDebugDocument::DebuggerThreadAppear()  //1-13 what to do at a thread appear event
{  
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  debuggerProcessInterface *proci = GetProcI();

  if ( getDebugDebug() > 0 ) 
    wxLogMessage(wxT("IdeDebugDocument::DebuggerThreadAppear() tidc=%lu, tid=%lu flux=%d"),
		 get_exec_tid(), tr_sp->utl_exec_thread_id, proci->getInFlux() );
}

/** gui control method to set the frame number in the current stack trace
    it is unknown at this time which thread the stack is from... Also,
    setting a the number to a stack frame which has a reference to a source
    file should make the debugger find and display that file:line position.
    @param number  stack frame number to set.
*/
void IdeDebugDocument::SetFrameNumber(int )
{
}

/** gui control method to set the thread number as the current
    thread, which will change the stack display to reflect that
    selection. please note that it is not possible at the moment 
    to determine the current thread number once set, so that 
    information can not be conveyed to the user.

    we'll keep a local copy of the last thread selected, though
    the copy will be effected by stop messages

    @param number  thread number to set.
*/
void IdeDebugDocument::SetThreadNumber(int )
{
}

void IdeDebugDocument::SetUntilLocation ( const wxString &fName, int line )   // run to 126006
{
  if (getDebugDebug() > 0 ) 
    wxLogMessage(wxT("IdeDebugDocument::SetUntilLocation (`%s`)"),  (fName + wxString::Format("%d", line)).c_str());

  m_until_location = m_interface->FormatUntilLocationString(fName, line);
}


/**
   api to send a value to a variable in the debugger
   @param var variable name
   @param value string that is the value to be sent to the variable.
*/
void IdeDebugDocument::SetDebuggerValue ( const wxString &var, const wxString &value) // set debugger value -- editor api
{
  if (getDebugDebug() > 0 ) 
    wxLogMessage(wxT("IdeDebugDocument::SetDebuggerValue(`%s`, `%s`)"), var.c_str(), value.c_str());
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  debuggerController *ctrl = GetController();
  if (ctrl) 
    {
      debuggerProcessInterface *proci = ctrl->get_proci();
      if ( proci->get_status() == EVM_DebuggerTargetStopped ) // only look when stopped
	{
	  std::shared_ptr<CommandPackage> cmdx = ctrl->setVariable ( var, value ); 
	  if ( cmdx ) pushCommand ( cmdx );  // issue command 
	  else
	    {
	      frame->UnisonStatusText( "Command invalid." ); 
	    }
	}
    }
}


/** ask debugger for value -- editor api
    @param sdoc  what editor a debug tip was requested from
    @param str  what variable to lookup
    @param line what line in the file
 */
void IdeDebugDocument::StcDebuggerValue ( IdeStcDocument *sdoc, const wxString &str, int line ) 
{
  m_tip_file = wxEmptyString; // what file a debug tip was requested from
  m_tip_line = line; // what line a debug tip was requested from
  m_tip_string = str; // what variable to lookup
  m_tip_stc = sdoc;
  if (sdoc)
    {
      m_tip_file = sdoc->GetFilename();
    } 

  if (getDebugDebug() > 0 ) 
    wxLogMessage(wxT("IdeDebugDocument::StcDebuggerValue ( 0x%tX, `%s`,%d) file `%s` "), 
		 (uintptr_t)sdoc, str.c_str(), line, m_tip_file.c_str() ); 
  
  debuggerController *ctrl = GetController();
  if (ctrl) 
    {
      debuggerProcessInterface *proci = ctrl->get_proci();
      if ( proci)
	{
	  
	  if (getDebugDebug() > 0 ) 
	    wxLogMessage(wxT("IdeDebugDocument::StcDebuggerValue ( 0x%tX, `%s`,%d) file `%s` status = %s "), 
			 (uintptr_t)sdoc, str.c_str(), line, m_tip_file.c_str(),
			 IdeDebuggerStateName(proci-> get_status())); 
	  
	  if ( proci->get_status() == EVM_DebuggerTargetStopped ||
           proci->get_status() == EVM_TargetSegVError) // only look when stopped
	  {

      // SPR 127885 MEM 
      // we lock the state here so that we don't show the transitory test prog states
      IdeStatusBar* sob = (IdeStatusBar*) wxWindow::FindWindowById(IDE_IDESTATUSBAR);
      if (sob) sob->SetLockState(true);
	      proci->stop_suspend(); //1-21 if suspend is on, shut it off

	      //1-7 get print back online
	      debuggerController *ctrl = GetController();
	      std::shared_ptr<CommandPackage> cmd = ctrl->printVariable(str); 
	      if ( cmd ) pushCommand ( cmd );
	  }
	}
    }
}


// debugger data history
// 123340 data history API
void IdeDebugDocument::AddDataHistory ( DataHistoryBlob *blob )
{
  m_data_history.Add (blob);
}


int IdeDebugDocument::NumDataHistory () 
{
  if (m_data_history.IsEmpty()) return 0; 
  return m_data_history.GetCount();
}

DataHistoryBlob *IdeDebugDocument::GetDataHistory(int index )
{
  if (m_data_history.IsEmpty()) return NULL; 
  return &m_data_history[index];
}


void IdeDebugDocument::setInReset( int value )  // reset handling 126655
{
  GetProcI()->setInReset( value );
}

int IdeDebugDocument::getInReset()
{
  return GetProcI()->getInReset();
}

// 126931 fix paths in debugger
int IdeDebugDocument::getAloFilePaths( wxString &str ) 
{
  SharedMemory::lock shmLock;
  int num = TR_GetNumOfNames( EV_APPL_LIB, NULL, NULL, TRUE );
  if( num > 0 )
    {
      BaseSymbol** objList = new BaseSymbol*[ num ];
      memset( objList, 0, sizeof( BaseSymbol* ) * num );
      int total = EV_GetObjectPtrList( objList, num, EV_APPL_LIB, NULL, TRUE );
      int naol=0, isat = wxNOT_FOUND;
      wxArrayString my_paths;
      UTL_ApplicationLibrary *my_alo = NULL;
      for (  naol=0; naol<total; naol++)
	{
	  my_alo = (UTL_ApplicationLibrary *) objList[naol];
	  if (my_alo)
	    {
	      bool found = my_alo-> foundAllLibSrcFiles();
	      if (!found )  // the source files arent where they should be.
		{
		  EV_RefString wtf = my_alo->getAllSourcePath();

		  // wxLogMessage( wxT("ALO %s %s libpath = `%s` "), 
		  //   my_alo->GetName(), found?"FOUND":"NOT FOUND", wtf.getSafeString() ); 

		  isat = my_paths.Index ( wtf.getSafeString() ); // dont collect dup pathnames
		  if ( isat == wxNOT_FOUND )
		    my_paths.Add ( wtf.getSafeString() );
 		}
	    }
	}

      if ( my_paths.Count() > 0 ) // unravel the array
	{
	  for ( naol=0; naol<my_paths.Count(); naol++)
	    {
	      str.Append( my_paths[naol] ); // append it
	      str.Append(  ":" ); //add a safe separator
	    }
	}
        // just do "delete[] objList" since it is just used to loop through found objects
        // DO NOT DELETE the contents within it that get found from "EV_GetObjectPtrList" because those are most likely still
        // being used by shared memory
        delete[] objList;
    }
    // Add path for builtins
    str.Append(ResolveCustomerDir("$CUSTOMER_DIR/unison/ltx/methods/LTXCCoreMethods/"));
	str.Append(  ":" ); //add a safe separator
    str.Append(ResolveCustomerDir("$CUSTOMER_DIR/unison/ltx/methods/LTXCDatalogMethods/"));
	str.Append(  ":" ); //add a safe separator
    str.Append(ResolveCustomerDir("$CUSTOMER_DIR/unison/ltx/methods/LTXCSystemEnums/"));
	str.Append(  ":" ); //add a safe separator
    str.Append(ResolveCustomerDir("$CUSTOMER_DIR/unison/ltx/methods/LTXCBIFGroups/"));
	str.Append(  ":" ); //add a safe separator

  return true; // nothing changed
}


void IdeDebugDocument::SystemStatusReport ( int sendto, const char *file, int line )  //1-25 issue a report to console or stdout
{
  wxString report = "IdeDebugDocument::SystemStatusReport() \n";
  report.Append (  wxString::Format ("source = %s:%d \n",file, line) );
 
  report.Append ( wxString::Format ("SharedMemory::Locked()[%d]\n",
				    SharedMemory::Locked()) );
  //tr_sp states
  report.Append ( wxString::Format (" tr_sp->tester_name[%s]\n", EV_NS(tr_sp->tester_name) ) );
  report.Append ( wxString::Format (" tr_sp->utl_exec_thread_id[%lu]\n",tr_sp->utl_exec_thread_id ) );
  report.Append ( wxString::Format (" tr_sp->reset_flag[%d]\n", tr_sp->reset_flag ));
  report.Append ( wxString::Format (" tr_sp->run_mode_flag[%s]\n", runModeFlagName(tr_sp->run_mode_flag) ));
  report.Append ( wxString::Format (" m_exec_thread_id[%lu]\n", m_exec_thread_id ));
  
  if (m_cmd_sent)
    {
      report.Append ( wxString::Format (" m_cmd_sent reason[%s]\n", IdeDebuggerQueryName(m_cmd_sent->getReason()))); 
      report.Append ( wxString::Format (" m_cmd_sent command=[%s] ",m_cmd_sent->getCommand() .c_str())); 
      report.Append ( wxString::Format (" m_cmd_sent args[%s]\n", m_cmd_sent->getArgs().c_str())); 
      report.Append ( wxString::Format (" m_cmd_sent sync[%d]\n", m_cmd_sent->getSync())); 
    }
  else
      report.Append ( " No command pending\n"); 
    
  // proci states
  debuggerProcessInterface *proci = GetProcI();
  if (proci)
    proci->StatusReport ( report );  //1-25 get data for report

  report.Append ( "\n\n" );

  if (sendto==0)
    wxLogMessage( report );
  else 
    printf ( "%s", report.c_str() );

}



//   ###                   ######                                  #     #
//    #     #####   ###### #     #  ######  #####   #    #   ####  #     #     #
//    #     #    #  #      #     #  #       #    #  #    #  #    # #     #     #
//    #     #    #  #####  #     #  #####   #####   #    #  #      #     #     #
//    #     #    #  #      #     #  #       #    #  #    #  #  ###  #   #      #
//    #     #    #  #      #     #  #       #    #  #    #  #    #   # #       #
//   ###    #####   ###### ######   ######  #####    ####    ####     #        # EW

BEGIN_EVENT_TABLE (IdeDebugView, ewView)
EVT_COMMAND (IDE_DEBUGGERCOMMAND, wxEVT_COMMAND_TEXT_UPDATED, IdeDebugView::OnCommand)
EVT_COMMAND (IDE_DASYNTAXMODELIST, wxEVT_COMMAND_TEXT_UPDATED, IdeDebugView::OnCommand)
EVT_COMMAND (IDE_DADATA, wxEVT_COMMAND_TEXT_UPDATED, IdeDebugView::OnCommand)
EVT_COMMAND (IDE_DACONTEXT, wxEVT_COMMAND_TEXT_UPDATED, IdeDebugView::OnCommand)
END_EVENT_TABLE ()

/** the IdeDebugView is the "default" view for the IdeDebugDocument
    and receives most of the general debugging command events
*/
IdeDebugView::IdeDebugView()
  : ewView(),
    m_frame(NULL),
    m_editor(NULL)
{ 
  //  wxLogMessage( wxT("IdeDebugView ctor") ); 
  SetViewName("IdeDebugView");
} 

IdeDebugView::~IdeDebugView() 
{ 
  // wxLogMessage( wxT("IdeDebugView dtor") ); 
  m_frame = NULL; 
  m_editor= NULL; 
  //  fprintf ( stderr, "IdeDebugView::~IdeDebugView() called\n");
} 


exIdHandles IdeDebugView::GetMenuHandles()
{
    exIdHandles viewMenuHandles;

    ewDocument * doc = GetDocument();
    if(doc && doc->IsKindOf(CLASSINFO(IdeDebugDocument)))
    {
        IdeDebugDocument * ddoc = (IdeDebugDocument*)doc;
        if(ddoc->GetDebuggerOn())
        {
            viewMenuHandles.Add( DEBUG_QUIT_ID );
            if(ddoc->GetProcI()->get_status() == EVM_TargetSegVError)
                return viewMenuHandles;

            viewMenuHandles.Add( DEBUG_RUN_ID );
            viewMenuHandles.Add( DEBUG_STEPOVER_ID );
            viewMenuHandles.Add( DEBUG_STEPINTO_ID );
            viewMenuHandles.Add( DEBUG_STEPOUT_ID );
            viewMenuHandles.Add(DEBUG_STACK_UP_ID);
            viewMenuHandles.Add(DEBUG_STACK_DOWN_ID);
            viewMenuHandles.Add(DEBUG_PRINT_ID);
            viewMenuHandles.Add(DEBUG_RUN_PC );
            viewMenuHandles.Add(DEBUG_RUN_LINE );
            viewMenuHandles.Add(DEBUG_ACTIVELINE_ID);
            bool isProtectedProgram = stgcore::Encryption::IsProtectedProgram();
            if (!isProtectedProgram || (isProtectedProgram && stgcore::Encryption::IsRemoteDebug()))
            {
                viewMenuHandles.Add(DEBUG_IMMEDIATE_ID);
                viewMenuHandles.Add(WINDOW_SHOW_IMMEDIATE);
            }
        }
    }
    return viewMenuHandles;
}

exIdHandles IdeDebugView::GetToolbarHandles()
{
    exIdHandles viewToolbarHandles;

    ewDocument * doc = GetDocument();
    if(doc && doc->IsKindOf(CLASSINFO(IdeDebugDocument)))
    {
        IdeDebugDocument * ddoc = (IdeDebugDocument*)doc;
        if(ddoc->GetDebuggerOn() && ddoc->GetProcI()->get_status() != EVM_TargetSegVError)
        {
            viewToolbarHandles.Add(DEBUG_RUN_ID);
            viewToolbarHandles.Add(DEBUG_STEPOVER_ID);
            
            viewToolbarHandles.Add(DEBUG_STEPINTO_ID);
            viewToolbarHandles.Add(DEBUG_STEPOUT_ID);
            viewToolbarHandles.Add(DEBUG_STACK_UP_ID);
            viewToolbarHandles.Add(DEBUG_STACK_DOWN_ID);
            viewToolbarHandles.Add(DEBUG_RUN_PC);
            viewToolbarHandles.Add(DEBUG_RUN_LINE);
            viewToolbarHandles.Add(DEBUG_ACTIVELINE_ID);
            bool isProtectedProgram = stgcore::Encryption::IsProtectedProgram();
            if (!isProtectedProgram || (isProtectedProgram && stgcore::Encryption::IsRemoteDebug()))
                viewToolbarHandles.Add(DEBUG_IMMEDIATE_ID);
        }
    }
    return viewToolbarHandles;
}




/** OnCommand event handler 
    for toolbar and menu debugging entries
    the ids used are defined in the common gui lib
    @param event  data from the event handler
*/
void IdeDebugView::OnCommand (wxCommandEvent &event )
{
    IdeDebugDocument *ddoc = (IdeDebugDocument *)GetDocument();
    if (!ddoc)
        return;
    if ( event.GetId() == DEBUG_RUN_ID )
    {
        ddoc->DebugRun(); 
    }
    else if ( event.GetId() == DEBUG_STEPOVER_ID )
    {
        ddoc->DebugStepOver();
    }
    else if ( event.GetId() == DEBUG_STEPINTO_ID )
    {
        ddoc->DebugStepInto();
    }
    else if ( event.GetId() == DEBUG_STEPOUT_ID )
    {
        ddoc->DebugStepOut();
    }
    else if ( event.GetId() == IDE_DEBUGGERCOMMAND )
    {
        std::shared_ptr<CommandPackage> cmd = NULL;
        debuggerController *ctrl = ddoc->GetController();

        cmd = ctrl->printDASVGet(event.GetInt(), event.GetString()); 
        if ( cmd )
        {
            ddoc->pushCommand ( cmd ); 
        }
        IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);  // 125695
    }
    else
    {
        event.Skip(); // let the docmanager handle this event
    }
}

/** exDocView OnCreate method, for the debug service, its 
    job is to assign the doc pointer into the view.
    @param doc pointer to the associated document type
    @return always returns true
*/
bool IdeDebugView::OnCreate (ewDocument *doc, signed int )
{
  SetDocument(doc); 
  return true;
}
 
/** exDocView OnClose method, takes into account being
    embedded into a AUI tab and being part of a multiview
    document. Be warned that this view will be deleted by 
    the exDocView system by the end of this method.
    @param deleteWindow f deleteWindow is true, delete the 
    frame associated with the view
    @return always returns true.
*/
bool IdeDebugView::OnClose(bool deleteWindow )
{
  Activate(false);  
  if (deleteWindow && GetEditor())
    {
      // tell the aui to remove the page this view occupies
      wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
      if (ctrl && GetWindow() != NULL)
	{
	  int page = ctrl->GetPageIndex( GetEditor() );
	  if ( page >= 0 )
	    {
	      ctrl->DeletePage(page);
	      SetWindow(NULL);
	      GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us
	      return true;
	    }
	} 
      // delete m_parent;
      // return true;
    }
  
  GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us
  return true;  
} 
/** exDocView OnUpdate method 
    Called when the view should be updated. sender is a pointer 
    to the view that sent the update request, or NULL if no single 
    view requested the update (for instance, when the document is 
    opened). hint is as yet unused but may in future contain 
    application-specific information for making updating more efficient.

    on a side note, this is a pretty heavy weight function, it should 
    really check what the debugger thinks and just change the ones that
    need it.
*/

void IdeDebugView::OnUpdate(ewView *myview, wxObject *hint ) 
{
  exVIEW_REASON reason = exVIEW_REASON_NO;
  if (hint) 
    {
      std::intptr_t ireason = reinterpret_cast<std::intptr_t>(hint);
      reason = (exVIEW_REASON)ireason;
    }  
  if ( myview == this ) 
    {
      //fprintf ( stderr, "IdeDebugView::OnUpdate() called from self, ignoring." );
      return; 
    }

  IdeDebugDocument *ddoc = (IdeDebugDocument *)GetDocument();
  
  //128222/132560 start of reset handling when the debugger is up
  if ( reason == exVIEW_REASON_RESET_START )
    {
      //wxLogMessage( wxT("IdeDebugView::OnUpdate() exVIEW_REASON_RESET_START"));
      if (ddoc)
	{
	  debuggerProcessInterface *proci = ddoc->GetProcI();
	  if (proci)
	    proci->handleReset();
	  ddoc->ClearCurrentDebugPosition(false,true); // clear tips on reset
	}
    }
  
  //128222/132560 end of reset handling when the debugger is up
  if ( reason == exVIEW_REASON_RESET_END )
    {
      //wxLogMessage( wxT("IdeDebugView::OnUpdate() exVIEW_REASON_RESET_END"));
      if (ddoc)
	{
	  debuggerProcessInterface *proci = ddoc->GetProcI();
	  if(proci)
	    proci->handleResetFinish();
	  std::shared_ptr<CommandPackage> cmdc = ddoc->GetController()->statestack(); //1-20 combo command
	  if ( cmdc ) ddoc->pushCommand ( cmdc );
	}
    }
  
   if ( reason == exVIEW_REASON_BRK_DEL ) // message to cache the breakpoints 
     { 
       // wxLogMessage( wxT("IdeDebugView::OnUpdate() exVIEW_REASON_BRK_DEL "));
       if (ddoc)
	 {
           // save breakpoints for the case lines are added or deleted
           IdeStcDocument::saveBreakpointRestoreData(ddoc->GetDocumentManager());

	   wxString brkfile = wxString::Format ("/tmp/savbrk_%d.tv", getuid() ); //139374
	   debuggerController *ctrl = ddoc->GetController();
	   std::shared_ptr<CommandPackage> cmd = ctrl->saveBreakpointFile( brkfile ); 
	   if ( cmd ) ddoc->pushCommand ( cmd ); 
	   cmd = ctrl->deleteBreakpoint(-1); // -1 means delete all breakpoints  
	   if ( cmd ) ddoc->pushCommand ( cmd );  	   


	   cmd = ctrl->sean_dettach(); //10-22 Sean detach scenerio
	   if ( cmd ) ddoc->pushCommand ( cmd );  

       // wait for detach to complete
       auto start = chrono::high_resolution_clock::now();
       while (ddoc->GetProcI()->GetAttachState() == DATTACH_STATE7 && 
         std::chrono::duration_cast<std::chrono::seconds>(chrono::high_resolution_clock::now() - start).count() < 5)
       {
            if( ddoc->getDebugDebug() > 0 )
               wxLogMessage(wxT("Waiting for TotalView to detach"));
            ::wxSafeYield();
       }
       if (std::chrono::duration_cast<std::chrono::seconds>(chrono::high_resolution_clock::now() - start).count() >= 5)
            wxLogMessage(wxT("TotalView detach timed out"));
	 }
     }
   
   if ( reason == exVIEW_REASON_BRK_ADD ) // message to restore the breakpoints 
     {
       //wxLogMessage( wxT("IdeDebugView::OnUpdate() exVIEW_REASON_BRK_ADD"));
       if (ddoc)
	 {
	   debuggerController *ctrl = ddoc->GetController();
 //----
	   IdeDebugClient foo =  ddoc->GetClient();
	   wxString target = wxString::Format( "%d %s", foo.GetPid(), foo.GetName().c_str() );
	   std::shared_ptr<CommandPackage> cmd = ctrl->sean_reattach ( target ); //10-22 Sean detach scenerio
	   if ( cmd ) ddoc->pushCommand ( cmd );  
	   
	   // execute command to turn the threadid into the debuggerid
	   cmd = ctrl->custom_focus ( tr_sp->utl_exec_thread_id );
	   if ( cmd ) ddoc->pushCommand ( cmd );  // issue command (pipeline)
	   
	   // execute command to set the focus
	   cmd = ctrl->set_focus( "" ); //12-23 add in the arg at command execution time
	   if ( cmd ) ddoc->pushCommand ( cmd );  // issue command (pipeline)
	   
 //----	   

           // get breakpoint data to check if any breakpoint line number is changed
           debuggerBreakpoints  *brk         = ddoc->GetBrkii();
           const dbgRestoreData *restoreData = (brk ? &brk->getRestoreData() : 0);

           if (!restoreData || !restoreData->lineChanged) {
               wxString brkfile = wxString::Format ("/tmp/savbrk_%d.tv", getuid() ); //139374
               cmd = ctrl->loadBreakpointFile( brkfile );  
               if ( cmd ) ddoc->pushCommand ( cmd ); // reload the breakpoints
           }
           else { // add breakpoints using saved data if any line number is changed
               int   handle   = restoreData->maxHandle;
               auto &disabled = restoreData->disabled; // disabled breakpoints
               for (auto itr = disabled.begin(); itr != disabled.end(); ++itr) {
                   if (itr->line < 0)
	               cmd = ctrl->setBreakFunction(itr->function, itr->file, itr->condition);
                   else
	               cmd = ctrl->setBreakpoint(itr->line, itr->file, itr->function, itr->condition);
                   if (cmd) ddoc->pushCommand(cmd);

                   // NOTE: this assumes the new handle will start from the current max
	           cmd = ctrl->setBreakEnable(++handle, 0); // disable
                   if (cmd) ddoc->pushCommand(cmd);
               }
               auto &enabled = restoreData->enabled; // enabled breakpoints
               for (auto itr = enabled.begin(); itr != enabled.end(); ++itr) { // enabled breakpoints
                   if (itr->line < 0)
	               cmd = ctrl->setBreakFunction(itr->function, itr->file, itr->condition);
                   else
	               cmd = ctrl->setBreakpoint(itr->line, itr->file, itr->function, itr->condition);
                   if (cmd) ddoc->pushCommand(cmd);
               }
           }

           IdeStcDocument::clearBreakpointRestoreData(ddoc->GetDocumentManager(), brk);

	   cmd = ctrl->stepoff_init ("evNotifyServerEvent"); 
	   if ( cmd ) ddoc->pushCommand ( cmd ); // and init the runpoint number


 //----	   
	   cmd = ctrl->run(); // get technology specific command structure
	   if ( cmd ) ddoc->pushCommand ( cmd );  // issue command 
	   cmd = ctrl->statestack(); //1-20 combo command
	   if ( cmd ) ddoc->pushCommand ( cmd ); 
 //----

	 }
     }
}

 

// ######                                   #####
// #     #  ######  #####   #    #   ####  #     #   ####   #    #  #    #    ##
// #     #  #       #    #  #    #  #    # #        #    #  ##  ##  ##  ##   #  #
// #     #  #####   #####   #    #  #      #        #    #  # ## #  # ## #  #    #
// #     #  #       #    #  #    #  #  ### #        #    #  #    #  #    #  ######
// #     #  #       #    #  #    #  #    # #     #  #    #  #    #  #    #  #    #
// ######   ######  #####    ####    ####   #####    ####   #    #  #    #  #    # NDVIEW

/** DebugCommandView constructor */
DebugCommandView::DebugCommandView() :
  ewView(),
  m_parent(NULL),
  m_panel(NULL),
  m_editor(NULL),
  m_cmdtext(NULL)
{ 
  //wxLogMessage( wxT("DebugCommandView ctor") ); 
  SetViewName("DebugCommandView");
}

/** DebugCommandView destructor */
DebugCommandView::~DebugCommandView ()
{
  // wxLogMessage( wxT("DebugCommandView dtor") ); 
  // segs ide
  //  if (m_editor)
  //  delete m_editor;
  m_parent = NULL;
  m_panel = NULL;
  m_editor = NULL;
  m_cmdtext = NULL;
  // fprintf ( stderr, "DebugCommandView::~DebugCommandView() called\n");
}

/** exDocView OnCreate method, for the debug service, its 
    job is to assign the doc pointer into the view. It also 
    biuld the controls for the view and sets it into the 
    AUI framework as a tab + editor.
    @param doc pointer to the associated document type
    @return returns true if successful, false on failure.
*/
bool DebugCommandView::OnCreate(ewDocument *doc, signed int )
{
  SetDocument(doc); 
  wxAuiNotebook *consolefarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_CONSOLEFARM);
  if (consolefarm && doc)
    {
      // 134144 03-15-2011 MEM 
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); 
      if(frame){frame->MakeConsoleVisible();}

      m_panel = new UnisonPanel ( this, consolefarm, wxID_ANY, wxDefaultPosition, wxDefaultSize );
      
      // create sizer
      wxBoxSizer *topsizer = new wxBoxSizer( wxVERTICAL ); 
      
      m_editor = new FocusTextCtrl ( m_panel, wxID_ANY, wxEmptyString, wxDefaultPosition, 
                                     wxDefaultSize, wxTE_MULTILINE, wxDefaultValidator, "FocusTextCtrl", true); 
      m_editor->SetView(this); // so we can inform on set focus
      m_editor->Connect(m_editor->GetId(), wxEVT_SET_FOCUS, 
                  wxFocusEventHandler ( DebugCommandView::OnFocusWindow), NULL, this );

      // boxsize (win, stretch, flags, border
      topsizer->Add( m_editor, 1, +wxEXPAND | wxALIGN_LEFT | wxALIGN_RIGHT | wxALIGN_TOP, 0 );
      
      m_cmdtext = new FocusTextCtrl ( m_panel, wxID_ANY, wxEmptyString,  wxDefaultPosition, 
                                       wxSize(-1,30),  // is there a way to compute this w/font size?  
                                       wxTE_PROCESS_ENTER, wxDefaultValidator, "FocusTextCtrl", true); 
      m_cmdtext->SetView(this);

      m_cmdtext->Connect( wxID_ANY, wxEVT_COMMAND_TEXT_ENTER,  // hook up handler for text entry
                           wxCommandEventHandler(DebugCommandView::OnTextEnter), NULL, this );

      m_cmdtext->Connect(m_cmdtext->GetId(), wxEVT_SET_FOCUS, 
                  wxFocusEventHandler ( DebugCommandView::OnFocusWindow), NULL, this );

      topsizer->Add( m_cmdtext, 0, +wxEXPAND | wxALIGN_BOTTOM, 0 );
      topsizer->Fit( m_panel ); 
      m_panel->SetSizerAndFit( topsizer );  
      
      if (m_panel )
	{
	  SetWindow( m_panel );
	  wxString title = "Debug Console";
	  //doc->GetPrintableName(title);
	  consolefarm->AddPage( m_panel, title ); 
	  ChangeAuiBitmap( EwIconRegular );


	  return true; // success 
	}
    }
  return false; // didnt work  
}

void DebugCommandView::OnFocusWindow(wxFocusEvent& event)
{
  // tell the docmanager that this is the focused view
  ewDocManager *edm = GetDocumentManager();
  if(edm)
  {
    edm->ActivateView( this, true ); 
  }
}

/** exDocView OnUpdate method 
    Called when the view should be updated. sender is a pointer 
    to the view that sent the update request, or NULL if no single 
    view requested the update (for instance, when the document is 
    opened). hint is as yet unused but may in future contain 
    application-specific information for making updating more efficient.
*/
void DebugCommandView::OnUpdate(ewView *, wxObject *wtf )
{
  //wxLogMessage( wxT("DebugCommandView::OnUpdate(hint=%X)"), wtf ); 
}

/** exDocView OnClose method, takes into account being
    embedded into a AUI tab and being part of a multiview
    document. Be warned that this view will be deleted by 
    the exDocView system by the end of this method.
    @param deleteWindow f deleteWindow is true, delete the 
    frame associated with the view
    @return always returns true.
*/
bool DebugCommandView::OnClose(bool deleteWindow )
{
#ifdef DEBUGSPAM
  //attempt to save transcript ...
  if (m_editor) m_editor->SaveFile("temp_debuglog.txt");
#endif

  Activate(false);
  if ( deleteWindow && GetPanel() )
    {
      // tell the aui to remove the page this view occupies
      //  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
      wxAuiNotebook* ctrl = (wxAuiNotebook*)GetPanel()->GetParent();
      if (ctrl && GetWindow() != NULL)
	{
	  int page = ctrl->GetPageIndex( GetPanel() );
	  if ( page >= 0 )
	    {
	      ctrl->DeletePage(page);
	      SetWindow(NULL);
	      GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us  
	      return true;
	    }
	}
      // delete m_parent;
      // return true;
    }
  GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us  
  return true;  
}

/** OnTextEnter event handler
    gets text from the DebugCommandView text control and 
    routes it to the document 
    @param event  data from the event handler
*/
void DebugCommandView::OnTextEnter ( wxCommandEvent &event ) 
{
  wxTextCtrl *win = (wxTextCtrl *)event.GetEventObject();
  //  wxLogMessage( wxT("DebugCommandView::OnTextEnter from id %d, win = %d "), event.GetId(), (int) win ); 
  if (win)
    {
#ifdef DEBUGSPAM
      wxLogMessage(_T("DebugCommandView::OnTextEnter() Enter %s"), win->GetValue().c_str() );
#endif
      IdeDebugDocument *ddoc = (IdeDebugDocument *)GetDocument();
      if (ddoc)
	ddoc->SetDebuggerCommand( win->GetValue() );
      win->Clear(); // clear text for next command
    }
}  

 
/** Changes the string in an AUI tab
    @param str string to display in tab
 */
void DebugCommandView::ChangeAuiTitle( const wxString & ) ///< for aui gui changes
{
}

/** Changes the bitmap in an AUI tab
    @param whichicon  icon index to display in tab
 */
void DebugCommandView::ChangeAuiBitmap( ewViewIcons whichicon )  ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetPanel()->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex ( GetPanel() );
      if ( page >= 0 )
	{
	  wxBitmap m_bitmap = wxNullBitmap;
	  switch (  whichicon )
	    {
	    case EwIconRegular : m_bitmap = wxBitmap( tab_blue_xpm ); break;
	    default : break;
	    }
	  if ( !m_bitmap.IsOk() ) 
	    m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
	  ctrl->SetPageBitmap  ( page, m_bitmap );
	}
    }
}
