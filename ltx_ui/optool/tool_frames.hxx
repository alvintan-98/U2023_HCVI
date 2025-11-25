//
// Copyright (C) LTX 1998 ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: tool_frames.hxx
// Created: Jul 13, 1998
// Description:
//   spreadsheet display for EVX datalog
//   spread sheet for opvars
//
#ifndef TOOL_FRAMES_HXX
#define TOOL_FRAMES_HXX

#include <stdio.h>

#ifndef __stdlib_h
#include <stdlib.h>
#endif

#ifndef __string_h
#include <string.h>
#endif

#ifndef _strings_h
#include <strings.h>
#endif

#ifndef __math_h
#include <math.h>
#endif

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/TextF.h>
#include <Xm/PushB.h>
#include <Xm/DrawnB.h>
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <Xm/CutPaste.h>

#include  <X11/Xutil.h>
#include  <math.h>
#include  <malloc.h>
#include "xclasslib/multimenu.hxx"
#include <Xm/ToggleB.h>
#include <Xm/CascadeBG.h>
#include <Xm/RowColumn.h>
#include <Xm/Separator.h>
#include <Xm/CascadeB.h>
#include "xclasslib/spreadsheet.hxx"
#include "xclasslib/x_utility.hxx"
#include <Xm/SelectioB.h>
///#include "xclasslib/LTXrtTable.hxx"

#include "include/slist.hxx"
#include "include/button_box.hxx"
#include "evxa/ProgramControl.hxx"
#include <optool.hxx>

void evm_ProcessTraversal( Widget widget, XmTraversalDirection );// code lives in ss_datalog.cxx
void load_spreadsheets(); // for program load in ss_opvars.cxx
void unload_spreadsheets(); // for  program unload in ss_opvars.cxx
void change_spreadsheets ( int engr_prod ); // in ss_opvars.cxx
void show_datalog_box();   // in ss_datalog.cxx
void release_memory_for_datalog_box(); // in ss_datalog.cxx
void unload_datalog_box();
void dlogsetup_loadstatus();
void show_variables_box(); // in ss_opvar.cxx
void create_support_objects(Widget seed_widget);// code lives in ss_streams.cxx

extern Gcm* gcm; // shared object, all spreadsheets get this
// same pointer, it is defined in ss_streams.cxx
extern ProgramControl* program; // assume it is initialized.

// Table of contents ?

#define OPVAR_PROD_MODE   0  // production mode
#define OPVAR_ENG_MODE    1  // engineering mode
#define OPVAR_NOPROG_MODE 2  // no program loaded mode-ish

#define DSS_ROWS           10

#define DSS_COLS           3

#define RO_COLOR           6
#define MAX_DATALOG_NUMBER 10
#define DL_EXP_COL         0
#define DL_IMM_COL         1
#define DL_BUFF_COL        2

#define USER_NOCHG   0x00 // user changed value flags...
#define USER_EXPR    0x01 // changed expr
#define USER_IMM     0x02 // changed immediate
#define USER_BUFFER  0x04 // changed buffered

#define XTRA_NOCHG  0x00
#define XTRA_DLOGON 0x01
#define XTRA_DSTATE 0x02
#define XTRA_SFREQ  0x04
#define XTRA_FCOUNT 0x08
#define XTRA_BFAIL  0x10
#define XTRA_AFAIL  0x20
#define XTRA_EXTON 0x40

// derived bgo, the "cell" in the datalog spreadsheet
class ssBgo : public bgo_frame
{
  public :
  ssBgo(COORD *system, Gcm *GCm) : bgo_frame(system, GCm)
    {
      setType(BGO_FRAME_TYPE + 1);
      setFont(GCM_FONT_1);
    }
  ~ssBgo() { };
  void display(int x_entry, int y_entry);   // display actual object
  void resetSafe();
};

// another derived bgo, using the default fontlist 3-1-05 VG
class opBgo : public bgo_frame
{    
protected:
  XmFontList ifontlist;  // for new style bgo

public : 
  
  opBgo( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  ) 
    {                                      
      setType ( 1211 ); 
      setFont ( 1 );
      setColors( 4,6 ) ; // CELL_TEXT_COLOR, BG_COLOR 
    }    

