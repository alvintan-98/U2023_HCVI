/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/* Copyright (c) National Instruments 1994. All Rights Reserved.          */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/


     /* Panels and Controls: */

#define  CLIENT                          1
#define  CLIENT_SELECTSERVER             2       /* callback function: SelectServerCallback */
#define  CLIENT_DISPLAYNAME              3
#define  CLIENT_CONNECT                  4       /* callback function: ConnectCallback */
#define  CLIENT_INDICATOR                5
#define  CLIENT_QUIT                     6       /* callback function: QuitCallback */
#define  CLIENT_CONTROLSTATUS            7
#define  CLIENT_SERVERSTATUS             8
#define  CLIENT_LED                      9
#define  CLIENT_HELP                     10      /* callback function: HelpCallback */
#define  CLIENT_XSERVERCONNECTION        11
#define  CLIENT_DECORATION               12
#define  CLIENT_DECORATION_2             13
#define  CLIENT_REMOTECONTROL            14

#define  INFORMATIO                      2
#define  INFORMATIO_YOUCANADDCONTROLSBYAD 2

#define  SERVER                          3
#define  SERVER_SLIDE                    2
#define  SERVER_SWITCH                   3
#define  SERVER_HELP                     4       /* callback function: HelpCallback */
#define  SERVER_QUIT                     5       /* callback function: QuitCallback */
#define  SERVER_DECORATION               6
#define  SERVER_CONTROLS                 7


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */

int  ConnectCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  HelpCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  QuitCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  SelectServerCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);

