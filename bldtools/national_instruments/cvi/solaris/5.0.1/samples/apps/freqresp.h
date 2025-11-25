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

#define  PANEL                           1
#define  PANEL_GRAPH                     2
#define  PANEL_CURVEFIT                  3       /* callback function: CurveFit */
#define  PANEL_QUIT                      4       /* callback function: Shutdown */
#define  PANEL_RUN                       5       /* callback function: RunTest */
#define  PANEL_CURRENT                   6
#define  PANEL_STOPFREQ                  7
#define  PANEL_STARTFREQ                 8
#define  PANEL_STEPS                     9
#define  PANEL_TESTPARAMETERS            10
#define  PANEL_DECORATION_2              11
#define  PANEL_DECORATION                12


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK CurveFit(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK RunTest(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Shutdown(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
