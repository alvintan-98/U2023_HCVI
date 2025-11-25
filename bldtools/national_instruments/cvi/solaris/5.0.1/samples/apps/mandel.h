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

#define  PNL                             1
#define  PNL_PLOT                        2       /* callback function: plotcb */
#define  PNL_QUIT                        3       /* callback function: quitcb */
#define  PNL_UNDO                        4       /* callback function: undocb */
#define  PNL_INTCOLOR                    5       /* callback function: Interpcolor_cb */
#define  PNL_INTPIXEL                    6       /* callback function: InterpPixels_cb */
#define  PNL_MAXIT                       7
#define  PNL_STATUS                      8
#define  PNL_CURX1                       9
#define  PNL_CURY1                       10
#define  PNL_CURX2                       11
#define  PNL_CURY2                       12
#define  PNL_XMIN                        13      /* callback function: RangeChange */
#define  PNL_XMAX                        14      /* callback function: RangeChange */
#define  PNL_YMIN                        15      /* callback function: RangeChange */
#define  PNL_YMAX                        16      /* callback function: RangeChange */
#define  PNL_APPLY                       17      /* callback function: ApplySettingCallback */
#define  PNL_SAVE                        18      /* callback function: SaveSettingsCallback */
#define  PNL_DELETE                      19      /* callback function: DeleteSettingCallback */
#define  PNL_SAVEDSETTINGSLIST           20      /* callback function: ApplySettingCallback */
#define  PNL_GRAPH                       21      /* callback function: MoveCursor */
#define  PNL_DECORATION_6                22
#define  PNL_TEXTMSG_5                   23
#define  PNL_DECORATION_2                24
#define  PNL_DECORATION_5                25
#define  PNL_TEXTMSG_4                   26
#define  PNL_TEXTMSG_3                   27
#define  PNL_DECORATION_3                28
#define  PNL_DECORATION_4                29
#define  PNL_TEXTMSG_2                   30
#define  PNL_TEXTMSG                     31


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK ApplySettingCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK DeleteSettingCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Interpcolor_cb(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK InterpPixels_cb(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MoveCursor(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK plotcb(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK quitcb(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK RangeChange(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SaveSettingsCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK undocb(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
