/*
** Copyright (C) LTX 2007  ALL RIGHTS RESERVED
** Author: Val  Greene
** Module: IdeDebugService.h
** Created:  May 24, 2007 
*/

/** 
    This contains the debugger integration services
*/

#pragma once


#define DFUNC_SUCCESS 0
#define DFUNC_FAIL    1
#define IDE_SUSPEND_INIT -1
#define IDE_SUSPEND_OFF   0
#define IDE_SUSPEND_ON    1
#define IDE_RESET_OFF     0
#define IDE_RESET_ON      1
#define REACH_CODE_OFF    0
#define REACH_CODE_SET    1
#define REACH_CODE_WARN   2

#define TIP_LINE_LIMIT 32


#define DATTACH_STATE0 0
#define DATTACH_STATE1 1
#define DATTACH_STATE2 2
#define DATTACH_STATE3 3
#define DATTACH_STATE4 4
#define DATTACH_STATE5 5
#define DATTACH_STATE6 6
#define DATTACH_STATE7 7
#define DATTACH_STATE8 8
#define DATTACH_STATE9 9


#include <sys/types.h>
#include <sys/wait.h>

#ifndef __WX__SIZERPROD__
#include "guibuilder.h"  
#endif
#include <wx/tokenzr.h>
#include <wx/datetime.h>
#include <wx/log.h>
#include <wx/sheet/sheet.h>
#include <wx/sheet/sheettbl.h>
#include "wx/sheet/sheetspt.h"
#include "wx/sheet/sheetatr.h"
#include <wx/textdlg.h>
#include <wx/choice.h>

//this file is needed to make the wxArray work
#include "wx/dynarray.h"

 
#ifndef EWDOCVIEWH
#include "EWDocView.h"
#endif

#include "IdeFrame.h"
#include "IdeProcess.h"

#ifndef IDEFOCUSCTRLS_H
#include "IdeFocusCtrls.h"
#endif

#ifndef DEBUGGERSUPPORT_H
#include <DebuggerSupport.h>
#endif

#ifndef SVTRANSPORT_H //123340
#include <svTransport.h>
#endif

#ifndef LTX_CONTROLS_HXX
#include <ltxControls.h>
#endif

#ifndef ENVISIONSUPPORTH
#include <enVisionSupport.h>
#endif
  
#ifndef IDEBREAKPOINTSERVICE_H
#include "IdeBreakpointService.h"
#endif

#ifndef IDEOUTLINEEDITOR_H
#include "IdeOutlineEditor.h"
#endif

#ifndef IDESUPPORT_H
#include <IDESupport.h>
#endif

extern const char *sv_cell[];
extern const char *eye_xpm[]; // dmd visualize 


class IdeFrame;
class wxenVisionSheet;
class DebuggerProcess;

class IdeDebugClient;
class IdeDebugDocument;
class IdeDebugView;
class StkWindow;
class DebugStackView;
class stackTable;
class DebugCommandView;
class DebugGdbView;

class SVView;       // UTL_IDEData (sv) editor
class SVWindow;     // UTL_IDEData (sv) editor
class SVTable;      // UTL_IDEData (sv) editor
class SVPlotter;
class SVTable;
class SVAdapter;
class siteDouble;
class measureLayer;
class layer_box_whisker;
class measureReporter;
class funSite; // 125418
class SVSheet;  // 127121 popup menu actions

class debuggerProcessInterface;
class debuggerController;
class CommandPackage;
class ResponsePackage;
class IdeStcDocument;
class DataHistoryBlob;

class DebugDataWindow;  // debug data editor 3-25-09 VG
class DebugDataAdapter;
class DebugDataTable;
class DebugDataView;

// name of the element type in the array, name of the array type
WX_DECLARE_OBJARRAY( DataHistoryBlob, debugDataHistory ); // history array 
WX_DECLARE_OBJARRAY( DataHistoryBlob, debugDataWatch );   // watch array


enum IdeDebuggerState
{
  EVM_DebuggerUnknown,        // we dont know what is going on, but its not planned.
  EVM_DebuggerOff,            // debugger is off
  EVM_DebuggerOn,             // debugger is running, but no program is attached
  EVM_DebuggerTargetAttach,   // debugger is attaching to the target 
  EVM_DebuggerTargetStopped,  // target is stopped, debugger can interact with it. 
  EVM_DebuggerTargetSuspend,  // target is stopped, but the secondary service is enabled, sem is free
  EVM_DebuggerTargetWalking,  // debugger is executing, and has not reached a stopping point.
  EVM_DebuggerTargetRunning,  // target is executing, debugger is waiting
  EVM_DebuggerTargetError,    // the debugger identified an error in the target
  EVM_DebuggerSpare,          // spare state
  EVM_DebuggerQuit,           // request that debugging stop.
  EVM_TargetSegVError         // stopped due to SegV
};


enum DBG_TYPE
{
	TYPE_NONE,
	TYPE_TV,
	TYPE_GDB
};

IdeDebuggerState IdeDebuggerStateValue ( const char * );
const char *IdeDebuggerStateName ( IdeDebuggerState );


/**  IdeDebuggerQuery describes what a command to a debugger is */
enum IdeDebuggerQuery
  {
    IDQ_none,                    //1-21 initial command
    IDQ_attach_utlrt,            // attach to utlrt
    IDQ_attach_pid,              // attach to a pid
    IDQ_start_target,            // start a program
    IDQ_run_target,              // run a program
    IDQ_detach_target,           // unattach target 
    IDQ_kill_target,             // kill debug target 
    IDQ_kill_debugger,           // kill debugger 
    IDQ_quit,                    // stop debugging

    IDQ_warn_step_throw,         // 126655 configure capabilities
    IDQ_set_libmode,             // set lib loading methodology
    IDQ_get_status,              // request general status

    IDQ_get_threads,             // get thread organization
    IDQ_get_num_threads,         // get number of threads in the target
    IDQ_get_active_thread,       // get the thread number we want to work on
    IDQ_set_active_thread,       // set the thread we want to work on
    IDQ_find_exec_thread,        // query all threads to find the exec thread 125695
    IDQ_exec_thread_state,       // what is the exec thread doing 125695
    IDQ_exec_thread_message,     // why the exec thread is stopped 125695
    IDQ_thread_appear,           // unsolicited thread appears message 123340
    IDQ_thread_exit,             // unsolicited thread exit message 123340

    IDQ_get_num_stack_levels,    // how many stack levels in the current stack
    IDQ_set_stack_levels,        // current level in the current stack 
    IDQ_set_stack_current,         // set the level in the current stack 
    IDQ_set_stack_up,            // relative move up the stack
    IDQ_set_stack_down,          // relative move down the stack
    IDQ_statestack,              // 1-20 get the thread state and stack in one command
    IDQ_debug_stacks,

    IDQ_get_num_breakpoints,     // number of defined breakpoints
    IDQ_get_breakpoints,         // get all breakpoints (watchpoints?)
    IDQ_add_breakpoint,          // adds a breakpoint
    IDQ_add_watchpoint,          // adds a watchpoint
    IDQ_enable_breakpoint,       // enable a breakpoint
    IDQ_disable_breakpoint,      // disable a breakpoint
    IDQ_delete_breakpoint,       // delete a breakpoint
    IDQ_install_breakpoint,      // install breakpoint from the database
    IDQ_validate_breakpoint,     // validate breakpoint from session to debugger views
    IDQ_sync_breakpoints,        // sync session and debugger databases
    IDQ_cmd_breakpoints,         // break command
    IDQ_load_breakpoints,        // load TV formatted breakpoint file 125933 
    IDQ_save_breakpoints,        // save TV formatted breakpoint file 125933 
    IDQ_restore_breakpoints,     //1-19 restore enable settings after reset 
    IDQ_stepoff_enable,          //3-5 stepoff to nowhere breakpoint enable
    IDQ_stepoff_disable,         //3-5 stepoff to nowhere breakpoint disable
    IDQ_stepoff_install,         //3-5 install a magic breakpoint

    IDQ_set_where,               // where are we ?
    IDQ_set_stop,                // stop program
    IDQ_set_cont,                // continue program execution
    IDQ_set_step,                // step program
    IDQ_set_next,                // next program
    IDQ_set_finish,              // finish with block in program
    IDQ_set_until,               // ??? in program
    IDQ_set_stepi,               // step by instruction 
    IDQ_set_nexti,               // next by instruction 
    IDQ_set_pc,                  // 126217 move execution pointer
    IDQ_set_focus,               // 12-15 explict set focus
    IDQ_set_jump,                // 12-8 Jump to a function and run 132560

    IDQ_set_eval,                // evaluate an expression
    IDQ_set_print,               // print a variable
    IDQ_set_assign,              // change value of a scalar variable 
    IDQ_set_what,                // identify a variables type
    IDQ_set_mem,                 // print memory
    IDQ_set_locals,              // ask for local vars
    IDQ_set_globals,             // ask for global vars
    IDQ_set_dlls,                // ask for libraries in target
    IDQ_set_newlibs,             // reread libraries in target
    IDQ_set_paths,               // set paths so debugger can find source files 126931
 
    IDQ_get_sv,                   // get SV data meta command
    IDQ_set_sv,                   // set SV data meta command

    IDQ_custom_procs,            // install custom debugger commands 126655
    IDQ_custom_focus,            // custom thread id focus behavior 126655 
    IDQ_custom_reset,            // custom reset behavior 126655
    IDQ_custom_sync,             // custom gui resync behavior 126655
    IDQ_lib_workaround,  //9-15-10 VG experiment for totalview workaround

 
    IDQ_event_msg,       //12-14-09  base event if we dont know...
    IDQ_event_segflt,    // segmentation fault
    IDQ_event_brkpt,     // breakpoint hit
    IDQ_event_tappear,   // thread appears
    IDQ_event_texit,     // thread exits
    IDQ_event_tstop,     // thread stopped
    IDQ_event_newlib,    // new library
    IDQ_event_init,      // initialization failures
    IDQ_event_attach,    // attach process while running
    IDQ_event_detach,    // detach process while running

    IDQ_set_spare1,     // spares
    IDQ_set_spare2, 
    IDQ_set_spare3,
    IDQ_set_spare4,
    IDQ_set_spare5,
    IDQ_set_spare6,
    IDQ_set_spare7,
    IDQ_set_spare8,
    IDQ_set_spare9,

    IDQ_get_spare1,
    IDQ_get_spare2,
    IDQ_get_spare3,
    IDQ_get_spare4,
    IDQ_get_spare5,
    IDQ_get_spare6,
    IDQ_get_spare7,
    IDQ_get_spare8,
    IDQ_get_spare9,
 
    IDQ_rev_threads,             //1-18 rev up (restart) the non focused threads
    IDQ_user_reset,              // user pressed reset in optool
    IDQ_set_reset,               //1-14 reset requested from within the tool
    IDQ_set_user,                // user entered command 
    IDQ_set_service,             // base set command 
    IDQ_set_execout,             // request suspend command 
    IDQ_set_locals_outline,      // request locals 
    IDQ_set_locals_outline_ubr,  // request locals while on breakpoint 
    IDQ_set_suspend,             // request suspend command 
    IDQ_end_suspend,             //1-8 pseudo command to stop suspend state in the command stream
    IDQ_set_sync,                // sync entered command
    IDQ_set_utlrt_up,
    IDQ_set_utlrt_down,

    IDQ_set_dasvget,             // Data analysis structured variable get
    IDQ_empty,                   // an empty command - do nothing
    IDQ_unknown,

  };

