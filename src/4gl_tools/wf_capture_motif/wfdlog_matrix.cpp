///////////////////////////////////////////////////////////////////////////////////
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
// 2-23-93 VG
// 2-17-2000 EH add Analog waveform
// define FILLED_RECTS 1


#define MINIMUM_ROW_HEIGHT 14
#define HEADER_COL_MINIMUM_WIDTH 50  // hnalband: SPR155205 - Minimum width for pin header column.
#define COMPRESS_EVENTS_LIMIT 20
#define BIG_ENOUGH   10
#define MENU_CORNER  0
#define MENU_HEADER  1
#define MENU_ROW     2
#define MENU_STREAM  3
#define MENU_MARKER  4
#define MENU_STICKY  5  // LTXun25794, 2-21-03 VG
#define MENU_MAX     6
#define CHTH 15  // capture header text height, should be determined by font height + font descent
#define SEG_0 -1  // hack i t, hard code it for now. -1 means seek ref OR 1st seg.
#define SEG0_COLOR   17

#define DEF_DRIVE_SIZE    24 // orig 17
#define DEF_RESP_SIZE     24
#define DEF_SCOPE_SIZE    24 // orig 40
#define DEF_PROFILER_SIZE 21
#define DEF_HEADER_SIZE   8
#define DEF_NONE_SIZE     7

#ifndef MAX
#define MAX(x,y)    ((x)>(y)?(x):(y))
#endif

int row_height_sizes[16] =
{
  0,  // 0 - put in LTX default size values.
  MINIMUM_ROW_HEIGHT, // 1
  17, // 2
  20, // 3
  25, // 4
  30, // 5
  36, // 6
  44, // 7
  56, // 8
  68, // 9
  72, // 10
  88, // 11
  100, // 12
  250, // 13
  400, // 14
  800 // 15
};


#ifndef _wfdlog_matrix_hxx_
#endif
#ifndef CPGID_HXX
#endif
#ifndef PATTERNLV_HXX
#endif
#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif
#include <Xm/TextF.h>
#include <Xm/DrawingA.h>
#include <Xm/ScrolledW.h>
#include <X11/cursorfont.h>
#include <Xm/PanedW.h>
#include <Xm/SashP.h>
#include <Xm/PanedWP.h>
#ifndef TOOL_GLOBALS_HXX
#include <tool_globals.hxx>
#include "4gl_tools/wf_capture_motif/wfdlog_matrix.hxx"
#endif

using namespace std;

//  Note this : ->FindEvent ( t1 );  looks for the 1st event BEFORE t1 ! believe it or not.
//    so ->FindEvent ( t1, EVW_WF_BACKWARD ); will seek the first event AFTER t1.
//    Timing is everything.

double LastScaleGlobal = 1.0; // for back zooming as per DVO request 4-1-97 VG
int last_pixel = -1, last_pixel_width = -1, compress_gate = False;  // for event compressor 4-1-97 VG
extern ev_SiteNumber siteNumber;  // 2-3-95 VG
extern int evnt_period, evnt_frame; // 10-17-02 VG
extern Gcm *gcm;
extern Cursor paneHc;
// 115542 01-29-2008 AE begin
extern time_share_base *global_tsb;
extern void wfc_create_translation_tables();
extern void wfc_destroy_translation_tables();
extern int wfc_header_table_bit(int idx);
extern const char *wfc_header_table_name(int idx);
extern int wfc_header_table_size();
extern int get_enabled_header_bits(int dgtl_ctrl);
extern int ti2mi(int ti, int dgtl_ctrl);
extern int mp2ti(int ti, int dgtl_ctrl);
extern int mask_out_disabled_header_bits(int header_bits, int dgtl_ctrl);
extern Boolean is_vlsi(int dgtl_ctrl);
extern Boolean is_msd(int dgtl_ctrl);
extern Boolean is_msdi(int dgtl_ctrl);
extern int get_digital_control(EVW_WFDataLog *dataLog=NULL);
// 115542 01-29-2008 AE

EXTERN_FUNCTION( long random, ());

void dlog_corner_menu ( Widget, XtPointer, XmAnyCallbackStruct * );  // 4-12-94 VG in datalog_support.cxx
void dlog_header_menu ( Widget, XtPointer, XmAnyCallbackStruct * );  // 4-12-94 VG in datalog_support.cxx
void dlog_sticky_menu ( Widget, XtPointer, XmAnyCallbackStruct * );  // 4-12-94 VG in datalog_support.cxx
void dlog_row_menu ( Widget, XtPointer, XmAnyCallbackStruct * );  // 4-12-94 VG in datalog_support.cxx
void dlog_stream_menu ( Widget, XtPointer, XmAnyCallbackStruct * );  // 4-12-94 VG in datalog_support.cxx
void draw_transition ( capture_bgo *bgo, UTL_StateType before, UTL_StateType after, int center_x,
  int hi, int tri, int lo, int color, int trans_width );
void draw_state ( capture_bgo *bgo, UTL_StateType state, int x1, int x2, int Hi, int Tri, int Lo, int color );
void draw_ptext ( capture_bgo *bgo, UTL_StateType xstate, int handle_desc, int handle_file, int handle_line, int color, int y1, int minx, int x1, int x2 ); // 1-10-97 VG
void draw_pstate ( capture_bgo *bgo, UTL_StateType state, int x1, int x2, int Hi, int Tri, int Lo, int color );
void draw_text ( capture_bgo *bgo, UTL_StateType xstate, const char *text , int color, int y1, int minx, int x1, int x2 ); // 1-10-97 VG
void gen_time_per_screen( double ); // 5-27-94 VG
void set_watch_cursor(); // in enVisionInit.cxx
void reset_tool_cursor ();
void UpdateStatus(const char *msg);
int draw_htext ( capture_bgo *bgo, char *text, int color, int y1, int minx, int x1, int x2 ); // header text 9-19-02 VG
void draw_hperiod ( capture_bgo *bgo, int x1, int x2, int Hi, int Tri, int Lo, int color );
void draw_hbar ( capture_bgo *bgo, int x1, int x2, int Hi, int color ); // 10-16-02 VG


time_event_marker::time_event_marker():
  m_time(TR_NO_FLOAT),
  m_segment(-1),
  m_stream(-1),
  m_event(-1),
  name ( NULL)
{
}
time_event_marker::~time_event_marker()
{
  if ( name ) delete [] name;
  name = NULL;
}

void time_event_marker::set_marker ( int str, int ev, int seg, double tim )
{
  m_time = tim;
  m_segment = seg;
  m_stream = str;
  m_event = ev;
}

void time_event_marker::set_marker ( double tim, int clear_events )
{
  m_time = tim;
  if ( clear_events )
    {
      m_segment = -1;
      m_stream = -1;
      m_event = -1;
    }
}
double time_event_marker::get_marker_time()
{
  return m_time;
}

//   #####    ####   #    #  #    #  ######    ##    #####
//   #    #  #    #  #    #  #    #  #        #  #   #    #
//   #    #  #    #  #    #  ######  #####   #    #  #    #
//   #####   #    #  # ## #  #    #  #       ######  #    #
//   #   #   #    #  ##  ##  #    #  #       #    #  #    #
//   #    #   ####   #    #  #    #  ######  #    #  #####
//
//  int object_row_index;     // back pointer to object
//  int num_pins;             // number of pins being handled
//  char_list_array *strings; // array of row strings
//  char string_defs;          // what strings to display

rowhead_bgo::
rowhead_bgo( COORD *system, Gcm *GCm )
           : bgo_frame ( system, GCm  )
{
  setType ( BGO_FRAME_TYPE + 236  );
  setFont ( GCM_FONT_1 );
  strings = NULL;
  string_defs = 0xff;
  object_row_index = -1;  // back pointer to object
  num_pins = 0;           // number of pins being handled
  fail_flag = 0;
}

rowhead_bgo::~rowhead_bgo()
{
  delete strings;
  strings = NULL;
};

void rowhead_bgo::display ( int x_entry, int y_entry ) // display actual object
{
  int colSize = (strings ? (strings->get_cols() > 6 ? strings->get_cols() : 6) : 6);
  int col_orig[colSize];  // for text divisions
  memset( col_orig, 0, sizeof( col_orig ));

  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( identity[RO_COLOR] ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else if ( identity[BGO_SELECT] > 0 ) //  normal display object
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( identity[SELECT_COLOR] ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else if ( fail_flag )  //  error display!
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( 6 ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else
    XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

  if ( strings )  // as of 3-22-94, we are alway expecting 5 columns with columns 0,1,3,4 being fixed in
    {               // width, with column 2 ( pinName ) taking all other avaliable space.
      int cols =0, rows = 0;
      char *str = NULL;

      //hnalband: SPR152049 - shifted col_orig values by 60 in cases where were overwriting issue.
      //hnalband: SPR152601 - removed cases for ROW_TEXT_PGID,ROW_TEXT_MODE and ROW_TEXT_PPID. Do not need these columns anymore.
      //                      there will be only 3 columns.
      int littleIndent = 4, bigIndent = 24 ; // hnalband: SPR158931 - added space between ROW_TEXT_TSCH and ROW_TEXT_NAME.
      if ( (string_defs & ROW_TEXT_TSCH)
       && (string_defs & ROW_TEXT_NAME) )
    {
      col_orig[0] = Rect[0].x + littleIndent; // hnalband: SPR155205 Position is being set depending on the width of pin header column. hnalband: SPR158931
      col_orig[1] = Rect[0].width / 2 + bigIndent; // hnalband: SPR155205 Position is being set depending on the width of pin header column. hnalband: SPR158931
    }
      else if ( (string_defs & ROW_TEXT_TSCH) )
    {
      col_orig[0] = Rect[0].x + littleIndent; // hnalband: SPR155205 Position is being set depending on the width of pin header column. hnalband: SPR158931
      col_orig[1] = 0;
    }
      else if ( (string_defs & ROW_TEXT_NAME) )
    {
      col_orig[0] = 0;
      col_orig[1] = Rect[0].x + littleIndent; // hnalband: SPR155205 Position is being set depending on the width of pin header column. hnalband: SPR158931
    }
      else if ( string_defs & ROW_TEXT_HEADER ) // were only expecting a single column.
    {
      col_orig[0] = 0; col_orig[1] = 0;
      col_orig[2] = 0; col_orig[3] = 0;
      col_orig[4] = 0;
    }
      else
    {
      col_orig[0] = 0;
      col_orig[1] = 0;
    }

    if ( string_defs & ROW_TEXT_MUX ) // extract and report mux  M or nothing, expecting 1 char
    {
        col_orig[2] = Rect[0].width - 16;
    }

      Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_4 );   // change font in GC3
      if ( row_vsid > 0 ) // exception - has row vsid encoded
    {
      int rot_vsid = row_vsid % 6; // rotate segment colors 12-5-02 VG
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( rot_vsid+SEG0_COLOR ) );
    }
      else // do the usual thing.
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( identity[TEXT_COLOR] ) );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );

    for ( rows = 0; rows< strings->get_rows(); rows++)
    {
      if ( strings->get_row_color(rows) > -1 ) // exception - has vsid id encoded
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
                 Gcmo->get_color( strings->get_row_color(rows) + SEG0_COLOR ) );   ///////// is this right?
      int colsCnt = strings->get_cols();
      // protect against out-of-bounds for col_orig[cols] below
      int maxOrig = sizeof(col_orig) / sizeof(int);
      int maxLoop = (colsCnt > maxOrig) ? maxOrig : colsCnt;
      for ( cols=0; cols < maxLoop; cols++)  // and render
      {
        str = strings->get_strings ( rows, cols );
        if ( str )
        {
          if (rows == 1 && colsCnt > 1)
            continue;
          XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                x_entry + col_orig[cols],
                y_entry + (( Gcmo->get_font_height ( identity[BGO_FONT] ) * (rows+1) ) + 4 ),
                str, strlen(str) );
        }
      }
    }
  }

  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), Gcmo->get_color( identity[BORDER_COLOR] ) );
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
              Rect[0].x, Rect[0].y+Rect[0].height-2,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
  if ( !(string_defs &ROW_TEXT_HEADER) ) // draw wave rezise zone...
  {
      XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
          Rect[0].x, Rect[0].y+Rect[0].height-1,
          Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-1 );// bottom side
      XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
          Rect[0].x, Rect[0].y+Rect[0].height-3,
          Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-3 );// bottom side
      XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
          Rect[0].x, Rect[0].y+Rect[0].height-4,
          Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-4 );// bottom side
    }
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
              Rect[0].x+Rect[0].width-2, Rect[0].y,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
              Rect[0].x+Rect[0].width-3, Rect[0].y,
              Rect[0].x+Rect[0].width-3, Rect[0].y+Rect[0].height-2 );// Right side +1
}

void rowhead_bgo::resetSafe() // reset contents for re-use
{
  delete [] strings;         // dump arrays
  strings = NULL;
  object_row_index = -1;   // back pointer to object
  num_pins = 0;            // number of pins being handled
  string_defs = 0;
  fail_flag = 0;
  identity[BGO_SAFE] = False;       // make bgo undisplayable
  identity[BGO_SELECT_DISABLE] = 0; // not disabled
  identity[BGO_SELECT] = 0;         // unselected
  labelString ( NULL );             // fast dump of string
  identity[BGO_FG] = 12;
  identity[BGO_BG] = 11;
  row_vsid = -1;             // revert to old behavior
}

void rowhead_bgo::set_fail_flag ( int value )
{
  fail_flag = value;
}

void rowhead_bgo::set_vsid ( int value )
{
   row_vsid = value;
}

// Generate the header row title strings.
//
// 115542 01-28-2008 AE
// Rewrote to use table.
void rowhead_bgo::connect_header( int obj_row, int /*header_flags*/, char *segment_name, int dgtl_ctrl )
{
  if (!global_tsb) {
     return;
  }

  // see what the user wants to view, hookup the title strings.
  int num_strs = 0;
  object_row_index = obj_row;
  string_defs = ROW_TEXT_HEADER; // tag as header

  if ( strings == NULL ) {  // 3-5-94 VG   // LTXun25811 missing header titles, this data
     strings = new char_list_array( 32, 1 ); // struct doesnt expand automatically! 2-28-03 VG
  }
  int sz = wfc_header_table_size();
  for (int idx = 0; idx < sz; ++idx) {
     if (ti2mi(idx, dgtl_ctrl) >= 0) { // valid menu entry
        int bit = wfc_header_table_bit(idx);
        boolean bShow = global_tsb->get_header_flag(bit, dgtl_ctrl) != 0;
        if (bShow) {
           char *str = NULL;
           //if (bit == HDR_BIT_NAME) {//AA. SPR148536
           //   str = segment_name ? segment_name : (char*)"";
           //} else {
              str = (char*)wfc_header_table_name(idx);
           //}
           strings->set_strings (num_strs, 0, str);
           num_strs++;
        }
     }
  }
  num_pins = num_strs; // inc the inside info
}

void rowhead_bgo::connect_profiler( int obj_row, EV_PgidArray &row_pgids  )
{ // get the row pgids, gen strings
  char buff[64];
  int pins = 0, pgid_num = row_pgids.LargestDefined () + 1;
  object_row_index = obj_row;
  TR_DEBUG2 ( LWF_TOOL, BIT_18, 0, " rowhead_bgo::connect_profiler (%d) site= %d", obj_row, siteNumber );
  SharedMemory::lock shmLock;
  if ( strings == NULL )  // 3-5-94 VG
    strings = new char_list_array( pgid_num, 8 );

  for ( pins = 0; pins <pgid_num; pins ++ )
    {
      sprintf ( buff, "Level %d", (int)row_pgids[pins] );
      if ( string_defs & ROW_TEXT_TSCH ) // extract and report tester channel, ie, level
        strings->set_strings ( pins, 0, buff );
      else strings->set_strings ( pins, 0, "" );
    }
}

//hnalband: SPR152601 - removed cases for ROW_TEXT_PGID,ROW_TEXT_MODE and ROW_TEXT_PPID. Do not need these columns anymore.
void rowhead_bgo::connect_pgids( int obj_row, EV_PgidArray &row_pgids  )
{ // get the row pgids, gen strings
  char buff[64];
  int pgid_num = row_pgids.LargestDefined () + 1;
  int arg_position = 0 ;
  object_row_index = obj_row;
  EVO_PinType *pintype = NULL;
  TR_DEBUG2 ( LWF_TOOL, BIT_18, 0, " rowhead_bgo::connect_pgids(%d) site=%d", obj_row, siteNumber );
  SharedMemory::lock shmLock;
  if ( strings == NULL )  // 3-5-94 VG
    strings = new char_list_array( pgid_num, 8 );

  for ( int pins = 0; pins <pgid_num; pins ++ )
    {
      arg_position = 0;
      EV_Pgid temp_pgid = EV_Pgid ( row_pgids[pins] );  // get pgid value
      pintype = temp_pgid.GetEVO_PinType();
      if ( string_defs & ROW_TEXT_TSCH ) // extract and report tester channel
    {
      if (temp_pgid.IsTCh()) {
          strings->set_strings ( pins, arg_position++, temp_pgid.GetTCStr( siteNumber ) );  // multisite 2-3-95 VG
      }
      else {
          strings->set_strings ( pins, arg_position++, temp_pgid.GetTCStr( siteNumber ) );  // multisite 2-3-95 VG
      }
    }
      else strings->set_strings ( pins, arg_position++, "" );

      if ( string_defs & ROW_TEXT_NAME ) // extract and report  name of pin

      // If temp_pgid.IsTCh == TRUE than this pin is a generated pgid, i.e. a non user pgid.
      // For the Source Synchronous (SS) project adjacent pgids are generated and stuffed into
      // the wfdatalog object. These generated pgids GetName function returns "TCh_<tpin>"
      // which is undesired. Instead we need to show the true SS pin's name in capture.
      // Henk 9/24/2003
      if (temp_pgid.IsTCh())
          strings->set_strings ( pins, arg_position++, temp_pgid.GetAdjacentPinName( siteNumber ) );
      else
          strings->set_strings ( pins, arg_position++, temp_pgid.GetName() );

      if ( string_defs & ROW_TEXT_MUX ) // extract and report mux  M or nothing
    {
      if ( pintype )
        {
          if ( pintype->GetMux() ) strings->set_strings ( pins, arg_position++, "M" );
          else strings->set_strings ( pins, arg_position++, "" );
        }
      else strings->set_strings ( pins, arg_position++, "" );
    } else strings->set_strings ( pins, arg_position++, "" );

    }
}

void rowhead_bgo::set_string_defs ( char value )  // tell which strings to extract-display
{
   string_defs = value;
}



//    ####     ##    #####    #####  #    #  #####   ######
//   #    #   #  #   #    #     #    #    #  #    #  #
//   #       #    #  #    #     #    #    #  #    #  #####
//   #       ######  #####      #    #    #  #####   #
//   #    #  #    #  #          #    #    #  #   #   #
//    ####   #    #  #          #     ####   #    #  ######
//     int object_row_index;     // back pointer to object

capture_bgo::
capture_bgo( COORD *system, Gcm *GCm )
           : bgo_frame ( system, GCm  )
{
  setType ( BGO_FRAME_TYPE + 237 );
  setFont ( GCM_FONT_1 );
  object_row_index = 0;     // back pointer to object
  bgo_text = NULL;
  graphics = NULL;
}

capture_bgo::~capture_bgo()
{
   delete graphics;
   delete bgo_text;
}

void capture_bgo::display ( int x_entry, int y_entry )   // display actual object
{
  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;       // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( identity[RO_COLOR] ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
  }
//  else if ( identity[BGO_SELECT] > 0  ) //  normal display object
//  {
//    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( identity[SELECT_COLOR] ) );
//    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
//  }
///////// this was annoying, removed 8-16-94 VG
  else
    {
      if ( graphics )
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(WAVEBG) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
      else
    XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );
    }

  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( GCM_BLACK ) );

   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), Gcmo->get_color( identity[BORDER_COLOR] ) );
   XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
      Rect[0].x, Rect[0].y+Rect[0].height-2, Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
   XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
      Rect[0].x+Rect[0].width-2, Rect[0].y,   Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side

   int num_streams = 0, stream_x = 0, events_x = 0;
   GC *gcv = NULL;
   if ( graphics )
   {
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

      num_streams = graphics->get_array_length();
//      fprintf ( stderr, "capture_bgo::display() graphics = 0x%X, num_streams %d\n", graphics, num_streams );
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
      {
         events_x = graphics->n_rects( stream_x );
         if ( events_x > 0  )
         {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( graphics->n_color( stream_x ) ) );
#ifdef FILLED_RECTS
            XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                              graphics->i_rects( stream_x ), events_x );
#else // do it the DVO way...
            XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                              graphics->i_rects( stream_x ), events_x );
#endif
         }
      }
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
      {
         events_x = graphics->n_lines( stream_x );
         if ( events_x > 0  )
         {
            if ( graphics->n_dash ( stream_x ) ) gcv = Gcmo->get_GC(GCM_6);
              else gcv = Gcmo->get_GC(GCM_4);
            XSetForeground ( Gcmo->get_display(), (GC)gcv, Gcmo->get_color( graphics->n_color( stream_x ) ) );
            XDrawSegments ( Gcmo->get_display(), Cso->swid, (GC)gcv,
               graphics->i_lines( stream_x ), events_x );
         }
      }
   }
   if ( bgo_text )
   {
      char *str = NULL;
      Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_4 );   // change font in GC3
      num_streams = bgo_text->get_array_length();
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
      {
         str = bgo_text->get_string( stream_x );
         if ( str )
         {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( bgo_text->get_color(stream_x) ) );

            // these lines should clip the text in the header of the waveform area 6-9-94 VG
            Rect[0].x =  bgo_text->get_x(stream_x);
            Rect[0].width = bgo_text->get_clip(stream_x)+1;
            /* if ( Rect[0].width < 0 ) Rect[0].width = 1;
            Rect[0].width = 20; */
            XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );

            XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
               bgo_text->get_x(stream_x), bgo_text->get_y(stream_x), str, strlen ( str ) );

            TR_DEBUG5 ( LWF_TOOL, BIT_18, 0, "string %d of %d = %s at %d, %d", stream_x, num_streams, str,
               bgo_text->get_x(stream_x), bgo_text->get_y(stream_x) );
         }
      }
   }
}

void capture_bgo::resetSafe()
{
   identity[BGO_FG] = 12;
   identity[BGO_BG] = 11;
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   labelString ( NULL );             // fast dump of string
   if ( bgo_text ) { delete bgo_text; bgo_text = NULL; }
   if ( graphics ) { delete graphics; graphics = NULL; }
   bgo_text = new char_pointer_xyc();
   graphics = new bulk_lines();
}

void capture_bgo::resetLight()//AA.
{
   //identity[BGO_FG] = 12;
   //identity[BGO_BG] = 11;
   //identity[BGO_SAFE] = False;       // make bgo undisplayable
   //identity[BGO_SELECT_DISABLE] = 0; // not disabled
   //identity[BGO_SELECT] = 0;         // unselected
   //labelString ( NULL );             // fast dump of string
   if ( bgo_text ) { delete bgo_text; bgo_text = NULL; }
   if ( graphics ) { delete graphics; graphics = NULL; }
   bgo_text = new char_pointer_xyc();
   graphics = new bulk_lines();
}

void capture_bgo::add_text ( const char* text, int abs_x, int abs_y, int abs_color, int clip_duration )
{
   if ( bgo_text )
     bgo_text->insert_string ( -1, text, abs_x+xPos(), abs_y+yPos(), abs_color, clip_duration );
}


void capture_bgo::add_line ( int color, int dash, int x1, int y1, int x2, int y2 )
{
   if ( graphics )
     graphics->set_line ( color, dash, x1+xPos(), y1+yPos(), x2+xPos(), y2+yPos() );

}

void capture_bgo::add_frect ( int color, int dash, int x1, int y1, int x2, int y2 )
{
   if ( graphics )
     graphics->set_frect ( color, dash, x1+xPos(), y1+yPos(), x2+xPos(), y2+yPos() );
}

// #     # #######  #####
// #     #    #    #     #
// #     #    #    #
// #######    #    #
// #     #    #    #
// #     #    #    #     #
// #     #    #     #####
// header time cache 9-26-02 VG

header_icache::header_icache() :
  seg_period_cumm(NULL),seg_period(NULL),
  i_cycles(0),
  virtual_segment_numbre( -1),
  stream_handel (0)
{
}

header_icache::~header_icache()
{
  Zap();
}

void header_icache::Zap()  // clear all contents
{
  if (seg_period )
    delete [] seg_period;
  if (seg_period_cumm)
    delete [] seg_period_cumm;
  seg_period = 0; // hnalband: SPR156431 - added this assignment.
  seg_period_cumm = 0;
  i_cycles = 0;
}

void header_icache::prep_cycles ( int cycles )
{
  Zap();
  if  ( cycles > 0 )
    {
      seg_period = new double [cycles];
      seg_period_cumm = new double [cycles+1]; // add one because we actually calc
    }
  i_cycles = cycles; // time of the last cycle + 1 start time...
  int nn;
  for ( nn=0; nn<i_cycles; nn++ )
    {
      if (seg_period) seg_period[nn] = 0.0;
      if (seg_period_cumm) seg_period_cumm[nn] = 0.0;
    }
}

// assumes youre going in a
void header_icache::set_cumm_time ( int cycle, double period_value )
{
  if ( cycle >= 0 && cycle < i_cycles && seg_period && seg_period_cumm ) //LTXun26374
    {
      seg_period[cycle] = period_value;
      seg_period_cumm[cycle+1] = seg_period_cumm[cycle] + period_value;
    }
}

void header_icache::set_combo_time ( int cycle, double period_value, double cumm_time )
{
  if ( cycle >= 0 && cycle < i_cycles && seg_period && seg_period_cumm ) //LTXun26374
    {
      seg_period[cycle] = period_value;
      seg_period_cumm[cycle] = cumm_time;

      if ( cycle == i_cycles - 1 ) // get that last duration
    seg_period_cumm[cycle+1] = seg_period_cumm[cycle] + period_value;
    }
}

double header_icache::get_cumm_time ( int cycle )   //LTXun26374
{
  if ( cycle >= 0 && cycle < i_cycles+1 && seg_period_cumm ) // added +1 to get to the true cummulative time extents 2-26-03 VG
    return seg_period_cumm[cycle];
  else return 0.0;
}

double header_icache::get_per_time ( int cycle )
{
  if ( cycle >= 0 && cycle < i_cycles && seg_period )
    return seg_period[cycle];
  else return 0.0;
}

int header_icache::num_cycles ()
{
  return i_cycles;
}

