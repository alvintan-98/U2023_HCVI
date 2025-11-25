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
// 2-28-94 VG
// 2-8-2000 EHua   Add a new class wfcap_scope_frame
// Gutted 9-12-02 VG 

#ifndef _wfcap_matrix_hxx_
#define _wfcap_matrix_hxx_

#define CT_ALL_STR "AllStreams"
#define CT_SIM_STR "Simulate"
#define CT_CAP_STR "Capture"
#define CT_SIMCAP_STR "Simulate,Capture" 
#define CT_CAPSIM_STR "Capture,Simulate"
#define CT_MERGED_STR "MergedStreams"
#define CT_CMPCAP_STR "Compare,Capture"

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef WFCAPTURE_HXX
#include  <WFCapture.hxx>     
#endif

#include <X11/cursorfont.h>
#include <ev_motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>
#include <evm_toolbar.hxx>

#ifndef PM_CACHE_HXX
#include <pm_cache.hxx>
#endif

#ifndef EV_TREE_HXX
#endif

#ifndef  Spreadsheet_H
#include <spreadsheet.hxx>
#endif

#ifndef _undo_hxx_
#endif

// were gonna hide the toolbar setup stuff here, shhhhhhhhh

static const char * back_xpm[] = {
"16 16 2 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"                ",
"                ",
"        .       ",
"       ..       ",
"      ...       ",
"     ....       ",
"    .........   ",
"   ..........   ",
"  ...........   ",
"   ..........   ",
"    .........   ",
"     ....       ",
"      ...       ",
"       ..       ",
"        .       ",
"                "};

static const char * blank_xpm[] = {
"16 16 1 1 -1 -1",
" 	s iconColor1	m black	c black",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"                "};

static const char * blankdoc_xpm[] = {
"16 16 3 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffffff",
"                ",
"  ````````      ",
"  `aaaaaa``     ",
"  `aaaaaa`a`    ",
"  `aaaaaa````   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  ```````````   ",
"                ",
"                "};

static const char* comment_xpm[] = { 
"16 16 9 1", 
"  c None", 
"! c #000000", 
"# c #333366", 
"$ c #6600CC", 
"% c #CC9933", 
"& c #CCCC33", 
"' c #5F5F5F", 
"( c #969696", 
") c #FFFFFF", 
"  ' ' ' ' '     ", 
"'''''''''''''   ", 
"')')')')')')'   ", 
"')))))))))))'   ", 
"')))))))))))'  !", 
"')((((((((()' !$", 
"')))))))))))'!$#", 
"')((((((((()!$##", 
"'))))))))))!$##!", 
"')((((((((!!!#! ", 
"'))))))))!&%!!  ", 
"')((((((!&%%!   ", 
"'))))))!!!!!!   ", 
"')((((!(((()'   ", 
"')))))))))))'   ", 
"'''''''''''''   "};
 
static const char * copy_xpm[] = {
"16 16 3 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffffff",
"                ",
"``````          ",
"`aaaa``         ",
"`a``a`a`        ",
"`aaaa```````    ",
"`a```a`aaaa``   ",
"`aaaaa`a``a`a`  ",
"`a`````aaaa```` ",
"`aaaaa`a```aaa` ",
"`a`````aaaaaaa` ",
"`aaaaa`a`````a` ",
"```````aaaaaaa` ",
"      `a`````a` ",
"      `aaaaaaa` ",
"      ````````` ",
"                "};

static const char * cut_xpm[] = {
"16 16 3 1 0 0",
" 	s None	c None",
".	c black",
"X	c red",
"                ",
"     .   .      ",
"     .   .      ",
"     .   .      ",
"     .. ..      ",
"      . .       ",
"      ...       ",
"       .        ",
"      XXX       ",
"      X XXX     ",
"    XXX X  X    ",
"   X  X X  X    ",
"   X  X X  X    ",
"   X  X  XX     ",
"    XX          ",
"                "};

