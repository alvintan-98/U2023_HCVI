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

#ifndef DEBUGGERSUPPORT_H
#include "DebuggerSupport.h"
#endif

using namespace std;


/** determine if a file is a source code file or
    some sort of binary file that we shouldnt throw into
    a wxStyledTextControl editor.
    @param filename the name of file requested. 
    @return  true it is a source file, false it is a (assumed) binary file.
    @bug needs more details to determine true binary file once checked 
    extensions are exausted.
*/
int evm_is_source_file ( const wxString &filename )
{
  if ( filename.Find( ".c" ) != wxNOT_FOUND ) return true;
  else if ( filename.Find( ".cpp" ) != wxNOT_FOUND ) return true;
  else if ( filename.Find( ".cxx" ) != wxNOT_FOUND ) return true;
  else if ( filename.Find( ".h" ) != wxNOT_FOUND ) return true;
  else if ( filename.Find( ".hxx" ) != wxNOT_FOUND ) return true;
  else if ( filename.Find( ".txt" ) != wxNOT_FOUND ) return true;
  else if ( filename.Find( ".htm" ) != wxNOT_FOUND ) return true;
  else if ( filename.Find( ".lua" ) != wxNOT_FOUND ) return true;
  else if ( filename.Find( ".C" ) != wxNOT_FOUND ) return true;
  else if ( filename.Find( ".hpp" ) != wxNOT_FOUND ) return true;
  else 
    {
      // open up the file and check the first n bytes...
      // later...
    }
  return false;
}







#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!

#ifdef UNUSED_IDE_LIB_CODE
WX_DEFINE_OBJARRAY(WatchpointArray);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
WX_DEFINE_OBJARRAY(VariableArray);
#endif // UNUSED_IDE_LIB_CODE

// Used to return a const wxString & from getPath, getFile, getFunc, getLine, getCond, etc.
const wxString wxBlankString(wxEmptyString);

////////////////////////////////////////////////////////////////////////////
//
// debugFrameData encapulates the generic information for a single stack 
// frame, which describes the frame contents. This will be an wxStringArray
//  with fixed column indexes.
//
////////////////////////////////////////////////////////////////////////////
// wxArrayString m_frame_data;
 
debugFrameData::debugFrameData()  
  : pointer_base(),
    m_source_file(false)
{
}

debugFrameData::~debugFrameData()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

#ifdef UNUSED_IDE_LIB_CODE
void debugFrameData::Zap()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  house_keep();
  calculate_internals();
}
#endif // UNUSED_IDE_LIB_CODE

char *debugFrameData::alloc_node ( const char* string )
{
  if ( string )
    {
      char *temp = new char[ strlen(string) + 2 ];
      strcpy ( temp, string );
      return ( temp );
    }
  else return NULL;
}

void debugFrameData::dealloc_node(int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      char* temp = (char*)get_index ( at_index );
      delete [] temp;
      temp = NULL;
      clear_index ( at_index );
    }  
}

#ifdef UNUSED_IDE_LIB_CODE
int debugFrameData::NumCols() const 
{
  int num = get_last();
  return (num >=0 ? num+1 : 0);
}
#endif // UNUSED_IDE_LIB_CODE

int debugFrameData::SetStr ( int position, const char *string)
{
  if ( get_index(position) != NULL )
    dealloc_node ( position );
  set_index ( position, (void*)alloc_node(string) );
  if (position == IDE_STACK_FILE ) 
    {
      m_source_file = evm_is_source_file(string); // if the file has the right extension,
      // tag it as a source file...
    }
  calculate_internals();
  return 0;
}

#ifdef UNUSED_IDE_LIB_CODE
int debugFrameData::AddStr ( int position, const char *string)
{
  if ( get_index(position) != NULL ) 
    dealloc_node ( position );
  insert_index ( position, (void*)alloc_node(string) );
  if (position == IDE_STACK_FILE ) 
    {
       m_source_file = evm_is_source_file(string); // if the file has the right extension,
      // tag it as a source file...
    }
  calculate_internals();
  return 0;
}
#endif // UNUSED_IDE_LIB_CODE

const char* debugFrameData::GetStr (int nn)
{
  return ( (const char*)get_index(nn) ); 
}

int debugFrameData::IsSourceFile()
{
  return m_source_file;
}

////////////////////////////////////////////////////////////////////////////
//
// debugThreadStackData encapulates the generic information for a single 
// threads stack, which will be an array of debugFrameDatas, and the 
// current frame index.
//
////////////////////////////////////////////////////////////////////////////
debugThreadStackData::debugThreadStackData()
  : pointer_base(),
    m_current_frame(-1)
{
}

debugThreadStackData::~debugThreadStackData()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

debugFrameData *debugThreadStackData::alloc_node ()
{
  return new debugFrameData;
}

void debugThreadStackData::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      debugFrameData* temp = (debugFrameData*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }  
}

int debugThreadStackData::GetCurrentFrame() 
{
  return m_current_frame;
}

void debugThreadStackData::SetCurrentFrame(int value) 
{
  m_current_frame = value;
}

int debugThreadStackData::NumRows()  
{
  int num = get_last();
  return (num >=0 ? num+1 : 0);
}

int debugThreadStackData::AddStr ( int frame, int col, const char *str )
{
  debugFrameData *rowx = get_rowdata( frame );
  if (rowx == NULL)
    {
      insert_index ( frame, (void*)alloc_node() );
      //set_index ( frame, (void*)alloc_node() );
      calculate_internals();
    }
  
  rowx = get_rowdata( frame );
  if (rowx)
    return rowx->SetStr(col, str);

//   fprintf (stderr, "debugThreadStackData::AddString(%d,%d,%s) failed, no debugFrameData\n",
// 	   frame, col, str.c_str() );
  
  return 1;
}

const char *debugThreadStackData::GetStr (int frame, int col )
{
  debugFrameData *rowx = get_rowdata( frame );
  if (rowx)
    return rowx->GetStr (col);
  return NULL;
}

int debugThreadStackData::IsSourceFile ( int frame )
{
  debugFrameData *rowx = get_rowdata( frame );
  if (rowx)
    return rowx->IsSourceFile();
  return false;
}

#ifdef UNUSED_IDE_LIB_CODE
void debugThreadStackData::Zap()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  house_keep();
  calculate_internals();
  m_current_frame=-1;
}
#endif // UNUSED_IDE_LIB_CODE

debugFrameData* debugThreadStackData::get_rowdata( int at_index )
{
  return (debugFrameData*) get_index ( at_index );
}

#ifdef UNUSED_IDE_LIB_CODE
void debugThreadStackData::remove_row( int at_index ) 
{
  remove_index (at_index);
  calculate_internals();
}
#endif // UNUSED_IDE_LIB_CODE

////////////////////////////////////////////////////////////////////////////
//
// debugStacks encapulates the generic information for all thread stacks, 
// which will be an array of debugThreadStackDatas, and the current thread 
// index. For a non-threaded program, there will only be one stack.
//
////////////////////////////////////////////////////////////////////////////
#ifdef UNUSED_IDE_LIB_CODE///
//   int m_current_thread;
//   StackArray m_stacks;
debugStacks::debugStacks()
  :  pointer_base(),  
     m_current_thread(0) 
{
}
#endif // UNUSED_IDE_LIB_CODE

debugStacks::debugStacks( int growie )
  :  pointer_base(growie),  
     m_current_thread(0) 
{
}

debugStacks::~debugStacks()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

debugThreadStackData  *debugStacks::alloc_node ()
{
  return new debugThreadStackData();
}

void debugStacks::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      debugThreadStackData* temp = ( debugThreadStackData*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }  
}

void debugStacks::Zap()
{
  // whack the thing
  for (int ii=0; ii < void_ptr_length; ii++ )
      dealloc_node(ii);

  delete[] void_ptr;
  void_ptr = NULL;
  void_ptr_length = 0;
  // make sum
  set_index (0, (void*)alloc_node () );
  // and do rithmitik
  calculate_internals();
  m_current_thread = 0;
}

int debugStacks::GetCurrentThread()
{
  return m_current_thread;
}

#ifdef UNUSED_IDE_LIB_CODE
void debugStacks::SetCurrentThread( int value)
{
  m_current_thread = value;
}
#endif // UNUSED_IDE_LIB_CODE

void debugStacks::SetCurrentFrame(int stack,int frame) 
{
  debugThreadStackData *stx = GetStack (stack);
  if (stx)
    stx->SetCurrentFrame(frame);
}

int debugStacks::GetCurrentFrame(int stack)
{
  debugThreadStackData *stx = GetStack (stack);
  if (stx)
    return stx->GetCurrentFrame();
  return -1;
}

debugThreadStackData *debugStacks::GetStack (int stack)
{
  return ( debugThreadStackData*) get_index ( stack );
}

