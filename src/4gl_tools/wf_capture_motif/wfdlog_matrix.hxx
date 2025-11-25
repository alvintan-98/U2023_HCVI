////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1994 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _wfdlog_matrix_hxx_
#define _wfdlog_matrix_hxx_

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif

#ifndef WFDATA_LOG_HXX
#include <WFDataLog.hxx>
#endif

#ifndef SYMTAB_HXX
#endif

#include <evm_multimenu.hxx>
#include <char_list_xt.hxx>

#ifndef _graphic_prims_hxx_
#include <graphic_prims.hxx>
#endif

#ifndef EV_DIGITALBASE_HXX
#endif

// hnalband: SPR152601
// Removed definitions of ROW_TEXT_PGID,ROW_TEXT_MODE and ROW_TEXT_PPID. 
// Changed values of ROW_TEXT_MODE, ROW_TEXT_NAME, ROW_TEXT_TSCH to 0x04, 0x08, 0x10 appropriately.

#define ROW_TEXT_TSCH    0x10  // tester channel ( integer )
#define ROW_TEXT_NAME    0x08  // name of pin ( string )
#define ROW_TEXT_MUX     0x04  // M or nothing ( char )
#define ROW_TEXT_HEADER  0x02  // tag for header info
#define ROW_TEXT_PROFILE 0x01  // tag for profiler

// moving from an array to a bit field.
// GEO
/*
enum { // 115542 03-25-2008 AE - was a set of #defines - enums are much easier to debug!
   HDR_BIT_NONE       = 0x00000,  // header bit none
   HDR_BIT_NAME       = 0x00001,  // header bit Segment name
   HDR_BIT_CTIME      = 0x00002,  // header bit cummulative time
   HDR_BIT_CYCLE      = 0x00004,  // header bit Cycle number
   HDR_BIT_CPM        = 0x00008,  // header bit Cpm location
   HDR_BIT_CPMO       = 0x00010,  // header bit Cpm offset location
   HDR_BIT_DPM        = 0x00020,  // header bit Dpm location
   HDR_BIT_DPMO       = 0x00040,  // header bit Dpm offset location
   HDR_BIT_PERIOD     = 0x00080,  // header bit Period value
   HDR_BIT_RESULT     = 0x00100,  // header bit pass-fail result
   HDR_BIT_WFTREF     = 0x00200,  // header bit WFT ref
   HDR_BIT_TIMSET     = 0x00400,  // header bit Time set                  - 115542 01-25-2008 AE 
   HDR_BIT_SCAN       = 0x00800,  // header bit scan bit
   HDR_BIT_ACTIONENA  = 0x01000,  // LTXun18410 TRIGNT software integration 
   HDR_BIT_ACTIONBUS  = 0x02000,  // LTXun18410 TRIGNT software integration
   HDR_BIT_PAT        = 0x04000,  // header bit Pattern location          - 115542 01-25-2008 AE 
   HDR_BIT_PATO       = 0x08000,  // header bit Pattern offset location   - 115542 01-25-2008 AE 
   HDR_BIT_LAST       = 0x10000, 
   HDR_BIT_ALL        = (HDR_BIT_LAST - 1) // 115542 03-25-2008 AE 
};
*/
enum { // 115542 03-25-2008 AE - was a set of #defines - enums are much easier to debug!
   HDR_BIT_NONE       = 0x00000,  // header bit none
   //HDR_BIT_NAME       = 0x00001,  // header bit Segment name //AA. SPR148536
   HDR_BIT_CTIME      = 0x00001,  // header bit cummulative time
   HDR_BIT_CYCLE      = 0x00002,  // header bit Cycle number
  
   //HDR_BIT_CPM        = 0x00008,  // header bit Cpm location
   //HDR_BIT_CPMO       = 0x00010,  // header bit Cpm offset location
   //HDR_BIT_DPM        = 0x00020,  // header bit Dpm location
   //HDR_BIT_DPMO       = 0x00040,  // header bit Dpm offset location
  
