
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
#include  "fm_tool_help.h"   // Frame Tech. help system
#endif

#ifndef EV_COMM_HXX
#endif

#ifndef _evm_noname_hxx_
#include <evm_noname.hxx>
#endif

#ifndef GHOST_EXEC_HXX
#endif

#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <ev_motif_common.hxx>
#include <Xm/CascadeBG.h>
#include <Xm/Separator.h>
#ifndef _matrix_frame_hxx_
#endif

#include <math.h>
#include <Xm/PanedW.h>

#include <globalWid.hxx>

#ifndef AXIS_HXX
#endif

#ifndef EVO_Variance_HXX
#endif

#ifndef EVO_PARAMETERVARIANCE_HXX
#endif

#ifndef EVO_SPECVARIANCE_HXX
#endif

#ifndef EVO_EXPRVARIANCE_HXX
#endif

#include <tool_swto.hxx>
extern SwPlotdObject *swtest;

#define MODE_PLOT_DEFAULT 0
#define MODE_PLOT_3D      1
#define MODE_PLOT_2D      2
#define MODE_SPREADSHEET  3
#define MODE_TEXT         4

/* ui defines for colors and fonts  */

#define   WINDOW_MAX_X              5000
#define   WINDOW_MAX_Y              5000
#define   DRAG_MARGIN               9
#define   DEF_NUM_ROW               20
#define   CELL_HEIGHT               30

#define   NUM_COLOR_XDEFS           9
#define   NUM_FONT_XDEFS            3
#define   NUM_XDEFS                 NUM_COLOR_XDEFS + NUM_FONT_XDEFS

#define RO_COLOR           2
#define CELL_BORDER_COLOR  3
#define CELL_TEXT_COLOR    4
#define HEADING_COLOR      5
#define SELECT_COLOR       6
#define BLUE_TR            7
#define EXPR_DISP_COLOR    8
#define DRAG_COLOR         9

#define TESTSPACE_0  0

#define HIDE_TRACKING 0
#define SHOW_TRACKING 1

extern void set_message_text ( const char* );
extern void UpdateStatus ( const char* string );