int debugStacks::AddString ( int stack, int frame, int col, const wxString &str )
{
  debugThreadStackData *stx = GetStack (stack);
  if ( stx == NULL)
    {
      // set_index ( stack, (void*)alloc_node() );
      insert_index ( stack, (void*)alloc_node() );
      calculate_internals();
    }
  stx = GetStack (stack);
  if (stx)
    return stx->AddStr( frame, col, str.c_str());
  
  //   fprintf (stderr, "debugStacks::AddString(%d,%d,%d,%s) failed, no debugThreadStackData\n",  
  // 	   stack, frame, col, str.c_str() );
  
  return 1;
}

const wxString debugStacks::GetString (int stack, int frame, int col )
{
  debugThreadStackData *st = GetStack (stack);
  if (st)
    {
      return ( st->GetStr (frame, col) == NULL ? wxEmptyString : st->GetStr ( frame, col ) );
    }
  // fprintf (stderr, "debugStacks::GetString(%d,%d,%d) failed, no debugThreadStackData\n", 
  //   stack, frame, col );
  
  return wxEmptyString;
}

#ifdef UNUSED_IDE_LIB_CODE
int debugStacks::AddStr ( int stack, int frame, int col, const char *str) 
{
  debugThreadStackData *stx = GetStack (stack);
  if ( stx == NULL)
    {
      // set_index ( stack, (void*)alloc_node() );
      insert_index ( stack, (void*)alloc_node() );
      calculate_internals();
    }
  stx = GetStack (stack);
  if (stx)
    return stx->AddStr( frame, col, str );
  
  return 1;
}
#endif // UNUSED_IDE_LIB_CODE

const char *debugStacks::GetStr (int stack, int frame, int col)
{
  debugThreadStackData *st = GetStack (stack);
  if (st)
    return st->GetStr ( frame, col );
  
  return NULL;
}

int debugStacks::IsSourceFile (int stack, int frame )
{
  debugThreadStackData *st = GetStack (stack);
  if (st)
    return st->IsSourceFile (frame);
  return false;
}

#ifdef UNUSED_IDE_LIB_CODE
int debugStacks::NumStacks() 
{
  int num = get_last();
  return (num >=0 ? num+1 : 0);
}
#endif // UNUSED_IDE_LIB_CODE

int debugStacks::NumRows(int frame)  
{
  debugThreadStackData *st = GetStack (frame);
  if (st)
    return st->NumRows();
  return 0;
}

#ifdef UNUSED_IDE_LIB_CODE
void debugStacks::debugDump () 
{
  int ns=0, nf=0, nc=0;
  for ( ns = 0; ns < NumStacks(); ns ++ )
    {
      fprintf (stderr, "debugStacks::debugDump () stack %d\n", ns );
      for ( nf=0;  nf < NumRows(ns); nf++ )
	{
	  fprintf (stderr, "\t row[%2d] ", nf );
	  for ( nc=0;  nc < 5; nc++ )
	    {
	      fprintf (stderr, "`%s` ", GetStr (ns, nf, nc) == NULL ? "" :
		       GetStr (ns, nf, nc)  ); 
	    }
	  fprintf (stderr, "\n" );
	}
      fprintf (stderr, "\n" );
    }
  fprintf (stderr, "\n" );
}
#endif // UNUSED_IDE_LIB_CODE


//returns true if the __cxa_throw is detected in the stack
bool debugStacks::ThrowCheck ( wxString &report )  //2-10
{
  const char *stk = GetStr (0, 0, IDE_STACK_FUNCTION ); // get the top func name 
  if (stk)
    {
      if ( strcmp( stk, "__cxa_throw") == 0 ) // did we find it?
	{
	  int nf=0;
	  for ( nf=0;  nf < NumRows(0); nf++ )
	    {
	      report.Append( GetStr (0, nf, IDE_STACK_LEVEL ) ); // frame number
	      report.Append( " " ); 
	      report.Append( GetStr (0, nf, IDE_STACK_FUNCTION ) ); // func name
	      report.Append( " " ); 
	      report.Append( GetStr (0, nf, IDE_STACK_FILE ) ); // file
	      report.Append( ":" ); 
	      report.Append( GetStr (0, nf, IDE_STACK_LINE ) ); // line
	      report.Append("\n" ); 
	    }
	  report.Append("\n" );
	  return true;
 	}
    }
  return false;
}



#ifdef UNUSED_IDE_LIB_CODE
////////////////////////////////////////////////////////////////////////////
//
// debugWatchpointData encapulates the generic information for a single
// watchpoint, which describes the watchpoint contents. This will be an 
// wxStringArray with fixed column indexes.
//
////////////////////////////////////////////////////////////////////////////
//  wxArrayString m_watchpoint_data;
debugWatchpointData::debugWatchpointData() 
  : m_watchpoint_array ()
{
}

debugWatchpointData::~debugWatchpointData()
{
  m_watchpoint_array.Clear();
}

int debugWatchpointData::AddString ( int num, const wxString &str )
{
  if ( num < 0 ) return 1;
  m_watchpoint_array.Insert(str,num);
  return 0;
}

const wxString debugWatchpointData::GetString (int num) 
{
  return m_watchpoint_array[num];
}

