#ifndef EIM_HXX
#define EIM_HXX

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
struct optionsStruct {
};
extern void show_eim_box();
extern void release_memory_for_eim_box();

void show_datalog_box();   // in ss_datalog.cxx
void release_memory_for_datalog_box(); // in ss_datalog.cxx
void unload_datalog_box();
void dlogsetup_loadstatus();
void show_variables_box(); // in ss_options.cxx
void create_support_objects(Widget seed_widget);// code lives in ss_streams.cxx

extern Gcm* gcm; // shared object, all spreadsheets get this
// same pointer, it is defined in ss_streams.cxx
extern ProgramControl* program; // assume it is initialized.

// Table of contents ?

#define OPTIONS_PROD_MODE   0  // production mode
#define OPTIONS_ENG_MODE    1  // engineering mode
#define OPTIONS_NOPROG_MODE 2  // no program loaded mode-ish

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
class optBgo : public bgo_frame
{
  public :
  optBgo(COORD *system, Gcm *GCm) : bgo_frame(system, GCm)
    {
      setType(BGO_FRAME_TYPE + 1);
      setFont(GCM_FONT_1);
    }
  ~optBgo() { };
  void display(int x_entry, int y_entry);   // display actual object
  void resetSafe();
};

// another derived bgo, using the default fontlist 3-1-05 VG
class optionBgo : public bgo_frame
{    
protected:
  XmFontList ifontlist;  // for new style bgo

public : 
  
  optionBgo( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  ) 
    {                                      
      setType ( 1211 ); 
      setFont ( 1 );
      setColors( 4,6 ) ; // CELL_TEXT_COLOR, BG_COLOR 
    }    

  optionBgo( COORD *system, Gcm *GCm, XmFontList flx );
  
  ~optionBgo() 
    { 
    };
  
  void display ( int x_entry, int y_entry );   // display actual object 
  void resetSafe();
  void set_fontlist ( XmFontList ); 
};

//void assign_widgets ( Widget dwin, Widget frame, Widget exton );

#define ROW_EXTRA 20
#define OPTIONS_COLS 2
#define OPTIONS_FIELD  0
#define OPTIONS_VALUE 1

#define USER_STRING    "Production" // 0 state string
#define ENGR_STRING    "Engineering"   // 1 state string

class options_row // has some of the cache-user priority built into it
{ // where the os can not fill data where the user has changed it.
private:
  std::string field;
  std::string value;
public:
  options_row() {};
  options_row (std::string fieldArg, std::string valueArg) { set_options (fieldArg, valueArg); };
  void set_field( std::string field_arg) { field = field_arg; };
  void set_value(std::string value_arg) { value = value_arg; };
  std::string get_value() { return value; };
  std::string get_field() { return field; };
  void reset_row() { field.clear(); value.clear(); }; // clears strings, flags for row reuse.
  void set_options (std::string field_arg, std::string value_arg) { field = field_arg; value = value_arg; };
  void DebugDump();
};

class options_cache  // the persistant and
{                    // semi-intellegent data source
private :
  std::string equipment_name;
  std::vector<options_row> cache;
public:
  options_cache() {};
  options_cache(std::string equipment_name_arg) { equipment_name = equipment_name_arg; };
  void set_equipment_name (std::string equipment_name_arg) { equipment_name = equipment_name_arg; };
  std::string get_equipment_name() { return equipment_name; };
  void init() { cache.clear();  }
  void user_edit ( int row, int col, std::string ); // user edits some cell.
  void user_apply_ok(); // user wants to transfer to OS
  void user_map(); // initialize cache with os data.
  std::string get_string ( int row, int col ); // spreadsheet gets data
  void insert_row ( int row ) { cache.insert (cache.begin() + row, options_row()); };
  void remove_row( int this_row ) { cache.erase (cache.begin() + this_row); };
  int get_num_rows() { return cache.size(); };
};

class options_frame : public matrix_frame  // the spreadsheet object
{
protected:
  Widget framework;   // form widget to contain them all
  Widget optionsWindow;  // scrolled window container
  Widget vScroll, dArea, cmdline, eDisplay; // spreadsheet contents
  evm_multimenu *menus;  // m3 popup menus
  int engr_mode;   // prod or eng mode
  options_cache optionscache; // "dual port" persistant datasource
  std::string paste_buff; // 10-5-98 VG
  int program_state; // 0=prod, 1=eng, 2=noprog
  XmFontList wfontlist;  // for fontlist bgo
public:
  options_frame(Gcm *lgcm, Widget da, Widget vsb,
              Widget cmd, Widget win, Widget frame );
  ~options_frame();
  // for "internal" use, if you need a different looking cell.
  bgo_frame* userCreateBgo();
  Widget getVsb() { return vScroll; }
  Widget getDa()  { return dArea; }
  Widget getWin() { return optionsWindow; }
  Widget getCmd() { return cmdline; }
  Widget getFrame() { return framework; }
  Gcm *get_gcm() { return (local_gcm); }
  iCOORD *get_coord() { return (local_coord); }
  evm_multimenu *get_menu() { return menus; }
  bgo_frame* get_frame_bgo(int row, int col); // get a bgo in the frame

  // static callbacks to attach to motif widgets
  static void scroll_vert(Widget, XtPointer, XmScrollBarCallbackStruct*);
  static void change_text(Widget, XtPointer, XtPointer); // command line
  static void x_events(Widget, XtPointer, XEvent*);
  static void do_spreadsheet_map(Widget, XtPointer pointer, XtPointer);
  static void do_spreadsheet_apply(Widget, XtPointer pointer, XtPointer);
  static void do_spreadsheet_ok(Widget, XtPointer pointer, XtPointer);
  static void do_param_menu(Widget, XtPointer, XtPointer);
  static void do_value_menu(Widget, XtPointer, XtPointer);

  // association and mapping of datasource information to the screen.
  void simpleConnect();
  void configure_bgo(bgo_frame *bgox);
  void setEngr ( int value ); // engr or production mode

  // the preferred way of extracting application
  // specific data type into string form for display.
  std::string get_string(int row, int col );
  std::string get_command_line(int row, int col );
  void set_string(int row, int col, std::string );
  void map_options();
  void apply_options();
  int displayable();
  void insert_row ( int this_row ); // 10-5-98 VG
  void delete_row ( int this_row ); // 10-5-98 VG
  void set_paste ( std::string value ); // 10-5-98 VG
  std::string get_paste(); // 10-5-98 VG
  void clear_paste(); // 10-5-98 VG
  int get_program_state() { return program_state; }
  void reget_options_data(); //LTXun04535
  //upgrades 3-2-05 VG
  int selectNextCell( int do_update = True ); // performs function to move the selected cell
  int get_editable ( int row, int col ); // is row/cell RO?
  void set_command (std::string value);
};
//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