   HDR_BIT_PERIOD     = 0x00004,  // header bit Period value
   HDR_BIT_RESULT     = 0x00008,  // header bit pass-fail result
   HDR_BIT_WFTREF     = 0x00010,  // header bit WFT ref
  
   //HDR_BIT_TIMSET     = 0x00400,  // header bit Time set                  - 115542 01-25-2008 AE 
  
   HDR_BIT_SCAN       = 0x00020,  // header bit scan bit
   //HDR_BIT_ACTIONENA  = 0x00080,  // LTXun18410 TRIGNT software integration //AA. SPR148536
   //HDR_BIT_ACTIONBUS  = 0x00100,  // LTXun18410 TRIGNT software integration //AA. SPR148536 
   HDR_BIT_PAT        = 0x00040,  // header bit Pattern location          - 115542 01-25-2008 AE 
   HDR_BIT_PATO       = 0x00080,  // header bit Pattern offset location   - 115542 01-25-2008 AE 
   HDR_BIT_LAST       = 0x00100, 
   HDR_BIT_ALL        = (HDR_BIT_LAST - 1) // 115542 03-25-2008 AE 
};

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

// left side bgo of capture display 

// do we need to color the individual text strings ? if so
// well need an array to do it.

class rowhead_bgo : public bgo_frame
{        
   protected :
     int object_row_index;     // back pointer to object
     int num_pins;             // number of pins/header elements being handled
     int row_vsid;             // for coloring per segment 
     char_list_array *strings; // array of row strings 
     char string_defs;          // what strings to display
     char fail_flag;            // did any fail ?

   public : 

      rowhead_bgo( COORD *system, Gcm *GCm );
      ~rowhead_bgo();
      void display ( int x_entry, int y_entry );   // display actual object 
      void resetSafe();
      void connect_profiler( int obj_row, EV_PgidArray &row_pgids ); //  gen the profiler strings
      void connect_header( int obj_row, int header_flags,  //  gen the header row title strings
                           char *segment_name = NULL, int dgtl_ctrl = 999 ); // 101926 VG // 115542 03-04-2008 AE 
      void connect_pgids( int obj_row, EV_PgidArray &row_pgids ); // get the row pgids, gen strings
      void set_string_defs ( char value );  // tell which strings to extract-display
      void set_fail_flag ( int value );
      void set_vsid ( int value );
};


class capture_bgo : public bgo_frame // bgo that displays the captured data/header/etc
{        
   protected :
     int object_row_index;        // back pointer to object
     char_pointer_xyc *bgo_text;  // generic text
     bulk_lines *graphics;        // generic lines, rects

   public : 
      capture_bgo( COORD *system, Gcm *GCm ); 
      ~capture_bgo();
      void display ( int x_entry, int y_entry );   // display actual object 
      void resetSafe();
      void resetLight();//AA.
      int draw_hline ( int color, int start_x_time, int end_x_time, int y_offset ); // for dividers
      int draw_rect ( int color, int start_x_time, int end_x_time ); // for failing cycles
      void add_text ( const char* text, int abs_x, int abs_y, int abs_color, int clip_duration = 32000 );
      char_pointer_xyc *get_bgo_text();  // 3-15-94 VG
      bulk_lines *get_graphics();
      void add_line ( int color, int dash, int x1, int y1, int x2, int y2 );
      void add_frect( int color, int dash, int x1, int y1, int x2, int y2 );
};


class header_icache
{
private:
  double *seg_period_cumm;     // cumulative time per relative cycle
  double *seg_period;          // period time per cycle
  int i_cycles;                // how many cycles in the array
  int virtual_segment_numbre;  // which segment does this belong to
  int stream_handel;           // look it up
public:
  header_icache();
  virtual ~header_icache();
  void Zap(); // clear all contents
  void prep_cycles ( int cycles );
  void set_cumm_time ( int cycle, double period_value );
  void set_combo_time ( int cycle, double, double );
  double get_cumm_time ( int cycle );
  double get_per_time ( int cycle );
  int num_cycles ();
  void DebugDump();
  double get_max_time(); // the "hidden" time that we calc which is at the end of the last period.
  int in_cycle ( float target_time ); // reports which cycle the target time falls in.
  int in_cycle_ ( double target_time ); //AA.
  int get_vsid();
  void set_vsid ( int );
  int get_handle();
  void set_handle ( int );
  int is_cycle_visible (int cycle, double srttime, double stptime );
};