const char *IdeDebuggerQueryName(IdeDebuggerQuery); 

class CommandPackage
{
 protected:
  IdeDebuggerQuery m_reason;  // command category  
  wxDateTime m_timestamp;     // when the command was issued
  wxString m_command;         // command string
  wxString m_args;            // command arguments
  int m_response_handle;      // the current response handle, our response may be m_response_handle + 1
  int m_sync;                 //12-21 is command synchronous?
  int m_user_hook;            // used to hold the handle for the DA message that created this

 public:
  CommandPackage();
  virtual ~CommandPackage(); 
  const CommandPackage& operator= (const CommandPackage  &); // assign operator 
  void setCommand ( const wxString & );
  const wxString &getCommand() const;
  void setArgs ( const wxString & );
  const wxString &getArgs() const;
  void setTimestamp  ( const wxDateTime & );
  const wxDateTime &getTimestamp() const;
  void setReason ( IdeDebuggerQuery );
  IdeDebuggerQuery getReason() const;
  void setResponseHandle (int);
  void setSync (int); //12-21
  int getSync() const; //12-21
  void setUserHook (int hook) { m_user_hook = hook; }
  int getUserHook() const { return m_user_hook; }

  void DebugDump();  // 12-14
};


// an encapsulated (single) response from the tvcli
class ResponsePackage
{
 protected:
  IdeDebuggerQuery m_reason;    // guess of what the reason is
  wxDateTime m_timestamp;       // when it completed...
  wxArrayString m_response;     // what the response was
  int m_cresult;                 //4-9-10 what the command resultwas  
  int m_rresult;                 //12-18 what the response result was 
  int m_user_hook;
  
 public:
  ResponsePackage();
  virtual ~ResponsePackage();
  void setResponse ( const wxString &, int num = 0 );
  const wxString &getResponse( int);
  int numLines(); 
  void setTimestamp ( const wxDateTime & );
  void setReason ( IdeDebuggerQuery );
  IdeDebuggerQuery getReason();
  void setResult ( int ); //12-18 response result
  void setCResult ( int ); // 4-9 command result
  int getCResult(); // 4-9 command result
  void setUserHook (int hook) { m_user_hook = hook; }
  int getUserHook() { return m_user_hook; }
  void DebugDump();  // 12-14
};


/** an element of the data history and watched variables lists
    1-26-09 VG
 */
class DataHistoryBlob
{
 protected :
  wxString m_name;      ///< variable name
  wxString m_value;     ///< variable value in string form
  wxString m_context;   ///< Elements need debugger context
  time_t m_timestamp;   ///< Elements need to be time stamped
  int m_fresh;          ///< Elements need freshness (staleness) indicator 
  int m_data_type;      ///< what kind of data it was - do we care?
  svTransport *m_svptr; ///< pointer to a sv transport object
 
 public:
  DataHistoryBlob( const wxString &name,
		   const wxString &value,
		   const wxString &contxt,
		   svTransport *svp = NULL ); ///< DataHistoryBlob ctor
  ~DataHistoryBlob(); ///< DataHistoryBlob dtor
  const wxString &GetName() { return m_name; } ///< returns the variable name
  int IsName ( const wxString &value ) ///< service to check variable name
  {
    if ( value.Cmp(m_name) == 0 ) return true;
    return false;
  }
  const wxString &GetValue() { return m_value; }  ///< returns the variable value string
  const wxString &GetContext() { return m_context; } ///< returns the context string
  time_t GetTimestamp() { return m_timestamp; } ///< returns the timestamp (born on date)
  int GetFresh() { return m_fresh; }
  int GetDataType() { return m_data_type; }
  svTransport *GetSvt() { return m_svptr; }
  void SetName( const wxString &value ) { m_name = value; }
  void SetValue( const wxString &value ) { m_value = value; }
  void SetContext( const wxString &value ) { m_context = value; }
  void SetTimestamp( time_t value ) { m_timestamp = value; }
  void SetDataType( int value ) { m_data_type = value; }
  void setSvt (svTransport *value ) { m_svptr = value; if (m_svptr) SetTimestamp( m_svptr->getTimestamp()); }

  const wxString &GetAnyString(); ///< string for DataHistoryList row 
  
};
 
/// class to contain data history, data watch views 
/// the data source lives in the IdeDebugDocument
class DataHistoryList : public UnisonListCtrl   
{
  DECLARE_CLASS(DataHistoryList)
  DECLARE_EVENT_TABLE()
    
 protected:
  void ShowContextMenu(const wxPoint& pos);

 public:
  
  // ctor, dtors
  DataHistoryList (wxWindow *parent,
		   const wxWindowID id,
		   const wxPoint& pos,
		   const wxSize& size,
		   signed int style,
		   ewView *view ); ///< constructor
    
  virtual ~DataHistoryList(); ///< destructor
  ewDocument *GetDocument();
  const ewDocument *GetDocument() const;

  // virtual functions and a VIRTUAL list is required
  virtual wxListItemAttr *OnGetItemAttr(long item) const; ///< get item attribute 
  virtual wxString OnGetItemText(long item, long column) const; ///<  returns string
  virtual int OnGetItemImage(long item) const; ///< returns icon index
  virtual int OnGetItemColumnImage(long item, long column) const; ///< returns icon index
  
  // value added additions
  virtual void ClearList(); ///< clears the string and icon index arrays
  virtual void DoRefresh(); ///< gets fresh composition data from the LtxListDoc
  virtual svTransport *GetLastSvt(); ///< make my life a little easier
    
  // event handlers
  void OnListDClick(wxListEvent& event);
  void OnListSelected(wxListEvent& event);  
  void OnContextMenu(wxContextMenuEvent& event);
  void OnCommand ( wxCommandEvent& event);
  void OnSize (wxSizeEvent& event);
};



/** this class abstracts the actual debugger that gets
    connected to utlrt. it handles the debugger process,
    spawning, attaching, detach/close based on the pid,
    i/o sockets and running status.
*/
class debuggerProcessInterface
{
 protected :
  int m_debugger_pid;       // debugger pid
  wxString m_debugger_name; // debugger name
  int m_target_pid;         // target pid
  wxString m_target_name;   // target name
  wxString m_target_args;   // target program arguments
  IdeDebuggerState m_debugger_status; // status for the interface to the debugger
  wxString m_from_lines; // lines of text from debugger 
  IdeDebugDocument *m_parent; // parent document
  std::vector<std::shared_ptr<ResponsePackage>> m_uresponses;   // user response fifo  
  std::vector<std::shared_ptr<ResponsePackage>> m_sresponses;   // service response fifo  
  std::shared_ptr<CommandPackage> m_post_command;  //command being processed --12-22 only one at at time
  std::shared_ptr<ResponsePackage> m_last_uresponse;  //stream of command responses
  std::shared_ptr<ResponsePackage> m_last_sresponse;  //stream of stderr responses
  int m_got_cmd, m_got_uresp, m_got_sresp; // handles for command, response activities
  int m_attach_state; // attach sequencing
  //12-22 int m_cmd_retry; // limit command retrys 
  UTL_IDEData *m_utl_idedata; // object that interfaces to SVs and gates semaphore in utlrt
  UTL::BasicVar *m_basicvar_ptr; // Ptr to the var in utlrt
  wxString m_sv_handle_name; ///<  name of the sv that we have the handle for 3-17-09
  int m_echo_debug; /// echos debug communications to stderr 1-14-09 VG
  svTransport *m_svptr; ///< pointer to a sv transport object to write back
  bool svptr_interlock;
  signed int m_internal_debug;  ///< for internal debugging 125621
  signed int m_exit_timeout;    ///< for internal debugging 125621
  signed int m_sync1_timeout;   ///< for internal debugging 125621
  signed int m_sync2_timeout;   ///< for internal debugging 125621
  int m_stack_levels;     ///< for 125621
  FILE *m_debug_chatter; // 126655 make transcript file of debugger io 12-8-09 VG
  int m_in_suspend;   //1-7 flag to see if we are suspended in the utlrt service loop
  int m_in_reset;     //1-7 in reset flag
  int m_walk_code;    //1-7 flag to trace debugger command until it reaches a stopping point
  int m_thread_flux;  //1-13 if threads start dying dont issue more commands until they return
  bool m_debuggerlog; //1-25 log input and output from controlled debugger
  bool m_reset_requested;  // 137088 flag to show we have discovered a reset request
  IdeOutlineService *m_outlineService; // Pointer to outline code Build&Run service
  wxString m_outlineLib;
  wxString m_outlineCallback;

