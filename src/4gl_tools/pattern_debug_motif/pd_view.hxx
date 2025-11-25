////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2003 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation. Yes, that means you.                                           //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// pattern debug controller -  encapsulates the interactions with the view of the
// data. It's hiding (shhhh) in the view header file because it is closely coupled
// with the view classes.
// pattern debug view - encapsulates the viewing of the data. There are 2 components
// of this: the map or composition of what is to be displayed, and the rendition of
// the data on the screen which is a window over the map. 
//
// 5/14/03 VG

#ifndef PD_VIEW_HXX
#define PD_VIEW_HXX

#define CHTH 15  // capture header text height, should be determined by font height + font descent
#define SEG_0 -1  // hack it, hard code it for now. -1 means seek ref OR 1st seg.
#define SEGP0_COLOR 16 // pattern G_PSEG0 defined in tool_globals.hxx
#define SEGW0_COLOR 22 // pattern G_WSEG0 defined in tool_globals.hxx
#define FIRST_SEG 0 // for a safe seg number to use in a multiseg env.

#define PCHAR_CAPTURE_HEIGHT 7  // capture view character height  SPR 135236 MEM 01/14/2013

#define PCHAR_HEIGHT 16  // pattern view character width/height
#define PCHAR_WIDTH  10  // 9

// basic colors used
#define RO_COLOR       BGO_20
#define SELECT_COLOR   BGO_19
#define TEXT_COLOR     BGO_FG 
#define BORDER_COLOR   BGO_BG

// how to update split frames
#define UPDATE_ONLY  0x1
#define DRAW_ONLY    0x2
#define UPDATE_DRAW  UPDATE_ONLY | DRAW_ONLY
#define RELOAD_OBJ   0x4
#define LOCK_N_LOAD  UPDATE_ONLY | DRAW_ONLY | RELOAD_OBJ

#define HAS_CTRL 0x01 // keep track of keyboard states
#define HAS_SHFT 0x02 // keep track of keyboard states
#define HAS_ALT  0x04 // keep track of keyboard states
#define HAS_META 0x08 // keep track of keyboard states

#define PDFACTORY_PATTERN  10  // 121194
#define PDFACTORY_VECTOR    6

#define PDORIENT_PATTERN  10
#define PDORIENT_VECTOR   20  // add vector display 121194
#define PDORIENT_CAPTURE  30
 
#define VCW_CONTAINER 1  // a view's widgets
#define VCW_DRAW      2
#define VCW_FLIP      3 
#define VCW_LOCK1     4
#define VCW_SB1       5 
#define VCW_z1        6
#define VCW_Z1        7
#define VCW_WC1       8
#define VCW_LOCK2     9
#define VCW_SB2      10
#define VCW_z2       11
#define VCW_Z2       12
#define VCW_WC2      13
#define VCW_LABEL    14
#define VCW_TEXT     15

#define MAX_SHEET  10
#define ALL_SHEETS 11

#define SCROLL_MAX 2100000000 // hnalband: SPR156546 - the maximum allowed value for scroll bar XmNmaximum parameter.

#define PROFILER_ACTIVE        1
#define MINIMUM_TEXT_DISPLAY   44
#define MINIMUM_HEADER_DISPLAY 2
#define PROFILE_TEXT_OFFSET    4
#define GO_UP                  0
#define GO_DOWN                1
#define MAX_TRANS_VALUE        UTL_LAST_STATE
#define HAS_N                  0
#define HAS_H                  0x1
#define HAS_L                  0x2
#define HAS_T                  0x4
#define DATALINE               3
#define COMPARELINE            2


#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#include <X11/keysym.h>

#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef DEVICE_HXX
#endif

#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#endif

#ifndef _char_list_xt_hxx_
#endif

#ifndef _graphic_prims_hxx_
#endif

#ifndef PM_CACHE_HXX
#endif

#ifndef  Spreadsheet_H
#endif

#ifndef CACHE_TABLE_HXX
#include <CacheTable.hxx>
#endif

#ifndef _undo_hxx_
#endif

#ifndef PD_MODEL_HXX
#include <pd_model.hxx>
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>
#include <Xm/Form.h>
#include <Xm/TextF.h>
#include <Xm/Label.h>
#include <Xm/ArrowB.h>
#include <Xm/ToggleB.h>
#include <Xm/DrawingA.h>
#include <Xm/ScrolledW.h>
#include <X11/cursorfont.h>
#include <Xm/PanedW.h>
#include <Xm/SashP.h>
#include <Xm/PanedWP.h>
#include <Xm/Text.h>
#ifndef EV_TREE_HXX
#endif

#ifndef _evm_noname_hxx_
#include <evm_noname.hxx>
#endif
 
class orientation_frame;
class pd_controller;
class pd_view_control;
class captureo_bgo;


// for converting stream events into pwt events
UTL_StateType dtowfs ( const EVD_DriveStruct );
UTL_StateType ctowfs ( const EVD_CompareStruct );
UTL_StateType rtowfs ( const EVD_ResponseStruct );

// event to display list conversions
void draw_arrow ( captureo_bgo *bgo, int X1, int Y1, int dir );
void draw_transition ( captureo_bgo *bgo, UTL_StateType before, UTL_StateType after, int center_x,
     int hi, int tri, int lo, int color, int trans_width );
void draw_state ( captureo_bgo *bgo, UTL_StateType state, int x1, int x2, int Hi, int Tri, int Lo, int color );
void init_trans_map();
int draw_htext ( captureo_bgo *bgo, const char *text, int color, int y1, int minx, int x1, int x2 ); // header text 9-19-02 VG
void draw_hperiod ( captureo_bgo *bgo, int x1, int , int Hi, int , int Lo, int color ); 


class evm_pdname : public evm_noname
{
public :
  evm_pdname( Widget toplevel_widget );
  virtual ~evm_pdname();
  void process_exit (); // only ask for obj name if there are saved setups
  int pdbug_has_setups(); // return true if there are saved setups
  void process_object_change ( BaseSymbol *basesymbol_ptr, int owner );
};

// class to handle the edited alias characters
class pd_charOp : public UndoOperation 
{     
protected:
  char  m_alias_old, m_alias_new; // the characters
  int64 m_time_int_ticks; // what is the time index in ticks
  int m_count;          // what is the seg specific count
  int m_segment;          // which segement
  int m_pgidnum;          // which pin pgid    
  pd_controller *m_controller; // the controller that did the action
  int m_column;         // what column it occured in 7-14-04 VG
  
public:
  pd_charOp ( pd_controller* who, char old_value, char new_value,
	      int64 t1, int c1, int s1, int p1, int col );
  virtual ~pd_charOp();
  undoApplyResult Apply(UndoList*);
};

