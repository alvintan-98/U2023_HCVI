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

#ifndef XRTGAUGE_H
#define XRTGAUGE_H

#include <Xm/Xm.h>

/** \file XrtGauge.h
 * This is the main public header for the XRT/gauge library.
 * \version 1.82
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(IMPL_C) && defined(NDEBUG)
static char sccsid_xrt_gauge_h[] = "@(#)XrtGauge.h	1.82	00/03/21	KL Group Inc.";
#endif

/*
 * Version numbers and strings, in case developers need
 * to have any version dependent code.  This scheme allows
 * for 99 revisions, 9 point updates.  Also provide a
 * string, for printing purposes.
 */
#define XRTGA_VERSION     1
#define XRTGA_REVISION    1
#define XRTGA_POINT       0
#define XRTGA_RELEASE     \
            (XRTGA_VERSION * 1000 + XRTGA_REVISION*10 + XRTGA_POINT)
#define XRTGA_RELEASE_STRING "1.1.0"

/*---------------------------------------------------------------------------
 *                                Resource Names
 *-------------------------------------------------------------------------*/
#define XmNxrtGaAllowTransform				"xrtGaAllowTransform"
#define XmNxrtGaAllowWidgetPositioning		"xrtGaAllowWidgetPositioning"
#define XmNxrtGaCircularScaleList			"xrtGaCircularScaleList"
#define XmNxrtGaAlignment					"xrtGaAlignment"
#define XmNxrtGaAlignmentUseDefault 		"xrtGaAlignmentUseDefault"
#define XmNxrtGaAngle						"xrtGaAngle"
#define XmNxrtGaAngleUseDefault				"xrtGaAngleUseDefault"
#define XmNxrtGaAutomatic					"xrtGaAutomatic"
#define XmNxrtGaBorder						"xrtGaBorder"
#define XmNxrtGaBorderWidth					"xrtGaBorderWidth"
#define XmNxrtGaBottomMargin				"xrtGaBottomMargin"
#define XmNxrtGaCalcMode					"xrtGaCalcMode"
#define XmNxrtGaCenterList					"xrtGaCenterList"
#define XmNxrtGaCircularScale				"xrtGaCircularScale"
#define XmNxrtGaColorMixPercentage			"xrtGaColorMixPercentage"
#define XmNxrtGaContinuous					"xrtGaContinuous"
#define XmNxrtGaCounterList					"xrtGaCounterList"
#define XmNxrtGaDebug						"xrtGaDebug"
#define XmNxrtGaDecayRate					"xrtGaDecayRate"
#define XmNxrtGaDecimalPlaces				"xrtGaDecimalPlaces"
#define XmNxrtGaDecimalPosition				"xrtGaDecimalPosition"
#define XmNxrtGaDecimalSize					"xrtGaDecimalSize"
#define XmNxrtGaDigitBackgroundColor		"xrtGaDigitBackgroundColor"
#define XmNxrtGaDigitForegroundColor		"xrtGaDigitForegroundColor"
#define XmNxrtGaDirection					"xrtGaDirection"
#define XmNxrtGaDisplayMode					"xrtGaDisplayMode"
#define XmNxrtGaDoubleBuffer				"xrtGaDoubleBuffer"
#define XmNxrtGaDrawFunc					"xrtGaDrawFunc"
#define XmNxrtGaDrawLabels					"xrtGaDrawLabels"
#define XmNxrtGaExposeCallback				"xrtGaExposeCallback"
#define XmNxrtGaFixedDecimal				"xrtGaFixedDecimal"
#define XmNxrtGaFrame						"xrtGaFrame"
#define XmNxrtGaHeight						"xrtGaHeight"
#define XmNxrtGaHighlightColor				"xrtGaHighlightColor"
#define XmNxrtGaHighlightSelectedState 		"xrtGaHighlightSelectedState"
#define XmNxrtGaIconHeight					"xrtGaIconHeight"
#define XmNxrtGaIconList					"xrtGaIconList"
#define XmNxrtGaIconSpacing					"xrtGaIconSpacing"
#define XmNxrtGaIconWidth					"xrtGaIconWidth"
#define XmNxrtGaImage						"xrtGaImage"
#define XmNxrtGaImageLayout					"xrtGaImageLayout"
#define XmNxrtGaImageMinimumSize 			"xrtGaImageMinimumSize"
#define XmNxrtGaImageRotate					"xrtGaImageRotate"
#define XmNxrtGaIncrementValue				"xrtGaIncrementValue"
#define XmNxrtGaIndicator					"xrtGaIndicator"
#define XmNxrtGaIndicatorList				"xrtGaIndicatorList"
#define XmNxrtGaIndicatorType				"xrtGaIndicatorType"
#define XmNxrtGaInnerExtent					"xrtGaInnerExtent"
#define XmNxrtGaInnerRadius					"xrtGaInnerRadius"
#define XmNxrtGaInteractionType 			"xrtGaInteractionType"
#define XmNxrtGaInteractionCallback			"xrtGaInteractionCallback"
#define XmNxrtGaIsShowing					"xrtGaIsShowing"
#define XmNxrtGaItemList					"xrtGaItemList"
#define XmNxrtGaLabelExtent					"xrtGaLabelExtent"
#define XmNxrtGaLabelFunc					"xrtGaLabelFunc"
#define XmNxrtGaLeadingOne					"xrtGaLeadingOne"
#define XmNxrtGaLeadingPlusMinus 			"xrtGaLeadingPlusMinus"
#define XmNxrtGaLeadingZeros				"xrtGaLeadingZeros"
#define XmNxrtGaLEDStartValue				"xrtGaLEDStartValue"
#define XmNxrtGaLEDValue					"xrtGaLEDValue"
#define XmNxrtGaLeftMargin					"xrtGaLeftMargin"
#define XmNxrtGaLength						"xrtGaLength"
#define XmNxrtGaLineDisplay					"xrtGaLineDisplay"
#define XmNxrtGaLineInnerRadius				"xrtGaLineInnerRadius"
#define XmNxrtGaLineInnerRadiusUseDefault	"xrtGaLineInnerRadiusUseDefault"
#define XmNxrtGaLineOuterRadius				"xrtGaLineOuterRadius"
#define XmNxrtGaLineOuterRadiusUseDefault 	"xrtGaLineOuterRadiusUseDefault"
#define XmNxrtGaLinePattern					"xrtGaLinePattern"
#define XmNxrtGaLineThickness				"xrtGaLineThickness"
#define XmNxrtGaLinearScale					"xrtGaLinearScale"
#define XmNxrtGaLinearScaleList				"xrtGaLinearScaleList"
#define XmNxrtGaMapCallback					"xrtGaMapCallback"
#define XmNxrtGaMarker						"xrtGaMarker"
#define XmNxrtGaMarkerType					"xrtGaMarkerType"
#define XmNxrtGaMax							"xrtGaMax"
#define XmNxrtGaMaxIcon						"xrtGaMaxIcon"
#define XmNxrtGaMin							"xrtGaMin"
#define XmNxrtGaMultipleTurnEnabled 		"xrtGaMultipleTurnEnabled"
#define XmNxrtGaMultipleTurnValue 			"xrtGaMultipleTurnValue"
#define XmNxrtGaNeedleList					"xrtGaNeedleList"
#define XmNxrtGaNeedleType					"xrtGaNeedleType"
#define XmNxrtGaNumDigits					"xrtGaNumDigits"
#define XmNxrtGaOffColor					"xrtGaOffColor"
#define XmNxrtGaOffImage					"xrtGaOffImage"
#define XmNxrtGaOffset						"xrtGaOffset"
#define XmNxrtGaOffsetDistance				"xrtGaOffsetDistance"
#define XmNxrtGaOffsetType					"xrtGaOffsetType"
#define XmNxrtGaOffsetUseDefault 			"xrtGaOffsetUseDefault"
#define XmNxrtGaOffsetX						"xrtGaOffsetX"
#define XmNxrtGaOffsetY						"xrtGaOffsetY"
#define XmNxrtGaOnColor						"xrtGaOnColor"
#define XmNxrtGaOnImage						"xrtGaOnImage"
#define XmNxrtGaOrientation					"xrtGaOrientation"
#define XmNxrtGaOuterExtent					"xrtGaOuterExtent"
#define XmNxrtGaOuterRadius					"xrtGaOuterRadius"
#define XmNxrtGaPrecision					"xrtGaPrecision"
#define XmNxrtGaPrecisionUseDefault 		"xrtGaPrecisionUseDefault"
#define XmNxrtGaRadius						"xrtGaRadius"
#define XmNxrtGaRadiusSize					"xrtGaRadiusSize"
#define XmNxrtGaRange						"xrtGaRange"
#define XmNxrtGaRangeList					"xrtGaRangeList"
#define XmNxrtGaRenderList					"xrtGaRenderList"
#define XmNxrtGaRepaint						"xrtGaRepaint"
#define XmNxrtGaResetAlignment				"xrtGaResetAlignment"
#define XmNxrtGaResetBackgroundColor		"xrtGaResetBackgroundColor"
#define XmNxrtGaResetHeight					"xrtGaResetHeight"
#define XmNxrtGaResetImage					"xrtGaResetImage"
#define XmNxrtGaResetOffset					"xrtGaResetOffset"
#define XmNxrtGaResetShape					"xrtGaResetShape"
#define XmNxrtGaResetShow					"xrtGaResetShow"
#define XmNxrtGaResetWidth					"xrtGaResetWidth"
#define XmNxrtGaResizeCallback				"xrtGaResizeCallback"
#define XmNxrtGaRightMargin					"xrtGaRightMargin"
#define XmNxrtGaScale						"xrtGaScale"
#define XmNxrtGaScaleBackgroundColor 		"xrtGaScaleBackgroundColor"
#define XmNxrtGaSegmentSpacing				"xrtGaSegmentSpacing"
#define XmNxrtGaSegmentWidth				"xrtGaSegmentWidth"
#define XmNxrtGaShape						"xrtGaShape"
#define XmNxrtGaSizingPolicy				"xrtGaSizingPolicy"
#define XmNxrtGaSlopeOffset					"xrtGaSlopeOffset"
#define XmNxrtGaSpacingHorizontal 			"xrtGaSpacingHorizontal"
#define XmNxrtGaSpacingVertical				"xrtGaSpacingVertical"
#define XmNxrtGaStartAngle					"xrtGaStartAngle"
#define XmNxrtGaStartValue					"xrtGaStartValue"
#define XmNxrtGaStateList					"xrtGaStateList"
#define XmNxrtGaStopAngle					"xrtGaStopAngle"
#define XmNxrtGaStopValue					"xrtGaStopValue"
#define XmNxrtGaString						"xrtGaString"
#define XmNxrtGaStringMode					"xrtGaStringMode"
#define XmNxrtGaSwitch						"xrtGaSwitch"
#define XmNxrtGaSwitchType					"xrtGaSwitchType"
#define XmNxrtGaText						"xrtGaText"
#define XmNxrtGaTextList					"xrtGaTextList"
#define XmNxrtGaTickType					"xrtGaTickType"
#define XmNxrtGaTickList					"xrtGaTickList"
#define XmNxrtGaTopMargin					"xrtGaTopMargin"
#define XmNxrtGaTransformCallback			"xrtGaTransformCallback"
#define XmNxrtGaTransitionRate				"xrtGaTransitionRate"
#define XmNxrtGaTransitionSteps 			"xrtGaTransitionSteps"
#define XmNxrtGaUseRenderList				"xrtGaUseRenderList"
#define XmNxrtGaUseTransition				"xrtGaUseTransition"
#define XmNxrtGaValue						"xrtGaValue"
#define XmNxrtGaValueChangedCallback 		"xrtGaValueChangedCallback"
#define XmNxrtGaValueObject					"xrtGaValueObject"
#define XmNxrtGaValueType					"xrtGaValueType"
#define XmNxrtGaWidth						"xrtGaWidth"
#define XmNxrtGaXOrigin						"xrtGaXOrigin"
#define XmNxrtGaXmString					"xrtGaXmString"
#define XmNxrtGaYOrigin						"xrtGaYOrigin"