  opBgo( COORD *system, Gcm *GCm, XmFontList flx );
  
  ~opBgo() 
    { 
    };
  
  void display ( int x_entry, int y_entry );   // display actual object 
  void resetSafe();
  void set_fontlist ( XmFontList ); 
};

void assign_widgets ( Widget dwin, Widget frame, Widget omb, Widget exton );

#define ROW_EXTRA 20
#define OPVAR_COLS 4
#define OPVAR_PARAM  -1
#define OPVAR_CONTENT 0
#define OPVAR_DIRECT  1
#define OPVAR_UMODE   2
#define OPVAR_COMMENT 3

#define USER_STRING    "Production" // 0 state string
#define ENGR_STRING    "Engineering"   // 1 state string
#define DIRECTION_IN   "Input"      // 0 state string
#define DIRECTION_OUT  "Output"     // 1 state string

class opvar_row // has some of the cache-user priority built into it
{ // where the os can not fill data where the user has changed it.
private:
  int display_mode; // current expression display mode
  OpVarStruct internal_ov; // 10-01-98 VG
public:
  opvar_row();
  ~opvar_row();
  void set_parameter( const char *str );
  void set_comment( const char *str );
  void set_expr_expr( const char *str );
  void set_direction ( const char *str );
  void set_user_mode ( const char *str );
  char *get_content( int dmode );
  char *get_parameter();
  char *get_comment();
  char *get_expr_expr();
  const char *get_user_mode();
  const char *get_direction();
  int iget_user_mode();
  int iget_direction();
  int get_display();
  void set_display_mode ( int value );
  void reset_row(); // clears strings, flags for row reuse.
  void set_opvar ( OpVarStruct *ext_ov );
  void DebugDump();
};

class opvar_cache : public pointer_base // the persistant and
{                             // semi-intellegent data source
private :
  int expr_display;
  int engr_mode;
protected :
  opvar_row *alloc_row ();  // row creation
  void dealloc_row ( int at_index );
public:
  opvar_cache();
  ~opvar_cache();
  void user_edit ( int row, int col, const char *str ); // user edits some cell.
  void user_apply_ok(); // user wants to transfer to OS
  void user_map(); // initialize cache with os data.
  const char *get_string ( int row, int col, int display_mode ); // spreadsheet gets data
  void set_expr_display ( int value ); // filters down the current expr display mode
  char *get_expr_string ( int row ); // for command line usage, always shows expr string.
  void set_engr_mode ( int value ); // tell if we are in engr or prod mode
  int get_row_umode(int row);
  void init_row ( int row,  OpVarStruct *row_ov ); // cached data
  void remove_row( int this_row );
};

class opvar_frame : public matrix_frame  // the spreadsheet object
{
protected:
  Widget framework;   // form widget to contain them all
  Widget opvarWindow;  // scrolled window container
  Widget vScroll, hScroll, dArea, cmdline, eDisplay; // spreadsheet contents
  evm_multimenu *menus;  // m3 popup menus
  int engr_mode;   // prod or eng mode
  opvar_cache opvarcache; // "dual port" persistant datasource
  char *paste_buff; // 10-5-98 VG
  int program_state; // 0=prod, 1=eng, 2=noprog
  XmFontList wfontlist;  // for fontlist bgo
public:
  opvar_frame(Gcm *lgcm, Widget da, Widget vsb, Widget hsb,
              Widget cmd, Widget omb, Widget win, Widget frame );
  ~opvar_frame();
  // for "internal" use, if you need a different looking cell.
  bgo_frame* userCreateBgo();
  Widget getVsb() { return vScroll; }
  Widget getHsb() { return hScroll; }
  Widget getDa()  { return dArea; }
  Widget getWin() { return opvarWindow; }
  Widget getCmd() { return cmdline; }
  Widget getOmb() { return eDisplay; }
  Widget getFrame() { return framework; }
  Gcm *get_gcm() { return (local_gcm); }
  iCOORD *get_coord() { return (local_coord); }
  evm_multimenu *get_menu() { return menus; }
  bgo_frame* get_frame_bgo(int row, int col); // get a bgo in the frame

