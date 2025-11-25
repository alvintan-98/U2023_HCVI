#ifndef TOOL_GLOBALS_HXX
#define TOOL_GLOBALS_HXX

#include <sys/types.h>
#include <stdio.h>
//#include <stdlib.h>
#include <string.h>

#ifndef __signal_h
#include  <signal.h>
#endif

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef _XtAtom_h_
#include <X11/StringDefs.h>
#endif

#ifndef _XmProtocols_h
#include <Xm/Protocols.h>
#endif

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif

#include <Xm/TextF.h>

#ifndef _XmForm_h
#include <Xm/Form.h>
#endif

#ifndef _XmBulletinBoard_h
#include <Xm/BulletinB.h>
#endif

#ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif

#ifndef _XmList_h
#include <Xm/List.h>
#endif

#ifndef _XmMessage_h
#include <Xm/MessageB.h>
#endif

#ifndef _XmRowColumn_h
#include <Xm/RowColumn.h>
#endif

#ifndef _XmMainWindow_h
#include <Xm/MainW.h>
#endif

#ifndef _XmCascadeB_h
#include <Xm/CascadeB.h>
#endif

#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif

#ifndef _XmScrolledWindow_h
#include <Xm/ScrolledW.h>
#endif

#ifndef _XmDrawingArea_h
#include <Xm/DrawingA.h>
#endif

#ifndef _XmPButtonG_h
#include <Xm/PushBG.h>
#endif

#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif

#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif

#ifndef _XmToggleG_h
#include <Xm/ToggleBG.h>
#endif

#include <Xm/Scale.h>
#include <Xm/Frame.h>
#include <Xm/DrawnB.h>

#ifndef TR_TYPEDEFS
#endif

#ifndef PRIMITIVES_H
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef _coord_hxx_
#endif

#ifndef _gcm_enh_hxx_
#endif

#ifndef _cosu_hxx_
#endif

#ifndef _common_code_hxx_
#endif

#ifndef FM_TOOL_HELP_H
#endif

#ifndef EV_COMM_HXX
#endif

#ifndef _evm_noname_hxx_
#include <evm_noname.hxx>
#endif

#ifndef GHOST_EXEC_HXX
#endif

#ifndef EVO_CTEST_HXX
#include "set"
#include "vector"
#include "ObjectArray.hxx"
#include "WFTid.hxx"
#include "pointer_typedefs.hxx"
#include "InstrumentRowData.hxx"
#include "PatSetup.hxx"
#include "ExprEnums.0"
#include "Segments.hxx"
#include "UTL_ToolCellMatrix.h"
#endif

#ifndef UTL_UTEST_H
#endif

#include <stdlib.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/CascadeBG.h>
#include <Xm/Separator.h>
#ifndef _matrix_frame_hxx_
#endif

#include <ProgramValidate.hxx>
#include <FlavorFinder.hxx>

#include <math.h>
#include <Xm/PanedW.h>



class baseGraphic;
class bfNode;

extern Pixmap icon_map;
extern Pixmap ltx_map;
extern const char *program_name;
extern EV_Comm *parent_comm;
extern Display* DisplayP;
extern Window WindowID;
extern EV_Comm *expr_comm;

extern ProgramValidate *validate_dialog;
extern FlavorFinder *flavorFormDialog;
extern FlavorFinder *paletteFlavorForm;
extern EVX_SESSION_TYPE envisionSessionType;

extern ProgramControl* get_program_control();
extern void make_palette (FlavorFinder*, char_list_xt *items);
extern Pixmap ft_find_icon (const char *name, const char *path = NULL);
extern void manage_catsel (EVO_FlowNode *fn = NULL);
extern EVO_SubFlow *establish_subflow ( const char *new_name );
extern void set_message_text ( Widget w, const char* string );
extern void UpdateStatus ( const char* string );
extern const char *get_fn_dictionary(int);
extern void set_view_bfn ( int which, bfNode *fn ); // 0.ecom | 1.exex | 2.cats | 3.ncal | 4.maji | 5.cals  
extern bfNode *get_view_bfn ( int which );
extern void UpdateVerifyBinDisplay(); 
extern const char* remove_null_bin();