class cycle_builder
{
private:
  double xtime; // time of event
  int vsid;     // virtual segment id
  int cyclenum; // cycle of event
  int passfail; // pass fail state of cycle
public:
  cycle_builder() :  xtime(0.0), vsid(-1), cyclenum(-1), passfail(0) { }
  ~cycle_builder() {} 
  void set_time ( double value ) { xtime = value; }
  void set_vsid ( int value ) { vsid = value; }
  void set_cycle ( int value ) { cyclenum = value; }
  void set_pf ( int value ) { passfail = value; }
  double get_time() { return xtime; }
  int get_cycle () { return cyclenum; }
  int get_vsid () { return vsid; }
  int get_pf () { return passfail; }
};

class time_event_marker 
{
private:
  int m_segment;
  int m_stream;
  int m_event;
  double m_time;
  char *name;
public:
  time_event_marker();
  ~time_event_marker();
  void set_marker ( int str, int ev, int seg, double tim );
  void set_marker ( double tim, int clear_events );
  double get_marker_time();
};

#define NUM_SPLITS 5  // maximum number of screen splits
#define NUM_MARKERS 7 // maximum number of user time markers
class capture_frame;

// time (horizontal) items which are shared between split screens
class time_share_base 
{
private :  // raw data
  EVW_WFDataLog *data_source;        // our datalog object
  Widget ParentPane, hScroll;        // id of pane, horizontal scrollbar widget
  float start_time, stop_time;       // screen ( capture bgo display area )
  double itime_per_pixel;            // how much time a pixel is
  float imax_time;                   // 4-4-94 VG
  float select_marker; // time at the last mouse click 4-14-94 VG
  int select_seg;      // what segment was the select marker set in 10-10-02 VG
  int f_pin, f_cycle; // next fail counters; // hnalband: SPR153682 - changed from nf_cycle, nf_pin to f_cycle, f_pin.
  PointerKeeper<time_event_marker> et_marks;  // array of user markers
  PointerKeeper<time_event_marker> frame_times;  // array of frames
  PointerKeeper<cycle_builder> fail_cycles; // array of failing seg:cycles
  PointerKeeper<header_icache> iseg_periods;  // array of header time caches
  char row_display; // what things to display in the row heads
  int header_bits; // composition of what to display in a header stream.
  capture_frame *split_frames[NUM_SPLITS];
  int selected_sheet; // sheet which was last operated upon
  int col0_width; // save column 0 width for resize & create functions.

protected :

  // some internal methods
  void set_start_time ( float );  
  void set_stop_time ( float );
  void set_tpp( double );
  void collect_fails ();
  void collect_frames();
  void collect_headers();

public:
  time_share_base ();
  ~time_share_base ();
  EVW_WFDataLog *get_object();
  void Zap();
  void set_widgets ( Widget pain, Widget hsb );  
  Widget getHsb() { return hScroll; }

  // the "app_" prefix denotes a service request, rather than data access,
  // it is also expected that the class will then effect the hcage in all 
  // screen splits present.

  // sheet related methods
  void app_load_object ( EVW_WFDataLog * ); // will relay to sheets
  int app_add_sheet(); // add screen split
  void app_remove_sheet( capture_frame * ); // remove screen split
  capture_frame *app_get_sheet (int);
  capture_frame *app_selected_sheet ();
  int app_selected_sheet_num ();
  void app_select_sheet ( capture_frame * );
  void app_fix_sheets(); // geometry change, tell indiv frames to eval changes and update.
  void app_update_draw_list( int dowhat = 3 ); // geometry change, tell indiv frames to eval changes and update.
  void app_col_resize( int); // internal size change, tell indiv frames to sync up.
  int app_get_col0 ();  // request the current col 0 width