double header_icache::get_max_time()  // the "hidden" time that we calc which is at the end of the last period.
{
  if ( i_cycles > 0 && seg_period_cumm )
    return seg_period_cumm[i_cycles];
  else return 0.0;
}

int header_icache::in_cycle ( float target_time )  // reports which cycle the target time falls in.
{
  int nn = 0;
  if ( seg_period_cumm ) //LTXun26374 capturetool crashes with bad input
    {
      for ( nn=0; nn<i_cycles; nn++ )
    {
      if ( target_time >= seg_period_cumm[nn] && target_time < seg_period_cumm[nn+1] )
        return nn;
    }
    }
  return -1; // wtf - its not happening, d00d.
}

int header_icache::in_cycle_ ( double target_time )  //AA.
{
  int nn = 0;
  if ( seg_period_cumm ) //LTXun26374 capturetool crashes with bad input
    {
      for ( nn=0; nn<i_cycles; nn++ )
    {

        if ( fabs(target_time - seg_period_cumm[nn])<1e-9)//target_time == seg_period_cumm[nn])
          return nn;
        if (fabs(target_time - seg_period_cumm[nn+1])<1e-9)//target_time == seg_period_cumm[nn+1])
          return nn+1;

      if ( target_time >= seg_period_cumm[nn] && target_time < seg_period_cumm[nn+1] )
        return nn;
    }
    }
  return -1; // wtf - its not happening, d00d.
}

int header_icache::is_cycle_visible (int cycle, double srttime, double stptime )
{
  if (seg_period_cumm )
    {
      double c_str = seg_period_cumm[cycle];
      double c_stp = seg_period_cumm[cycle+1]; // what we got
      if ( c_str < srttime && c_stp < srttime ) return False; // trivial test
      if ( c_str > stptime && c_stp > stptime ) return False; // trivial test
      return True;
    }
  else return False;
}
int header_icache::get_vsid()
{
  return virtual_segment_numbre;
}

void header_icache::set_vsid ( int value )
{
  virtual_segment_numbre = value;
}

int header_icache::get_handle()
{
  return stream_handel;
}

void header_icache::set_handle ( int value )
{
  stream_handel  = value;
}

void header_icache::DebugDump()
{
  int nn=0;
  fprintf ( stderr, "header_icache::DebugDump() 0X%tX\n", reinterpret_cast<uintptr_t>(this) ); // 32_to_64_porting
  fprintf ( stderr, " icycles = %d, vsid = %d, stream = %d\n",
        i_cycles,
        virtual_segment_numbre,
        stream_handel );

  if ( seg_period && seg_period_cumm )
    {
      for ( nn=0; nn<i_cycles; nn++ )
    {
      fprintf ( stderr, "[%d] = %g %g\n", nn, seg_period[nn], seg_period_cumm[nn]);
    }
      fprintf ( stderr, "max_time = %g\n", seg_period_cumm[i_cycles]);
    }
  else fprintf ( stderr, "No data allocated\n" );

  fprintf ( stderr, "\n" );
}



//  ####     ##    #####    #####  #    #  #####   ######          ######  #####     ##    #    #  ######
// #    #   #  #   #    #     #    #    #  #    #  #               #       #    #   #  #   ##  ##  #
// #       #    #  #    #     #    #    #  #    #  #####           #####   #    #  #    #  # ## #  #####
// #       ######  #####      #    #    #  #####   #               #       #####   ######  #    #  #
// #    #  #    #  #          #    #    #  #   #   #               #       #   #   #    #  #    #  #
//  ####   #    #  #          #     ####   #    #  ###### #######  #       #    #  #    #  #    #  ######

int capture_frame::ObjectCount = 0; //AA. 03.06.2013

capture_frame::capture_frame ( Gcm *lgcm, Widget pain, time_share_base *time_info ) // constructor
   : matrix_frame(),
     container( NULL ),          // id of vertical scrollbar widget
     vScroll( NULL ),          // id of horizontal scrollbar widget
     dArea( NULL ),             // id of drawing area widget
     data_source( NULL ),
     cb_cache( NULL ),
     rh_cache( NULL ),
     max_cb_cache( 0 ),
     max_rh_cache( 0 ),
     last_cb_cache( 0 ),
     last_rh_cache( 0 ),
     menu_control( NULL ),
     last_x_pixel( 0 ),
     locked_header_stream(-1),
     share_handle(-1),
     time_base ( time_info ),
     m_lastSelPRow(-1),
     m_last_row(0) //147730 last row accessed
{
   ObjectCount++; //AA. 31.05.2013

   wfc_create_translation_tables(); // 115542 03-06-2008 AE

   // make scrolled window
   container = XmCreateScrolledWindow ( pain, (String)"waveWindow", NULL, 0 );
   // make vsb
   vScroll = XmCreateScrollBar( container, (String)"waveSb", NULL, 0 );
   XtManageChild(vScroll );

   // make da
   dArea = XmCreateDrawingArea(container, (String)"waveArea", NULL, 0 );
   XtManageChild(dArea );

   // fix sw
   XtVaSetValues (container, XmNworkWindow, dArea,
          XmNverticalScrollBar,vScroll, NULL );

   XtManageChild( container );

   if ( local_coord == NULL )
       local_coord = ( iCOORD* ) new ( iCOORD ); // make an integer COORD keeper

   Dimension width = 0, height = 0;
   XtVaGetValues ( container, XmNheight, &height, XmNwidth, &width, NULL );

   local_coord->swid = XtWindow( dArea );
   local_coord->setLimits ( 0, 0, width, height );
   local_coord->setScaling ( 1.0, 1.0 );     // scaling
   local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
   local_coord->setViewportExtents ( width, height );

   setBgoPointers ( local_coord, lgcm, None );
   setWindowExtents ( width, height );

   int header_size = 200; // int ( width * .17 );
   setWidth ( -1, header_size );
   setWidth ( 0, width - header_size );
   setHeight ( -1, 16);

   menu_control = new evm_multimenu ( dArea, MENU_MAX );  // 1-15-94 VG
   menu_control->set_info_pointer ( (XtPointer)this );
   menu_control->add_menu( MENU_CORNER, "Corner", (XtCallbackProc) dlog_corner_menu );
   menu_control->add_menu( MENU_HEADER, "Header", (XtCallbackProc) dlog_header_menu );
   menu_control->add_menu( MENU_ROW,    "Row", (XtCallbackProc) dlog_row_menu );
   menu_control->add_menu( MENU_STREAM, "Stream", (XtCallbackProc) dlog_stream_menu );
   menu_control->add_menu( MENU_MARKER, "Markers", (XtCallbackProc) capture_frame::dlog_marker_menu );
   menu_control->add_menu( MENU_STICKY, "SHeader", (XtCallbackProc) dlog_sticky_menu );

   menu_control->add_menu_entry( MENU_CORNER, XmPUSHBUTTON );  // clear header 10-11-02 VG

   menu_control->add_menu_entry( MENU_HEADER, XmTITLE  );      // header menu
   menu_control->add_menu_entry( MENU_HEADER, XmSEPARATOR );
   menu_control->add_menu_entry( MENU_HEADER, XmPUSHBUTTON );  //  Info
   menu_control->add_menu_entry( MENU_HEADER, XmPUSHBUTTON );  //  goto cycle
   menu_control->add_menu_entry( MENU_HEADER, XmPUSHBUTTON );  //  Pattern...
   menu_control->add_menu_entry( MENU_HEADER, XmPUSHBUTTON );  //  WaveformTable... 4-18-94 VG
//   menu_control->add_menu_entry( MENU_HEADER, XmPUSHBUTTON );//AA. cmntd. 03.06.2013  //  TimeSet...       115542 01-24-2008 AE

   menu_control->add_menu_entry( MENU_ROW, XmTITLE  );      // row menu
   menu_control->add_menu_entry( MENU_ROW, XmSEPARATOR );
   menu_control->add_menu_entry( MENU_ROW, XmPUSHBUTTON );  // Add
   menu_control->add_menu_entry( MENU_ROW, XmPUSHBUTTON );  // merge...
   menu_control->add_menu_entry( MENU_ROW, XmPUSHBUTTON );  // unmerge...
   menu_control->add_menu_entry( MENU_ROW, XmPUSHBUTTON );  // cut stream
   menu_control->add_menu_entry( MENU_ROW, XmPUSHBUTTON );  // copy stream
   menu_control->add_menu_entry( MENU_ROW, XmPUSHBUTTON );  // paste stream
   menu_control->add_menu_entry( MENU_ROW, XmPUSHBUTTON );  // Goto Row...
   menu_control->add_menu_entry( MENU_ROW, XmPUSHBUTTON ); // delete row 10-11-02 VG

   menu_control->add_menu_entry( MENU_STREAM, XmTITLE  );      // stream menu
   menu_control->add_menu_entry( MENU_STREAM, XmSEPARATOR );
   menu_control->add_menu_entry( MENU_STREAM, XmPUSHBUTTON );  // event list...
   menu_control->add_menu_entry( MENU_STREAM, XmPUSHBUTTON );  // examine...
   menu_control->add_menu_entry( MENU_STREAM, XmPUSHBUTTON );  // recolor
   menu_control->add_menu_entry( MENU_STREAM, XmPUSHBUTTON );  // backtrack
   menu_control->add_menu_entry( MENU_STREAM, XmCASCADEBUTTON, True, False, 4 );  // markers
   menu_control->add_menu_entry( MENU_STREAM, XmPUSHBUTTON );  // marker info
   menu_control->add_menu_entry( MENU_STREAM, XmPUSHBUTTON );  // clear select marker
   menu_control->add_menu_entry( MENU_STREAM, XmPUSHBUTTON );  // clear all markers 10-11-02 VG

   menu_control->add_menu_entry( MENU_MARKER, XmPUSHBUTTON );  // select marker
   menu_control->add_menu_entry( MENU_MARKER, XmPUSHBUTTON );  // Marker 1
   menu_control->add_menu_entry( MENU_MARKER, XmPUSHBUTTON );  // Marker 2
   menu_control->add_menu_entry( MENU_MARKER, XmPUSHBUTTON );  // Marker 3
   menu_control->add_menu_entry( MENU_MARKER, XmPUSHBUTTON );  // Marker 4
   menu_control->add_menu_entry( MENU_MARKER, XmPUSHBUTTON );  // Marker 5
   menu_control->add_menu_entry( MENU_MARKER, XmPUSHBUTTON );  // Marker 6
   menu_control->add_menu_entry( MENU_MARKER, XmPUSHBUTTON );  // Marker 7

   menu_control->add_menu_entry( MENU_STICKY, XmTITLE  );      // sticky header menu LTXun25794
   menu_control->add_menu_entry( MENU_STICKY, XmSEPARATOR );
   menu_control->add_menu_entry( MENU_STICKY, XmPUSHBUTTON );  //  clear header
   menu_control->add_menu_entry( MENU_STICKY, XmPUSHBUTTON );  //  Info
   menu_control->add_menu_entry( MENU_STICKY, XmPUSHBUTTON );  //  goto cycle
   menu_control->add_menu_entry( MENU_STICKY, XmPUSHBUTTON );  //  Pattern...
   menu_control->add_menu_entry( MENU_STICKY, XmPUSHBUTTON );  //  WaveformTable...
   //menu_control->add_menu_entry( MENU_STICKY, XmPUSHBUTTON );  //AA. cmntd. 03.06.2013 //  TimeSet...         115542 01-24-2008 AE

   XtAddCallback ( vScroll, XmNvalueChangedCallback, (XtCallbackProc)scroll_vert, (XtPointer)this );
   XtAddCallback ( vScroll, XmNdragCallback, (XtCallbackProc)scroll_vert, (XtPointer)this );
   XtAddEventHandler ( dArea, // catch events OD style
        ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
          | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
          | EnterWindowMask | LeaveWindowMask | KeyPressMask,
        False, // handle non-maskable events
        (XtEventHandler)x_events,
          (XtPointer)this );

   app_rows = 20;   // max rows in app
   app_cols = 1;    // max cols in app
   local_rows = 20;
   local_cols = 1;
   update();
}

capture_frame::~capture_frame()  // destructor
{
   int ii = 0;

   if( menu_control ) delete menu_control;
   menu_control = NULL;

   if( local_coord ) delete local_coord;
   local_coord = NULL;

   if( cb_cache )
   {
      for( ii = 0; ii < max_cb_cache; ii++ )
         if( cb_cache[ii] )
         {
            delete cb_cache[ii];
            cb_cache[ii] = NULL;
         }
      delete[] cb_cache;
   }
   cb_cache = NULL;        // cache of capture_bgos

   if( rh_cache )
   {
      for( ii = 0; ii < max_rh_cache; ii++ )
         if( rh_cache[ii] )
         {
            delete rh_cache[ii];
            rh_cache[ii] = NULL;
         }
      delete[] rh_cache;
   }
   rh_cache = NULL;        // cache of rowhead_bgos

   data_source = NULL;

   // to flush out the bgo_cache since it is just a pointer copy, or else, the
   // base class will do a delete in each element.
   flush_bgo_cache();

   XtDestroyWidget (vScroll);
   XtDestroyWidget (dArea);
   XtDestroyWidget (container);

   vScroll = NULL;
   dArea = NULL;
   container = NULL;


   ObjectCount--;//AA. 31.05.2013
   if( ObjectCount == 0 )
   {
     wfc_destroy_translation_tables(); // 115542 03-06-2008 AE
   }
}

evm_multimenu *capture_frame::get_menus()  // 4-12-94 VG
{
   return (menu_control);
}

void capture_frame::fix_popup_menus ( int dgtl_ctrl ) // 115542 01-25-2008 AE - added MSDI
{
   if (menu_control)
   {
      if ( is_vlsi(dgtl_ctrl) )
      {
         menu_control->enable_menu_entry  ( MENU_STREAM, 2 );  // "Information..."
         menu_control->enable_menu_entry  ( MENU_HEADER, 4 );  // "Pattern..."
         menu_control->enable_menu_entry  ( MENU_HEADER, 5 );  // "WaveformTable..." // 115542 01-25-2008 AE
         //menu_control->disable_menu_entry ( MENU_HEADER, 6 );  //AA. cmntd. 03.06.2013 // "TimeSet..."       // 115542 01-25-2008 AE
      }
      else if ( is_msd(dgtl_ctrl) ) // 115542 01-25-2008 AE
      {
         menu_control->disable_menu_entry ( MENU_STREAM, 2 );  // "Information..."
         menu_control->disable_menu_entry ( MENU_HEADER, 4 );  // "Pattern..."
         menu_control->disable_menu_entry ( MENU_HEADER, 5 );  // "WaveformTable..." // 115542 01-25-2008 AE
         //menu_control->disable_menu_entry ( MENU_HEADER, 6 );  //AA. cmntd 03.06.2013. // "TimeSet..."       // 115542 01-25-2008 AE
      }
      else if ( is_msdi(dgtl_ctrl) ) // 115542 01-25-2008 AE
      {
         menu_control->disable_menu_entry ( MENU_STREAM, 2 );  // "Information..."
         menu_control->enable_menu_entry  ( MENU_HEADER, 4 );  // "Pattern..."
         //menu_control->disable_menu_entry ( MENU_HEADER, 5 );  //AA. cmntd. 03.06.2013// "WaveformTable..." // 115542 01-25-2008 AE
         //menu_control->enable_menu_entry  ( MENU_HEADER, 6 );  //AA. cmntd. 03.06.2013 // "TimeSet..."       // 115542 01-25-2008 AE
         menu_control->enable_menu_entry ( MENU_HEADER, 5 );//AA. 03.06.2013 // "WaveformTable..."

      }
      else // 115542 01-25-2008 AE - don't know what else to do, so treat it like the old default (MSD)
      {
         menu_control->disable_menu_entry ( MENU_STREAM, 2 );  // "Information..."
         menu_control->disable_menu_entry ( MENU_HEADER, 4 );  // "Pattern..."
         menu_control->disable_menu_entry ( MENU_HEADER, 5 );  // "WaveformTable..." // 115542 01-25-2008 AE
         //menu_control->disable_menu_entry ( MENU_HEADER, 6 );  //AA. cmntd. 03.06.2013 // "TimeSet..."       // 115542 01-25-2008 AE
      }
   }
}

void capture_frame::clearWindow()
{
   XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void capture_frame::update()
{
   TR_DEBUG0 ( LWF_TOOL, BIT_23, 0,"ENTER capture_frame::update()" );
   layoutMatrix();
   simpleConnect();
}

void capture_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG5 ( LWF_TOOL, BIT_23, 0,"capture_frame::setWindowExtents (%d, %d, %d) current size = %d, %d",
         width, height, update_on_shrink, window_width, window_height );
   local_coord->setViewportExtents ( width, height );
   local_coord->setLimits ( 0, 0, getMaxColPixel(), height+20 );
   TR_DEBUG2 ( LWF_TOOL, BIT_23, 0, "capture_frame::setWindowExtents() width=%d, max=%d", width, getMaxColPixel() );
   window_width = width;
   window_height = height;

   int col_zero = getWidth ( -1 );
   setWidth ( 0, window_width - col_zero );  // change stop time too, VAL

   if ( window_width != width || window_height != height )
     if ( update_on_shrink )
     {
        TR_DEBUG0 ( LWF_TOOL, BIT_23, 0, "capture_frame::setWindowExtents() shrink detected, drawing list" );
        draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
     }
}

void capture_frame::simpleConnect()
{
   TR_DEBUG2 ( LWF_TOOL, BIT_23, 0,"ENTER capture_frame::simpleConnect()  matrix is %d x %d",
        local_rows, local_cols );
   int arow = -1 , acol = -1, count = 0;

   for ( count=0; count<cache_length; count++ )
   {
      if ( bgo_cache[count] != NULL )
    if ( bgo_cache[count]->getSafe() == True )
      {
            arow = bgo_cache[count]->getAppRow();
            acol = bgo_cache[count]->getAppCol();
            if ( arow == -1 && acol == -1 ) // header labels
          {
        if ( get_locked_header() > -1 )
          {
            rowhead_bgo *rh = (rowhead_bgo*)bgo_cache[count];
            if ( bgo_cache[count]->getIdentity (BGO_TYPE) == BGO_FRAME_TYPE + 236 )
              unpack_pins( arow, rh );
          }
        else
           bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
          }
            else if ( arow > -1 && acol == -1 ) // make pinheads
          {
        rowhead_bgo *rh = (rowhead_bgo*)bgo_cache[count];
        if ( bgo_cache[count]->getIdentity (BGO_TYPE) == BGO_FRAME_TYPE + 236 )
          unpack_pins( arow, rh );
          }
            else if ( arow == -1 && acol == 0 ) // make header info area
          {
        if ( get_locked_header() > -1 )
          {
            capture_bgo *cb = (capture_bgo*)bgo_cache[count];
            if ( bgo_cache[count]->getIdentity (BGO_TYPE) == BGO_FRAME_TYPE + 237 )
              unpack_streams_4 ( arow, cb );
          }
        else
           bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
          }
            else if ( arow > -1 && acol == 0 ) // waves area
          {
        capture_bgo *cb = (capture_bgo*)bgo_cache[count];
        if ( bgo_cache[count]->getIdentity (BGO_TYPE) == BGO_FRAME_TYPE + 237 )
            unpack_streams_4 ( arow, cb );
          }
      }
   }
}

void capture_frame::layoutMatrix()
{
  /// since the row sizing is done elsewhere, that aspect of layoutMatrix can be defeatured. 9/02

   TR_DEBUG2 ( LWF_TOOL, BIT_23, 0,"ENTER capture_frame::layoutMatrix() matrix is %d x %d",
        local_rows, local_cols );
   int row = 0, column = 0, count = 0;
   int cumm_width = 0;
   int cumm_height = 0;
   bgo_frame *temp = NULL;

   created_rows = 0;  // init these 7-18-93 VG
   created_cols = 0;
   for ( count=0; count < cache_length; count++ ) // "un-zip" the bgo_cache
      if ( bgo_cache[count] != NULL ) bgo_cache[count] = NULL;
   local_bgo_counter = 0; // reset bgo_counter

   TR_DEBUG1 ( LWF_TOOL, BIT_20, 0,"capture_frame::layoutMatrix() cleared cache, length = %d",
      cache_length);

   row = column = -1;    // just do it (tm)
   cumm_width = cumm_height = 0;
   getBgo(local_bgo_counter);
   bgo_cache[local_bgo_counter] = (bgo_frame*)get_rh_bgo(); // get_cp_bgo(); -- fix fix header crash?
   if ( bgo_cache[local_bgo_counter] )
   {
      bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
      bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
      bgo_cache[local_bgo_counter]->setSafe();
      if ( row == selected_row && column == selected_col )
      bgo_cache[local_bgo_counter]->setSelect(1);
      local_bgo_counter++;
   }
   created_rows = 1;  // init these 7-18-93 VG
   created_cols = 1;
   cumm_width += getWidth ( column );
   for ( column = scroll_col; column < local_cols; column++ ) // scan across row -1, column titles
   {
      getBgo(local_bgo_counter);
      bgo_cache[local_bgo_counter] = (bgo_frame*)get_cp_bgo();
      if ( bgo_cache[local_bgo_counter] )
      {
        bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
        bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
        bgo_cache[local_bgo_counter]->setSafe();
        if ( row == selected_row && column == selected_col )
      bgo_cache[local_bgo_counter]->setSelect(1);
        local_bgo_counter++;
      }
      cumm_width += getWidth ( column );
      created_cols++;  // increment col count
      if ( cumm_width > window_width ) break;  // bail after we reach window edge
   }
   cumm_height += getHeight( row );
   for ( row = scroll_row; row < local_rows; row++ ) // layout & connect up bgos.
   {
      column = -1;
      cumm_width = 0;
      getBgo(local_bgo_counter);
      bgo_cache[local_bgo_counter] = (bgo_frame*)get_rh_bgo();
      if ( bgo_cache[local_bgo_counter] )
      {
        bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
        bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
        bgo_cache[local_bgo_counter]->setSafe();
        if ( row == selected_row && column == selected_col )
      bgo_cache[local_bgo_counter]->setSelect(1);
        local_bgo_counter++;
      }
      cumm_width += getWidth ( column );
      for ( column = scroll_col; column < local_cols; column++ ) // scan across columns
      {
         getBgo(local_bgo_counter);
         bgo_cache[local_bgo_counter] = (bgo_frame*)get_cp_bgo();
         if ( bgo_cache[local_bgo_counter] )
         {
            bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
            bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
            bgo_cache[local_bgo_counter]->setSafe();
            if ( row == selected_row && column == selected_col )
          bgo_cache[local_bgo_counter]->setSelect(1);
            local_bgo_counter++;
         }
         cumm_width += getWidth ( column );
         if ( cumm_width > window_width ) break; // bail when whe reach window edge
      }
      cumm_width = 0;
      cumm_height += getHeight( row );
      created_rows++;  // increment row count
      if ( cumm_height > window_height ) break; // bail when whe reach window bottom
   }
   TR_DEBUG0 ( LWF_TOOL, BIT_23, 0,"EXIT capture_frame::layoutMatrix()");
}

void capture_frame::set_locked_header ( int stream_handl )
{
  locked_header_stream = stream_handl;
}

int capture_frame::get_locked_header()
{
  return locked_header_stream;
}


void capture_frame::data_source_init_peek() // see what we have to work with: size rows, collect max time.
{
  //   fill out row heights based on the contents of the streams
  int header_height = DEF_HEADER_SIZE;

  //  115542 03-20-2008 AE begin - rewrote to use header table
  int dgtl_ctrl = get_dgtl_ctrl();
  int font_height = local_gcm->get_font_height( GCM_0 );
  int ht_sz = wfc_header_table_size();

  //  calc header content size so rows are big enough to hold all the lines of text
  for (int hh = 0; hh < ht_sz; ++hh) {
     int bit = wfc_header_table_bit(hh);
     if (time_base->get_header_flag (bit, dgtl_ctrl)) {
        header_height += font_height;
     }
  }
  //  115542 03-20-2008 AE end

  if ( data_source )
    {
      float last_time = 0.0;
      IntArray row_streams(BASE_SHMINFO); // array of handles for the ui to display
      int cycles = 0,row = 0, rows = 0, strm =0, max_strm = 0, numev = 0, evn = 0;
      int hti = 0, ht = 0, vsid = 0;

      setHeight ( -1, 10 );
      //
      // Initialize the header row to the first header stream the we find.
      max_strm = data_source->NumStreams();
      for ( strm = 0; strm<max_strm; strm++ )
        {
          if ( data_source->StreamExists( strm ) ) // is there a reason it wouldn't? here, YES
        {
          if ( data_source->GetStreamType(strm ) == EVW_WFCHeader )
            break;
        }
        }
      if ( strm<max_strm )
        {
          set_locked_header (strm );       // set the header stickily
          setHeight ( -1, header_height ); // make room in the display
        }

      rows = data_source->NumRows(); // search all rows
      for ( row = 0; row < rows; row++ )  // peeking...
    {
      setHeight ( row, DEF_NONE_SIZE ); // prep row height
      max_strm = data_source->GetStreams( row, row_streams ); // get array of streams ...
      for ( strm = 0; strm < max_strm; strm++) // look at the indv streams.
        {
          if ( data_source->StreamExists( row_streams[strm] ) ) // is there a reason it wouldn't???
        {
          data_source->ProcessStream ( row_streams[strm] );      // do a stream
          if ( data_source->GetStreamType( row_streams[strm] ) == EVW_WFCHeader )
            {
              if ( get_locked_header() != -1 ) // grab the 1st header....
              setHeight ( -1, header_height ); // make room!
              else setHeight ( -1, 10 );
              setHeight ( row, header_height );
            }
          // find the composition of the rows assign the highest event type row height
          else if ( data_source->GetStreamType( row_streams[strm] ) == EVW_WFCDrive )
            {
              hti = data_source->GetDriveRowSize();
              if ( hti == 0 ) ht = DEF_DRIVE_SIZE;
              else ht = row_height_sizes[hti];
              if ( ht > getHeight(row) ) setHeight ( row, ht );
            }
          else if ( data_source->GetStreamType( row_streams[strm] ) == EVW_WFCCompare )
            {
              hti = data_source->GetDriveRowSize();
              if ( hti == 0 ) ht = DEF_DRIVE_SIZE;
              else ht = row_height_sizes[hti];
              if ( ht > getHeight(row) ) setHeight ( row, ht );
            }
          else if ( data_source->GetStreamType( row_streams[strm] ) == EVW_WFCExpect )
            {
              hti = data_source->GetDriveRowSize();
              if ( hti == 0 ) ht = DEF_DRIVE_SIZE;
              else ht = row_height_sizes[hti];
              if ( ht > getHeight(row) ) setHeight ( row, ht );
            }
          else if ( data_source->GetStreamType( row_streams[strm] ) == EVW_WFCResponse )
            {
              hti = data_source->GetResponseRowSize();
              if ( hti == 0 ) ht = DEF_RESP_SIZE;
              else ht = row_height_sizes[hti];
              if ( ht > getHeight(row) ) setHeight ( row, ht );
            }
          else if ( data_source->GetStreamType( row_streams[strm] ) == EVW_WFCProfiler )
            {
              if ( DEF_PROFILER_SIZE > getHeight(row) ) setHeight ( row, DEF_PROFILER_SIZE );
            }
          else if ( data_source->GetStreamType( row_streams[strm] ) == EVW_WFCAnalogWaveform )
            {
              hti = data_source->GetScopeRowSize();
              if ( hti == 0 ) ht = DEF_SCOPE_SIZE;
              else ht = row_height_sizes[hti];
              if ( ht > getHeight(row) ) setHeight ( row, ht );
            }
        }
        }
    }
    }
}