// class to handle the edited TriggerRefs MSC
class pd_eventOp : public UndoOperation 
{     
protected:
  char  m_alias_old, m_alias_new; // the characters
  int64 m_time_int_ticks; // what is the time index in ticks
  int m_count;          // what is the seg specific count
  int m_segment;          // which segement
  int m_trignum;          // which triggerref    
  pd_controller *m_controller; // the controller that did the action
  int m_column;         // what column it occured in 7-14-04 VG
  
public:
  pd_eventOp ( pd_controller* who, char old_value, char new_value,
	      int64 t1, int c1, int s1, int p1, int col );
  virtual ~pd_eventOp();
  undoApplyResult Apply(UndoList*);
};

// class to handle the edited sting data int engine, int seg, int count, EVD_SetupColTypes cltype,
class pd_stringOp : public UndoOperation 
{     
protected:
  pd_controller *m_controller; // the controller that did the action
  char* m_string_old, *m_string_new; // the strings
  int m_engine;             // which editor pane
  int m_count;            // what is the seg specific count
  int m_segment;            // which segement
  int m_column;             // what column it occured in 7-14-04 VG
  EVD_SetupColTypes m_type; // what type of col it is
  
public:
  pd_stringOp ( pd_controller* who, const char* old_value, const char* new_value,
	      int e1, int c1, int s1, int c2, EVD_SetupColTypes c3 );
  virtual ~pd_stringOp();
  undoApplyResult Apply(UndoList*);
};



// object which is the clearinghouse of horizontal control.
// it also dispatches user inputs, selections, and actions.
// it can support multiple horizontal slices (panes).
class pd_controller
{
protected :
  pd_view_control *vcontrols[MAX_SHEET]; // array of segments
  Widget painer;          // container
  pd_model *model;        // pointer to model.
  UndoList pdcUndoList;   // undo character edits
  int scroll_mode;        // 0 == time, 1 = cycle
  int scroll_ref_seg;     // if scroll by cycle specify segment to use, defaults to seg0

public :
  pd_controller();
  virtual ~pd_controller();
  void set_model ( pd_model *);
  pd_model *get_model();
  EVD_PatDebugDataSet *get_engine(int enginenum );
  orientation_frame  *get_segframe ( int );
  pd_view_control *get_view ( int);
  EVD_SetupDef *get_us();
  void set_pane_widget ( Widget pane  );
  Widget get_widget();
  void add_segframe( int );   // adds a view either internally or in an external shell
  void remove_segframe ( int );
  void update ( int level );
  void update_response();
  void load_object ( void * );
  void zap_undo_context();
  void init_undo ( Widget ubutt, Widget rbutt );
  void do_undo ( Widget ubutt, Widget rbutt );
  void do_redo ( Widget ubutt, Widget rbutt );

  // view services
  void flip_segframe( int nn );
  void zoom_in_view( int nn );
  void zoom_out_view( int nn );
  void bestsize_view( int nn ); 
  void lock_time_view( int nn, int value );
  void zoom_view ( int nn, int64, int64 );

  // fail traversal, returns cumulative fails for all views
  int seek_view_fails ( int next_prev, int pgid_cycle ); // 89294 7-21-04 VG
  void make_pgid_visible_in_setup ( int, int pos, int seg ); // util

  // non-time axis scrollbar
  void update_view_scrollbars ( int ); // fixes the sb thumb to match user setup
  void update_view_rcs ( int, int ); 
  void scrollvalue_rc_view ( int requestor, int );
  void scrollto_rc_view ( int requestor, int ); // command all segframes to go here...
  // SPR 135236 MEM - pin axis of scrollbars that are locked to this one.
  void scroll_slaves ( int requestor, double value_percent ); 

  // time axis scrollbar
  void time_scrolled ( orientation_frame* ); //passes to sheet that theres a new master horiz position
  void time_scrollto ( int requestor, int64 ); // command all segframes to go here...
  void time_page( int requestor, int ); // command all segframes to page up/down
 
  // SPR 135236 MEM - pin axis scrollbar
  void pin_scrollto ( int requestor, int, int pos, int cnt, int seg  );  


  int64 best_time_scale_factor(); // for zoom
  void get_frame_times ( int framenum, int64 *starttime, int64 *stoptime );
 

  int set_char_raw ( int seg, int count, int pgidnum, char alias_ch ); // raw write for key & undo
  int set_event_raw ( int seg, int count, int trignum, char alias_ch ); // raw write for key & undo MSC
  int set_dsp_raw ( int seg, int count, int dspnum, char alias_ch ); // raw write for key & undo MSDI
  int set_string_raw ( int engine, int seg, int count, EVD_SetupColTypes cltype, const char *string ); // 89294   
 
  void string_at_cursor ( orientation_frame *frame, const char *str ); // 89294 
  void insert_at_cursor ( orientation_frame *frame, const char *str ); // tell it to the pattern system
  void simp_cursor_control (  orientation_frame *frame, int, int ); // move the cursor

  // Process a (probably left) mouse click in a frame.  Accept focus and
  // act according which cell was clicked and which mode the frame is in.
  void grabFocusAP( orientation_frame *of, XEvent *event, const char *args, Cardinal nArgs);
  
  // Adjust the selection to track the moving mouse
  void dragAdjustAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 
  
  // Finish a (left mouse) click or drag operation
  void dragEndAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 

  // Insert key-event characters at the cursor or selection
  // Complete the current entry and move the entry cell
  void selfInsertAP(orientation_frame *of, XEvent *, const char *, Cardinal );  

  // down one cell, regardless of mode.  Accepts "reverse" keyword for binding 
  // to shift+return, which moves the entry cell up rather than down.
  void processReturnAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 
 
  // Complete the current entry and move the entry cell
  // right one cell, regardless of mode.  Accepts "reverse" keyword for binding 
  //to shift+tab, which moves the entry cell left rather than right.
  void processTabAP(orientation_frame *of, XEvent *, const char *, Cardinal );
    
  // Cancel a drag operation in progress
  void processCancelAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 
  
  // Delete the character before the cursor
  void deletePreviousCharacterAP(orientation_frame *of, XEvent *, const char *, Cardinal );  
  
  // Delete the character before the cursor
  void deleteNextCharacterAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 
  
  // In cell selection mode, move the entry cell left one 
  // cell. In text mode, move the text cursor left one character.  
  void processLeftAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 
  
  // In cell selection mode, move the entry cell right one
  // cell. In text mode, move the text cursor right one character.
  void processRightAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 
  
  // Move the entry cell up one cell
  void processUpAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 
  
  // Move the entry cell down one cell
  void processDownAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 
  
  // Scroll down until bottom display line becomes top
  void nextPageAP(orientation_frame *of, XEvent *, const char *, Cardinal );  
  
  // Scroll up until top display line becomes bottom line
  void previousPageAP(orientation_frame *of, XEvent *, const char *, Cardinal );  
  
  // Paste the clipboard at the current cursor position or selection
  void pasteClipboardAP(orientation_frame *of, XEvent *, const char *, Cardinal ); 
  
  // Copy the current selection to the clipboard
  void copyClipboardAP(orientation_frame *of, XEvent *, const char *, Cardinal );  
  
  // Copy the current selection to the clipboard and then delete
  void cutClipboardAP(orientation_frame *of, XEvent *, const char *, Cardinal );    
};


