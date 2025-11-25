////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// %$##&% remember that wxArrayString can not have HOLES
// so dont insert past the end of the array!
// 6-19-2007 VG
 
#ifndef DEBUGGERSUPPORT_H
#define DEBUGGERSUPPORT_H

// we'll use wxwidgets stuff for containers and parsers
#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef _WX_DIR_H_
#include <wx/dir.h>
#endif
#ifndef _WX_WXSTRINGH__
#include <wx/string.h>
#endif
#include <wx/tokenzr.h>
#include <wx/arrstr.h>

#ifndef _POINTER_BASE_
#include <pointer_base.hxx>
#endif

#include <vector>  //1-4-10 refactor breakpoints
#include <map>     //1-5


//this file is needed to make the wxArray work
#include "wx/dynarray.h"

/** determine if a file is a source code file or
    some sort of binary file that we shouldnt throw into
    a wxStyledTextControl editor.
    @param filename the name of file requested. 
    @return  true it is a source file, false it is a (assumed) binary file.
    @bug needs more details to determine true binary file once checked 
    extensions are exausted.
*/
int evm_is_source_file ( const wxString &filename );


// debug database classes
class debugFrameData;
class debugThreadStackData;
class debugStacks;
class debugBreakpointData;
#ifdef UNUSED_IDE_LIB_CODE
class debugBreakpoints;
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
class debugWatchpointData;
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
class debugWatchpoints;
#endif // UNUSED_IDE_LIB_CODE
class debugVariableData;
#ifdef UNUSED_IDE_LIB_CODE
class debugVariables;
#endif // UNUSED_IDE_LIB_CODE


#ifdef UNUSED_IDE_LIB_CODE
WX_DECLARE_OBJARRAY( debugWatchpointData, WatchpointArray ); 
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
WX_DECLARE_OBJARRAY( debugVariableData, VariableArray ); 
#endif // UNUSED_IDE_LIB_CODE


#define IDE_STACK_ROW_NOTHING -1
#define IDE_STACK_LEVEL    0  // column defines
#define IDE_STACK_CURRENT  1
#define IDE_STACK_ADDRESS  2
#define IDE_STACK_FUNCTION 3
#define IDE_STACK_FILE     4
#define IDE_STACK_LINE     5
#define IDE_STACK_FUNCADDR 6
#define IDE_STACK_RESULTS  7
#define IDE_STACK_LAST     8

/** debugFrameData encapulates the generic information 
    for a single stack frame, which describes the frame
    contents. This will be an wxStringArray with fixed
    column indexes.
    i.e. this is the level, addr, func, line data
*/ 
class debugFrameData : public pointer_base
{
 protected :
  char *alloc_node ( const char *str );
  void dealloc_node ( int at_index );
  int m_source_file; // stack frame pointing at a source or binary file?

 public:
  debugFrameData();
  ~debugFrameData();
  int SetStr ( int data, const char *);
#ifdef UNUSED_IDE_LIB_CODE
  int AddStr ( int data, const char *);
#endif // UNUSED_IDE_LIB_CODE
  const char* GetStr (int);
#ifdef UNUSED_IDE_LIB_CODE
  int NumCols() const;
#endif // UNUSED_IDE_LIB_CODE
  int IsSourceFile(); 
#ifdef UNUSED_IDE_LIB_CODE
  void Zap();
#endif // UNUSED_IDE_LIB_CODE
};

/** debugThreadStackData encapulates the generic information 
    for a single threads stack, which will be an array
    of debugFrameDatas, and the current frame index.
    
    ie this is the array of frame datas (hence the name) aka
    a stack frame.
*/ 
class debugThreadStackData : public pointer_base  
{
 protected :
  int m_current_frame;
  debugFrameData *alloc_node ();
  void dealloc_node ( int at_index );
  debugFrameData* get_rowdata( int );
#ifdef UNUSED_IDE_LIB_CODE
  void remove_row( int ); 
#endif // UNUSED_IDE_LIB_CODE
 public :
  debugThreadStackData();
  virtual ~debugThreadStackData();
#ifdef UNUSED_IDE_LIB_CODE
  void Zap(); 
#endif // UNUSED_IDE_LIB_CODE
  int AddStr ( int frame, int col, const char *str );
  const char* GetStr (int frame, int col);
  void SetCurrentFrame(int);
  int GetCurrentFrame();
  int IsSourceFile ( int );
  int NumRows();
};