void capture_frame::load_data_source ( EVW_WFDataLog *local_dlog )
{
   TR_DEBUG1 ( LWF_TOOL, BIT_19, 0,"ENTER capture_frame::load_data_source( 0x%X )", local_dlog );
   data_source = local_dlog;
   set_locked_header (-1);
   SetLastRow(0); // initialize
   if ( data_source )
     {
       SharedMemory::lock shmLock;
       setAppRows( data_source->NumRows() );
       setLocalRows( data_source->NumRows() );

       int sel_row = getSelectRow();//AA. SPR 148760
       int num_rows = data_source->NumRows();
       if(sel_row >=num_rows)
       {
         setAppSelectRow(-1);
       }
       data_source_init_peek();
   }
   else
   {
      setAppRows( 0 );
      setLocalRows( 20 );
      setAppSelectRow(-1);//AA. SPR 148760
   }
   fix_popup_menus ( get_dgtl_ctrl() ); // 115542 01-25-2008 AE
   UpdateStatus ("Ready.");
   update();
   vert_scrollbar_to_current_stats();
}

void capture_frame::reload_data_source ()
{
   TR_DEBUG0 ( LWF_TOOL, BIT_20, 0,"ENTER capture_frame::reload_data_source()" );
   if ( data_source )
   {
      SharedMemory::lock shmLock;
      setAppRows( data_source->NumRows() );
      setLocalRows( data_source->NumRows() );
      data_source_init_peek(); // fix the rows ???
      time_base->app_set_select_time ( TR_NO_FLOAT, -1 );
      vert_scrollbar_to_current_stats();
   }
}

void capture_frame::vert_scrollbar_to_current_stats()
{
  // 75266 scrollbar doesnt page well.

  int slider = 1;
  int nrows = getAppRows();
  if ( nrows > 0 ) // calc average row size.
    {
      int nheight = 0, nn = 0;
      for ( nn = 0; nn<nrows; nn++ )
    nheight += getHeight ( nn );
      int avg_rowh = nheight / nrows;
      int avg_rows = ( getWindowHeight()- getHeight(-1) ) / avg_rowh;
      slider = avg_rows;
    }
  else slider = getCreatedRows();
  EVM_configure_scrollbar ( getVsb(), (int) ( getLocalRows() * 1.5 ),
                ( slider < 1 ) ? 1 : slider,     // slider size of the scrollbar
                1,                               // step size ( arrow clicked size )
                ( slider < 1 ) ? 1 : (slider-1) ); // page increment size of scrollbar
}


void capture_frame::unpack_pins ( int row, rowhead_bgo *bgo )
{
   TR_DEBUG1 ( LWF_TOOL, BIT_20, 0,"capture_frame::unpack_pins (%d)", row );
   if ( data_source )
     {
       SharedMemory::lock shmLock;
       EVW_WFCStreamType sty = EVW_WFCNullType;
       int dgtl_ctrl = get_dgtl_ctrl(); // 115542 01-29-2008 AE

       if ( row < 0 && get_locked_header() > -1 ) // this is a locked header we KNOW the stream
     {
       if ( data_source->GetStreamType( get_locked_header()) == EVW_WFCHeader )  // double check
         {
           EVP_DomainId domainId(data_source->GetVSegID (get_locked_header() ));
           char *sname = const_cast<char*>(domainId.GetDomainName());
           bgo->connect_header( row, time_base->get_header_flag(0, dgtl_ctrl), sname, dgtl_ctrl ); //  gen the header row title strings // 115542 03-25-2008 AE
           bgo->set_string_defs ( ROW_TEXT_HEADER );
         }
       return;
     }

       // look to see what kind of stream it is...
       IntArray row_streams(BASE_SHMINFO); // array of handles for the ui to display
       int strm = 0, max_strm = data_source->GetStreams( row, row_streams ); // get array of streams ...
       for ( strm = 0; strm < max_strm; strm++)
     {
       sty = data_source->GetStreamType( row_streams[strm] ); // get last sdtream type...
       if ( sty != EVW_WFCProfiler )
         bgo->set_vsid( data_source->GetVSegID( row_streams[strm]) );
     }

       if ( sty == EVW_WFCHeader )
     {
       EVP_DomainId domainId(data_source->GetVSegID ( row_streams[0] ));

       char *sname = const_cast<char*>(domainId.GetDomainName());
       bgo->connect_header( row, time_base->app_header_info(), sname, dgtl_ctrl ); //  115542 03-04-2008 AE
       bgo->set_string_defs (ROW_TEXT_HEADER );
     }
       else // all others, including profiler
     {
       EV_PgidArray pins(BASE_SHMINFO);
       data_source->GetPgids( row, pins );
       bgo->set_string_defs ( time_base->app_row_info() ); // 3-22-94 VG
       if (sty == EVW_WFCProfiler)
         bgo->connect_profiler( row, pins );
       else
         {
           bgo->connect_pgids( row, pins ); // get the row pgids, gen strings
           bgo->set_fail_flag ( data_source->IsRowFail (row) );
         }
     }
     }
}

int capture_frame::to_pix ( float real_time ) // takes into account the start time
{
//   fprintf ( stderr, "to_pix ( %sS )\n", feng ( real_time ) );
   double xtime = ( real_time - time_base->app_start_time() ) / time_base->app_tpp();
   if(xtime < 0) return -1;
   if(xtime > 10000) return 10000;
   return ( int(xtime) );
}

void init_event_tests ( int enable )
{
    compress_gate = enable;
    last_pixel = -1;
    last_pixel_width = 0;
}

// this is used to dynamiclly adjust the number of events that are
// subjected to being rendered. If more than 1 event will occupy
// the same space as another, only render the 1st event. Its suppose to
// save rendering time on high zoom factors.
int event_test ( int start_pixel, int /* duration_pixels */)
{
   if ( compress_gate == False ) return ( True ); // its turned off, let all events pass
   else // its turned on, check to see if the current event should be drawn...
   {
      if ( last_pixel == -1 ) // initial state, capture the pixel to start with
      {
         last_pixel = start_pixel;
     //    last_pixel_width = duration_pixels;
         return ( True );
      }
      if ( start_pixel == last_pixel ) // reject this bad boy, it will be the same as before
      {
         last_pixel_width++;
         return ( False );
      }
      else                             // this one is ok, move on
      {
         last_pixel = start_pixel;
//         last_pixel_width = duration_pixels;
         return ( True );
      }
   }
}


void capture_frame::draw_header_cycles(capture_bgo *bgo, int iRatio )
{
  EVW_WFCEventData event_cell, last_cell;
  int vsid = data_source->GetVSegID();  // can I get a virtual segment ?
  int dgtl_ctrl = get_dgtl_ctrl(); // 115542 03-04-2008 AE
  int render_color = 0, /*state_color=0,*/ srtpix = 0, stppix = 0, clippix = 0;
  int header_pseudo_start = 0; // for uncluttering header display. // AA. ??? doesnt used
  int top = 0, middle = 0, bottom = 0;
  EVW_WFEventHdl start_handle = -1, end_handle = -1;  // event handles
  //int lo = bgo->yExt() - 6;   // pre-calculate the wave extents
  int tri = bgo->yExt()/2;
  //int hi = 4;
  int font_height = local_gcm->get_font_height( GCM_0 ); // 115542 03-26-2008 AE
  int chth = MAX(CHTH/2, font_height); // 115542 03-25-2008 AE - moved here from elsewhere in code

  /**/
  if ( vsid > 0 )
    render_color = SEG0_COLOR + ( vsid % 6 );  // color per header! weeeee // 7; // 16; // color of the text ?!
  else
    render_color = 7;

  top = 0;
  middle = tri;
  bottom = bgo->yExt();

  // we SHOULD be able to walk down the cummulative array(s) of time
  // and quicky determine if there are any visuals to draw instead of
  // doing the "usual" event inspection, since the events are very
  // different for this type of stream.

  start_handle = -1; // fix these
  end_handle = -1;

  double istart = time_base->app_start_time();  /// viewing window start, stop, cast in stone...
  double istop = time_base->app_stop_time();

  int xpix = to_pix (istart);  /// viewing window start, stop, cast in stone...
  //      epix = to_pix (istop);

  //cout<<"EVW_WFCHeader"<<endl;
  for (int count=0; count<seg_cumm_cycles(vsid); count ++ )
  {
    if ( start_handle == -1 && seg_is_cycle_visible(vsid, count, istart, istop ) )
      start_handle = count;
    if ( seg_is_cycle_visible(vsid, count, istart, istop ) )
      end_handle = count;
  }
  /**/

    double start_of_period = data_source->GetEvent(start_handle).GetTime();//AA.

    int cycle_num = start_handle;
    for (int count = start_handle; count <= end_handle; count++ )  // count it up.
    {
      last_cell = data_source->GetEvent(count);                 // where we are now
      event_cell = data_source->GetEvent(count+1);              // where we could end up.


      double time_1 = last_cell.GetTime();//AA.
      double time_2 = event_cell.GetTime();//AA.

      double ev_dur = time_2 - time_1;

      char buff[128];

      double time_cum_1 = get_seg_cumm_time ( vsid, count );
      double time_cum_2 = get_seg_cumm_time ( vsid, count+1);
      ev_dur = time_cum_2 - time_cum_1;
      double one_part = ev_dur/iRatio;

      for(int iR = 0; iR < iRatio; ++iR)
      {
        cycle_num++;
        //double curr_time = time_1 + ev_dur/iRatio;
        time_1 = time_cum_1 + iR*one_part;
        time_2 = time_1 +  one_part;

        srtpix = to_pix ( time_1);
        stppix = to_pix ( time_2);

        clippix = 100000; // stppix-srtpix;
        // clippix = seg_cycle_clip  (vsid, count, get_time_per_pixel() ); // cycle clip range
        //state_color = 7;

        // check to see if this text will be clipped ... upon
        if ( srtpix >= xpix + header_pseudo_start )
        {
          header_pseudo_start = srtpix;

          // set fail color
          if ( data_source->IsHeaderCycleFail(count) )
            render_color = 6; // fail color
          else
          {
            if ( vsid > 0 )
              render_color = SEG0_COLOR + (vsid %6);  // color per header! weeeee // 7; // 16; // color of the text ?!
            else
              render_color = 7;
          }

          // 115542 03-24-2008 AE begin - use header table to ensure printing lines of data in correct order.
          int max_sz = wfc_header_table_size();
          Boolean msd = is_msd(dgtl_ctrl);
          int header_width = 0;
          int num_strs = 0;

          for (int hh = 0; hh < max_sz; ++hh)
          {
            int bit = wfc_header_table_bit(hh);
            if ( time_base->get_header_flag (bit, dgtl_ctrl) )
            {
              int hwidth =
              print_header_line_1 (bit, buff, num_strs, chth, msd,
                                 bgo, vsid, count, render_color,
                                 xpix, srtpix, clippix, time_1, cycle_num, iRatio);
              header_width = MAX(header_width, hwidth);
            }
          }
          header_pseudo_start += header_width;
          // 115542 03-24-2008 AE end

          //state_color = render_color;
        }
        // draw the hard coded period marker display
        if ( data_source->IsHeaderCycleFail(count) )
          draw_hbar ( bgo, srtpix, stppix, top, 6 );

        draw_hperiod ( bgo, srtpix, stppix, top, middle, bottom,
                       data_source->IsHeaderCycleFail(count)? 4 : 13 );

      }

    }
}

void capture_frame::unpack_streams_4 ( int row, capture_bgo *bgo )   // unpack streams// 3 NOT orig.//AA.
{

  TR_DEBUG2 ( LWF_TOOL, BIT_20, 0,"ENTER capture_frame::unpack_dlog_row ( %d, %X )",
          row, bgo );

  if ( bgo == NULL ) return;

  IntArray row_streams(BASE_SHMINFO); // array of handles for the ui to display
  EVW_WFCEventData event_cell, last_cell, clip_cell, xcell, seek_cell; // event data
  EVW_WFEventHdl start_handle = -1, end_handle = -1, temp_handle = -1;  // event handles
  EVW_WFEventHdl start_handle1 = -1, end_handle1 = -1;
  EVW_WFEventHdl start_handle2 = -1, end_handle2 = -1;
  float this_time = 0.0, last_time = 0.0;
  int numev, count = 0, max_strm = 0, strm = 0, xpix = 0/*, epix = 0*/;
  int any_visuals = False, profiler_flag = False;
  int waiting = False, wtime = 0, whandle = 0, wclip = 0;  // for the profiler delayed window algorithm 3-31-97 VG
  // int compress_gate = False; // for event compressor 4-1-97 VG (made global ??)
  int render_color = 0, state_color=0, srtpix = 0, stppix = 0, clippix = 0;
  int top = 0, middle = 0, bottom = 0;
  int lo = bgo->yExt() - 6;   // pre-calculate the wave extents
  int tri = bgo->yExt()/2;
  int hi = 4;
  int lo1 = lo - 1;           // ric's wave type height differences 8-16-94 VG
  int tri1 = tri -1;
  int hi1 = hi + 1;
  double scopehi = -1e-10, scopelo = 1e10, scoperes = 0.0; // 2-17-2000 EH add for analog waveform
  int startY = 0, endY = 0;  // 2-17-2000 EH add for analog waveform
  int last_startY = 0, last_endY = 0;
  int header_pseudo_start = 0; // for uncluttering header display. // 115542 03-25-2008 AE - removed "int tghtw = 0"
  int vsid = 0;

  // SPR 155385
  int iRatio = 1;//AA.

  double istart = time_base->app_start_time();  /// viewing window start, stop, cast in stone...
  double istop = time_base->app_stop_time();

  int font_height = local_gcm->get_font_height( GCM_0 ); // 115542 03-26-2008 AE
  int chth = MAX(CHTH/2, font_height); // 115542 03-25-2008 AE - moved here from elsewhere in code
  if ( data_source ) // are we hooked up?
  {
    SharedMemory::lock shmLock; // our friend, mr. semaphore
    int dgtl_ctrl = get_dgtl_ctrl(); // 115542 03-04-2008 AE

    if ( row >= 0 )
      max_strm = data_source->GetStreams( row, row_streams ); // get array of streams ...
    else // possible locked header
    {
      if ( get_locked_header() >-1 )
      {
        row_streams[0] = get_locked_header();
        max_strm = 1;
      }
    }

    for ( strm = 0; strm < max_strm; strm++) // and what are we doing here EH?? // some sort of min, max value collection for EVW_WFCAnalogWaveform display?
    {
      // will we be able to break in here to perform an NORMALIZE function? or is that what we are doing?
      if ( data_source->StreamExists( row_streams[strm]) ) // is there a reason it wouldn't???
      {
        data_source->ProcessStream ( row_streams[strm] );      // do a stream
        if ( data_source->GetType() == EVW_WFCAnalogWaveform ) // only if its an EVW_WFCAnalogWaveform
        {
          scoperes = (data_source->GetEvent(0)).GetLevel(); // ( LevelHi - LevelLo )/ (Steps -1)
          if (scopehi < (data_source->GetEvent(2)).GetLevel() + scoperes/2)
            scopehi = (data_source->GetEvent(2)).GetLevel() + scoperes/2;

          if (scopelo > (data_source->GetEvent(1)).GetLevel() - scoperes/2)
            scopelo = (data_source->GetEvent(1)).GetLevel() - scoperes/2; // Possible LOWest sample
        }
      }
    }

    //
    // Start of stream data processing
    //
    for ( strm = 0; strm < max_strm; strm++) // do all the streams present in this row.
    {
      if ( data_source->StreamExists( row_streams[strm]) ) // be a good citizen, make sure its there.
      {
        // setup the stream "context" for event extraction
        // if ( data_source-> GetStreamType (row_streams[strm] ) == EVW_WFCHeader )
        //   data_source->ProcessHeaderStream ( row_streams[strm] ); // do a header stream
        // else
        data_source->ProcessStream ( row_streams[strm] ); // do a stream

        numev = data_source->NumEvents();  // how many we have to consider
        vsid = data_source->GetVSegID();  // can I get a virtual segment ?
        TR_DEBUG4 ( LWF_TOOL, BIT_20, 0,
                    "ENTER capture_frame::unpack_dlog_row ( %d ) strm = %d of %d, there are %d events",
                    row, strm, max_strm, numev );

        //////////////
        //////////////  the strategy is different for each type of stream, do something about it
        //////////////  here, please, Val.
        //////////////

        xpix = to_pix (istart);  /// viewing window start, stop, cast in stone...
        //epix = to_pix (istop);

        if( data_source->GetType() == EVW_WFCHeader )
        {
          draw_header_cycles(bgo, iRatio);
          continue;
        }

        if( data_source->GetType() == EVW_WFCProfiler )//AA. 21.06.2013
        {
          draw_profiler(bgo);//, iRatio); ??
          continue;
        }

        /// setup colors to use, cell drawing sizes
        switch ( data_source->GetType() )
        {
        case EVW_WFCDrive : // we only need to find the previous drive event, possibly NOT a period marker
          render_color = DRIVE_COLOR;
          top = hi;
          middle = tri;
          bottom = lo;
          break;
        case EVW_WFCCompare : // we need to find the previous open/close pairs, NOT a period marker
          render_color = COMPARE_COLOR;
          top = hi;
          middle = tri;
          bottom = lo;
          break;
        case EVW_WFCExpect :  // similar to drive
          render_color = EXPECT_COLOR;
          middle = tri-1; //  middle = tri--;
          top = hi;
          bottom = lo;
          break;
        case EVW_WFCResponse :  // like drive
          render_color = RESPONSE_COLOR;
          middle = tri+1; // middle = tri++; causes "furry" tristare lines in busses.
          bottom = lo1;
          top = hi1;
          break;
        case  EVW_WFCProfiler :
          /*
          render_color = DRIVE_COLOR; // used to be 16, now is a seed value at 7
          bottom = bgo->yExt();
          top = 1;
          middle = (bottom+1)/2;
          profiler_flag = True;

          // UTL_CP_D's are noise in this system, the more important
          // events are the UTL_CP_OPEN_D, UTL_CP_CLOSE_D pair.
          start_handle = data_source->FindEvent( istart, EVW_WF_BACKWARD );
          end_handle = data_source->FindEvent( istop );
          // fprintf ( stderr, "Row %d = %d to %d ( %d ) handles\n",
          // row, start_handle, end_handle, ( end_handle - start_handle ) );

          // Rule 0 :: if either the start or end handle is -1, then nothing should
          // be visible ??
          if ( start_handle == -1 || end_handle == -1 )  // there just arent ANY events! this IS allowed.
          {
            any_visuals = False;
            start_handle = -1;
            end_handle = -1; // make SURE nothing happens...
          }
          else // something is there, we can hear it bleating...
          {
            // Rule 1 :: Cannot start on a window close ( ignoring single events ), if the
            // first real event is a window open, restore the original start handle
            temp_handle = start_handle; // save it in case we get to restore it.
            xcell = data_source->GetEvent( start_handle );
            if ( xcell.GetStateType() != UTL_CP_OPEN_D )  // seek backwards in time
            {
              while ( start_handle >= 0 )
              {
                start_handle--;
                xcell = data_source->GetEvent( start_handle );
                if ( xcell.GetStateType() != UTL_CP_D ) break;
              }
              if ( xcell.GetStateType() == UTL_CP_OPEN_D ) ; // keep current SH
              if ( xcell.GetStateType() == UTL_CP_CLOSE_D )
                start_handle = temp_handle; // put back original SH
            }
            // else the start_handle is OK

            // Rule 2 :: Cannot end on a window open ( ignoring single events ), if the last
            // real event is found to be a window close, restore old end_handle.
            temp_handle = end_handle; // save it in case we get to restore it.
            xcell = data_source->GetEvent( end_handle );
            if ( xcell.GetStateType() != UTL_CP_CLOSE_D ) // have to seek ahead
            {
              while ( end_handle < numev )
              {
                end_handle++;
                xcell = data_source->GetEvent( end_handle );
                if ( xcell.GetStateType() != UTL_CP_D ) break;
              }
              if ( xcell.GetStateType() == UTL_CP_OPEN_D ) // a close was in the past,
                end_handle = temp_handle;                //  restore old EH
              if ( xcell.GetStateType() == UTL_CP_CLOSE_D ) ; // keep this EH
            }
            // else if its a close then take the EH

            // Rule 3 :: if the row as a large density of events attempt to compress them
            if ( (end_handle - start_handle) > COMPRESS_EVENTS_LIMIT ) init_event_tests ( True );
            else init_event_tests (False);

            any_visuals = True;
          }*/
          break;
        case EVW_WFCAnalogWaveform : // new Scope function
          last_startY = 9999;
          last_endY = -1;
          render_color = 9; // use Expect color now... // GCM_WHITE;
          // get Level's resolution, Lowest, and Highest
          //scoperes = (data_source->GetEvent(0)).GetLevel(); // ( LevelHi - LevelLo )/ (Steps -1)
          //scopehi = (data_source->GetEvent(2)).GetLevel() + scoperes/2; // Possible Highest sample
          //scopelo = (data_source->GetEvent(1)).GetLevel() - scoperes/2; // Possible LOWest sample
          any_visuals = True; // for now
          break;
        case EVW_WFCHeader : // HEADERS! 9-16-02 VG
          /*if ( vsid > 0 )
            render_color = SEG0_COLOR + ( vsid % 6 );  // color per header! weeeee // 7; // 16; // color of the text ?!
          else render_color = 7;
          top = 0;
          middle = tri;
          bottom = bgo->yExt();

          // we SHOULD be able to walk down the cummulative array(s) of time
          // and quicky determine if there are any visuals to draw instead of
          // doing the "usual" event inspection, since the events are very
          // different for this type of stream.

          start_handle = -1; // fix these
          end_handle = -1;

          for ( count=0; count<seg_cumm_cycles(vsid); count ++ )
          {
            if ( start_handle == -1 && seg_is_cycle_visible(vsid,count, istart, istop ) )
              start_handle = count;
            if ( seg_is_cycle_visible(vsid, count, istart, istop ) )
              end_handle = count;
          }

          any_visuals = True; // were gonna say that there is always something to draw...
          */
          break;
        default : // new types like analog waveforms
          render_color = GCM_WHITE;
          break;
        }

        // fall back to the old methodology for now ...
        if ( data_source->GetType() != EVW_WFCProfiler // profiler has own method (above) to do this
             && data_source->GetType() != EVW_WFCHeader ) // headers are different because event time == period
        {
          // seek 1 event past than the start time, if possible
          start_handle1 = data_source->FindEvent( istart, EVW_WF_BACKWARD );
          // seek 1 event less than the starting time, if possible
          start_handle2 = data_source->FindEvent( istart );
          end_handle1 = data_source->FindEvent( istop, EVW_WF_BACKWARD );
          end_handle2 = data_source->FindEvent( istop );

          if ( start_handle2 != -1 ) start_handle = start_handle2; // choose the earlier one...
          else start_handle = start_handle1;

          if ( end_handle2 != -1 ) end_handle = end_handle1; // choose the later one...
          else end_handle = end_handle2;

          TR_DEBUG6 ( LWF_TOOL, BIT_20, 0,
                      "ENTER capture_frame::unpack_dlog_row() initial handles = %d:%d(%d) and %d:%d(%d)",
                      start_handle1, start_handle2, start_handle, end_handle1, end_handle2, end_handle );

          // expected conditions :
          //  startH and stopH should never be equal
          //  startH -1, stopH valid  <- stopH time may be greater than stop_time
          //          AND event 0 may or may not be within start time and end time
          //  startH valid, stopH -1  <- startH time may be less than start time
          //  startH -1, stopH -1     <- may not be possible unless there are NO events.
          //  startH valid, stopH valid  <- just do it.

          // Handle scenerio checking
          if ( start_handle == -1 && end_handle != -1 ) // check event 0, zip forward
          {
            if ( end_handle > 0 )
            {
              start_handle = 0;
              any_visuals = True;
            }
            else any_visuals = False;
          }
          else if ( start_handle != -1 && end_handle == -1 ) // No events after end time
          {
            if ( start_handle < numev )
            {
              end_handle = numev-1; // data_source->FindEvent( stop_time ); // attempt to find the last event
              any_visuals = True; // 4-14-94 VG
            }
          }
          else if ( start_handle == -1 && end_handle == -1 ) // really, really bad.
          {
            any_visuals = False; // do nothing, no visuals.
          }
          else // assumes both wont be -1, both must be > -1 and no equal.
          {
            any_visuals = True; // both are valid, go zipping
          }

          TR_DEBUG3 ( LWF_TOOL, BIT_20, 0,
                      "ENTER capture_frame::unpack_dlog_row() sub1 handles = %d and %d, any_visuals = %d",
                      start_handle, end_handle, any_visuals );

          // pass #2 time constriants
          if ( any_visuals )
          {
            event_cell = data_source->GetEvent(start_handle);
            last_time = event_cell.GetTime();
            event_cell = data_source->GetEvent(end_handle);
            this_time = event_cell.GetTime();

            if ( this_time < istart ) any_visuals = False; // underflow
            if ( last_time > istop ) any_visuals = False; // underflow
          }
        }  // were done figuring out if we have anything to draw

        TR_DEBUG3 ( LWF_TOOL, BIT_20, 0,
                    "ENTER capture_frame::unpack_dlog_row() sub2 handles = %d and %d, any_visuals = %d",
                    start_handle, end_handle, any_visuals );

        if ( any_visuals )  // inspect events and fill display lists
        {
          TR_DEBUG9 ( LWF_TOOL, BIT_20, 0,
                      "ENTER capture_frame::unpack_streams( %d of %d  %d), srt = %sS to %sS, startH = %d(%sS) endH = %d(%sS) has visuals",
                      strm, max_strm, numev, feng( istart,3 ), feng( istop,3 ),
                      start_handle, feng( last_time,3 ), end_handle, feng( this_time,3 ) );

          last_cell.SetTime ( 0.0 );                                  // initialize 1st transition
          last_cell.SetStateType ( UTL_NO_STATE );                    // initialize 1st transition
          last_cell.SetPass();                                        // initialize 1st transition
          last_time = 0.0;                                            // initialize 1st transition

          list<EVW_WFCEventData> eventInPer;//AA.
          double start_of_period = data_source->GetEvent(start_handle).GetTime();//AA.
          int cycle = seg_time_in_cycle_ ( vsid, start_of_period );
          start_of_period = get_seg_cumm_time ( vsid, cycle );

          double period = 0;

          for ( count = start_handle; count <= end_handle; count++ )  // count it up.
          {
            last_cell = data_source->GetEvent(count);                 // where we are now
            event_cell = data_source->GetEvent(count+1);              // where we could end up.

            UTL_StateType state = ( UTL_StateType)last_cell.GetStateType();
//            printEvent(state);

            double time_1 = last_cell.GetTime();//AA.
            double time_2 = event_cell.GetTime();//AA.
            double ev_dur = time_2 - time_1;

            int cycle = seg_time_in_cycle_ ( vsid, time_1 );
            int cycle_2 = seg_time_in_cycle_ ( vsid, time_2 );

            start_of_period = get_seg_cumm_time ( vsid, cycle );
            period = data_source->GetHeaderCyclePeriod(cycle);

            bool b2EventInNextCycle = cycle != cycle_2;

            time_1 = start_of_period + (time_1-start_of_period)/iRatio;//AA.
            time_2 = time_1 + ev_dur/iRatio;

            eventInPer.push_back(last_cell);

            draw_one(iRatio, time_1,time_2, count,numev ,
                     last_cell, event_cell, bgo, render_color, top, middle, bottom,xpix,
                     scopehi, scopelo, startY ,endY, last_startY, last_endY,vsid, chth );

            if(b2EventInNextCycle)
            {
              int ev_size = eventInPer.size();

              //cout<<"draw cycle, ev_size"<<ev_size<<endl;

              double per = period/iRatio;
              for(int iR = 1; iR < iRatio; ++iR)//draw rest
              {
                int start_count = count - ev_size + 1;
                for( int i = 0; i < ev_size; ++i)
                {
                  int count_1 = start_count + i;

                  last_cell = data_source->GetEvent(count_1);                 // where we are now
                  event_cell = data_source->GetEvent(count_1+1);              // where we could end up.

                  UTL_StateType state = ( UTL_StateType)last_cell.GetStateType();

                  double time_1 = last_cell.GetTime();//AA.
                  double time_2 = event_cell.GetTime();//AA.
                  double ev_dur = time_2 - time_1;
                  time_1 = iR*per + start_of_period + (time_1-start_of_period)/iRatio;//AA.
                  time_2 = time_1 + ev_dur/iRatio;

                  draw_one(iRatio, time_1,time_2, count_1, numev ,
                       last_cell, event_cell, bgo, render_color, top, middle, bottom, xpix,
                       scopehi, scopelo, startY ,endY, last_startY, last_endY, vsid, chth );

                }
              }

              start_of_period += period;
              eventInPer.clear();
            }


          }
        } // end visuals

      }
    }
  }
}