/// This class holds the view control data  
/// which is independent of the sheet
class pd_view_control
{
protected:
  int64 screen_start_time; // start time
  int64 screen_end_time;   // stop time
  int64 pixel_time;        // scaling for patview
  Widget container;        // form widget used to contain a view
  Widget dra;              // widgets used by this sheet
  Widget vsb;
  Widget hsb;              // scrollbars, change function depending on orientation
  Widget flipper;          // arrow button to change orientation
  Widget lock1, lock2;     // toggle buttons to lock scrolling
  Widget z1, Z1, z2, Z2;   // pushbuttons that do zooming
  Widget wc1, wc2;         // wildcard buttons - can be best fit depending on dimension
  Widget lstatus;          // local status label?
  Widget editorTextField;   // used to edit in non-pin columns
  int orientation;         // pattern or capture viewing
  int lock_scroll_time;    // tie start times together for participating sheets
  int lock_scale;          // tie togeter scaling factors for participating sheets

  orientation_frame *twin; // which frame its attached to. 
  
public :
  pd_view_control();
  virtual ~pd_view_control();
  
  virtual void set_sst ( int64 );  // set start time
  virtual void set_set ( int64 );  // set stop time
  virtual void set_pt  ( int64 );  // set scaling ( time per pixel )
  virtual int64 get_sst ();        // get start time
  virtual int64 get_set ();        // get stop time
  virtual int64 get_pt ();         // get scaling ( time per pixel )
  virtual Widget create_framework ( Widget parent ); // creates the motif widgets in a view
  virtual void set_widget ( int num, Widget ); // can set a view widget, not recommended
  virtual Widget get_widget ( int ); // returns an internal motif widget
  
  virtual void set_frame ( orientation_frame * ); // sets an orientation frame
  virtual void set_orientation ( int );  // set orientation of viewed data
  virtual void set_lock_time ( int );    // set lock of time start position 
  virtual void set_lock_scale ( int );   // set lock of time scaling
  virtual orientation_frame *get_frame();  // get the assigned frame
  virtual int get_orientation ();   // get known orientation 
  virtual int get_lock_time ();     // get status of time lock
  virtual int get_lock_scale ();    // get status of scaling lock
  virtual void DebugDump();

  // drawing area event handler
  static void x_events ( Widget dav, XtPointer lframe, XEvent *event );  

  // scroll callbacks
  static void scroll_vert(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  static void drag_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ); 
  static void scroll_horizon( Widget, XtPointer, XmScrollBarCallbackStruct * );
  static void drag_horizon ( Widget, XtPointer, XmScrollBarCallbackStruct * ); 

  // button callbacks
  static void z1_callback( Widget, XtPointer, XtPointer );
  static void Z1_callback( Widget, XtPointer, XtPointer );
  static void wc1_callback( Widget, XtPointer, XtPointer );
  static void z2_callback( Widget, XtPointer, XtPointer );
  static void Z2_callback( Widget, XtPointer, XtPointer );
  static void wc2_callback( Widget, XtPointer, XtPointer );
  static void lock1_callback( Widget, XtPointer, XtPointer );
  static void lock2_callback( Widget, XtPointer, XtPointer );
  static void flip_callback( Widget, XtPointer, XtPointer );  
};

/// This is used for pattern orientation
class colhead_bgo : public bgo_frame
{        
protected :
  int object_row_index; // back pointer to object
  columnizer *strings;  // array of col strings 
  int num_str;          // number of pins/header elements being handled
  int row_vsid;         // for coloring per segment
  orientation_frame *parent_frame; // need an IQ path...
  int subValue;         // subscroll cell chars 
public : 
   
  colhead_bgo( COORD *system, Gcm *GCm, orientation_frame *framex );
  ~colhead_bgo();
  orientation_frame *get_parent();
  void display ( int x_entry, int y_entry );
  void displayP ( int pos);//AA.
  void SelectPin(int butx);//AA.
  void resetSafe();
  void set_vsid (int value);
  void alloc_num(int);
  void set_str( int slot, int key, const char *str, int color ); 
  int get_num();
  columnizer *get_col(int);
  void set_scroll_value ( int );  // subscroll
  int start_selection ( int xx, int yy, int mm );//returns info if selected is pin //AA.void->int
  void modify_selection ( int xx, int yy, int mm );
  void end_selection ( int xx, int yy, int mm );

};


/// This is used for pattern orientation cell like data
class patterno_bgo : public bgo_frame // bgo that displays the captured data/header/etc
{        
protected :
  int object_row_index;        // back pointer to object
  char_pointer_xyc *bgo_text;  // generic text
  bulk_lines *graphics;        // generic lines, rects
  orientation_frame *parent_frame; // need an IQ path...
  
public : 
  patterno_bgo( COORD *system, Gcm *GCm, orientation_frame *framex ); 
  virtual ~patterno_bgo();
  virtual orientation_frame *get_parent();
  virtual void display ( int x_entry, int y_entry ); 
  virtual void resetSafe();
  virtual int draw_vline ( int color, int x_time );
  virtual int draw_hline ( int color, int start_x_time, int end_x_time, int y_offset );
  virtual int draw_fline ( int color, int start_x_time, int end_x_time, int y_offset );
  virtual int draw_rect ( int color, int start_x_time, int end_x_time );
  virtual void add_text ( const char* text, int abs_x, int abs_y, int abs_color, int clip_duration = 32000 );
  virtual char_pointer_xyc *get_bgo_text();
  virtual bulk_lines *get_graphics();
  virtual void add_line ( int color, int dash, int x1, int y1, int x2, int y2 );
  virtual void add_frect( int color, int dash, int x1, int y1, int x2, int y2 );
  virtual void start_selection ( int xx, int yy, int mm );
  virtual void modify_selection ( int xx, int yy, int mm );
  virtual void end_selection ( int xx, int yy, int mm );
};


/// This is used for pattern orientation alias collection
class patterna_bgo : public bgo_frame // bgo that displays the captured data/header/etc
{        
protected :
  int object_row_index;        // back pointer to object
  char_pointer_xyc *bgo_text;  // generic text
  bulk_lines *graphics;        // generic lines, rects
  Widget myScrollbar;          // scrollbar for scrolling large sections
  int subMax;                  // cell max chars 
  orientation_frame *parent_frame; // need an IQ path...
  
public : 
  patterna_bgo( COORD *system, Gcm *GCm, orientation_frame *framex ); 
  virtual ~patterna_bgo();
  virtual orientation_frame *get_parent();
  virtual void display ( int x_entry, int y_entry );   // display actual object 
  virtual void resetSafe();
  virtual int draw_vline ( int color, int x_time );
  virtual int draw_hline ( int color, int start_x_time, int end_x_time, int y_offset );
  virtual int draw_fline ( int color, int start_x_time, int end_x_time, int y_offset );
  virtual int draw_rect ( int color, int start_x_time, int end_x_time );
  virtual void add_text ( const char* text, int abs_x, int abs_y, int abs_color, int clip_duration = 32000 );
  virtual void add_line ( int color, int dash, int x1, int y1, int x2, int y2 );
  virtual void add_frect( int color, int dash, int x1, int y1, int x2, int y2 );
  virtual char_pointer_xyc *get_bgo_text(); 
  virtual bulk_lines *get_graphics();