  // static callbacks to attach to motif widgets
  static void scroll_vert(Widget, XtPointer, XmScrollBarCallbackStruct*);
  static void scroll_horz(Widget, XtPointer, XmScrollBarCallbackStruct*);
  static void change_display(Widget, XtPointer, XtPointer); // expr display
  static void change_text(Widget, XtPointer, XtPointer); // command line
  static void x_events(Widget, XtPointer, XEvent*);
  static void do_spreadsheet_map(Widget, XtPointer pointer, XtPointer);
  static void do_spreadsheet_apply(Widget, XtPointer pointer, XtPointer);
  static void do_spreadsheet_ok(Widget, XtPointer pointer, XtPointer);
  static void do_param_menu(Widget, XtPointer, XtPointer);
  static void do_content_menu(Widget, XtPointer, XtPointer);
  static void do_direction_menu(Widget, XtPointer, XtPointer);
  static void do_umode_menu(Widget, XtPointer, XtPointer);
  static void do_comment_menu(Widget, XtPointer, XtPointer);

  // association and mapping of datasource information to the screen.
  void simpleConnect();
  void configure_bgo(bgo_frame *bgox);
  void setExprDisplay ( int display_mode );
  void setEngr ( int value ); // engr or production mode

  // the preferred way of extracting application
  // specific data type into string form for display.
  const char *get_string(int row, int col, int display_mode );
  const char *get_command_line(int row, int col );
  void set_string(int row, int col, const char *string );
  void map_opvar();
  void apply_opvar();
  int displayable();
  void insert_row ( int this_row ); // 10-5-98 VG
  void delete_row ( int this_row ); // 10-5-98 VG
  void set_paste ( const char *value ); // 10-5-98 VG
  const char *get_paste(); // 10-5-98 VG
  void program_loaded( int prog_mode ); // eng or prod, noprogram...
  void program_unloaded();
  int get_program_state() { return program_state; }
  int get_row_mode ( int this_row );  // is row tagged prod/eng
  void reget_opvar_data(); //LTXun04535
  //upgrades 3-2-05 VG
  int selectNextCell( int do_update = True ); // performs function to move the selected cell
  int get_editable ( int row, int col ); // is row/cell RO?
};



#define COL_M1 -1
#define COL_0   0
#define ROW_M1 -1 
#define ROW_0   0
#define SITE_1  1 

#define NUM_CLIENTS 128
#define NUM_DLS 10
#define NUM_DL_ROWS 50 // PAR - TBD, this should not be a static value

// flags for strings
#define EVM_FLAG_NONE  'N'  // nothing has touched the cache string yet.
#define EVM_FLAG_USER  'U'  // the user has changed the string
#define EVM_FLAG_DLOG  'D'  // the system datalog has provided this string, user can override it
#define EVM_FLAG_EVXIO 'E'  // an evxio client has provided this string, user can override it

class column_datalog
{
protected:
  std::vector<std::string> v_strings, e_strings;
  std::vector<char> flags;
  int dlog_num;                 // which dlogN we represent
  int num_dl_attributes;
  
  const char *get_str ( int row, int dmode = 0 ); // return string for the row
   
public:
  column_datalog();
  ~column_datalog();

  void change_string ( int, char * ); // user enters a new value, flags is set, the string is cached.
  std::string getDataLogMethodName(); // gets the datalog method name for this row.
  void set_string ( int, const char *, int ); // the system sets the string without setting the flag
  void set_flag ( int, char );        // flag control for the rows
  void set_dlog_num ( int );          // which dlogN it is.
  const char *get_string ( int row, int dmode = 0 ); // return string for the row
  char get_flag ( int );              // get the flag state for the row
  int get_dlog_num ();                // returns which dlogN it is.
  int get_mode_column ();
  void clear_flags();                 // clears all the flags, resets all strings back to NULL.
  void apply_changes();               // walks all the rows and sends the changed values on to evxio
  int has_change();                   // returns true if any data in this column has changed.
  const char* get_socketpath();       // access non-visible data
  void set_num_dl_attributes(int value);
  int get_num_dl_attributes() const { return num_dl_attributes; }
  int get_num_rows() const;

  bool unload( int the_dlog_row );
};