void capture_frame::draw_profiler(capture_bgo *bgo)//istart, istop
{
  EVW_WFCEventData event_cell, last_cell, clip_cell, xcell;//, seek_cell; // event data
  int render_color = 0, state_color=0, srtpix = 0, stppix = 0, clippix = 0;
  int top = 0, middle = 0, bottom = 0;
  EVW_WFEventHdl start_handle = -1, end_handle = -1, temp_handle = -1;  // event handles
  double istart = time_base->app_start_time();  /// viewing window start, stop, cast in stone...
  double istop = time_base->app_stop_time();
  int any_visuals = False;
  int numev, count = 0, xpix = 0;//, max_strm = 0, strm = 0, xpix = 0, epix = 0;
  float this_time = 0.0/*, last_time = 0.0*/;
  int waiting = False, wtime = 0, /*whandle = 0,*/ wclip = 0;  // for the profiler delayed window algorithm 3-31-97 VG

  numev = data_source->NumEvents();  // how many we have to consider

  xpix = to_pix (istart);  /// viewing window start, stop, cast in stone...

  /// from switch

  render_color = DRIVE_COLOR; // used to be 16, now is a seed value at 7
  bottom = bgo->yExt();
  top = 1;
  middle = (bottom+1)/2;
//  profiler_flag = True;

  // UTL_CP_D's are noise in this system, the more important
  // events are the UTL_CP_OPEN_D, UTL_CP_CLOSE_D pair.
  start_handle = data_source->FindEvent( istart, EVW_WF_BACKWARD );
  end_handle = data_source->FindEvent( istop );
  // fprintf ( stderr, "Row %d = %d to %d ( %d ) handles\n",
  // row, start_handle, end_handle, ( end_handle - start_handle ) );

  // Rule 0 :: if either the start or end handle is -1, then nothing should
  // be visible ??
  if ( start_handle == -1 || end_handle == -1 )  // there just arent ANY events! this IS allowed.
  {
    any_visuals = False;
    start_handle = -1;
    end_handle = -1; // make SURE nothing happens...
  }
  else // something is there, we can hear it bleating...
  {
    // Rule 1 :: Cannot start on a window close ( ignoring single events ), if the
    // first real event is a window open, restore the original start handle
    temp_handle = start_handle; // save it in case we get to restore it.
    xcell = data_source->GetEvent( start_handle );
    if ( xcell.GetStateType() != UTL_CP_OPEN_D )  // seek backwards in time
    {
      while ( start_handle >= 0 )
      {
        start_handle--;
        xcell = data_source->GetEvent( start_handle );
        if ( xcell.GetStateType() != UTL_CP_D ) break;
      }
      if ( xcell.GetStateType() == UTL_CP_OPEN_D ) ; // keep current SH
      if ( xcell.GetStateType() == UTL_CP_CLOSE_D )
        start_handle = temp_handle; // put back original SH
    }
    // else the start_handle is OK

    // Rule 2 :: Cannot end on a window open ( ignoring single events ), if the last
    // real event is found to be a window close, restore old end_handle.
    temp_handle = end_handle; // save it in case we get to restore it.
    xcell = data_source->GetEvent( end_handle );
    if ( xcell.GetStateType() != UTL_CP_CLOSE_D ) // have to seek ahead
    {
      while ( end_handle < numev )
      {
        end_handle++;
        xcell = data_source->GetEvent( end_handle );
        if ( xcell.GetStateType() != UTL_CP_D ) break;
      }
      if ( xcell.GetStateType() == UTL_CP_OPEN_D ) // a close was in the past,
        end_handle = temp_handle;                //  restore old EH
      if ( xcell.GetStateType() == UTL_CP_CLOSE_D ) ; // keep this EH
    }
    // else if its a close then take the EH

    // Rule 3 :: if the row as a large density of events attempt to compress them
    if ( (end_handle - start_handle) > COMPRESS_EVENTS_LIMIT ) init_event_tests ( True );
    else init_event_tests (False);

    any_visuals = True;
  }

  if(any_visuals == False)
  return;

  //

  last_cell.SetTime ( 0.0 );                                  // initialize 1st transition
  last_cell.SetStateType ( UTL_NO_STATE );                    // initialize 1st transition
  last_cell.SetPass();                                        // initialize 1st transition
  //last_time = 0.0;                                            // initialize 1st transition

  for ( count = start_handle; count <= end_handle; count++ )  // count it up.
  {
    last_cell = data_source->GetEvent(count);                 // where we are now
    event_cell = data_source->GetEvent(count+1);              // where we could end up.
    srtpix = to_pix ( last_cell.GetTime() );
    stppix = to_pix ( event_cell.GetTime() );
    // collect_max_time (last_cell.GetTime() ) ; // build up max_time on the fly
    if ( count+2 < numev ) // text clipping, clips to next event
    {
      clip_cell = data_source->GetEvent(count+2);
      clippix = to_pix ( clip_cell.GetTime() ) - srtpix ;
    }
    else
      clippix = stppix;

    if ( stppix < srtpix )  // (Bob) Huston, we have a problem.  6-9-97 VG                      // this fixed a problem reported by Mark Deome
    {
      stppix = srtpix+1;  // LTXtr11550 Last capture event display is incorrect.
    }

    //if ( profiler_flag ) // for the profiler specific algorithms 3-31-97 VG
    {
      if ( last_cell.GetStateType() == UTL_CP_OPEN_D )
      {
        wtime = srtpix;
        //whandle = count;
        wclip = clippix;
        waiting = True;
      }
      else if ( last_cell.GetStateType() == UTL_CP_D )     // we dont really care about the stop time, its a single event
      {
        if ( event_test( srtpix, 0 ) )
        {
          stppix = srtpix+2;
          draw_pstate ( bgo, ( UTL_StateType)last_cell.GetStateType(), srtpix, stppix,
                        top, middle, bottom, last_cell.IsFail() ? 6 : /*render_color-2,14*/ GCM_WHITE );
          draw_ptext ( bgo, ( UTL_StateType)last_cell.GetStateType(),
                       last_cell.get_dscp(), last_cell.get_file(), last_cell.get_line(),
                       /*render_color-1*/15, middle, xpix, srtpix, clippix );
        }
      }
      else if ( last_cell.GetStateType() == UTL_CP_CLOSE_D )  // close the open window ?
      {
        if ( waiting == True ) // how patient... were waiting to close the window                      //              were we possibly brought up in a barn ?
        {
          if ( event_test( srtpix, 0 ) )
          {
            draw_pstate ( bgo, UTL_CP_OPEN_D, wtime, srtpix,
                          top, middle, bottom, last_cell.IsFail() ? 6 : render_color );
            draw_ptext ( bgo,  UTL_CP_OPEN_D,
                         last_cell.get_dscp(), last_cell.get_file(), last_cell.get_line(),
                         /*render_color-1*/15, middle, xpix, wtime, wclip /*clippix*/ );
            render_color++;
            if ( render_color > 10 ) render_color = 7;
          }
          waiting = False;
        }
      }
    }
    last_cell = event_cell;
  }

}

void capture_frame::draw_one(int iRatio, double time_1, double time_2, int count, int numev,
                             EVW_WFCEventData last_cell, EVW_WFCEventData event_cell,
                             capture_bgo *bgo, int render_color,
                             int top, int middle, int bottom, int xpix,
                             double scopehi,double scopelo, int startY ,int endY,
  int last_startY, int last_endY, int vsid, int chth )//AA.
{
    //int render_color = 0,
    int state_color=0;
    int srtpix = 0, stppix = 0, clippix = 0;
    EVW_WFCEventData clip_cell;//event_cell, xcell, seek_cell; // event data
    //int waiting = False, wtime = 0, whandle = 0, wclip = 0;  // for the profiler delayed window algorithm 3-31-97 VG
    int header_pseudo_start = 0; // for uncluttering header display. // 115542 03-25-2008 AE - removed "int tghtw = 0"
    int dgtl_ctrl = get_dgtl_ctrl(); // 115542 03-04-2008 AE

    srtpix = to_pix ( time_1 );//AA.
    stppix = to_pix ( time_2 );//AA.
    //
    // collect_max_time (last_cell.GetTime() ) ; // build up max_time on the fly
    if ( count+2 < numev ) // text clipping, clips to next event
    {
      clip_cell = data_source->GetEvent(count+2);
      clippix = to_pix ( clip_cell.GetTime() ) - srtpix ;
    }
    else
      clippix = stppix;

    if ( stppix < srtpix )  // (Bob) Huston, we have a problem.  6-9-97 VG                      // this fixed a problem reported by Mark Deome
    {
      stppix = srtpix+1;  // LTXtr11550 Last capture event display is incorrect.
    }

    if ( data_source->GetType() == EVW_WFCAnalogWaveform ) // Scope function
    {
      // draw a straight line between 2 events based on time and levels
      boolean drawing = FALSE;
      //
      // TR_NO_FLOAT is being used as a flag to indicate that there is no data
      // at a particular point. We want these regions to show up as gaps in the
      // waveform, so don't draw them.
      if (last_cell.GetLevel() == TR_NO_FLOAT || event_cell.GetLevel() == TR_NO_FLOAT)
      {
        drawing = FALSE;
      }
      else
      {
        startY = (int) (bgo->yExt() - 1 - (bgo->yExt()-2)*(last_cell.GetLevel()-scopelo)/(scopehi-scopelo));
        endY = (int) (bgo->yExt() - 1 - (bgo->yExt()-2)*(event_cell.GetLevel()-scopelo)/(scopehi-scopelo));
        if (srtpix == stppix)
        {
          if (startY < endY)
          {
            if (last_startY > startY)
            {
              drawing = TRUE;
              last_startY = startY;
            }
            if (last_endY < endY)
            {
              drawing = TRUE;
              last_endY = endY;
            }
          }
          else
          {
            if (last_startY > endY)
            {
              drawing = TRUE;
              last_startY = endY;
            }
            if (last_endY < startY)
            {
              drawing = TRUE;
              last_endY = startY;
            }
          }
        }
        else
        {
          drawing = TRUE;
          last_startY = 9999;
          last_endY = -1;
        }
      }
      if (drawing && count < numev-1)
        bgo->add_line(render_color, False, srtpix, startY, stppix, endY);
    }
    else if ( data_source->GetType() == EVW_WFCHeader ) // HEADER 9-19-02 VG
    {//should not fall here
    }
    else /// do the main 4 = drive, compare, expect, response
    {
      draw_state ( bgo, ( UTL_StateType)last_cell.GetStateType(), srtpix, stppix,
                   top, middle, bottom, last_cell.IsFail() ? 6 : render_color );
      //                       hi, tri, lo, last_cell.IsFail() ? 6 : render_color );
      draw_transition ( bgo, ( UTL_StateType)last_cell.GetStateType(),
                        ( UTL_StateType)event_cell.GetStateType(),
                        stppix, top, middle, bottom, render_color, stppix-srtpix );
      //                       stppix, hi, tri, lo, render_color, stppix-srtpix );
      draw_text ( bgo, (UTL_StateType)last_cell.GetStateType(),
                  UTL_StateName((UTL_StateType)last_cell.GetStateType()),
                  GCM_WHITE, middle, xpix, srtpix, clippix /* stppix*/ );
    }
    last_cell = event_cell;
//}
}