/** debugStacks encapulates the generic information 
    for all thread stacks, which will be an array
    of debugThreadStackDatas, and the current thread 
    index.
    for a non-threaded program, there will only be one
    stack.
    this is the model of the array of stacks in a process.
*/ 
class debugStacks : public pointer_base  
{
 protected:
  int m_current_thread;
  debugThreadStackData *alloc_node ();
  void dealloc_node ( int at_index );
  debugThreadStackData *GetStack (int stack );
  
 public:
#ifdef UNUSED_IDE_LIB_CODE
  debugStacks();
#endif // UNUSED_IDE_LIB_CODE
  debugStacks( int );
  ~debugStacks();
  void Zap(); 
  int GetCurrentThread();
#ifdef UNUSED_IDE_LIB_CODE
  void SetCurrentThread(int);
#endif // UNUSED_IDE_LIB_CODE
  void SetCurrentFrame(int,int);
  int GetCurrentFrame(int);
#ifdef UNUSED_IDE_LIB_CODE
  int NumStacks();
#endif // UNUSED_IDE_LIB_CODE
  int NumRows( int stack );
#ifdef UNUSED_IDE_LIB_CODE
  void debugDump ();
#endif // UNUSED_IDE_LIB_CODE
  int AddString ( int stack, int frame, int col, const wxString &);
  const wxString GetString (int stack, int frame, int col);
#ifdef UNUSED_IDE_LIB_CODE
  int AddStr ( int stack, int frame, int col, const char *);
#endif // UNUSED_IDE_LIB_CODE
  const char * GetStr (int stack, int frame, int col);
  int IsSourceFile (int stack, int frame ); 

  bool ThrowCheck ( wxString &report ); //2-10
};



#ifdef UNUSED_IDE_LIB_CODE
/** debugWatchpointData encapulates the generic information 
    for a single watchpoint, which describes the watchpoint 
    contents. This will be an wxStringArray with fixed
    column indexes.
*/ 
class debugWatchpointData
{
 protected :
  wxArrayString m_watchpoint_array;
 public:
   debugWatchpointData();
  ~debugWatchpointData();
  int AddString ( int , const wxString & );
  const wxString GetString (int);
  int NumCols() const;
};
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
/** debugWatchpointData encapulates the generic information 
    for watchpoints, which will be an array
    of debugWatchpointData.
*/ 
class debugWatchpoints
{
 protected :
  WatchpointArray m_watchpoint_data;
 public:
   debugWatchpoints();
  ~debugWatchpoints();
  int AddString ( int, int, const wxString & );
  const wxString GetString (int, int);
  int NumRows() const;
};
#endif // UNUSED_IDE_LIB_CODE


#ifdef UNUSED_IDE_LIB_CODE
/** debugVariableData  encapulates the generic information 
    for a single variable in the program. This data may
    be a single value or a collection of elements if
    the variable is a structure or class.
*/ 
class debugVariableData
{
 protected :
  wxArrayString m_var_array;
 public:
  debugVariableData();
  ~debugVariableData();
  int AddString ( int , const wxString & );
  const wxString GetString (int);
#ifdef UNUSED_IDE_LIB_CODE
  int NumCols() const;
#endif // UNUSED_IDE_LIB_CODE
};
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
/** debugVariables encapulates the generic information 
    for variables in the program. 
*/ 
class debugVariables
{
 protected :
#ifdef UNUSED_IDE_LIB_CODE
  VariableArray m_variables;
#endif // UNUSED_IDE_LIB_CODE
 public:
  debugVariables();
  ~debugVariables();
  int AddString ( int, int, const wxString & );
  const wxString GetString (int, int);
  int NumRows() const;
};
#endif // UNUSED_IDE_LIB_CODE


/** class to capture the details of what is being debugged.
 */
class IdeDebugClient
{
 protected :
  wxString m_clientname;
  // wxString m_clientpath;
  wxString m_clientcommand;
  wxString m_clientargs;
  int m_instancepid;
 public:
  IdeDebugClient() : m_clientname(), m_clientcommand( " " ), m_clientargs( " " ), m_instancepid(0) { }
  virtual ~IdeDebugClient() { }
  IdeDebugClient & operator = ( const IdeDebugClient & );  ///< equals (copy) operator 
  void SetName ( const wxString &str ) { m_clientname = str; }
  void SetCommand ( const wxString &str ) { m_clientcommand = str; }
  void SetArgs ( const wxString &str ) { m_clientargs = str; }
  void SetPid ( int num ) { m_instancepid = num; }
  wxString GetName() const  { return m_clientname; }
  wxString GetCommand() const  { return m_clientcommand; }
  wxString GetArgs() const { return m_clientargs; }
  int GetPid() const { return m_instancepid; }
  wxString Report() const;
};




