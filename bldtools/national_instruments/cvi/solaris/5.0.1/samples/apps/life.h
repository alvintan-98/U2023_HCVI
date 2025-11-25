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

#define  NAMEPOPUP                       1
#define  NAMEPOPUP_NAME_STRING           2
#define  NAMEPOPUP_CONT_SAVE_BUTTON      3       /* callback function: ContSaveCallback */
#define  NAMEPOPUP_COMMANDBUTTON         4       /* callback function: CancelSaveCallback */

#define  PANEL                           2
#define  PANEL_CANVAS                    2       /* callback function: CanvasCallback */
#define  PANEL_QUITBUTTON                3       /* callback function: QuitCallback */
#define  PANEL_STEPBUTTON                4       /* callback function: NextGenCallback */
#define  PANEL_GOBUTTON                  5       /* callback function: GoCallback */
#define  PANEL_PAUSE_BUTTON              6       /* callback function: PauseCallback */
#define  PANEL_NUMERICSLIDE              7       /* callback function: SetTimerCallback */
#define  PANEL_COLORNUM                  8       /* callback function: SetColorCallback */
#define  PANEL_HELPBUTTON                9       /* callback function: HelpCallback */
#define  PANEL_RESETBUTTON               10      /* callback function: ResetCallback */
#define  PANEL_ADDBUTTON                 11      /* callback function: AddSavedCallback */
#define  PANEL_DELETEBUTTON              12      /* callback function: DelSavedCallback */
#define  PANEL_LOADBUTTON                13      /* callback function: LoadCallback */
#define  PANEL_GENERATIONS_NUMERIC       14
#define  PANEL_EDITSWITCH                15      /* callback function: EditChangeCallback */
#define  PANEL_SIZESLIDER                16      /* callback function: SizeChangeCallback */
#define  PANEL_CURSOR_Y                  17
#define  PANEL_CURSOR_X                  18
#define  PANEL_ORIGIN_Y                  19
#define  PANEL_ORIGIN_X                  20
#define  PANEL_NUMTOSTEP                 21
#define  PANEL_HIDE_EDIT_TOGGLE          22      /* callback function: HideCursorCallback */
#define  PANEL_TIMER                     23      /* callback function: TimerTick */
#define  PANEL_TEXTMSG_3                 24
#define  PANEL_EDIT_CURSOR_TXT           25
#define  PANEL_TEXTMSG_2                 26
#define  PANEL_TEXTMSG                   27
#define  PANEL_DECORATION_3              28
#define  PANEL_DECORATION                29
#define  PANEL_TEXTMSG_4                 30
#define  PANEL_DECORATION_2              31

#define  RING_PANEL                      3
#define  RING_PANEL_SAVED_RING           2


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK AddSavedCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CancelSaveCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CanvasCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ContSaveCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK DelSavedCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK EditChangeCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK GoCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK HelpCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK HideCursorCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK LoadCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK NextGenCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK PauseCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK QuitCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ResetCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SetColorCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SetTimerCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SizeChangeCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimerTick(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