#ifdef SOURCE_CODE_DOCS
/* These are used to force inclusion of the related docs */
/*#error This should never be compiled!*/
#define XmNforeground
#define XmNbackground
#define XmNfontList
#define XmNheight
#define XmNwidth
#define XmNx
#define XmNy
#define XmNshadowThickness
#define XmNhighlightThickness
#endif /* SOURCE_CODE_DOCS */

/*---------------------------------------------------------------------------
 *                                 Class Names
 *-------------------------------------------------------------------------*/
#define XmCXrtGaAllowTransform			"XrtGaAllowTransform"
#define XmCXrtGaAllowWidgetPositioning	"XrtGaAllowWidgetPositioning"
#define XmCXrtGaAlignment				"XrtGaAlignment"
#define XmCXrtGaAlignmentUseDefault		"XrtGaAlignmentUseDefault"
#define XmCXrtGaAngle					"XrtGaAngle"
#define XmCXrtGaAngleUseDefault			"XrtGaAngleUseDefault"
#define XmCXrtGaAutomatic				"XrtGaAutomatic"
#define XmCXrtGaBackground				"XrtGaBackground"
#define XmCXrtGaBorder					"XrtGaBorder"
#define XmCXrtGaCalcMode				"XrtGaCalcMode"
#define XmCXrtGaCenterList				"XrtGaCenterList"
#define XmCXrtGaCircularScale			"XrtGaCircularScale"
#define XmCXrtGaCircularScaleList		"XrtGaCircularScaleList"
#define XmCXrtGaColor					"XrtGaColor"
#define XmCXrtGaColorMixPercentage		"XrtGaColorMixPercentage"
#define XmCXrtGaContinuous				"XrtGaContinuous"
#define XmCXrtGaCounterList				"XrtGaCounterList"
#define XmCXrtGaDebug					"XrtGaDebug"
#define XmCXrtGaDecayRate				"XrtGaDecayRate"
#define XmCXrtGaDecimalPlaces			"XrtGaDecimalPlaces"
#define XmCXrtGaDecimalPosition			"XrtGaDecimalPosition"
#define XmCXrtGaDecimalSize				"XrtGaDecimalSize"
#define XmCXrtGaDimension				"XrtGaDimension"
#define XmCXrtGaDirection				"XrtGaDirection"
#define XmCXrtGaDisplayMode				"XrtGaDisplayMode"
#define XmCXrtGaDoubleBuffer			"XrtGaDoubleBuffer"
#define XmCXrtGaDoubleValue				"XrtGaDoubleValue"
#define XmCXrtGaDrawFunc				"XrtGaDrawFunc"
#define XmCXrtGaDrawImmediate			"XrtGaDrawImmediate"
#define XmCXrtGaDrawLabels				"XrtGaDrawLabels"
#define XmCXrtGaExtent					"XrtGaExtent"
#define XmCXrtGaFixedDecimal			"XrtGaFixedDecimal"
#define XmCXrtGaForeground				"XrtGaForeground"
#define XmCXrtGaFrame					"XrtGaFrame"
#define XmCXrtGaFunction				"XrtGaFunction"
#define XmCXrtGaHighlightColor			"XrtGaHighlightColor"
#define XmCXrtGaHighlightSelectedState	"XrtGaHighlightSelectedState"
#define XmCXrtGaIconList				"XrtGaIconList"
#define XmCXrtGaImage					"XrtGaImage"
#define XmCXrtGaImageLayout				"XrtGaImageLayout"
#define XmCXrtGaImageMinimumSize		"XrtGaImageMinimumSize"
#define XmCXrtGaImageRotate				"XrtGaImageRotate"
#define XmCXrtGaIndicator				"XrtGaIndicator"
#define XmCXrtGaIndicatorList			"XrtGaIndicatorList"
#define XmCXrtGaIndicatorType			"XrtGaIndicatorType"
#define XmCXrtGaInnerRadius				"XrtGaInnerRadius"
#define XmCXrtGaIntValue				"XrtGaIntValue"
#define XmCXrtGaInteractionType			"XrtGaInteractionType"
#define XmCXrtGaIsShowing				"XrtGaIsShowing"
#define XmCXrtGaItemList				"XrtGaItemList"
#define XmCXrtGaLeadingOne				"XrtGaLeadingOne"
#define XmCXrtGaLeadingPlusMinus		"XrtGaLeadingPlusMinus"
#define XmCXrtGaLeadingZeros			"XrtGaLeadingZeros"
#define XmCXrtGaLength					"XrtGaLength"
#define XmCXrtGaLimits					"XrtGaLimits"
#define XmCXrtGaLineDisplay				"XrtGaLineDisplay"
#define XmCXrtGaLineRadius				"XrtGaLineRadius"
#define XmCXrtGaLineRadiusUseDefault 	"XrtGaLineRadiusUseDefault"
#define XmCXrtGaLinePattern				"XrtGaLinePattern"
#define XmCXrtGaLineThickness			"XrtGaLineThickness"
#define XmCXrtGaLinearScale				"XrtGaLinearScale"
#define XmCXrtGaLinearScaleList			"XrtGaLinearScaleList"
#define XmCXrtGaMargin					"XrtGaMargin"
#define XmCXrtGaMarker					"XrtGaMarker"
#define XmCXrtGaMarkerType				"XrtGaMarkerType"
#define XmCXrtGaMaxIcon					"XrtGaMaxIcon"
#define XmCXrtGaMultipleTurnEnabled		"XrtGaMultipleTurnEnabled"
#define XmCXrtGaNeedleList				"XrtGaNeedleList"
#define XmCXrtGaNeedleType				"XrtGaNeedleType"
#define XmCXrtGaNumDigits				"XrtGaNumDigits"
#define XmCXrtGaOffsetDistance			"XrtGaOffsetDistance"
#define XmCXrtGaOffsetType				"XrtGaOffsetType"
#define XmCXrtGaOffsetUseDefault		"XrtGaOffsetUseDefault"
#define XmCXrtGaOffsetX					"XrtGaOffsetX"
#define XmCXrtGaOffsetY					"XrtGaOffsetY"
#define XmCXrtGaOrientation				"XrtGaOrientation"
#define XmCXrtGaOuterRadius				"XrtGaOuterRadius"
#define XmCXrtGaPosition				"XrtGaPosition"
#define XmCXrtGaPosition				"XrtGaPosition"
#define XmCXrtGaPrecision				"XrtGaPrecision"
#define XmCXrtGaPrecisionUseDefault		"XrtGaPrecisionUseDefault"
#define XmCXrtGaRadius					"XrtGaRadius"
#define XmCXrtGaRadius					"XrtGaRadius"
#define XmCXrtGaRadiusSize				"XrtGaRadiusSize"
#define XmCXrtGaRange					"XrtGaRange"
#define XmCXrtGaRangeList				"XrtGaRangeList"
#define XmCXrtGaRenderList				"XrtGaRenderList"
#define XmCXrtGaRepaint					"XrtGaRepaint"
#define XmCXrtGaResetIcon				"XrtGaResetIcon"
#define XmCXrtGaResetAlignment			"XrtGaResetAlignment"
#define XmCXrtGaResetShow				"XrtGaResetShow"
#define XmCXrtGaScale					"XrtGaScale"
#define XmCXrtGaShape					"XrtGaShape"
#define XmCXrtGaSizingPolicy			"XrtGaSizingPolicy"
#define XmCXrtGaSlopeOffset				"XrtGaSlopeOffset"
#define XmCXrtGaStringMode				"XrtGaXmStringMode"
#define XmCXrtGaSpacing					"XrtGaSpacing"
#define XmCXrtGaStateList				"XrtGaStateList"
#define XmCXrtGaSwitch					"XrtGaSwitch"
#define XmCXrtGaSwitchType				"XrtGaSwitchType"
#define XmCXrtGaText					"XrtGaText"
#define XmCXrtGaTextList				"XrtGaTextList"
#define XmCXrtGaTickList				"XrtGaTickList"
#define XmCXrtGaTickType				"XrtGaTickType"
#define XmCXrtGaTransition				"XrtGaTransition"
#define XmCXrtGaUseRenderList			"XrtGaUseRenderList"
#define XmCXrtGaUseTransition			"XrtGaUseTransition"
#define XmCXrtGaValueObject				"XrtGaValueObject"
#define XmCXrtGaValueType				"XrtGaValueType"
#define XmCXrtGaXmString				"XrtGaXmString"
			