  virtual Widget get_scrollbar() {return myScrollbar;} // SPR 135236 MEM 

  static void scroll_vert(Widget, XtPointer, XmScrollBarCallbackStruct * );
  virtual Widget getSb();
  virtual void set_scroll_max( int );
  virtual int get_smax();
  virtual void check_for_sb();
  virtual void start_selection ( int xx, int yy, int mm );
  virtual void modify_selection ( int xx, int yy, int mm );
  virtual void end_selection ( int xx, int yy, int mm );

  virtual void start_selection_pin ( int butx, int buty, int butst ) ;//AA.
};


class crow_item; // i.e. capture row item

///
/// base class for capture bgos, it knows how
///   to point back to it's crow row.
///
class bgo_capture : public bgo_frame
{        
protected :
  crow_item *parent_crow; // parent capture row.
public : 
  bgo_capture ( COORD *system, Gcm *GCm ) : bgo_frame (system,GCm ) { ; }
  virtual ~bgo_capture() { parent_crow = NULL; }
  void set_parent_crow ( crow_item *pc ) { parent_crow = pc; }
  crow_item *get_parent_crow() { return parent_crow; }
  virtual void resetLite(){};//AA.
};


/// This is used for capture orientation alias information
class capturea_bgo : public bgo_capture 
{        
protected :
  int object_row_index;        // back pointer to object
  char_pointer_xyc *bgo_text;  // generic text
  bulk_lines *graphics;        // generic lines, rects
  orientation_frame *parent_frame; // need an IQ path...

public : 
  capturea_bgo( COORD *system, Gcm *GCm, orientation_frame *framex ); 
  ~capturea_bgo();
  void display ( int x_entry, int y_entry );
  void resetSafe();
  orientation_frame *get_parent();
  void start_selection ( int xx, int yy, int mm );
  void modify_selection ( int xx, int yy, int mm );
  void end_selection ( int xx, int yy, int mm );
};

/// This is used for capture orientation header information
class captureo_bgo : public bgo_capture // bgo that displays the captured data/header/etc
{        
protected :
  int object_row_index;        // back pointer to object
  char_pointer_xyc *bgo_text;  // generic text
  bulk_lines *graphics;        // generic lines, rects
  orientation_frame *parent_frame; // need an IQ path...
 
public : 
  captureo_bgo( COORD *system, Gcm *GCm, orientation_frame *framex ); 
  ~captureo_bgo();
  void display ( int x_entry, int y_entry );
  void resetSafe();
  void resetLite();//AA.
  void add_text ( const char* text, int abs_x, int abs_y, int abs_color, int clip_duration = 32000 );
  void add_line ( int color, int dash, int x1, int y1, int x2, int y2 );
  void add_frect( int color, int dash, int x1, int y1, int x2, int y2 );
  orientation_frame *get_parent(); 
  void start_selection ( int xx, int yy, int mm );
  void modify_selection ( int xx, int yy, int mm );
  void end_selection ( int xx, int yy, int mm );
};


/// This is used for capture orientation, it is for
///  a header description or a pin stream
class rowheader_bgo : public bgo_capture 
{        
protected :
  int object_row_index;     // back pointer to object
  int num_pins;             // number of pins/header elements being handled
  int row_vsid;             // for coloring per segment 
  char_list_array *strings; // array of row strings 
  char string_defs;         // what strings to display
  char fail_flag;           // did any fail ?
  orientation_frame *parent_frame; // need an IQ path...

public : 
  rowheader_bgo( COORD *system, Gcm *GCm, orientation_frame *framex );
  ~rowheader_bgo();
  void display ( int x_entry, int y_entry );
  void resetSafe();
  void set_fail_flag ( int value );
  orientation_frame *get_parent();
  bool start_selection ( int xx, int yy, int mm );
  void modify_selection ( int xx, int yy, int mm );
  void end_selection ( int xx, int yy, int mm );
};


#define PIN_COL        -1
#define WAVE_COL        0
#define DRAG_TOL        8 // how many pixels to move to decide were doing a drag operation
#define DRAG_DISARMED  -1
#define DRAG_ARMED      0
#define DRAG_INPROGRESS 1

// the base class for the pattern and capture mode
// displays, has all the common info.

class orientation_frame : public matrix_frame
{
protected :
  int autoscroll_reason;       // what button initiated the autoscroll.
  XtWorkProcId scroll_wpid;    // autoscroll work proc id 
  int key_modifier;            // keep track of modifiers
  pd_controller *controller1;  // rest of the MVC system
  pd_view_control *sheet_view; // view control object
  int scroll_pos, scroll_page, scroll_max; // where non-time dim is scrolled to
  int instance_number;
  Pixmap blaster_pixmap;      // double buffer pixmap
  int blaster;                // enable double buffering (on by default)
  int bpmap_w, bpmap_h;       // pixmap creation size
  Widget pd_wft_box;          // 89294
  Widget pd_uinst_box;        // 89294
  Widget pd_label_box;        // 89294
  Widget pd_comment_box;      // 89294
  Widget pd_event_box;        // 108235
  Widget pd_tset_box;         // 117266

public :
  orientation_frame();
  virtual ~orientation_frame();
  virtual void set_myself( int );   // sheet/engine instance number
  virtual int myself();             // sheet/engine instance number
  virtual void set_view ( pd_view_control* );
  virtual pd_view_control* get_view();
  int get_blaster ();               // returns ability to do backing store
  int resize_bpixmap ( int, int );  // resize backing store buffer
  Pixmap get_bpixmap();             // return backing store pixmap

  virtual void update_scrollbars ();
  virtual void scroll_itime ( int );
  virtual void goto_itime ( int64 );
  virtual void goto_ipin ( int coln, int pos, int cnt, int seg ); // SPR 135236 MEM 
  virtual void scroll_rc ( int value ); // scroll the non-time axis
  virtual int get_scroll_rc ();         // get scroll value for the non-time axis
  virtual void update_rc ( int num );   // for incremental updates
  virtual int is_rc_visible( int rc_number ); // is the r/c on the screen? 7-7-04 VG
  virtual void update_status_bar_after_rc_change(int rc);       // 119017 05-02-2008 AE
  virtual int get_first_visible_count(int enginenum, int seg);  // 119017 05-02-2008 AE 