int debugWatchpointData::NumCols() const
{
  return (int)m_watchpoint_array.GetCount();
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
////////////////////////////////////////////////////////////////////////////
//
// debugWatchpointData encapulates the generic information for 
// watchpoints, which will be an array of debugWatchpointData.
//
////////////////////////////////////////////////////////////////////////////
  //  WatchpointArray m_watchpoint_data;

debugWatchpoints::debugWatchpoints() 
  : m_watchpoint_data()
{
}

debugWatchpoints::~debugWatchpoints()
{ 
  m_watchpoint_data.Clear();
}

int debugWatchpoints::AddString ( int num, int col, const wxString &str )
{
  if ( num < 0 || col < 0 ) return 1;
  m_watchpoint_data[num].AddString( col, str );
  return 0;
}

const wxString debugWatchpoints::GetString (int num, int col)
{
  return m_watchpoint_data[num].GetString (col);
}

int debugWatchpoints::NumRows() const
{
  return (int)m_watchpoint_data.GetCount();
}
#endif // UNUSED_IDE_LIB_CODE




#ifdef UNUSED_IDE_LIB_CODE
////////////////////////////////////////////////////////////////////////////
//
// debugVariableData encapulates the generic information for a single 
// variable in the program. This data may be a single value or a collection 
// of elements if the variable is a structure or class.
//
////////////////////////////////////////////////////////////////////////////
//   wxArrayString m_var_data;
 
debugVariableData::debugVariableData() 
  :m_var_array ()
{
}

debugVariableData::~debugVariableData() 
{ 
  m_var_array.Clear();
}

int debugVariableData::AddString ( int num, const wxString &str )
{
  if ( num < 0 ) return 1;
  m_var_array.Insert(str,num);
  return 0;
}

const wxString debugVariableData::GetString (int num)
{
  return m_var_array[num];
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
int debugVariableData::NumCols() const
{
  return (int)m_var_array.GetCount();
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
////////////////////////////////////////////////////////////////////////////
//
// debugVariables encapulates the generic information for variables 
// in the program. 
//
////////////////////////////////////////////////////////////////////////////
//  VariableArray m_variables;
 
debugVariables::debugVariables()
  : m_variables()
{
}

debugVariables::~debugVariables() 
{
  m_variables.Clear();
}

int debugVariables::AddString ( int num, int col, const wxString &str )
{
  if ( num < 0 || col < 0 ) return 1;
  m_variables[num].AddString( col, str );
  return 0;
}

const wxString debugVariables::GetString (int num, int col) 
{
  return m_variables[num].GetString (col);
}
 
int debugVariables::NumRows() const 
{
  return (int)m_variables.GetCount();
}
#endif // UNUSED_IDE_LIB_CODE



//   ###                   ######                                   #####
//    #     #####   ###### #     #  ######  #####   #    #   ####  #     #  #
//    #     #    #  #      #     #  #       #    #  #    #  #    # #        #
//    #     #    #  #####  #     #  #####   #####   #    #  #      #        #
//    #     #    #  #      #     #  #       #    #  #    #  #  ### #        #
//    #     #    #  #      #     #  #       #    #  #    #  #    # #     #  #
//   ###    #####   ###### ######   ######  #####    ####    ####   #####   ###### IENT


/** equal operator, makes a copy of the input
    @param other the IdeDebugClient to copy
*/
IdeDebugClient & IdeDebugClient::operator = ( const IdeDebugClient &other ) ///< equals (copy) operator 
{
  m_clientname = other.m_clientname;
  m_clientargs = other.m_clientargs; 
  m_clientcommand = other.m_clientcommand; 
  m_instancepid = other.m_instancepid;
  return *this;
}


/** reports the internals of the IdeDebugClient to the console
 */
wxString IdeDebugClient::Report() const
{
  static wxString foo = 
    wxString::Format ( "IdeDebugClient::Report() name=%s, cmd=%s, args=%s, pid=%d",
		       m_clientname.c_str(),
		       m_clientcommand.c_str(),
		       m_clientargs.c_str(),
		       m_instancepid );
  return foo;
}







#ifdef UNUSED_IDE_LIB_CODE
////////////////////////////////////////////////////////////////////////////
//
// debugBreakpointData encapulates the generic information for a single
// breakpoint, which describes the breakpoint contents. This will be an 
// wxStringArray with fixed column indexes.
//
// m_type is the type of "row" it is, either object or source code
//
////////////////////////////////////////////////////////////////////////////
//   
debugBreakpointData::debugBreakpointData() 
  : pointer_base(),
    m_sync(0),    // for session db to debugger db syncing
    m_type(IDE_BREAK_NONE_TYPE), // is it a file, object or what
    m_cacheenable(0) // to cache the enable state
{
}

debugBreakpointData::~debugBreakpointData()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

void debugBreakpointData::Zap()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  house_keep();
  calculate_internals();
}

char *debugBreakpointData::alloc_node ( const char* string )
{
  if ( string )
    {
      char *temp = new char[ strlen(string) + 2 ];
      strcpy ( temp, string );
      return ( temp );
    }
  else return NULL;
}

void debugBreakpointData::dealloc_node(int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      char* temp = (char*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }  
}

int debugBreakpointData::NumCols() const 
{
  int num = get_last();
  return (num >= 0 ? num+1 : 0);
}

int debugBreakpointData::SetStr ( int position, const char *string)
{
  // do we need to change this str ?
  const char *now = GetStr(position);
  if ( string && now) // both valid ?
    {
      if (strcmp (string,now) == 0 )
	return 0; // we dont need to do this, and it wont be dirty
    }
  if ( get_index(position) != NULL )
    dealloc_node ( position );
  set_index ( position, (void*)alloc_node(string) );
  calculate_internals();

  if (position == IDE_BREAK_STATE) m_sync |= 1;  // state has changed
  else m_sync |= 2; // anything else has changed...
  return 0;
}

int debugBreakpointData::AddStr ( int position, const char *string )
{
  // if ( get_index(position) != NULL ) dealloc_node ( position ); -- not for an instert...
  insert_index ( position, (void*)alloc_node(string) );
  calculate_internals();

  if (position == IDE_BREAK_STATE) m_sync |= 1;  // state has changed
  else m_sync |= 2; // anything else has changed...
  return 0;
}

const char* debugBreakpointData::GetStr (int nn)
{
 
  return ( (const char*)get_index(nn) ); 
}

void debugBreakpointData::SetType(int typ)
{
  m_type = typ;
} 

int debugBreakpointData::GetType() const
{
  return m_type;
}  

int debugBreakpointData::GetSync() const // returns 0=insync, >0=sync required
{
  return m_sync;
}

void debugBreakpointData::SetSync(int value)
{
  m_sync = value;
}

 
void debugBreakpointData::SetCached( int state ) // for emergency exit, save the enable state to restore later
{
  m_cacheenable = state;
  
}

int debugBreakpointData::GetCached() const // get cached enable state
{
  return m_cacheenable;
}

void debugBreakpointData::PushEnable() // push the current enable state into the cached state
{
  m_cacheenable = 0;
}

void debugBreakpointData::PullEnable() // pulls the cached state into the enable state
{
   
  m_cacheenable = 0;
}
#endif // UNUSED_IDE_LIB_CODE



#ifdef UNUSED_IDE_LIB_CODE
////////////////////////////////////////////////////////////////////////////
//
// debugBreakpoints encapulates the generic information for breakpoints,
//  which will be an array of debugBreakpointDatas.
//
////////////////////////////////////////////////////////////////////////////
// BreakpointArray m_breakpoint_data;
// m_del_handle == -1 is a message to purge all breakpoints ( in the debugger too, if up)
// m_del_handle == 0 is a no action
// m_del_handle > 0 is a message to remove that number handle
debugBreakpoints::debugBreakpoints()
  : pointer_base(),
    m_del_handle(0)
{
}

debugBreakpoints::debugBreakpoints( int growie )
  : pointer_base(growie),
    m_del_handle(0)
{
}

debugBreakpoints::~debugBreakpoints() 
{
   for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii); 
}

debugBreakpointData* debugBreakpoints::alloc_node ()
{
  return new debugBreakpointData();
}

void debugBreakpoints::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      debugBreakpointData* temp = (debugBreakpointData*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }  
}

void debugBreakpoints::DeleteRow ( int row ) // deletes a row without asking questions 125451
{
  dealloc_node( row );
}

void debugBreakpoints::ClearDeleteHandle() // to be used by debugdoc 125451
{
  m_del_handle = 0;
}

int debugBreakpoints::AddString ( int num, int col, const wxString &str ) 
{
  if ( num < 0 || col < 0 ) return 1;

  debugBreakpointData *rowx = (debugBreakpointData *)get_index ( num );
  if (rowx == NULL)
    {
      set_index ( num, (void*)alloc_node() );
      //  insert_index ( num, (void*)alloc_node() );
      calculate_internals();
    }
  rowx = (debugBreakpointData *)get_index ( num );
  if (rowx) 
    return rowx->SetStr( col, str.c_str() );

  return 1;
}

const wxString debugBreakpoints::GetString (int num, int col) 
{
  debugBreakpointData *rowx = (debugBreakpointData *)get_index ( num ); 
  if (rowx)
    return ( rowx->GetStr(col) == NULL ? wxEmptyString : rowx->GetStr (col) );
  
  return wxEmptyString;
}  

int debugBreakpoints::NumRows() const
{
  int num = get_last();
  return ( num >= 0 ? num + 1 : 0);
}

void debugBreakpoints::Zap() 
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    {
      if ( get_index ( ii ) != NULL )
	{
	  debugBreakpointData* temp = (debugBreakpointData*)get_index ( ii );
	  delete temp;
	  temp = NULL;
	  clear_index ( ii );
	}
    }  
  compress_array();
  calculate_internals(); 

#ifdef NOTWORKINGASEXPECTED
  // whack the thing
  for ( int ii=0; ii<void_ptr_length; ii++ )
    if ( void_ptr[ii] ) void_ptr[ii] = NULL;  // dereference
  delete[] void_ptr;
  void_ptr = NULL;
  void_ptr_length = 0;  // attempt to resize it back to a manageb
  // make sum
  set_index (0, (void*)alloc_node() );
  // and do rithmitik
 
  calculate_internals(); 
#endif
}

void debugBreakpoints::Rehandle( int row, int handle ) // get "handle" for row 
{
  debugBreakpointData *rowx = (debugBreakpointData *)get_index ( row ); 
  if (rowx)
    {
      wxString han = wxString::Format( "%d", handle );
      rowx->SetStr( IDE_BREAK_ID, han.c_str() );
    }
}

// debugger resolved handle
void debugBreakpoints::RehandleFile ( int handle, const wxString &file, int line )
{
  // since this is coming from tv, the file is just the filename, not the pathname
  Retype ( GetFileRow ( file, line ), handle );
}

// called when debugger is terminated, src breakpoints are no longer valid
void debugBreakpoints::ZapFileHandles() 
{
  int nf=0; 
  debugBreakpointData *rowx = NULL;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      AddString( nf, IDE_BREAK_ID, wxEmptyString );  
      rowx = (debugBreakpointData *)get_index ( nf ); 
      if (rowx) rowx->SetSync(1);
    }
}

void debugBreakpoints::Retype( int row, int typ ) // get "handle" for row 
{
  debugBreakpointData *rowx = (debugBreakpointData *)get_index ( row ); 
  if (rowx)
    {
      rowx->SetType( typ );
    }
}

void debugBreakpoints::DeleteBreakpointRow ( int row )
{
  m_del_handle = GetRowHandle(row);
  if ( row > -1 )
    {
      dealloc_node (row);
      compress_array();
      calculate_internals(); 
    }
}

void debugBreakpoints::DeleteBreakpointHandle ( int handle )
{
  m_del_handle = handle;
  int row = GetHandleRow (handle);
  if ( row > -1 )
    {
      dealloc_node (row);
      compress_array();
      calculate_internals(); 
    }
}

int debugBreakpoints::GetDeleteHandle()  // to be used by debugdoc
{
  return m_del_handle;
}

int debugBreakpoints::GetRowSync( int row ) // for session to debugger database syncing
{
  debugBreakpointData *rowx = (debugBreakpointData *)get_index ( row ); 
  if (rowx)
    return rowx->GetSync();
  return 0;
}