/*---------------------------------------------------------------------------
 *                             Representation Types
 *-------------------------------------------------------------------------*/
#define XmRXrtGaObject					"XrtGaObject"
#define XmRXrtGaObjectList				"XrtGaObjectList"
#define XmRXrtGaAlignment				"XrtGaAlignment"
#define XmRXrtGaBorder					"XrtGaBorder"
#define XmRXrtGaCalcMode				"XrtGaCalcMode"
#define XmRXrtGaCenterList				XmRXrtGaObjectList
#define XmRXrtGaCircularScale			XmRXrtGaObject
#define XmRXrtGaCircularScaleList		XmRXrtGaObjectList
#define XmRXrtGaCounterList				XmRXrtGaObjectList
#define XmRXrtGaDirection				"XrtGaDirection"
#define XmRXrtGaDisplayMode				"XrtGaDisplayMode"
#define XmRXrtGaDouble					"XrtGaDouble"
#define XmRXrtGaFillPattern				"XrtGaFillPattern"
#define XmRXrtGaFrame					XmRXrtGaObject
#define XmRXrtGaIconList				XmRXrtGaObjectList
#define XmRXrtGaImage					"XrtGaImage"
#define XmRXrtGaImageLayout				"XrtGaImageLayout"
#define XmRXrtGaIndicator				XmRXrtGaObject
#define XmRXrtGaIndicatorList			XmRXrtGaObjectList
#define XmRXrtGaIndicatorType			"XrtGaIndicatorType"
#define XmRXrtGaInteractionType			"XrtGaInteractionType"
#define XmRXrtGaItemList				XmRXrtGaObjectList
#define XmRXrtGaLinePattern				"XrtGaLinePattern"
#define XmRXrtGaLinearScale				XmRXrtGaObject
#define XmRXrtGaLinearScaleList			XmRXrtGaObjectList
#define XmRXrtGaMarker					XmRXrtGaObject
#define XmRXrtGaMarkerType				"XrtGaMarkerType"
#define XmRXrtGaNeedleList				XmRXrtGaObjectList
#define XmRXrtGaNeedleType				"XrtGaNeedleType"
#define XmRXrtGaOffsetType				"XrtGaOffsetType"
#define XmRXrtGaRange					XmRXrtGaObject
#define XmRXrtGaRangeList				XmRXrtGaObjectList
#define XmRXrtGaRenderList				XmRXrtGaObjectList
#define XmRXrtGaResetIcon				XmRXrtGaObject
#define XmRXrtGaScale					XmRXrtGaObject
#define XmRXrtGaShape					"XrtGaShape"
#define XmRXrtGaSizingPolicy			"XrtGaSizingPolicy"
#define XmRXrtGaStateList				XmRXrtGaObjectList
#define XmRXrtGaStringMode				"XrtGaStringMode"
#define XmRXrtGaSwitch					XmRXrtGaObject
#define XmRXrtGaSwitchType				"XrtGaSwitchType"
#define XmRXrtGaTextList				XmRXrtGaObjectList
#define XmRXrtGaTickList				XmRXrtGaObjectList
#define XmRXrtGaTickType				"XrtGaTickType"
#define XmRXrtGaValueObject				XmRXrtGaObject
#define XmRXrtGaValueType				"XrtGaValueType"