  void app_row_info ( char );  // row (col -1) contents flags
  char app_row_info();
  int app_header_info();
  void set_header_flag ( int flag_mask );
  void unset_header_flag ( int flag_mask );
  void clear_header_flag ( ); // 115542 01-29-2008 AE 
  int get_header_flag ( int flag_mask, int digital_control ); // 115542 01-25-2008 AE 

  void app_change_tpp ( double ); // basic time methods
  void app_change_start ( double );
  void app_set_max_time( float );
  inline float app_start_time() { return start_time; }
  inline float app_stop_time() { return stop_time; }
  inline double app_tpp() { return itime_per_pixel; }
  float app_max_time();
  void horz_scrollbar_to_current_stats();
  void zoom_range ( double srt, double stp ); // 10-30-02 VG

  void app_set_select_time ( float, int ); // the select marker
  float app_select_time();
  int app_select_seg();

  int app_num_markers();  // user markers
  double app_marker_time ( int );
  void app_user_marker_time ( int, double ); 
  time_event_marker* app_get_user_marker ( int );
  void app_reset_user_markers( int ); 

  int app_num_headers(); // header caches
  void app_prep_cumm_time( int segment, int handle, int num_cycles );
  double app_cumm_time ( int segment, int relative_cycle_number );
  double app_per_time ( int segment, int relative_cycle_number );
  void app_cumm_time( int segment, int relative_cycle_number, float cytime );
  void app_combo_time( int segment, int relative_cycle_number, float per, double cumm );
  int app_is_cumm_valid (int segment);  // is the segment's time values populated?
  int app_cumm_cycles (int segment);  // is the segment's time values populated?
  int app_time_in_cycle (int segment, float timex );  // time to cycle conversion
  int app_time_in_cycle_ (int segment, double timex );  //AA.
  double app_max_time ( int segment ); // report largest time in stream 
  int app_is_cycle_visible ( int segment, int, double, double ); // is cycle in time range?
  int app_handle ( int segment );
  int app_vsid ( int segment );

  int app_num_fails(); // fail detection subsystem
  int app_next_fail_pin( int );
  int app_next_fail_cycle( int );

  int app_nearest_fail_cycle(int direction); // hnalband: SPR153682

  int app_num_frames(); // frame line generation subsystem
  void app_add_frame_time ( double ); 
  double app_frame_time ( int );

  static void scroll_horiz(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  static void pain_handler ( Widget widget, XtPointer , XEvent *); 

};


class capture_frame : public matrix_frame
{
  protected :
  // unique data elements:
     EVW_WFDataLog *data_source;        // our datalog object
     Widget container; // scrolled window that holds the sb & da.
     Widget vScroll;                    // id of vertical scrollbar widget
     Widget dArea;                      // id of drawing area widget
     evm_multimenu *menu_control;       // 4-12-94 VG
     capture_bgo **cb_cache;            // cache of capture_bgos
     rowhead_bgo **rh_cache;            // cache of rowhead_bgos
     int max_cb_cache, max_rh_cache;    // length of cache
     int last_cb_cache, last_rh_cache;  // length of cache
     int locked_header_stream; // handle of the row -1 header
     int last_x_pixel;                  // 4-13-94 VG
     int share_handle;  // index in time_share_base sheet array.
  
     time_share_base *time_base; // sharable time elements:

     static int ObjectCount;//AA. 31.05.2013
     int m_lastSelPRow;//AA. last selected row for which changeheader is called
     int m_last_row;  //147730 last row accessed, to select pins in waveformtable

