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
#define  PANEL_ITEMDOUBLE                2       /* callback function: ChangeItemValueCallback */
#define  PANEL_ITEMINTEGER               3       /* callback function: ChangeItemValueCallback */
#define  PANEL_TOTALITEMS                4
#define  PANEL_ITEMSTRING                5       /* callback function: ChangeItemValueCallback */
#define  PANEL_DISPLAYITEM               6       /* callback function: ChangeItemCallback */
#define  PANEL_ADDITEM                   7       /* callback function: NewItemCallback */
#define  PANEL_DELETEITEM                8       /* callback function: DeleteItemCallback */
#define  PANEL_HELP                      9       /* callback function: HelpCallback */
#define  PANEL_QUIT                      10      /* callback function: QuitCallback */
#define  PANEL_DECORATION                11
#define  PANEL_TEXTMSG                   12


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK ChangeItemCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ChangeItemValueCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK DeleteItemCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK HelpCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK NewItemCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK QuitCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