  virtual void ox_events ( Widget dav, XtPointer lframe, XEvent *event );  // event handler
  virtual void oscroll_vert(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  virtual void odrag_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ); // 5-6-03 VG
  virtual void oscroll_horz(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  virtual void odrag_horz( Widget, XtPointer, XmScrollBarCallbackStruct * ); // 5-6-03 VG

  virtual void stuff_bgo ( bgo_frame* );
  virtual void draw_funky_box ( Window win, int anchorx, int anchory, int movex, int movey );

  virtual pd_controller *get_controller(); // get pointer to controller 
  virtual void set_controller(pd_controller *);
  virtual pd_model *get_model();
  virtual EVD_SetupDef *get_user_setup();
  virtual EVD_SetupColTypes get_us_coltype( int );
  virtual int get_us_colseg( int ); // MSC

  virtual int find_pgid ( int pgid_num, int *col, int *pos, int *seg, int , int64 ); // 89294

  //
  // autoscroll methods
  //
  virtual XtWorkProcId get_wpid() { return scroll_wpid; }  // autoscroll work proc id 
  virtual void   set_wpid ( XtWorkProcId wpid ) { scroll_wpid = wpid; }  // autoscroll work proc id 
  virtual int    get_autoscroll_reason () { return autoscroll_reason; }
  virtual void   set_autoscroll_reason (int value) { autoscroll_reason = value; }

  //
  // interactive composition, key tracking
  //
  virtual void key_press_handler ( XEvent *event );  // modular key handler for xevent loop
  virtual void key_release_handler ( XEvent *event ); // modular key handler for xevent loop
  virtual void change_key_modifier ( int set, KeySym symx );
  virtual void clear_key_modifiers ();
  virtual int  get_key_modifier ();
  virtual void key_actions ( KeySym symx );
  virtual void key_actions ( char akey );
  virtual void isingle_edit ( int row, int col );  // send cell text to command line
  virtual void isingle_enter ( int row, int col, const char* str ); // edit is accepted
  virtual void isingle_cancel ( int row, int col ); // edit is canceled
  virtual void icmd_update( const char *string );  // interactive command line focus update
  virtual void icmd_accept( const char *string, int traverse_direction ); // accept command line focus string
  virtual void icmd_move( int traverse_direction ); // command line move request

  //
  // mouse selection primitives
  //
  virtual void mouse_select_start ( int xpixel, int ypixel );
  virtual void mouse_select_continue ( int xpixel, int ypixel );
  virtual void mouse_select_end ( int xpixel, int ypixel );
  virtual void mouse_double_click ( int xpixel, int ypixel ); // 89294 
  //
  // traversal methods
  //
  virtual void move_to( int row, int col );         // traverse move 
  virtual void key_goto( int row, int col );        // the current position? 
  virtual int  is_cell_visible ( int row, int col ); // is this cell location visible
  virtual void make_cell_visible ( int row, int col ); // make cell location visible
  virtual void auto_size ( int r_or_c, int which  );  // derived to get to get_string. Only cols?

  virtual void draw_list_str( const char *string );  // so we can find out where and why it happens 
  virtual void load_or_execute();  // tells the frame that a pseudo_load or pseudo_exec happened

  static void got_label_change( Widget, XtPointer, XmSelectionBoxCallbackStruct * ); // 89294
  static void got_comment_change( Widget, XtPointer, XmSelectionBoxCallbackStruct * ); // 89294
  static void got_uinst_change( Widget, XtPointer, XmSelectionBoxCallbackStruct * ); // 89294

  static void got_tset_change( Widget, XtPointer, XmSelectionBoxCallbackStruct * ); // 117266
  static void map_tset_box( Widget, XtPointer, XmSelectionBoxCallbackStruct * ); // 117266

  virtual void spawn_editor ( EVD_SetupColTypes which ); // 89294

  static void map_label_box( Widget, XtPointer, XmSelectionBoxCallbackStruct * );      //108235 
  static void map_comment_box( Widget, XtPointer, XmSelectionBoxCallbackStruct * );    //108235
  static void map_uinst_box( Widget, XtPointer, XmSelectionBoxCallbackStruct * );      //108235
  virtual int get_orientation() { return 0; }

};


class pattern_frame : public orientation_frame
{
protected :
  evm_multimenu *menu_control;       // 4-12-94 VG
  //p_head* m_phead;//AA.
public :
  
  pattern_frame ();
  virtual ~pattern_frame ();
  virtual Gcm *get_gcm();
  virtual evm_multimenu *get_menus();  // 4-12-94 VG
  virtual iCOORD* get_local_coord ();
  virtual void post_init ();
  virtual void clearWindow();  
  virtual void setWindowExtents ( int width, int height, int update_on_shrink = True );
  virtual void simpleConnect(); 
  virtual void layoutMatrix();
  virtual patterna_bgo * getAliasBgo(); // SPR 135236 MEM  

  virtual void update();
  virtual void draw_list();  // 9-14-94 VG
  virtual void flush_bgo_cache(); // needed to clear cache to install new colors/fonts?  9-17-93 VG
  virtual bgo_frame* userCreateBgo();
  virtual bgo_frame* getBgo ( int at_index );
  virtual colhead_bgo *get_ch_bgo();
  virtual patterna_bgo *get_pa_bgo();
  virtual patterno_bgo *get_po_bgo();
  virtual void set_pixel_time ( int64 );
  virtual void scroll_itime ( int );
  virtual void goto_itime ( int64 );
  virtual void goto_ipin ( int coln, int pos, int cnt, int seg  ); // SPR 135236 MEM 
  virtual int get_orientation() { return PDORIENT_PATTERN; }
  virtual void scroll_rc ( int value ); // scroll the non-time axis
  virtual int get_scroll_rc (); // get scroll value for the non-time axis
  virtual void update_rc ( int num ); // for incremental updates 
  virtual int is_rc_visible( int rc_number ); // is the r/c on the screen? 7-7-04 VG