struct evxio_client_proxy     // used to keep track of clients
{ 
  char *name;                 // name of the client
  EV_IO_TYPE iot;             // type of client
  EV_IO_FLUSH iof;            // flush type
  unsigned int streams;  // which sources are hooked up
  char *other;                // socketpath, etc.
  int status;                 // information about when it was aquired.
}; 
  
#define EVM_REMOTE_CLIENTS 0
#define EVM_LOCAL_CLIENTS  1
#define EVM_REMOVE_CLIENTS 2


class datalog_frame : public matrix_frame  
{
protected :  
  int max_num_dl_attributes;
  column_datalog dlogs[NUM_DLS];          // fixed array of dlog0..dlog9
  evxio_client_proxy remote[NUM_CLIENTS]; // system view of clients (TestheadConnection)
  evxio_client_proxy local[NUM_CLIENTS];  // pre OK/Apply view of user selected clients
  evxio_client_proxy remove[NUM_CLIENTS]; // clients we dont need access to anymore

  Widget vScroll;    // id of vert scrollbar widget
  Widget hScroll;    // id of horizontal scrollbar widget
  Widget dArea;      // id of drawing area widget
  Widget cmdline;    // id of command line widget
  Widget eDisplay;   // id of V/E OMB widget
  evm_multimenu *menu_control; // popup menu object
  XmFontList wfontlist;  // for fontlist bgo

  Widget ssDlogFunc;       // widget for datalog method dialog box
  Widget PrinterDialog;    // widget for printer dialog box
  Widget DataviewerDialog; // widget for dataviewer dialog box
  SList* dlogfunc_slist;   // internal list in datalog method dialog box
  SList* printer_slist;    // internal list in printer dialog box 
  SList* dataviewer_slist; // internal list in dataviewer dialog box 

  int NumPrinters;
  int NumDataviewers;
  char** PrinterList;
  char** DataviewerList;
  
  void UpdateClientList();  // on map, copies system client list into a cache
  void CommitToggleButtons(); // checks for changes and passes on changed values to the system
  Boolean CommitChangedValues(); // looks for changes in the spreadsheet, and effects them.

  void FillDefaultValues(int); // installs default values when a new dlog method is created
  void post_dialog(EV_IO_TYPE, datalog_frame*, XEvent*); // for printer/file/io/dvs
  void DlogMethodsDialog(); // spawns a dialog to select a datalog method in a column
  void AddNewDataviewer(datalog_frame*, XEvent*); // adds the name of a new dv into a column
  int MakePrinterList(int col); // collects printer names from the OS
  int MakeDataviewerList();  // collects existing DV names from ...  
  char *GetDefaultDataViewer();  // returns the (assumed) name of the default dataviewer  
  void AddDefaultDataviewer();  // adds the name of the default dv into a column 
  
