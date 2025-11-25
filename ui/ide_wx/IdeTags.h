/////////////////////////////////////////////////////////////////////////////
// Name:         
// Purpose:     tags browsers for project, file
// Author:      Val Greene
// Modified by:
// Copyright:   (c) LTXC Corporation 
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

#ifndef IDETAGS_H
#define IDETAGS_H 
 
#include <wx/textctrl.h>
#include <wx/artprov.h>
#include "wx/image.h"
#include "wx/utils.h"
#include "wx/treectrl.h"
#ifndef _WX_GAUGE_H_BASE_
#include <wx/gauge.h>
#endif
#ifndef _WX_LOG_H_
#include <wx/log.h>
#endif
#include <wx/dialog.h> 
#include <wx/dir.h>

#ifndef READTAGS_H
#include "readtags.h"
#endif

#ifndef TREELISTCTRL_H
#include "treelistctrl.h"
#endif

#ifndef  IDETRANSCRIPT_H 
#include "IdeTranscript.h"
#endif

#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif

class IdeFrame;

void load_tag_file ( wxTreeListCtrl *m_tree, const wxString &fname, const wxString &rname ); 

void make_find_in_files_dialog( IdeFrame *parent);


#define BMH_LARGE 32767
#define BMH_MAX 256

// class that can search for a string in list of
// files, and give status while its going on, and 
// dump results into a list.
class grep_engine
{
 private:
  wxString  m_search;      ///< the search string
  IdeFileResults *m_output;   ///< pointer ot an output list

 public:
  grep_engine (  IdeFileResults *, const wxString& search_str);
  void grep_file ( const wxString& ); ///< grep a file
};

// a directory search engine that can qualify
// by file extension.
class wxDirTraverserSimp : public wxDirTraverser     
{ 
 private: 
  wxArrayString m_exts; 
  grep_engine * m_grepper; // file searcher

 public: 

  wxDirTraverserSimp(grep_engine* eng, const wxString &exts);
  virtual wxDirTraverseResult OnFile(const wxString& filename);
  virtual wxDirTraverseResult OnDir(const wxString& WXUNUSED(dirname));
  virtual int IsFileQualified(const wxString& filename); // does it have the right .ext 
}; 


class fifdialog : public wxDialog 
{
 private: 
  DECLARE_CLASS (fifdialog )
  DECLARE_EVENT_TABLE()

protected:

 public :
   fifdialog(wxWindow* parent, 
	     wxWindowID id, 
	     const wxString& title, 
	     const wxPoint& pos = wxDefaultPosition, 
	     const wxSize& size = wxDefaultSize, 
	     signed int style = wxDEFAULT_DIALOG_STYLE, 
	     const wxString& name = "dialogBox");

   void OnEnterKeyText(wxCommandEvent& event);
   void OnButton( wxCommandEvent & );
   void OnRadio(wxCommandEvent & );
};

//
// this class maintains a database (text file) containing the list of
// files to be indexed for ctags/cscope
class ApplicationFileDatabase
{
 public:
    enum TagFileCache {
	UnisonFilesCache,
	ApplicationFilesCache,
	AllFilesCache
    };

 private :
  wxString m_databaseFileName; // pathname to the user app files database
  wxTextFile m_databaseFile; // database file
  TagFileCache which;

 public:
  ApplicationFileDatabase ( TagFileCache which );
  void OpenDatabaseFile (); // Add and clear will both open the database file for you, but this is here for completeness
  void ClearSearchFiles();  // clears the database of files to search, leaves the file open
  void AddSearchFile ( const wxString &pathname ); // add a file to the database, leaves the file open
  void CloseDatabaseFile (); // write changes and close the file, unless you do this at the end your changes will not happen
  void GenerateDatabase (); // calling function is responsible for setting the semaphore before call this

  wxString GetFileName();
};



/** cscope_engine 
    125883 cscope engine introduction 9/9/2008 VG
    This class encapsulates the cscope program in order to 
    deliver services to TestTool modules.
**/
class cscope_engine
{
 private :
  wxString m_reffile;  ///< our cscope.out type files pathname 
  wxString m_cscope;   ///< pathname to cscope executable, we use a later version
  wxString m_command;  ///< command string to send to cscope
  wxString m_result;   ///< result line after transforming of file and line formatting
    