  bool m_bNewResponse;
  wxArrayString m_arrResponse; 

  virtual int detach_program_nq(); //detach debugger from target program, debugger is still running
  virtual int kill_debugger_nq(); // kill debugger, clean up, no questions asked, shouldnt fail.
  
  // command-response processing for use in check_debugger
  int getUserResponseHandle();
  virtual int numUserResponses();  // how many user responses have been recieved
  virtual int numServiceResponses();  // how many service responses have been recieved
  virtual void pushUserResponse ( std::shared_ptr<ResponsePackage> ); // push a new response into the fifo
  virtual void pushServiceResponse ( std::shared_ptr<ResponsePackage> ); // push a new response into the fifo
  virtual std::shared_ptr<CommandPackage> GetPostedCommand() { return m_post_command; } // return the posted command
  virtual std::shared_ptr<ResponsePackage> nextUserResponse(); // takes response out of the fifo puts in last  
  virtual std::shared_ptr<ResponsePackage> nextServiceResponse(); // takes response out of the fifo and puts in last
  virtual std::shared_ptr<ResponsePackage> GetLastUserResponse() { return m_last_uresponse; }
  virtual std::shared_ptr<ResponsePackage> GetLastServiceResponse() { return m_last_sresponse; }
  virtual int handleResponse ( int, CommandPackage const& ); // decode and process a response
  virtual void IssueCommand (std::shared_ptr<CommandPackage>); // issue a command from the fifo to the debugger
  virtual void SetAttachState( int );  // for debugger initialization sequencing
  virtual int handleEvent ( int, IdeDebuggerQuery, const wxString & ); // decode and process a event

  // Debugging functions
  int clockG();
  void clockStart(const wxString& strTitle);
  void clockSplit(const wxString& strTitle, bool tv = true);
  void clockStop(const wxString& strTitle, bool tv = true);
  int m_iTimerValue[100];
  wxArrayString m_clockTitles;
  int m_iTimerValNum;
  DBG_TYPE debuggerType;
  
 public :
  debuggerProcessInterface( IdeDebugDocument * );  // constructor
  virtual ~debuggerProcessInterface(); // destructor
  virtual int register_document ( IdeDebugDocument * ); 
  virtual IdeDebugDocument *get_document() { return m_parent; }
  virtual debuggerController *get_controller();  // returns pointer to controller
  virtual int is_debugger_running(); // do check on pid to see if the debugger is running
  virtual int set_debugger_name ( const wxString & ); // sets the name of the debugger (path?)
  virtual int set_target_name ( const wxString & ); // sets the target name (path?)
  virtual int set_target_args ( const wxString & ); // sets the targets arguments
  virtual int spawn_debugger(); // spawn debugger, connect up io
  virtual int attach_utlrt();   // attach to our utlrt
  virtual int attach_pid (int); // attach to a specific targets pid instead of utlrt
  virtual int run_program ( const wxString &, const wxString & ); // start a program by name, args.
  virtual int detach_program(); //detach debugger from target program, debugger is still running
  virtual int kill_program(); // kill target program, debugger is still running
  virtual int kill_request(); // kill debugger, clean up
  virtual int kill_debugger(); // kill debugger, clean up
  virtual void set_debugger_pid( int ); //12-23 set debugger pid
  virtual int get_debugger_pid(); // return debugger pid
  virtual void set_target_pid( int); //12-23 target program pid
  virtual int get_target_pid(); // return target program pid
  virtual int set_debugger_status( IdeDebuggerState ); // sets the debugger interface status 
  virtual IdeDebuggerState get_status(); // return status of debugger-target collective
  virtual wxString get_paths(); // get search path for debugger
  virtual int set_paths(const wxString &); // set search path for debugger
  virtual wxString get_directories(); // get source code search path for debugger
  virtual int set_directories(const wxString &); // set source code search path for debugger
  
  virtual IdeDebuggerState check_debugger(); // checks debugger for status, command-respo changes (for polling)
  virtual int read_stdout( const wxString &) { return 0; } // reads responses from debugger
  virtual int read_stderr( const wxString &) { return 0; } // reads responses from debugger
  virtual int GetAttachState(); // attach sequencing
  virtual UTL_IDEData *GetUtlIdedata(); // object that interfaces to SVs and gates semaphore in utlrt
  virtual void SetSvPtr ( UTL::BasicVar *, const wxString & ); // cache sv of interest
  virtual void SetNullSvPtr ();
  virtual UTL::BasicVar * GetSvPtr (); // get sv handle of interest
  virtual const wxString &GetSvName();
  virtual bool ValidSvPtr(); // is cached sv handle valid ?
  virtual void queue_pending_breakpoints(); // talk to breakpoint database
  virtual void set_echo( int value ) { m_echo_debug = value; } // debug echo 1-14-09 VG
  virtual void setWriteSV ( svTransport * ); // intent to writeSV and clear 3-11-2009
  virtual bool checkWriteSV(); // check write intent 3-11-2009
  virtual bool checkWriteSVLock(); // check write intent 3-11-2009
  virtual int GetStackLevels() const; // returns the number of stack levels to view 125695
  virtual void set_suspend(); //1-7 initiate suspension service loop, if not already set
  virtual void stop_suspend( bool force=false ); //1-7 stop suspend (utlrt service loop), if not already stopped
  virtual int getInSuspend() const; //1-7
  virtual int getInReset() const; //1-7
  virtual int getInWalk() const; //1-7
  virtual void setInSuspend(int);  //1-7
  virtual void setInReset(int);  //1-7
  virtual void setInWalk(int);  //1-7
  virtual void setInFlux(int);  //1-13 thread flux
  virtual int getInFlux();  //1-13 thread flux
  virtual int incFlux();  //1-13 thread flux delay mechanism
  virtual void handleReset(); //1-18 handle reset in proci
  virtual void handleResetFinish(); //1-19 handle reset in proci
  void StatusReport ( wxString &content );  //1-25 get data for report
  virtual void ClearPostedCommand() { m_post_command = NULL; } //4-13 unreference the posted command
  virtual bool GetResetRequested() const { return m_reset_requested; } // 137088 
  virtual void SetResetRequested ( bool val ) { m_reset_requested = val; } // 137088
  virtual void setDup(IdeDebugDocument * doc, int level);

  virtual wxString FormatUntilLocationString(const wxString &fName, int line);

   // Called in debuggerController::getLocalsOutline to pass the outline code Build&Run (OCBR) service pointer
  virtual void SetOutlineService(IdeOutlineService* outlineService);
  void SetImmediateLib(const wxString &libPath, const wxString &callbackName);
  // Called in debuggerProcessInterface::handleResponse to reset the OCBR to make it possible to run another outline code
  virtual void ResetOutlineService();
  // Call this function before setting OCBR
  virtual bool CanSetOutlineService();
  virtual DBG_TYPE getDebuggerType();

};


class tvProcI : public debuggerProcessInterface
{
 protected :
  std::shared_ptr<ResponsePackage> m_current_uresponse; 
  std::shared_ptr<ResponsePackage> m_current_sresponse;
  int tnum; // exec thread num
  int fnum; // thread that had a fault

  #define BOOL_VAR_COUNT    8
  static const char* m_arrBoolVarNames[BOOL_VAR_COUNT];
  wxString m_strBoolType;
  
  virtual int detach_program_nq(); //detach debugger from target program, debugger is still running
  virtual int kill_debugger_nq(); // kill debugger, clean up, no questions asked, shouldnt fail.
  
  std::shared_ptr<ResponsePackage> GetUserResponse();
  std::shared_ptr<ResponsePackage> AllocUserResponse();
  void ClearUserResponse();
  std::shared_ptr<ResponsePackage> GetServiceResponse();
  std::shared_ptr<ResponsePackage> AllocServiceResponse();
  void ClearServiceResponse();

  virtual int handleResponse ( int, CommandPackage const& );
  virtual int handleEvent ( int, IdeDebuggerQuery, const wxString & ); // decode and process a event
  virtual void IssueCommand (std::shared_ptr<CommandPackage>); // issue a command from the fifo to the debugger

  void IsBoolS(const wxString& strLine);
  void ReplaceBoolTipValues(wxString& strLine);

 public :
  tvProcI( IdeDebugDocument *, const wxString& debugger);  // constructor
  virtual ~tvProcI(); // destructor
  virtual int spawn_debugger(); // spawn debugger, connect up io
  virtual int attach_utlrt();   // attach to our utlrt
  virtual int is_debugger_running(); // do check on pid to see if the debugger is running
  virtual int attach_pid (int); // attach to a specific pid instead of utlrt
  virtual int run_program ( const wxString &, const wxString & ); // start a program.
  virtual int detach_program(); //detach debugger from target program, debugger is still running
  virtual int kill_program(); // kill target program, debugger is still running
  virtual int kill_request(); // kill debugger, clean up
  virtual int kill_debugger(); // kill debugger, clean up
  virtual int set_debugger_status( IdeDebuggerState ); // sets the debugger interface status 
  virtual IdeDebuggerState get_status(); // return target program pid
  virtual wxString get_paths(); // get search path for debugger
  virtual int set_paths(const wxString &); // set search path for debugger
  virtual wxString get_directories(); // get source code search path for debugger
  virtual int set_directories(const wxString &); // set source code search path for debugger
  virtual IdeDebuggerState check_debugger(); // checks debugger for status changes (for polling)
  
  //  virtual int set_command(const wxString &, IdeDebuggerQuery ); // sends tvcli strings
  virtual int read_stdout( const wxString &); // read a d1.<> terminated response from tv
  virtual int read_stderr( const wxString &); // reads responses from debugger

