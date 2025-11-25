/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This software is the confidential and proprietary information of KL
* Group, Inc. ("Confidential Information").  You shall not disclose such
* Confidential Information and shall use it only in accordance with the
* terms of the license agreement you entered into with KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

/** \file Xrt3d.h
 * This is the main public header for the XRT/3d widget..
 * \version 3.5
 * \date 00/05/26
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#ifndef _XtXrt3d_h
#define _XtXrt3d_h

#include <stdio.h>			/* for FILE definition */
#include <Xm/Xm.h>
#include "xrt3dcom.h"

#if defined(INTRINSICS_XRT) && defined(NDEBUG)
static char	sccsid_h1[] = "@(#)Xrt3d.h	3.5 00/05/26 KL Group Inc.";
#endif

/*
 *
 *  Resource names, in alphabetical order
 *
*/

#define XtNxrt3dAxisStrokeFont				"xrt3dAxisStrokeFont"
#define XtNxrt3dAxisStrokeSize				"xrt3dAxisStrokeSize"
#define XtNxrt3dAxisTitleStrokeFont			"xrt3dAxisTitleStrokeFont"
#define XtNxrt3dAxisTitleStrokeSize			"xrt3dAxisTitleStrokeSize"
#define XtNxrt3dBackgroundColor				"xrt3dBackgroundColor"
#define XtNxrt3dBorder   					"xrt3dBorder"
#define XtNxrt3dColorFunc   				"xrt3dColorFunc"
#define XtNxrt3dContourStyles				"xrt3dContourStyles"
#define XtNxrt3dDataAreaBackgroundColor		"xrt3dDataAreaBackgroundColor"
#define XtNxrt3dDataStyles					"xrt3dDataStyles"
#define XtNxrt3dDataStylesUseDefault		"xrt3dDataStylesUseDefault"
#define XtNxrt3dDebug						"xrt3dDebug"
#define XtNxrt3dDistnMethod					"xrt3dDistnMethod"
#define XtNxrt3dDistnTable					"xrt3dDistnTable"
#define XtNxrt3dDoubleBuffer				"xrt3dDoubleBuffer"
#define XtNxrt3dDrawContours				"xrt3dDrawContours"
#define XtNxrt3dDrawDropLines				"xrt3dDrawDropLines"
#define XtNxrt3dDrawHiddenLines				"xrt3dDrawHiddenLines"
#define XtNxrt3dDrawMesh					"xrt3dDrawMesh"
#define XtNxrt3dDrawShaded					"xrt3dDrawShaded"
#define XtNxrt3dDrawZones					"xrt3dDrawZones"
#define XtNxrt3dExposeCallback				"xrt3dExposeCallback"
#define XtNxrt3dFooterAdjust				"xrt3dFooterAdjust"
#define XtNxrt3dFooterBackgroundColor		"xrt3dFooterBackgroundColor"
#define XtNxrt3dFooterBorder				"xrt3dFooterBorder"
#define XtNxrt3dFooterBorderWidth			"xrt3dFooterBorderWidth"
#define XtNxrt3dFooterFont					"xrt3dFooterFont"
#define XtNxrt3dFooterForegroundColor		"xrt3dFooterForegroundColor"
#define XtNxrt3dFooterHeight				"xrt3dFooterHeight"
#define XtNxrt3dFooterImage					"xrt3dFooterImage"
#define XtNxrt3dFooterImageLayout			"xrt3dFooterImageLayout"
#define XtNxrt3dFooterImageMinimumSize		"xrt3dFooterImageMinimumSize"
#define XtNxrt3dFooterStrings				"xrt3dFooterStrings"
#define XtNxrt3dFooterWidth					"xrt3dFooterWidth"
#define XtNxrt3dFooterX						"xrt3dFooterX"
#define XtNxrt3dFooterXUseDefault			"xrt3dFooterXUseDefault"
#define XtNxrt3dFooterY						"xrt3dFooterY"
#define XtNxrt3dFooterYUseDefault			"xrt3dFooterYUseDefault"
#define XtNxrt3dForegroundColor				"xrt3dForegroundColor"
#define XtNxrt3dGraphBackgroundColor		"xrt3dGraphBackgroundColor"
#define XtNxrt3dGraphBorder					"xrt3dGraphBorder"
#define XtNxrt3dGraphBorderWidth			"xrt3dGraphBorderWidth"
#define XtNxrt3dGraphForegroundColor		"xrt3dGraphForegroundColor"
#define XtNxrt3dGraphHeight					"xrt3dGraphHeight"
#define XtNxrt3dGraphHeightUseDefault		"xrt3dGraphHeightUseDefault"
#define XtNxrt3dGraphImage					"xrt3dGraphImage"
#define XtNxrt3dGraphImageLayout			"xrt3dGraphImageLayout"
#define XtNxrt3dGraphWidth					"xrt3dGraphWidth"
#define XtNxrt3dGraphWidthUseDefault		"xrt3dGraphWidthUseDefault"
#define XtNxrt3dGraphX						"xrt3dGraphX"
#define XtNxrt3dGraphXUseDefault			"xrt3dGraphXUseDefault"
#define XtNxrt3dGraphY						"xrt3dGraphY"
#define XtNxrt3dGraphYUseDefault			"xrt3dGraphYUseDefault"
#define XtNxrt3dHeaderAdjust				"xrt3dHeaderAdjust"
#define XtNxrt3dHeaderBackgroundColor		"xrt3dHeaderBackgroundColor"
#define XtNxrt3dHeaderBorder				"xrt3dHeaderBorder"
#define XtNxrt3dHeaderBorderWidth			"xrt3dHeaderBorderWidth"
#define XtNxrt3dHeaderFont					"xrt3dHeaderFont"
#define XtNxrt3dHeaderForegroundColor		"xrt3dHeaderForegroundColor"
#define XtNxrt3dHeaderHeight				"xrt3dHeaderHeight"
#define XtNxrt3dHeaderImage					"xrt3dHeaderImage"
#define XtNxrt3dHeaderImageLayout			"xrt3dHeaderImageLayout"
#define XtNxrt3dHeaderImageMinimumSize		"xrt3dHeaderImageMinimumSize"
#define XtNxrt3dHeaderStrings				"xrt3dHeaderStrings"
#define XtNxrt3dHeaderWidth					"xrt3dHeaderWidth"
#define XtNxrt3dHeaderX						"xrt3dHeaderX"
#define XtNxrt3dHeaderXUseDefault			"xrt3dHeaderXUseDefault"
#define XtNxrt3dHeaderY						"xrt3dHeaderY"
#define XtNxrt3dHeaderYUseDefault			"xrt3dHeaderYUseDefault"
#define XtNxrt3dImage						"xrt3dImage"
#define XtNxrt3dImageLayout					"xrt3dImageLayout"
#define XtNxrt3dLegendAnchor				"xrt3dLegendAnchor"
#define XtNxrt3dLegendBackgroundColor		"xrt3dLegendBackgroundColor"
#define XtNxrt3dLegendBorder				"xrt3dLegendBorder"
#define XtNxrt3dLegendBorderWidth			"xrt3dLegendBorderWidth"
#define XtNxrt3dLegendDistnRange            "xrt3dLegendDistnRange"
#define XtNxrt3dLegendFont					"xrt3dLegendFont"
#define XtNxrt3dLegendForegroundColor		"xrt3dLegendForegroundColor"
#define XtNxrt3dLegendHeight				"xrt3dLegendHeight"
#define XtNxrt3dLegendImage					"xrt3dLegendImage"
#define XtNxrt3dLegendImageLayout			"xrt3dLegendImageLayout"
#define XtNxrt3dLegendLabelFilter			"xrt3dLegendLabelFilter"
#define XtNxrt3dLegendLabelFunc				"xrt3dLegendLabelFunc"
#define XtNxrt3dLegendOrientation			"xrt3dLegendOrientation"
#define XtNxrt3dLegendShow					"xrt3dLegendShow"
#define XtNxrt3dLegendStrings				"xrt3dLegendStrings"
#define XtNxrt3dLegendStyle					"xrt3dLegendStyle"
#define XtNxrt3dLegendTitle					"xrt3dLegendTitle"
#define XtNxrt3dLegendWidth					"xrt3dLegendWidth"
#define XtNxrt3dLegendX						"xrt3dLegendX"
#define XtNxrt3dLegendXUseDefault			"xrt3dLegendXUseDefault"
#define XtNxrt3dLegendY						"xrt3dLegendY"
#define XtNxrt3dLegendYUseDefault			"xrt3dLegendYUseDefault"
#define XtNxrt3dMapCallback					"xrt3dMapCallback"
#define XtNxrt3dMeshBottomColor				"xrt3dMeshBottomColor"
#define XtNxrt3dMeshTopColor				"xrt3dMeshTopColor"
#define XtNxrt3dModifyCallback				"xrt3dModifyCallback"
#define XtNxrt3dNumDistnLevels				"xrt3dNumDistnLevels"
#define XtNxrt3dPerspectiveDepth			"xrt3dPerspectiveDepth"
#define XtNxrt3dPickCallback				"xrt3dPickCallback"
#define XtNxrt3dPreviewMethod				"xrt3dPreviewMethod"
#define XtNxrt3dProjectZMax					"xrt3dProjectZMax"
#define XtNxrt3dProjectZMin					"xrt3dProjectZMin"
#define XtNxrt3dRepaint						"xrt3dRepaint"
#define XtNxrt3dResizeCallback				"xrt3dResizeCallback"
#define XtNxrt3dRotateCallback				"xrt3dRotateCallback"
#define XtNxrt3dSolidSurface				"xrt3dSolidSurface"
#define XtNxrt3dSurfaceBottomColor			"xrt3dSurfaceBottomColor"
#define XtNxrt3dSurfaceData					"xrt3dSurfaceData"
#define XtNxrt3dSurfaceTopColor				"xrt3dSurfaceTopColor"
#define XtNxrt3dTextList					"xrt3dTextList"
#define XtNxrt3dTransformCallback			"xrt3dTransformCallback"
#define XtNxrt3dType						"xrt3dType"
#define XtNxrt3dViewNormalized				"xrt3dViewNormalized"
#define XtNxrt3dViewScale					"xrt3dViewScale"
#define XtNxrt3dViewXTranslate				"xrt3dViewXTranslate"
#define XtNxrt3dViewYTranslate				"xrt3dViewYTranslate"
#define XtNxrt3dXAnnoMethod					"xrt3dXAnnoMethod"
#define XtNxrt3dXAxisShow					"xrt3dXAxisShow"
#define XtNxrt3dXAxisTitle					"xrt3dXAxisTitle"
#define XtNxrt3dXBarFormat					"xrt3dXBarFormat"
#define XtNxrt3dXBarSpacing					"xrt3dXBarSpacing"
#define XtNxrt3dXDataLabels					"xrt3dXDataLabels"
#define XtNxrt3dXGridLines					"xrt3dXGridLines"
#define XtNxrt3dXGridLineStyle              "xrt3dXGridLineStyle"
#define XtNxrt3dXGridLineStyleUseDefault    "xrt3dXGridLineStyleUseDefault"
#define XtNxrt3dXMax						"xrt3dXMax"
#define XtNxrt3dXMaxUseDefault				"xrt3dXMaxUseDefault"
#define XtNxrt3dXMeshFilter					"xrt3dXMeshFilter"
#define XtNxrt3dXMeshShow					"xrt3dXMeshShow"
#define XtNxrt3dXMin						"xrt3dXMin"
#define XtNxrt3dXMinUseDefault				"xrt3dXMinUseDefault"
#define XtNxrt3dXRotation					"xrt3dXRotation"
#define XtNxrt3dXScale						"xrt3dXScale"
#define XtNxrt3dXValueLabels				"xrt3dXValueLabels"
#define XtNxrt3dXYColors					"xrt3dXYColors"
#define XtNxrt3dYAnnoMethod					"xrt3dYAnnoMethod"
#define XtNxrt3dYAxisShow					"xrt3dYAxisShow"
#define XtNxrt3dYAxisTitle					"xrt3dYAxisTitle"
#define XtNxrt3dYBarFormat					"xrt3dYBarFormat"
#define XtNxrt3dYBarSpacing					"xrt3dYBarSpacing"
#define XtNxrt3dYDataLabels					"xrt3dYDataLabels"
#define XtNxrt3dYGridLines					"xrt3dYGridLines"
#define XtNxrt3dYGridLineStyle              "xrt3dYGridLineStyle"
#define XtNxrt3dYGridLineStyleUseDefault    "xrt3dYGridLineStyleUseDefault"
#define XtNxrt3dYMax						"xrt3dYMax"
#define XtNxrt3dYMaxUseDefault				"xrt3dYMaxUseDefault"
#define XtNxrt3dYMeshFilter					"xrt3dYMeshFilter"
#define XtNxrt3dYMeshShow					"xrt3dYMeshShow"
#define XtNxrt3dYMin						"xrt3dYMin"
#define XtNxrt3dYMinUseDefault				"xrt3dYMinUseDefault"
#define XtNxrt3dYRotation					"xrt3dYRotation"
#define XtNxrt3dYScale						"xrt3dYScale"
#define XtNxrt3dYValueLabels				"xrt3dYValueLabels"
#define XtNxrt3dZAnnoMethod					"xrt3dZAnnoMethod"
#define XtNxrt3dZAxisShow					"xrt3dZAxisShow"
#define XtNxrt3dZAxisTitle					"xrt3dZAxisTitle"
#define XtNxrt3dZGridLines					"xrt3dZGridLines"
#define XtNxrt3dZGridLineStyle              "xrt3dZGridLineStyle"
#define XtNxrt3dZGridLineStyleUseDefault    "xrt3dZGridLineStyleUseDefault"
#define XtNxrt3dZMax						"xrt3dZMax"
#define XtNxrt3dZMaxUseDefault				"xrt3dZMaxUseDefault"
#define XtNxrt3dZMin						"xrt3dZMin"
#define XtNxrt3dZMinUseDefault				"xrt3dZMinUseDefault"
#define XtNxrt3dZOrigin						"xrt3dZOrigin"
#define XtNxrt3dZRotation					"xrt3dZRotation"
#define XtNxrt3dZScale						"xrt3dZScale"
#define XtNxrt3dZValueLabels				"xrt3dZValueLabels"
#define XtNxrt3dZoneData					"xrt3dZoneData"
#define XtNxrt3dZoneMethod					"xrt3dZoneMethod"

