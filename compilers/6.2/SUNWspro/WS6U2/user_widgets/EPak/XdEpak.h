/*
** X-Designer,
** Imperial Software Technology (IST),
** Berkshire House,
** 252 Kings Road,
** Reading, 
** Berkshire,
** United Kingdom RG1 4HP.
**
** Telephone: +44 189 587055
** Fax:       +44 189 589005
** Email:     support@ist.co.uk
*/

/*
** sccsid = "@(#)XdEpak.h	1.6" -- 98/05/26
*/

#ifndef   _XD_EPAK_MAP_H
#define   _XD_EPAK_MAP_H

/*
** The following are bugs in 3.0 patched up
**
** Anything marked UNSUPPORTED is to allow compilation against EPak 2.5
** These resources are marked invisible in EPak30to25.xdc, and are missing
** from EPak25.xdc
**
** This file is #included LAST in EPak_config/code.c so they will already
** have a definition if loaded against 3.2 headers.
**
** Other resources not so marked are bugs - the widget supports them
** but the header does not define a definition.
*/

/*
** For all you out there with the Beta, this is not defined for the EPak Outline widget
*/
#ifndef   XmNconnectNodes
#define   XmNconnectNodes                "connectNodes"
#endif /* XmNconnectNodes */

/*
** Not defined, but implemented, for the Paned Widget Class
*/

#ifndef   XmNisAPane
#define   XmNisAPane                     "isAPane"
#endif /* XmNisAPane */

/* 
** Mapping 3.0 onto 2.5 we need to remap the following Resources and Types
**
** NB: All these resources are marked invisible in xdconfig
*/

/*
** New in CombinationBox and I18List 3.0
*/

#ifndef   XmNnewVisualStyle
#define   XmNnewVisualStyle             "UNSUPPORTED: XmNnewVisualStyle"
#endif /* XmNnewVisualStyle */

/*
** New in Extended18List 3.0
*/

#ifndef   XmNitemFoundCallback
#define   XmNitemFoundCallback          "UNSUPPORTED: XmNitemFoundCallback"
#endif /* XmNitemFoundCallback */

#ifndef   XmNitemNotFoundCallback
#define   XmNitemNotFoundCallback       "UNSUPPORTED: XmNitemNotFoundCallback"
#endif /* XmNitemNotFoundCallback */


/*
** New in Hierarchy 3.0
*/

#ifndef   XmNnodeCloseFolderPixmap
#define   XmNnodeCloseFolderPixmap      "UNSUPPORTED: XmNnodeCloseFolderPixmap"
#endif /* XmNnodeCloseFolderPixmap */

#ifndef   XmNnodeOpenFolderPixmap
#define   XmNnodeOpenFolderPixmap       "UNSUPPORTED: XmNnodeOpenFolderPixmap"
#endif /* XmNnodeOpenFolderPixmap */

#ifndef   XmNnodeStateBeginEndCallback
#define   XmNnodeStateBeginEndCallback  "UNSUPPORTED: XmNnodeStateBeginEndCallback"
#endif /* XmNnodeStateBeginEndCallback */

/*
** New in Outline 3.0
*/

#ifndef   XmNconnectNodes
#define   XmNconnectNodes               "UNSUPPORTED: XmNconnectNodes"
#endif /* XmNconnectNodes */

#ifndef   XmNconstrainWidth
#define   XmNconstrainWidth             "UNSUPPORTED: XmNconstrainWidth"
#endif /* XmNconstrainWidth */

/*
** New in Tree 3.0
*/

#ifndef   XmNcompressStyle
#define   XmNcompressStyle              "UNSUPPORTED: XmNcompressStyle"
#endif /* XmNcompressStyle */

#ifndef   XmNhorizontalDelta
#define   XmNhorizontalDelta            "UNSUPPORTED: XmNhorizontalDelta"
#endif /* XmNhorizontalDelta */

#ifndef   XmNlineBackgroundColor
#define   XmNlineBackgroundColor        "UNSUPPORTED: XmNlineBackgroundColor"
#endif /* XmNlineBackgroundColor */

#ifndef   XmNlineStyle
#define   XmNlineStyle                  "UNSUPPORTED: XmNlineStyle"
#endif /* XmNlineStyle */

#ifndef   XmNverticalDelta
#define   XmNverticalDelta              "UNSUPPORTED: XmNverticalDelta"
#endif /* XmNverticalDelta */

/*
** New Widget: Column 3.0 - the following resources are invisible, as is the widget
*/

#ifndef   XmNdefaultEntryLabelAlignment
#define   XmNdefaultEntryLabelAlignment "UNSUPPORTED: XmNdefaultEntryLabelAlignment"
#endif /* XmNdefaultEntryLabelAlignment */

#ifndef   XmNdefaultEntryLabelFontList
#define   XmNdefaultEntryLabelFontList  "UNSUPPORTED: XmNdefaultEntryLabelFontList"
#endif /* XmNdefaultEntryLabelFontList */

