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
#define  PANEL_RESET                     3       /* callback function: Reset */
#define  PANEL_TEMP                      4
#define  PANEL_ALARM_HIGH                5
#define  PANEL_ALARM_LOW                 6
#define  PANEL_LOWER_LIMIT               7       /* callback function: SetAlarms */
#define  PANEL_UPPER_LIMIT               8       /* callback function: SetAlarms */
#define  PANEL_STD_DEV                   9
#define  PANEL_MEAN                      10
#define  PANEL_TEMP_HIST                 11
#define  PANEL_RATE                      12      /* callback function: UpdateRate */
#define  PANEL_DECORATION_2              13
#define  PANEL_DECORATION_3              14
#define  PANEL_DECORATION_4              15
#define  PANEL_STATISTICS                16
#define  PANEL_ALARMSETTINGS             17
#define  PANEL_DECORATION                18
#define  PANEL_SYSTEMCONTROL             19
#define  PANEL_TEMP_CHART                20
#define  PANEL_PROCESSTIMER              21      /* callback function: ProcessLoop */


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK ProcessLoop(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Reset(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SetAlarms(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Shutdown(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK UpdateRate(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