/*
 *
 *  Class types, in alphabetical order
 *
*/

#define XtCXrt3dAdjust						"Xrt3dAdjust"
#define XtCXrt3dAnchor						"Xrt3dAnchor"
#define XtCXrt3dAnnoMethod					"Xrt3dAnnoMethod"
#define XtCXrt3dAxisBounds					"Xrt3dAxisBounds"
#define XtCXrt3dAxisBoundsUseDefault		"Xrt3dAxisBoundsUseDefault"
#define XtCXrt3dAxisShow					"Xrt3dAxisShow"
#define XtCXrt3dAxisTitle					"Xrt3dAxisTitle"
#define XtCXrt3dBackgroundColor				"Xrt3dBackgroundColor"
#define XtCXrt3dBarFormat					"Xrt3dBarFormat"
#define XtCXrt3dBarSpacing					"Xrt3dBarSpacing"
#define XtCXrt3dBorder						"Xrt3dBorder"
#define XtCXrt3dBorderWidth					"Xrt3dBorderWidth"
#define XtCXrt3dCallback					"Xrt3dCallback"
#define XtCXrt3dColorFunc				    "Xrt3dColorFunc"
#define XtCXrt3dContourStyles				"Xrt3dContourStyles"
#define XtCXrt3dData						"Xrt3dData"
#define XtCXrt3dDataLabels					"Xrt3dDataLabels"
#define XtCXrt3dDataStyles					"Xrt3dDataStyles"
#define XtCXrt3dDataStylesUseDefault		"Xrt3dDataStylesUseDefault"
#define XtCXrt3dDebug						"Xrt3dDebug"
#define XtCXrt3dDimension					"Xrt3dDimension"
#define XtCXrt3dDimensionUseDefault			"Xrt3dDimensionUseDefault"
#define XtCXrt3dDistnMethod					"Xrt3dDistnMethod"
#define XtCXrt3dDistnTable					"Xrt3dDistnTable"
#define XtCXrt3dDoubleBuffer				"Xrt3dDoubleBuffer"
#define XtCXrt3dDrawOption					"Xrt3dDrawOption"
#define XtCXrt3dForegroundColor				"Xrt3dForegroundColor"
#define XtCXrt3dGridLines					"Xrt3dGridLines"
#define XtCXrt3dGridLineStyle				"Xrt3dGridLineStyle"
#define XtCXrt3dGridLineStyleUseDefault		"Xrt3dGridLineStyleUseDefault"
#define XtCXrt3dImage						"Xrt3dImage"
#define XtCXrt3dImageLayout					"Xrt3dImageLayout"
#define XtCXrt3dImageMinimumSize			"Xrt3dImageMinimumSize"
#define XtCXrt3dLegendDistnRange			"Xrt3dDistnRange"
#define XtCXrt3dLegendLabelFilter			"Xrt3dLegendLabelFilter"
#define XtCXrt3dLegendLabelFunc				"Xrt3dLegendLabelFunc"
#define XtCXrt3dLegendStrings				"Xrt3dLegendStrings"
#define XtCXrt3dLegendStyle					"Xrt3dLegendStyle"
#define XtCXrt3dLegendTitle					"Xrt3dLegendTitle"
#define XtCXrt3dNumDistnLevels				"Xrt3dNumDistnLevels"
#define XtCXrt3dMeshFilter					"Xrt3dMeshFilter"
#define XtCXrt3dOrientation					"Xrt3dOrientation"
#define XtCXrt3dPerspectiveDepth			"Xrt3dPerspectiveDepth"
#define XtCXrt3dPosition					"Xrt3dPosition"
#define XtCXrt3dPositionUseDefault			"Xrt3dPositionUseDefault"
#define XtCXrt3dPreviewMethod				"Xrt3dPreviewMethod"
#define XtCXrt3dProject						"Xrt3dProject"
#define XtCXrt3dRepaint						"Xrt3dRepaint"
#define XtCXrt3dRotation					"Xrt3dRotation"
#define XtCXrt3dScale						"Xrt3dScale"
#define XtCXrt3dStrings						"Xrt3dStrings"
#define XtCXrt3dStrokeFont					"Xrt3dStrokeFont"
#define XtCXrt3dStrokeFontSize				"Xrt3dStrokeFontSize"
#define XtCXrt3dTextList					"Xrt3dTextList"
#define XtCXrt3dType						"Xrt3dType"
#define XtCXrt3dValueLabels					"Xrt3dValueLabels"
#define XtCXrt3dViewControl					"Xrt3dViewControl"
#define XtCXrt3dXYColors					"Xrt3dXYColors"
#define XtCXrt3dOrigin						"Xrt3dOrigin"
#define XtCXrt3dZoneMethod					"Xrt3dZoneMethod"