  void printSV ();  // output an sv
  void writeSV ( svTransport * );  // write contents back to SV 2-25-09 VG 
  void writeSV2 ( svTransport * );  // write contents back to SV 2-25-09 VG 
  void queue_pending_breakpoints(); // talk to breakpoint database

  virtual signed int internal_debug(); // are we adding assistive debugging?
  virtual void handleReset(); //1-18 handle reset in proci
  virtual void handleResetFinish(); //1-19 handle reset in proci
  virtual void setDup(IdeDebugDocument * doc, int level);
  virtual wxString FormatUntilLocationString(const wxString &fName, int line);
};

/** debuggerController issues commands, requests
    to the connected debugger. subclass for 
    specific debuggers. All methods return 0 if 
    successful.
    
    12-21-09 Its role has changed to be a translater
    from abstact debugger actions to vendor specific
    commands.

*/
class debuggerController
{
 protected :
  debuggerProcessInterface *m_proci;
 
 public:
  debuggerController( debuggerProcessInterface * );
  virtual ~debuggerController();

  virtual debuggerProcessInterface *get_proci();
  virtual IdeDebugDocument *get_parent();  
  virtual void send_interrupt(); //12-22

  // id integration
  virtual std::shared_ptr<CommandPackage> menu_cmd( wxWindowID id ); // do a command by defined wxwidgets id
  virtual std::shared_ptr<CommandPackage> menu_cmd_int(wxWindowID id, int ); // with and additional int arg
  virtual std::shared_ptr<CommandPackage> menu_cmd_string(wxWindowID id, const wxString & ); // with and additional int arg
  
  // debugger execution control  
  ///  virtual CommandPackage *command ( const wxString &, IdeDebuggerQuery ); // gui requests service
  virtual std::shared_ptr<CommandPackage> user_command ( const wxString & ); // enter a command as on the debugger command line

  virtual std::shared_ptr<CommandPackage> attach(int target_pid); // attach to utlrt
  virtual std::shared_ptr<CommandPackage> stop(); // halt(stop) the target execution
  virtual std::shared_ptr<CommandPackage> cont(); // resume target execution
  virtual std::shared_ptr<CommandPackage> step(); // Run to next source line or instruction. If the next 
                         // line/instruction calls a function, the function will be 
                         // "stepped into". Execution will stop within the function.
  virtual std::shared_ptr<CommandPackage> next(); // Run to next source line or instruction. If the next 
                         // line/instruction calls a function, the entire function 
                         // will be executed and control will return to the next source 
                         // line or instruction (the function is "stepped over").
  virtual std::shared_ptr<CommandPackage> finish();  // Execute to the completion of a function. Returns to the 
                         // instruction after the one which called the function.
  virtual std::shared_ptr<CommandPackage> until(const wxString &until);   // continue execution until a src line is reached past the current line
  virtual std::shared_ptr<CommandPackage> stepi();   // Similar to Step, but applies only to machine instructions 
  virtual std::shared_ptr<CommandPackage> nexti();   // Similar to Next, but applies only to machine instructions 
  virtual std::shared_ptr<CommandPackage> set_pc(const wxString &exec_thread, const wxString &untilLocation);      // 126217 UTL TestTool move the execution pointer 
  virtual std::shared_ptr<CommandPackage> run();  // rerun the target program 

  virtual std::shared_ptr<CommandPackage> stackup();  // move up in the stack
  virtual std::shared_ptr<CommandPackage> stackdown();  // move down in a stack

  // request information from debugger to databases
  virtual std::shared_ptr<CommandPackage> getThreadStatus(); // returns debugger operational staus
  virtual std::shared_ptr<CommandPackage> getThreads(); // returns thread composition to db
  virtual std::shared_ptr<CommandPackage> getLocals(); // returns local variables to db
  virtual std::shared_ptr<CommandPackage> getStack(); // returns call stack(s) to db
  virtual std::shared_ptr<CommandPackage> getBreakpoints(); // returns breakpoints to db
  virtual std::shared_ptr<CommandPackage> unBreakpoint(int); // return from unison breakpoint experiment

  // debugger services
  virtual std::shared_ptr<CommandPackage> printVariable(const wxString &); // print "something"
  virtual std::shared_ptr<CommandPackage> printDASVGet(int handle, const wxString &str);
  virtual std::shared_ptr<CommandPackage> setVariable(const wxString &, const wxString & ); //set "something" to "something"
  virtual std::shared_ptr<CommandPackage> setStackLevels( const wxString & ); // sets frame of interest in a stack 
  virtual std::shared_ptr<CommandPackage> setBreakpoint(int, const wxString &, const wxString &, const wxString &); // sets breakpoints by line,file,func, condition
  virtual std::shared_ptr<CommandPackage> setBreakFunction(const wxString &, const wxString &, const wxString &); // sets breakpoints by func, file 
  virtual std::shared_ptr<CommandPackage> setBreakEnable ( int, int ); // enable, disable breakpoints by "handle"
  virtual std::shared_ptr<CommandPackage> deleteBreakpoint ( int ); // delete breakpoint by "handle"
  virtual std::shared_ptr<CommandPackage> dumpStacks();

  // a meta command to enable/disable breakpoints because if you 
  // send the denable commands in sequentially, it skips every other one
  virtual std::shared_ptr<CommandPackage> setBreakCommand ( const wxString & );  
  virtual std::shared_ptr<CommandPackage> loadBreakpointFile (  const wxString & ); //125933 
  virtual std::shared_ptr<CommandPackage> saveBreakpointFile (  const wxString & ); //125933 
  virtual std::shared_ptr<CommandPackage> syncBreakpoints (); //125933 
  virtual std::shared_ptr<CommandPackage> findExecThread(); // process to find exec thread 125695
  virtual std::shared_ptr<CommandPackage> execThreadState(); // exec thread state 125695
  virtual std::shared_ptr<CommandPackage> execThreadMessage(); // exec thread message 125695
  virtual std::shared_ptr<CommandPackage> user_reset(); // 126655 the user pressed reset on optool
  virtual std::shared_ptr<CommandPackage> warn_step_throw(); // 126655 configure debugger capabilities
  virtual std::shared_ptr<CommandPackage> custom_procs(); // install custom debugger commands 126655
  virtual std::shared_ptr<CommandPackage> custom_focus ( pthread_t ); // custom thread id focus behavior 126655 
  virtual std::shared_ptr<CommandPackage> custom_reset(); // custom reset behavior 126655
  virtual std::shared_ptr<CommandPackage> custom_sync(); // custom gui resync behavior 126655
  virtual std::shared_ptr<CommandPackage> set_paths(const wxString &);  // 126931 fix paths in debugger  
  virtual std::shared_ptr<CommandPackage> set_focus(const wxString &);  //12-21
  virtual std::shared_ptr<CommandPackage> execOutline(const wxString &libPath, const wxString &callbackName);
  virtual std::shared_ptr<CommandPackage> getLocalsOutline(IdeOutlineService *outlineService, const wxString &lib, const wxString &callback, bool unisonBreak = false);
  virtual std::shared_ptr<CommandPackage> start_service_loop();  //1-7 sv service to start service loop
  virtual std::shared_ptr<CommandPackage> stop_service_loop(); //1-8 pseudo command to stop suspend state in stream
  virtual std::shared_ptr<CommandPackage> press_reset(); //1-14 solicit reset in tool
  virtual std::shared_ptr<CommandPackage> rev_threads(); //1-18 rev up (restart) the non focused threads 
  virtual std::shared_ptr<CommandPackage> restore_brkenable(); //1-19 restore enable setting for brkpts after reset 
  virtual std::shared_ptr<CommandPackage> statestack(); // 1-20 get the thread state and stack in one command
  virtual std::shared_ptr<CommandPackage> stepoff_init(const wxString &);  //3-5 intall magic breakpoint 
  virtual std::shared_ptr<CommandPackage> stepoff_enable();  //3-5 stepoff to nowhere breakpoint enable
  virtual std::shared_ptr<CommandPackage> stepoff_disable(); //3-5 stepoff to nowhere breakpoint disable

virtual std::shared_ptr<CommandPackage> lib_workaround() { return NULL; } //9-15-10 VG experiment for totalview workaround

virtual std::shared_ptr<CommandPackage> sean_dettach() { return NULL; } //10-22 Sean detach scenerio
virtual std::shared_ptr<CommandPackage> sean_reattach( const wxString & ) { return NULL; } //10-22 Sean detach scenerio

};



/** totalview controller derived from debuggerController */
class tvController : public debuggerController
{
  protected :
    wxString m_current_focus;
 public:
  tvController( debuggerProcessInterface * );
  virtual ~tvController();
  virtual void send_interrupt(); //12-22

  // id integration
  virtual std::shared_ptr<CommandPackage> menu_cmd( wxWindowID id ); // do a command by defined wxwidgets id
  virtual std::shared_ptr<CommandPackage> menu_cmd_int(wxWindowID id, int ); // with and additional int arg
  virtual std::shared_ptr<CommandPackage> menu_cmd_string(wxWindowID id, const wxString & ); // with and additional int arg

  // debugger execution control  
  ///  virtual CommandPackage *command ( const wxString &, IdeDebuggerQuery ); // enter a command as on the debugger command line
  virtual std::shared_ptr<CommandPackage> user_command ( const wxString & ); // enter a command as on the debugger command line