static const char * find_xpm[] = {
"16 16 3 1 -1 -1",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor6	m white	c yellow",
"                ",
"                ",
"   ...   ...    ",
"   .X.   .X.    ",
"   ...   ...    ",
"  ..... .....   ",
"  .X... .X...   ",
" .............  ",
"..X...X..X..... ",
"..X...X..X..... ",
"..X......X..... ",
"....... ....... ",
".X...     .X... ",
".X...     .X... ",
".....     ..... ",
"                "};

static const char * forward_xpm[] = {
"16 16 2 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"                ",
"                ",
"      .         ",
"      ..        ",
"      ...       ",
"      ....      ",
"  .........     ",
"  ..........    ",
"  ...........   ",
"  ..........    ",
"  .........     ",
"      ....      ",
"      ...       ",
"      ..        ",
"      .         ",
"                "};

static const char * func_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	c #999999999999",
"    ...X        ",
"   .....X       ",
"  ..X  ..       ",
"  ..X           ",
"  ..X           ",
"   ..X          ",
"   ...X         ",
"    ..X         ",
"  ....X..X      ",
" ........X      ",
" ..X....X..X ..X",
"    ..XX ..X ..X",
"    ..X    ..X  ",
"    ..X    ..X  ",
".X....X  ..X ..X",
" ....X   ..X ..X"};

static const char * open_xpm[] = {
"16 16 6 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffff9b",
"b	c  #ad8800",
"c	c  #ffffff",
"d	c  #0000ff",
"                ",
"         ddd    ",
"        d   d d ",
"             dd ",
" ```        ddd ",
"`ccc```````     ",
"`aaaaaaaaa`     ",
"`aaaaaaaaa`     ",
"`aaaa```````````",
"`aaa`bbbbbbbbb` ",
"`aa`bbbbbbbbb`  ",
"`a`bbbbbbbbb`   ",
"``bbbbbbbbb`    ",
"```````````     ",
"                ",
"                "};

static const char * paste_xpm[] = {
"16 16 6 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #c6c6c6",
"b	c  #848484",
"c	c  #ffffff",
"d	c  #debd9c",
"     ````       ",
" `````cc`````   ",
"`ddd`cccc`ddd`  ",
"`db`aaaaaa`bd`  ",
"`db````````bd`  ",
"`dddddddddddd`  ",
"`dddddddddddd`  ",
"`ddddd````````  ",
"`ddddd`ccccc``  ",
"`ddddd`c```c`c` ",
"`ddddd`ccccc``` ",
"`ddddd`c```ccc` ",
"`ddddd`ccccccc` ",
"`ddddd`c`````c` ",
" ``````ccccccc` ",
"      ````````` "};

static const char * printer_xpm[] = {
"16 16 4 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffff9c",
"b	c  #ffffff",
"                ",
"      ````````` ",
"      `bbbbbbb` ",
"      `b````bb` ",
"     `bbbbbbb`  ",
"     `b````bb```",
"    `bbbbbbb`aa`",
"  ```````````a``",
" `aaaaaaaaaaa`b`",
"````````````````",
"`aaaaaaaaaaaaaa`",
"`aaaaaaaa```aaa`",
"`aaaaaaaaaaaaaa`",
" `````````````a`",
"  `aaaaaaaaa`a` ",
"  ````````````  "};

static const char * redo_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	c #FFFF00000000",
"X	s iconColor3	m black	c red",
"                ",
"                ",
"      ....      ",
"    ........    ",
"   ...    ...   ",
"   ..      ..   ",
"  ..        ..  ",
"  ..        ..  ",
"  ..        ..  ",
"  ..     X  ..  ",
"   ..    . ..   ",
"   ..    ....   ",
"         ...    ",
"         ....X  ",
"                ",
"                "};

static const char * ev_savegeo_xpm[] = {
"16 16 6 1 0 0",
" 	s iconColor1	m black	c black",
".	s none	m none	c none",
"X	s iconGray1	m white	c #dededededede",
"o	s iconGray8	m black	c #212121212121",
"O	s iconColor5	m black	c blue",
"+	s iconColor2	m white	c white",
"    ........    ",
" XXX........XXX ",
" X .......... X ",
" X.ooooooooo .X ",
"...oOOOOOOOOo...",
"...oOOOOOOOOo...",
"...oOOOOOOOOo...",
"...o++++++++o...",
"...o++++++++o...",
"...o++++++++o...",
"...o++++++++o...",
"...o++++++++o...",
" X.oooooooooo.X ",
" X .......... X ",
" XXX........XXX ",
"    ........    "};