/*
 *
 *  Representation types, in alphabetical order
 *
*/

#define XtRXrt3dAdjust						"Xrt3dAdjust"
#define XtRXrt3dAlign						"Xrt3dAlign"
#define XtRXrt3dAnchor						"Xrt3dAnchor"
#define XtRXrt3dAnnoMethod					"Xrt3dAnnoMethod"
#define XtRXrt3dBarFormat					"Xrt3dBarFormat"
#define XtRXrt3dBorder						"Xrt3dBorder"
#define XtRXrt3dColor						"Xrt3dColor"
#define XtRXrt3dContourStyles				"Xrt3dContourStyles"
#define XtRXrt3dData						"Xrt3dData"
#define XtRXrt3dDataStyles					"Xrt3dDataStyles"
#define XtRXrt3dDistnMethod					"Xrt3dDistnMethod"
#define XtRXrt3dDistnRange			        "Xrt3dDistnRange"
#define XtRXrt3dDistnTable					"Xrt3dDistnTable"
#define XtRXrt3dDouble						"Xrt3dDouble"
#define XtRXrt3dGridLines					"Xrt3dGridLines"
#define XtRXrt3dImage						"Xrt3dImage"
#define XtRXrt3dImageLayout					"Xrt3dImageLayout"
#define XtRXrt3dLegendStyle					"Xrt3dLegendStyle"
#define XtRXrt3dLineStyle				    "Xrt3dLineStyle"
#define XtRXrt3dPreviewMethod				"Xrt3dPreviewMethod"
#define XtRXrt3dProject						"Xrt3dProject"
#define XtRXrt3dString						"Xrt3dString"
#define XtRXrt3dStrings						"Xrt3dStrings"
#define XtRXrt3dStrokeFont					"Xrt3dStrokeFont"
#define XtRXrt3dTextList					"Xrt3dTextList"
#define XtRXrt3dType						"Xrt3dType"
#define XtRXrt3dValueLabels					"Xrt3dValueLabels"
#define XtRXrt3dXYColors					"Xrt3dXYColors"
#define XtRXrt3dZoneMethod					"Xrt3dZoneMethod"

