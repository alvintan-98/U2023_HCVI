#ifndef   _XD_INT_MAP_H
#define   _XD_INT_MAP_H

/*
** Private Resources that require fake definitions to hide
*/

#ifndef   XmNme
#define   XmNme                        "me"
#endif /* XmNme */

#ifndef   XmNfreeze
#define   XmNfreeze                    "freeze"
#endif /* XmNfreeze */

#ifndef   XmNinternalDataList
#define   XmNinternalDataList          "internalDataList"
#endif /* XmNinternalDataList */

#ifndef   XmNseriesInfo
#define   XmNseriesInfo                "seriesInfo"
#endif /* XmNseriesInfo */

#ifndef   XmNmainTable
#define   XmNmainTable                 "mainTable"
#endif /* XmNmainTable */

#ifndef   XmNwhichTable
#define   XmNwhichTable                "whichTable"
#endif /* XmNwhichTable */

#ifndef   XmNplotGarbage
#define   XmNplotGarbage               "plotGarbage"
#endif /* XmNplotGarbage */

/*
** Polyline Object uses XmNendPoints defined in AxisObject.h
** Pick the wrong set of families, and it wont compile. Unless...
*/

#ifndef   XmNendPoints
#define   XmNendPoints                 "endPoints"
#endif /* XmNendPoints */

/*
** Representation Types that have no macro definition
*/

#ifndef   XmRAxisAnnotationPlacement
#define   XmRAxisAnnotationPlacement   "AxisAnnotationPlacement"
#endif /* XmRAxisAnnotationPlacement */

#ifndef   XmRTickPlacement
#define   XmRTickPlacement             "tickPlacement"
#endif /* XmRTickPlacement */

/* 
** Version Changes
*/

#ifndef   XmNlegendHeight
#define   XmNlegendHeight              "legendHeight"
#endif /* XmNlegendHeight */

#ifndef   XmNlegendWidth
#define   XmNlegendWidth               "legendWidth"
#endif /* XmNlegendWidth */

/*
** INT/ICS EPak differences
*/

#ifndef   XmNdrawHookCallback
#define   XmNdrawHookCallback            "drawHookCallback"
#endif /* XmNdrawHookCallback */

#ifndef   XmNpickHookCallback
#define   XmNpickHookCallback            "pickHookCallback"
#endif /* XmNpickHookCallback */

#ifndef   XmNselectHookCallback
#define   XmNselectHookCallback          "selectHookCallback"
#endif /* XmNselectHookCallback */

#ifndef   XmNsortTransparent
#define   XmNsortTransparent             "sortTransparant"
#endif /* XmNsortTransparent */

#ifndef   XmNdoubleClickCallbackEnabled
#define   XmNdoubleClickCallbackEnabled  "doubleClickCallbackEnabled"
#endif /* XmNdoubleClickCallbackEnabled */

#ifndef   XmNselectionColorReverse
#define   XmNselectionColorReverse       "selectionColorReverse"
#endif /* XmNselectionColorReverse */

#endif /* _XD_INT_MAP_H */
