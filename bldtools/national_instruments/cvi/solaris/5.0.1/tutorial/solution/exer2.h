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
#define  PANEL_ACQUIRE                   3       /* callback function: AcquireData */
#define  PANEL_WAVEFORM                  4
#define  PANEL_MAXMIN                    5       /* callback function: FindMaxMin */
#define  PANEL_MAX                       6
#define  PANEL_MIN                       7
#define  PANEL_CHANNEL                   8


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK AcquireData(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK FindMaxMin(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Shutdown(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