/*
 *	Xrt3d Widget
 */

/**
 * Externally visible definition of the XRT/3d widget class.
 */
externalref WidgetClass xtXrt3dWidgetClass;

typedef struct _XtXrt3dClassRec * XtXrt3dWidgetClass;
typedef struct _XtXrt3dRec      * XtXrt3dWidget;

#ifndef XtIsXrt3d
/**
 * Macro to test if \c w is an XRT/3d widget or is subclassed
 * from an XRT/3d widget.
 */
#define XtIsXrt3d(w) XtIsSubclass(w, xtXrt3dWidgetClass)
#endif /* XtIsXrt3d */

/*=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
 *
 *  Xrt/3d TextObject resources
 *
 *=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
*/

/*  Resource names, in alphabetical order */

#define XtNxrt3dTextAdjust					"xrt3dTextAdjust"
#define XtNxrt3dTextAttachIndexPoint		"xrt3dTextAttachIndexPoint"
#define XtNxrt3dTextAttachIndexSeries		"xrt3dTextAttachIndexSeries"
#define XtNxrt3dTextAttachIndexX			"xrt3dTextAttachIndexX"
#define XtNxrt3dTextAttachIndexY			"xrt3dTextAttachIndexY"
#define XtNxrt3dTextAttachMethod			"xrt3dTextAttachMethod"
#define XtNxrt3dTextAttachPixelX			"xrt3dTextAttachPixelX"
#define XtNxrt3dTextAttachPixelY			"xrt3dTextAttachPixelY"
#define XtNxrt3dTextAttachPointX			"xrt3dTextAttachPointX"
#define XtNxrt3dTextAttachPointY			"xrt3dTextAttachPointY"
#define XtNxrt3dTextAttachPointZ			"xrt3dTextAttachPointZ"
#define XtNxrt3dTextBackgroundColor			"xrt3dTextBackgroundColor"
#define XtNxrt3dTextBorder					"xrt3dTextBorder"
#define XtNxrt3dTextBorderWidth				"xrt3dTextBorderWidth"
#define XtNxrt3dTextFont					"xrt3dTextFont"
#define XtNxrt3dTextImage					"xrt3dTextImage"
#define XtNxrt3dTextImageLayout				"xrt3dTextImageLayout"
#define XtNxrt3dTextImageMinimumSize		"xrt3dTextImageMinimumSize"
#define XtNxrt3dTextForegroundColor			"xrt3dTextForegroundColor"
#define XtNxrt3dTextLineShow				"xrt3dTextLineShow"
#define XtNxrt3dTextOffsetX					"xrt3dTextOffsetX"
#define XtNxrt3dTextOffsetY					"xrt3dTextOffsetY"
#define XtNxrt3dTextPrintFont				"xrt3dTextPrintFont"
#define XtNxrt3dTextPlane					"xrt3dTextPlane"
#define XtNxrt3dTextShow					"xrt3dTextShow"
#define XtNxrt3dTextStrings					"xrt3dTextStrings"
#define XtNxrt3dTextStrokeFont				"xrt3dTextStrokeFont"
#define XtNxrt3dTextStrokeSize				"xrt3dTextStrokeSize"