static const char * ev_simulator_xpm[] = {
"25 25 8 1 0 0",
" 	s none	m none	c none",
".	s iconGray8	m black	c #212121212121",
"X	c #dfdfdfdfcece",
"o	s iconGray2	m white	c #bdbdbdbdbdbd",
"O	s iconColor1	m black	c black",
"+	c #B3B3E1E1B3B3",
"@	c #B3B3C3C3E1E1",
"#	s iconColor2	m white	c white",
" ..                   .. ",
".XX.                 .XX.",
".XoX.................XoX.",
".XXXXXXXXXXXXXXXXXXXXXXX.",
" .XXXXXXO++OOO+OOOXXXXX. ",
"  .XXXXO+O+O+++O+XXXXX.  ",
"  .XXXXO+O+OO++OO+XXXX.  ",
"  .XXX+O+O+O+++O+++XXX.  ",
"  .XX+++O++O+++O++++XX.  ",
"  .X+++++++++++++++++X.  ",
"  .X+++++++@@@+++++++X.  ",
"  .X++++++@#@#@++++++X.  ",
"  .X++++++@@#@@++++++X.  ",
"  .X++++++@#@#@++++++X.  ",
"  .X+++++++@@@+++++++X.  ",
"  .X+++++++++++++++++X.  ",
"  .XX+O++O+O++O+OOO+XX.  ",
"  .XXXO++O+OO+O+O++XXX.  ",
"  .XXXO++O+O+OO+OOXXXX.  ",
"  .XXXOX+O+O++O+OXXXXX.  ",
"  .XXXOOXO+O++O+OOOXXX.  ",
" .XXXXXXXXXXXXXXXXXXXXX. ",
".XoXX...............XXoX.",
".XXX.               .XXX.",
" ...                 ... "};

static const char * sysenums_xpm[] = {
"16 16 5 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor7	m white	c cyan",
"o	s iconColor8	m black	c magenta",
"O	s iconColor2	m white	c white",
"   .............",
"  .XXXXXXXXXXX..",
" .XXXXXXXXXXX.o.",
".............oo.",
".OOOOOOOOOOO.oo.",
".OOO.OOOOOOO.oo.",
".OOO.OOOOOOO.oo.",
".OOO.OO....O.oo.",
".OOO.OOOOOOO.oo.",
".OOOOOOOOOOO.oo.",
".OO..OOOOOOO.oo.",
".OOOO.O....O.oo.",
".OOO.OOOOOOO.oo.",
".OO...OOOOOO.o. ",
".OOOOOOOOOOO..  ",
".............   "};

static const char * sysexpr_xpm[] = {
"16 16 5 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor5	m black	c blue",
"o	s iconColor3	m black	c red",
"O	s iconColor6	m white	c yellow",
"    ............",
"   .XXXXXXXXXX..",
"  .XXXXXXXXXX.o.",
" .XXXXXXXXXX.oo.",
"............ooo.",
".OOOOOOOOOO.ooo.",
".OO.......O.ooo.",
".OO.OOOOOOO.ooo.",
".OO.O.OOO.O.ooo.",
"..O.OO.O.OO.ooo.",
"..O.OOO.OOO.ooo.",
"..O.OO.O.OO.ooo.",
".O..O.OOO.O.oo. ",
".O..OOOOOOO.o.  ",
".OOOOOOOOOO..   ",
"............    "};