void debugBreakpoints::RowSyncDone( int row )  // for session to debugger database syncing
{
  debugBreakpointData *rowx = (debugBreakpointData *)get_index ( row ); 
  if (rowx)
    return rowx->SetSync(0);
}  

int debugBreakpoints::GetRowType( int row ) // get type for row 
{
  debugBreakpointData *rowx = (debugBreakpointData *)get_index ( row ); 
  if (rowx)
    return rowx->GetType();
  return IDE_BREAK_NONE_TYPE;
}

int debugBreakpoints::GetRowHandle( int row ) // get "handle" for row 
{
  if (!GetString(row,IDE_BREAK_ID).IsEmpty()) 
    return atoi ( GetString(row,IDE_BREAK_ID).c_str() );
  return IDE_BREAK_NO_HANDLE;
}

wxString debugBreakpoints::GetRowObject( int row ) // get file for row 
{
  if (!GetString(row,IDE_BREAK_OBJECT).IsEmpty()) 
    return GetString(row,IDE_BREAK_OBJECT);
  return wxEmptyString;
}

wxString debugBreakpoints::GetRowFunction( int row ) // get func for row 
{
  if (!GetString(row,IDE_BREAK_FUNCTION).IsEmpty()) 
    return GetString(row,IDE_BREAK_FUNCTION);
  return wxEmptyString;
}

wxString debugBreakpoints::GetRowCondition( int row ) // get condition for row 
{
  if (!GetString(row,IDE_BREAK_CONDITION).IsEmpty()) 
    return GetString(row,IDE_BREAK_CONDITION);
  return wxEmptyString;
}

int debugBreakpoints::IsRowObject( int row, const wxString &pathname ) 
{
  if (!GetString(row,IDE_BREAK_OBJECT).IsEmpty()) 
    if ( GetString(row,IDE_BREAK_OBJECT).Cmp(pathname) == 0 )
      return true;
  return false;
}

int debugBreakpoints::GetRowLine( int row ) // get line number for row 
{
  if (!GetString(row,IDE_BREAK_LINE).IsEmpty()) 
    return atoi (GetString(row,IDE_BREAK_LINE).c_str());
  return -1;
}

int debugBreakpoints::GetRowState( int row ) // get enable for row 
{
  if (!GetString(row,IDE_BREAK_STATE).IsEmpty()) 
    {
      if ( GetString (row, IDE_BREAK_STATE).Cmp ("Disabled") == 0 ) return 0;
      else if ( GetString (row, IDE_BREAK_STATE).Cmp ("Enabled") == 0 ) return 1;
      else if ( GetString (row, IDE_BREAK_STATE).Cmp ("Pending") == 0 ) return 2;
    }
  return 0;
}

int debugBreakpoints::GetHandleRow ( int handle ) 
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( atoi (GetString(nf,IDE_BREAK_ID).c_str()) == handle )
	return nf;
    }
  return -1; // its not around anymore
}

void debugBreakpoints::SetHandleEnable ( int handle ) 
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( atoi (GetString(nf,IDE_BREAK_ID).c_str()) == handle )
	{
	  AddString ( nf, IDE_BREAK_STATE, "Enabled" );
	  return;
	}
    }
}

void debugBreakpoints::SetHandleDisable ( int handle ) 
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( atoi (GetString(nf,IDE_BREAK_ID).c_str()) == handle )
	{
	  AddString ( nf, IDE_BREAK_STATE, "Disabled" );
	  return;
	}
    }
}

void debugBreakpoints::SetHandleState ( int handle, int state ) // for file,obj api.
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( atoi (GetString(nf,IDE_BREAK_ID).c_str()) == handle )
	{
	  if (GetRowType(nf) == IDE_BREAK_FILE_TYPE ) 
	    {
 	      if (state==0) AddString ( nf, IDE_BREAK_STATE, "Disabled" );
	      else if (state==1) AddString ( nf, IDE_BREAK_STATE, "Enabled" );
	      else if (state==2) AddString ( nf, IDE_BREAK_STATE, "Pending" );
	      else AddString ( nf, IDE_BREAK_STATE, "??" );
	    }
	  else if (GetRowType(nf) == IDE_BREAK_OBJECT_TYPE ) 
	    {
	      wxString conv = wxString::Format( "%d", state );
	      AddString ( nf, IDE_BREAK_STATE,  conv.c_str() );
	    }
	}
    }
}

int debugBreakpoints::GetHandleState ( int handle )
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( atoi (GetString(nf,IDE_BREAK_ID).c_str()) == handle )
	if ( GetString ( nf, IDE_BREAK_STATE).Cmp ("Enabled") == 0 )
	  return 1;
    }
  return 0;
}
  
wxString debugBreakpoints::GetHandleObject ( int handle )
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( atoi (GetString(nf,IDE_BREAK_ID).c_str()) == handle )
	return GetString(nf, IDE_BREAK_OBJECT);
    }
  return wxEmptyString;
}

wxString debugBreakpoints::GetHandleFunction ( int handle )
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( atoi (GetString(nf,IDE_BREAK_ID).c_str()) == handle )
	return GetString(nf, IDE_BREAK_FUNCTION);
    }
  return wxEmptyString;
}

wxString debugBreakpoints::GetHandleCondition ( int handle )
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( atoi (GetString(nf,IDE_BREAK_ID).c_str()) == handle )
	return GetString(nf, IDE_BREAK_CONDITION);
    }
  return wxEmptyString;
}

int debugBreakpoints::GetHandleLine ( int handle ) 
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( atoi (GetString(nf,IDE_BREAK_ID).c_str()) == handle )
	return atoi (GetString(nf,IDE_BREAK_LINE).c_str() );
    }
  return -1;
}

// number of breakpoints for file
int debugBreakpoints::NumInFile ( const wxString &pathname )   
{
  int num = 0, nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( pathname.Cmp( GetString(nf,IDE_BREAK_OBJECT) ) == 0 )
	num++;
    }
  return num;
}

// get line number for nth brk in filename
int debugBreakpoints::GetLineForFile ( int nn, const wxString &pathname ) 
{
  int num = 0, nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( pathname.Cmp( GetString(nf,IDE_BREAK_OBJECT) ) == 0 )
	{
	  if (num == nn)
	    return atoi (GetString(nf,IDE_BREAK_LINE).c_str() );
	  num++;	  
	}
    }
  return -1;  
}

int debugBreakpoints::GetFileRow( const wxString &filename, int line )  // get row for file:line
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( filename.Cmp( wxFileNameFromPath ( GetString(nf,IDE_BREAK_OBJECT) ) ) == 0 ) // matched filename, now look at line number
	{
	  if ( atoi ( GetString(nf,IDE_BREAK_LINE).c_str() ) == line ) // matched line
	    return nf;
	}
    }
  return -1; //else no matches
}

int debugBreakpoints::GetPathRow( const wxString &pathname, int line )  // get row for file:line
{
  int nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( pathname.Cmp( GetString(nf,IDE_BREAK_OBJECT) ) == 0 ) // matched filename, now look at line number
	{
	  if ( atoi ( GetString(nf,IDE_BREAK_LINE).c_str() ) == line ) // matched line
	    return nf;
	}
    }
  return -1; //else no matches
}

// 126006
int debugBreakpoints::GetRow ( const wxString &file, int line,  const wxString &func,  const wxString &condition  )
{
  int nn = 0;
  int nr = NumRows();
  for ( nn=0; nn < nr; nn++ )
    {
      if ( signature_exists ( nn, file, func, line, condition ) == true )
	return nn;
    }
  return -1; // not in database
}


int debugBreakpoints::GetHandle( const wxString &pathname, int line ) // get "handle" for file:line
{
  int num = 0, nf=0;
  for ( nf=0; nf < NumRows(); nf++ )
    {
      if ( pathname.Cmp( GetString(nf,IDE_BREAK_OBJECT) ) == 0 ) // matched filename, now look at line number
	{
	  if ( atoi ( GetString(nf,IDE_BREAK_LINE).c_str() ) == line ) // matched line
	    return atoi (GetString(nf,IDE_BREAK_ID).c_str() ); // return handle
	  num++;	  
	}
    }
  return -1; //else no matches
}

// check to see if this signature exists in a database row, returns true if yes, false if no
int debugBreakpoints::signature_exists ( int row, const wxString &file, const wxString &func, int line, const wxString &cond )
{
  wxString myfile = wxFileNameFromPath (file);

  if (!file.IsEmpty() )
    if ( myfile.Cmp ( wxFileNameFromPath ( GetString(row,IDE_BREAK_OBJECT )) ) != 0 ) 
      return false;

  if (!func.IsEmpty() )
    if ( func.Cmp ( GetString(row,IDE_BREAK_FUNCTION )) != 0 ) 
      return false;

  wxString aline = wxString::Format ( "%d", line);
  if ( aline.Cmp ( GetString(row, IDE_BREAK_LINE )) != 0 ) 
   return false;
  
  if (! cond.IsEmpty() )
    if ( cond.Cmp ( GetString(row,IDE_BREAK_CONDITION)) != 0 ) 
      return false;
  
  return true;
}