/*  Class types, in alphabetical order */

#define XtCXrt3dTextAttachIndex				"Xrt3dTextAttachIndex"
#define XtCXrt3dTextAttachMethod			"Xrt3dTextAttachMethod"
#define XtCXrt3dTextAttachPixel				"Xrt3dTextAttachPixel"
#define XtCXrt3dTextAttachPoint				"Xrt3dTextAttachPoint"
#define XtCXrt3dTextDrawOptions				"Xrt3dTextDrawOptions"
#define XtCXrt3dTextPlane					"Xrt3dTextPlane"

/*  Representation types, in alphabetical order */

#define XtRXrt3dAttachMethod				"Xrt3dAttachMethod"
#define XtRXrt3dPlane						"Xrt3dPlane"

/* Xrt3dText Object */
/**
 * Externally visible definition of the XRT/3d text widget class.
 */
externalref WidgetClass xtXrt3dTextObjectClass;

typedef struct _XtXrt3dTextClassRec * XtXrt3dTextObjectClass;
typedef struct _XtXrt3dTextRec      * XtXrt3dTextObject;

#ifndef XtIsXrt3dText
/**
 * Macro to test if \c w is an XRT/3d text widget or is subclassed
 * from an XRT/3d text widget.
 */
#define XtIsXrt3dText(w) XtIsSubclass(w, xtXrt3dTextObjectClass)
#endif /* XtIsXrt3dText */