  virtual void update_scrollbars ();
  virtual int DragStart ( int xpos, int ypos, int modifier_key = False ); 
  virtual void DropSiteUpdate ( int xpos, int ypos, int modifier_key = False );
  virtual void DebugDump();   
  virtual void stuff_bgo ( bgo_frame* );
  virtual colhead_bgo *safe_ch_cast( bgo_frame* );
  virtual patterna_bgo *safe_pa_cast( bgo_frame*);
  virtual patterno_bgo *safe_po_cast( bgo_frame*);
  virtual void stopDragArea( int current_x, int current_y, int modifier_key ); //to report col size changes
  virtual void startDragArea( int at_x, int at_y, int modifier_key ); 
  virtual void draw_list_str ( const char *string );  // so we can find out where and why it happens 
  virtual void ox_events ( Widget dav, XtPointer lframe, XEvent *event );  // event handler
  virtual void oscroll_vert(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  virtual void odrag_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ); // 5-6-03 VG
  virtual void oscroll_horz(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  virtual void odrag_horz( Widget, XtPointer, XmScrollBarCallbackStruct * ); // 5-6-03 VG
  virtual void mouse_double_click ( int xpixel, int ypixel ); // 89294 
  virtual int find_pgid ( int pgid_num, int *col, int *pos, int *seg, int, int64 ); // 89294

  //virtual void set_selected_pin(p_head *ph1);//AA
  virtual EVD_PinInfo* getPinInfo(p_head *ph1);//AA
  virtual void ChangeHeader(); //AA.
  virtual void refresh_view( int nn );//AA.
  virtual void layoutMatrix_1();//AA
  bgo_frame* findBgoCoord( int row_, int col_ );
  void UpdateHeader(int info);
};
 
// 121194 make a vector view with same row heights
class vector_frame : public pattern_frame
{
protected :
 
public :
  vector_frame ();
  virtual ~vector_frame ();
  virtual int DragStart ( int xpos, int ypos, int modifier_key = False ); 
  virtual int find_pgid ( int pgid_num, int *col, int *pos, int *seg, int, int64 ); 
  virtual int get_scroll_rc (); // get scroll value for the non-time axis
  virtual int is_rc_visible( int rc_number ); // is the r/c on the screen? 
  virtual void DebugDump();   
  virtual void DropSiteUpdate ( int xpos, int ypos, int modifier_key = False );
  virtual void draw_list();
  virtual void goto_itime ( int64 );
  virtual void goto_ipin(int coln, int pos, int cnt, int seg); // SPR 135236 MEM 
  virtual void layoutMatrix();
  virtual void mouse_double_click ( int xpixel, int ypixel );  
  virtual void odrag_vert( Widget, XtPointer, XmScrollBarCallbackStruct * );  
  virtual void oscroll_vert(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  virtual void ox_events ( Widget dav, XtPointer lframe, XEvent *event );  
  virtual void scroll_itime ( int );
  virtual void scroll_rc ( int value ); 
  virtual void setWindowExtents ( int width, int height, int update_on_shrink = True );
  virtual void set_pixel_time ( int64 );
  virtual void startDragArea( int at_x, int at_y, int modifier_key ); 
  virtual void stopDragArea( int current_x, int current_y, int modifier_key );  
  virtual void stuff_bgo ( bgo_frame* );
  virtual void update_scrollbars ();
  virtual int get_orientation() { return PDORIENT_VECTOR; }
  virtual int64 screen_to_time( int xx, int yy ); // 121194

};

// 121194 make a pattern_frame or vector_frame
pattern_frame *frameFactory( int which ); 



#define SC_MNON  0x00  // NONE
#define SC_MDRV  0x01  // drive
#define SC_MCMP  0x02  // compare
#define SC_MRES  0x04  // response
#define SC_MSCO  0x08  // scope
#define SC_ALIS  0x10  // alias
#define SC_EVNT  0x20  // MSC

class crow_item // i.e. capture row item
{
protected:
  EVD_SetupColTypes colt_origin; // type of column from where it originates
  int coli_origin;          // origin column in unfiltered setupdef
  int seg;                  // segment number
  int ufpd_col;             // if a pin col, what sub column number it is in the unfolded pindef.
  int *pinid;               // pin pgid(s)
  int busid;                // bus index, if it is a bus
  int numpins;              // num pins for this row.
  int stream_conditions;    // what kinds of streams to show for pins d/c/r/s/a
  bgo_capture *headercell;  // bgo for col -1
  bgo_capture *datacell;    // bgo for col 0
  EVD_WaveformMergeType mt; // local mergetype for row composition
  int needs_sdat;           // needs stream data, in hw mode, resp and scope data collection may be deferred

public:
  crow_item() : 
    colt_origin(EVD_NoColumnType),
    coli_origin(-1),
    seg(0),
    ufpd_col(-1),
    pinid(NULL), 
    stream_conditions(SC_MNON),
    busid(0), 
    numpins(0),
    headercell(NULL),
    datacell(NULL),
    mt(EVD_MergeAll),
    needs_sdat(0)
    { ; }

  ~crow_item();
  crow_item ( const crow_item & );
  crow_item &operator = (const crow_item &);
  void set_colt ( EVD_SetupColTypes value ) { colt_origin = value; }
  void set_coli ( int value ) { coli_origin = value; }
  void set_seg ( int value ) { seg = value; }
  void set_ucol ( int value ) { ufpd_col = value; }
  void set_num_pins ( int value ); // number of pins in this row
  void set_bus ( int value ); // bus number
  void set_pin ( int num = 0, int value = 0 );
  void set_scon ( int value ) { stream_conditions = value; }
  void set_scon_bit ( int value ) { stream_conditions |= value; }
  EVD_SetupColTypes get_colt () { return colt_origin; }
  int get_coli () { return coli_origin; }
  int get_seg () { return seg; }
  int get_ucol () { return ufpd_col; }
  int get_num_pins ();
  int get_bus ();
  int get_pin ( int num = 0 );
  int get_scon() { return stream_conditions; }
  void set_needs_sdat() { needs_sdat = 1; }
  void reset_needs_sdat() { needs_sdat = 0; }
  int get_needs_sdat() { return needs_sdat; }
  EVD_WaveformMergeType get_merge();
  void add_header_cell ( bgo_capture *cell );
  void add_data_cell ( bgo_capture *cell );
  void set_mergetype ( EVD_WaveformMergeType );
  bgo_capture *get_header_cell();
  bgo_capture *get_data_cell();
  void DebugDump();
};

class crow_array : public pointer_base  // array of transform evd_setup infomation
{
  crow_item *alloc_node ();
  void dealloc_node ( int at_index );
  int sticky_index;      // where scroll lock begins?
  int last_add;          // for fast filling of crows
  int fetch_streams;     // has unfetched data
  int setup_signature;   // for detecting changes to composition
public :
  crow_array();
  virtual ~crow_array();
  crow_array ( const crow_array & );
  crow_array &operator = (const crow_array &);
  virtual void Zap(); 
  int num_crows(); 
  crow_item* get_crow( int );
  int add_bus_crow ( int seg, EVD_SetupColTypes colty, int coli, int busnum, int npins, int ufpdc, EVD_WaveformMergeType );
  void add_crow ( int seg, EVD_SetupColTypes colty, int coli, int xpin, int ufpdc, EVD_WaveformMergeType );
  int get_stickey() { return sticky_index; }
  void set_stickey( int value ) { sticky_index = value; }
  int is_pin_row ( int );
  void DebugDump() const;
  void clear_crow_fetch( int all = 1); // clears all the row status
  void set_row_fetch( int ); // how many events in the stream
  int get_row_fetch( int ); // how many events in the stream
  void set_ssig(int);
  int get_ssig();
  crow_item* get_crow_bus( int col, int busnum );
  void imprint_row ( int row, int cons1= 0, int cons2 = 0, int cons3 = 0 ); // add stream conditions to row
  void backwards_merge ( EVD_SetupDef * );  // do the per pin merge
};

class capture_frame : public orientation_frame
{
private://AA.
  std::vector<EVD_DriveStruct*> m_pDrvR;//AA.
  std::vector<int> m_Length;//AA.
  int *pTmp;

protected :
  evm_multimenu *menu_control;       // 4-12-94 VG
  crow_array *crows;  // 12-9-03 VG
  XtWorkProcId procID; // for wf stream fetcher
public:
  capture_frame();
  ~capture_frame ();
  Gcm *get_gcm();
  evm_multimenu *get_menus();  // 4-12-94 VG
  iCOORD* get_local_coord ();
  crow_array  *get_crows();
  XtWorkProcId get_wpid();
  void post_init();
  void clearWindow();  
  void setWindowExtents ( int width, int height, int update_on_shrink = True );
  void simpleConnect(); 
  void layoutMatrix();
  void update();
  void update_response();
  void draw_list();  // 9-14-94 VG
  void draw_list_str ( const char *string );  // so we can find out where and why it happens 
  bgo_frame* userCreateBgo();
  bgo_frame* getBgo ( int at_index );
  void flush_bgo_cache(); // needed to clear cache to install new colors/fonts?  9-17-93 VG
  bgo_frame* fetchRowBgo ( int at_row );
  void set_pixel_time ( int64 );
  void scroll_itime ( int );
  void goto_itime ( int64 );
  void goto_ipin ( int coln, int pos, int cnt, int seg  );  // SPR 135236 MEM similar to goto_time but, different axis
  int get_orientation() { return PDORIENT_CAPTURE; }
  void scroll_rc ( int value ); // scroll the non-time axis
  int get_scroll_rc (); // get scroll value for the non-time axis
  void update_rc ( int num ); // for incremental updates 