  virtual std::shared_ptr<CommandPackage> attach(int target_pid); // attach to utlrt
  virtual std::shared_ptr<CommandPackage> stop(); // halt the debugger
  virtual std::shared_ptr<CommandPackage> run();  // rerun the executable 
  virtual std::shared_ptr<CommandPackage> cont(); // resume program execution
  virtual std::shared_ptr<CommandPackage> step(); // execute to the next line of source (number of steps)
  virtual std::shared_ptr<CommandPackage> next(); // continue to next source line in the current stack frame
  virtual std::shared_ptr<CommandPackage> finish(); // continue execution until just after the func in the sel stack frame
  virtual std::shared_ptr<CommandPackage> until(const wxString &until); //continue execution until a src line is reached past the current line
  virtual std::shared_ptr<CommandPackage> stepi(); // execute one machine instruction
  virtual std::shared_ptr<CommandPackage> nexti(); // execute one machine instruction, if it is a func, proceed until func returns
  virtual std::shared_ptr<CommandPackage> stackup();  // move up in the stack
  virtual std::shared_ptr<CommandPackage> stackdown();  // move down in a stack
  virtual std::shared_ptr<CommandPackage> set_pc(const wxString &exec_thread, const wxString &untilLocation);      // 126217 UTL TestTool move the execution pointer 
  // request information from debugger to databases
  virtual std::shared_ptr<CommandPackage> getThreadStatus(); // returns debugger operational status
  virtual std::shared_ptr<CommandPackage> getThreads(); // returns thread composition to db
  virtual std::shared_ptr<CommandPackage> getLocals(); // returns local variables to db
  virtual std::shared_ptr<CommandPackage> getStack(); // returns call stack(s) to db
  virtual std::shared_ptr<CommandPackage> dumpStacks();
  virtual std::shared_ptr<CommandPackage> getBreakpoints(); // returns breakpoints to db
  virtual std::shared_ptr<CommandPackage> unBreakpoint(int); // return from unison breakpoint experiment
  // debugger services
  virtual std::shared_ptr<CommandPackage> printVariable(const wxString &); // print "something"
  virtual std::shared_ptr<CommandPackage> printDASVGet(int handle, const wxString &str);
  virtual std::shared_ptr<CommandPackage> setVariable(const wxString &, const wxString & ); //set "something" to "something"

  virtual std::shared_ptr<CommandPackage> setBreakpoint(int, const wxString &, const wxString &, const wxString &); // sets breakpoints 
  virtual std::shared_ptr<CommandPackage> setBreakFunction(const wxString &, const wxString &,const wxString &); // sets breakpoints by func, file 
  virtual std::shared_ptr<CommandPackage> setBreakEnable ( int, int ); // enable, disable breakpoints
  virtual std::shared_ptr<CommandPackage> deleteBreakpoint ( int ); // delete breakpoint by "handle"
  // a meta command to enable/disable breakpoints because if you 
  // send the denable commands in sequentially, it skips every other one
  virtual std::shared_ptr<CommandPackage> setBreakCommand ( const wxString & ); 

  virtual std::shared_ptr<CommandPackage> execThreadState(); // exec thread state 125695
  virtual std::shared_ptr<CommandPackage> execThreadMessage(); // exec thread message 125695
  virtual std::shared_ptr<CommandPackage> loadBreakpointFile ( const wxString & ); //125933 
  virtual std::shared_ptr<CommandPackage> saveBreakpointFile ( const wxString & ); //125933 
  virtual std::shared_ptr<CommandPackage> syncBreakpoints (); //125933 

  virtual std::shared_ptr<CommandPackage> user_reset(); // 126655 the user pressed reset on optool
  virtual std::shared_ptr<CommandPackage> warn_step_throw(); // 126655 configure debugger capabilities
  virtual std::shared_ptr<CommandPackage> custom_procs(); // install custom debugger commands 126655
  virtual std::shared_ptr<CommandPackage> custom_focus ( pthread_t ); // custom thread id focus behavior 126655 
  virtual std::shared_ptr<CommandPackage> custom_reset(); // custom reset behavior 126655
  virtual std::shared_ptr<CommandPackage> custom_sync(); // custom gui resync behavior 126655
  virtual std::shared_ptr<CommandPackage> set_paths(const wxString &);  // 126931 fix paths in debugger  
  virtual std::shared_ptr<CommandPackage> setStackLevels ( const wxString &levels );
  virtual std::shared_ptr<CommandPackage> set_focus(const wxString &);  //12-21
  virtual std::shared_ptr<CommandPackage> execOutline(const wxString &libPath, const wxString &callbackName);
  virtual std::shared_ptr<CommandPackage> getLocalsOutline(IdeOutlineService *outlineService, const wxString &lib, const wxString &callback, bool unisonBreak = false);
  virtual std::shared_ptr<CommandPackage> start_service_loop();  //1-7 sv service to start service loop
  virtual std::shared_ptr<CommandPackage> stop_service_loop(); //1-8 pseudo command to stop suspend state in stream
  virtual std::shared_ptr<CommandPackage> press_reset(); //1-14 solicit reset in tool
  virtual std::shared_ptr<CommandPackage> rev_threads(); //1-18 rev up (restart) the non focused threads 
  virtual std::shared_ptr<CommandPackage> restore_brkenable(); //1-19 restore enable setting for brkpts after reset 
  virtual std::shared_ptr<CommandPackage> statestack(); // 1-20 get the thread state and stack in one command
  virtual std::shared_ptr<CommandPackage> stepoff_enable();  //3-5 stepoff to nowhere breakpoint enable
  virtual std::shared_ptr<CommandPackage> stepoff_disable(); //3-5 stepoff to nowhere breakpoint disable
  virtual std::shared_ptr<CommandPackage> stepoff_init(const wxString &);  //3-5 intall magic breakpoint 

  virtual std::shared_ptr<CommandPackage> lib_workaround(); //9-15-10 VG experiment for totalview workaround

  virtual std::shared_ptr<CommandPackage> sean_dettach(); //10-22 Sean detach scenerio
  virtual std::shared_ptr<CommandPackage> sean_reattach( const wxString & ); //10-22 Sean detach scenerio
};


// function to spawn the other program to debug dialog
int make_debug_other_dialog( IdeFrame *parent, IdeDebugClient * );
// factory functions to make different debuggers happen
debuggerProcessInterface *DPIFactory ( const wxString &, IdeDebugDocument * );
debuggerController *DCFactory ( const wxString &, debuggerProcessInterface *);



/**
   this is the interface to a debugger
   this will keep all of out communication state vars
   and etc... yada ...
 */
class IdeDebugDocument: public ewDocument
{
   DECLARE_DYNAMIC_CLASS(IdeDebugDocument)
 private:
  stackTable *m_stktable;      ///< stack data interface
  IdeDebugClient m_client;     ///< what is being debugged
  wxString m_cdpos_file;       ///< cached current debug position file 
  int m_cdpos_line;            ///< cached current debug position file
  int m_cdpos_sn;              ///< cached current test program serial number
  int m_numthreads;            ///< number of threads in the target program
  wxString m_exec_thread;      ///< exec thread in debugger terms ( i.e 3 ) 131548
  wxString m_threadstr;        ///< string that is the exec thread handle 123340
  wxString m_stop_message;     ///< long form of stop message for console
  wxString m_stop_status;      ///< short form of stop message for status bar
  debugStacks *m_stack_db;            ///< stack database
  debuggerController *m_controller;   ///< controller to issue commands to connected debugger
  debuggerProcessInterface *m_interface; ///< debugger interface 
  DebuggerProcess *m_process;        ///< i/o process
    // for async value tool tips in the stc while debugging
  wxString m_tip_file;      ///< what file a debug tip was requested from
  int m_tip_line;           ///< what line a debug tip was requested from
  wxString m_tip_var;       ///< the debug variable requested
  wxString m_tip_string;    ///< the debug tip requested
  IdeStcDocument *m_tip_stc; ///< tip instigator editor pointer
  debugDataHistory m_data_history; ///< debugger data history
  debugDataWatch m_data_watch; ///< debugger reimplementation of watched variables
  bool m_debugger_inited; ///< minimal support to know when the user is ok to make changes after the debugger is started
  int m_debug_debug; ///< 125695 tooltips missing on tester  
  wxString m_until_location; ///< 126006 run to location, can be file#line or function?
  wxTimer m_suspendTimer; ///< countdown to debugger suspended 126655
  wxTimer m_walkTimer; ///< 126655 countdown to warning the debugger has not reached its destination 
   //12-21 command tracking
  std::shared_ptr<CommandPackage> m_cmd_sent;  //12-21
  std::shared_ptr<ResponsePackage> m_cmd_recv; //12-21
  std::vector<std::shared_ptr<CommandPackage>> m_cmdfifo;
  debuggerBreakpoints *m_brkii; //1-5 integrate new breakpoint subsystem 
  breakpointTable *m_brktable; //1-6 move breakpoint data interface back
  pthread_t m_exec_thread_id; ///< 126655 monitor exec thread id for debugger
  int m_suspend_time; ///< 147474 configured value for suspend mode switching after editor inactivity
  bool m_unison_break;
 
 public:
  virtual int numCommands();   // how many commands have been issued
  virtual void pushCommand (std::shared_ptr<CommandPackage>); // push a new command into the fifo
  virtual std::shared_ptr<CommandPackage> nextCommand(); // takes command out of the fifo and puts it in m_last_command 
  virtual void zapCommands(); // 1-7 to clear the command stack and current command

  IdeDebugDocument();
  virtual ~IdeDebugDocument();
  wxSTD ostream& SaveObject(wxSTD ostream& ); 
  wxSTD istream& LoadObject(wxSTD istream& ); 
  virtual bool OnSaveDocument(const wxString& filename);
  virtual bool OnOpenDocument(const wxString& filename);
  virtual bool OnCreate(const wxString& path, signed int userflags); // process user flags as the pid
  virtual bool OnUserFlags( signed int userflags ); // process user flags as the pid
  virtual ewView *GetDebugView(const wxString & ); // returns view for given viewTypeName
  virtual bool IsModified(void) const;
  virtual void Modify(bool mod);
  virtual void SetClient (const IdeDebugClient & );
  virtual IdeDebugClient & GetClient();
  virtual int SetController ( debuggerController *ctrl ) { m_controller = ctrl; return 0; }
  virtual int SetProcI ( debuggerProcessInterface *ctrl ) { m_interface = ctrl; return 0; }
  virtual int SetProcess ( DebuggerProcess  *proc ) { m_process = proc; return 0; }
  virtual debuggerController *GetController() { return m_controller; }
  virtual debuggerProcessInterface *GetProcI() { return m_interface; }
  virtual DebuggerProcess *GetProcess() { return m_process; }
  virtual std::shared_ptr<CommandPackage> GetSentCommand() { return  m_cmd_sent; } //12-22
  virtual std::shared_ptr<ResponsePackage> GetRecvCommand() { return m_cmd_recv; } //12-22
 
