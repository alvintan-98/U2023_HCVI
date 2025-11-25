/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/* Copyright (c) National Instruments 1994. All Rights Reserved.          */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/


     /* Panels and Controls: */

#define  INFORMATIO                      1
#define  INFORMATIO_YOUCANADDCONTROLSBYAD 2

#define  PANEL1                          2
#define  PANEL1_SLIDE                    2
#define  PANEL1_QUIT                     3       /* callback function: QuitCallback */
#define  PANEL1_SWITCH                   4

#define  PANEL2                          3
#define  PANEL2_SELECTSERVER             2       /* callback function: SelectServerCallback */
#define  PANEL2_DISPLAYNAME              3
#define  PANEL2_CONNECT                  4       /* callback function: ConnectCallback */
#define  PANEL2_INDICATOR                5
#define  PANEL2_QUIT                     6       /* callback function: QuitCallback */
#define  PANEL2_CONTROLSTATUS            7
#define  PANEL2_SERVERSTATUS             8
#define  PANEL2_LED                      9
#define  PANEL2_XSERVERCONNECTION        10
#define  PANEL2_DECORATION               11
#define  PANEL2_DECORATION_2             12
#define  PANEL2_REMOTECONTROL            13


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */

int  ConnectCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  QuitCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  SelectServerCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);

