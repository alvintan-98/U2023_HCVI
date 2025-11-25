/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/* Copyright (c) National Instruments 1996. All Rights Reserved.          */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/

#include <userint.h>

#ifdef __cplusplus
    extern "C" {
#endif

     /* Panels and Controls: */

#define  PANEL                           1
#define  PANEL_SOURCE2                   2
#define  PANEL_SOURCE1                   3
#define  PANEL_AMP2                      4
#define  PANEL_FREQ2                     5
#define  PANEL_AMP1                      6
#define  PANEL_FREQ1                     7
#define  PANEL_FILTER                    8
#define  PANEL_FILTER_FREQ               9
#define  PANEL_SAMPLE_FREQ               10
#define  PANEL_WINDOW                    11
#define  PANEL_QUIT                      12      /* callback function: update */
#define  PANEL_GO                        13      /* callback function: update */
#define  PANEL_GRAPH3                    14
#define  PANEL_GRAPH2                    15
#define  PANEL_GRAPH1                    16
#define  PANEL_SIGNALGENERATION          17
#define  PANEL_SIGNALPROCESSING          18
#define  PANEL_DECORATION                19


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK update(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
