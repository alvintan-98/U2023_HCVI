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
#define  PANEL_FILENAME                  2
#define  PANEL_FILENAME_BROWSE           3       /* callback function: FilenameBrowse */
#define  PANEL_TOTAL_SECTIONS            4
#define  PANEL_SECTION                   5       /* callback function: ChangeCurrentSection */
#define  PANEL_NEW_SECTION               6       /* callback function: NewSection */
#define  PANEL_DELETE_SECTION            7       /* callback function: DeleteSection */
#define  PANEL_SECTION_NAME              8       /* callback function: ChangeSectionName */
#define  PANEL_TOTAL_ITEMS               9
#define  PANEL_ITEM                      10      /* callback function: ChangeCurrentItem */
#define  PANEL_NEW_ITEM                  11      /* callback function: NewItem */
#define  PANEL_DELETE_ITEM               12      /* callback function: DeleteItem */
#define  PANEL_ITEM_NAME                 13      /* callback function: ChangeItemName */
#define  PANEL_ITEM_TYPE                 14      /* callback function: ChangeItemType */
#define  PANEL_ITEM_VALUE_NUMERIC        15      /* callback function: ChangeItemValue */
#define  PANEL_ITEM_VALUE_STRING         16      /* callback function: ChangeItemValue */
#define  PANEL_HELP                      17      /* callback function: HelpCallback */
#define  PANEL_QUIT                      18      /* callback function: QuitCallback */
#define  PANEL_DECORATION                19
#define  PANEL_DECORATION_2              20
#define  PANEL_TEXTMSG_VALUE             21


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK ChangeCurrentItem(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ChangeCurrentSection(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ChangeItemName(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ChangeItemType(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ChangeItemValue(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ChangeSectionName(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK DeleteItem(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK DeleteSection(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK FilenameBrowse(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK HelpCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK NewItem(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK NewSection(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK QuitCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