/*---------------------------------------------------------------------------
 *                              Common Enumerations
 *-------------------------------------------------------------------------*/
				
/**				
 * Alignment enum used by all widgets and objects.
 */
typedef enum {
	XRTGA_ALIGNMENT_BEGINNING, 		/**< Align at the beginning of the available space */
	XRTGA_ALIGNMENT_CENTER,			/**< Align in the middle of the available space. */
	XRTGA_ALIGNMENT_END				/**< Align at the end of the available space */
} XrtGaAlignment;
#define XrtGaAlignment unsigned char

/**
 * Border type enum used by all widgets. The width of all the borders
 * is given by the value of #XmNshadowThickness (widgets) or
 * #XmNxrtGaBorderWidth (objects).
 */
typedef enum {
	XRTGA_BORDER_NONE,			/**< No border at all. */
	XRTGA_BORDER_PLAIN,			/**< Border drawn in the foreground color. */
	XRTGA_BORDER_3D_IN,			/**< Area appears inset. */
	XRTGA_BORDER_3D_OUT,        /**< Area appears raised. */
	XRTGA_BORDER_ETCHED_IN,		/**< Double line, area appears inset. */
	XRTGA_BORDER_ETCHED_OUT,    /**< Double line, area appears raised. */
	XRTGA_BORDER_FRAME_IN,		/**< 1-pixel shadow in at edge, area appears framed. */
	XRTGA_BORDER_FRAME_OUT,     /**< 1-pixel shadow out at edge, area appears framed. */
	XRTGA_BORDER_BEVEL,			/**< Area appears framed. */
	XRTGA_BORDER_SHADOW			/**< Shadow drawn under area. */
} XrtGaBorder;
#define XrtGaBorder unsigned char