// defines for gui columns
#define IDE_BREAK_ROW_NOTHING  -1
#define IDE_BREAK_ID            0
#define IDE_BREAK_STATE         1
#define IDE_BREAK_OBJECT        2
#define IDE_BREAK_FUNCTION      3
#define IDE_BREAK_LINE          4
#define IDE_BREAK_CONDITION     5 
#define IDE_BREAK_LAST          6

// defines for row types
#define IDE_BREAK_NONE_TYPE     0
#define IDE_BREAK_FILE_TYPE     1
#define IDE_BREAK_OBJECT_TYPE   2

// magic numbers for handles
#define IDE_BREAK_NO_HANDLE    -1
#define IDE_BREAK_BAD_HANDLE    0
#define IDE_BREAK_SRC_HANDLE    1
#define IDE_BREAK_OBJECT_HANDLE 16000
// valid handles are 1-n for source code breakpoints
//                   16000-n for object breakpoints? (majorid?)

#ifdef UNUSED_IDE_LIB_CODE
/** debugBreakpointData encapulates the generic information 
    for a single breakpoint, which describes the breakpoint 
    contents. This will be an wxStringArray with fixed
    column indexes.
*/
class debugBreakpointData : public pointer_base
{
 protected :
  int m_sync;    // for session db to debugger db syncing
  int m_type;    // is it an file breakpoint or object breakpoint
  int m_cacheenable; // add infrastructure 125451
  char *alloc_node ( const char *str );
  void dealloc_node ( int at_index );
  
 public:
  debugBreakpointData();
  ~debugBreakpointData();
  int NumCols() const;
  int SetStr ( int data, const char *); // sets a string in the row
  int AddStr ( int data, const char *); // inserts a string in the row 
  const char* GetStr (int);  // gets a string out of the row
  void SetType(int);  // sets the type of row, src or obj
  int GetType() const; // gets the type of row, src or obj
  void Zap();
  int GetSync() const; // returns 0=insync, >0=sync required
  void SetSync(int);
  void SetCached( int ); // for emergency exit, save the enable state to restore later
  int GetCached() const; // get cached enable state
  void PushEnable(); // push the current enable state into the cached state
  void PullEnable(); // pulls the cached state into the enable state
 
};
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
/** debugBreakpoints encapulates the generic information 
    for breakpoints , which will be an array
    of debugBreakpointDatas.
    
    since we have a unified breakpoint reporting container,
    the field "object" will refer to either a named enVision object
    or a file. 
    The state field means different things for objects and files,
    since object states will always be valid, while file states
    are tyipcally only active while the debugger is running.
    The function column only optionally applies to files.
    The lines, times colunms only apply to files.
*/ 
class debugBreakpoints : public pointer_base  
{
 protected :
  debugBreakpointData *alloc_node ();
  void dealloc_node ( int at_index );
  int signature_exists ( int row, const wxString &file, const wxString &func, int line, const wxString &cond ); // 125069
  int m_del_handle;

 public:
  debugBreakpoints();
  debugBreakpoints( int );
  ~debugBreakpoints();

  void Zap(); // clears the database
  int NumRows() const; // number of rows

  void DeleteRow ( int ); // deletes a row without asking questions 125451
  // general row based accessors
  int AddString ( int, int, const wxString & ); // add string to db, will create row, if non-exsistant
  const wxString GetString (int, int);  // get a string from the db 
  void Rehandle ( int row, int handle );  // give row new, or debugger resolved handle
  void RehandleFile ( int handle, const wxString &file, int line ); // debugger resolved handle
  void ZapFileHandles();  // called when debugger is terminated
  void Retype ( int row, int typ );  // change type of row 
  void DeleteBreakpointRow ( int row ); // delete row
  void DeleteBreakpointHandle ( int handle ); // delete handle 
  int GetDeleteHandle(); // to be used by debugdoc
  void ClearDeleteHandle(); // to be used by debugdoc