  public :
  capture_frame ( Gcm *lgcm, Widget pain_parent, time_share_base *time_info ); // constructor
  ~capture_frame();  // destructor
  Widget getTop() { return container; }
  Widget getVsb() { return vScroll; }
  Widget getDa()  { return dArea; }
  Gcm *get_gcm() { return ( local_gcm ); }
  time_share_base* get_time_base() { return time_base; }
  evm_multimenu *get_menus();  // 4-12-94 VG
  iCOORD* get_local_coord ();
  void set_time_base (time_share_base* ); // sharable resource to enable split screens  
  
  void clearWindow();  
  void setWindowExtents ( int width, int height, int update_on_shrink = True );
  void simpleConnect(); 
  void layoutMatrix();
  void update();
  void draw_list();  // 9-14-94 VG
  void flush_bgo_cache(); // needed to clear cache to install new colors/fonts?  9-17-93 VG
  bgo_frame* userCreateBgo();
  bgo_frame* getBgo ( int at_index );
  capture_bgo *get_cp_bgo();
  rowhead_bgo *get_rh_bgo();
  
  EVW_WFDataLog *get_data_source ();  
  void load_data_source ( EVW_WFDataLog *local_dlog = NULL );
  int get_dgtl_ctrl(); // 115542 01-25-2008 AE
  void reload_data_source ();
  void unpack_streams_4 ( int row, capture_bgo *bgo );//AA.
  void unpack_pins ( int row, rowhead_bgo *bgo );
  void vert_scrollbar_to_current_stats();
  int DragStart ( int xpos, int ypos, int modifier_key = False ); 
  void DropSiteUpdate ( int xpos, int ypos, int modifier_key = False );
  
  int print_header_line_1 (int bit, char *buff, int &num_strs, int chth, Boolean msd,
                         capture_bgo *bgo, int vsid, int count, int render_color, 
                         int xpix, int srtpix, int clippix, double curr_time, int cycle_num ,
                           double iRatio);//AA.
  
  static void x_events ( Widget dav, XtPointer lframe, XEvent *event );  // event handler
  static void scroll_vert(Widget sbv, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  static void dlog_marker_menu ( Widget, XtPointer, XtPointer ); // global omb ops
  
  void set_locked_header ( int stream_handl );
  int get_locked_header();
  int select_nearest_event ( int to_marker, int run_silent = False, double opt_time = TR_NO_FLOAT );
  int marker_report ( char_list_xt * ); 
  void draw_time_markers();
  void draw_frame_times();
  void marker_math ( int omb1, int omb2, int omb3, Widget text );
  
  void data_source_init_peek(); // collect size rows, collect max time, frame times, ONLY DO ONCE!
  int to_pix ( float real_time );  // 3-7-94 VG
  int get_last_x_pixel() { return ( last_x_pixel ); }  // 4-13-94 VG
  void set_last_x_pixel( int value ) { last_x_pixel = value; }  // 4-13-94 VG
  static void scroll_horz(Widget sbh, XtPointer lframe, XmScrollBarCallbackStruct *acs );
  void draw_select_marker();              // 9-14-94 VG
  double get_seg_cumm_time ( int segment, int relative_cycle_number );
  int seg_cumm_cycles (int segment);  // is the segment's time values populated?
  int seg_time_in_cycle (int segment, float timex );  // time to cycle conversion
  int seg_time_in_cycle_ (int segment, double timex );  //AA. time to cycle conversion
  int seg_is_cycle_visible  ( int segment, int, double, double ); // is cycle in time range?
  int get_cycle_usage ( char_list_xt * ); // for goto cycle

  void stopDragArea( int current_x, int current_y, int modifier_key );
  void row_pin_report(); // click on a row, get a fortune.
  void setHeight( int row, int height );  // LTXun25493 enforce minimum row height

  void fix_popup_menus ( int vlsi = True ); // 101926

  void draw_one(int iRatio, double time_1, double time_2, int count, int numev, 
                             EVW_WFCEventData last_cell, EVW_WFCEventData event_cell, 
                             capture_bgo *bgo, int render_color,
                             int top, int middle, int bottom, int xpix,
                             double scopehi,double scopelo, int startY ,int endY,
                              int last_startY, int last_endY, int vsid, int chth );//AA.
  void draw_header_cycles(capture_bgo *bgo, int iRatio );//AA.
  void draw_profiler(capture_bgo *bgo);//AA.
  void ChangeHeader(); //AA.
  void ResetLastSelPRow() { m_lastSelPRow = -1; }//AA.
  void SetLastRow( int rownum ); // 147730 set last accessed row that is not -1
  int GetLastRow () const;    // 147730 get last accessed row as fliter for waveformtable display

  void GetRowsRange(int& rangeStart, int& rangeEnd); // hnalband: SPR153682 - determing visible rows rnage.
};

/* ----------------------------------------------------------------------
            S I G N A L _ L U T   B E G I N S  H E R E !
   ----------------------------------------------------------------------*/
// the following code supports the exportation of the capture to a vcd file.
//  86384 05-11-2004 MEM

// one for each pin/stream/signal in the capture
class row_id
{
private:
  char *name;     // signal name/pin name.
  char *vcd_id;   // vcd identifier for the signal name.
  int stream_id;  // stream identifier for the capture.
public:
  row_id( const char *pin_name,  const char *vcd_signal_name, int capture_stream_id );  