/**
 * The way to determine the displayed percentage for each
 * item.
 */
typedef enum {
	XRTGA_CALC_MODE_PERCENT,	/**< Percentage value of each item in the list
									 is used ie: (value-min)*100/(max-min). */
	XRTGA_CALC_MODE_RATIO		/**< Ratio of the percentage value to the total percentage
									 value of every item on the list is used. */
} XrtGaCalcMode;
#define XrtGaCalcMode unsigned char

/**
 * The direction to progress.
 */
typedef enum {
	XRTGA_DIRECTION_FORWARD,	/**< Progress forward. */
	XRTGA_DIRECTION_BACKWARD	/**< Progress backward. */
} XrtGaDirection;
#define XrtGaDirection unsigned char

/**
 * The two types of display mode that are possible for icons.
 */
typedef enum {
	XRTGA_DISPLAY_MODE_MAGNITUDE,	/**< The magnitude of the #XmNxrtGaValue
										 resource determines how many icons are
										 turned on. */
	XRTGA_DISPLAY_MODE_BINARY		/**< The bitwise representation of the the
										 value determines which icons are turned
										 on. ie value = 9 which in binary is
										 1001 ==> icons 0 and 3 are turned on. */
} XrtGaDisplayMode;
#define XrtGaDisplayMode unsigned char

/**
 * Specifies the positioning of the background image.
 */
typedef enum {
	XRTGA_IMAGE_LAYOUT_CENTERED,	/**< Center the image in the available area. */
	XRTGA_IMAGE_LAYOUT_TILED		/**< Tile the image over the available area. */
} XrtGaImageLayout;
#define XrtGaImageLayout unsigned char

/**
 * Type of indicator.
 */
typedef enum {
	XRTGA_INDICATOR_TYPE_RECTANGLE,		/**< Recangular indicator */
	XRTGA_INDICATOR_TYPE_CIRCLE,		/**< Circular indicator */
	XRTGA_INDICATOR_TYPE_TRIANGLE,		/**< Triangular indicator */
	XRTGA_INDICATOR_TYPE_POINTER,		/**< Pointer indicator */
	XRTGA_INDICATOR_TYPE_IMAGE			/**< Image indicator */
} XrtGaIndicatorType;
#define XrtGaIndicatorType unsigned char

/**
 * The type of mouse interaction with the needle.
 */
typedef enum {
	XRTGA_INTERACTION_TYPE_NONE,				/**< No interaction allowed */
	XRTGA_INTERACTION_TYPE_RELATIVE_TO_MOUSE,	/**< The indicator is always the
													 same distance from the mouse
													 as when the interaction started. */
	XRTGA_INTERACTION_TYPE_SNAP_TO_MOUSE		/**< The indicator is moved directly
													 to the mouse as soon as the
													 interaction starts. */
} XrtGaInteractionType;
#define XrtGaInteractionType unsigned char

/**
 * Style of line for this state (if displayed).
 */
typedef enum {
	XRTGA_LPAT_NONE,			/**< No line is displayed. */
	XRTGA_LPAT_SOLID,			/**< Solid line is displayed. */
	XRTGA_LPAT_LONG_DASH,		/**< Line with long dashes is displayed. */
	XRTGA_LPAT_DOTTED,			/**< Dotted line is displayed. */
	XRTGA_LPAT_SHORT_DASH,		/**< Line with short dashes is displayed. */
	XRTGA_LPAT_LSL_DASH,		/**< Line with alternating long and short dashes
									 is displayed. */
	XRTGA_LPAT_DASH_DOT			/**< Line with alternating dashes and dots is
									 displayed. */
} XrtGaLinePattern;
#define XrtGaLinePattern unsigned char

/**
 * Fill patterns.
 */
typedef enum {
    XRTGA_FPAT_NONE = 1,		/**< No fill */
    XRTGA_FPAT_SOLID,           /**< Solid fill */
    XRTGA_FPAT_25_PERCENT,      /**< 25% fill */
    XRTGA_FPAT_50_PERCENT,      /**< 50% fill */
    XRTGA_FPAT_75_PERCENT,      /**< 75% fill */
    XRTGA_FPAT_HORIZ_STRIPE,    /**< Horizontal stripes */
    XRTGA_FPAT_VERT_STRIPE,     /**< Vertical stripes */
    XRTGA_FPAT_45_STRIPE,       /**< 45 degree stripes */
    XRTGA_FPAT_135_STRIPE,      /**< 135 degree stripes */
    XRTGA_FPAT_DIAG_HATCHED,    /**< Diagonal hatching */
    XRTGA_FPAT_CROSS_HATCHED    /**< Cross hatched */
} XrtGaFillPattern;
#define XrtGaFillPattern unsigned char

/**
 * For discrete switches, for each state where string offsets
 * are automatically controlled by the widget (ie the state's
 * #XmNxrtGaOffsetUseDefault is True), this resource determines the type
 * of offset.
 */
typedef enum {
	XRTGA_OFFSET_TYPE_AUTOMATIC,	/**< Default pattern */
	XRTGA_OFFSET_TYPE_CIRCULAR,		/**< Radiate in a circular pattern. */
	XRTGA_OFFSET_TYPE_HORIZONTAL,	/**< Horizontal offsets. */
	XRTGA_OFFSET_TYPE_VERTICAL		/**< Vertical offsets. */
} XrtGaOffsetType;
#define XrtGaOffsetType unsigned char

/**
 * The type of needle.
 */
typedef enum {
	XRTGA_NEEDLE_TYPE_POINTER,		/**< Needle is a pointer */
	XRTGA_NEEDLE_TYPE_TRIANGLE,		/**< Needle is triangular. */
	XRTGA_NEEDLE_TYPE_ARROW			/**< Needle is an arrow */
} XrtGaNeedleType;
#define XrtGaNeedleType unsigned char

/**
 * The type of marker.
 */
typedef enum {
	XRTGA_MARKER_TYPE_CIRCLE,		/**< Circular marker. */
	XRTGA_MARKER_TYPE_TRIANGLE,		/**< Triangular marker. */
	XRTGA_MARKER_TYPE_ARROW,		/**< Arrow shaped marker. */
	XRTGA_MARKER_TYPE_IMAGE			/**< Image used for marker. */
} XrtGaMarkerType;
#define XrtGaMarkerType unsigned char