   // ui delegate objects
  virtual stackTable *GetStkTable() const { return m_stktable; }
  virtual breakpointTable *GetBrkTable() const { return m_brktable; }
  // databases
  virtual debuggerBreakpoints  *GetBrkii() { return m_brkii; }
  virtual debugStacks *GetStackArray() { return m_stack_db; }
  virtual debugDataHistory *GetDataHistory() { return &m_data_history; } //123340
  virtual debugDataWatch *GetDataWatch() { return &m_data_watch; } //123340
 
  bool EngageDebugger(); // find utlrt, and connect the debugger to i
  void DisengageDebugger(); // disconnect from connected target
  void KillDebugger(); // disconnect from connected target
  int DebugTarget ( int target_pid );
  int PollState(); // what is going on!
  void DebuggerIsReady(); // called when the debugger finishes setting up 124506 VG

  void SetDebuggerOn(bool DebuggerOn) {m_debugger_inited = DebuggerOn;}
  bool GetDebuggerOn() {return m_debugger_inited;}

  virtual void SetDebuggerCommand ( const wxString & ); //debugger "console" command
  void DebugRun();
  void DebugStepOver();
  void DebugStepInto();
  void DebugStepOut();
  void DebugUntil();  // run to 126006
  void DebugMovePC(); // 126217 UTL TestTool move the execution pointer
  void DebugActiveLine(); // 134657 
  void DebugExecuteOutlineCode(const wxString &libPath, const wxString &callbackName, bool unisonBreak, bool runImmediate);
  void DebugBuildOutlineCode(IdeOutlineService *outlineService, const wxString &libPath, const wxString &callbackName, bool unisonBreak);
  void DebugInitOutlineCode(IdeOutlineService *outlineService);
  void DebugCmdId ( wxWindowID id ); // forward ids
  void DebugCmdStrId ( wxWindowID id, const wxString & ); // forward ids
  void StcDebuggerValue ( IdeStcDocument *instigator, const wxString &name, int line ); // ask debugger for value -- stc api
  void SetDebuggerValue ( const wxString &name, const wxString &value); // set debugger value -- editor api
  //12-21 debugger services 
  void DebuggerGetState();  // get state of the debugger
  void DebuggerGetStack(); // get the current stack
  void DebuggerRefreshUserState(); // refresh user displays
  // breakpoints
  void DebuggerEventBreakpoint ( int actionnumber ); //12-22 what to do at a breakpoint event
  void DebuggerEventError (); //12-22 what to do at a error event
  void DebuggerThreadAppear(); //1-13 what to do at a thread appear event
 
  // editor integration
  virtual void ClearCurrentDebugPosition( int cdp = true, int tip = true); // clears the visuals, not the CLP 125451
  virtual int SetCurrentDebugPosition ( const wxString &file, int line, int make_active ); 
  virtual void UpdateDocuments(); // fix breakpoint and curpos marker on all open documents
  virtual void PushDebugTip ( const wxString &tip );
  virtual const wxString& GetTipFile() { return m_tip_file; } // 123340
  virtual int GetTipLine() { return m_tip_line; } // 123340
  virtual const wxString& GetTipVar() { return m_tip_var; } // 123340
  virtual const wxString& GetTipString() { return m_tip_string; } // 123340

  //118619
  void SetFrameNumber  (int);
  void SetThreadNumber  (int);
  void SetActiveThread (const wxString & );
  wxString GetActiveThread () const;
  const wxString &GetThread(); // 123340 

  // 123340 data history API
  void AddDataHistory ( DataHistoryBlob * );
  int NumDataHistory ();
  DataHistoryBlob *GetDataHistory(int index );
  void SetCDFile ( const wxString &file ) { m_cdpos_file = file; }  // debugger context info
  void SetCDLine ( int line ) { m_cdpos_line = line; }
  void SetCDSerial ( int sn ) { m_cdpos_sn = sn; }
  const wxString &GetCDFile() { return m_cdpos_file; }
  int GetCDLine() { return m_cdpos_line; }
  int GetCDSerial() { return m_cdpos_sn; }

  int getDebugDebug() const; // 125695

  const wxString& GetUntilLocation() { return m_until_location; } // run to 126006
  void SetUntilLocation ( const wxString &fName, int line );  // run to 126006


  void OnSuspendTimer ( wxTimerEvent& ); //126655 
  virtual void StartSuspendCount(IdeDebuggerQuery instagator = IDQ_none ); //126655
  virtual void RequestSuspend();  // 139376 request suspend mode
  virtual bool PendingSuspend() const;  // 139376 is the suspend timer running
  virtual void setInReset( int ); // reset handling 126655
  virtual int getInReset();
  void OnWalkTimer ( wxTimerEvent& ); //126655 give warning when step does not reach code in time
  virtual int startWalkAction(IdeDebuggerQuery instagator = IDQ_none ); //126655 put in the calls go, step, next, until, pc ... 
  virtual void walkCompleted(); //126655 put in the responses for go, step, next, until, pc ...
  virtual int getWalkState(); //126655 return step (reached code) state
  virtual void issueWalkMessage( bool got_there ); // gotta walk before you run...
  virtual void showWalkDialog();
  virtual void closeWalkDialog();
  virtual void handle_exec_thread( pthread_t ); //126655 fix debugger for exec thread changes
  int getAloFilePaths( wxString & ); // 126931 fix paths in debugger

  void SetCommandSent(std::shared_ptr<CommandPackage>);
  void SetCommandRecv(std::shared_ptr<ResponsePackage>);
  void ResetCommands(); // inconsistant data, restart command processing
  int IsCommandComplete(); // have we got a response?
  int canIssueCommand();
  pthread_t get_exec_tid() const; // 126655 monitor exec thread id for debugger 
  void set_exec_tid( pthread_t ); // 126655 monitor exec thread id for debugger
  void SystemStatusReport ( int sendto, const char *, int );  //1-25 issue a report to console or stdout
  bool handleLocalCommands ( const wxString & ); //2-3 some local commands to effect the testtool+debugger

  bool OnClientMessage( void* client_obj_ptr, // 127884 add EOT handling
			int16 message1, int16 message2, int16 message3, int16 message4, int16 message5 );

};

/** this is the primary debug view  */
class IdeDebugView : public ewView
{
 private:
  DECLARE_DYNAMIC_CLASS(IdeDebugView)
  DECLARE_EVENT_TABLE()
  wxWindow *m_frame; ///< pointer to the parent wxWindow object
  wxPanel  *m_editor;

 public:  
  IdeDebugView(); 
  ~IdeDebugView();
  wxPanel *GetEditor() const { return m_editor; }
  bool OnCreate(ewDocument *doc, signed int flags);
  bool OnClose(bool deleteWindow = true);
  void OnCommand (wxCommandEvent & ); // let the app/ui add commands
  void OnDraw(wxDC*) { }
  void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL); // breakpoint enable sync

  virtual exIdHandles  GetToolbarHandles();
  virtual exIdHandles  GetMenuHandles();

};

class DebugStackSheet : public UnisonSheet
{
public:
    DebugStackSheet(wxWindow*, wxWindowID, const wxPoint&, const wxSize&, signed int);
    void DoSheetDoubleClickEvent(wxSheetEvent& ev);
};

class StkWindow : public UnisonPanel 
{ 
  DECLARE_EVENT_TABLE()
 private:
  ewView  *m_view;  
  DebugStackSheet *m_grid;  
 protected:
  virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);
 public:
   StkWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
   void OnFocusWindow( wxFocusEvent & event); // focus 
   void OnFind(wxFindDialogEvent& event);//AA.
   ewView *GetView() const { return m_view; }
   UnisonSheet *GetSheet() const { return m_grid; }
   void OnCellRightDown( wxSheetEvent& ev ); // popup
};

/// debug stack editor
class DebugStackView : public ewView
{
  DECLARE_DYNAMIC_CLASS(DebugStackView)
private:
  wxWindow *m_parent;  
  UnisonPanel *m_panel;

 public:  
  DebugStackView();
  ~DebugStackView();
  wxPanel *GetEditor() const { return m_panel; }
  bool OnCreate(ewDocument *doc, signed int flags);
  void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);
  bool OnClose(bool deleteWindow = true);
  void OnFind(wxFindDialogEvent& event); 
  void OnDraw(wxDC*) { }
  void OnCommand (wxCommandEvent & );
  void OnThreadStack (wxCommandEvent & );
  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
  virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes
 
};

class stackAdapter : public SheetAdapterWx
{
 public:
  stackAdapter(){}
  ~stackAdapter(){}
  virtual int SSRowToCache(int ss_row);
  virtual int SSColToCache(int ss_col);
  virtual int CacheRowToObj(int cache_row);
  virtual int CacheColToObj(int cache_col);
};

class stackTable : public LTXSheetCacheTable 
{
private:
  IdeDebugDocument *m_doc;
  // data is kept in the IdeDebugDocument StackArray
  int m_verbose; // 126655 remove unfriendly stack information

public:
  stackTable( IdeDebugDocument *);
  virtual ~stackTable();
  int GetNumberRows();
  int GetNumberCols();
  void SetValue( const wxSheetCoords&, const wxString& ); 
  wxString GetValue( const wxSheetCoords& coords );
  bool IsEmptyCell( const wxSheetCoords& ) { return FALSE; }
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  virtual void makeCell( int grid_row, int grid_col );
  virtual void RefreshTable();
  virtual stackAdapter * GetAdapter() { return (stackAdapter*)GetSheetAdapter(); }
  virtual void SetAdapter(stackAdapter * adapter) { SetSheetAdapter(adapter); }
  // virtual void ResyncTable();  // resyncs table to stackArray dimensions 1-7-09 VG