 public:
    
    cscope_engine(); ///< The cscope_engine constructor
    ~cscope_engine(); ///< The cscope_engine destructor
	
    // utility methods
    

    /** SetCscopeRefFile
	Sets the path name for the reference file
	@param pathname is the pathname to the created reference file
     **/
    void SetCscopeRefFile ( const wxString &pathname );

    /** SetCscopeProgram 
	Sets the path name for the cscope program, which is
	located in the release.
	@param pathname is the pathname to the cscope program
    **/
    void SetCscopeProgram ( const wxString &pathname );

    /** GenerateCommand
       A utility function to format the command to send to cscope
       based on the mode wanted and the string to evaluate.
       @param mode is a number between 0-11, which are the cscope search modes.
       @param pattern is the string to use in the cscope mode search
       @return returns a formatted string which is executed to perfrom the search action
     **/
    const wxString &GenerateCommand ( int mode, const wxString &pattern );


    // generic text services for crawling thru unison source code
    
    
    /** GetPathForFile
	Gets the path to a raw filename, searching the test program and
	application library and default unison system search paths.
	@param file is the file name to search for. For example myfile.cpp
	@param path is the full pathname to the input filename, this string
	will be empty if the path can not be determined.
	@return returns 0 if the file can not be found, and will return 1 on success.
    **/
    int GetPathForFile ( const wxString &file, wxString &path ); // get the pathname for a file, 0=fail
    
    /** GetPathForFunction 
	Gets the path for the file containing the given function name, searching 
	the test program and application library and default unison system search paths.
	@param file is the function name to search for. 
	@param path is the full pathname to the file containing the input function name, 
	this string will be empty if the function can not be found.
	@return returns 0 if the pathname can not be found, and will return 1 on success.
    **/
    
    int GetPathForFunction ( const wxString &func, wxString &path );// get the pathname for a function, 0=fail
    
    
};

//126092 ctags engine introduction
class ctags_engine
{
 private :
  wxString m_reffile;  // engine ctags.out pathname 
  wxString m_ctags;   // pathname to ctags executable
  wxString m_command;  // commandto send

 public:
  ctags_engine();
  ~ctags_engine();

 
  //  void SetCtagsFiles ( const wxString &pathname ) { db.SetFileName (pathname); };
  void SetCtagsRefFile ( const wxString &pathname );
  void SetCtagsProgram ( const wxString &pathname );

  const wxString &GetCtagsReffile () { return m_reffile; };
  const wxString &GenerateCommand ( );
};

//
// (shift) f1 to contextual help 126465  8-20-09 VG
//
#include <XMLParser.h>
 
class unpakHandler;

class adhoc_db_record
{
 protected :
  // member information
  std::string m_kind;    // member kind ( variable|function|typedef|enumeration|enumvalue )
  std::string m_attr;    // member additional attr
  std::string m_name;    // member name
  std::string m_type;    // member type
  std::string m_ancfile; // member anchorfile
  std::string m_anchor;  // member anchor
  std::string m_args;    // member arguments
 public :
  adhoc_db_record ();
  ~adhoc_db_record ();
  adhoc_db_record ( const adhoc_db_record & ); // copy constructor
  const adhoc_db_record& operator= (const adhoc_db_record &); // assign operator 
  void set_name ( const std::string &str ) { m_name = str; }
  void set_type ( const std::string &str ) { m_type = str; }
  void append_type ( const std::string &str ) { m_type.append (str); }
  void set_kind ( const std::string &str ) { m_kind = str; }
  void set_attr ( const std::string &str ) { m_attr = str; }
  void set_afile ( const std::string &str ) { m_ancfile = str; }
  void set_anchor ( const std::string &str ) { m_anchor = str; }
  void set_args ( const std::string &str ) { m_args = str; }
  void append_args ( const std::string &str ) { m_args.append (str); }
  const std::string &get_name () { return m_name; }
  const std::string &get_type () { return m_type; }
  const std::string &get_kind () { return m_kind; }
  const std::string &get_attr () { return m_attr; }
  const std::string &get_afile () { return m_ancfile; }
  const std::string &get_anchor () { return m_anchor; }
  const std::string &get_args () { return m_args; }
  void get_link ( std::string &linkname ) {  linkname = m_ancfile +"#" + m_anchor; }
  void ToText(std::string &str); 
};