/**
 * Shape type.  Used for ranges, icons, and linear dials to determine
 * its shape
<UL>
<LI><B>XrtGaRange</B> This resource is ignored if the
associated scale is circular (in this case a circular band or annular is
always drawn). Valid values are rectangle, circle, thermometer, tank, and
image.</LI>
<LI><B>XrtGaIcon</B> The values can be rectangle or
circle, in which case the on and off color are used to fill the specific
shape, or image in which case the image is used. The thermometer and tank
range types are not allowed for this resource.  The size of the icon
is determined by the parent.</LI>
<LI><B>XrtGaLinearDial</B> The shape of the on/off range.  Valid values are
rectangle, circle, thermometer, and tank (note that the value
::XRTGA_SHAPE_IMAGE is not valid for this resource).</LI>
</UL>
 */
typedef enum {
	XRTGA_SHAPE_RECTANGLE,	   /**< Rectangular shape. */
	XRTGA_SHAPE_CIRCLE,        /**< Circular shape. */
	XRTGA_SHAPE_THERMOMETER,   /**< Thermometer shape. */
	XRTGA_SHAPE_TANK,          /**< Tank shape.*/
	XRTGA_SHAPE_IMAGE          /**< Image used to define shape. */
} XrtGaShape;
#define XrtGaShape unsigned char

/**
 * Controls widget size vs icon size.
 */
typedef enum {
	XRTGA_SIZING_POLICY_WIDGET,		/**< Widget's width and height determine the
									   size of the icons. */
	XRTGA_SIZING_POLICY_ICON,   	/**< Icon's height and width determine the
									 size of the widget*/
	XRTGA_SIZING_POLICY_BY_POSITION,/**< Following resources are used:
									   #XmNxrtGaXOrigin, #XmNxrtGaYOrigin
									   position of LED icon group. 
									   #XmNxrtGaIconWidth, #XmNxrtGaIconHeight 
									   determine the size of icons.
									   Icons are clipped, if not enough space 
									   in the widget to display them all.*/
	XRTGA_SIZING_POLICY_CENTER		/**< #XmNxrtGaIconWidth, #XmNxrtGaIconHeight 
									   determine the size of icons.
									   Icon group is centered within
									   the widget.
									   Icons are clipped, if not enough space 
									   in the widget to display them all.*/
} XrtGaSizingPolicy;
#define XrtGaSizingPolicy unsigned char

/**
 * The switch's type.
 */
typedef enum {
	XRTGA_SWITCH_TYPE_CIRCLE,		/**< Switch shaped like a circle. */
	XRTGA_SWITCH_TYPE_POINTER,		/**< Switch shaped like a pointer. */
	XRTGA_SWITCH_TYPE_ARROW,        /**< Switch shaped like an arrow. */
	XRTGA_SWITCH_TYPE_FAUCET,       /**< Switch shaped like a faucet. */
	XRTGA_SWITCH_TYPE_IMAGE         /**< Image used for the switch. */
} XrtGaSwitchType;
#define XrtGaSwitchType unsigned char

/**
 * The type of tick to be used.
 */
typedef enum {
	XRTGA_TICK_TYPE_RECTANGLE,		/**< Rectangular tick.*/
	XRTGA_TICK_TYPE_CIRCLE,         /**< Circular tick.*/
	XRTGA_TICK_TYPE_DIAMOND,        /**< Diamond-shaped tick.*/
	XRTGA_TICK_TYPE_TRIANGLE        /**< Trianglar tick.*/
} XrtGaTickType;
#define XrtGaTickType unsigned char

/**
 * Type of value to display.
 */
typedef enum {
	XRTGA_VALUE_TYPE_NUMERIC,		/**< Obtain value from #XmNxrtGaValue*/
	XRTGA_VALUE_TYPE_ALPHANUMERIC   /**< Obtain value from #XmNxrtGaText*/
} XrtGaValueType;
#define XrtGaValueType unsigned char

/**
 * Type of string used by text object.
 */
typedef enum {
	XRTGA_STRING_MODE_STRING,		/**< Use XmNxrtGaString resource */
	XRTGA_STRING_MODE_XM_STRING		/**< Use XmNxrtGaXmString resource */
} XrtGaStringMode;
#define XrtGaStringMode unsigned char

/**
 * Used in most callbacks to fill in the reason structure member.
 */
/* Stay out of range of the Motif reasons */
typedef enum {
	XRTGA_REASON_VALUE_CHANGE_BEGIN = 100,
	XRTGA_REASON_VALUE_CHANGE_END,
	XRTGA_REASON_INTERACTION_START,
	XRTGA_REASON_INTERACTION_MOVE,
	XRTGA_REASON_INTERACTION_END,
	XRTGA_REASON_RESET_COUNTER_BEGIN,
	XRTGA_REASON_RESET_COUNTER_END,
	XRTGA_REASON_MAP,
	XRTGA_REASON_EXPOSE,
	XRTGA_REASON_RESIZE,
	XRTGA_REASON_ZOOM,
	XRTGA_REASON_TRANSLATE
} XrtGaReason;
#define XrtGaReason unsigned char

/**
 * Type used for XtObjects.
 */
typedef Widget XrtGaObject;

/**
 * Type used XrtPDSList resources.
 * \sa XrtPDSList
 */
typedef void * XrtGaList;

/**
 * Type used for image objects.
 * \sa XrtPDSImage
 */

typedef void * XrtGaImage;

/**
 * Type of function registered with the #XmNxrtGaDrawFunc resource or widgets
 * and objects.
 */
#ifdef _NO_PROTO
typedef void (*XrtGaDrawFunc) ();
#else
typedef void (*XrtGaDrawFunc) (XrtGaObject object, XtPointer user_data);
#endif

#define XRTGA_TRANSFORM_NONE	0x00
#define XRTGA_TRANSLATE			0x01
#define XRTGA_ROTATE			0x02
#define XRTGA_SCALE				0x04
#define XRTGA_TRANSFORM_ALL		(XRTGA_TRANSLATE | XRTGA_ROTATE | XRTGA_SCALE)

/**
 * This structure is passed to XrtGaDrawPolyTransform() and should
 * contain all the necessary information for that function.
 */
typedef struct {
    int				operations;		/**< Bitwise OR of XRTGA_* operations */
	Position		x;				/**< X position to translate to. */
	Position		y;              /**< Y position to translate to. */
	Dimension		width;			/**< Width to scale to. */
	Dimension		height;         /**< Height to scale to. */
	double			angle;			/**< Angle to rotate to (0 degrees is E) */
	XPoint			*shape;			/**< List of points */
	int				npoints;		/**< Number of points in "shape". */
} XrtGaPolyDrawStruct;

