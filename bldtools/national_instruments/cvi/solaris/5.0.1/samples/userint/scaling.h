/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/* Copyright (c) National Instruments 1998. All Rights Reserved.          */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/

#include <userint.h>

#ifdef __cplusplus
    extern "C" {
#endif

     /* Panels and Controls: */

#define  PALETTE                         1
#define  PALETTE_LOADPANEL               2       /* callback function: LoadPanelCallback */
#define  PALETTE_HELP                    3       /* callback function: Help */
#define  PALETTE_ENABLESCALING           4
#define  PALETTE_MINHEIGHT               5
#define  PALETTE_MINWIDTH                6
#define  PALETTE_ENABLERESADJ            7
#define  PALETTE_RESOLUTIONPERCENT       8
#define  PALETTE_QUIT                    9       /* callback function: Shutdown */
#define  PALETTE_TEXTMSG                 10
#define  PALETTE_DECORATION              11
#define  PALETTE_TEXTMSG_2               12

#define  PANEL                           2
#define  PANEL_GO                        2       /* callback function: GoFunction */
#define  PANEL_GO_2                      3       /* callback function: GoFunction */
#define  PANEL_NUMERICSLIDE              4
#define  PANEL_QUIT                      5       /* callback function: DiscardPanelCallback */
#define  PANEL_CHART                     6
#define  PANEL_TIMER                     7       /* callback function: TimerCallback */


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK DiscardPanelCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK GoFunction(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Help(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK LoadPanelCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Shutdown(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimerCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
