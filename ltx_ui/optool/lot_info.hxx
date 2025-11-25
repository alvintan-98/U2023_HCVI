#ifndef LOT_INFO_HXX
#define LOT_INFO_HXX

#include "evxa/EVX_Types.hxx"

extern void show_lot_info_box();
extern void init_lot_info_table();
extern void update_lot_info_status();
extern void update_lot_info_status(EVX_LOTINFO_TYPE, const char *);
extern void update_lot_device();


#ifndef TOOL_FRAMES_HXX
#include <tool_frames.hxx>
#endif


//============================================================
// classes for re-engineered lotinfo spreadsheet 3-1-05 VG
//============================================================

// EVX_LOTINFO_TYPE type conversions
//============================================================
const char *get_evxli_name (EVX_LOTINFO_TYPE);
const char *get_evxli_nice_name (EVX_LOTINFO_TYPE);
const char *get_evxli_type(EVX_LOTINFO_TYPE);
EVX_LOTINFO_TYPE get_evxli_typename ( const char* );
int is_evxli_typename ( const char* );

// lotinfo data row
// this class contains the data for a row in the 
// lotinfo dialog box and has some behaviors for doing
// row-centric actions.
//============================================================
class lotinfo_row 
{
protected:
  EVX_LOTINFO_TYPE lotinfotype; // persistant data for row lot info type
  char *contents;               // persistant string for lot info data
  char *restore_contents;       // persistant string for lot info restore data
  int user_changed;             // flag to indicate the user changed this data
public:
  lotinfo_row();                // constructor
  ~lotinfo_row();               // destructor
  void set_systemvalue( EVX_LOTINFO_TYPE ); // set the row lot info type
  void set_contents( const char*, int backup=0 ); // set the contents, optional tag that the user changed it.
  void set_restore( const char* ); // set the value used for restore, in the case of a clear
  EVX_LOTINFO_TYPE get_systemvalue_type(); // return row lot info type
  const char* get_systemvalue(); // return system value label
  const char* get_type();        // return type label
  const char* get_contents();    // return current contents
  const char* get_restore();     // return restore value
  int is_readonly();             // is this row taggged as readonly?
  void clear();                  // do a clear on this row.
  void restore();                // do a restore on this row
  int apply();                   // do apply action, clean up stuff. returns changed state
  int changed();                 // return value to see if user changed the contents.
};     


// lotinfo container object
// this class is an auto-expanding array of lotinfo_rows.
// it handles all of the composition behaviors, and does
// many of the lotinfo functions.
//============================================================
class lotinfo_proxy : public pointer_base
{
protected :
  lotinfo_row *alloc_node();
  void dealloc_node ( int at_index );
  int did_apply, did_clear; // button state tracking  
public:
  lotinfo_proxy();              // constructor
  ~lotinfo_proxy();             // destuctor
  void Zap();                   // clear list nodes
  void set ( int row, int col, const char *string ); // user edit service
  const char *get ( int row, int col ); // general data retreival
  int num_rows();               // number of items in the list
  void add_row ( const char *, const char * );  // a system edit service
  void change_contents ( EVX_LOTINFO_TYPE, const char * ); // a system edit service
  int is_row_readonly ( int );  // is this row read only ?
  EVX_LOTINFO_TYPE row_type ( int ); // return row type  
  int is_changed();             // has the user editted any rows
  int is_clear();               // has the user cleared
  void DebugDump();             // for debugging
  void clear_action();          // clear all editable values via buttonbox
  void restore_action();        // restore all editable values via buttonbox
  void apply_action();          // apply all user changed values via buttonbox
  void update_action();         // get fresh values from program object
  void create_lot_info_table_from_file (const char *); // read in config file.
};


// lotinfo_frame matrix frame 
// this class is the visual display for the lotinfo dialog
// box. it handles all the user interaction, and performs
// some of the functionality for lot info usage.
//============================================================
class lotinfo_frame : public matrix_frame   
{
protected :  
  evm_multimenu *menu_control; // popup menu object
  Widget vScroll;              // id of vertical scrollbar widget
  Widget hScroll;              // id of horizontal scrollbar widget
  Widget dArea;                // id of drawing area widget
  Widget cmdline;              // id of command line widget
  XmFontList wfontlist;        // for new style bgo in optool
  lotinfo_proxy* local_object; // persistant interface object
public :
  lotinfo_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ); // constructor
  virtual ~lotinfo_frame();  // destructor
  Widget getHsb() { return hScroll; }  // return cached objects
  Widget getVsb() { return vScroll; }
  Widget getDa() { return dArea; }
  Widget getCmd() { return cmdline; }
  iCOORD *get_coord() { return local_coord; }
  Gcm *get_gcm() { return local_gcm; }
  evm_multimenu *get_menu() { return menu_control; }
  static void scroll_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ); //frame scroll
  static void scroll_horz( Widget, XtPointer, XmScrollBarCallbackStruct * );
  static void x_events ( Widget , XtPointer, XEvent * ); // x event handler
  static void change_text(Widget, XtPointer, XtPointer); // command line
  static void menu_state ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // status menu  
  static void menu_burn ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // burnin menu
  static void menu_ccp ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data ); // cut copy paste
  static void map_callback ( Widget widget, XtPointer client_data, XtPointer data ); 
  void init_menus(); // initialize the multimenu for the different columns
  bgo_frame* userCreateBgo(); // create our special bgo
  void simpleConnect(); // frame internal method
  void setWindowExtents ( int width, int height, int update_on_shrink = True ); // frame internal method
  void clearWindow(); // frame internal method
  int DragStart ( int xpos, int ypos, int modifier_key );  // drag and drop frame internal method
  void DropSiteUpdate ( int xpos, int ypos, int modifier_key ); // frame internal method
  void DragCancel(); // frame internal method
  int selectNextCell( int do_update = True ); // performs function to move the selected cell
  void do_cut(); // x copy buffer
  void do_copy(); // x copy buffer
  void do_paste(); // x copy buffer  
  const char *get_object_string( int row, int col, int display_mode, int site );
  void set_object_string( int row, int col, const char *str ); // sheet access to container
  void set_object (lotinfo_proxy * );  // container object access
  lotinfo_proxy * get_object();        // container object access
  int get_editable ( int row, int col ); // is row/cell RO?
  EVX_LOTINFO_TYPE get_row_type ( int row ); // what the heck is it?
  int has_change();                // has the user editted anything
  int has_clear();                 // has the user cleared
  void create_lot_info_table_from_file (const char *); // read in config file.
  void fix_scrollbars();       // adjust scrollbars to current conditions
  void change_lotinfo ( EVX_LOTINFO_TYPE, const char* ); // system updates tool 
  void update_lotinfo (); // get new values from program object
};





//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

