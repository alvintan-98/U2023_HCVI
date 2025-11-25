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

#define  PANEL                           1
#define  PANEL_R                         2
#define  PANEL_X                         3
#define  PANEL_R_2                       4
#define  PANEL_X_2                       5
#define  PANEL_LSTUB                     6       /* callback function: Stub */
#define  PANEL_PSTUB                     7       /* callback function: Stub */
#define  PANEL_ZC                        8
#define  PANEL_XC                        9
#define  PANEL_HELP                      10      /* callback function: Help */
#define  PANEL_QUIT                      11      /* callback function: Quit */
#define  PANEL_COEFR                     12
#define  PANEL_COEFI                     13
#define  PANEL_GRAPH                     14
#define  PANEL_TEXTMSG                   15
#define  PANEL_DECORATION                16
#define  PANEL_TEXTMSG_4                 17
#define  PANEL_DECOR_ADMITTANCE          18
#define  PANEL_DECOR_IMPEDANCE           19
#define  PANEL_DECOR_REFLECTION          20
#define  PANEL_DECOR_CURRENT             21
#define  PANEL_DECORATION_2              22
#define  PANEL_DECORATION_3              23
#define  PANEL_TEXTMSG_3                 24
#define  PANEL_DECORATION_4              25
#define  PANEL_TEXTMSG_5                 26
#define  PANEL_TEXTMSG_2                 27
#define  PANEL_DECORATION_5              28


     /* Menu Bars, Menus, and Menu Items: */

#define  MENU                            1
#define  MENU_ABACCUS                    2
#define  MENU_ABACCUS_ZOOM_IN            3       /* callback function: Zoom_In */
#define  MENU_ABACCUS_ZOOMOUT            4       /* callback function: Zoom_Out */


     /* Callback Prototypes: */ 

int  CVICALLBACK Help(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Quit(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Stub(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK Zoom_In(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK Zoom_Out(int menubar, int menuItem, void *callbackData, int panel);


#ifdef __cplusplus
    }
#endif