int debugBreakpoints::AddFileBreakpoint ( int handle, 
					  const wxString &file, 
					  const wxString &func, 
					  int line, 
					  const wxString &condition )
{
  // see if we already have this signature in the database 4-6-09 VG
  int nn = 0;
  int at_row = -1;
  for ( nn=0; nn < NumRows(); nn++ )
    {
      if ( signature_exists ( nn, file, func, line, condition ) == true )
	at_row = nn;
    }
  
   // if its already here, toggle its state 125069
  if ( at_row >= 0 )
    {
      // 126006 decouple the toggle of an existing breakpoint from this behavior.
#if 0
      int myhandle = GetRowHandle(at_row);
      int state = GetHandleState(myhandle);
      if (state == 0) state = 1;
      else if (state = 1) state = 0;
      else state = 0;
      SetHandleState ( myhandle, state );
#endif
      return 1;
    }

  int nextrow = 0;
  wxString inputter;  
  if ( get_non_null() > 0 ) nextrow = NumRows();

  if ( handle > 0 ) // has a valid ( resolved if a breakpoint in debugger )
    {
      inputter = wxString::Format ( "%d", handle );
      AddString ( nextrow, IDE_BREAK_ID, inputter.c_str() );
    }
  else
    AddString ( nextrow, IDE_BREAK_ID, wxEmptyString );
    
  debugBreakpointData *rowx = (debugBreakpointData *)get_index ( nextrow ); 
  if (rowx)
    {
      rowx->SetType (IDE_BREAK_FILE_TYPE);
      AddString ( nextrow, IDE_BREAK_STATE, "Enabled" ); // assume created brkpts are enabled
      AddString ( nextrow, IDE_BREAK_OBJECT, file.c_str() ); 
      AddString ( nextrow, IDE_BREAK_FUNCTION, func.c_str() );
      inputter = wxString::Format ( "%d", line);
      AddString ( nextrow, IDE_BREAK_LINE, inputter.c_str() );
      AddString ( nextrow, IDE_BREAK_CONDITION, condition.c_str() );
      return 0;
    }
  return 1;
}

int debugBreakpoints::AddObjectBreakpoint ( int handle, const wxString &object, int state )
{
  int nextrow = 0;
  wxString inputter;
  if ( get_non_null() > 0) nextrow = NumRows();
  if (handle >= 0 ) // has a valid ( resolved if file in debugger )
    {
      inputter = wxString::Format ( "%d", handle );
      AddString ( nextrow, IDE_BREAK_ID, inputter.c_str() );
    }
  else
    AddString ( nextrow, IDE_BREAK_ID, wxEmptyString );
  
  debugBreakpointData *rowx = (debugBreakpointData *)get_index ( nextrow ); 
  if (rowx)
    {
      rowx->SetType (IDE_BREAK_OBJECT_TYPE);
      inputter = wxString::Format ( "%d", state );
      AddString ( nextrow, IDE_BREAK_STATE, inputter.c_str() );
      AddString ( nextrow, IDE_BREAK_OBJECT, object.c_str() ); 
      return 0;
    }
  return 1;
}


// let something extract information only going thur the database once.
// return true if the matchpath was ... matched, otherwise, the line and
// state will not be valid.
int debugBreakpoints::VisitRow ( int row, const wxString &matchpath, int* line, int *state ) 
{
  *line = -1;
  *state = -1;
  if ( matchpath.Cmp( GetString(row,IDE_BREAK_OBJECT) ) == 0 ) 
    {
      *line = atoi ( GetString(row,IDE_BREAK_LINE).c_str() );
      *state = GetRowState ( row );
      return true;
    }
  return false;
}

// remove the burden of ui to provide this feature  125069
// state 0 = "Disabled" 
// state 1 = "Enabled" 
// state 2 = "Pending" 
void debugBreakpoints::EnableAll ( int state ) 
{
  int nn=0, handle=-1;
  for ( nn=0; nn < NumRows(); nn++ )
    {
      handle = GetRowHandle( nn );
      SetHandleState ( handle, state );
    }
}

void debugBreakpoints::RemoveAllBreakpoints()   // 125069
{
  Zap(); // remove the database entries
  m_del_handle = -1; // send message to debugger, if up
}


void debugBreakpoints::DebugDump () 
{
  int nf=0, nc=0;
  fprintf (stderr, "debugBreakpoints::debugDump() \n" );
  for ( nf=0; nf < NumRows(); nf++ )
    {
      fprintf (stderr, "\t row[%2d] %s ", nf, GetRowType(nf) == IDE_BREAK_OBJECT_TYPE?"OBJECT":"FILE" );
      for ( nc=0;  nc < 5; nc++ )
	{
	  fprintf (stderr, "`%s` ", GetString (nf, nc).IsEmpty() ? "" :
		   GetString (nf, nc).c_str() ); 
	}
      fprintf (stderr, "\n" );
    }
  fprintf (stderr, "\n" );
}

void debugBreakpoints::RemoveBreakpointsForFile ( const wxString &file ) 
{
  int nf=0;
  // remove them backwards, to prevent thrashing (maybe)
  for ( nf=NumRows(); nf > -1; nf-- )
    {
      if ( file.Cmp( GetString(nf,IDE_BREAK_OBJECT) ) == 0 )
	{
	   DeleteBreakpointRow ( nf ); // delete row
	}
    }
}

// for just ^&^% run to end function
void debugBreakpoints::PreRunToEnd()  // cache current breakpoint enables and disable them all
{
  int nn=0;
  debugBreakpointData *rowx = NULL;
  for ( nn=0; nn < NumRows(); nn++ )
    {
      rowx = (debugBreakpointData *)get_index (nn); 
      if (rowx)
	{
	  rowx->PushEnable();
	}
    }
}

void debugBreakpoints::PostRunToEnd()  // get the cached enable states back
{
  int nn=0;
  debugBreakpointData *rowx = NULL;
  for ( nn=0; nn < NumRows(); nn++ )
    {
      rowx = (debugBreakpointData *)get_index (nn); 
      if (rowx)
	{
	  rowx->PullEnable();
	}
    }
}
#endif // UNUSED_IDE_LIB_CODE


#if 0
///1-4-2010 The breakpoints need to get refactored to hide the "magic"  
///         breakpoints needed to fix the "step off end" issue. 
/// tvcli daction  breakpoint order  "n" "[IDETestLib.cpp#21]" "Enabled" "condition?"
// desc "[IDETestLib.cpp#21]" i.e. [file#linenum],[file#function],[file#obj::function]  
// or [function] possibly [file#function#line],[file#obj::function#line]
   // raw data from daction command
  wxString m_raw_handle;
  wxString m_raw_file;
  wxString m_raw_enable;
  wxString m_raw_condition;
  int m_tvcli_handle;  // integer value for tvcli breakpoint handle
  int m_linenumber;    // integer line number, or -1 if not defined.
  bool m_enable;       // boolean enable state ( originally from m_raw_enable )
  wxString m_path;  // pathname -- provided from ctags with the filename
  wxString m_file;  // just the filename
  wxString m_func;  // function name
  wxString m_line;  // line number, string form.
#endif



#ifdef UNUSED_IDE_LIB_CODE
debuggerRowData::debuggerRowData()
  : m_raw_handle(),
    m_raw_file(),
    m_raw_enable(), 
    m_raw_condition(), 
    m_tvcli_handle(-1),  // integer value for tvcli breakpoint handle
    m_linenumber(-1),    // integer line number, or -1 if not defined.
    m_enable(true),       // boolean enable state ( originally from m_raw_enable )
    m_path(),  // synthesized pathname
    m_file(),  // just the filename
    m_func(),  // function name
    m_line()  // line number, string form.
{
}     
#endif // UNUSED_IDE_LIB_CODE

debuggerRowData::debuggerRowData (const wxString &hndl, 
				  const wxString &fle, 
				  const wxString &ena, 
				  const wxString &cond) 
  : m_raw_handle(hndl),
    m_raw_file(fle),
    m_raw_enable(ena), 
    m_raw_condition(cond), 
    m_tvcli_handle(-1),  // integer value for tvcli breakpoint handle
    m_linenumber(-1),    // integer line number, or -1 if not defined.
    m_enable(true),       // boolean enable state ( originally from m_raw_enable )
    m_path(),  // synthesized pathname
    m_file(),  // just the filename
    m_func(),  // function name
    m_line()  // line number, string form.
{
  decompose();
}