int capture_frame::print_header_line_1 (int bit, char *buff, int &num_strs, int chth, Boolean msd,
                                      capture_bgo *bgo, int vsid, int count, int render_color,
                                      int xpix, int srtpix, int clippix, double curr_time, int cycle_num,
                                        double iRatio)//AA.
{
   int hrender_width = 0;
   // hnalband: SPR154256
   // Removed all calls of GetHeaderCycleActivePattern() function from cases, below declared/defined "activep" will be used everywhere.
   // Changed initialization of "activep". Replaced "data_source->GetHeaderCycleActivePattern(count)" call with explicit value "EVW_WF_CPM"
   EVW_WFPatternType activep = EVW_WF_CPM;

   int tghtw = 0;
   switch (bit)
   {
     /* //AA. SPR148536
     case HDR_BIT_NAME:  /// special case for fail bar
       {

          // sprintf ( buff, "%sS", EV_NS(feng ( get_seg_cumm_time ( vsid, count ), 6 ) ));
          // tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          // if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++; // take the space of a string....
          break;
       }*/
     case HDR_BIT_CTIME:
       {
          //sprintf ( buff, "%sS", EV_NS(feng ( get_seg_cumm_time ( vsid, count ), 6 ) ));
          sprintf ( buff, "%sS", EV_NS(feng ( curr_time, 6 ) ));//AA.
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     case HDR_BIT_CYCLE:
       {
          sprintf ( buff, "%d%s", data_source->GetHeaderCycle(count), data_source->IsHeaderCycleTrigger(count)?"[T]":"" );
          //sprintf ( buff, "%d%s", cycle_num, data_source->IsHeaderCycleTrigger(count)?"[T]":"" );//AA. for MTD
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     // GEO
     // case HDR_BIT_CPM, case HDR_BIT_CPM0
     // case HDR_BIT_DPM, case HDR_BIT_DPMO are commented
     /*
     case HDR_BIT_CPM:
       {
          if (msd) {
             sprintf ( buff, "%d+%s %s",
                       data_source->GetHeaderCycleOffset (count, EVW_WF_CPM),
                       EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_CPM)),
                       EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
          }
          else {  // VLSI mode
             if (data_source->GetHeaderCyclePattern (count, EVW_WF_CPM) != NULL)
             {
                sprintf ( buff, "%d+%s %s",
                          data_source->GetHeaderCycleOffset (count, EVW_WF_CPM),
                          EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_CPM)),
                          EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
             }
             else  // if it is not a TIPattern perhaps it is an autogen pattern
             {
                EV_PWTBase *autogen = data_source->GetHeaderCyclePWTBase( count, EVW_WF_CPM );
                if (autogen != NULL)
                {
                   sprintf ( buff, "%s %s", EV_NS(autogen->GetName()),
                             EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
                }
                else
                   sprintf ( buff, "%s", "(NoPattern)" );
             }
          }

          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     case HDR_BIT_CPMO:
       {
          if (msd) {
             sprintf ( buff, "%d %s",
                       data_source->GetHeaderCycleOffset (count, EVW_WF_CPM),
                       EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
          }
          else {
             if (data_source->GetHeaderCyclePattern (count, EVW_WF_CPM) != NULL)
             {
                sprintf ( buff, "%d %s",
                          data_source->GetHeaderCycleOffset (count, EVW_WF_CPM),
                          //    EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_CPM)),
                          EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
             }
             else  // if it is not a TIPattern perhaps it is an autogen pattern
             {
                EV_PWTBase *autogen = data_source->GetHeaderCyclePWTBase( count, EVW_WF_CPM );
                if (autogen != NULL)
                {
                   sprintf ( buff, "%s", //EV_NS(autogen->GetName()),
                             EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
                }
                else
                   sprintf ( buff, "%s", "(NoPattern)" );
             }
          }

          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     case HDR_BIT_DPM:
       {
          if (data_source->GetHeaderCyclePattern (count, EVW_WF_DPM) != NULL)
          {
             int scan_bit = data_source->GetHeaderCycleScanBit(count);
             if (scan_bit >= 0 && scan_bit != EVe_WF_INVALID_SCAN_BIT)
                sprintf ( buff, "%d+%s b%d %s",
                          data_source->GetHeaderCycleOffset (count, EVW_WF_DPM),
                          EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_DPM)),
                          scan_bit+1,
                          EV_NS((activep==EVW_WF_DPM) ? "*" : "" ));
             else
                sprintf ( buff, "%d+%s %s",
                          data_source->GetHeaderCycleOffset (count, EVW_WF_DPM),
                          EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_DPM)),
                          EV_NS((activep==EVW_WF_DPM) ? "*" : "" ));
          }
          else sprintf ( buff,"%s", "(NoPattern)" );
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     case HDR_BIT_DPMO:
       {
          if (data_source->GetHeaderCyclePattern (count, EVW_WF_DPM) != NULL)
          {
             int scan_bit = data_source->GetHeaderCycleScanBit(count);
             if (scan_bit >= 0 && scan_bit != EVe_WF_INVALID_SCAN_BIT)
                sprintf ( buff, "%d b%d %s",
                          data_source->GetHeaderCycleOffset (count, EVW_WF_DPM),
                          // EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_DPM)),
                          scan_bit+1,
                          EV_NS((activep==EVW_WF_DPM) ? "*" : "" ));
             else
                sprintf ( buff, "%d %s",
                          data_source->GetHeaderCycleOffset (count, EVW_WF_DPM),
                          // EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_DPM)),
                          EV_NS((activep==EVW_WF_DPM) ? "*" : "" ));
          }
          else sprintf ( buff, "%s", "(NoPattern)" );
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
      */
     case HDR_BIT_PERIOD:
       {
          sprintf ( buff, "%sS Period",
                    EV_NS(feng ( data_source->GetHeaderCyclePeriod (count)/iRatio, 6 ) ));//AA. +iRatio
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     case HDR_BIT_RESULT:
       {
          if ( data_source->IsHeaderCycleFail(count) ) sprintf ( buff,"%s", "FAIL" );
          else sprintf ( buff, "%s","PASS" );
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     case HDR_BIT_WFTREF:
       {
          EVO_TIPattern *lv = data_source->GetHeaderCyclePattern( count, activep ); // 4-18-94 VG
          if ( lv )
          {
             int countn = data_source->GetHeaderCycleOffset( count, activep );
// PAR - this will need to be updated with whatever replaces exec mode
//             EVO_PSeq *Seq = data_source->ActivePatternSequence();
//             EVP_ExecutionMode ExecMode = (Seq != NULL) ? Seq->SequenceType() : EVP_ExecuteNormal;
             EVP_ExecutionMode ExecMode = EVP_ExecuteNormal;
             int dest_start = 0;
             int dest_end = 0;
             //In case of AddrXref we need to get the correct offset in the translated pattern
             ExecutionContextSet ExecCxt (ExecMode); // tool might not be at breakpoint
             PatternLV *patternlv = lv->GetGenericPatternLVI();
             int countn2 = countn;
             if (countn2 < 0) countn2 = 0;
             int NumVecs = patternlv -> GetPatternSize ();
             if (countn2 >= NumVecs) countn2 = NumVecs - 1;
             sprintf ( buff, "%s", EV_NS((char *)patternlv->GetWaveformRef(countn2)));
          }
          else
          {
             char* BasePatWFTable = NULL;
             if (activep == EVW_WF_CPM) // case of autogen pattern
             {
                EV_PWTBase *autogen = data_source -> GetHeaderCyclePWTBase ( count, EVW_WF_CPM);
                if (autogen != NULL)
                {
                   EV_WFTNameId BasePatNameID = autogen -> GetWFTNameID (
                      data_source->GetHeaderCycleOffset (count, EVW_WF_CPM));
                   BasePatWFTable = (char*)BasePatNameID.GetName ();
                }
             }
             sprintf ( buff, "%s", EV_NS(BasePatWFTable) );
          }
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     // GEO
     // case HDR_BIT_TIMSET is commented
     /*
     case HDR_BIT_TIMSET:  // 115542 03-21-2008 AE
       {
          EVO_TIPattern *lv = data_source->GetHeaderCyclePattern( count, activep ); // 4-18-94 VG
          if ( lv )
          {
             int countn = data_source->GetHeaderCycleOffset( count, activep );
             EVO_PatSetup *Setup = data_source->ActivePatSetup();
             EV_DmsdThread *thread = NULL;
             EVP_ExecutionMode ExecMode = EVP_ExecuteNormal;
             if (Setup)
                thread = Setup->GetActiveDmsdThread();
             if (thread)
                ExecMode = thread->GetExecutionMode();
             int dest_start = 0;
             int dest_end = 0;
             //In case of AddrXref we need to get the correct offset in the translated pattern
             if (ExecMode == EVP_ExecuteDVM)
             {
                int sphase = 0, ephase = 0, seven_pin = 0, eeven_pin = 0;
                lv -> GetDestAddr (countn, dest_start, dest_end, sphase, ephase, seven_pin, eeven_pin);
                countn = dest_start;
             }
             ExecutionContextSet ExecCxt (ExecMode); // tool might not be at breakpoint
             const char *waveformRef = NULL;
         PatternLV *patternlv = lv->GetGenericPatternLVI();
         int countn2 = countn;
         if (countn2 < 0) countn2 = 0;
         int NumVecs = patternlv -> GetPatternSize ();
         if (countn2 >= NumVecs) countn2 = NumVecs - 1;
         waveformRef = patternlv->GetWaveformRef(countn2);
             sprintf ( buff, "%s", EV_NS(waveformRef));
          }
          else
          {
             char* BasePatWFTable = NULL;
             if (activep == EVW_WF_CPM) // case of autogen pattern
             {
                EV_PWTBase *autogen = data_source -> GetHeaderCyclePWTBase ( count, EVW_WF_CPM);
                if (autogen != NULL)
                {
                   EV_WFTNameId BasePatNameID = autogen -> GetWFTNameID (
                      data_source->GetHeaderCycleOffset (count, EVW_WF_CPM));
                   BasePatWFTable = (char*)BasePatNameID.GetName ();
                }
             }
             sprintf ( buff, "%s", EV_NS(BasePatWFTable) );
          }
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
*/
     case HDR_BIT_SCAN:
       {
          int scan_bit = data_source->GetHeaderCycleScanBit (count);
          if (scan_bit == EVe_WF_INVALID_SCAN_BIT)
             sprintf (buff, "N/A");
          else if (scan_bit > 0)
             sprintf (buff, "%d", scan_bit);      // capture tool should start showing scan bit from 1
          else                                       // as used in case of HRD_BIT_DPM above
             sprintf (buff, "%s","");
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
       /* //AA. SPR148536
     case HDR_BIT_ACTIONENA:   // LTXun18410 10-19-01 VG
       {
          if ( data_source->GetHeaderCycleAction_Init(count) ) sprintf ( buff, "Enabled Action" );
          else sprintf ( buff,"%s", "Disabled Action" );
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     case HDR_BIT_ACTIONBUS:   //LTXun18410
       {
          //sprintf ( buffer, "ActionBus (" ); // prime string
          sprintf ( buff, "%s", "(" ); // prime string
          int more = 0, wires = data_source->GetHeaderCycleAction_Wire(count);
          if (wires & 0x01 ) { strcat ( buff, "1" ); more++; } // decode bits
          if (wires & 0x02 ) { if (more > 0) strcat ( buff, "," ); strcat ( buff, "2" );  more++; }
          if (wires & 0x04 ) { if (more > 0) strcat ( buff, "," ); strcat ( buff, "3" );  more++; }
          if (wires & 0x08 ) { if (more > 0) strcat ( buff, "," ); strcat ( buff, "4" );  more++; }
          if (wires & 0x10 ) { if (more > 0) strcat ( buff, "," ); strcat ( buff, "5" );  more++; }
          if (wires & 0x20 ) { if (more > 0) strcat ( buff, "," ); strcat ( buff, "6" );  more++; }
          if (wires & 0x40 ) { if (more > 0) strcat ( buff, "," ); strcat ( buff, "7" );  more++; }
          if (wires & 0x80 ) { if (more > 0) strcat ( buff, "," ); strcat ( buff, "8" );  more++; }
          if ( more == 0 ) strcat ( buff, " None )" );  // finish up
          else strcat ( buff, ") Actions" );
          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
       */
       // 115542 01-29-2008 AE - added Pattern Address bit
       // For now, we use CPM data:  update to real data when it becomes available
       //
     case HDR_BIT_PAT:
       {
          if (msd) {
             sprintf ( buff, "%d+%s %s",
                       data_source->GetHeaderCycleOffset (count, EVW_WF_CPM),
                       EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_CPM)),
                       EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
          }
          else {  // VLSI mode
             if (data_source->GetHeaderCyclePattern (count, EVW_WF_CPM) != NULL)
             {
                sprintf ( buff, "%d+%s %s",
                          data_source->GetHeaderCycleOffset (count, EVW_WF_CPM),
                          EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_CPM)),
                          EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
             }
             else  // if it is not a TIPattern perhaps it is an autogen pattern
             {
                EV_PWTBase *autogen = data_source->GetHeaderCyclePWTBase( count, EVW_WF_CPM );
                if (autogen != NULL)
                {
                   sprintf ( buff, "%s %s", EV_NS(autogen->GetName()),
                             EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
                }
                else
                   sprintf ( buff, "%s", "(NoPattern)" );
             }
          }

          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }

       // 115542 01-29-2008 AE - added Pattern Offset bit
       // For now, we use CPMO data:  update to real data when it becomes available
       //
     case HDR_BIT_PATO:   // 115542 01-24-2008 AE
       {
          if (msd) {
             sprintf ( buff, "%d %s",
                       data_source->GetHeaderCycleOffset (count, EVW_WF_CPM),
                       EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
          }
          else {
             if (data_source->GetHeaderCyclePattern (count, EVW_WF_CPM) != NULL)
             {
                sprintf ( buff, "%d %s",
                          data_source->GetHeaderCycleOffset (count, EVW_WF_CPM),
                          //    EV_NS(data_source->GetHeaderCyclePatternByName (count, EVW_WF_CPM)),
                          EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
             }
             else  // if it is not a TIPattern perhaps it is an autogen pattern
             {
                EV_PWTBase *autogen = data_source->GetHeaderCyclePWTBase( count, EVW_WF_CPM );
                if (autogen != NULL)
                {
                   sprintf ( buff, "%s", //EV_NS(autogen->GetName()),
                             EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
                }
                else
                   sprintf ( buff, "%s", "(NoPattern)" );
             }
          }

          tghtw = draw_htext ( bgo, buff, render_color, chth*(num_strs+1), xpix, srtpix, clippix );
          if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width
          num_strs++;
          break;
       }
     default:
       {
          break;
       }
   }
   return hrender_width;
}

iCOORD* capture_frame::get_local_coord ()
{
   return ( local_coord );
}

int capture_frame::DragStart ( int xpos, int ypos, int modifier_key  )
{
    setDropStatus( False );
    bgo_frame *selectedBgo = (bgo_frame*)findBgo ( xpos, ypos );
    if ( selectedBgo )
    {
       int row = selectedBgo->getAppRow();
       int col = selectedBgo->getAppCol();
       if ( row >= 0 && col < 1 )
         if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
         {
            if ( modifier_key & ControlMask )
               local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor ); // 1-6-94 VG
            else local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor ); // 1-6-94 VG
            setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );  // for drag and drop 1-6-94 VG
            setDropStatus( True );
         }
   }
   return ( getDropStatus() );
}


#define SMODE_MOVE 0          // m2 alone
#define SMODE_MOVE_MERGE 1    // Shift+m2
#define SMODE_COPY_MERGE 2    // Ctrl+m2

void capture_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key )
{
  capture_bgo *selectedBgo = NULL;
  int mode = SMODE_MOVE; // move
  //   fprintf ( stderr, "capture_frame::DropSiteUpdate ( %d, %d ),
  //         getDropStatus() = %d\n", xpos,  ypos, getDropStatus() );
  if ( getDropStatus() == True )
    {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = (capture_bgo*)findBgo ( xpos, ypos );
      if ( selectedBgo )
    {
      SharedMemory::lock shmLock;
      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      int udrag_row = getDragSource(EV_DRAG_ROW);
      int udrag_col = getDragSource(EV_DRAG_COL);
      IntArray stream_hdls(BASE_SHMINFO);
      int /*ret = 0,*/ num_streams_on_row = 0;
      if ( modifier_key & ControlMask ) mode = SMODE_COPY_MERGE;
      if ( modifier_key & ShiftMask ) mode = SMODE_MOVE_MERGE;
      // fprintf ( stderr, "drag = %d, %d,  Drop = %d, %d,   mode = %d\n",
      //   udrag_row, udrag_col, row, col, mode );

      if ( data_source )
        {
          if ( row < 0 ) // drag header!
        {
          num_streams_on_row = data_source->GetStreams( udrag_row, stream_hdls );
          if ( num_streams_on_row > 0 )
            {
              data_source->CopyStream( stream_hdls[0] ); // get stream
              if ( data_source->GetStreamType( stream_hdls [0] ) == EVW_WFCHeader )  //checkit.
            {
              set_locked_header (stream_hdls[0] );
            }
              else
            {
              UpdateStatus ( "Can only move a Header to the top position." );
              setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
              setDropStatus ( False );
              return;
            }
            }
        }
          else if ( row != udrag_row ) // merge attempt
        {
          num_streams_on_row = data_source->GetStreams( udrag_row, stream_hdls );

          if ( mode == SMODE_MOVE )
            {
              data_source->Move ( udrag_row, row );
            }
          else if ( mode == SMODE_MOVE_MERGE ) // move the stream - do a true merge
            {
              data_source->CutStream( udrag_row, stream_hdls[0] );
              /*ret =*/ data_source->PasteStream( row );
              // fprintf ( stderr, "Move stream %d from row %d to row %d = %d\n",
              //   stream_hdls[0],udrag_row,row, ret );
            }
          else if ( mode == SMODE_COPY_MERGE ) // copy a stream, leaving old stream there
            {
              data_source->CopyStream( stream_hdls[0] );
              /*ret =*/ data_source->PasteStream( row );
              // fprintf ( stderr, "Copy stream %d from row %d to row %d = %d\n",
              //     stream_hdls[0], udrag_row, row, ret );
            }
        }
        }
    }
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      reload_data_source();  // number of rows may have changed
      update();
      time_base->horz_scrollbar_to_current_stats();
      draw_list();
    }
}

EVW_WFDataLog *capture_frame::get_data_source ()
{
   return ( data_source );
}

// 115542 01-25-2008 AE
int capture_frame::get_dgtl_ctrl()
{
  EVW_WFDataLog *wdl = get_data_source();
  if (wdl) {
     SharedMemory::lock shmLock;
     return get_digital_control(wdl);
  }
  return ev_Dig_None;
}

rowhead_bgo *capture_frame::get_rh_bgo()
{
   TR_DEBUG1 ( LWF_TOOL, BIT_20, 0,"ENTER capture_frame::get_rh_bgo() = %d", last_rh_cache );
   if ( last_rh_cache >= max_rh_cache )
   {
       int number=0;
       rowhead_bgo **temp_cache = NULL;
       if ( rh_cache == NULL )  // no matrix exists, create one
       {
          max_rh_cache = 20;
          rh_cache = new rowhead_bgo *[max_rh_cache];
          memset( rh_cache, 0, ( sizeof( rowhead_bgo* ) * max_rh_cache ));
       }
       else
       {
          temp_cache = new rowhead_bgo *[max_rh_cache+5];
          memset( temp_cache, 0, ( sizeof( rowhead_bgo* ) * ( 5 + max_rh_cache )));
          for ( number = 0; number <max_rh_cache; number++ )
          {
             temp_cache[number] = rh_cache[number];
          }
          delete[] rh_cache;
          rh_cache = temp_cache;
          max_rh_cache = max_rh_cache + 5;
       }
   }
   if ( rh_cache[last_rh_cache] == NULL )  // theres nothing there, create the bgo
   {
       rh_cache[last_rh_cache] = new rowhead_bgo ( local_coord, local_gcm );
       rh_cache[last_rh_cache]->setPixmap ( local_icon );
       rh_cache[last_rh_cache]->setColors( 2, 11 );
       rh_cache[last_rh_cache]->setIdentity ( SELECT_COLOR, 5 ); // select color
       rh_cache[last_rh_cache]->setIdentity ( RO_COLOR, 4 ); // ro color
   }
   rh_cache[last_rh_cache]->resetSafe();
   last_rh_cache++;
   return ( rh_cache[last_rh_cache-1] );
}

capture_bgo *capture_frame::get_cp_bgo()
{
   TR_DEBUG1 ( LWF_TOOL, BIT_20, 0,"ENTER capture_frame::get_cp_bgo() = %d", last_cb_cache );
   if ( last_cb_cache >= max_cb_cache )
   {
       int number = 0;
       capture_bgo **temp_cache = NULL;
       if ( cb_cache == NULL )  // no matrix exists, create one
       {
          max_cb_cache = 20;
          cb_cache = new capture_bgo *[max_cb_cache];
          memset( cb_cache, 0, ( sizeof( capture_bgo* ) * max_cb_cache ));
       }
       else
       {
          temp_cache = new capture_bgo *[max_cb_cache+5];
          memset( temp_cache, 0, ( sizeof( capture_bgo* ) * ( max_cb_cache + 5 )));
          for ( number = 0; number <max_cb_cache; number++ )
          {
             temp_cache[number] = cb_cache[number];
          }
          delete[] cb_cache;
          cb_cache = temp_cache;
          max_cb_cache = max_cb_cache + 5;
       }
   }
   if ( cb_cache[last_cb_cache] == NULL )  // theres nothing there, create the bgo
   {
       cb_cache[last_cb_cache] = new capture_bgo ( local_coord, local_gcm );
       cb_cache[last_cb_cache]->setPixmap ( local_icon );
       cb_cache[last_cb_cache]->setColors( 2, 11 );
       cb_cache[last_cb_cache]->setIdentity ( SELECT_COLOR, 5 ); // select color
       cb_cache[last_cb_cache]->setIdentity ( RO_COLOR, 4 ); // ro color
   }
   cb_cache[last_cb_cache]->resetSafe();
   last_cb_cache++;
   return ( cb_cache[last_cb_cache-1] );
}


void capture_frame::scroll_vert(Widget, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
   capture_frame *frame = (capture_frame *)lframe;
   switch ( acs->reason )
   {
      case XmCR_VALUE_CHANGED: case XmCR_DRAG:
        frame->setScrollRow( acs->value );
        break;
      default : break;
    }
    frame->update();
    frame->draw_list();
}


bgo_frame* capture_frame::userCreateBgo()
{
   TR_DEBUG0 ( LWF_TOOL, BIT_20, 0,"ENTER capture_frame::userCreateBgo()" );
   return ( NULL );
}

void capture_frame::flush_bgo_cache()
{
   TR_DEBUG0 ( LWF_TOOL, BIT_20, 0,"ENTER capture_frame::flush_bgo_cache()" );
    if( cache_length > 0 )
    {
    for(int indx=0; indx<cache_length; indx++)
        {
           bgo_cache[indx] = NULL;  // just unzip it in this class
        }
    cache_length = 0;
        delete [] bgo_cache;//104427 10-18-2005 MEM
    bgo_cache = NULL;
    }
}

bgo_frame* capture_frame::getBgo ( int at_index )
{
   TR_DEBUG1 ( LWF_TOOL, BIT_20, 0,
      "ENTER capture_frame::getBgo( %d )", at_index );
   if ( at_index < 0 ) return ( NULL );
   if ( at_index >= cache_length )
      initCache ( at_index + 5 ); // expand array
   return ( bgo_cache[at_index] );
}

void capture_frame::row_pin_report()
{
  int row = getSelectRow();  // returns select obj row
  if ( row >= 0 && data_source )
    {
      SharedMemory::lock shmLock; // our friend, mr. semaphore
      char report[8192];

      EV_PgidArray pins(BASE_SHMINFO);
      data_source->GetPgids( row, pins );
      memset( report, 0, sizeof(report) ); // clear string big time
      int nn = 0, pgid_num = pins.LargestDefined () + 1;
      if ( pgid_num >0 )
    {
      sprintf ( report, "Row %d Pins: ", row );
      // GEO
      // SPR 154529
      //for ( nn=0; nn<pgid_num; nn++)
      //{
          EV_Pgid temp_pgid = EV_Pgid ( pins[nn] );  // get pgid value
          if ( temp_pgid.GetName() )
          {
            strcat ( report, temp_pgid.GetName() );
            // GEO
            // SPR 154529
            //if ( nn < pgid_num-1)
            //  strcat ( report, ", " );
          }
      //}
      UpdateStatus ( report );
    }
    }
}

void capture_frame::draw_select_marker()              // 9-14-94 VG
{
  Gcm *igcm = get_gcm();
  XRectangle Rc[1];
  int pixel = 0;
  double offset_time = time_base->app_start_time();
  double stime = time_base->app_select_time();

  if ( stime != TR_NO_FLOAT )
    {
      if ( stime >= offset_time && stime < time_base->app_stop_time() ) // on screen ???
        {
      // convert select_marker time to on screen pixel value
      pixel = getWidth(-1) + int ( ( stime - offset_time ) / time_base->app_tpp() );
      // draw it in xor
      Rc[0].x = getWidth(-1);
      Rc[0].y =  getHeight(-1)-5;
      Rc[0].width = Rc[0].height = 32000;
      XSetClipRectangles( igcm->get_display(), (GC)igcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
      XDrawLine( igcm->get_display(), local_coord->swid, (GC)igcm->get_GC(5), pixel, 0, pixel, local_coord->vpH() );
      // fprintf ( stderr,
      //    "draw at %sS, %d pixel starttime = %sS\n", feng (select_marker ), pixel, feng(get_start_time() ) );
        }
    }
}

void capture_frame::draw_time_markers() //10-15-02 VG
{
  Gcm *igcm = get_gcm();
  XRectangle Rc[1];
  int pixel = 0;
  double xtime = 0.0;
  double offset_time = time_base->app_start_time();
  int ii = 0;
  char numcx[2];
  for ( ii=0; ii<7; ii++ )
    {
      xtime = time_base->app_marker_time ( ii );
      if ( xtime != TR_NO_FLOAT )
    {
      if ( xtime >= offset_time && xtime < time_base->app_stop_time() ) // on screen ???
        {
          pixel = getWidth(-1) + int ( ( xtime - offset_time ) / time_base->app_tpp() );
          Rc[0].x = getWidth(-1);
          Rc[0].y =  getHeight(-1)-5;
          Rc[0].width = Rc[0].height = 32000;
          XSetClipRectangles( igcm->get_display(), (GC)igcm->get_GC(GCM_4), 0, 0, Rc, 1, Unsorted );
          XSetForeground ( igcm->get_display(), (GC)igcm->get_GC(GCM_4), igcm->get_color( 17+ii ) );
          XDrawLine( igcm->get_display(), local_coord->swid, (GC)igcm->get_GC(GCM_4), pixel, 0, pixel, local_coord->vpH() );
          numcx[0] = '1'+ ii; // draw the freekin marker name
          numcx[1] = '\0';
          XDrawString ( igcm->get_display(), local_coord->swid, (GC)igcm->get_GC(GCM_4), pixel+2, 20, numcx, 1 );
        }
    }
    }
}

void capture_frame::draw_frame_times()
{
  if ( !evnt_frame ) return;
  Gcm *igcm = get_gcm();
  XRectangle Rc[1];
  int pixel = 0;
  double xtime = 0.0;
  double offset_time = time_base->app_start_time();
  int ii = 0;
  int numf = time_base->app_num_frames();
  for ( ii=0; ii< numf; ii++ )
    {
      xtime = time_base->app_frame_time (ii);
      if ( xtime != TR_NO_FLOAT )
    {
      if ( xtime >= offset_time && xtime < time_base->app_stop_time() ) // on screen ???
        {
          pixel = getWidth(-1) + int ( ( xtime - offset_time ) / time_base->app_tpp() );
          Rc[0].x = getWidth(-1);
          Rc[0].y =  getHeight(-1)-5;
          Rc[0].width = Rc[0].height = 32000;
          XSetClipRectangles( igcm->get_display(), (GC)igcm->get_GC(GCM_6), 0, 0, Rc, 1, Unsorted );
          XSetForeground ( igcm->get_display(), (GC)igcm->get_GC(GCM_6), igcm->get_color(  23 ) );
          XDrawLine( igcm->get_display(), local_coord->swid, (GC)igcm->get_GC(GCM_6), pixel, 0, pixel, local_coord->vpH() );
        }
    }
    }
}

void capture_frame::draw_list() // 9-14-94 VG
{
  set_watch_cursor();
  matrix_frame::draw_list();
  draw_select_marker();
  draw_frame_times();
  draw_time_markers();
  reset_tool_cursor ();
}


int capture_frame::seg_time_in_cycle (int segment, float timex ) // time to cycle conversion
{
  return ( time_base->app_time_in_cycle (segment, timex) );
}
int capture_frame::seg_time_in_cycle_ (int segment, double timex ) //AA. time to cycle conversion
{
  return ( time_base->app_time_in_cycle_ (segment, timex) );
}

int capture_frame::seg_cumm_cycles (int segment)
{
  return ( time_base->app_cumm_cycles (segment) );
}


double capture_frame::get_seg_cumm_time ( int segment, int relative_cycle_number )
{
  return ( time_base->app_cumm_time ( segment, relative_cycle_number ));
}


int capture_frame::seg_is_cycle_visible  ( int segment, int cycle, double srt, double stp )  // is cycle in time range?
{
  return ( time_base->app_is_cycle_visible  ( segment, cycle, srt, stp ));
}


int capture_frame::get_cycle_usage ( char_list_xt *xlist ) // for goto cycle
{
  if ( xlist && data_source )
    {
      // walk down segment structures, create composite list
      PointerKeeper<cycle_builder>localcycles;
      int segx = 0, cycle=0, cmax = 0, lc = 0, lclast = 0;
      cycle_builder *data_pod = NULL, *info_pod = NULL;
      int nseg = time_base->app_num_headers();
      for ( segx = 0; segx<nseg; segx++) // do all header stream caches
    {
      if ( time_base->app_is_cumm_valid (segx) ) // is it valid?
        {
          if ( data_source->StreamExists( time_base->app_handle(segx) ))
        {
          cmax = time_base->app_cumm_cycles(segx); // get all
          data_source->ProcessStream ( time_base->app_handle(segx) ); // "do" a stream

          for ( cycle=0;cycle<cmax; cycle++ ) // walk it
            {
              data_pod = new cycle_builder; // make datapod...
              data_pod->set_time ( time_base->app_cumm_time(segx,cycle) );
              data_pod->set_vsid ( time_base->app_vsid(segx) );
              data_pod->set_cycle ( data_source->GetHeaderCycle(cycle) );//AA. SPR 148648
              data_pod->set_pf ( data_source->IsHeaderCycleFail(cycle) );

              lclast = localcycles.get_last()+1; // how many in composite
              lc=0;
              info_pod = localcycles.get_pointer_address(lc);
              // do insert sort into pointerkeeper
              while ( info_pod && info_pod->get_time() <= data_pod->get_time() )
            {
              lc++;
              info_pod = localcycles.get_pointer_address(lc);
            }
              localcycles.insert_pointer_address ( lc, data_pod );
            }
        }
        }
    }
      // create string representation of pointerkeeper
      char buff[128];
      lclast = localcycles.get_last()+1; // how many in composite
      for ( lc=0; lc< lclast; lc++ )
    {
      info_pod = localcycles.get_pointer_address(lc);
      buff[0] = '\0';
      EVP_DomainId domainId(info_pod->get_vsid());

      const char *sname = domainId.GetDomainName();
      if ( info_pod )
        {
          sprintf ( buff, "%7ss %s Cycle %3d %s",
            EV_NS(feng( info_pod->get_time(),5)),
            sname?sname:"",
            info_pod->get_cycle(),
            info_pod->get_pf()?"Fail":"Pass" );

        }
      xlist->set_entry ( lc, buff);
    }
      return lclast;
    }
  return 0;
}

int capture_frame::select_nearest_event ( int to_marker, int run_silent, double opt_time ) // = TR_NO_FLOAT
{
  if ( data_source )
    {
      int row = getSelectRow();  // returns select obj row
      IntArray row_streams(BASE_SHMINFO);
      EVW_WFCEventData before_cell, after_cell;
      EVW_WFEventHdl xhandle = -1;
      float stime = TR_NO_FLOAT;
      float closest_so_far = TR_NO_FLOAT, checktime = TR_NO_FLOAT;
      int max_strm = 0;
      if ( row == -1 ) // were in a f-ing sticky header! get the real header
    {              // stream or bail! LTXun24626 11/21/02 VG
      if (locked_header_stream < 0 ) return 0;
      row_streams[0] = locked_header_stream;
      max_strm = 1;
    }
      else
    max_strm = data_source->GetStreams( row, row_streams ); // get array of streams ...

      for ( int strm = 0; strm < max_strm; strm++)
    {
      if ( data_source->StreamExists( row_streams[strm] ))
        {
          if ( data_source->GetStreamType( row_streams[strm] ) == EVW_WFCHeader )
        { // early exit
          if ( run_silent == False )
            UpdateStatus ( "Function not avaliable in a Header row." );
          return False; // no work
        }
          else if ( data_source->GetStreamType( row_streams[strm] ) == EVW_WFCAnalogWaveform )
        { // early exit
          if ( run_silent == False )
            UpdateStatus ( "Function not avaliable in a Scope row." );
          return False; // no work
        }

          if ( opt_time == TR_NO_FLOAT )
        stime = time_base->app_select_time();
          else stime = opt_time;

          if ( stime == TR_NO_FLOAT ) // no not at all.
        {
          if ( run_silent == False )
            UpdateStatus ( "Can not determine time location, please click in the desired cycle and retry" );
          return False; // no work
        }

          data_source->ProcessStream ( row_streams[strm] ); // "do" a stream

          // seek forward & backward, see which is closer...
          xhandle = data_source->FindEvent( stime, EVW_WF_BACKWARD );
          before_cell = data_source->GetEvent(xhandle );

          checktime = fabs(stime - before_cell.GetTime());

          if ( closest_so_far == TR_NO_FLOAT ) // init it
        {
          closest_so_far = checktime;
        }

//   fprintf ( stderr, "select_nearest_event(b) row:%d str:%d, handl:%d\t time %sS\t delta:%sS\t closest:%sS\n",
//    row, row_streams[strm], xhandle, feng(before_cell.GetTime(),5), feng(checktime,5), feng(closest_so_far,5) );

          if ( checktime <= closest_so_far )
        {
          if ( to_marker == -1 )
            time_base->app_set_select_time ( before_cell.GetTime(), time_base->app_select_seg());
          else // set a marker
            {
              time_event_marker *mkr1 = time_base->app_get_user_marker ( to_marker );
              if (mkr1)
            mkr1->set_marker ( row_streams[strm], xhandle,
                       time_base->app_select_seg(), before_cell.GetTime() );
            }
          closest_so_far = checktime;
        }

          xhandle = data_source->FindEvent( stime );
          after_cell = data_source->GetEvent(xhandle);
          checktime = fabs( after_cell.GetTime() - stime );

//   fprintf ( stderr, "select_nearest_event(a) row:%d str:%d, handl:%d\t time %sS\t delta:%sS\t closest:%sS\n",
//    row, row_streams[strm], xhandle, feng(after_cell.GetTime(),5), feng(checktime,5), feng(closest_so_far,5) );

          if ( checktime <= closest_so_far )
        {
          if ( to_marker == -1 )
            time_base->app_set_select_time ( after_cell.GetTime(), time_base->app_select_seg() );
          else // set a marker
            {
              time_event_marker *mkr2 = time_base->app_get_user_marker ( to_marker );
              if (mkr2)
            mkr2->set_marker ( row_streams[strm], xhandle,
                       time_base->app_select_seg(), after_cell.GetTime() );
            }
          closest_so_far = checktime;
        }
        }
    }
      if ( run_silent == False )
    time_base->app_update_draw_list ( DRAW_ONLY ); //just redraw everyone
    }
  return True; // was able to complete task
}


int capture_frame::marker_report ( char_list_xt *xlist )
{
  if ( xlist)
    {
      char buff[132];
      int ii=0;
      double tim = TR_NO_FLOAT;
      if ( time_base->app_select_time() == TR_NO_FLOAT )
    sprintf ( buff, "%s", "Select Marker = OFF" );
      else
    sprintf ( buff,"Select Marker = %sS", feng (  time_base->app_select_time() ) );
      xlist->set_entry ( 0, buff );

      for ( ii=0; ii<time_base->app_num_markers(); ii++ )
    {
      //      if ( et_marks[ii].get_marker_time() == TR_NO_FLOAT )
      tim = time_base->app_marker_time(ii);
      if ( tim == TR_NO_FLOAT )
        sprintf (buff, "Marker %d = OFF", ii+1 );
      else
        sprintf ( buff,"Marker %d = %sS", ii+1, feng ( tim ) );
      xlist->set_entry ( 1+ii, buff );
    }
      return ( 1+ii );
    }
  return 0;
}


#define PIN_COL -1
#define WAVE_COL 0
#define DRAG_TOL 8 // how many pixels to move to decide were doing a drag operation
#define DRAG_DISARMED  -1
#define DRAG_ARMED      0
#define DRAG_INPROGRESS 1


// this function will draw an xor box relative to the anchor point 2-5-03 VG
void draw_funky_box ( Window win, int anchorx, int anchory, int movex, int movey )
{
  XRectangle Rc[1];
  Rc[0].x = Rc[0].y = 0; Rc[0].width = Rc[0].height = 32000; // allow drawing everywhere
  XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );

  Rc[0].x = anchorx;
  if ( movex < anchorx ) Rc[0].x = movex;  // find the lowest value for origin of X rectangle
  Rc[0].y = anchory;
  if ( movey < anchory ) Rc[0].y = movey;// find the lowest value for origin of X rectangle
  Rc[0].width = abs (movex - anchorx);  // find abs sizes
  Rc[0].height = abs (movey - anchory);
  XFillRectangles( gcm->get_display(), win, (GC)gcm->get_GC(5), Rc, 1 ); // do it.
}

void capture_frame::x_events ( Widget dav, XtPointer lframe, XEvent *event )  // event handler
{
  capture_frame *frame = ( capture_frame*)lframe;
  bgo_frame *selectedBgo = NULL;
  bgo_frame *lastTh = NULL;
  //static Time oldtime; // 11-3-93 VG
  Gcm *igcm = frame->get_gcm();
  XRectangle Rc[1];
  Dimension width = 0, height = 0;
  time_share_base *gtb = frame->get_time_base();

  static int an_x = 0, an_y = 0, la_x = 0, la_y = 0, dragon = 0; // for drag ops
  static double measure_start = TR_NO_FLOAT;

  switch ( event->type )
  {
     case Expose :
         {
         TR_DEBUG1 ( LWF_TOOL, BIT_23, 0, "capture_frame::x_events () Expose, serial = 0x%X", event->xany.serial );
         do { ; } // to compress the expose events in the queue ??
         while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
         frame->draw_list();
        }
     break;
     case ConfigureNotify :
         {
           int prev_h = frame->getWindowHeight();
           int prev_w = frame->getWindowWidth();

           if ( event->xconfigure.width < prev_w || event->xconfigure.height < prev_h )
           {
         frame->clearWindow();

         TR_DEBUG2 ( LWF_TOOL, BIT_23, 0, "capture_frame::x_events () ConfigureNotify %dx%d - shrinking",
             event->xconfigure.width, event->xconfigure.height );
         frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
         // frame->set_time_per_pixel ( frame->get_time_per_pixel() );
         frame->update();
         frame->draw_list();
           }
           else
           {
              TR_DEBUG2 ( LWF_TOOL, BIT_23, 0, "capture_frame::x_events () ConfigureNotify %dx%d - growing",
                event->xconfigure.width, event->xconfigure.height );
          // frame->set_time_per_pixel ( frame->get_time_per_pixel() );
              frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
              frame->update();
              frame->draw_list();

           }
       frame->vert_scrollbar_to_current_stats(); // 75266 update SB too.
         }
         break;

     case ButtonPress:

       TR_DEBUG0 ( LWF_TOOL, BIT_23, 0, "capture_frame::x_events () ButtonPress");
       if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
     {
       frame->set_last_x_pixel(event->xbutton.x); // 4-13-94 VG
       selectedBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y );
       if ( selectedBgo )  // see if we have a bgo to select, for a variety of reasons.
         {
           lastTh = frame->getSelectedBgo(); // find if a bgo was previously selected.
           if (lastTh )
         if ( lastTh != selectedBgo ) // if so, unselect it.
           {
             lastTh->setSelect(0);
             lastTh->show();
           }
           selectedBgo->setSelect(1);   // try to set this BGO to selected
           selectedBgo->show();         // and process the real selected BGO
           frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol());
           frame->get_time_base()->app_select_sheet ( frame );
         }
       //oldtime = event->xbutton.time;  // collect double click info.

       if ( selectedBgo ) //we are somewhere, do something
         {
           if ( selectedBgo->getAppCol() == WAVE_COL )
         {
           char mkrreport[1024];
           int pix_change = frame->get_last_x_pixel() - frame->getWidth(PIN_COL); // get delta
           int stime = int ( gtb->app_start_time() / gtb->app_tpp()) + pix_change; // convert to pixels
           double now_time = (double) stime * gtb->app_tpp();  // convert to time
           if ( event->xbutton.button == 1 )
             {
               if ( event->xbutton.state & ( ControlMask | ShiftMask) ) // grab|magnify modifiers
             {
               measure_start = now_time;
               sprintf ( mkrreport, "Time = %sS", feng ( now_time ));
               UpdateStatus (mkrreport);
               an_x = event->xbutton.x;  // cache anchor point, etc
               an_y = event->xbutton.y;
               la_x = event->xbutton.x;
               la_y = event->xbutton.y;
               dragon = DRAG_ARMED; // armed for action on drag...
               gtb->app_update_draw_list( DRAW_ONLY );
             }
               else
               {
	       frame->SetLastRow ( selectedBgo->getAppRow()); // 147730
                        // GEO
                        EVW_WFDataLog* wfd = frame->get_data_source();
                        dragon =  DRAG_DISARMED; // disarm drag feature on unmodified M1 click.
                    }
             }
         }
           else // PIN_COL
         {
             int selRow = selectedBgo->getAppRow();
             bool bNeedUpdate = ((selRow >= 0) && (selRow != frame->m_lastSelPRow));
             if(bNeedUpdate)
             {
                 // Update the header to be the header stream for the row that was clicked.
                 // Note that it's technically possible for a row to contain streams with more than
                 // one header if the user put pins from multiple slices on a capture config row and
                 // used the bus feature. In that case they just get the first header stream.
                 IntArray row_streams(BASE_SHMINFO);
                 EVW_WFDataLog* wfd = frame->get_data_source();
                //  SPR 158433
                // wfd should be checked for NULL
                if (wfd)
                {
                    int max_strm = wfd->GetStreams( selRow, row_streams );     // get array of streams for the selected row
                    if ( max_strm > 0 && wfd->StreamExists( row_streams[0] ) ) // get the first stream in that row.
                    {
                        EVW_WFStreamHdl header_handle = wfd->GetHeaderHandle (row_streams[0]); // get header for first stream
                        if (wfd->StreamExists( header_handle))
                            frame->set_locked_header(header_handle);          // set the header stickily
                    }
                    frame->ChangeHeader();                                    // now display the new header
                    frame->m_lastSelPRow = selRow;                            // track the selected row so that we don't update unnecessarily.
                }
             }
             dragon = DRAG_DISARMED; // disarm drag feature on M1 click in pin column
         }
         }

       if (event->xbutton.button == 3)
         {
           if ( (event->xbutton.state & ShiftMask ) && ( event->xbutton.x > gtb->app_get_col0() ) ) // place Mkr2
         {
           double start = gtb->app_marker_time(0);
           double stop = gtb->app_start_time()+((event->xbutton.x-frame->getWidth(PIN_COL))* gtb->app_tpp());
           gtb->app_user_marker_time ( 1, stop );
           gtb->app_update_draw_list( DRAW_ONLY );
           char rangereport[1024];
           if ( start != TR_NO_FLOAT && stop != TR_NO_FLOAT )
             {
               if ( start<stop )
             sprintf ( rangereport, "Marker1=%sS, Marker2=%sS, Delta=%sS, Freq=%sHz",
                   feng (start), feng (stop), feng (stop-start), feng ( 1.0/fabs(stop-start)) );
               else
             sprintf ( rangereport, "Marker2=%sS, marker1=%sS, Delta=%sS, Freq=%sHz",
                   feng (stop ), feng (start), feng (start-stop), feng ( 1.0/fabs(start-stop)) );
               UpdateStatus ( rangereport );
             }
         }
           else // let popups happen on unmodified m3 and Control+M3
         {
           double tx = gtb->app_start_time()  // calc NOW time
             +((event->xbutton.x-frame->getWidth(PIN_COL))
               * gtb->app_tpp());                  // LTXun25695  2-13-03 VG
           gtb->app_set_select_time ( tx, -1 );    // set selectTime so m3 only ops know where
           gtb->app_update_draw_list( DRAW_ONLY ); // they are, redraw select marker.
           int numheaders = gtb->app_num_headers(); // single segment programs are different

           evm_multimenu *menus = frame->get_menus();
           if ( selectedBgo )
             {
               int is_header = False;
               if (selectedBgo->getAppRow() >= 0 )
             {
               IntArray strow (BASE_SHMINFO); // get row streams, find out if its a header or not.
               EVW_WFDataLog *wfdlog = frame->get_data_source();
               if (wfdlog)
                 {
                   int maxs = wfdlog->GetStreams( selectedBgo->getAppRow(), strow );
                   if ( maxs > 0 )
                 {
                   if ( wfdlog->GetStreamType(strow[0]) == EVW_WFCHeader ) is_header = True;
                 }
                 }
             }
               if ( selectedBgo->getAppRow() == -1 )  // row -1
             {
               if ( numheaders == 1 && selectedBgo->getAppCol() == PIN_COL )
                 menus->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
               else if ( numheaders == 1 && selectedBgo->getAppCol() == WAVE_COL )
                 menus->popup_menu( MENU_HEADER, (XButtonPressedEvent*)event );
               else if ( selectedBgo->getAppCol() == PIN_COL )
                 menus->popup_menu( MENU_CORNER, (XButtonPressedEvent*)event );
               else if ( selectedBgo->getAppCol() == WAVE_COL )
                 menus->popup_menu( MENU_STICKY, (XButtonPressedEvent*)event ); // LTXun25794
               else
                 menus->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
             }
               else if ( selectedBgo->getAppCol() == PIN_COL && selectedBgo->getAppRow() > -1)
               {
               EVW_WFDataLog *wfdlog = frame->get_data_source();
               if (wfdlog &&  wfdlog->NumStreams() != 0)
                   menus->popup_menu( MENU_ROW, (XButtonPressedEvent*)event );
               }
               else if ( selectedBgo->getAppCol() == WAVE_COL && selectedBgo->getAppRow() > -1 )
             {
               if ( is_header )
                 menus->popup_menu( MENU_HEADER, (XButtonPressedEvent*)event );
               else
                 menus->popup_menu( MENU_STREAM, (XButtonPressedEvent*)event );
             }
               else menus->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
             }
           else menus->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
         }
         }
     } // sel bgo
       else if ( event->xbutton.button == 2 )
     {
       int col0_check = False; // figure out which column we are in. cant depend on bgo selection w/m2
       if ( event->xbutton.x > gtb->app_get_col0() ) col0_check = True;

       if ( (event->xbutton.state & ControlMask ) && col0_check ) // magnify between Mkr1 & Mrk2
         {
           double start = gtb->app_marker_time(0);
           double stop = gtb->app_marker_time(1);
           char rangereport[1024];
           if ( start != TR_NO_FLOAT && stop != TR_NO_FLOAT )
         {
           if ( start < stop )
             sprintf ( rangereport, "Marker1=%sS, Marker2=%sS, Delta=%sS, Freq=%sHz",
                   feng (start), feng (stop), feng (stop-start), feng ( 1.0/fabs(stop-start)) );
           else
             sprintf ( rangereport, "Marker2=%sS, marker1=%sS, Delta=%sS, Freq=%sHz",
                   feng (stop ), feng (start), feng (start-stop), feng ( 1.0/fabs(start-stop)) );
           UpdateStatus ( rangereport );
           gtb->zoom_range( start, stop );
         }
         }
      else if ( (event->xbutton.state & ShiftMask ) && col0_check ) // place Mkr1
         {
           double start = gtb->app_start_time()+((event->xbutton.x-frame->getWidth(PIN_COL))* gtb->app_tpp());
           gtb->app_user_marker_time ( 0, start );
           gtb->app_update_draw_list( DRAW_ONLY );
           double stop = gtb->app_marker_time(1);
           char rangereport[1024];
           if ( start != TR_NO_FLOAT && stop != TR_NO_FLOAT )
         {
           if ( start<stop )
             sprintf ( rangereport, "Marker1=%sS, Marker2=%sS, Delta=%sS, Freq=%sHz",
                   feng (start), feng (stop), feng (stop-start), feng ( 1.0/fabs(stop-start)) );
           else
             sprintf ( rangereport, "Marker2=%sS, marker1=%sS, Delta=%sS, Freq=%sHz",
                   feng (stop ), feng (start), feng (start-stop), feng ( 1.0/fabs(start-stop)) );
           UpdateStatus ( rangereport );
         }
         }
       else if ( !col0_check ) // let pin col operations happen
         {
           int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
           if ( is_wacked == False )
         {
           Rc[0].x = Rc[0].y = 0; Rc[0].width = Rc[0].height = 32000;
           XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
           frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
         }
         }
     }
       break;

  case LeaveNotify :
    frame->DragCancel();
    frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
    break;

  case ButtonRelease :
    if ( event->xbutton.button == 2 )
      {
        // hnalband: SPR155205 - Removed "if ( event->xbutton.x < gtb->app_get_col0() )  // only for pin col" line to fix long time resize problem.
        frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        frame->stopDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
      }
    // hnalband: SPR153685 - changed if statement to skip mouse wheel scrolling.
    else if (event->xbutton.button != 4 && event->xbutton.button != 5 &&
             event->xbutton.button != 6 && event->xbutton.button != 7)
      // we just clicked somewhere, give a report, let's waste some UI time. 8-16-94 VG
      {
    SharedMemory::lock shmLock;
    int release_row = -1, release_col = -2;
    IntArray row_streams(BASE_SHMINFO);
    int have_profiler = False;
    int have_analog = False;
    double scopehi = -1e-10, scopelo = 1e10, scoperes = 0.0;
    int vsid = -1, max_strm = 0, strm = 0;

    EVW_WFDataLog *wfdlog = frame->get_data_source();
    //  if ( ( frame->get_last_x_pixel() < frame->getWidth(-1) ) || wfdlog == NULL )

    if ( wfdlog == NULL ) // we have no object, just get out
      {
        UpdateStatus ( "" );
        return;
      }

    int pixel = frame->get_last_x_pixel() - frame->getWidth(PIN_COL); // where are we?
    double screen_time = gtb->app_start_time() + ( pixel * gtb->app_tpp() ); // calc screen time

    if ( dragon == DRAG_INPROGRESS ) // a drag operation was in progress, stop it
      {
        draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y ); // undraw last
        an_x = 0;
        an_y= 0;
        la_x= 0;
        la_y= 0; // reset all values
        dragon = DRAG_DISARMED;
        double now_time = gtb->app_start_time()+((event->xbutton.x-frame->getWidth(PIN_COL))* gtb->app_tpp());
        char rangereport[1024];

        if ( event->xbutton.state & ShiftMask) // retro - measure report
          {
        if ( measure_start != TR_NO_FLOAT && now_time != TR_NO_FLOAT )
          {
            if ( measure_start< now_time )
              sprintf ( rangereport, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
                feng (measure_start), feng (now_time),
                feng ( now_time-measure_start),
                feng ( 1.0/fabs( now_time-measure_start)) );
            else
              sprintf ( rangereport, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
                feng (now_time ), feng (measure_start),
                feng (measure_start-now_time ),
                feng ( 1.0/fabs(measure_start-now_time)) );
            UpdateStatus ( rangereport );
            gtb->app_update_draw_list( DRAW_ONLY );
          }
        return;
          }
        if ( event->xbutton.state & ControlMask ) // retro zoom
          {
        if ( measure_start != TR_NO_FLOAT && now_time != TR_NO_FLOAT )
          {
            if ( measure_start< now_time )
              sprintf ( rangereport, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
                feng (measure_start), feng (now_time),
                feng ( now_time-measure_start),
                feng ( 1.0/fabs(now_time-measure_start)) );
            else
              sprintf ( rangereport, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
                feng (now_time ), feng (measure_start),
                feng (measure_start-now_time ),
                feng ( 1.0/fabs(measure_start-now_time)) );
            UpdateStatus ( rangereport );
            //2-10-03 VG find start and stop rows, scroll to lowest number.
            int scrollrow = frame->getSelectRow(); // startrow
            lastTh = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y );
            if ( lastTh ) // are we in a bgo pray tell ? yes, ty
              {
            if (scrollrow > lastTh->getAppRow() )
              scrollrow = lastTh->getAppRow();
              }
            if ( scrollrow < 0 ) scrollrow = 0; // cap it.
            frame->setScrollRow (scrollrow); // do IT! row scroll
            EVM_position_scrollbar ( frame->getVsb(),  scrollrow, False ); // do sb too
            gtb->zoom_range( measure_start, now_time );
            return;
          }
          }

      }

    lastTh = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y );  // WHERE ARE WE ???
    if ( lastTh ) // are we in a bgo pray tell ? yes, ty
      {
        release_row = lastTh->getAppRow();
        release_col = lastTh->getAppCol();  // location of the release bgo
        if ( release_row >= 0 )
          {
        max_strm = wfdlog->GetStreams( release_row, row_streams ); // get array of streams ...
        for ( strm = 0; strm < max_strm; strm++)
          {
            if ( wfdlog->StreamExists( row_streams[strm]) )
              {
            wfdlog->ProcessStream ( row_streams[strm] );       // do a stream
            if ( wfdlog->GetType() == EVW_WFCProfiler ) // 1-10-96 VG
              have_profiler = True;
            if ( wfdlog->GetType() == EVW_WFCAnalogWaveform )
              {
                have_analog = True;
                scoperes = (wfdlog->GetEvent(0)).GetLevel(); // ( LevelHi - LevelLo )/ (Steps -1)
                if(scopehi < (wfdlog->GetEvent(2)).GetLevel() + scoperes/2)
                  scopehi = (wfdlog->GetEvent(2)).GetLevel() + scoperes/2;

                if(scopelo > (wfdlog->GetEvent(1)).GetLevel() - scoperes/2)
                  scopelo = (wfdlog->GetEvent(1)).GetLevel() - scoperes/2; // Possible LOWest sample
              }
              }
          }
          }
      }
    if ( have_profiler ) // find the nearest window open or single event.
      {
        if ( release_col < WAVE_COL ) return; // no pin report

        if ( release_row >= 0 )
          {
        max_strm = wfdlog->GetStreams( release_row, row_streams ); // get array of streams ...
        for (strm = 0; strm < max_strm; strm++)
          {
            if ( wfdlog->StreamExists( row_streams[strm]) )
              {
            wfdlog->ProcessStream ( row_streams[strm] );       // do a stream
            if ( wfdlog->GetType() == EVW_WFCProfiler ) // 1-10-96 VG
              {
                char buffer[1024];
                EVW_WFEventHdl nearest = wfdlog->FindEvent( screen_time );
                if ( nearest != -1 ) // report on closest event in the stream
                  {
                EVW_WFCEventData cell = wfdlog->GetEvent( nearest );
                sprintf ( buffer, "At %sS = %sS %s  %s:%d", EV_NS(feng( screen_time ,5)),
                      EV_NS(feng( cell.GetTime(),5)),
                      EV_NS(cell.get_dscp() == -1 ? "" : wfdlog->profiler_str (cell.get_dscp())),
                      EV_NS(cell.get_file() == -1 ? "" : wfdlog->profiler_str (cell.get_file())),
                      cell.get_line() == -1 ? 0 : cell.get_line() ); // fix linenum 6-18-02 VG
                frame->draw_select_marker(); //undo it 1st ? 3-28-97 VG
                gtb->app_set_select_time ( screen_time, 0 ); // 9-14-94 VG
                UpdateStatus (buffer);
                gtb->app_update_draw_list( DRAW_ONLY); // frame->draw_select_marker(); // 9-14-94 VG
                  }
                else // nothing here to see, move along.
                  {
                sprintf ( buffer, "At %sS = No events before this time...", EV_NS(feng(screen_time,5) ));
                frame->draw_select_marker(); //undo it 1st ? 3-28-97 VG
                gtb->app_set_select_time ( screen_time, 0 ); // 9-14-94 VG
                UpdateStatus (buffer);
                gtb->app_update_draw_list( DRAW_ONLY); //frame->draw_select_marker(); // 9-14-94 VG
                  }
              }
              }
          }
          }
      }
    else // we do the usual thing, take care of general capture m1 and m3 event completion
      {
        if ( release_col < WAVE_COL ) // we landed in the pin column, just report.
          {
        if ( release_col == PIN_COL ) frame->row_pin_report();
        return;
          }

        if ( event->xbutton.button == 3
        && ( event->xbutton.state & ShiftMask )
         && ( event->xbutton.x > gtb->app_get_col0()) ) return; // Wave col + Shift + M3 = Place Time Marker 2, report

        char buffer[300];
        buffer[0] = '\0';
        if (release_row >= 0 )
          max_strm = wfdlog->GetStreams( release_row, row_streams ); // get array of streams ...

        if ( max_strm > 0 && wfdlog->StreamExists( row_streams[0] ) )
          {
        vsid = wfdlog->GetVSegID ( row_streams[0] ); // hack to get 1st streams vsid.
        EVW_WFStreamHdl h1 = wfdlog->GetHeaderHandle ( row_streams[0] ); // get the header for what
        wfdlog->ProcessStream (h1);                  // we are about to do...
        int cycle = frame->seg_time_in_cycle ( vsid, screen_time ); // what cycle does that factor out to be

        if ( cycle >= 0 )
          {
            int count = 0;
            const char *ptext = NULL;
            char cpm_buffer[128], dpm_buffer[128], wref[64];
            EVW_WFPatternType activep = EVW_WF_CPM;  // 4-13-94 VG
            // hnalband: SPR154256 - removed initialization "activep = wfdlog->GetHeaderCycleActivePattern(cycle); // 4-13-94 VG"
            cpm_buffer[0] = '\0';
            dpm_buffer[0] = '\0';
            wref[0] = '\0';
            if (wfdlog->GetHeaderCyclePattern (cycle, EVW_WF_CPM) != NULL)
              {
            sprintf ( cpm_buffer, "%d+%s %s",
                  wfdlog->GetHeaderCycleOffset (cycle, EVW_WF_CPM),
                  EV_NS(wfdlog->GetHeaderCyclePatternByName (cycle, EVW_WF_CPM)),
                  EV_NS((activep==EVW_WF_CPM) ? "*" : "" ));
              }
            else sprintf ( cpm_buffer,"%s", "(NoPattern)" );

            if (wfdlog->GetHeaderCyclePattern (cycle, EVW_WF_DPM) != NULL)
              {
            sprintf ( dpm_buffer, "%d+%s %s",
                  wfdlog->GetHeaderCycleOffset (cycle, EVW_WF_DPM),
                  EV_NS(wfdlog->GetHeaderCyclePatternByName (cycle, EVW_WF_DPM)),
                  EV_NS((activep==EVW_WF_DPM) ? "*" : "" ));
              }
            else sprintf ( dpm_buffer,"%s", "(NoPattern)" );
            frame->draw_select_marker(); //undo it 1st ? 3-28-97 VG
            gtb->app_set_select_time ( screen_time, vsid ); // 9-14-94 VG

            char levstr[40] = "";
            if( have_analog ) // we hit a scope stream, give a report on the voltage at the pixel.
              {
            int yPos = lastTh->yPos();
            int yExt = lastTh->yExt();
            int y = event->xbutton.y;
            double level = (yPos + yExt - y - 1)*(scopehi-scopelo)/(yExt-2) + scopelo;
            sprintf(levstr, " ,Level = %sV", EV_NS(feng(level,5)));
              }

            EVP_DomainId domainId(vsid);
            const char *sname =domainId.GetDomainName(); // segment name

            snprintf ( buffer, sizeof(buffer), "Cursor @ %sS Abs, %sS Rel, %s, Cycle %d, %sS period, %s, %s, %s, %s",
                  EV_NS(feng ( screen_time, 5 )),
                  EV_NS(feng ( screen_time - frame->get_seg_cumm_time(vsid, cycle), 5 )),
                  sname?sname:"",
                  wfdlog->GetHeaderCycle(cycle),
                  EV_NS(feng ( wfdlog->GetHeaderCyclePeriod (cycle), 5 )),
                  EV_NS(cpm_buffer),
                  EV_NS(dpm_buffer),
                  EV_NS(wref ),
                  levstr);
            UpdateStatus (buffer); // give a general report for a capture stream

            gtb->app_update_draw_list( DRAW_ONLY); //frame->draw_select_marker(); // 9-14-94 VG
          }
        else // else  no cycle - just give abs time
          {
            frame->draw_select_marker(); //undo it 1st ? 3-28-97 VG
            gtb->app_set_select_time ( screen_time, SEG_0 ); // 9-14-94 VG
            snprintf ( buffer, sizeof(buffer), "Cursor @ %sS Abs", EV_NS( feng ( screen_time, 5) ));
            UpdateStatus ( buffer );
            gtb->app_update_draw_list( DRAW_ONLY); //frame->draw_select_marker(); // 9-14-94 VG
          }
          }
        else // else no stream - just give abs time
          {
        frame->draw_select_marker(); //undo it 1st ? 3-28-97 VG
        gtb->app_set_select_time ( screen_time, SEG_0 ); // 9-14-94 VG
        snprintf ( buffer, sizeof(buffer), "Cursor @ %sS Abs", EV_NS( feng ( screen_time, 5) ));
        UpdateStatus ( buffer );
        gtb->app_update_draw_list( DRAW_ONLY); //frame->draw_select_marker(); // 9-14-94 VG
          }
      } // usual thing...
      }
    break;
  case MotionNotify:

    if ( event->xmotion.state & Button2Mask )
      frame->motionDragArea( event->xmotion.x, event->xmotion.y );
    else if ( event->xmotion.state & Button1Mask )  // see if we got the right button
      {
    if ( event->xbutton.state & ( ControlMask | ShiftMask) ) //see if we have mofofiers held
      {
        if ( dragon == DRAG_ARMED ) // check to see if we move more than tolerence
          {
        if ( abs ( an_x - event->xmotion.x ) > DRAG_TOL || abs ( an_y - event->xmotion.y ) > DRAG_TOL )
          {
            dragon = DRAG_INPROGRESS; // we triggered it!
            draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
            draw_funky_box ( XtWindow(dav), an_x, an_y, event->xmotion.x, event->xmotion.y );
            la_x = event->xmotion.x;
            la_y = event->xmotion.y;
          }
          }
        else if (dragon == DRAG_INPROGRESS )  // were in a drag situation, update it
          {
        if ( la_x != event->xmotion.x || la_y != event->xmotion.y ) // do it on deltas.
          {
            draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
            draw_funky_box ( XtWindow(dav), an_x, an_y, event->xmotion.x, event->xmotion.y );
            la_x = event->xmotion.x;
            la_y = event->xmotion.y;
          }
          }
      }
      }
    break;

  default :
    break;
  }
}