/*
 *	Xrt3d externs for application accessible functions
*/

#if defined(_NO_PROTO) && !defined(__pyrsoft)

extern Widget					XtCreateXrt3d();
extern Widget					XtCreateXrt3dText();
extern void             		Xrt3dGetValues();
extern void            			Xrt3dSetValues();
extern void             		Xrt3dTextGetValues();
extern void            			Xrt3dTextSetValues();
extern XImage *					Xrt3dGetImage();
extern void						Xrt3dSetNthContourStyle();
extern Xrt3dContourStyle * 		Xrt3dGetNthContourStyle();
extern Xrt3dContourStyle ** 	Xrt3dDupContourStyles();
extern Xrt3dContourStyle ** 	Xrt3dResetContourStyles();
extern Xrt3dContourStyle **		Xrt3dContourStylesFromFile();
extern Xrt3dData *				Xrt3dMakeDataFromFile();
extern Xrt3dData *				Xrt3dMakeGridData();
extern Boolean 					Xrt3dMakePointDataSeries();
Xrt3dData *                     Xrt3dDataContours();
extern Xrt3dData *				Xrt3dDataCopy();
extern Xrt3dData *				Xrt3dDataShaded();
extern void						Xrt3dDataSmooth();
extern int						Xrt3dDataUpdateDataValue();
extern Xrt3dData *				Xrt3dDataWindow();
extern Xrt3dDistnTable *		Xrt3dGetDistnTable();
extern Xrt3dDistnTable * 		Xrt3dDupDistnTable();
extern int						Xrt3dDistnIndex();
extern Xrt3dDistnTable *		Xrt3dDistnTableFromFile();
#ifdef ultrix
extern Xrt3dRegion				Xrt3dMap(Widget, short, short,
										 Xrt3dMapResult *);
extern Xrt3dRegion				Xrt3dPick(Widget, short, short,
										  Xrt3dPickResult *);
#else
extern Xrt3dRegion 				Xrt3dMap();
extern Xrt3dRegion 				Xrt3dPick();
#endif
extern char **					Xrt3dDupStrings();
extern int 						Xrt3dDrawPS();
extern int 						Xrt3dOutputPS();
extern int 						Xrt3dOutputXwd();
extern int 						Xrt3dSaveDataToFile();
extern void 					Xrt3dFreeContourStyles();
extern void 					Xrt3dDestroyData();
extern void 					Xrt3dFreeDistnTable();
extern void 					Xrt3dFreeStrings();
extern void 					Xrt3dUnmap();
extern void 					Xrt3dUnpick();
extern double					Xrt3dComputeZValue();
extern double					Xrt3dZInterpolate();
extern Xrt3dData *				Xrt3dMakeIrGridData();
extern Xrt3dData *				Xrt3dMakePointData();
extern char *					Xrt3dGetNthDataLabel();
extern char *              		Xrt3dGetNthFooterString();
extern char *              		Xrt3dGetNthHeaderString();
extern char *              		Xrt3dGetNthLegendString();
extern Xrt3dValueLabel *		Xrt3dGetValueLabel();
extern void						Xrt3dSetNthDataLabel();
extern void                		Xrt3dSetNthFooterString();
extern void                		Xrt3dSetNthHeaderString();
extern void                		Xrt3dSetNthLegendString();
extern void						Xrt3dSetValueLabel();
extern char *					Xrt3dGetXYColor();
extern void						Xrt3dSetXYColor();
extern void						Xrt3dFreeValueLabels();
extern Xrt3dValueLabel **		Xrt3dDupValueLabels();
extern void						Xrt3dFreeXYColors();
extern Xrt3dXYColor **			Xrt3dDupXYColors();
extern XtArgVal					Xrt3dDoubleToArgVal();
extern double					Xrt3dArgValToDouble();
extern void						Xrt3dSetReverseConverters();
extern int						Xrt3dMrmInitialize();
extern int						Xrt3dDrawCGM();