debuggerRowData::debuggerRowData (const debuggerRowData &other ) // clone
  : m_raw_handle(other.m_raw_handle),
    m_raw_file(other.m_raw_file),
    m_raw_enable(other.m_raw_enable), 
    m_raw_condition(other.m_raw_condition), 
    m_tvcli_handle(-1),  // integer value for tvcli breakpoint handle
    m_linenumber(-1),    // integer line number, or -1 if not defined.
    m_enable(true),       // boolean enable state ( originally from m_raw_enable )
    m_path(other.m_path),  // synthesized pathname
    m_file(),  // just the filename
    m_func(),  // function name
    m_line()  // line number, string form.
{
  decompose();
}

debuggerRowData& debuggerRowData::operator= ( const debuggerRowData &other ) //equals
{
  m_raw_handle=other.m_raw_handle;
  m_raw_file=other.m_raw_file;
  m_raw_enable=other.m_raw_enable; 
  m_raw_condition=other.m_raw_condition;
  m_path=other.m_path,  // synthesized pathname
  decompose();
  return *this;
}

debuggerRowData::~debuggerRowData()
{
}

void debuggerRowData::decompose()  // converts raw strings into pod values
{
  if (!m_raw_handle.IsEmpty()) // convert string to number
    {
      long tmpval = -1;
			// SPR 162813
			// after parsing GDB response m_raw_handle can contain information about nested break points
			// example, bkpt={number="3",...},{number="3.1",...},{number="3.2",...}
			// all of these nested break points corespond to one cpp line, in example case to # 3.
			double tmpDbl = -1.0;
      if( m_raw_handle.ToLong(&tmpval) )
        {
	  m_tvcli_handle = (int)tmpval;
	}
		else if ( m_raw_handle.ToDouble(&tmpDbl) )
		{
			tmpval = (long) tmpDbl;
			m_tvcli_handle = (int) tmpval;
		}
      else m_tvcli_handle = -1;
    }

  if (!m_raw_file.IsEmpty()) // convert file#func#line
    {
      m_file = "";
      m_func = "";
      m_line = "";
      m_linenumber = -1;

      wxString raw_file = m_raw_file.AfterFirst('['); 
      raw_file.RemoveLast();   // remove ]
      
      int hashash = raw_file.Find ( '#' ); // are there any '#' in token[1] ?
      if ( hashash == wxNOT_FOUND ) // no hash char, its a function name i.e. [function]
	{
	  m_func = raw_file; 
	}
      else // can be [file#linenum] or [file#function] ( possibly file#class::function#line  )
	{
 	  wxArrayString tokens; 
	  wxStringTokenizer tkz( raw_file, wxT("#"));
	  while ( tkz.HasMoreTokens() ) // collect all the tokens at one time
	    {
	      tokens.Add(tkz.GetNextToken());
	    }
	  
	  if (tokens.GetCount() > 0) // 1st token will be the filename
	    {
	      m_file = tokens[0];
	    }

	  if (tokens.GetCount() > 1) // 2nd token may be the function or line number
	    {
	      long tmpval = -1;
	      if ( tokens[1].ToLong(&tmpval ) ) // attempt conversion to long
		{
		  m_linenumber = (int)tmpval;  // if it succeeds, its the line number
		  m_line = tokens[1];
		}
	      else // it failed conversion, it must be a function name
		{
		  m_func = tokens[1];  // string is assumed to be a function name
		}
	    }
	  
	  if (tokens.GetCount() > 2) // 2nd token may be the function or line number
	    {
	      // 3rd token will be the line number ( I guess)
	      long tmpval = -1;
	      if ( tokens[2].ToLong(&tmpval ) ) // attempt conversion to long
		{
		  m_linenumber = (int)tmpval;  // if it succeeds, its the line number
		  m_line = tokens[2];
		}
	    }
	}
    }

  if (!m_raw_enable.IsEmpty()) // get state, "Enabled","Disabled" 
    {
      if ( m_raw_enable.Find ( "Enabled" ) == wxNOT_FOUND ) 
	{
	  setEnable (false);
	}
      else
	{
	  setEnable(true);
	}
    }
}