void capture_frame::stopDragArea( int current_x, int current_y, int modifier_key )
{
    int target_size = 0, neighbor_size = 0;
    int peter_paul = False;

    if (  modifier_key & ShiftMask ) peter_paul = True;

    XUndefineCursor( local_gcm->get_display(), local_coord->swid ); // 1-11-94 VG
    XFlush( local_gcm->get_display() );

    if ( drag_mode == LEFT_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line

     time_base->app_col_resize ( current_x );

     // hnalband: SPR155205 - Added to fix right side white space problem when resize (make smaller) pin header.
     setWindowExtents (getWindowWidth(), getWindowHeight(), True);
     update();
     draw_list();
     //

    }
    else if ( drag_mode == RIGHT_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line

     time_base->app_col_resize ( current_x );

     // hnalband: SPR155205 - Added to fix right side white space problem when resize (make smaller) pin header.
     setWindowExtents (getWindowWidth(), getWindowHeight(), True);
     update();
     draw_list();
     //

    }
    else if ( drag_mode == TOP_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line
         if ( peter_paul == True )
         {
           if ( current_y > drag_origin_pixel ) //  shrink origin column, grow upper column
           {
               neighbor_size = getHeight( drag_origin_rc - 1 ) + ( current_y - drag_origin_pixel );
               setHeight ( drag_origin_rc-1, neighbor_size );  // change size
               target_size = getHeight( drag_origin_rc ) - ( current_y - drag_origin_pixel );  // get current col size
               if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
               setHeight ( drag_origin_rc, target_size );  // change size
           }
           else  //  shrink upper column, grow origin column
           {
                neighbor_size = getHeight( drag_origin_rc - 1 ) - (drag_origin_pixel - current_y );
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setHeight ( drag_origin_rc - 1, neighbor_size );  // change size
                target_size = getHeight( drag_origin_rc ) + (drag_origin_pixel - current_y );
                if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
                setHeight ( drag_origin_rc, target_size );  // change size
            }
            update();
            draw_list();   // change screen
         }
    }
    else if ( drag_mode == BOTTOM_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line

         if ( current_y > drag_origin_pixel ) //  shrink origin column, grow left column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getHeight( drag_origin_rc + 1 ) - (current_y - drag_origin_pixel);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setHeight ( drag_origin_rc+ 1, neighbor_size );  // change size
             }
             target_size = getHeight( drag_origin_rc ) + (current_y - drag_origin_pixel);  // get current col size
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setHeight ( drag_origin_rc, target_size );  // change size
         }
         else  //  shrink left column, grow origin column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getHeight( drag_origin_rc + 1 ) + (drag_origin_pixel - current_y);
                setHeight ( drag_origin_rc+1, neighbor_size );  // change size
             }
             target_size = getHeight( drag_origin_rc ) - (drag_origin_pixel - current_y);  // get current col size
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setHeight ( drag_origin_rc, target_size );  // change size
         }
         update();
         draw_list();  // change screen
    }
   drag_mode = NO_RESIZE_ZONE;
   old_drag_value = 0;
   drag_origin_pixel = 0;
   drag_origin_rc = 0;
}