  static void Printer_ok_callback(Widget, datalog_frame*, XtPointer);
  static void Printer_cancel_callback(Widget, XtPointer, XtPointer);
  static void Printer_selected(char *, void*);
  static void Dataviewer_ok_callback(Widget, datalog_frame*, XtPointer);
  static void Dataviewer_selected(char *, void*);
  
public :
  datalog_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd, Widget omb ); // constructor
  virtual ~datalog_frame();  // destructor
  Widget getHsb() { return hScroll; }  // return spreadsheet horiz sb widget
  Widget getVsb() { return vScroll; }  // return spreadsheet vert sb widget
  Widget getDa() { return dArea; }     // return spreadsheetish widget
  Widget getCmd() { return cmdline; }  // return spreadsheet cmd line widget
  iCOORD *get_coord() { return local_coord; } // return internal coord object
  Gcm *get_gcm() { return local_gcm; } // return internal/extern gcm
  evm_multimenu *get_menu() { return menu_control; } // return internal menu object
  bgo_frame* userCreateBgo();  // factory method for bgos
  void simpleConnect(); // maps datalog data to spreadsheet framework
  int selectNextCell( int do_update = True ); // performs function to move the selected cell
  void setWindowExtents ( int width, int height, int update_on_shrink = True ); // message for screen size changed
  void clearWindow(); // clears the sreadsheet drawing area
  void init_menus(); // initialize the multimenu for the different columns
  int DragStart ( int xpos, int ypos, int modifier_key );  // drag and drop
  void DropSiteUpdate ( int xpos, int ypos, int modifier_key );
  void DragCancel();
  const char *get_object_string( int row, int col, int display_mode, int site ); // datalog to ss
  void set_object_string( int row, int col, const char *str ); // ss to datalog
  int get_editable ( int row, int col ); // is cell read only or editable
  int get_num_rows() const;

  static void scroll_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ); // internal ss method
  static void scroll_horz( Widget, XtPointer, XmScrollBarCallbackStruct * ); // internal ss method
  static void x_events ( Widget , XtPointer, XEvent * );  // internal ss x event handler
  static void change_display(Widget, XtPointer, XtPointer); // internal ss expr display
  static void change_text(Widget, XtPointer, XtPointer); // internal ss command line
  static void do_printer_dest_menu(Widget, XtPointer, XtPointer); // printer menu callback
  static void do_dv_dest_menu(Widget, XtPointer, XtPointer); // dv menu callback
  static void do_socket_dest_menu(Widget, XtPointer, XtPointer); // socket menu callback
  static void do_format_menu(Widget, XtPointer, XtPointer); // dlog format/method menu callback
  static void do_mode_menu(Widget, XtPointer, XtPointer); // mode menu callback
  static void do_type_menu(Widget widget, XtPointer client, XtPointer); // type menu callback
  static void do_enable_menu(Widget, XtPointer, XtPointer); // enable menu callback
  static void do_file_freq_menu(Widget, XtPointer, XtPointer); // freq menu callback
  static void do_file_dest_menu(Widget, XtPointer, XtPointer); // file menu callback
  static void do_dlog_attribute_menu(Widget widget, XtPointer client, XtPointer); // attribute menu callback
  static void map_callback ( Widget widget, XtPointer client_data, XtPointer data ); // dialog map
  static void do_spreadsheet_ok(Widget,datalog_frame*,XtPointer); // button box ok callback
  static void do_spreadsheet_apply(Widget,datalog_frame*,XtPointer); // button box apply callback
  static void do_spreadsheet_help(Widget,datalog_frame *, XtPointer); // button box help callback
  static void do_spreadsheet_dismiss(Widget, datalog_frame *,XtPointer); // button box dismiss callback

  static void do_options_changed_cb(Widget, datalog_frame *, XtPointer);
  static void do_ChangeDisplay_callback(Widget,datalog_frame*,XtPointer);
  static void Value_changed_callback(Widget, datalog_frame *, XmTextVerifyCallbackStruct*);
  static void do_CmdLine_callback(Widget,datalog_frame*,XtPointer);
  static void Method_ok_callback(Widget, datalog_frame*, XtPointer);
  static void Method_cancel_callback(Widget, XtPointer, XtPointer);
  static void DlogMethod_selected(char *, void*);

  ButtonBox *b_box;                 // button box for the bottom of the  datalog dialog box
  Widget TestSummaryToggle;       // toggle button widget in the datalog dialog
  Widget FuncFailCount;
  Widget ScanFailCount;
  Boolean testsummary_flag;
  Boolean funcfail_flag;
  Boolean scanfail_flag;
  
  void UpdateToggleButtons();  // method which sends toggle state changes back to the system
  Boolean IsPresent(char *,EV_IO_TYPE,int); // is a client listed in the system?
  void Update();
  
  Widget getMethodWidget();
  Widget getPListWidget();
  Widget getDListWidget();
  
  void clear_col_datalog ( int col ); // for user clear of a dlog column
  void set_flush( EV_IO_FLUSH );  // for changing the view of flushing
  void cancel_user_entries(); // action when dismiss is pressed.
  void resync_data(); // used in map callback to resync program data into column_datalog dlogs
  void init_edlog ( int, EV_IO_TYPE, EV_IO_FLUSH, const char*, const char* ); // fills in string cache on map
  void clear_client_list( int ); // clears out a proxy client list
  void add_client_list( int, const char*, EV_IO_TYPE, EV_IO_FLUSH, unsigned int, const char *sok=NULL );
  int seek_client_list( int, const char*, EV_IO_TYPE ); //look for an entry...
  void buttons_sensitive (); // have conditions changed? do button shading
  void unload();  // clear clients and datalog setup on test prog unload.
};



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif
