
#ifndef _TOOL_GLOBALS_HXX
#define _TOOL_GLOBALS_HXX

#include <stdio.h>
#include <stdlib.h>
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
#include  "fm_tool_help.h"   // Frame Tech. help system
#endif

#ifndef EV_COMM_HXX
#endif

#ifndef _evm_noname_hxx_
#include <evm_noname.hxx>
#endif

#ifndef GHOST_EXEC_HXX
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/CascadeBG.h>
#include <Xm/Separator.h>
#include <evm_toolbar.hxx>

#include <math.h>
#include <Xm/PanedW.h>


#ifndef MEMORY_DESCRIPTOR_HXX 
#endif

#ifndef _undo_hxx_
#endif

#ifndef EVM_TAB_MANAGER_HXX
#include <evm_tab_manager.hxx>
#endif

/* ui defines for colors and fonts  */

#define   DRAG_MARGIN 9
#define   CELL_HEIGHT 30

#define RO_COLOR           2
#define CELL_BORDER_COLOR  3
#define CELL_TEXT_COLOR    4
#define HEADING_COLOR      5
#define SELECT_COLOR       6
#define BLUE_TR            7
#define EXPR_DISP_COLOR    8
#define DRAG_COLOR         9

#define BUS_PAGE 0
#define DATA_PAGE 1
#define ADDR_PAGE 2
#define LOG_PAGE 3
#define SECTOR_PAGE 4
#define REDUNDANCY_PAGE 5


// these are the evm_tab_manager 0 based indices
enum {
    TAB_BUSS_CONTEXT = 0,
    TAB_DATA_ADDR_CONTEXT, //1
    TAB_ADDR_TXR_CONTEXT, //2
    TAB_FLEM_CONTEXT, //3
    TAB_SECTOR_CONTEXT, //4
    TAB_REDUNDANCY_CONTEXT // 5
};

#define LOOKUP_DLOG_SHEET_CONTEXT TAB_REDUNDANCY_CONTEXT+1

class base_table_state;
class EditorManager;
class buss_table;

extern evm_noname * object_holder;
extern Widget ActiveObject;
extern base_table_state *LastSheet;
extern buss_table *buss_frame;
extern Widget ActiveObject;
extern Widget ValueMenu;
extern Widget UndoButton;
extern Widget RedoButton;
extern Widget memoryFinder;
extern EditorManager *EditMgr;
extern Widget commandText;


extern UndoList SharedUndoList;

// 108231 05-18-2006 MEM
extern evm_tab_manager * tman; // tab manager

extern void set_message_text ( const char* );
extern void AlertStatus ( const char* string );
extern void AddToolTip ( Widget widget, const char* tip );

#endif 