class adhoc_db_compound
{
 protected :
  //compound information -- context ?
  std::string m_name;       // name
  std::string m_kind;       // kind ( group|class|struct|file? )
  std::string m_file;       // filename
  std::string m_class;      // class name
  adhoc_db_record m_member; // member information
 public :
  adhoc_db_compound();
  adhoc_db_compound( const adhoc_db_compound & );
  ~adhoc_db_compound();
  const adhoc_db_compound& operator= (const adhoc_db_compound &); // assign operator 

  void set_name ( const std::string &str ) { m_name = str; }
  void set_kind ( const std::string &str ) { m_kind = str; }
  void set_file ( const std::string &str ) { m_file = str; }
  void set_class ( const std::string &str ) { m_class = str; }
  // forward
  void set_mname ( const std::string &str ) { m_member.set_name(str); }
  void set_mtype ( const std::string &str ) {  m_member.set_type(str); }
  void append_mtype ( const std::string &str ) {  m_member.append_type(str); }
  void set_mkind ( const std::string &str ) { m_member.set_kind(str); }
  void set_mattr ( const std::string &str ) { m_member.set_attr(str); }
  void set_mafile ( const std::string &str ) { m_member.set_afile(str); }
  void set_manchor ( const std::string &str ) { m_member.set_anchor(str); }
  void set_margs ( const std::string &str ) { m_member.set_args(str); }  
  void append_margs ( const std::string &str ) { m_member.append_args(str); }  
  const std::string &get_name() { return m_name; }
  const std::string &get_kind() { return m_kind; }
  const std::string &get_file() { return m_file; }
  const std::string &get_class() { return m_class; }
  const std::string &get_token() { return m_member.get_name(); }
  void get_link( std::string &linkname ) {  m_member.get_link(linkname); }
  void ToText(std::string &str); 
};


/* C++ --list-kinds (ctags)  */
/*     c  classes */
/*     d  macro definitions */
/*     e  enumerators (values inside an enumeration) */
/*     f  function definitions */
/*     g  enumeration names */
/*     l  local variables [off] */
/*     m  class, struct, and union members */
/*     n  namespaces */
/*     p  function prototypes [off] */
/*     s  structure names */
/*     t  typedefs */
/*     u  union names */
/*     v  variable definitions */
/*     x  external and forward variable declarations [off] */

#define AVAR  'v' //variable
#define AFUNC 'f' //function
#define ATDEF 't' //typedef
#define ANENM 'g' //enumeration
#define ANEVL 'e' //enumvalue
#define AGRP  'n' //group (namespace?)
#define ACLS  'c' //class
#define ASTR  's' //struct
#define AFIL  'F' //file
#define AUKN  '?' //file
 

// this is the doxygen tag reading engine
// for spr 126465
class doxy_engine 
{
 protected :
  unpakHandler *m_handler;     // xml parser handler
  std::string m_filename;     // database filename
  std::vector <adhoc_db_compound> m_records; // database 
  
 public:
  doxy_engine( const std::string &filename );
  virtual ~doxy_engine();
  virtual int Init(); // follows the herd for initing
  int FromXml ( const std::string & ); // read xmlfile
  virtual void add_record ( adhoc_db_compound *rec ); // add a record to the database
  virtual void output_records(); // dump the database
  int FindMyString ( const std::string &str, char guess, const std::string &context, std::string &link );
  char WhatIsIt ( const std::string &, const std::string &, const std::string &, 
		  const std::string &, const std::string & ); //determine what a token is based on context.
  int unalias_uwords ( const std::string &, std::string & );  // to unalias UTL_XXX to XXX
  int unalias_uwords2 ( const std::string &, std::string & );  // to unalias UTL::UTL_XXX to XXX   
};

