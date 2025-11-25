////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 1995
// Author: Val Greene

#define MODE_NONE        0
//#define MODE_PLOT_3D     1
#define MODE_PLOT_2D     2
#define MODE_SPREADSHEET 3 
#define MODE_TEXT        4

#define MIN_TO_MAX     0
#define MAX_TO_MIN     1
#define TESTSPACE_0    0
#define DATASPACE_0    0
#define VARIANCE_0     0

#define DATASET_000 1
#define DATASET_PF  3
#define PASS_SET    0
#define FAIL_SET    1
#define NOTEST_SET  2

#define FOOTER_SIZE 10

#define DATASOURCE_ENVISION   0
#define DATASOURCE_ALTERNATE  1
#define DATASOURCE_WAFERMAP   2
#define DATASOURCE_SIGNAL     3
#define DATASOURCE_STATISTICS 4

#define DIMENSION_0 0
#define DIMENSION_1 1
#define DIMENSION_2 2 
#define DIMENSION_3 3
#define DIMENSION_4 4
#define DIMENSION_5 5
#define DIMENSION_6 6
#define DIMENSION_7 7
#define DIMENSION_8 8
#define DIMENSION_9 9
#define DIMENSION_10 10
#define DIMENSION_NONE -1

#define LEAVE_JAMMED 2
#define UN_JAMMED 1
#define NO_ANSWER 0

#define POSTSCRIPT 0
#define XWD        1
#define PRINTER    0
#define FILENAME   1
#define INCHES     0
#define CMETER     1
#define PORTRAIT   0
#define LANDSCAPE  1

#define UI_DIM_0     0 
#define UI_DIM_1     1
#define UI_DIM_2     2
#define UI_DIM_3     3
#define UI_DIM_4     4
#define UI_DIM_5     5 
#define UI_DIM_6     6
#define UI_DIM_7     7
#define UI_DIM_8     8
#define UI_DIM_9     9


#define NOTEST_COLOR 7


#ifndef TR_TYPEDEFS
#endif

#ifndef PRIMITIVES_H
#endif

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

#ifndef __sys_param_h
#include <sys/param.h>
#endif

#ifndef __signal_h
#include  <signal.h>
#endif

#ifndef __sys_unistd_h
#include <unistd.h>  // for access 4-19-94 VG
#endif

#ifndef __time_h
#include <time.h>
#endif

#ifndef __math_h
#include <math.h>
#endif

#include <X11/cursorfont.h>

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

#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif

#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif

#ifndef _XmScale_h
#include <Xm/Scale.h>
#endif

#ifndef _XmFrame_h
#include <Xm/Frame.h>
#endif

#ifndef _XmPanedW_h
#include <Xm/PanedW.h>
#endif

#ifndef _XmDButton_h
#include <Xm/DrawnB.h>
#endif

#ifdef EXPORT
#undef EXPORT
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef _gcm_enh_hxx_
#endif

#ifndef _common_code_hxx_
#include  <common_code.hxx>
#endif

#ifndef FM_TOOL_HELP_H
#include  <fm_tool_help.h>  // Frame Tech. help system
#endif

#ifndef EV_COMM_HXX
#endif

#ifndef _evm_noname_hxx_
#include <evm_noname.hxx>
#endif

#ifndef GHOST_EXEC_HXX
#endif

#ifndef _char_list_hxx_
#endif

#ifndef _char_list_xt_hxx_
#endif

#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#endif

#ifndef _ev_motif_common_hxx_
#include <ev_motif_common.hxx>
#endif

#ifndef _matrix_frame_hxx_
#endif

#ifndef TOOL_COMM_HXX
#endif

#include <sys/socket.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <netdb.h>

#ifndef EXPR_HXX
#endif

#include <UNO_Shmoo.h>

#ifndef EVO_EXPRVARIANCE_HXX
#endif

#ifndef EVO_PARAMETERVARIANCE_HXX
#endif

#ifndef EVO_SPECVARIANCE_HXX
#endif

#ifndef PLOT_FRAME_HXX
#include <plot_frame.hxx>
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <globalWid.hxx>
#include <tool_swto.hxx>
extern SwPlotvObject *swtest;


extern void AlertStatus ( const char* string );
