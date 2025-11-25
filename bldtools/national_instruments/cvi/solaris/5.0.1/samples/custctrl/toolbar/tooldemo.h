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

#define  ABOUT                           1
#define  ABOUT_OK                        2       /* callback function: About_OK */
#define  ABOUT_TEXTMSG_2                 3

#define  ACTION                          2       /* callback function: ActionPanelCallback */
#define  ACTION_TIMER                    2       /* callback function: ActionTimerCallback */
#define  ACTION_ACTION                   3

#define  PANEL                           3
#define  PANEL_QUIT                      2       /* callback function: Quit */
#define  PANEL_STYLE                     3       /* callback function: ChangeAttributeCallback */
#define  PANEL_RESIZE                    4       /* callback function: ChangeAttributeCallback */
#define  PANEL_SCALE                     5       /* callback function: ChangeAttributeCallback */
#define  PANEL_TEXTMSG                   6


     /* Menu Bars, Menus, and Menu Items: */

#define  MENU                            1
#define  MENU_FILE                       2
#define  MENU_FILE_NEW                   3       /* callback function: MenuCallback */
#define  MENU_FILE_OPEN                  4       /* callback function: MenuCallback */
#define  MENU_FILE_SAVE                  5       /* callback function: MenuCallback */
#define  MENU_FILE_SAVEALL               6       /* callback function: MenuCallback */
#define  MENU_FILE_SEPARATOR             7
#define  MENU_FILE_EXIT                  8       /* callback function: MenuExit */
#define  MENU_EDIT                       9       /* callback function: MenuCallback */
#define  MENU_EDIT_CUT                   10      /* callback function: MenuCallback */
#define  MENU_EDIT_COPY                  11      /* callback function: MenuCallback */
#define  MENU_EDIT_PASTE                 12      /* callback function: MenuCallback */
#define  MENU_HELP                       13
#define  MENU_HELP_ABOUT                 14      /* callback function: MenuCallback */


     /* Callback Prototypes: */ 

int  CVICALLBACK About_OK(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ActionPanelCallback(int panel, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ActionTimerCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ChangeAttributeCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK MenuCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MenuExit(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK Quit(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