// production handler
class unpakHandler : public XMLEvtHandler 
{
 protected :
  doxy_engine *m_contents;
  std::string m_element;
  XML_Parser *m_parser;
  int hcount; // heirarcy count 
  adhoc_db_compound *working_record; // for database filling
 public:
  unpakHandler( doxy_engine *proj );
  virtual ~unpakHandler();
  virtual void SetParser ( XML_Parser *prs );
  virtual XML_Parser *GetParser();
  virtual void OnStartElement(const XML_Char* name, const XML_Char** attrs);
  virtual void OnEndElement(const XML_Char* name);
  virtual void OnCharacterData(const XML_Char* data, int len);
  virtual void SetElement( const char * );
  virtual const std::string &GetElement() const;
};







//=================================================================
//
// scope'n'ator - a module that decomposes the users source
// code to determine the type of elements in the function,
// if it is a variable, what its type is, and if it is in scope.
// It also maps scopes in a given function.
//=================================================================




// main access point for file/buffer information
class StcLineMap
{
 protected :
  int m_line_number;    // the line number
  int m_start_pos;      // starting character position for this line
  int m_scope_handle;   // scope handle that is in effect
  int m_function_index; // function index that is in effect

 public:
  StcLineMap( int num, int pos=0, int scope=-1, int func=-1 );
  ~StcLineMap();
  
};


class StcVariable
{
 protected:
  wxString m_varname; // name of the variable
  wxString m_vartype; // name of the type of the variable
  wxString m_pathname;  // full name of the file the var is defined in
  wxString m_function;  // if local, name of the function
  int m_def_pos;  // the position in the file of the definition
  int m_def_line; // the line in the file of the definition
  int m_def_scope; // the scope handle of the definition
  int m_token_number; // its token number in the file tokens
  void *m_data_handle;  // the handle to the unison variable
 
 public:
  StcVariable( const wxString &name, const wxString &func, const wxString &path, int pos, int line, int scope );
  virtual ~StcVariable();
};

// a class that identifies a scope range in a  function, 
// so a target line number(position) can be categorized
class StcScopeRange
{
 protected:
  int m_handle; // a handle for this range
  int m_start_pos;  // the position in the file of the open brace
  int m_start_line; // the line in the file of the open brace
  int m_end_pos;  // the position in the file of the close brace
  int m_end_line; // the line in the file of the close brace
  int m_depth;    // how deep in the scope is
  int m_parent_scope; // an indicator of hierachy
  std::vector <StcScopeRange*> m_children; // child scopes 
 public :
  StcScopeRange( int handle, int pos, int line );
  virtual ~StcScopeRange();
};

// a container for a specific function, which maps the
// scope ranges and the variables and input arguments 
class StcFunction 
{
 protected:
  wxString m_funcname; // name of the target function
  wxString m_pathname;  // full name of the file the function resides in
  int m_start_pos;  // the position in the file of the function
  int m_start_line; // the line in the file of the function
  int m_end_pos;  // the end position of the functions close brace
  int m_end_line; // the end line of the functions close brace 
  int m_def_scope; // the scope handle of the definition
  std::vector <StcVariable*> m_locals;  // array of local variables, input args
  std::vector <StcVariable*> m_args;  // array of input arg variables 
  StcVariable* m_return;  // function return type
  
 public :
  StcFunction(const wxString &name, const wxString &path, int, int, int, int, int );
  virtual ~StcFunction();

};


// database for the tracking of variables and scopes while the 
// test program is being debugged and stopping at breakpoints.
class StcFileInfo
{
 protected:
  std::vector <StcVariable*> m_globals;  // array of global variables
  std::vector <StcFunction*> m_functions;  // array of functions encountered
  std::vector <StcScopeRange*> m_scopes;  // array of scopes in the function
  std::vector <StcLineMap *> m_lines; // array of starting positions for lines
  wxArrayString m_tokens;  
  std::vector <int> m_tokpos;
  wxString m_file;

 public :
  StcFileInfo();
  virtual ~StcFileInfo();
  
};

namespace EnumLookup
{
    std::set<std::string> GetEnumList(const std::string& enumType);
    void AddTypedef(const std::string& alias, const std::string& namespaceStr, const std::string& target);
    // value has namespace built in (if there is one)
    void AddEnum (const std::string& enumType, const std::string& value);
    void Clear();
};

#endif // IDETAGS_H 