void capture_frame::dlog_marker_menu ( Widget wid, XtPointer client_data, XtPointer )
{
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  capture_frame *frame = ( capture_frame*) evm_get_info_pointer ( wid );
  int row = frame->getSelectRow();  // returns select obj row
  int col = frame->getSelectCol();  // returns select obj col

  switch ( item_no )
    {
    case 0: frame->select_nearest_event (-1); break;
    case 1: frame->select_nearest_event (0); break;
    case 2: frame->select_nearest_event (1); break;
    case 3: frame->select_nearest_event (2); break;
    case 4: frame->select_nearest_event (3); break;
    case 5: frame->select_nearest_event (4); break;
    case 6: frame->select_nearest_event (5); break;
    case 7: frame->select_nearest_event (6); break;
    default:
      break;
    }
}

void capture_frame::marker_math ( int omb1, int omb2, int omb3, Widget textf )
{
  //int mka = -1, mkb = -1;

  /*if ( omb1 == 0 ) mka = -1; // select marker
  else mka = omb1 - 1; // a normal marker
  if ( omb3 == 0 ) mkb = -1; // select marker
  else mkb = omb3 - 1; // a normal marker*/

  if ( omb2 == 0 )
    {
      if (textf )
    XmTextFieldSetString (  textf, (char*)"" );
    }
  else
    {
      double ta = TR_NO_FLOAT;
      double tb = TR_NO_FLOAT;
      char answer[80];

      if ( omb1 == 0 ) ta = time_base->app_select_time();
      else ta = time_base->app_marker_time (omb1-1);
      if ( omb3 == 0 ) tb = time_base->app_select_time();
      else tb = time_base->app_marker_time (omb3-1);

      if ( ta == TR_NO_FLOAT )
    {
      if (textf )
        XmTextFieldSetString (  textf, (char*)"Marker A not set" );
      return;
    }
      if ( tb == TR_NO_FLOAT )
    {
      if (textf )
        XmTextFieldSetString (  textf, (char*)"Marker B not set" );
      return;
    }
      sprintf ( answer,"%s", "" );

      if ( omb2 == 1 ) // -
    sprintf ( answer, " %sS = %sS - %sS",
          feng (ta-tb), feng (ta), feng (tb) );
      if ( omb2 == 2 ) // +
    sprintf ( answer, " %sS = %sS + %sS",
          feng (ta+tb), feng (ta), feng (tb) );
      if ( omb2 == 3 ) // period
    sprintf ( answer, "%sS",feng (fabs (ta-tb)) );
      if ( omb2 == 4 ) // frequency
    sprintf ( answer, "%sHz",feng ( 1.0/fabs(ta-tb)) );

      if (textf )
    XmTextFieldSetString ( textf, answer );
    }
}


// Now there is a minimum row height because if the height
// gets too small, the distance between the hi/ti/low states
// becomes 0, so you cant see transitions, and then the
// waveform is useless. LTXun25493  9-4-03 VG
void capture_frame::setHeight( int row, int height )  // set user defined height of row
{
  int real_height = height;
  if ( row > -1 && height < MINIMUM_ROW_HEIGHT )
    real_height = MINIMUM_ROW_HEIGHT;
  matrix_frame::setHeight ( row, real_height); // call base class
}


void capture_frame::ChangeHeader() //AA.
{
  TR_DEBUG2 ( LWF_TOOL, BIT_23, 0,"ENTER capture_frame::simpleConnect()  matrix is %d x %d",
              local_rows, local_cols );
  int arow = -1 , acol = -1, count = 0;

  for ( count=0; count<cache_length; count++ )
  {
    if ( bgo_cache[count] != NULL )
      if ( bgo_cache[count]->getSafe() == True )
      {
        arow = bgo_cache[count]->getAppRow();
        acol = bgo_cache[count]->getAppCol();
        if ( arow == -1 && acol == 0 ) // make header info area
        {
          if ( get_locked_header() > -1 )
          {
            capture_bgo *cb = (capture_bgo*)bgo_cache[count];

            if ( bgo_cache[count]->getIdentity (BGO_TYPE) == BGO_FRAME_TYPE + 237 )
            {
              cb->resetLight();//AA.
              unpack_streams_4 ( arow, cb );
              cb->show();
            }
          }
          else
            bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
        }
      }
  }
}

void capture_frame::SetLastRow( int rownum ) // 147730 set last accessed row that is not -1
{
  if ( rownum > -1 )
    m_last_row = rownum;  //  to select pins in waveformtable
}

int capture_frame::GetLastRow () const // 147730 get last accessed row as fliter for waveformtable display
{
  return m_last_row;
}

// hnalband: SPR153682 - determing visible rows rnage.
void capture_frame::GetRowsRange(int& rangeStart, int& rangeEnd)
{
    rangeStart = - 1;
    rangeEnd = -1;

    for (int count = 0; count < cache_length; ++count)
    {
        if (bgo_cache[count] != NULL && bgo_cache[count]->getSafe() == True)
        {
            int arow = bgo_cache[count]->getAppRow();
            if (arow > 0)
            {
                if (rangeStart < 0 || (rangeStart > 0 && arow < rangeStart))
                    rangeStart = arow;
            }

            if (arow > rangeEnd)
                rangeEnd = arow;
        }
    }
}


//   #####     #    #    #  ######           ####   #    #    ##    #####   ######
//     #       #    ##  ##  #               #       #    #   #  #   #    #  #
//     #       #    # ## #  #####            ####   ######  #    #  #    #  #####
//     #       #    #    #  #                    #  #    #  ######  #####   #
//     #       #    #    #  #               #    #  #    #  #    #  #   #   #
//     #       #    #    #  ###### #######   ####   #    #  #    #  #    #  ######
// enable split screen 10-21-02 VG

time_share_base::time_share_base () :
  data_source(NULL),
  ParentPane(NULL),
  hScroll(NULL),
  start_time(0.0),
  stop_time(1.0),
  itime_per_pixel(0.01),
  imax_time (1.1),
  select_marker(TR_NO_FLOAT),
  select_seg (-1),
  f_pin(0), // hnalband: SPR153682 - changed from nf_pin to f_pin.
  f_cycle(-1), //hnalband: SPR153008 - changed initial value from 0 to -1. // hnalband: SPR153682 - changed from nf_cycle to f_cycle.
  row_display(0),
  header_bits(0),
  et_marks(),
  frame_times(),
  fail_cycles(),
  iseg_periods(),
  selected_sheet(-1),
  col0_width ( 200 ) //hnalband: SPR152049 - changed width from 200 to 260 to avoid overwriting.
                     //hnalband: SPR152601 - changed back to 200 as tree columns are removed.
{
  int nn = 0;
  for (nn=0; nn< NUM_SPLITS; nn++)
    split_frames[nn] = NULL;

  //set_header_flag ( HDR_BIT_NAME );//AA. SPR148536
  set_header_flag ( HDR_BIT_CTIME );
  set_header_flag ( HDR_BIT_CYCLE );
  // GEO
  //set_header_flag ( HDR_BIT_CPM );
  //set_header_flag ( HDR_BIT_DPM );

  set_header_flag ( HDR_BIT_PERIOD );
  set_header_flag ( HDR_BIT_PAT );  // 115542 01-25-2008 AE
  // GEO
  //set_header_flag ( HDR_BIT_TIMSET ); // 115542 04-15-2008 AE, 115542 03-26-2008 AE

  unset_header_flag ( HDR_BIT_RESULT );
  unset_header_flag ( HDR_BIT_WFTREF );  // 4-18-94 VG
  unset_header_flag ( HDR_BIT_SCAN );
  // GEO
  //unset_header_flag ( HDR_BIT_CPMO );
  //unset_header_flag ( HDR_BIT_DPMO );

  //unset_header_flag ( HDR_BIT_ACTIONENA );  // LTXun18410 //AA. SPR148536
  //unset_header_flag ( HDR_BIT_ACTIONBUS );  // LTXun18410 //AA. SPR148536
  unset_header_flag ( HDR_BIT_PATO ); // 115542 01-25-2008 AE
  app_row_info ( ROW_TEXT_NAME );    // what strings to display 3-22-94 VG
}

time_share_base::~time_share_base ()
{
  et_marks.remove_all_pointers();
  frame_times.remove_all_pointers();
  fail_cycles.remove_all_pointers();
  iseg_periods.remove_all_pointers();
  int nn = 0;
  for (nn=0; nn< NUM_SPLITS; nn++)
    if ( split_frames[nn] )
      {
    delete  split_frames[nn];
    split_frames[nn] = NULL;
      }
}

void time_share_base::set_widgets ( Widget pain, Widget hsb )
{
  ParentPane = pain;
  hScroll = hsb;
  if (ParentPane ) // resize, thumb adj handler
    XtAddEventHandler ( ParentPane, StructureNotifyMask, False,
               (XtEventHandler)pain_handler, (XtPointer)this );
  if (hScroll)
    {
      XtAddCallback ( hScroll, XmNvalueChangedCallback,
              (XtCallbackProc)scroll_horiz, (XtPointer)this );
      XtAddCallback ( hScroll, XmNdragCallback,
              (XtCallbackProc)scroll_horiz, (XtPointer)this );
    }
}

void time_share_base::pain_handler ( Widget widget, XtPointer objptr, XEvent *event)
{
  switch( event->type )
    {
    case ConfigureNotify :
      {
    XtVaSetValues( widget, XmNsashWidth, event->xconfigure.width, NULL );
    time_share_base *timeb = (time_share_base *)objptr;
    if (timeb)
      timeb->app_fix_sheets();
      }
    break;
    default:
      break;
    }
}

void time_share_base::app_fix_sheets() // in response to a pained window size change
{
  int nn = 0;
  Widget dax = NULL;
  Dimension width = 0, height = 0;

  // recalc stop & tpp, genius

  for (nn=0; nn< NUM_SPLITS; nn++)
    {
      if ( split_frames[nn] )
    {
      dax = split_frames[nn]->getDa();
      XtVaGetValues ( dax, XmNheight, &height, XmNwidth, &width, NULL );
      split_frames[nn]->setWindowExtents ( width, height, True );
      split_frames[nn]->setWidth ( 0, width-col0_width ); // fix col widths
//    split_frames[nn]->update();
//    split_frames[nn]->draw_list();
    }
    }
  double tpp = app_tpp();
  app_change_tpp (tpp );
  horz_scrollbar_to_current_stats();
}