static const char * ev_tester_xpm[] = {
"25 25 10 1 0 0",
" 	s none	m none	c none",
".	s iconGray8	m black	c #212121212121",
"X	c #DFDFDFDFCECE",
"o	c #050577770505",
"O	s iconColor1	m black	c black",
"+	c #AAAAEEEEAAAA",
"@	c #AAAAEEEEAAAA",
"#	c #050566660505",
"$	c #77777777E1E1",
"%	s iconColor2	m white	c white",
" ...                 ... ",
".XXX.   ooooooooo   .XXX.",
".XOXX.oo+++++++++oo.XXOX.",
".XXXXo+++O++O++O+++oXXXX.",
".XXXo+++O+O+OO+O++++oXXX.",
" .Xo++++O+O+O+OO+++++oX. ",
"  o+O+++O@O+O++O++++O+o  ",
"  oO+O++@O@+O@+O+++O+Oo  ",
" o++O+++@+@###@@++++O++o ",
" o+O+O++@+#$$$#@+++O+O+o ",
" o++O++++#$%$%$#++++O++o ",
" o+O+O+++#$$%$$#+++O+O+o ",
" o++O++++#$%$%$#++++O++o ",
" o+O+O++++#$$$#++++O@O+o ",
" o++O+@++@@###@+@@@+O++o ",
" o+O+@O++O+O@@O+OOO@+Oo  ",
"  o+O+O++O+OO@O+O@++O+o  ",
"  o+++O++O+O+OO+OO+++o.  ",
"  .o++O@+O+O++O+O@@++o.  ",
"  .Xo+OO+O+O++O+OOO+oX.  ",
" .XXXoo++++++++++++oXXX. ",
".XXXXXXo++++++++++oXXXXX.",
".XOXXX..o+++++++oo.XXXOX.",
".XXXX.   ooooooo   .XXXX.",
" ....               .... "};

static const char* uenums_xpm[] = {
"16 16 4 1",
"  c None",
"! c #000000",
"# c #FFBC79",
"$ c #FFFFFF",
"                ",
"  !!!           ",
" !$$$!          ",
"!$$$$$!    !    ",
"!$$$$$!    !  !!",
"!$$$$$!    !    ",
" !$$$!     !    ",
"  !!!           ",
"!!!!!!!!        ",
"!######!  !!    ",
"!######!    ! !!",
"!######!   !    ",
"!######!  !!!   ",
"!######!        ",
"!######!        ",
"!!!!!!!!        "};

static const char* ufunc_xpm[] = {
"16 16 4 1",
"  c None",
"! c #000000",
"# c #FFB591",
"$ c #FFFFFF",
"           !!   ",
"  !!!     !  !  ",
" !$$$!   !      ",
"!$$$$$!  !      ",
"!$$$$$!   !     ",
"!$$$$$!   !     ",
" !$$$!     !    ",
"  !!!      !    ",
"!!!!!!!! !!!!!  ",
"!######!   !    ",
"!######!   !    ",
"!######!   !    ",
"!######!   ! ! !",
"!######!   !  ! ",
"!######! ! ! ! !",
"!!!!!!!!  !     "};

static const char * undo_xpm[] = {
"16 16 2 1 0 0",
" 	s none	m none	c none",
".	s iconColor5	m black	c blue",
"                ",
"                ",
"      ....      ",
"    ........    ",
"   ...    ...   ",
"   ..      ..   ",
"  ..        ..  ",
"  ..        ..  ",
"  ..        ..  ",
"  ..  .     ..  ",
"   .. .         ",
"   ....         ",
"    ...         ",
"  .....         ",
"                ",
"                "};

static const char * zoomin_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor2	m white	c white",
"                ",
"    ....        ",
"  ..XXXX..      ",
"  .XX..XX.      ",
" .XXX..XXX.     ",
" .X......X.     ",
" .X......X.     ",
" .XXX..XXX.     ",
"  .XX..XX.      ",
"  ..XXXX..      ",
"    ....  ..    ",
"          ...   ",
"           ...  ",
"            ... ",
"             .. ",
"                "};

static const char * zoomout_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor2	m white	c white",
"                ",
"    ....        ",
"  ..XXXX..      ",
"  .XXXXXX.      ",
" .XXXXXXXX.     ",
" .X......X.     ",
" .X......X.     ",
" .XXXXXXXX.     ",
"  .XXXXXX.      ",
"  ..XXXX..      ",
"    ....  ..    ",
"          ...   ",
"           ...  ",
"            ... ",
"             .. ",
"                "};