/**
 * Data passed to XrtGaDrawFunc as a user_data
 */
typedef struct {
	Position	x;					/**< X position of drawing origin */
	Position	y;					/**< Y position of drawing origin */
	Dimension	width;				/**< Width of draw object */
	Dimension	height;				/**< Height of draw object */
	double		angle;				/**< Angle at which object is to be drawn */
	Position	x_offset;			/**< x distance from (x, y) */
	Position	y_offset;			/**< y distance from (x, y) */
} XrtGaDrawData;

typedef struct {
	Display        *display;		/**< Display of this widget/object */
	int            	screen;         /**< Screen number */
	Window         	window;         /**< Window ID */
	Pixmap         	pixmap;         /**< Pixmap used for double buffering
									   (may be \c XmUNSPECIFIED_PIXMAP). */
	Colormap       	cmap;           /**< Colomap assigned to this
									   widget/object */
	VisualID       	vid;            /**< Visual ID to be used. */
	int            	visual_class;  	/**< VisualClass (PseudoColor,
									   TrueColor, etc). */
	Dimension		width;			/**< Widget window's width */
	Dimension		height;			/**< Widget window's height */
	int				depth;			/**< Widget window's depth */
    Boolean         double_buffer;  /**< XmNxrtGaDoubleBuffer */
} XrtGaUserDrawInfo;

/**
 *	XrtGaMapResult structure that is filled in when calling XrtGaMap or
 *	XrtGaUnmap.
 */
typedef struct {
	Position	pix_x;				/**< X pixel position */
	Position	pix_y;				/**< Y pixel position*/
	double		value;				/**< Value of (pix_x, pix_y) in scale */
	double		extent;				/**< extent along radius, width, height */
	double		angle;				/**< angle for circular scales */
	Position	x_offset;			/**< x distance from scale origin */
	Position	y_offset;			/**< y distance from scale origin */
} XrtGaMapResult;


/* Callback structures */

/**
 *	This structure is passed to Expose and Resize callbacks
 */
typedef struct {
    int              reason;        /**< read only */
    XEvent          *event;         /**< read only */
    Window           window;        /**< read only */
    Region           region;        /**< read only */
    int              change;        /**< read only */
} XrtGaCallbackStruct;

/**
 * This structure is passed to the transform callback.
 * \warning If any pf the parameter is given as "-1", it means that
 * that value has not changed and will not change.
 */
typedef struct {
	int				 reason;		/**< read only, #XrtGaReason */
	XEvent          *event;         /**< read only */
	String			*params;		/**< read only */
	Cardinal		 nparams;		/**< read only */
	Dimension		 new_size;		/**< New radius size for circualr scales */
	Dimension		 new_height;	/**< New height for linear scales */
	Dimension		 new_width;		/**< New width for linear scales */
	Position		 new_x;			/**< New X location for both
									   linear and circular scales */ 
	Position		 new_y;			/**< New Y location for both
									   linear and circular scales */ 
	Boolean			 doit;			/**< Default: True, read/write. Set to
									   False to disalloow the operation */ 
} XrtGaTransformCallbackStruct;

/**
 * This structure is passed to an object's #XmNxrtGaValueChangedCallback.
 */
typedef struct {
    int              reason;	/**< read only */
    XEvent          *event;     /**< read only (will be NULL for
								   programatic changes) */
	double			 value;		/**< read/write when reason is
								   #XRTGA_REASON_VALUE_CHANGE_BEGIN. */
	Boolean			 doit;		/**< read/write when reason is
								   #XRTGA_REASON_VALUE_CHANGE_BEGIN. */
} XrtGaValueChangedCallbackStruct;

/**
 * This structure is passed to an object's #XmNxrtGaMapCallback.
 */
typedef struct {
    int              reason;        /**< read only */
    XEvent          *event;         /**< read only */
    String          *params;        /**< read only */
    Cardinal         nparams;       /**< read only */
	XrtGaObject		 scale;			/**< read only */
    XrtGaMapResult   map;           /**< read only */
} XrtGaMapCallbackStruct;

/**
 * This structure is passed to an object's #XmNxrtGaInteractionCallback.
 */
typedef struct {
    int              reason;	/**< read only */
    XEvent          *event;     /**< read only */
	Boolean			 doit;		/**< read/write when reason is not
								   #XRTGA_REASON_INERACTION_END. */
} XrtGaInteractionCallbackStruct;

#ifdef __STDC__

#include <float.h>
#define XRTGA_HUGE_VAL                                  DBL_MAX

#else /* !__STDC__ */

#ifdef MOTIF
#if defined(__VMS) | defined(VMS)

#include <float.h>
#define XRTGA_HUGE_VAL                                  DBL_MAX

#else /* !VMS */

#include <values.h>
#define XRTGA_HUGE_VAL                                  MAXDOUBLE

#endif /* VMS */
#endif /* MOTIF */

#endif /* __STDC__ */

#define XRTGA_ALL_CHANGED		0xFF
#define XRTGA_MAX_PRECISION		14
#define XRTGA_DEFAULT_FLOAT     XRTGA_HUGE_VAL
#define NO_PIXEL_VALUE      	(~0)

/*---------------------------------------------------------------------------
 *                       Public (API) Function Prototypes
 *-------------------------------------------------------------------------*/

#include <stdio.h>      /* needed for FILE below */