  // get information based on row index 
  int GetRowSync( int ); // for session to debugger database syncing
  void RowSyncDone( int ); // for session to debugger database syncing
  int GetRowHandle( int ); // get "handle" for row 
  wxString GetRowObject( int ); // get file for row 
  wxString GetRowFunction( int ); // get func for row 126006
  wxString GetRowCondition( int ); // get condition for row 126006
  int GetRowLine( int ); // get line number for row 
  int GetRowState( int ); // get enable state for row 
  int IsRowObject( int, const wxString & ); // does this row contain this file?
  int GetRowType( int);
  int GetFileRow( const wxString &, int ); // get row for file:line
  int GetPathRow( const wxString &, int ); // get row for path:line
  int GetRow ( const wxString &file, int line, const wxString &func, const wxString &condition ); //126006


  // handles are values assigned by the debugger to identify a breakpoint  
  void SetHandleEnable ( int handle );  // for file api. enable
  void SetHandleDisable ( int handle ); // for file api. enable
  void SetHandleState ( int handle, int ); // for file,obj api.
  int GetHandleState ( int handle );  // return state int
  wxString GetHandleObject ( int handle );
  wxString GetHandleFunction ( int handle ); // 126006
  wxString GetHandleCondition ( int handle ); // 126006
  int GetHandleLine ( int handle );
  int GetHandle( const wxString &, int ); // get "handle" for file:line
  int GetHandleRow ( int handle ); // converse op

  // file break line accessors
  int NumInFile ( const wxString & ); // number of breakpoints for file
  int GetLineForFile ( int num, const wxString & ); // get line number for nth brk in filename
   
  // general API
  int AddFileBreakpoint ( int handle, const wxString &file, const wxString &func, int line, const wxString &cond );
  int AddObjectBreakpoint ( int handle, const wxString &object, int state );

  // external unpacking
  int VisitRow ( int row, const wxString &matchpath, int* line, int *state ); 

  void EnableAll ( int state ); //enable, disable all breakpoint rows  125069
  void RemoveAllBreakpoints(); //remove all breakpoints 125069
  void DebugDump();  

  void RemoveBreakpointsForFile ( const wxString &file );
  // for just ^&^% run to end function 125451
  void PreRunToEnd(); // cache current breakpoint enables and disable them all 125451
  void PostRunToEnd(); // get the cached enable states back 125451

};
#endif // UNUSED_IDE_LIB_CODE


///1-4-2010 The breakpoints need to get refactored to hide the "magic"  
///         breakpoints needed to fix the "step off end" issue. 
/// tvcli daction  breakpoint order  "n" "[IDETestLib.cpp#21]" "Enabled" "condition?"
// desc "[IDETestLib.cpp#21]" i.e. [file#linenum],[file#function],[file#obj::function]  
// or [function] possibly [file#function#line],[file#obj::function#line]
class debuggerRowData
{
 private :
  // raw data from daction command
  wxString m_raw_handle;
  wxString m_raw_file;
  wxString m_raw_enable;
  wxString m_raw_condition;
  int m_tvcli_handle;  // integer value for tvcli breakpoint handle
  int m_linenumber;    // integer line number, or -1 if not defined.
  bool m_enable;       // boolean enable state ( originally from m_raw_enable )
  wxString m_path;  // pathname to the file -- provided from ctags with the filename
  wxString m_file;  // just the filename
  wxString m_func;  // function name
  wxString m_line;  // line number, string form.

  void decompose(); // converts raw strings into pod values

 public :
#ifdef UNUSED_IDE_LIB_CODE
  debuggerRowData();
#endif // UNUSED_IDE_LIB_CODE
  debuggerRowData (const wxString &hndl, const wxString &fle, const wxString &ena, const wxString &cond);
  debuggerRowData (const debuggerRowData & ); // clone
  debuggerRowData& operator= (const debuggerRowData & ); //equals
  ~debuggerRowData();
#ifdef UNUSED_IDE_LIB_CODE
  const wxString &getRawHandle() const;
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  const wxString &getRawFile() const;
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  const wxString &getRawEnable() const;
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  const wxString &getRawCondition() const;
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  void setRawHandle(const wxString &);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  void setRawFile(const wxString &);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  void setRawEnable(const wxString &);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  void setRawCondition(const wxString &);
#endif // UNUSED_IDE_LIB_CODE
  int getHandle() const;
  int getLineNumber() const;
  bool getEnable() const;
  void setPath(const wxString &);
#ifdef UNUSED_IDE_LIB_CODE
  const wxString &getPath() const;
#endif // UNUSED_IDE_LIB_CODE
  const wxString &getFile() const;
  const wxString &getFunc() const;
  const wxString &getLine() const;
  const wxString &getCond() const;
  void setEnable ( bool );
#ifdef UNUSED_IDE_LIB_CODE
  void DebugDump();
#endif // UNUSED_IDE_LIB_CODE
};