class evm_flowname : public evm_noname_privacy
{
protected :
  char *m_nosemfullname;  // keep running record of fullname
  void set_nosemname ( const char * );
public :
  evm_flowname( Widget toplevel_widget );
  virtual ~evm_flowname();
  void process_object_change ( BaseSymbol *basesymbol_ptr, int owner );
  void clear_object_reference();  
  const char *nosemFullname(); 
};

extern evm_flowname *flow_holder;
extern evm_flowname *subflow_holder;
extern char * g_selected_flowname; // 10-03-2012 144665 MEM so we know the name of the selected flownode

// CONSTANT DECLARATION ********************************************************
#if !defined(CADENCE_SESSION_TYPE)
#define CADENCE_SESSION_TYPE 0
#endif

#if !defined(UNISON_SESSION_TYPE)
#define UNISON_SESSION_TYPE  1
#endif 

// 141922 bfNode pointer numbers
#define FT_ECOM 0
#define FT_EXEX 1
#define FT_CATS 2
#define FT_NCAL 3
#define FT_MAJI 4
#define FT_CALS 5

#define GRAPHICS_FRAME 		0
#define PORT_FRAME 		1
#define RESULTS_FRAME 		2
#define CALIBRATION_FRAME 	3
#define SPEC_FRAME 		4

#define FT_MENU_SS_GENERIC  	0
#define FT_MENU_SS_FIND     	1
#define FT_MENU_SS_SPARE1   	2
#define FT_MENU_SS_SPARE2   	3
#define FT_MENU_SS_SPARE3   	4
#define FT_MENU_SS_EXAMINE  	5
#define FT_MENU_SS_EXAMINEFIND	6
#define FT_MENU_SS_LAST     	7

#define FT_MENU_BACKGROUND 0
#define FT_MENU_FLOWNODE   1
#define FT_MENU_BIN        2
#define FT_MENU_SUBFLOW    3
#define FT_MENU_PLOT       4
#define FT_MENU_EXEC1      5
#define FT_MENU_EXEC2      6
#define FT_MENU_EXEC3      7
#define FT_MENU_ARC        8
#define FT_MENU_TEXT       9
#define FT_MENU_EMPTY      10
#define FT_MENU_PORT       11
#define FT_MENU_PALETTE    12
#define FT_MENU_LEGEND     13
#define FT_MENU_SPARE1     14
#define FT_MENU_SPARE2     15
#define FT_MENU_SPARE3     16
#define FT_MENU_SPARE4     17
#define FT_MENU_GROUP      18
#define FT_MENU_LAST       19

#define  ITXT_SYNC  0
#define  ITXT_PNUM  1
#define  ITXT_START 2
#define  ITXT_EXITE 3
#define  ITXT_EXITV 4
#define  ITXT_TGNAME 5 //test group name 138372
#define  ITXT_UNUSED 6
#define  ITXT_MNAME 7
#define  ITXT_BNAME 8
#define  ITXT_TIME  9
#define  ITXT_CTIME 10
#define  ITXT_TIDE  11
#define  ITXT_TIDV  12
#define  ITXT_HBIN  13
#define  ITXT_COUNT 14
#define  ITXT_IPORT 15
#define  ITXT_ATIME   16
#define  ITXT_ACTIONE 17
#define  ITXT_ACTIONV 18
#define  ITXT_CTRACE  19 // legacy trace
#define  ITXT_MTRACE  20 // legacy trace 
#define  ITXT_SP1     21 // spare1 = suspend state
#define  ITXT_SP2     22 // spare2 = swbin num 
#define  ITXT_TRACER  23 // THE trace option 131274
#define  ITXT_SP4     24 // spare4 = cal state
#define  ITXT_SP5     25 // spare5 = uncommited
#define  ITXT_SAT     26 // site count arc text 131274
#define  ITXT_TGE     27 // TestGroup Enabled Sites Value // 145634 vsargsya 2013-06-04 
#define  ITXT_ALIGNMENT 28
#define  ITXT_LAST    29 // used for the text_toggles[] array size

