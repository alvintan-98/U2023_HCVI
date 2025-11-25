/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/* Copyright (c) National Instruments 1994. All Rights Reserved.          */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/


     /* Panels and Controls: */

#define  PANEL                           1
#define  PANEL_COUNTER                   2
#define  PANEL_STATUS                    3
#define  PANEL_QUIT                      4       /* callback function: QuitCallback */


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */

int  QuitCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);