/** debuggerBreakpoints encapulates the testtool side information 
    for breakpoints  
    Refactored 1-4-2010
*/ 

#define EVDB_ALL     -1
#define EVDB_SHADOW  0
#define EVDB_VISIBLE 1
#define EVDB_MAGIC   2
#define EVDB_RESET   3  //1-19 get the map length

struct dbgRestoreRow {
    wxString file;
    wxString function;
    wxString condition;
    int      line;
};

class dbgRestoreData
{
public:
    dbgRestoreData() : lineChanged(false), maxHandle(-1) {}

    bool                       lineChanged; // true means lines are added or deleted
    std::vector<dbgRestoreRow> enabled;
    std::vector<dbgRestoreRow> disabled;
    int                        maxHandle;
};

class debuggerBreakpoints  
{
 protected :
  std::vector <debuggerRowData> shadow_dactions; //is a 1:1 shadow of the last known tvcli daction 
  std::vector <int>view_array;  // is a vector of indexes in shadow that are not magical
  std::vector <int>stepoff_array; // is a vector of indexes in shadow of magical breakpoints
  wxArrayString magic_functions; // array of magic function names
  std::map <int,bool>reset_cache; // map of breakpoint handle-enable states
  bool m_cached_data;  //1-19 set this when the state is cached, its cleared on read
  wxString m_magic_handles; //3-5 tvcli handles for magic (stepoff) functions
  wxString m_break_handles; //4-7 tvcli handles for regular breakpoints (minus magic ones)

  // to restore breakpoints when lines are added or deleted
  int            m_maxHandle; // max handle ever created
  dbgRestoreData m_restoreData;

  int signature_exists ( const wxString &file, const wxString &func,  
			 const wxString &line, const wxString &cond ) const; // 125069
  
 public :
  
  debuggerBreakpoints();
  ~debuggerBreakpoints();
  
  void Zap(int); // clears the database(s) 0=shadow,1=vis,2=magic
  int NumRows( int ) const; // number rows : 0=shadow,1=vis,2=magic
 
  void AddMagicFunction ( const wxString & );
  int NumMagicFunctions() const;
  const wxString &GetMagicHandles(); //3-5 128376
  bool IsMagicHandle ( int handle ); //3-5
 
  int getHandle(int database, int row_number ) const;
  int getHandle(const wxString &file, const wxString &func, const wxString &line , const wxString &cond = wxString() ) const;
  int getRow (int database, int handle ) const;

  // get information based on row index 
  int getLineNumber( int handle ) const;
  bool getEnable( int handle ) const;
#ifdef UNUSED_IDE_LIB_CODE
  const wxString &getPath( int handle ) const;
#endif // UNUSED_IDE_LIB_CODE
  const wxString &getFile( int handle ) const;
  const wxString &getFunc( int handle ) const;
  const wxString &getLine( int handle ) const;
  const wxString &getCond( int handle ) const;
  
  void AddBreakpoint ( const wxString &handle, const wxString &path, const wxString &filefuncline,  
		       const wxString &enable, const wxString &cond ); // 125069
  
  void preResetAction(); // collect the enable states from the visible breakpoints
#ifdef UNUSED_IDE_LIB_CODE
  bool getResetState( int handle ) const; // what was the enable before the reset happened?
#endif // UNUSED_IDE_LIB_CODE
  int resetActionCommand ( wxString &cmd ); //1-19 generate a command to restore brk enable settings
#ifdef UNUSED_IDE_LIB_CODE
  bool getResetStateFlag() const;  //1-19 get reset cache flag value
#endif // UNUSED_IDE_LIB_CODE

  // external unpacking
  void DebugDump() const;

  //1-6  to support the gui
  void getVisibleString ( int row, int col, wxString &str ); 
  bool getVisibleAttributes ( int row, const wxString &matchpath, int* line, bool *state ); 

  const debuggerRowData *getVisibleRowData(int row) const;
  int                    getMaxHandle() const { return m_maxHandle; }
  dbgRestoreData        &getRestoreData()     { return m_restoreData; }
  void                   clearRestoreData();

#ifdef UNUSED_IDE_LIB_CODE
  void AddMagicHandle ( int handle ); //4-7 manually insert for initial conditions
#endif // UNUSED_IDE_LIB_CODE
  const wxString &GetBreakHandles(); //4-7 get visible breakpoint handles

};
#endif
