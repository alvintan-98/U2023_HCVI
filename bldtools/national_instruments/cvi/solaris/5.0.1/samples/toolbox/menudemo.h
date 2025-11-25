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

#define  FILEPANEL                       1
#define  FILEPANEL_TEXTMSG               2
#define  FILEPANEL_FILENAME              3

#define  PANEL                           2       /* callback function: MainPanelCallback */


     /* Menu Bars, Menus, and Menu Items: */

#define  MAINMENU                        1
#define  MAINMENU_FILE                   2
#define  MAINMENU_FILE_OPEN              3       /* callback function: FileOpen */
#define  MAINMENU_FILE_SAVE              4       /* callback function: FileSave */
#define  MAINMENU_FILE_SAVEAS            5       /* callback function: FileSaveAs */
#define  MAINMENU_FILE_CLOSE             6       /* callback function: FileClose */
#define  MAINMENU_FILE_TOP_SEPARATOR     7
#define  MAINMENU_FILE_ABOVE_EXIT_LINE   8
#define  MAINMENU_FILE_QUIT              9       /* callback function: FileQuit */
#define  MAINMENU_WINDOW                 10
#define  MAINMENU_WINDOW_HIDEALL         11      /* callback function: HideAllWindows */
#define  MAINMENU_WINDOW_CLOSEALL        12      /* callback function: CloseAllWindows */
#define  MAINMENU_WINDOW_WINDOW_LINE     13
#define  MAINMENU_HELP                   14      /* callback function: Help */


     /* Callback Prototypes: */ 

void CVICALLBACK CloseAllWindows(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK FileClose(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK FileOpen(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK FileQuit(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK FileSave(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK FileSaveAs(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK Help(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK HideAllWindows(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK MainPanelCallback(int panel, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