extern Xrt3dDataStyle **		Xrt3dDupDataStyles();
extern void						Xrt3dFreeDataStyles();
extern Xrt3dDataStyle *			Xrt3dGetNthDataStyle();
extern int              		Xrt3dInsertNthDataStyle();
extern int              		Xrt3dRemoveNthDataStyle();
extern void             		Xrt3dSetNthDataStyle();

extern void	 					Xrt3dSetValues();
extern void						Xrt3dGetValues();
extern void	 					Xrt3dTextSetValues();
extern void						Xrt3dTextGetValues();
extern Boolean             		Xrt3dGetPropString();
extern Boolean             		Xrt3dSetPropString();
extern Boolean             		Xrt3dTextGetPropString();
extern Boolean             		Xrt3dTextSetPropString();
extern void                		Xrt3dFreePropString();
extern unsigned long			Xrt3dSampleColorFunction();
extern Boolean              	Xrt3dEnableImageType();
extern Boolean              	Xrt3dSaveImageAsJpeg();
extern Boolean              	Xrt3dSaveImageAsPng();
extern Boolean              	Xrt3dSaveImageGeneric();
#else /* _NO_PROTO */

#if defined(__cplusplus)
extern "C" {
#endif
/**
 * Standard Motif style function to create an XRT/3d widget.
 * @param parent The parent of the XRT/3d widget to be created
 * @param name The name to give the newly created XRT/3d widget
 * @param arglist List of XrtArgVal resource/value pairs to provide to widget
 *                on creation. This can be NULL
 * @param nargs Number of elements in \c arglist
 * @return The newly created XRT/3d widget or NULL if the widget could not be
 *         created.
 */
extern Widget				XtCreateXrt3d(Widget parent, char *name,
										  ArgList arglist, Cardinal argcount);
extern Widget				XtCreateXrt3dText(Widget parent, char *name,
											  ArgList arglist,
											  Cardinal argcount);
extern void             	Xrt3dGetValues(Widget w, ... );
extern void            		Xrt3dSetValues(Widget w, ... );
extern void             	Xrt3dTextGetValues(Widget w, ... );
extern void            		Xrt3dTextSetValues(Widget w, ... );
extern XImage *				Xrt3dGetImage(Widget);
extern void					Xrt3dSetNthContourStyle(Widget, int,
													Xrt3dContourStyle *,
													int);
extern Xrt3dContourStyle *	Xrt3dGetNthContourStyle(Widget, int, int);
extern Xrt3dContourStyle ** Xrt3dDupContourStyles(Xrt3dContourStyle **);
extern Xrt3dContourStyle ** Xrt3dResetContourStyles(Widget);
extern Xrt3dContourStyle ** Xrt3dContourStylesFromFile(char *, char *);
extern Xrt3dData * 		 	Xrt3dMakeDataFromFile(char *, char *);
extern Xrt3dData *			Xrt3dMakeGridData(int, int, double, double,
											  double, double, double, Boolean);
extern Xrt3dData *          Xrt3dDataContours(Widget, int, int, int);
extern Xrt3dData *			Xrt3dDataCopy(Xrt3dData *);
extern Xrt3dData *			Xrt3dDataShaded(Xrt3dData *, double, double,
											double, double, double);
extern void					Xrt3dDataSmooth(Xrt3dData *, double);
extern int					Xrt3dDataUpdateDataValue(Xrt3dData *, double,
													 double);
extern Xrt3dData *			Xrt3dDataWindow(Xrt3dData *, double, double,
											double, double, int, int,
											Xrt3dInterpMethod);
extern Xrt3dDistnTable *	Xrt3dGetDistnTable(Widget);
extern Xrt3dDistnTable * 	Xrt3dDupDistnTable(Xrt3dDistnTable *);
extern int					Xrt3dDistnIndex(Widget, double);
extern Xrt3dDistnTable *	Xrt3dDistnTableFromFile(char *, char *);

extern Xrt3dRegion			Xrt3dMap(Widget, Position, Position,
									 Xrt3dMapResult *);
extern Xrt3dRegion			Xrt3dPick(Widget, Position, Position,
									  Xrt3dPickResult *);
extern char **				Xrt3dDupStrings(char **);
extern int 					Xrt3dDrawPS(Widget, FILE *, char *, int,
										double, double, double, int,
										double, double, double, double,
										char *, char *, char *,
										int, int, int);
extern int 					Xrt3dOutputPS(Widget, FILE *, int, char *);
extern int 					Xrt3dOutputXwd(Widget, FILE *, char *);
extern int 					Xrt3dSaveDataToFile(Xrt3dData *, char *, char *);
extern void 				Xrt3dFreeContourStyles(Xrt3dContourStyle **);
extern void 				Xrt3dDestroyData(Xrt3dData *, Boolean);
extern void 				Xrt3dFreeDistnTable(Xrt3dDistnTable *);
extern void 				Xrt3dFreeStrings(char **);
extern void 				Xrt3dUnmap(Widget, double, double, double,
									   Xrt3dMapResult *);
extern void 				Xrt3dUnpick(Widget, int, int, Xrt3dPickResult *);
extern double				Xrt3dComputeZValue(Widget, int, int, int, int);
extern double				Xrt3dZInterpolate(Widget, double, double);
extern Xrt3dData *			Xrt3dMakeIrGridData(int, int, double, Boolean);
extern Xrt3dData *			Xrt3dMakePointData(int, int, double, Boolean);
extern Boolean				Xrt3dMakePointDataSeries(Xrt3dPointSeries* series, int npoints);
extern char *				Xrt3dGetNthDataLabel(Widget, Xrt3dAxis, int);
extern char *              	Xrt3dGetNthFooterString(Widget, int);
extern char *              	Xrt3dGetNthHeaderString(Widget, int);
extern char *              	Xrt3dGetNthLegendString(Widget, int);
extern Xrt3dValueLabel *	Xrt3dGetValueLabel(Widget, Xrt3dAxis,
											   Xrt3dValueLabel *);
extern void					Xrt3dSetNthDataLabel(Widget, Xrt3dAxis, int,
												 char *);
extern void                	Xrt3dSetNthFooterString(Widget, int, char *);
extern void                	Xrt3dSetNthHeaderString(Widget, int, char *);
extern void                	Xrt3dSetNthLegendString(Widget, int, char *);
extern void					Xrt3dSetValueLabel(Widget, Xrt3dAxis,
											   Xrt3dValueLabel *);
extern char *				Xrt3dGetXYColor(Widget, int, int);
extern void					Xrt3dSetXYColor(Widget, int, int, char *);
extern void					Xrt3dFreeValueLabels(Xrt3dValueLabel **);
extern Xrt3dValueLabel **	Xrt3dDupValueLabels(Xrt3dValueLabel **);
extern void					Xrt3dFreeXYColors(Xrt3dXYColor **);
extern Xrt3dXYColor **		Xrt3dDupXYColors(Xrt3dXYColor **);
extern XtArgVal				Xrt3dDoubleToArgVal(double);
extern double				Xrt3dArgValToDouble(XtArgVal);
extern void					Xrt3dSetReverseConverters(void);
extern int					Xrt3dMrmInitialize(void);
extern int					Xrt3dDrawCGM(Widget, FILE *, char *, double,
										 Xrt3dStrokeFont, Xrt3dStrokeFont,
										 Xrt3dStrokeFont);

extern Xrt3dDataStyle **	Xrt3dDupDataStyles(Xrt3dDataStyle **dstyles);
extern void					Xrt3dFreeDataStyles(Xrt3dDataStyle **dstyles);
extern Xrt3dDataStyle *		Xrt3dGetNthDataStyle(Widget, int);
extern int              	Xrt3dInsertNthDataStyle(Widget, int,
													Xrt3dDataStyle *);
extern int              	Xrt3dRemoveNthDataStyle(Widget, int);
extern void             	Xrt3dSetNthDataStyle(Widget, int,
												 Xrt3dDataStyle *);

extern void	 				Xrt3dSetValues(Widget w, ... );
extern void					Xrt3dGetValues(Widget w, ... );
extern void	 				Xrt3dTextSetValues(Widget w, ... );
extern void					Xrt3dTextGetValues(Widget w, ... );
extern Boolean             	Xrt3dGetPropString(Widget, Xrt3dProperty, char **);
extern Boolean             	Xrt3dSetPropString(Widget, Xrt3dProperty, char *);
extern Boolean             	Xrt3dTextGetPropString(Widget, Xrt3dProperty,
												   char **);
extern Boolean             	Xrt3dTextSetPropString(Widget, Xrt3dProperty,
												   char *);
extern void                	Xrt3dFreePropString(char *);
extern unsigned long		Xrt3dSampleColorFunction(Display *, int,
													 Colormap, XColor *,
													 Boolean);

extern Boolean              Xrt3dEnableImageType(XtPointer, XtPointer);
extern Boolean              Xrt3dSaveImageAsJpeg(Widget, String, String);
extern Boolean              Xrt3dSaveImageAsPng(Widget, String, String);
extern Boolean              Xrt3dSaveImageGeneric(Widget, int, String, String);
#if defined(__cplusplus)
}
#endif

#endif /* _NO_PROTO */

#endif /* _XtXrt3d_h */
/* DON'T ADD ANYTHING AFTER THIS #endif */