#if defined(__cplusplus)
extern "C" {
#endif

#if defined(_NO_PROTO) || defined(ultrix)

extern double				XrtGaArgValToDouble();
extern XtArgVal				XrtGaDoubleToArgVal();
extern void 				XrtGaDrawPolyTransform();
extern Boolean				XrtGaEnableImageType();
extern XrtGaUserDrawInfo *	XrtGaGetUserDrawInfo();
extern void					XrtGaIncrementCounter();
#if !defined(ultrix)
extern Boolean				XrtGaMap();
#endif	/* !ultrix */
extern Boolean				XrtGaOutputXwd();
extern Boolean				XrtGaSaveImageAsJpeg();
extern Boolean				XrtGaSaveImageAsPng();
extern Boolean				XrtGaSaveImageGeneric();
extern void 				XrtGaSetXmStringConverter();
extern Boolean				XrtGaUnmap();

#else /* ! _NO_PROTO */

/**
 * Converts an \c XtArgVal to a \c double. This procedure is the opposite of
 * XrtGaDoubleToArgVal().
 * \param value The XrtArgValue to convert.
 * \return The \c double representation of the \c XtArgVal.
 * \sa XrtGaDoubleToArgVal().
 */
extern double		XrtGaArgValToDouble(XtArgVal);

/**
 * Converts an \c double to a \c XtArgVal. This procedure is the opposite of
 * XrtGaArgValToDouble().
 * \param value The double to convert.
 * \return The \c XrtArgValue representation of the \c double.
 * \sa XrtGaArgValToDouble().
 */
extern XtArgVal		XrtGaDoubleToArgVal(double);

/**
 * Translates, scales and rotates a list of points as a polygon, then
 * draws them.
 * \param w	The widget responsible for the drawing.
 * \param data An #XrtGaPolyDrawStruct pointer.
 * \warning This function assumes that fill styles and colors have
 * already been set. 
 * \sa #XrtGaPolyDrawStruct
 */
extern void 		XrtGaDrawPolyTransform(Widget w, XtPointer data);

/**
 * Registers a new set of functions to be used when converting and
 * unconverting images.
 * \param functions A pointer to an #XrtPDSImageFuncs structure.
 * \return True if the new set of functions was sucessfully registered and
 *         False if it was not.
 */
extern Boolean		XrtGaEnableImageType(XtPointer functions);

/**
 *	Returns a pointer to the XImage of the passed in XRT/gauge widget.
 *	This may be useful for Xlib-level programmers who need access to
 *	the widget's XImage.  Will return NULL on failure.
 */
extern XImage *		XrtGaGetImage(Widget w);

/**
 *	Returns a structure that contains drawing information useful for
 *	user defined drawing functions.  Importantly it contains the
 *	window and the pixmap (if double_buffering is True) that the
 *	widget is currently drawing into. Note that this routine returns
 *	NULL on error or if the widget is not realized or licensed.
 */
extern XrtGaUserDrawInfo *XrtGaGetUserDrawInfo(Widget w);

/**
 *	Increment counter by one unit
 */
extern void			XrtGaIncrementCounter(XrtGaObject object);

/**
 *	Maps \c pix_x and \pix_y to a value and an extent (returned in the 
 *	\c XrtGaMapResult structure) based on the parameters of the \c scale.
 *	\return True if the function succeeded (i.e. the scale is valid).
 */
extern Boolean		XrtGaMap(XrtGaObject scale, Position pix_x,
							 Position pix_y, XrtGaMapResult *map);

/**
 *  Make a xwd file version of the given widget.  Relies on
 *  xrtga_getImageInternal to get the XImage of the widget.
 *
 *  Return True for success, False for failure, with a message in msg.
 *  If msg is NULL, put the message to stderr.
 */
extern Boolean XrtGaOutputXwd(Widget w, FILE *fp, char *msg);

/**
 *	Saves what's currently displayed in the \c widget in an Jpeg image 
 *	and stores it in file pointed to by filename.
 */
extern Boolean		XrtGaSaveImageAsJpeg(Widget w, String filename,
										 String msg);


/**
 *	Saves what's currently displayed in the \c widget in an Png image 
 *	and stores it in file pointed to by filename.
 */
extern Boolean		XrtGaSaveImageAsPng(Widget w, String filename,
										String msg);

/**
 *	Saves what's currently displayed in the \c widget in an image 
 *	and stores it in file pointed to by filename.  The image type
 *	is determine by the image_type parameter.  For example,
 *	XrtGaSaveImageAsJpeg()'s implementation is just a call to
 *	this function with image_type XRTPDS_JPEG_IMAGE.
 */
extern Boolean		XrtGaSaveImageGeneric(Widget w, int image_type,
										  String filename, String msg);

/**
 * Sets the \c XmRXmString resource converter to create XmString values. This
 * procedure must be called before any XRT/gauge widget is created.
 * The conversion uses the following syntax to specify embedded font
 * changes (tags): 
 * <UL>
 * <LI>\@font\@ font’s tag in \c XmNfontList
 * <LI>\@P\@ revert to previous font
 * <LI>\\\@ a literal “\@”
 * </UL>
 * For example, the string “For a \@bold\@free evaluation\@P\@ of any
 * product” displays as:
 *
 * For a \b free \b evaluation of any product
 */
extern void 		XrtGaSetXmStringConverter(void);
	
/**
 *	Maps the \c value and \c extent to a position (pix_x, pix_y) based 
 *	on the parameters of the \scale.  The position is returned in the
 *	the \c XrtGaMapResult structure.
 *	\return True if the function succeeded (i.e. the scale is valid
 *	and the value is between the min and max of the scale).
 */
extern Boolean		XrtGaUnmap(XrtGaObject scale, double value,
							   double extent, XrtGaMapResult *map);

#endif /* _NO_PROTO */

/* Prototypes for user drawing functions */
#ifndef _NO_PROTO
extern void XrtGaDrawNeedleArrow(XrtGaObject object, XtPointer user_data);
extern void XrtGaDrawNeedleTriangle(XrtGaObject object, XtPointer user_data);
extern void XrtGaDrawNeedlePointer(XrtGaObject object, XtPointer user_data);
extern void XrtGaDrawMarkerTriangle(XrtGaObject object, XtPointer user_data);
extern void XrtGaDrawMarkerArrow(XrtGaObject object, XtPointer user_data);
extern void XrtGaDrawIndicatorTriangle(XrtGaObject object, XtPointer user_data);
extern void XrtGaDrawIndicatorPointer(XrtGaObject object, XtPointer user_data);
extern void XrtGaDrawSwitchArrow(XrtGaObject object, XtPointer user_data);
extern void XrtGaDrawSwitchPointer(XrtGaObject object, XtPointer user_data);
#else
extern void XrtGaDrawNeedleArrow();
extern void XrtGaDrawNeedleTriangle();
extern void XrtGaDrawNeedlePointer();
extern void XrtGaDrawMarkerTriangle();
extern void XrtGaDrawMarkerArrow();
extern void XrtGaDrawIndicatorTriangle();
extern void XrtGaDrawIndicatorPointer();
extern void XrtGaDrawSwitchArrow();
extern void XrtGaDrawSwitchPointer();
#endif

#if defined(__cplusplus)
}
#endif

#endif /* XRTGAUGE_H */
/* DO NOT ADD ANYTHING AFTER THIS LINE */