int time_share_base::app_add_sheet()
{
  //find an empty slot to create the split in...
  int nn = 0;
  short curHeight = 0;
  Widget widx = NULL, lastPane = NULL;
  for (nn=0; nn<NUM_SPLITS; nn++)
    {
      if ( split_frames[nn] == NULL ) // create
    {
      split_frames[nn] = new capture_frame ( gcm, ParentPane, this );
      if (split_frames[nn])
        {
          split_frames[nn]->setWidth ( -1, app_get_col0() );
          split_frames[nn]->load_data_source(data_source);
        }
      Widget *children = NULL;  // this section of code changes CREATED sash cursors. It will not
      int ww = 0, num_children; // get the uncreated ones... maybe have to do something on child manages.
      XtVaGetValues ( ParentPane, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
      for( ww=0; ww<num_children; ww++)
        {
          if ( children[ww] )
        {
        if ( XmIsSash ( children[ww] ) )
          {
          if ( XtWindow (children[ww]) )
            XDefineCursor ( XtDisplay(ParentPane), XtWindow (children[ww]), paneHc );
          }
        if ( XmIsScrolledWindow(children[ww]) )
          {
            XtVaGetValues( children[ww], XmNheight, &curHeight, NULL);
            if ( curHeight == 1 && lastPane ) // resize lastpane AND this pain
              {
            XtVaGetValues( lastPane, XmNheight, &curHeight, NULL);
            curHeight /= 2;
            XtVaSetValues( lastPane, XmNheight, curHeight, NULL);
            ((XmPanedWindowConstraintPtr)lastPane->core.constraints)->panedw.dheight = curHeight;
            XtVaSetValues( children[ww], XmNheight, curHeight, NULL);
            ((XmPanedWindowConstraintPtr)children[ww]->core.constraints)->panedw.dheight = curHeight;
              }
            lastPane = children[ww];
          }
        }
        }

      XtVaGetValues( ParentPane, XmNwidth, &curHeight, NULL);   // make the f-ing paned window
      XtUnmanageChild (ParentPane);                             // redo its geometry calcs!
      XtVaSetValues( ParentPane, XmNwidth, curHeight-1, NULL);  // F!
      XtManageChild (ParentPane);
      return nn;
    }
      app_update_draw_list (DRAW_ONLY);
    }

  XBell(XtDisplay(ParentPane), 0); // tell the world
  return -1; // were out of splits
}

void time_share_base::app_remove_sheet ( capture_frame *remove_me )
{
  int nn = 0;
  bool is_deleted = false;
  for (nn=0; nn<NUM_SPLITS; nn++)
    {
      if ( split_frames[nn] == remove_me  ) // dumpcity
    {
		if ( is_deleted == false )
		{
			delete remove_me;
			is_deleted = true;
		}
      split_frames[nn] = NULL;
      // do we need to tell the paned window??? YES
    }
    }
  app_update_draw_list (DRAW_ONLY);
}

capture_frame *time_share_base::app_selected_sheet ()
{
  if ( selected_sheet >= 0 && selected_sheet<NUM_SPLITS )
    return ( split_frames[selected_sheet] );
  else return NULL;
}

int time_share_base::app_selected_sheet_num ()
{
  return selected_sheet;
}


void time_share_base::app_select_sheet ( capture_frame *frame )
{
  if ( frame == NULL )
    {
      selected_sheet = -1;
      return;
    }
  int nn=0;
  for (nn=0; nn<NUM_SPLITS; nn++)
    {
      if ( split_frames[nn] == frame )
    {
      selected_sheet = nn;
      return;
    }
    }
}

void time_share_base::Zap() // wipe all data containers.
{
  et_marks.remove_all_pointers();
  frame_times.remove_all_pointers();
  fail_cycles.remove_all_pointers();
  iseg_periods.remove_all_pointers();
}

void time_share_base::set_start_time ( float value) { start_time=value; }
void time_share_base::set_stop_time ( float value )
{
  stop_time = value;
  double width0 = (double)split_frames[0]->getWidth(0); // split 0 should ALWAYS be valid... nice assumption
  set_tpp( (stop_time - start_time) / width0 );
}

void time_share_base::app_set_max_time( float value ) { imax_time = value; }
void time_share_base::set_tpp( double value ) { itime_per_pixel = value; }
void time_share_base::app_set_select_time ( float value, int seg )
{
  select_marker = value;
  select_seg = seg;
}

void time_share_base::app_row_info ( char value ) { row_display = value; }

void time_share_base::app_load_object ( EVW_WFDataLog *value )
{
  Zap();
  int nn = 0;

  for (nn=0; nn<NUM_MARKERS; nn++) // make new marker array
    et_marks.add_pointer_address ( new time_event_marker );

  data_source = value;
  collect_headers();
  collect_frames();
  for (nn=0; nn<NUM_SPLITS; nn++) // pass it on.
    {
      if ( split_frames[nn] )
    split_frames[nn]->load_data_source(data_source);
    }
  horz_scrollbar_to_current_stats();
}

void time_share_base::collect_headers()
{
  if ( data_source )
    {
      int cycles = 0,row = 0, rows = 0, strm =0, max_strm = 0, numev = 0, evn = 0;
      int hti = 0, ht = 0, vsid = 0;

      /// WARNING- PEEK ALL ROWS FOR HEADERS in case the user has done something ... stupid.
      /// WARNING- PEEK ALL ROWS FOR HEADERS in case the engineer has done something ... stupid.
      /// WARNING- PEEK ALL ROWS FOR HEADERS in case the programmer has done something ... stupid.
      EVW_WFCEventData event_cell;
      rows = data_source->NumRows();  // hnalband: SPR156431 - changed from NumStreams() to NumRows()
      int old_header_stream = -1;
      for ( row = 0; row < rows; row++ )  // peeking ALL handles for headers
      {
          // hnalband: SPR156431 - got streams for row
          IntArray row_streams(BASE_SHMINFO);
          max_strm = data_source->GetStreams(row, row_streams);

          // hnalband: SPR156431 - added loop for streams
          for (strm = 0; strm < max_strm; strm++)
          {
              if ( data_source->StreamExists(row_streams[strm]) ) // is there a reason it wouldn't??? for here, yes
              {
                  // hnalband: SPR156431 - added GetHeaderHandle call for stream.
                  EVW_WFStreamHdl header_stream = data_source->GetHeaderHandle(row_streams[strm]);

                  if (data_source->GetStreamType(header_stream) == EVW_WFCHeader)
                  {
                      data_source->ProcessStream (header_stream); // do a header stream
                      numev = data_source->NumCycles();   // walk down it, calc max time
                      vsid = data_source->GetVSegID();   // get the virtual segment
                      app_prep_cumm_time ( vsid, header_stream, numev ); // prealloc data

                      for ( evn=0; evn < numev; evn++)
                      {
                          event_cell = data_source->GetEvent(evn);
                          app_combo_time ( vsid, evn, event_cell.GetPeriod(), event_cell.GetTime() );
                      }
                  }

                  if ( data_source->GetStreamType(row_streams[strm]) == EVW_WFCProfiler ) // if its a profiler
                  {   // do something unique, make header cache 0, and collect the largest times
                      if ( app_cumm_cycles (0) == 0 ) // creat the first time
                          app_prep_cumm_time ( 0, 1, 1 );  // prealloc data

                      data_source->ProcessStream (row_streams[strm]);   // do a header stream
                      numev = data_source->NumEvents();   //get the # of events
                      event_cell = data_source->GetEvent(numev-1); // get the last event
                      // fprintf ( stderr, "collect_headers EVW_WFCProfiler stream %d ev %d max %sS, kmax= %sS, kper = %sS\n",
                      //   row, numev, feng(event_cell.GetTime()), feng(app_cumm_time(0,0)), feng(app_per_time(0,0)) );
                      if ( event_cell.GetTime() > app_max_time (0) ) // time for a change
                      {
                          app_cumm_time ( 0, 0, event_cell.GetTime() ); // synthesize a cure for the no cycle phenomon
                      }
                  }
              }
          }
      }
      //determine abs max time
      int numseg=0, nseg=0;
      double largest = TR_NO_FLOAT, width0 = 0.0;
      capture_frame *sh0 = app_get_sheet (0);
      if (sh0)
    width0 = (double)sh0->getWidth(0);
      numseg=app_num_headers();
      for ( nseg=0; nseg<numseg; nseg++ ) // find a big time
    {
      if ( app_is_cumm_valid(nseg) )
        {
          if ( largest == TR_NO_FLOAT ) largest = app_max_time (nseg );
          if ( largest < app_max_time (nseg ) )
        largest = app_max_time (nseg );
        }
    }
      app_set_max_time (largest);

      if ( app_num_headers() == 1 ) // single segment program! they want the behavior
      { // to be have the only header a sticky header instead of a row. 2-6-03 VG
      // if the header is in row 0, cut it out. otherwise leave it alone.
      // this MAY be confusing if the user tries to merge a header into
      // row 0... Down on the frame loader, will find the header stream and sticky it.
          IntArray row_streams(BASE_SHMINFO); // array of handles for the ui to display
          max_strm = data_source->GetStreams( 0, row_streams ); // get array of streams ...

          for ( strm = 0; strm < max_strm; strm++) // look at the indv streams.
          {
              if ( data_source->StreamExists( row_streams[strm] ) ) // is there a reason it wouldn't???
              {
                  // hnalband: SPR156431 - call GetHeaderHandle for stream to get header handle
                  EVW_WFStreamHdl header_stream = data_source->GetHeaderHandle(row_streams[strm]);
                  if (data_source->GetStreamType(header_stream) == EVW_WFCHeader)
                  {
                      data_source->CutStream( 0, header_stream );
                  }
              }
          }
      }

      if ( data_source->GetDisplayRes() == TR_NO_FLOAT )  // last cache 6-28-94 VG
    {
      // calc a scale factor that will show all cycles
      if ( largest != TR_NO_FLOAT && width0 != 0.0 ) // you can do it.
        {
          set_tpp ( largest/width0 ); // LTXun24626
        }
    }
      else
    {
      set_tpp( data_source->GetDisplayRes() );
    }

      if ( data_source->GetDisplayPos() == TR_NO_FLOAT )  // last cache 6-28-94 VG
    //  set_start_time ( 0.0 );
    app_change_start ( 0.0 );
      else
    //  set_start_time ( data_source->GetDisplayPos() );
    app_change_start ( data_source->GetDisplayPos() );
    }
}


void time_share_base::collect_frames()
{
  int target_seg = -1;
  int seg = 0, cycles = 0, ncyc = 0;
  double target_time = 0.0, this_time = 0.0;
  // int matched = 0;
  int allmatch = False;
  int neq = 0, cc = 0, cwalk = 0;
  //  int *match_locations = NULL;
  int nseg = app_num_headers();

  if ( nseg == 1 ) return; // no framing in 1 segment captures, genius.

  for ( seg = 0; seg <nseg; seg++)
    {
      if ( app_is_cumm_valid(seg) )
    {
      if ( app_cumm_cycles(seg) > cycles )
        {
          cycles = app_cumm_cycles(seg);
          target_seg = seg; // the seg with the most cycles
        }
      cwalk++; // count num segs...
    }
    }

  if ( cwalk == 1 ) return; // no framing in 1 segment captures, genius.

  // now, walk down stream cycles looking for a time match on the target seg/cycle
  for ( ncyc=0; ncyc<cycles; ncyc++ )
    {
      target_time = app_cumm_time ( target_seg, ncyc ); // this is seed frame time
      allmatch = True;
      for ( seg = 0; (seg <nseg) && (allmatch == True); seg++)  // see if we can find a match in all segs
    {
      if ( app_is_cumm_valid(seg) && seg != target_seg ) // just the active ones
        {                                                // prove they all have a common time...
          cc = 0;
          cwalk = app_cumm_cycles(seg);  // walk all until you find a match or run out.
          while ( cc < cwalk && ( allmatch == True ) )
        {
          this_time = app_cumm_time(seg,cc);
          neq = ( tr_round(this_time, 1e-10) == tr_round(target_time, 1e-10) );
          if ( neq ) break; // were matching, keep on checkin!
          if ( this_time > target_time ) allmatch = False; // we blew it, go to the next seg/cycle
          cc++;
          if ( cc == cwalk ) allmatch = False; // fail because were out of cycles to check (DUH)
        }
        }
    }
      if ( allmatch ) // we found a frame, decant it.
    {
      //match_locations[matched] = ncyc;
      //matched++;
      app_add_frame_time (target_time);
    }
    }
}

char time_share_base::app_row_info()
{
  return row_display;
}
int time_share_base::app_header_info()
{
  return header_bits;
}
float time_share_base::app_select_time()
{
  return select_marker;
}
int time_share_base::app_select_seg()
{
  return select_seg;
}
double time_share_base::app_marker_time ( int which )
{
  if ( which >= 0 )
    {
      time_event_marker *tem = et_marks[which];
      if (tem)
    return tem->get_marker_time();
      else return TR_NO_FLOAT;
    }
  else return TR_NO_FLOAT;
}

float time_share_base::app_max_time()
{
  return imax_time;
}


EVW_WFDataLog *time_share_base::get_object()
{
  return data_source;
}

int time_share_base::app_num_frames()
{
  return frame_times.get_last()+1;
}

int time_share_base::app_num_markers()
{
  return et_marks.get_last()+1;
}

int time_share_base::app_num_fails()
{
  return fail_cycles.get_last()+1;
}

int time_share_base::app_num_headers()
{
  return iseg_periods.get_last()+1;
}

capture_frame *time_share_base::app_get_sheet (int sheet)
{
  if ( sheet >= 0 && sheet < NUM_SPLITS )
    return split_frames[sheet];
  else return NULL;
}

void time_share_base::app_reset_user_markers( int num )
{
  if ( num == -1 ) // only do select marker
    app_set_select_time ( TR_NO_FLOAT, -1 );
  else // do all
    {
      app_set_select_time ( TR_NO_FLOAT, -1 );
      int nn = 0, nms = app_num_markers();
      for ( nn=0; nn<nms; nn++)
    et_marks[nn]->set_marker(TR_NO_FLOAT, True );
    }
}

void time_share_base::app_change_tpp ( double value )  // 3-7-94 VG
{
   double duration = 0.0;
   LastScaleGlobal = app_tpp(); // capture current scale, for a 1 level backtrack, 4-1-97 VG
   set_tpp(value);
   if ( data_source )  // update object 6-28-94 VG
   {
      SharedMemory::lock shmLock;
      if (value > 0 && data_source->GetDisplayRes() != value )
        data_source->SetDisplayRes(value);
   }

   double width0 = (double)split_frames[0]->getWidth(0); // split 0 should ALWAYS be valid... nice assumption
   duration = app_tpp() * width0;
   set_stop_time ( app_start_time() + duration ); // autocalc stop time
   int position = int ( app_start_time() / app_tpp() );
   EVM_position_scrollbar (hScroll, position, False ); // resync sb slider 4-11-94 VG
}

void time_share_base::app_change_start ( double value ) // 3-7-94 VG
{
   set_start_time ( value * app_tpp());
   double width0 = (double)split_frames[0]->getWidth(0); // split 0 should ALWAYS be valid... nice assumption
   set_stop_time ( app_start_time() + ( app_tpp() * width0 ));  // autocalc stop time
   if ( data_source )  // update object 6-28-94 VG
   {
      SharedMemory::lock shmLock;
      if ( data_source->GetDisplayPos() != value )
        data_source->SetDisplayPos(value);
   }
}

void time_share_base::zoom_range ( double srt, double stp ) // 10-30-02 VG
{
  if ( srt == stp ) return;
  if ( srt == TR_NO_FLOAT ) return;
  if ( stp == TR_NO_FLOAT ) return;  // early exits

  // swap times if stp < srt
  double range = TR_NO_FLOAT, tpp = TR_NO_FLOAT, least = TR_NO_FLOAT;

  if ( srt < stp )
    {
      range = stp-srt;
      least = srt;
    }
  else
    {
      range = srt-stp;
      least = stp;
    }
  //calc tpp for range
  tpp = range / (double)split_frames[0]->getWidth(0);
  app_change_tpp ( tpp );
  horz_scrollbar_to_current_stats();

  // fix hsb
  int cycles = int ( least / app_tpp() );
  EVM_position_scrollbar ( getHsb(), cycles, False ); // 4-14-94 VG

  // set start time.
  app_change_start( cycles );
  app_update_draw_list();
}

void time_share_base::horz_scrollbar_to_current_stats()
{
  double sb_dmax = app_max_time(); // all time
  double sb_dthm = app_stop_time()-app_start_time();  // the visible time

  // once we overflow int max, interesting things will happen. - you may quote me.
  //2-10-03 VG  int imax = (int) ( (sb_dmax+sb_dthm )/ app_tpp() );
  int imax = (int) ( sb_dmax / app_tpp() );
  int ithmb = (int) ( sb_dthm/app_tpp() );
  int istp = (int) ( (sb_dthm *.9)/app_tpp() );
  int idoink = (int) ( (sb_dthm *.05)/app_tpp() );

// fprintf ( stderr, "HS2CS max=%sS, %sS to %sS tpp %sS\n",
//   feng (sb_dmax ), feng (app_start_time()), feng ( app_stop_time()), feng (app_tpp()) );


  EVM_configure_scrollbar ( hScroll, imax,
                ( ithmb < 1 ) ? 1 : ithmb ,     // slider size of the scrollbar
                ( idoink  < 1 ) ? 1 : idoink,  // step size ( arrow clicked size )
                ( istp < 1 ) ? 1 : istp  );     // page increment size of scrollbar

  gen_time_per_screen( app_stop_time()-app_start_time() ); // toolbar display  5-27-94 VG
}

void time_share_base::set_header_flag ( int flag_mask )  // 4-18-94, 9-17-02 VG
{
  int bits = mask_out_disabled_header_bits(flag_mask, get_digital_control()); // 115542 03-25-2008 AE
  header_bits |= bits;
}

void time_share_base::unset_header_flag ( int flag_mask )  // 4-18-94 VG
{
  header_bits &= ~flag_mask;
}

void time_share_base::clear_header_flag ( ) // 115542 01-29-2008 AE
{
  header_bits = 0;
}

// 115542 03-04-2008 AE -- simplified and generalized
int time_share_base::get_header_flag ( int flag_mask, int digital_control )
{
   int bits = mask_out_disabled_header_bits(header_bits, digital_control);
   return flag_mask ? (flag_mask & bits) : bits;
}

//      int f_pin, f_cycle, n_fails;       // next fail counters; // hnalband: SPR153682 - changed from nf_cycle, nf_pin to f_cycle, f_pin.
//      cycle_builder *fail_cycles;  // list of failing seg:cycles
// hnalband: SPR153008 - removed call of app_reset_fails() function.
void time_share_base::collect_fails()
{
  cycle_builder *afail = NULL;
  fail_cycles.remove_all_pointers(); // clear out
  int n_fails = 0;

  if ( data_source )
    {
      SharedMemory::lock shmLock;
      int segx = 0, cycle=0, cmax = 0, x_fail = 0;
      int nseg = app_num_headers();
      for ( segx = 0; segx<nseg; segx++)  // count the fails in the capture.
    {
      if ( app_is_cumm_valid(segx)  ) // is it valid?
        {
          if ( data_source->StreamExists( app_handle(segx) ))
        {
          cmax = app_cumm_cycles (segx); // get all
          data_source->ProcessStream ( app_handle(segx) ); // "do" a stream
          for ( cycle=0;cycle<cmax; cycle++ ) // walk it
            {
              if ( data_source->IsHeaderCycleFail(cycle) ) n_fails++;
            }
        }
        }
    }

      x_fail = 0;
      for ( segx = 0; segx<nseg; segx++) // fill up the array
    {
      if ( app_is_cumm_valid(segx)  ) // is it valid?
        {
          if ( data_source->StreamExists(  app_handle(segx) ))
        {
          cmax = app_cumm_cycles(segx); // get all
          data_source->ProcessStream ( app_handle(segx) ); // "do" a stream
          for ( cycle=0;cycle<cmax; cycle++ ) // walk it
            {
              if ( data_source->IsHeaderCycleFail(cycle) )
            {
              if (x_fail < n_fails )
                {
                  afail = new cycle_builder;
                  afail->set_time( app_cumm_time(segx,cycle));
                  afail->set_vsid( app_vsid (segx) );
                  afail->set_cycle(cycle + 1);  // hnalband: SPR153008 - added "+1"
                  afail->set_pf(True);
                  fail_cycles.add_pointer_address ( afail );
                  x_fail++;
                }
            }
            }
        }
        }
    }
    }
}


// hnalband: SPR153682
// New next/previous algorithm.
int time_share_base::app_next_fail_pin( int direction )
{
    if ( data_source )
    {
        capture_frame *frame0 = split_frames[0];
        int num = data_source->NumRows(), row = 0, pf = 0, rangeStart = - 1, rangeEnd = -1;

        if ( num > 0 )
        {
            frame0->GetRowsRange(rangeStart, rangeEnd);
            bool isInRange = (f_pin >= rangeStart && f_pin <= rangeEnd);
            if ( direction == 0 ) // search up
            {
                if (f_pin != -1)
                {
                    if(isInRange)
                    {
                        if (f_pin != num - 1)
                        {
                            row = f_pin + 1;
                        }
                        else
                            row = f_pin;
                    }
                    else
                        row = rangeStart;
                }

                for(; row < num; ++row)
                {
                    if ( data_source->IsRowFail(row) )
                    {
                        frame0->setScrollRow( row );
                        f_pin = row;
                        frame0->update();
                        EVM_position_scrollbar ( frame0->getVsb(), f_pin, False  );
                        frame0->draw_list();

                        return (0);
                    }
                }
            }
            else // search down
            {
                if (f_pin != -1)
                {
                    if(isInRange)
                    {
                        if (f_pin != 0)
                        {
                            row =  f_pin -1;
                        }
                    }
                    else
                        row = rangeEnd;
                }

                for (; row > 0; --row)
                {
                    if ( data_source->IsRowFail(row) )
                    {
                        frame0->setScrollRow( row );
                        f_pin = row;
                        frame0->update();
                        EVM_position_scrollbar ( frame0->getVsb(), f_pin, False  );
                        frame0->draw_list();

                        return (0);
                    }
                }
            }
        }
    }

    return 1;
}

// hnalband: SPR153682
// Looks for first visible fail cycle. direction = 0 - start search from left, direction = 1 - start search from right side of view.
int time_share_base::app_nearest_fail_cycle(int direction)
{
    int n_fails = app_num_fails();
    if (direction == 0) // search up
    {
        for (int i = 0; i < n_fails; ++i)
        {
            if (start_time < fail_cycles[i]->get_time())
                return i;
        }
    }
    else  // search down
    {
        for (int i = n_fails - 1; i >=0 ; --i)
        {
            if (stop_time > fail_cycles[i]->get_time())
                return i;
        }
    }

    return -1;
}

// hnalband: SPR153008
// Added app_update_draw_list() functions.
// hnalband: SPR153682
// New next/previous algorithm.
int time_share_base::app_next_fail_cycle( int direction )
{
    if (data_source)
    {
        int vsid = data_source->GetVSegID();
        collect_fails();

        char junk[132];
        int cycles = 0;
        capture_frame *frame0 = split_frames[0];
        int n_fails = app_num_fails();
        if ( n_fails == 0 )
        {
            UpdateStatus ( "No Failed Cycles" );
            return 1;
        }

        if (direction == 0) // search up
        {
            if (f_cycle != -1 && app_is_cycle_visible(vsid, fail_cycles[f_cycle]->get_cycle(), start_time, stop_time))
            {
                if(f_cycle != n_fails -1)
                    ++f_cycle;
            }
            else
            {
                f_cycle = app_nearest_fail_cycle(direction);
                if (f_cycle == -1)
                    return 1;
            }
        }
        else // search down
        {
            if (f_cycle != -1 && app_is_cycle_visible(vsid, fail_cycles[f_cycle]->get_cycle(), start_time, stop_time))
            {
                if(f_cycle != 0)
                    --f_cycle;
            }
            else
            {
                f_cycle = app_nearest_fail_cycle(direction);
                if (f_cycle == -1)
                    return 1;
            }
        }

        cycles = int(fail_cycles[f_cycle]->get_time() / app_tpp());
        EVM_position_scrollbar(hScroll, cycles, False); // 4-14-94 VG
        app_change_start(cycles);
        app_update_draw_list();
        EVP_DomainId domainId(fail_cycles[f_cycle]->get_vsid());

        sprintf(junk, "Scrolled to Fail at %s cycle %d (%d of %d)",
                domainId.GetDomainName(),
                fail_cycles[f_cycle]->get_cycle(), f_cycle + 1, n_fails);
        UpdateStatus(junk);
        return 0;
    }

    return 1;
}

void time_share_base::scroll_horiz(Widget, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
  time_share_base *tsb = (time_share_base*)lframe;
  switch ( acs->reason )
    {
    case XmCR_VALUE_CHANGED: case XmCR_DRAG:
      //      tsb->app_change_start( (double)(acs->value) * tsb->app_tpp() ); // frame->setScrollCol( acs->value );
      tsb->app_change_start( acs->value  ); // frame->setScrollCol( acs->value );
      break;
    default : break;
    }
  tsb->app_update_draw_list();
}


void time_share_base::app_prep_cumm_time( int segment, int handle, int num_cycles )
{
  header_icache *pc = iseg_periods[segment];
  if ( pc )
    {
      pc->Zap(); // recondition
    }
  else
    {
      pc = new header_icache;
      iseg_periods.insert_pointer_address ( segment, pc );
    }
  pc->set_vsid ( segment );
  pc->prep_cycles( num_cycles );
  pc->set_handle ( handle );
}

double time_share_base::app_cumm_time ( int segment, int relative_cycle_number )
{
  header_icache *pc = iseg_periods[segment];
   if ( pc )
     return ( pc->get_cumm_time(relative_cycle_number));
   return TR_NO_FLOAT;
}

double time_share_base::app_per_time ( int segment, int relative_cycle_number )
{
  header_icache *pc = iseg_periods[segment];
   if ( pc )
     return ( pc->get_per_time(relative_cycle_number));
   return TR_NO_FLOAT;
}

void time_share_base::app_cumm_time( int segment, int relative_cycle_number, float cytime )
{
  header_icache *pc = iseg_periods[segment];
  if ( pc )
    pc->set_cumm_time ( relative_cycle_number, cytime );
}

void time_share_base::app_combo_time( int segment, int relative_cycle_number, float per, double cumm )
{
  header_icache *pc = iseg_periods[segment];
  if ( pc )
    pc->set_combo_time (relative_cycle_number, per, cumm );
}

int time_share_base::app_is_cumm_valid (int segment)  // is the segment's time values populated?
{
  header_icache *pc = iseg_periods[segment];
  if ( pc ) return True;
  else return False;
}

int time_share_base::app_cumm_cycles (int segment)  // is the segment's time values populated?
{
  header_icache *pc = iseg_periods[segment];
  if ( pc ) return pc->num_cycles();
  else return 0;
}

int time_share_base::app_time_in_cycle (int segment, float timex )  // time to cycle conversion
{
  header_icache *pc = iseg_periods[segment];
  if ( pc ) return pc->in_cycle (timex);
  else return -1;
}

int time_share_base::app_time_in_cycle_ (int segment, double timex )  //AA.
{
  header_icache *pc = iseg_periods[segment];
  if ( pc ) return pc->in_cycle_ (timex);
  else return -1;
}

double time_share_base::app_max_time ( int segment ) // report largest time in stream
{
  header_icache *pc = iseg_periods[segment];
  if ( pc ) return pc-> get_max_time();
  else return TR_NO_FLOAT;
}

int time_share_base::app_is_cycle_visible ( int segment, int v1, double tx1, double tx2 ) // is cycle in time range?
{
  header_icache *pc = iseg_periods[segment];
  if ( pc ) return pc->is_cycle_visible ( v1, tx1, tx2 );
  else return False;
}


int time_share_base::app_handle ( int segment )
{
  header_icache *pc = iseg_periods[segment];
  if ( pc ) return pc->get_handle();
  else return -1;
}

int time_share_base::app_vsid ( int segment )
{
  header_icache *pc = iseg_periods[segment];
  if ( pc ) return pc->get_vsid();
  else return -1;
}

void time_share_base::app_update_draw_list( int dowhat )
{
  int nn = 0;
  for (nn=0; nn< NUM_SPLITS; nn++)
    {
      if ( split_frames[nn] )
    {
      if ( dowhat & RELOAD_OBJ ) split_frames[nn]->reload_data_source ();
      if ( dowhat & UPDATE_ONLY ) split_frames[nn]->update();
      if ( dowhat & DRAW_ONLY ) split_frames[nn]->draw_list();
    }
    }
}

void time_share_base::app_col_resize( int value ) // internal size change, tell indiv frames to sync up.
{
  int nn = 0;
  int colWidth = value < HEADER_COL_MINIMUM_WIDTH ? HEADER_COL_MINIMUM_WIDTH : value; // hnalband: SPR155205 - Set minimum width if necessary;
  col0_width = colWidth; // hnalband: SPR155205 - Changed "value" with "colWidth".

  for (nn=0; nn< NUM_SPLITS; nn++)
    {
      if ( split_frames[nn] )
    {
      split_frames[nn]->setWidth(-1, colWidth); // hnalband: SPR155205 - Changed "value" argument with "colWidth" to avoid not visible header column problem.
      // need to set col 0 width also, so the graphics will work right.
      split_frames[nn]->update();
      split_frames[nn]->draw_list();
    }
    }
}

double time_share_base::app_frame_time(int frx )
{
  time_event_marker *tem = frame_times[frx];
  if (tem)
    return tem->get_marker_time();
  else return TR_NO_FLOAT;
}

void time_share_base::app_add_frame_time(double xtime )
{
  time_event_marker *tem = new time_event_marker;
  if ( tem )
    tem->set_marker ( xtime, True );
  frame_times.add_pointer_address(tem);
}

void time_share_base::app_user_marker_time ( int which, double value )
{
  time_event_marker *tem = et_marks[which];
  if (tem)
    tem->set_marker ( value, True );
}

time_event_marker* time_share_base::app_get_user_marker ( int which )
{
  if ( which >= 0 )
    return et_marks[which];
  else return NULL;
}

int time_share_base::app_get_col0 ()  // request the current col 0 width
{
  return ( col0_width );
}

/* ----------------------------------------------------------------------
            S I G N A L _ L U T   B E G I N S  H E R E !
   ----------------------------------------------------------------------*/
// the following code supports the exportation of the capture to a vcd file.
//  86384 05-11-2004 MEM

// vcd keywords
char date_keyword[] = "$date";
char version_keyword[] = "$version";
char tscale_keyword[] = "$timescale";
char end_keyword[] = "$end";
char scope_keyword[]= "$scope module";
char scope_end_keyword[] = "$upscope";
char end_defs_keyword[] = "$enddefinitions";
char dump_vars[] = "$dumpvars";
char var_keyword[] = "$var wire      1";

typedef int(*Compare_Pointer)(const void*, const void*, void*);

static int name_lut_sort_func ( const void *tx1, const void *tx2, void* )
{
    row_id *t1 = *(row_id **)tx1;
    row_id *t2 = *(row_id **)tx2;
    if (t1 == NULL || t1->get_vcd_id() == NULL) {
        return 1;
    }
    else if (t2 == NULL || t2->get_vcd_id() == NULL) {
        return -1;
    }
    return (strcmp(t1->get_vcd_id(), t2->get_vcd_id()));
}

static int state_lut_sort_func ( const void *tx1, const void *tx2, void* )
{
    state_change *t1 = *(state_change **)tx1;
    state_change *t2 = *(state_change **)tx2;
    if (t1 == NULL) {
        return 1;
    }
    else if (t2 == NULL) {
        return -1;
    }
    else if (t1->get_time_id()> t2->get_time_id()){
            return 1;
    }
    else if (t1->get_time_id()< t2->get_time_id()){
            return -1;
    }
    return 0;
}

row_id::row_id( const char *pin_name,  const char *vcd_signal_name, int capture_stream_id )
: name(NULL), vcd_id(NULL), stream_id(capture_stream_id)
{
  name = SHStrDup(pin_name);
  vcd_id = SHStrDup(vcd_signal_name);
}

row_id::~row_id()
{
    if (name) {
        delete [] name;
        name = NULL;
    }
    if (vcd_id) {
        delete [] vcd_id;
        vcd_id = NULL;
    }
}
void row_id::set_name ( const char *pin_name)
{
    if (name) {
        delete [] name;
        name = NULL;
    }
    name = SHStrDup(pin_name);
}
void row_id::set_vcd_id( const char *vcd_signal_name)
{
    if (vcd_id) {
        delete [] vcd_id;
        vcd_id = NULL;
    }
    vcd_id = SHStrDup(vcd_signal_name);
}

void row_id::set_stream_id ( int capture_stream_id)
{
    stream_id = capture_stream_id;
}

name_lut::name_lut(const char * mod_name)
: module_name(NULL)
{
    set_module_name(mod_name);
}
name_lut::~name_lut()
{
    if (module_name) {
        delete [] module_name;
        module_name = NULL;
    }
    int max_index = get_array_length();
    for (int ii = 0; ii < max_index; ii++) {
        dealloc_node( ii );
    }
}

void name_lut::set_module_name( const char *mod_name)
{
    if (module_name) {
        delete [] module_name;
        module_name = NULL;
    }
    module_name = SHStrDup(mod_name);
}

void name_lut::write_vcd_table(FILE*fout)
{
    if (fout) {
        do_sort((Compare_Pointer)name_lut_sort_func, NULL);
        // print the scope here
        fprintf(fout,"%s %s %s\n",scope_keyword, get_module_name(), end_keyword);

        // print the table stuff here
        int num_alias = get_last()+1;
        for (int ii = 0; ii < num_alias; ii++) {
            row_id * row = (row_id*)get_index(ii);
            if (row && row->get_vcd_id() && row->get_name()) {
                fprintf(fout, "%s %s\t%s  %s\n", var_keyword,
                        row->get_vcd_id(), row->get_name(), end_keyword);
            }
        }

        // end of your scope here
        fprintf(fout,"%s %s\n",scope_end_keyword, end_keyword);
    }
}

row_id* name_lut::alloc_node (const char *pin_name,  const char *vcd_signal_name, int capture_stream_id)
{
  row_id *temp = new row_id(pin_name, vcd_signal_name, capture_stream_id);
  return ( temp );
}

void  name_lut::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      row_id *temp = (row_id *)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

void name_lut::insert_row_id ( int position, const char *pin_name,
                               const char *vcd_signal_name,
                               int capture_stream_id ) // inserts a new rowid
{
    if (position < 0) {
        return;
    }
    row_id *inrow = (row_id *)get_index ( position );   // returns a row

    if ( inrow == NULL ) {
        inrow = alloc_node(pin_name, vcd_signal_name, capture_stream_id);
        set_index ( position, (void*)inrow );
    }
  else
    {
      inrow->set_name(pin_name);
      inrow->set_vcd_id(vcd_signal_name);
      inrow->set_stream_id(capture_stream_id);
    }
}


state_change::state_change(  char *vcd_info, double the_time )
: state_vcdalias(NULL), time_id(the_time)
{
    state_vcdalias = SHStrDup(vcd_info);
}

state_change::~state_change()
{
    if (state_vcdalias) {
        delete [] state_vcdalias;
        state_vcdalias = NULL;
    }
}
void state_change::set_state_vcd_alias( char *new_vcd_info)
{
    if (state_vcdalias) {
        delete [] state_vcdalias;
        state_vcdalias = NULL;
    }
    state_vcdalias = SHStrDup(new_vcd_info);
}

void state_change::set_time_id( double new_time)
{
    time_id = new_time;
}

state_change* state_lut::alloc_node (char *vcd_info,  double the_time)
{
  state_change *temp = new state_change(vcd_info,the_time);
  return ( temp );
}

void  state_lut::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      state_change *temp = (state_change *)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

state_lut::~state_lut()
{
    int max_index = get_array_length();
    for (int ii = 0; ii < max_index; ii++) {
        dealloc_node( ii );
    }
}


void state_lut::insert_state_change ( int position, char *vcd_info, double the_time ) // inserts a new state_change
{
    if (position < 0) {
        return;
    }
    state_change *inrow = (state_change *)get_index ( position );   // returns a state_change

    if ( inrow == NULL ) {
        inrow = alloc_node(vcd_info, the_time);
        set_index ( position, (void*)inrow );
    }
  else
    {
      inrow->set_state_vcd_alias(vcd_info);
      inrow->set_time_id(the_time);
    }
}

void state_lut::write_vcd_vars(FILE*fout)
{
    if (fout) {
        do_sort((Compare_Pointer)state_lut_sort_func, NULL);

        // print your dump_vars start
        fprintf(fout,"%s\n", dump_vars);


        // print all of the vars here
        int num_events = get_last()+1;
        double current_time = 0.0;
        for (int ii = 0; ii < num_events; ii++) {
            state_change * row = (state_change*)get_index(ii);
            if (row && row->get_state_vcd_alias()) {

                // doing it this way, we don't print the time for 0 which seems ok
                // w/ dinosaurthingy
                if (current_time != row->get_time_id()) {
                    current_time = row->get_time_id();
                    // convert it to the grid stuff
                    fprintf(fout, "#%.0lf\n", current_time/STATE_RESOLUTION);
                }
                fprintf(fout, "%s\n", row->get_state_vcd_alias());
            }
        }
        // end dump_vars
        fprintf(fout,"%s\n", end_keyword);

    }
}

signal_lut::signal_lut(char * ver, const char * ts, char *dt, const char *mod_name)
: stlut(NULL), nlut(NULL), version(NULL), date(NULL), time_scale(NULL)
{
    stlut = new state_lut();
    nlut = new name_lut(mod_name);

    set_version(ver);
    set_time_scale(ts);
    set_date(dt);
}

signal_lut::~signal_lut()
{
    if (stlut) {
        delete stlut;
        stlut = NULL;
    }
    if (nlut) {
        delete nlut;
        nlut = NULL;
    }
    if (version) {
        delete [] version;
        version = NULL;
    }
    if (date) {
        delete [] date;
        date = NULL;
    }
    if (time_scale) {
        delete [] time_scale;
        time_scale = NULL;
    }
}

void signal_lut::write_vcd_header(FILE*fout)
{
    if (fout) {
        fprintf(fout,"%s\n\t%s\n%s\n",date_keyword, get_date(), end_keyword);
        fprintf(fout,"%s\n\t%s\n%s\n",version_keyword, get_version(), end_keyword);
        fprintf(fout,"%s\n\t%s\n%s\n",tscale_keyword, get_time_scale(), end_keyword);

    }
}
void signal_lut::set_version(char*ver)
{
    if (version) {
        delete [] version;
        version = NULL;
    }
    version = SHStrDup(ver);
}
void signal_lut:: set_time_scale(const char*ts)
{
    if (time_scale) {
        delete [] time_scale;
        time_scale = NULL;
    }
    time_scale = SHStrDup(ts);
}
void signal_lut:: set_date(char*dt)
{
    if (date) {
        delete [] date;
        date = NULL;
    }
    date = SHStrDup(dt);
}


void signal_lut::write_vcd_table(FILE*fout)
{
    if (nlut) {
        nlut->write_vcd_table(fout);
    }
    // end of your definitions here
    fprintf(fout,"%s %s\n", end_defs_keyword, end_keyword);

}
void signal_lut::write_vcd_vars(FILE*fout)
{
    if (stlut) {
        stlut->write_vcd_vars(fout);
    }
}


void signal_lut::insert_row_id ( int position, const char *pin_name,
                                 char *vcd_signal_name, int capture_stream_id )
{
    if (nlut) {
        nlut->insert_row_id(position, pin_name, vcd_signal_name, capture_stream_id);
    }
}
void signal_lut::insert_state_change( int position, char *state_change, double the_time )
{
    if (stlut) {
        stlut->insert_state_change(position, state_change, the_time );
    }
}

Boolean signal_lut::save_to_file( char * filename )
{
    Boolean done = False;

    if (filename) {
        int check_access = False;
        int has_contents = False;

        FILE* fout = fopen( filename, "r" );
        if ( fout )
        {
           has_contents = True;
           fclose(fout);
        }

        if ( has_contents )
        {
           char error_buff[2048];
           sprintf ( error_buff, "file %s", EV_NS(filename ));
           if ( !tr_error_handler( ERR_YES_NO, LWF_TOOL, TR,"ERROR_2_STR",0,__FILE__,__LINE__,
              error_buff, "Exists. Do you want to overwrite it ?" ) )
           {
              UpdateStatus ( "Cancelling save of vcd file" );
              return done;
           }
        }
        fout = fopen( filename, "wb" );
        if ( fout )
        {
           check_access = True;
           fclose(fout);
        }

        if ( check_access == False )
        {
           char error_buff[2048];
           sprintf ( error_buff, "Can not create file %s", EV_NS(filename ));
           tr_error_handler(EVERROR,LWF_TOOL,TR,"ERROR_2_STR",0,__FILE__,__LINE__,
              error_buff, "Please verify write permission to this location." );
           UpdateStatus ( "Cancelling save of vcd file" );
           return done;
        }

        fout = fopen(filename, "w");
        if (fout) {
            write_vcd_header(fout);
            write_vcd_table(fout);
            write_vcd_vars(fout);
            fclose(fout);
            done = True;
        }
    }
    return done;
}