#ifdef UNUSED_IDE_LIB_CODE
const wxString &debuggerRowData::getRawHandle() const 
{
  return m_raw_handle;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
const wxString &debuggerRowData::getRawFile() const
{
  return m_raw_file;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
const wxString &debuggerRowData::getRawEnable() const
{
  return m_raw_enable;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
const wxString &debuggerRowData::getRawCondition() const
{
  return m_raw_condition;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void debuggerRowData::setRawHandle(const wxString &vv )
{
  m_raw_handle = vv;
  decompose();
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void debuggerRowData::setRawFile(const wxString &vv )
{
  m_raw_file = vv;
  decompose();
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void debuggerRowData::setRawEnable(const wxString &vv )
{
  m_raw_enable = vv;
  decompose();
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void debuggerRowData::setRawCondition(const wxString &vv )
{
  m_raw_condition = vv;
  decompose();
}
#endif // UNUSED_IDE_LIB_CODE

int debuggerRowData::getHandle() const
{
  return m_tvcli_handle;
}

int debuggerRowData::getLineNumber() const
{
  return m_linenumber;
}

bool debuggerRowData::getEnable() const
{
  return m_enable;
}

void debuggerRowData::setPath(const wxString &pp)
{
  m_path = pp;
}

#ifdef UNUSED_IDE_LIB_CODE
const wxString &debuggerRowData::getPath() const
{
  return m_path;
}
#endif // UNUSED_IDE_LIB_CODE

const wxString &debuggerRowData::getFile() const
{
  return m_file;
}

const wxString &debuggerRowData::getFunc() const
{
  return m_func;
}

const wxString &debuggerRowData::getLine() const
{
  return m_line;
}

const wxString &debuggerRowData::getCond() const
{
  return m_raw_condition;
}

void debuggerRowData::setEnable ( bool vv )
{
  m_enable = vv;
}

#ifdef UNUSED_IDE_LIB_CODE
void debuggerRowData::DebugDump()
{
  fprintf ( stderr, "debuggerRowData::DebugDump()\n" );
  
  fprintf ( stderr, "\traw = `%s` `%s` `%s` `%s` \n", m_raw_handle.c_str(),
	    m_raw_file.c_str(),
	    m_raw_enable.c_str(),
	    m_raw_condition.c_str() );
  fprintf ( stderr, "\tib = h=%d l=%d e=%s\n", m_tvcli_handle, m_linenumber,
	    m_enable?"T":"F"  );
  fprintf ( stderr, "\tpath = %s\n", m_path.c_str());
  fprintf ( stderr, "\tused = `%s` `%s` `%s`\n",  m_file.c_str(),
	     m_func.c_str(),
	     m_func.c_str() );
 
}
#endif // UNUSED_IDE_LIB_CODE

//
//
// debuggerBreakpoints 
// the re-envisioning of the breakpoint implementation
//
//
    
debuggerBreakpoints::debuggerBreakpoints()
  : shadow_dactions(),
    view_array(),
    stepoff_array(),
    magic_functions(),
    reset_cache(),
    m_cached_data(false), //1-19
    m_magic_handles(), //3-5 tvcli handles for magic (stepoff) functions
    m_break_handles(),  //4-7 tvcli handles for regular breakpoints
    m_maxHandle(-1)
{
}

debuggerBreakpoints::~debuggerBreakpoints()
{
  shadow_dactions.clear();
  view_array.clear();
  stepoff_array.clear();
  reset_cache.clear();
}

void debuggerBreakpoints::AddMagicFunction ( const wxString &mf )
{
  if ( magic_functions.Index ( mf.c_str() ) == wxNOT_FOUND ) // dont encode duplicates
    {
      magic_functions.Add( mf );
     }
}

int debuggerBreakpoints::NumMagicFunctions() const
{
  return magic_functions.GetCount();
}

#ifdef UNUSED_IDE_LIB_CODE
void debuggerBreakpoints::AddMagicHandle ( int handle ) //4-7 manually insert 
{
  m_magic_handles.Append ( wxString::Format ("%d ", handle) );
}
#endif // UNUSED_IDE_LIB_CODE

const wxString &debuggerBreakpoints::GetMagicHandles() //3-5 128376
{
  //3-5 rebuild the handles string
  m_magic_handles.Empty(); // clear the string
  int nn=0;
  for ( nn=0; nn<magic_functions.GetCount(); nn++)
    {
      m_magic_handles.Append ( wxString::Format ("%d ", getHandle(EVDB_MAGIC,nn) ) );
    }

  return m_magic_handles;
}

const wxString &debuggerBreakpoints::GetBreakHandles() //4-7 
{
  m_break_handles.Empty(); // clear the string
  int nn=0, rows = NumRows(EVDB_VISIBLE);
  for ( nn=0; nn<rows; nn++)
    {
      m_break_handles.Append ( wxString::Format ("%d ", getHandle(EVDB_VISIBLE,nn) ) );
    }
  return m_break_handles;
}


bool debuggerBreakpoints::IsMagicHandle ( int handle )  //3-5
{
  int nn=0;
  for ( nn= 0; nn < stepoff_array.size(); nn++ )
    {
      int virtrow = stepoff_array.at(nn);
      if ( virtrow >= 0 && virtrow < shadow_dactions.size() )
	{
	  debuggerRowData ds = shadow_dactions.at(virtrow);
	  if ( handle == ds.getHandle() )
	    return true;
	}
    }
  return false;
}


int debuggerBreakpoints::signature_exists ( const wxString &file, 
					    const wxString &func,  
					    const wxString &line, 
					    const wxString &cond ) const  
{
  // walk thru the shadow and return the handle of 
  // the existing entry or -1
  vector<debuggerRowData>::const_iterator it;
  for ( it = shadow_dactions.begin(); it < shadow_dactions.end(); it++ )
    {
      if ( (file.Cmp ( it->getFile() ) == 0)
	   && (func.Cmp ( it->getFunc() ) == 0)
	   && (line.Cmp ( it->getLine() ) == 0)
	   && (cond.Cmp ( it->getCond() ) == 0) )
	return it->getHandle();
    }
  return -1;
}

void debuggerBreakpoints::Zap(int nn) // clears the database(s) 0=shadow,1=vis,2=magic
{
  if ( nn == EVDB_ALL )
    {
      shadow_dactions.clear();
      view_array.clear();
      stepoff_array.clear();
      //1-19  reset_cache.clear();
    }
  else if ( nn == EVDB_SHADOW )
    {
      shadow_dactions.clear();
      reset_cache.clear();
    }
  else if ( nn == EVDB_VISIBLE )
    {
      view_array.clear();
    }
  else if ( nn == EVDB_MAGIC )
    {
      stepoff_array.clear();
    }
  else if ( nn ==  EVDB_RESET )
    {
      reset_cache.clear();
    }
}

int debuggerBreakpoints::NumRows( int nn ) const // number rows : 0=shadow,1=vis,2=magic
{
  if ( nn == EVDB_SHADOW )
    {
      return shadow_dactions.size();
    }
  else if ( nn == EVDB_VISIBLE )
    {
      return view_array.size();
    }
  else if ( nn == EVDB_MAGIC )
    {
      return stepoff_array.size();
    }
  else if ( nn == EVDB_RESET )
    {
      return reset_cache.size();
    }
  return 0;
}


// returns -1 if row_number is not found.
int debuggerBreakpoints::getHandle( int database, int row_number ) const
{
  if ( database == EVDB_SHADOW )
    {
      // at the shadow
      if (row_number >= 0 && row_number < shadow_dactions.size() )
	{
	  debuggerRowData dx = shadow_dactions.at(row_number);
	  return dx.getHandle();
 	}
    }
  else if ( database == EVDB_VISIBLE )
    {
      // we only have indexes here to the shadow
      if (row_number >= 0 && row_number < view_array.size() )
	{
	  int virtrow = view_array.at(row_number);
	  if ( virtrow >= 0 && virtrow < shadow_dactions.size() )
	    {
	      debuggerRowData dv = shadow_dactions.at(virtrow);
	      return dv.getHandle();
	    }
	}
    }
  else if ( database == EVDB_MAGIC )
    {
      // we only have indexes here to the shadow
      if (row_number >= 0 && row_number < stepoff_array.size() )
	{
	  int virtrow = stepoff_array.at(row_number);
	  if ( virtrow >= 0 && virtrow < shadow_dactions.size() )
	    {
	      debuggerRowData ds = shadow_dactions.at(virtrow);
	      return ds.getHandle();
	    }
	}
    }
  return -1;
}

int debuggerBreakpoints::getRow (int database, int handle ) const
{
  if ( database == EVDB_SHADOW )
    {
      int rown = 0;
      vector<debuggerRowData>::const_iterator it;
      for ( it = shadow_dactions.begin(); it < shadow_dactions.end(); it++ )
	{
	  if ( ((debuggerRowData)*it).getHandle() == handle ) return rown;
	  rown++;
	}
    }
  else if ( database == EVDB_VISIBLE )
    {
      // walk the shadow row indexes looking for the handles
      int rown = 0, vrow = 0;
      vector<int>::const_iterator iti;
      for ( iti = view_array.begin(); iti < view_array.end(); iti++ )
	{
	  vrow = *iti; // get the shadow index
	  if (vrow >= 0 && vrow < shadow_dactions.size() ) // check it twice
	    {
	      debuggerRowData dx = shadow_dactions.at(vrow); // get the 
	      if ( dx.getHandle() == handle ) // compare handle
		return rown; // match it
	    }
	  rown++; // keep going
	}
    }
  else if ( database == EVDB_MAGIC )
    {
      // walk the shadow row indexes looking for the handles
      int rown = 0, vrow = 0;
      vector<int>::const_iterator iti;
      for ( iti = stepoff_array.begin(); iti < stepoff_array.end(); iti++ )
	{
	  vrow = *iti; // get the shadow index
	  if (vrow >= 0 && vrow < shadow_dactions.size() ) // check it twice
	    {
	      debuggerRowData dv = shadow_dactions.at(vrow); // get the 
	      if ( dv.getHandle() == handle ) // compare handle
		return rown; // match it
	    }
	  rown++; // keep going
	}
    }
  return -1;
}

// returns handle or -1 if not found
int debuggerBreakpoints::getHandle( const wxString &file, const wxString &func, const wxString &line, const wxString& cond ) const
{
  return signature_exists (file, func, line, cond );
}
 
int debuggerBreakpoints::getLineNumber( int handle ) const
{
  // walk thru the shadow, look for the row the handle is in
  // and return the line number
  vector<debuggerRowData>::const_iterator it;
  for ( it = shadow_dactions.begin(); it < shadow_dactions.end(); it++ )
    {
      if ( it->getHandle() == handle ) 
	{
 	  return it->getLineNumber();
	}
    }
  return -1;
}

bool debuggerBreakpoints::getEnable( int handle ) const
{
  // walk thru the shadow, look for the row the handle is in
  // and return the enable
  vector<debuggerRowData>::const_iterator it;
  for ( it = shadow_dactions.begin(); it < shadow_dactions.end(); it++ )
    {
      if ( it->getHandle() == handle ) 
	{
 	  return it->getEnable();
	}
    }
  return false;
}

#ifdef UNUSED_IDE_LIB_CODE
const wxString &debuggerBreakpoints::getPath( int handle ) const
{
  // walk thru the shadow, look for the row the handle is in
  // and return the path
  vector<debuggerRowData>::const_iterator it;
  for ( it = shadow_dactions.begin(); it < shadow_dactions.end(); it++ )
    {
      if ( it->getHandle() == handle ) 
	{
 	  return it->getPath();
	}
    }
  return wxBlankString;
}
#endif // UNUSED_IDE_LIB_CODE

const wxString &debuggerBreakpoints::getFile( int handle ) const
{
  // walk thru the shadow, look for the row the handle is in
  // and return the filename
  vector<debuggerRowData>::const_iterator it;
  for ( it = shadow_dactions.begin(); it < shadow_dactions.end(); it++ )
    {
      if ( it->getHandle() == handle ) 
	{
 	  return it->getFile();
	}
    }
  return wxBlankString;
}

const wxString &debuggerBreakpoints::getFunc( int handle ) const
{
  // walk thru the shadow, look for the row the handle is in
  // and return the function name
  vector<debuggerRowData>::const_iterator it;
  for ( it = shadow_dactions.begin(); it < shadow_dactions.end(); it++ )
    {
      if ( it->getHandle() == handle ) 
	{
 	  return it->getFunc();
	}
    }
  return wxBlankString;
}

const wxString &debuggerBreakpoints::getLine( int handle ) const
{
  // walk thru the shadow, look for the row the handle is in
  // and return the line
  vector<debuggerRowData>::const_iterator it;
  for ( it = shadow_dactions.begin(); it < shadow_dactions.end(); it++ )
    {
      if ( it->getHandle() == handle ) 
	{
 	  return it->getLine();
	}
    }
  return wxBlankString;
}

const wxString &debuggerBreakpoints::getCond( int handle ) const
{
  // walk thru the shadow, look for the row the handle is in
  // and return the condition
  vector<debuggerRowData>::const_iterator it;
  for ( it = shadow_dactions.begin(); it < shadow_dactions.end(); it++ )
    {
      if ( it->getHandle() == handle ) 
	{
 	  return it->getCond();
	}
    }
  return wxBlankString;
}

void debuggerBreakpoints::AddBreakpoint ( const wxString &handle, 
					  const wxString &path, 
					  const wxString &filefuncline,  
					  const wxString &enable, 
					  const wxString &cond )  
{
  debuggerRowData *data = new debuggerRowData (handle, filefuncline, enable, cond);
  if (data && data->getHandle() > -1 ) // only encode tvcli registered breakpoints
    {
      int handleVal = data->getHandle();
      if (handleVal > m_maxHandle)
          m_maxHandle = handleVal;

      data->setPath (path);
      shadow_dactions.push_back ( *data );
      
      // categorize the breakpoint to see if its a visible or magic
      // by checking the function name against the magic_function list
      wxString file = data->getFile();
      wxString func = data->getFunc();
      wxString line = data->getLine();
      wxString cond = data->getCond();
      int handle = getHandle ( file, func, line, cond );
      if ( handle > -1 ) // we have a real handle-breakpoint
	{
	  int row = getRow(EVDB_SHADOW, handle);
	  if (row > -1 )
	    {
	      if ( func.IsEmpty()) // its not magical
		{                  // so it MUST be visible
		  view_array.push_back(row);
		}
	      else // we have to check the magic array
		{
		  int is_magic = false;
		  int m1 = 0; //see if it is in the magic array
		  for ( m1=0; m1< NumMagicFunctions(); m1++)
		    {
		      if ( magic_functions[m1].Cmp( func ) == 0 )
			is_magic = true;
		    }
		  if (is_magic)
		    stepoff_array.push_back(row); 
		  else
		    view_array.push_back(row);
		}
	    }
	}
    }
  if (data != nullptr)
  {
      delete data;
      data = nullptr;
  }
}

void debuggerBreakpoints::preResetAction() // collect the enable states from the visible breakpoints
{
  Zap(EVDB_RESET); // clean it out, we need to get *fresh* data
  int nn = 0, hh = 0;

  for ( nn=0; nn<NumRows(EVDB_VISIBLE); nn++ )
    {
      hh = getHandle( EVDB_VISIBLE, nn);
      reset_cache[hh] = getEnable(hh);
    }
  
  m_cached_data = true;  //1-19 tag this so we know to convert it on the other side of reset
}
 
#ifdef UNUSED_IDE_LIB_CODE
bool debuggerBreakpoints::getResetState( int handle ) const // what was the enable before the reset happened?
{
  map<int,bool>::const_iterator it;
  it = reset_cache.find(handle); //fyi if it fails it returns map::end
  return it->second;
}
#endif // UNUSED_IDE_LIB_CODE
  
//1-19 generate a command to restore brk enable settings
int debuggerBreakpoints::resetActionCommand ( wxString &cmd )
{
  cmd.Empty(); // clear it 
  int num = NumRows(EVDB_RESET); // how many got cached
  if ( NumRows(EVDB_RESET) > 0 )
    {
      // iterate list, if enable == true, add the handle number to the string
      // since reset does a "ddisable -a" we only need to re-enable breakpoints
      map <int,bool>::const_iterator im;
      for ( im = reset_cache.begin(); im != reset_cache.end(); im++ )
	{
	  if (im->second) // enable is true
	    {
	      wxString nx = wxString::Format ( "%d ", im->first );
	      cmd.Append ( nx ); // add the handle number
	    }
	}
    }

  Zap(EVDB_RESET); // clean it out once weve processed it
  m_cached_data = true;  //1-19 reset this flag once weve read this data
  return num;
}

#ifdef UNUSED_IDE_LIB_CODE
bool debuggerBreakpoints::getResetStateFlag() const  //1-19 get reset cache flag value
{
  return m_cached_data;
}
#endif // UNUSED_IDE_LIB_CODE
 
void debuggerBreakpoints::DebugDump() const
{
  fprintf ( stderr, "debuggerBreakpoints::DebugDump()\n" );
  
  fprintf ( stderr, "\tshadow_dactions[%d], view_array[%d], stepoff_array[%d], magic_functions[%d]\n",
	    NumRows(EVDB_SHADOW), NumRows(EVDB_VISIBLE), NumRows(EVDB_MAGIC), NumMagicFunctions() );
  
  fprintf ( stderr, "\tshadow_dactions[%d] :\n", NumRows(EVDB_SHADOW) );
  int nn = 0, hh = 0;
  for ( nn=0; nn<NumRows(EVDB_SHADOW); nn++ )
    {
      hh = getHandle(EVDB_SHADOW, nn);
      fprintf ( stderr, "\t\t[%d] h=%d %s `%s` `%s` `%s` `%s` \n",
		nn, hh,
		getEnable(hh)?"enable":"disable",
		getFile(hh).c_str(), 
		getFunc(hh).c_str(), 
		getLine(hh).c_str(), 
		getCond(hh).c_str() );
    }
  fprintf ( stderr, "\tview_array[%d] :\n", NumRows(EVDB_VISIBLE)  );
  for ( nn=0; nn<NumRows(EVDB_VISIBLE); nn++ )
    {
      hh = getHandle( EVDB_VISIBLE, nn);
      fprintf ( stderr, "\t\t[%d] i(%d) h=%d %s `%s` `%s` `%s` `%s` \n",
		nn,view_array[nn], hh,
		getEnable(hh)?"enable":"disable",
		getFile(hh).c_str(), 
		getFunc(hh).c_str(), 
		getLine(hh).c_str(), 
		getCond(hh).c_str() );
    }

  fprintf ( stderr, "\tstepoff_array[%d] :\n", NumRows(EVDB_MAGIC));
  for ( nn=0; nn<NumRows(EVDB_MAGIC); nn++ )
    {
      hh = getHandle( EVDB_MAGIC, nn);
      fprintf ( stderr, "\t\t[%d] i(%d) h=%d %s `%s` `%s` `%s` `%s` \n",
		nn, stepoff_array[nn], hh,
		getEnable(hh)?"enable":"disable",
		getFile(hh).c_str(), 
		getFunc(hh).c_str(), 
		getLine(hh).c_str(), 
		getCond(hh).c_str() );
    }

  fprintf ( stderr, "\tmagic_functions[%d] :\n", NumMagicFunctions() );
  for ( nn=0; nn<NumMagicFunctions(); nn++ )
    {
      fprintf ( stderr, "\t\t[%d] %s\n", nn, magic_functions[nn].c_str() );
    }
  
  fprintf ( stderr, "\tm_cached_data = %s\n", m_cached_data?"true":"false");
  fprintf ( stderr, "\treset_cache[%d] :\n", NumRows(EVDB_RESET) );
  map <int,bool>::const_iterator im;
  for ( im = reset_cache.begin(); im != reset_cache.end(); im++ )
    {
      fprintf ( stderr, "\t\thandle %d = %s\n", im->first, im->second?"T":"F" );
      
    }
  
}

  //1-6  to support the gui
void debuggerBreakpoints::getVisibleString ( int row, int col, wxString &str )
{
  str.Empty(); // clear out, just in case
 
  int handle = getHandle( EVDB_VISIBLE, row );  // get handle from row in visible database
  if ( handle > -1 )
    {
      // col == // defines for gui columns
      if (col == IDE_BREAK_ID ) str = wxString::Format( "%d", handle);
      else if (col == IDE_BREAK_STATE ) 
	{
	  bool ean = getEnable( handle );
	  if (ean) str = "Enabled";
	  else str = "Disabled";
	}
      else if (col == IDE_BREAK_OBJECT ) str = getFile(handle);
      else if (col == IDE_BREAK_FUNCTION ) str = getFunc(handle);
      else if (col == IDE_BREAK_LINE ) str = getLine(handle); 
      else if (col == IDE_BREAK_CONDITION ) str = getCond(handle); 
    }
}

bool debuggerBreakpoints::getVisibleAttributes ( int row, const wxString &matchpath, int* line, bool *state )
{
  *line = -1;
  *state = -1;
  int handle = getHandle( EVDB_VISIBLE, row );  // get handle from row in visible database
  if ( handle > -1 )
    {
      if ( matchpath.Cmp( getFile(handle) ) == 0 ) 
	{
	  *line = getLineNumber( handle );
	  *state = getEnable ( handle );
	  return true;
	}
    }
  return false;
} 

const debuggerRowData *debuggerBreakpoints::getVisibleRowData(int row) const
{
    int handle = getHandle(EVDB_VISIBLE, row);
    if (handle > -1) {
        for (auto itr = shadow_dactions.begin(); itr != shadow_dactions.end(); ++itr)
            if (itr->getHandle() == handle)
                return &*itr;
    }

    return 0;
}

void debuggerBreakpoints::clearRestoreData()
{
    m_restoreData.lineChanged = false;
    m_restoreData.enabled.clear();
    m_restoreData.disabled.clear();
    m_restoreData.maxHandle = -1;
}