#ifndef   XmNdefaultFillStyle
#define   XmNdefaultFillStyle           "UNSUPPORTED: XmNdefaultFillStyle"
#endif /* XmNdefaultFillStyle */

#ifndef   XmNdistribution
#define   XmNdistribution               "UNSUPPORTED: XmNdistribution"
#endif /* XmNdistribution */
 
#ifndef   XmNentryLabelAlignment
#define   XmNentryLabelAlignment        "UNSUPPORTED: XmNentryLabelAlignment"
#endif /* XmNentryLabelAlignment */

#ifndef   XmNentryLabelFontList
#define   XmNentryLabelFontList         "UNSUPPORTED: XmNentryLabelFontList"
#endif /* XmNentryLabelFontList */

#ifndef   XmNentryLabelPixmap
#define   XmNentryLabelPixmap           "UNSUPPORTED: XmNentryLabelPixmap"
#endif /* XmNentryLabelPixmap */
 
#ifndef   XmNentryLabelType
#define   XmNentryLabelType             "UNSUPPORTED: XmNentryLabelType"
#endif /* XmNentryLabelType */

#ifndef   XmNfillStyle
#define   XmNfillStyle                  "UNSUPPORTED: XmNfillStyle"
#endif /* XmNfillStyle */

#ifndef   XmNitemSpacing
#define   XmNitemSpacing                "UNSUPPORTED: XmNitemSpacing"
#endif /* XmNitemSpacing */
 
#ifndef   XmNlabelSpacing
#define   XmNlabelSpacing               "UNSUPPORTED: XmNlabelSpacing"
#endif /* XmNlabelSpacing */
 
#ifndef   XmNshowEntryLabel
#define   XmNshowEntryLabel             "UNSUPPORTED: XmNshowEntryLabel"
#endif /* XmNshowEntryLabel */

#ifndef   XmNstretchable
#define   XmNstretchable                "UNSUPPORTED: XmNstretchable"
#endif /* XmNstretchable */

/*
** New Widget: DataField 3.0 - the following resources are invisible, as is the widget
*/

#ifndef   XmNautoFill
#define   XmNautoFill                   "UNSUPPORTED: XmNautoFill"
#endif /* XmNautoFill */

#ifndef   XmNpicture
#define   XmNpicture                    "UNSUPPORTED: XmNpicture"
#endif /* XmNpicture */

#ifndef   XmNpictureErrorCallback
#define   XmNpictureErrorCallback       "UNSUPPORTED: XmNpictureErrorCallback"
#endif /* XmNpictureErrorCallback */

#ifndef   XmNvalidateCallback
#define   XmNvalidateCallback           "UNSUPPORTED: XmNvalidateCallback"
#endif /* XmNvalidateCallback */

/*
** Strictly a bug: Xi/Xdt.h defines XdtALIGNMENT_BEGINNING as XiALIGNMENT_BEGINNING,
** but doesnt define XiALIGNMENT_BEGINNING...
*/

#ifndef   XmRXiOrientation
#define   XmRXiOrientation               "UNSUPPORTED: XmRXiOrientation"
#endif /* XmRXiOrientation */

#ifndef   XiALIGNMENT_BEGINNING
#define   XiALIGNMENT_BEGINNING          XmALIGNMENT_BEGINNING
#define   XiALIGNMENT_CENTER             XmALIGNMENT_CENTER
#define   XiALIGNMENT_END                XmALIGNMENT_END
#endif /* XiALIGNMENT_BEGINNING */


#ifndef   XmRXiCompressStyle
#define   XmRXiCompressStyle             "UNSUPPORTED: XmRXiCompressStyle"
#endif /* XmRXiCompressStyle */

#ifndef   XiTreeCompressLeaves
#define   XiTreeCompressNone             0
#define   XiTreeCompressLeaves           1
#define   XiTreeCompressAll              2
#endif /* XiTreeCompressLeaves */

#ifndef   XmRDistribution
#define   XmRDistribution                "UNSUPPORTED: XmRDistribution"
#endif /* XmRDistribution */

#ifndef   XiDISTRIBUTE_TIGHT
#define   XiDISTRIBUTE_TIGHT             0
#define   XiDISTRIBUTE_SPREAD            1
#endif /* XiDISTRIBUTE_TIGHT */

#ifndef   XmRFillStyle
#define   XmRFillStyle                   "UNSUPPORTED: XmRFillStyle"
#endif /* XmRFillStyle */

#ifndef   XiFILL_UNSPECIFIED
#define   XiFILL_UNSPECIFIED             0
#define   XiFILL_FLUSH                   1
#define   XiFILL_RAGGED                  2
#endif /* XiFILL_UNSPECIFIED */

#ifndef   XmRXiLineStyle
#define   XmRXiLineStyle                 "UNSUPPORTED: XmRXiLineStyle"
#endif /* XmRXiLineStyle */

/*
** Not defined, but implemented, for the Paned Widget Class
*/
  
#ifndef   XmNisAPane
#define   XmNisAPane                     "isAPane"
#endif /* XmNisAPane */

#endif /* _XD_EPAK_MAP_H */