  int  to_pix ( int64 real_time ); // takes into account the start time
  void unpack_header ( int row, captureo_bgo *bgo );
  int unpack_streams ( int row, captureo_bgo *bgo );

  void unpack_pins ( int row, rowheader_bgo *bgo );

  void update_scrollbars (); 
  void ox_events ( Widget dav, XtPointer lframe, XEvent *event );  // event handler
  void oscroll_vert(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  void odrag_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ); // 5-6-03 VG
  void oscroll_horz(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  void odrag_horz( Widget, XtPointer, XmScrollBarCallbackStruct * ); // 5-6-03 VG
  static void p_menu1 ( Widget, XtPointer, XtPointer );  
  static void p_menu2 ( Widget, XtPointer, XtPointer );  
  static void p_menu3 ( Widget, XtPointer, XtPointer );  
  static void p_menu4 ( Widget, XtPointer, XtPointer );  
  int DragStart ( int xpos, int ypos, int modifier_key = False ); 
  void DropSiteUpdate ( int xpos, int ypos, int modifier_key = False );
  void stopDragArea( int current_x, int current_y, int modifier_key ); //to report col size changes
  void startDragArea( int at_x, int at_y, int modifier_key ); 
  void update_row ( int num ); // for incremental updates 
  void DebugDump();   
  void stuff_bgo ( bgo_frame* );
  captureo_bgo *get_co_bgo();
  capturea_bgo *get_ca_bgo();
  rowheader_bgo* get_rh_bgo();
  int transform_to_crow(); 
  int is_rc_visible( int rc_number ); // is the r/c on the screen? 7-7-04 VG

  void fetch_completed();
  void load_or_execute();  // tells the capview that a pseudo_load or pseudo_exec happened

  void mouse_double_click ( int xpixel, int ypixel ); // 89294 
  int find_pgid ( int pgid_num, int *col, int *pos, int *seg, int, int64 ); // 89294

private:
  EVD_PinInfo* getPinInfo(p_head *ph1 );//AA
  void initDriveEvents();//AA.
  void deleteDriveEvents();//AA.
  
  void ChangeHeader(); //AA.
  void refresh_view( int nn );
  
};


class luti // class that fits into a datablob that identifies
{          // what type of row it is
protected :
  char itype;    // what kind of thing 'p'in or 'b'us or 'r'oot node
  int  icindex;  // global column index
  int  ipin;     // pin of pin col
  int  ipdat;    // datum of pin or bus
public:
  luti ( char it, int ii, int ip, int id ) 
    : itype (it),
      icindex (ii),
      ipin(ip),
      ipdat(id)
    {
    }
  ~luti() { }
  char gtype() { return itype;}
  int gindex() { return icindex;}
  int gpin() { return ipin;}
  int gdat() { return ipdat;}
};

// provides means to delete the contents of the tree node
// properly DO NOT ADD TO THESE CLASSES, or you'll have to
// answer to Mylene! Be forewarned.
class tree_node_luti : public tree_node  
{                
public:
  tree_node_luti( char ntype, void* ndata ); 
  virtual ~tree_node_luti();
  void report();
};

class tree_house_luti : public tree_house 
{
public:
  tree_house_luti(){};
  virtual ~tree_house_luti(){};
  tree_node *create_node ( char ntype, void* ndata ); // creates  a folder|file and tags it with data.
};

class pin_bus_frame;
class scope_frame;
class sug_frame;

struct column_paste_info_t // special paste buffer for columns
{
  EVD_SetupColTypes Type; // type to be displayed  
  int32 Seg; // segment it belongs in 
};


//
// frame for header/column organization
//
class header_frame : public SpreadsheetInterface 
{
protected :
  EVD_SetupDef *datasource;      // the data source for the list
  evm_multimenu *m_menu_control; // pop-up menu
  pin_bus_frame *pin_editor;     // child pin editor
  scope_frame *levels_editor;    // child scope level editor
  sug_frame *globals_editor;     // child globals editor
  column_paste_info_t *copy_paste; // local copy paste columns buffer
  int num_paste; // how many we have

public : 
  header_frame ();
  ~header_frame();
  void set_object ( EVD_SetupDef * );
  EVD_SetupDef *get_object();
  pd_model *get_pmod(); // scarfs it from pin_bus_frame
  void set_pin_editor ( pin_bus_frame * );
  pin_bus_frame *get_pin_editor ();
  void set_level_editor (  scope_frame * );
  void set_global_editor (  sug_frame * );
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp, SHUndoEvent*);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp ); 
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void resync_size();  
  shDragResult ProcessRowDrag(int fromRow, int toRow, int targetRow); // 11-18-02 VG
  void PostBGMenu(int row, int, XEvent *event);
  void do_insert_column ( int number );
  static void do_menu1 ( Widget, XtPointer, XtPointer );  
  static void do_menu2 ( Widget, XtPointer, XtPointer );  
  static void do_menu3 ( Widget, XtPointer, XtPointer );  
  Boolean MouseEvent (int , int , XEvent * );
  void EntryCellChange( int row, int col );
  //  void DrawCell(int , int );
  void process_toggles ( int col, int from_row, int to_row, int tstate ); //89294

  void clear_paste_buffer();  // api to access paste buffer
  void copy_paste_buffer( int, int );
  void paste_paste_buffer( int );
  void cut_paste_buffer( int, int );  //89294 7-26-04 VG 
};


//
// frame for pins/buses in a pin column in the setup
//
class pin_bus_frame : public SpreadsheetInterface 
{
protected :
  EVD_SetupDef *datasource;      // setupdef were looking at
  int datasource_col;            // column in the setupdef
  EVD_SetupPinDef *pinsource;    // if it is pins, cache the pinsetup
  evm_multimenu *m_menu_control; // pop-up menu
  EVD_SetupPinrec_t **copy_paste;  // local copy paste columns buffer
  int num_paste; // how many we have
  pd_model *ipmod; // so we can get pinnames without the semaphore
  Widget PinlistBox; // dialog boxes
  Widget ScopelistBox;
  Widget BuslistBox;
  Widget BusnameBox;
  Widget BuscreateBox;
  
public : 
  pin_bus_frame();
  ~pin_bus_frame();
  void set_object ( EVD_SetupDef *, int col );
  EVD_SetupDef *get_object();
  int get_target_col();
  EVD_SetupPinDef *get_pindef();
  void set_pmod( pd_model * );
  pd_model *get_pmod();