static const char *icosetup_xpm[] = {
"16 15 3 1 0 0",
" 	s iconGray3	m white	c #adadadadadad",
".	s iconColor2	m white	c white",
"X	s iconColor1	m black	c black",
"                ",
"                ",
"................",
".XXXXXXXXXX.XXX.",
"................",
".XXXXXXXXXX.XX..",
"................",
".XXXXXXXXXX.XXX.",
"................",
".XXXXXXXXXX.XX..",
"................",
".XXXXXXXXXX.....",
"................",
".XXXXXXXXXX.....",
"................"};


static const char * icodlog_xpm[] = {
"16 15 4 1 0 0",
" 	s iconColor1	m black	c black",
".	s iconColor4	m white	c green",
"X	s iconColor6	m white	c yellow",
"o	s iconColor2	m white	c white",
"                ",
"      .....     ",
"      .   .     ",
" ......   ....  ",
"                ",
"                ",
"   XXXXXXXXXX   ",
"   X        X   ",
"   XXXXXXXXXX   ",
"                ",
"                ",
" oo   o     oo  ",
" ooo ooo   ooo  ",
"   ooo  oooo    ",
"                "};


// Add tool bar types. 
enum {
    TB_STANDARD = 0,
    TB_DIGITAL_TOOL,
    TB_DATALOG,
    TB_SETUP
};

// Local tool bar status .
enum {
    TB_STANDARD_SHOW = 0, TB_STANDARD_HIDE
};

// Arbitrarily set the max number of toolbars.
#define MAX_TOOLBARS 6
#define SEPARATOR_WIDTH 15

// this datastructure provides one stop shopping for the various
// tool bar buttons. There are several pixmaps and tips that we
// we need to track and keep in sync.
struct ToolBarConfig {
    const char * name;                  // the name that will appear
    const char **pixmap_data; // data for the embedded PIXMAP, for our button when armed
    const char * tip;                   // tip to add to our button
    int          button_type;
    int          id;                    // could be cache id or menu id
    XtCallbackProc activateCallback;    // toolbar item's callback function
};

// variables for the tool bars
extern evm_toolbar *Toolbarx;               // digital tool's toolbar
extern pm_cache *Tb_icons;               // tool bar icons...

extern ToolBarConfig Standard_tb_config[];

extern Widget BackButton;
extern Widget ForwardButton;

//// OK now onto the new setup display..
enum SL_COLUMN
{
  SLC_ENABLE = 0,
  SLC_PINS,
  SLC_BUS,
  SLC_MERGE,
  SLC_DRIVE,
  SLC_DSIZE,
  SLC_RESP,
  SLC_RSIZE,
  SLC_RVOH,
  SLC_RVOL,
  SLC_SCOPE,
  SLC_SSIZE,
  SLC_SHI,
  SLC_SLO,
  SLC_LAST
};


class SetupLocalPage : public SpreadsheetInterface 
{
protected :
  Widget m_cmdTextWidget; // we need this for the showing.
  char **m_Column_Headings;
  int m_min_col_width;
  evm_multimenu *m_menu_control; // pop-up menu
  int m_expression_display; // 6-17-02 VG  
  EVW_WFCapture *m_object;  
  evm_multimenu *createSheetMenu();
  void editorInit( const char ** headings, int rows = 20, int cols = 1); 
  
public : 
  
  SetupLocalPage( /* Widget cform */ ) {};  // constructor
  SetupLocalPage( Arg args[], Cardinal ac, Widget sheet, Widget cmd ); 
  ~SetupLocalPage();  // destructor, dump data, pointers you've allocated.
  
  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean,
                                   SHUndoEvent *undoEvent=NULL ) ;
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void ExamineObject(EVW_WFCapture *object);
  EVW_WFCapture *get_object();
  const EVW_WFCapture *get_const_object();
  void SetExpressionDisplay ( int value ) { m_expression_display = value; }
  int GetExpressionDisplay() { return m_expression_display; }
  void resync_size(); // recompute the spreadsheet number of rows
  int NumRows(); // know how many rows are present at any time
  void EntryCellChange(int row, int col); // 10-10-02 VG
  void clear_column_contents ( int col, int fr, int tr ); // global cell ops
  void toggle_column_ops ( int col, int fr, int tr, int operation ); // global toggle ops
  
  static void do_menu1 ( Widget, XtPointer, XtPointer );
  static void do_menu2 ( Widget, XtPointer, XtPointer );
  static void do_menu3 ( Widget, XtPointer, XtPointer );

  static void do_menu4 ( Widget, XtPointer, XtPointer ); // global toggle ops
  static void do_menu5 ( Widget, XtPointer, XtPointer ); // global omb ops

  void cut_cell ( int row, int col, const char *str=NULL, Boolean isUndo=False ); //custom undo for pins, exprs
};

