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
#define  PANEL_QUIT                      2       /* callback function: Shutdown */
#define  PANEL_SAVE                      3       /* callback function: SaveData */
#define  PANEL_ACQUIRE                   4       /* callback function: AcquireData */
#define  PANEL_WAVEFORM                  5
#define  PANEL_MAXMIN                    6       /* callback function: FindMaxMin */
#define  PANEL_MAX                       7
#define  PANEL_MIN                       8
#define  PANEL_CHANNEL                   9
#define  PANEL_THERMOMETER               10
#define  PANEL_TIMER                     11      /* callback function: TimerFunction */
#define  PANEL_TEXTMSG                   12


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK AcquireData(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK FindMaxMin(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SaveData(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Shutdown(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimerFunction(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