#define EMPTY_BACKGROUND 0
#define EMPTY_FLOWNODE	1
#define EMPTY_TEST	2
#define EMPTY_SUBFLOW	3
#define EMPTY_BIN	4
#define EMPTY_CXX_TEST	5
#define EMPTY_CC_TEST	6
#define EMPTY_U_TEST 7



////////  FOLLOWING DEFINES MUST BE SEQUENTIAL, not really... ////////////////
#define FT_BIN_COLOR_0         12
#define FT_BIN_COLOR_1         13
#define FT_BIN_COLOR_2         14
#define FT_BIN_COLOR_3         15
#define FT_BIN_COLOR_4         16
#define FT_BIN_COLOR_5         17
#define FT_BIN_COLOR_6         18
#define FT_BIN_COLOR_7         19
#define FT_BIN_COLOR_8         20
#define FT_BIN_COLOR_9         21

#define FT_TXT_COLOR_0        22
#define FT_TXT_COLOR_1        23
#define FT_TXT_COLOR_2        24
#define FT_TXT_COLOR_3        25
#define FT_TXT_COLOR_4        26
#define FT_TXT_COLOR_5        27
#define FT_TXT_COLOR_6        28
#define FT_TXT_COLOR_7        29
#define FT_TXT_COLOR_8        30
#define FT_TXT_COLOR_9        31
#define FT_TXT_COLOR_10       32

#define SPEC_TEXT_COLOR       33
#define CATEGORY_TEXT_COLOR   34
#define CATSEL_BORDER_COLOR   35

#define ICON_BORDER_COLOR     36
#define ICON_SELECT_COLOR     37
#define ICON_TEXT_COLOR       38
#define ICON_BACKGROUND_COLOR 39

#define PORT_TEXT_COLOR       40
#define PORT_COLOR            41
#define INPORT_COLOR          42
#define ARC_FG                43
#define ARC_BG                44

#define TRACE_COLOR           45
#define LINE_COLOR            46

#define ALIGNMENT_GRID_COLOR  47  
#define FT_GRAPHICS_BACKGROUND  48  
#define FT_SUBFLOW_BACKGROUND	49
#define HEADING_COLUMN_COLOR 50
#define VERIFY_BIN_COLOR 62 // 01-10-2013  MEM 146324

// 130662 make seperate traversal color instead 
// of reusing the text colors
#define FT_TV_COLOR_0        51
#define FT_TV_COLOR_1        52
#define FT_TV_COLOR_2        53
#define FT_TV_COLOR_3        54
#define FT_TV_COLOR_4        55
#define FT_TV_COLOR_5        56
#define FT_TV_COLOR_6        57
#define FT_TV_COLOR_7        58
#define FT_TV_COLOR_8        59
#define FT_TV_COLOR_9        60
#define FT_TV_COLOR_10       61

#define NUM_COLOR_XDEF 63  // note the max in a gcm is 63 BUT, the internal xdefault dialog code is screwed up so it subtracts 2
                           // 01-10-2013  MEM 146324

#define FONT_6pt		5
#define FONT_8pt		6
#define FONT_10pt		7
#define FONT_12pt		8
#define FONT_14pt		9
#define FONT_18pt		10
#define FONT_24pt		11
#define FONT_34pt		12


#define ARC_TEXT_FONT		-1
#define ICON_TEXT_FONT		0
#define BACK_TEXT_FONT		2
#define PORT_TEXT_FONT		-1

#define BACK_TEXT_DEFAULT_SIZE	6

#define NUM_FONT_XDEF 14
#define NUM_OTHER_XDEF 4
#define NUM_XDEF NUM_COLOR_XDEF + NUM_FONT_XDEF + NUM_OTHER_XDEF

#define AUTO_DIRECT		21
#define AUTO_VERT    		22
#define AUTO_HORI		23
#define AUTO_HORIZ_VERTI	24
#define AUTO_AUTO		25
#define AUTO_SPLINE		26

#endif // TOOL_GLOBALS_HXX