  virtual void FlushCache();
  virtual void ApplyColumnWidths();
  virtual void Rebuild(bool redrawTable = true);
  virtual int getVerbose() const; // 126655
  virtual void setVerbose(int value){ m_verbose = value; } // 126655

};

/// for panel to enter debug commands directly to debugger
/// 118619 with embedded command entry
class DebugCommandView : public ewView
{
  DECLARE_DYNAMIC_CLASS(DebugCommandView)
private:
  wxWindow      *m_parent;    ///< pointer to aui tab window
  UnisonPanel   *m_panel;     ///< pointer to panel that holds stuff 
  FocusTextCtrl *m_editor;    ///< pointer to the output text
  FocusTextCtrl *m_cmdtext;  ///< pointer to the input text


 public:  
   DebugCommandView();
  ~DebugCommandView ();
  FocusTextCtrl *GetEditor() const { return m_editor; }
  FocusTextCtrl *GetCommands() const { return m_cmdtext; }
  wxPanel *GetPanel() { return m_panel; }
  bool OnCreate(ewDocument *doc, signed int flags);
  void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);
  bool OnClose(bool deleteWindow = true);
  void OnTextEnter(wxCommandEvent& event); // for entering gdb commands
  void OnFocusWindow(wxFocusEvent& event);

  void OnDraw(wxDC*) { }
  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
  virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes
};

 

// DebugDataView support classes 3-25-09 VG

class DebugDataSheet : public UnisonSheet
{
  DECLARE_CLASS(DebugDataSheet)
  DECLARE_EVENT_TABLE()

 protected:
  virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

 public:
  DebugDataSheet(wxWindow *parent, wxWindowID id,
		 const wxPoint& pos = wxDefaultPosition,
		 const wxSize& size = wxDefaultSize,
		 signed int style = wxWANTS_CHARS,
		 const wxString& name = wxT("DebugDataSheet")); // constructor
  virtual ~DebugDataSheet(); // destructor
  // event handlers
  void OnCellRightDown( wxSheetEvent& ev );
  void OnCommand ( wxCommandEvent& event);
  void DoSheetDoubleClickEvent(wxSheetEvent& event);
};



class DebugDataWindow : public UnisonPanel 
{ 
  DECLARE_EVENT_TABLE()
 private:
  ewView *m_view;  
  UnisonSheet *m_grid;
  wxImageList *m_imageList; // table specific images

 protected:
  virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);
 public:
   DebugDataWindow (ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size );
   ~DebugDataWindow();
   void OnFocusWindow( wxFocusEvent & event); // focus -- depricated?
   void OnFind(wxFindDialogEvent& event);//AA.
   ewView *GetView() const { return m_view; }
   UnisonSheet *GetSheet() const { return m_grid; }
   void OnCellRightDown( wxSheetEvent& ev ); // popup
};

class DebugDataAdapter : public SheetAdapterWx
{
 public:
   DebugDataAdapter(){}
   ~DebugDataAdapter(){}
  virtual int SSRowToCache(int ss_row);
  virtual int SSColToCache(int ss_col);
  virtual int CacheRowToObj(int cache_row);
  virtual int CacheColToObj(int cache_col);
};

class DebugDataTable : public LTXSheetCacheTable 
{
 private:
  // data is kept in the IdeDebugDocument m_data_history 
  IdeDebugDocument *m_doc;
 public:
  DebugDataTable( IdeDebugDocument *);
  virtual ~DebugDataTable();
  int GetNumberRows();
  int GetNumberCols();
  void SetValue( const wxSheetCoords&, const wxString& ); 
  wxString GetValue( const wxSheetCoords& coords );
  bool IsEmptyCell( const wxSheetCoords& ) { return FALSE; }
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  virtual void makeCell( int grid_row, int grid_col );
  virtual void RefreshTable();
  virtual DebugDataAdapter * GetAdapter() { return ( DebugDataAdapter*)GetSheetAdapter(); }
  virtual void SetAdapter( DebugDataAdapter* adapter) { SetSheetAdapter(adapter); }
  virtual void FlushCache();
  virtual void ApplyColumnWidths();
  virtual void Rebuild(bool redrawTable = true);
  virtual IdeDebugDocument *GetDoc() { return m_doc; }
};

/// data values viewer, now editor too 3-25-09 VG
class DebugDataView : public ewView
{
  DECLARE_DYNAMIC_CLASS(DebugDataView)
  private:
  // it uses the IdeDebugDocument m_data_history as data source
  wxWindow *m_parent;  
  UnisonPanel *m_editor;  // DataHistoryList *m_editor; // list control
  DebugDataTable *m_ddtable;

 public:  
  DebugDataView();
  ~DebugDataView();
  //FocusTextCtrl *GetEditor() const { return m_editor; }
  //DataHistoryList *GetEditor() const { return m_editor; }
  wxPanel *GetEditor() const { return m_editor; }
  DebugDataTable *GetDDTable () { return m_ddtable; }

  bool OnCreate(ewDocument *doc, signed int flags);
  void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);
  void OnFocusWindow(wxFocusEvent& event);

  bool OnClose(bool deleteWindow = true);
  void OnFind(wxFindDialogEvent& event); 
  void OnDraw(wxDC*) { }
  void OnCommand (wxCommandEvent & );
  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
  virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes
};


// gdb specific process interface
class gdbProcI : public debuggerProcessInterface
{
 protected :
  std::shared_ptr<ResponsePackage> m_current_uresponse; 
  std::shared_ptr<ResponsePackage> m_current_sresponse; 
  wxArrayString    m_responseArray;
  bool             m_newResponse;

  std::shared_ptr<ResponsePackage> GetUserResponse();
  std::shared_ptr<ResponsePackage> AllocUserResponse();
  void ClearUserResponse();
  std::shared_ptr<ResponsePackage> GetServiceResponse();
  std::shared_ptr<ResponsePackage> AllocServiceResponse();
  void ClearServiceResponse();

  virtual int detach_program_nq(); //detach debugger from target program, debugger is still running
  virtual int kill_debugger_nq(); // kill debugger, clean up, no questions asked, shouldnt fail.
 public :
  gdbProcI(IdeDebugDocument *, const wxString& debugger);  // constructor
  virtual ~gdbProcI(); // destructor
  virtual int spawn_debugger(); // spawn debugger, connect up io
  virtual int is_debugger_running(); // do check on pid to see if the debugger is running
  virtual int attach_utlrt();   // attach to our utlrt
  virtual int attach_pid (int); // attach to a specific pid instead of utlrt
  virtual int run_program ( const wxString &, const wxString & ); // start a program.
  virtual int detach_program(); //detach debugger from target program, debugger is still running
  virtual int kill_program(); // kill target program, debugger is still running
  virtual int kill_request(); // kill debugger, clean up
  virtual int kill_debugger(); // kill debugger, clean up
  virtual int set_debugger_status( IdeDebuggerState ); // sets the debugger interface status 
  virtual IdeDebuggerState get_status(); // return target program pid
  virtual wxString get_paths(); // get search path for debugger
  virtual int set_paths(const wxString &); // set search path for debugger
  virtual wxString get_directories(); // get source code search path for debugger
  virtual int set_directories(const wxString &); // set source code search path for debugger
  virtual IdeDebuggerState check_debugger(); // checks debugger for status changes (for polling)
  virtual int set_command(const wxString &, IdeDebuggerQuery ); // set source code search path for debugger
  virtual int read_stdout( const wxString &); // read a (gdb) terminated response from gdb
  virtual int read_stderr( const wxString &); // reads responses from debugger

  virtual void handleReset(); //1-18 handle reset in proci
  virtual void handleResetFinish(); //1-19 handle reset in proci

  virtual int handleResponse ( int issue_number, CommandPackage const& );
  virtual signed int internal_debug(); // are we adding assistive debugging?
  virtual void IssueCommand (std::shared_ptr<CommandPackage>); // issue a command from the fifo to the debugger
  virtual void setDup(IdeDebugDocument * doc, int level);
  void printSV ();  // output an sv
  void writeSV ( svTransport * );  // write contents back to SV 2-25-09 VG 
  void writeSV2 ( svTransport * );  // write contents back to SV 2-25-09 VG 

  virtual wxString FormatUntilLocationString(const wxString &fName, int line);

  // Use this function to sent SIGTRAP to utlrt
  // This function is used to set/del breakpoints, detach,... when debugger in "cont" mode
  void trapUtlrt();
  wxString resolveFile(const wxString &filename);
};

/** gdb controller derived from debuggerController */
class gdbController : public debuggerController
{
 public:
  gdbController( debuggerProcessInterface * );
  virtual ~gdbController();

  // id integration
  virtual std::shared_ptr<CommandPackage> menu_cmd( wxWindowID id ); // do a command by defined wxwidgets id
  virtual std::shared_ptr<CommandPackage> menu_cmd_int(wxWindowID id, int ); // with and additional int arg
  virtual std::shared_ptr<CommandPackage> menu_cmd_string(wxWindowID id, const wxString & ); // with and additional int arg

  // debugger execution control  
  virtual std::shared_ptr<CommandPackage> command ( const wxString &, IdeDebuggerQuery ); // enter a command as on the debugger command line
  virtual std::shared_ptr<CommandPackage> user_command ( const wxString & ); // enter a command as on the debugger command line