enum SG_ROW
{
  SG_REFDOM = 0, // hnalband: SPR154817 - Changed SG_REFSEG to SG_REFDOM as label name has changed to "Reference Domain"
  SG_REFDATRAT,  // hnalband: SPR154817 - Added for new label filed: "Reference Data Ratio".
  SG_START,
  SG_STOP,
  SG_RES,
  SG_VSTEP,
  SG_OCONT,
  SG_WFDLG,
  SG_LAST
};

class SetupGlobalPage : public SpreadsheetInterface 
{
protected :
  Widget m_cmdTextWidget; // we need this for the showing.
  char **m_Column_Headings;
  int m_min_col_width;
  evm_multimenu *m_menu_control; // pop-up menu
  int m_expression_display; // 6-17-02 VG  
  EVW_WFCapture *m_object;  
  int nsegments; // what is our segment usage? 11-5-02 VG
  char_list *segmentnames; // to fill combo box 11-5-02 VG
  evm_multimenu *createSheetMenu();
  void editorInit( const char ** headings, int rows = 20, int cols = 1); 
  
public : 
  
  SetupGlobalPage( /* Widget cform */ ) {};  // constructor
  SetupGlobalPage( Arg args[], Cardinal ac, Widget sheet, Widget cmd ); 
  ~SetupGlobalPage();  // destructor, dump data, pointers you've allocated.
  
  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean,
                                   SHUndoEvent *undoEvent=NULL ) ;
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void ExamineObject( EVW_WFCapture * );
  EVW_WFCapture *get_object();
  void SetExpressionDisplay ( int value ) { m_expression_display = value; }
  int GetExpressionDisplay() { return m_expression_display; }
  void resync_size(); 
   void collect_segments(); // build combobox strings

  static void do_menu1 ( Widget, XtPointer, XtPointer );
  static void do_menu2 ( Widget, XtPointer, XtPointer );
  static void do_menu3 ( Widget, XtPointer, XtPointer );
  static void do_menu4 ( Widget, XtPointer, XtPointer );
  static void sheet_structure_handler ( Widget , XtPointer, XEvent * );

  void cut_cell ( int row, int col, Boolean isUndo=False ); //custom undo for exprs
  void cut_object ( int row, int col, Boolean isUndo=False ); //custom undo for uflow, dlg

};


//
// this class is for clearing out a cell which requires
// a NULL to be sent to the object, which normally won't
// make it thru a StoreCellText -9-25-02 VG
//
class undoCharNullG : public UndoOperation 
{     
protected:
  SetupGlobalPage *target_sheet;
  char *target_text;
  int target_row, target_col;
  
public:
  undoCharNullG( SetupGlobalPage *page, int row, int col, char *title );
  virtual ~undoCharNullG();
  undoApplyResult Apply(UndoList*);
};

class undoCharNullL : public UndoOperation 
{     
protected:
  SetupLocalPage *target_sheet;
  char *target_text;
  int target_row, target_col;
  
public:
  undoCharNullL( SetupLocalPage *page, int row, int col, char *title );
  virtual ~undoCharNullL();
  undoApplyResult Apply(UndoList*);
};

//
// this class is for clearing out a cell which requires
// a specific clear method in the object
//
class undoObjNull : public UndoOperation 
{     
protected:
  SetupGlobalPage *target_sheet;
  void *target_object;
  int target_row, target_col;
  
public:
  undoObjNull( SetupGlobalPage *page, int row, int col, char *title );
  virtual ~undoObjNull();
  undoApplyResult Apply(UndoList*);
};







#endif