  virtual ~row_id();
  void set_name ( const char *);
  void set_vcd_id( const char *);
  void set_stream_id ( int );
  char *get_name() {return name;};
  char *get_vcd_id(){return vcd_id;};
  int get_stream_id(){return stream_id;};
};


class name_lut : public pointer_base
{
private:
  char *module_name;   // module name, probably capture object name?
  row_id* alloc_node (const char *pin_name,  const char *vcd_signal_name, int capture_stream_id);
  void dealloc_node ( int at_index );

public:
    name_lut(const char * module_name);
    ~name_lut();

  void insert_row_id ( int position, const char *pin_name, const char *vcd_signal_name, int capture_stream_id ); // inserts a new rowid 
  void write_vcd_table(FILE*fout);
  void set_module_name( const char *mod_name );
  char * get_module_name( ){return module_name;}

};
  
class state_change
{
private:
  char *state_vcdalias; // state and vcd_alias.
  double time_id;       // vcd identifier for the signal name.
public:
  state_change(  char *state_change, double the_time );  

  virtual ~state_change();
  void set_state_vcd_alias ( char *);
  void set_time_id ( double );
  char *get_state_vcd_alias() {return state_vcdalias;};
  double get_time_id(){return time_id;};
};


class state_lut : public pointer_base
{
private:
  state_change* alloc_node (char *vcd_info, double the_time);
  void dealloc_node ( int at_index );

public:
    state_lut(){};
    ~state_lut();
    void write_vcd_vars(FILE*fout);
    void insert_state_change( int position, char *vcd_info, double the_time ); // inserts a new state_change

};
#define STATE_RESOLUTION 0.000000000001
class signal_lut
{
private:
    state_lut* stlut;  // ptr_base of state changes
    name_lut* nlut;    // ptr_base of names
    char * time_scale; // overall timescale
    char * version;    // tool version
    char * date;       // capture date

    void write_vcd_header(FILE*fout);
    void write_vcd_table(FILE*fout);
    void write_vcd_vars(FILE*fout);
public:
    signal_lut(char * ver, const char * ts, char *dt, const char * mod_name);
    ~signal_lut();

    void insert_row_id ( int position, const char *pin_name,  char *vcd_signal_name, int capture_stream_id ); // inserts a new rowid 
    void insert_state_change( int position, char *state_change, double the_time ); // inserts a new state_change 

    Boolean save_to_file( char * filename );
    state_lut * get_state_lut() {return stlut;} // signal_lut still owns it
    name_lut * get_name_lut() {return nlut;}    // signal_lut still owns it

    void set_version(char*);
    void set_time_scale(const char*);
    void set_date(char*);

    char* get_version(){return version;};
    char* get_time_scale(){return time_scale;};
    char* get_date(){return date;};
};

#endif