  virtual std::shared_ptr<CommandPackage> attach(int target_pid); // attach to utlrt
  virtual std::shared_ptr<CommandPackage> stop(); // halt the debugger
  virtual std::shared_ptr<CommandPackage> run();  // rerun the executable 
  virtual std::shared_ptr<CommandPackage> cont(); // resume program execution
  virtual std::shared_ptr<CommandPackage> step(); // execute to the next line of source (number of steps)
  virtual std::shared_ptr<CommandPackage> next(); // continue to next source line in the current stack frame
  virtual std::shared_ptr<CommandPackage> finish(); // continue execution until just after the func in the sel stack frame
  virtual std::shared_ptr<CommandPackage> until(const wxString &until); //continue execution until a src line is reached past the current line
  virtual std::shared_ptr<CommandPackage> stepi(); // execute one machine instruction
  virtual std::shared_ptr<CommandPackage> nexti(); // execute one machine instruction, if it is a func, proceed until func returns
  virtual std::shared_ptr<CommandPackage> set_pc(const wxString &exec_thread, const wxString &untilLocation);      // 126217 UTL TestTool move the execution pointer 
  virtual std::shared_ptr<CommandPackage> stackup();  // move up in the stack
  virtual std::shared_ptr<CommandPackage> stackdown();  // move down in a stack
  // request information from debugger to databases
  virtual std::shared_ptr<CommandPackage> getSignals(); // returns signal states to db?
  virtual std::shared_ptr<CommandPackage> getThreads(); // returns thread composition to db
  virtual std::shared_ptr<CommandPackage> getLocals(); // returns local variables to db
  virtual std::shared_ptr<CommandPackage> getStack(); // returns call stack(s) to db

  virtual std::shared_ptr<CommandPackage> getBreakpoints(); // returns breakpoints to db
  virtual std::shared_ptr<CommandPackage> unBreakpoint(int); // return from unison breakpoint experiment
  virtual std::shared_ptr<CommandPackage> loadBreakpointFile (  const wxString & ); //125933 
  virtual std::shared_ptr<CommandPackage> saveBreakpointFile (  const wxString & ); //125933 
  virtual std::shared_ptr<CommandPackage> syncBreakpoints (); //125933 
  virtual std::shared_ptr<CommandPackage> user_reset(); // 126655 the user pressed reset on optool
  virtual std::shared_ptr<CommandPackage> press_reset(); //1-14 solicit reset in tool
  virtual std::shared_ptr<CommandPackage> set_paths(const wxString &);  // 126931 fix paths in debugger  
  // debugger services
  virtual std::shared_ptr<CommandPackage> printVariable(const wxString &); // print "something"
  virtual std::shared_ptr<CommandPackage> printDASVGet(int handle, const wxString &str);
  virtual std::shared_ptr<CommandPackage> examineVariable(const wxString &); // examine "something"
  virtual std::shared_ptr<CommandPackage> setVariable(const wxString &, const wxString & ); //set "something" to "something"
  virtual std::shared_ptr<CommandPackage> handleSignal(int,int,int,int); // signal, stop, print pass
  // set data from databases to debugger
  virtual std::shared_ptr<CommandPackage> setBreakpoint(int, const wxString &,const wxString &,const wxString & ); // sets breakpoints 
  virtual std::shared_ptr<CommandPackage> setBreakFunction(const wxString &, const wxString &,const wxString &); // sets breakpoints by func, file 
  virtual std::shared_ptr<CommandPackage> setBreakEnable ( int, int ); // enable, disable breakpoints
  virtual std::shared_ptr<CommandPackage> deleteBreakpoint ( int ); // delete breakpoint by "handle"

  virtual std::shared_ptr<CommandPackage> execThreadState ( );
  virtual std::shared_ptr<CommandPackage> custom_focus ( pthread_t ); // custom thread id focus behavior 126655 

  virtual std::shared_ptr<CommandPackage> execOutline(const wxString &libPath, const wxString &callbackName);
  virtual std::shared_ptr<CommandPackage> getLocalsOutline(IdeOutlineService *outlineService, const wxString &lib, const wxString &callback, bool unisonBreak = false);

  virtual std::shared_ptr<CommandPackage> start_service_loop();  //1-7 sv service to start service loop
  virtual std::shared_ptr<CommandPackage> stop_service_loop(); //1-8 pseudo command to stop suspend state in stream
  virtual std::shared_ptr<CommandPackage> restore_brkenable(); //1-19 restore enable setting for brkpts after reset 
  virtual std::shared_ptr<CommandPackage> statestack(); // 1-20 get the thread state and stack in one command
  virtual std::shared_ptr<CommandPackage> stepoff_init(const wxString &);  //3-5 intall magic breakpoint 
  virtual std::shared_ptr<CommandPackage> stepoff_enable();  //3-5 stepoff to nowhere breakpoint enable
  virtual std::shared_ptr<CommandPackage> stepoff_disable(); //3-5 stepoff to nowhere breakpoint disable

  virtual void send_interrupt();

  virtual std::shared_ptr<CommandPackage> rev_threads(); //1-18 rev up (restart) the non focused threads 

  virtual std::shared_ptr<CommandPackage> sean_dettach(); //10-22 Sean detach scenerio
  virtual std::shared_ptr<CommandPackage> sean_reattach( const wxString & ); //10-22 Sean detach scenerio

};


//======================================================================
//
// UTL_IDEData(SV) viewer/editor  
//
//======================================================================
 

/// debug structured variable editor
class SVView : public ewView
{
  DECLARE_DYNAMIC_CLASS(SVView)
private:
  wxWindow *m_parent;  
  svTransport *m_svt;  ///< svTransport data source for viewer
  UnisonPanel *m_panel;    ///< top panel in the view.
  SVSheet *m_grid;     ///< wxsheet to show text values
  UnisonBarTender *m_uniBarMan; ///< handle to change gripper texts and states
  int m_viewids[UTL::MAX_SUPPORTED_SITES]; // array of (local) site controls
  int m_soloid;        ///< will report/record solo action
  SVTable *m_svtable;  ///< sheet data source for SV viewer
 
 public:  
  SVView();
  virtual ~SVView();
  wxPanel *GetEditor() const { return m_panel; }
  SVSheet *GetGrid() { return m_grid; }
  virtual SVTable *GetSVTable() { return m_svtable; } ///< 123340 sheet data table for SV viewer
  virtual svTransport *GetData() { return m_svt; } ///< 123340 data table for SV viewer
  UnisonBarTender *GetBarTender() { return m_uniBarMan; }

  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
  virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes

  bool OnCreate(ewDocument *doc, signed int flags);
  void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);
  bool OnClose(bool deleteWindow = true);
  void OnFind(wxFindDialogEvent& event); 
  void OnDraw(wxDC*) { }

  // view site manager 
  void OnSiteToggle( wxEvent &event );
  void SetSiteControlId ( int site, int id ); // set control id for a site
  int GetSiteControlId ( int site );  // get control id at a site
  int GetSiteForId ( int id );  // what site is this id at
  void SetSoloId( int id );  // register the solo controls id
  int GetSoloId();  // solo state control id
  void ClearSolo(); // clear the solo state
  void SetMenuAllSites ( int state, int exception = false ); //125418 for site popup support 4-24-09
  void SetMenuSolo(); //125418 for site popup support 4-24-09

  void LoadSV ( svTransport * ); // copies in svTransport?

};

// =============================================================================
// funSite - a functional site control, with added popup menu support 125418 4-24-09
// =============================================================================

class funSite : public svSite 
{
 private :
  DECLARE_CLASS(funSite)
  DECLARE_EVENT_TABLE()
  signed int m_cflag; // to tell who did the popup command
 public :
  funSite(); // Default constructor.
  funSite( wxWindow* parent, // Constructor, creating and showing a toggle.
	  wxWindowID id,
	  const wxString& label,
	  const wxPoint& pos = wxDefaultPosition,
	  const wxSize& size = wxDefaultSize,
	  signed int style = 0,
	  const wxValidator& val = wxDefaultValidator );
  virtual ~funSite(); //Destructor, destroying the toggle.

  void OnContext( wxContextMenuEvent &event );  
  void OnCommand(wxCommandEvent &event);
  void SetFlag(signed int);
  signed int GetFlag();
  void ClearFlag();
};


class SVSheet : public UnisonSheet // 127121 popup menu actions
{
 protected:
  /// determine which menu to show and show it
  virtual void ShowContextMenu( wxWindow*, const wxPoint&, const wxSheetCoords& );
  
 public:
  SVSheet(wxWindow *parent, wxWindowID id,const wxPoint& pos = wxDefaultPosition,
	  const wxSize& size = wxDefaultSize,signed int style = wxWANTS_CHARS,
	  const wxString& name = wxT("SVSheet"));
  virtual ~SVSheet();
  void OnCellRightDown( wxSheetEvent& ev ); // popup
  void MenuCommand (wxCommandEvent & ); // commands
  void OnFocusWindow( wxFocusEvent &  );//AA.
  void OnFind(wxFindDialogEvent& event);//AA.
};

class SVAdapter : public SheetAdapterWx
{
 public:
  SVAdapter(){}
  virtual ~SVAdapter(){}
  virtual int SSRowToCache(int ss_row);
  virtual int SSColToCache(int ss_col);
  virtual int CacheRowToObj(int cache_row);
  virtual int CacheColToObj(int cache_col);
};

class SVTable : public LTXSheetCacheTable 
{
private:
  SVView *m_view;  // svTransport data is here
  UTL::SITE m_site;     // site to view  

public:
  SVTable( SVView * );
  virtual ~SVTable();
  SVView *GetSVView() const { return m_view; } // note: this class already has a 
                                               // GetView() that returns a wxSheet
  int GetNumberRows();
  int GetNumberCols();
  void SetValue( const wxSheetCoords&, const wxString& ); 
  wxString GetValue( const wxSheetCoords& coords );
  bool IsEmptyCell( const wxSheetCoords& ) { return FALSE; }
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  virtual void makeCell( int grid_row, int grid_col );
  virtual void RefreshTable();
  virtual SVAdapter *GetAdapter() { return (SVAdapter*)GetSheetAdapter(); }
  virtual void SetAdapter(SVAdapter *adapter) { SetSheetAdapter(adapter); }

  virtual void Rebuild(bool redrawTable = true);
  virtual void ApplyColumnWidths();
  virtual void UpdateSettings(){}
  virtual void FlushCache();

};

 