  void resync_size();  
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp, SHUndoEvent*);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp ); 
  void FetchCellStyle( int row, int col, SHStyleData *style);
  shDragResult ProcessRowDrag(int fromRow, int toRow, int targetRow); // 11-18-02 VG
  void PostBGMenu(int row, int, XEvent *event);
   
  int move_pin ( int, int );
  void process_toggles ( int col, int from_row, int to_row, int tstate ); // 89294


  void spawn_pinlist();  // create/spawn dialog boxes
  void spawn_scopelist();
  void spawn_buslist();

  void clear_paste_buffer();  // api to access paste buffer
  void cut_paste_buffer(EVD_SetupPinDef *, int, int );
  void copy_paste_buffer(EVD_SetupPinDef *, int, int );
  void paste_paste_buffer(EVD_SetupPinDef *, int );
  
  static void do_menu1 ( Widget, XtPointer, XtPointer ); // popup menu callbacks
  static void do_menu2 ( Widget, XtPointer, XtPointer );  
  static void do_menu3 ( Widget, XtPointer, XtPointer );  
  static void do_menu4 ( Widget, XtPointer, XtPointer );  

  static void got_pb_pin( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
  static void got_pb_scope( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
  static void got_pb_bus( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
  static void got_pg2bus( Widget, XtPointer, XmSelectionBoxCallbackStruct * ); // 89294

};

// scopeLevels sheet 12-19-03 MEM
class scope_frame : public SpreadsheetInterface
{
protected :
  EVD_SetupDef *datasource;
  evm_multimenu *m_menu_control; // pop-up menu
  
public : 
  
  scope_frame ();
  ~scope_frame();
  void set_object ( EVD_SetupDef * setdef); 
  EVD_SetupDef *get_object() {return datasource;}
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp, SHUndoEvent*);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp ); 
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void resync_size();
  void PostBGMenu(int , int, XEvent * );
  static void do_menu1 ( Widget, XtPointer, XtPointer ); // popup menu callbacks
  static void do_menu2 ( Widget, XtPointer, XtPointer );  
};

enum PATTERN_SUG_ROW
{
    SUG_ROW_RESOLUTION = 0,
    SUG_ROW_VOLT_STEP,
    SUG_ROW_MERGE,  
    SUG_ROW_DISPLAY
};
// setupGlobals sheet 12-19-03 MEM
class sug_frame : public SpreadsheetInterface
{
protected :
  EVD_SetupDef *datasource;
  evm_multimenu *m_menu_control; // pop-up menu
public : 
  
  sug_frame ();
  ~sug_frame();
  void set_object ( EVD_SetupDef * setdef ); 
  EVD_SetupDef *get_object() {return datasource;}
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp, SHUndoEvent*);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp ); 
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int , int, XEvent * );
  static void do_menu1 ( Widget, XtPointer, XtPointer ); // popup menu callbacks
  static void do_menu2 ( Widget, XtPointer, XtPointer );  
};

// hnalband: SPR157790 - removed PE_ROW_RUN_TO_END from enum.
enum PATTERN_EXEC_ROW
{
    PE_ROW_TITLE = 0,
    PE_ROW_EXEC,
    PE_ROW_NUMBER,  
    PE_ROW_COUNTS,
    //PE_ROW_REF_SEG,//AA.
    //PE_ROW_SEG_HEADING,
    PE_ROW_SEGMENTS
};

    
///patternExecute sheet 5-10-03 VG
class pe_frame : public SpreadsheetInterface 
{
protected :
  EVO_PatternDebug *pdd; 
  Boolean enableSingleRowExec; //hnalband: SPR149779 - flag to determine "Single Row Execution" field should be enabled or disabled
public : 
  pe_frame();
  virtual ~pe_frame();
  void set_object ( EVO_PatternDebug * );
  void EnableSingleRowExec(Boolean enable = True) { enableSingleRowExec = enable; } //hnalband: SPR149779 - changes state of enableSingleRowExec member

  EVO_PatternDebug *get_object();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp, SHUndoEvent*);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp ); 
  void FetchCellStyle( int row, int col, SHStyleData *style);
  
  Boolean FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
            int &obscuringRow, int &obscuringCol);        
};

enum MSD_PATTERN_EXEC_ROW
{
    MSD_PE_ROW_TITLE = 0,
    MSD_PE_ROW_EXEC,
    MSD_PE_ROW_NUMBER,  
    MSD_PE_ROW_COUNTS,
    MSD_PE_ROW_LABEL,
    MSD_PE_ROW_RUN_TO_END,
    MSD_PE_ROW_TRIGGER,
    MSD_PE_ROW_START,    
    MSD_PE_ROW_END,
    MSD_PE_ROW_AT_COUNT,
    MSD_PE_ROW_AT_LABEL
};
///patternExecute sheet 5-10-03 VG
class me_frame : public SpreadsheetInterface 
{
 
protected :
    EVO_PatternDebug *pdd; 
    Widget createFindDialog( Widget parent );
    
    Boolean modeMatch(EVD_ExecMSDCollectMode mode, int ss_row);
public : 
  me_frame();
  virtual ~me_frame();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp, SHUndoEvent*);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp ); 
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void DrawCell(int ss_row, int ss_col);
  Boolean FetchCellOverlap(int row, int col, int &toRow, int &toCol,
            int &obscuringRow, int &obscuringCol);
  
  Boolean MouseEvent(int row, int col, XEvent *event);      
};

#define HWMS_NUM_ROWS 5
#define HWMS_NUM_COLS 5
#define HWMS_HEADER_ROW 0
#define HWMS_NAME_COL 0
#define HWMS_STATE_COL HWMS_NAME_COL+1


/// Hardware Multi Site Sheet 01-05-2009 MEM
class HwmsSheet : public SpreadsheetInterface
{
protected:
    EVO_PatternDebug *_pdd;
    SheetAdapter * m_adapter;

    void makeCell(int row, int col);
    void makeAllCells(bool readPatternFlagState = true);
    void flushCache();

public:
    HwmsSheet();
    ~HwmsSheet();

    // causes the flags to be re-read from the hardware
   void set_object ( EVO_PatternDebug * );
   EVO_PatternDebug *get_object();

   void Reload();

   int GetNumOfDisplayRows() {return HWMS_NUM_ROWS;}
   int GetNumOfDisplayCols() {return HWMS_NUM_COLS;}

   Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp, SHUndoEvent*);
   char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp ); 
   void FetchCellStyle( int row, int col, SHStyleData *style);
   void DrawCell(int ss_row, int ss_col);
   Boolean MouseEvent(int row, int col, XEvent *event);      
};

#endif
