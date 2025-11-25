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

#define  UPDATE                          1
#define  UPDATE_NUM                      2       /* callback function: DataFunc */
#define  UPDATE_WAVEFORM                 3       /* callback function: DataFunc */
#define  UPDATE_GAIN                     4       /* callback function: DataFunc */
#define  UPDATE_SHIFT                    5       /* callback function: ShiftFunc */
#define  UPDATE_DEVICE                   6       /* callback function: DeviceFunc */
#define  UPDATE_SMOOTH                   7       /* callback function: SmoothFunc */
#define  UPDATE_CHART_MODE               8       /* callback function: ChartModeFunc */
#define  UPDATE_SCREENMODE               9       /* callback function: ScreenFunc */
#define  UPDATE_QUIT                     10      /* callback function: QuitFunc */
#define  UPDATE_RATE                     11
#define  UPDATE_GRAPH                    12
#define  UPDATE_POINTS                   13
#define  UPDATE_DECORATION               14
#define  UPDATE_DECORATION_2             15
#define  UPDATE_DECORATION_3             16
#define  UPDATE_CHART                    17
#define  UPDATE_TIMER                    18      /* callback function: UpdateCallback */


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK ChartModeFunc(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK DataFunc(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK DeviceFunc(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK QuitFunc(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ScreenFunc(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ShiftFunc(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SmoothFunc(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK UpdateCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
