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

/** \file XrtGear.h
 * XRT/gear widgets public include file.
 * \version 4.9
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#ifndef _XrtGear_h
#define _XrtGear_h

#include <Xm/Xm.h>

#if 0
static char	sccsid_h[] = "@(#)XrtGear.h	4.9 00/03/21	KL Group Inc.";
#endif

/*  Version numbers and strings, in case developers need
 *  to have any version dependent code.  This scheme allows
 *  for 99 revisions, 9 point updates.  Also provide a
 *  string, for printing purposes.
*/
#define XRTGEAR_VERSION		3
#define XRTGEAR_REVISION	0
#define XRTGEAR_POINT		0
#define XRTGEAR_RELEASE		\
			(XRTGEAR_VERSION * 1000 + XRTGEAR_REVISION*10 + XRTGEAR_POINT)
#define XRTGEAR_RELEASE_STRING "3.0.0"

/* widgets name -- Scrollbars follows table conventions.*/
#define xrtGearVertScrollBarName  "vertScroll"
#define xrtGearHorizScrollBarName "horizScroll"
#define xrtGearLabelsViewPortName "labelsViewPort"
#define xrtGearNodesViewPortName  "nodesViewPort"
#define xrtGearNodeName	          "node"
#define xrtGearTextEditorName	  "textEditor"

/*
 * Resource names
 */
#define XmNxrtGearActive "xrtGearActive"
#define XmNxrtGearActivateCallback "xrtGearActivateCallback"
#define XmNxrtGearActivePageNumber "xrtGearActivePageNumber"
#define XmNxrtGearActivePageWidget "xrtGearActivePageWidget"
#define XmNxrtGearActiveTabWidget "xrtGearActiveTabWidget"
#define XmNxrtGearAlignBaseline "xrtGearAlignBaseline"
#define XmNxrtGearAlignerAlignment "xrtGearAlignerAlignment"
#define XmNxrtGearAlignment "xrtGearAlignment"
#define XmNxrtGearAllowResize "xrtGearAllowResize"
#define XmNxrtGearAnchorSide "xrtGearAnchorSide"
#define XmNxrtGearArmMask "xrtGearArmMask"
#define XmNxrtGearArmPixmap "xrtGearArmPixmap"
#define XmNxrtGearArrow "xrtGearArrow"
#define XmNxrtGearArrowClass "xrtGearArrowClass"
#define XmNxrtGearArrowDirection "xrtGearArrowDirection"
#define XmNxrtGearArrowDisplayPolicy "xrtGearArrowDisplayPolicy"
#define XmNxrtGearArrowHeight "xrtGearArrowHeight"
#define XmNxrtGearArrowType "xrtGearArrowType"
#define XmNxrtGearArrowWidth "xrtGearArrowWidth"
#define XmNxrtGearAutoComplete "xrtGearAutoComplete"
#define XmNxrtGearAutoSort "xrtGearAutoSort"
#define XmNxrtGearBackground "xrtGearBackground"
#define XmNxrtGearBackgroundSelected "xrtGearBackgroundSelected"
#define XmNxrtGearBarColor "xrtGearBarColor"
#define XmNxrtGearBarCount "xrtGearBarCount"
#define XmNxrtGearBarSpacing "xrtGearBarSpacing"
#define XmNxrtGearBorderColor "xrtGearBorderColor"
#define XmNxrtGearBorderLocation "xrtGearBorderLocation"
#define XmNxrtGearBorderType "xrtGearBorderType"
#define XmNxrtGearBottomSpace "xrtGearBottomSpace"
#define XmNxrtGearChildType "xrtGearChildType"
#define XmNxrtGearColumnLabelsShow "xrtGearColumnLabelsShow"
#define XmNxrtGearColumnLabelsSpacing "xrtGearColumnLabelsSpacing"
#define XmNxrtGearColumnList "xrtGearColumnList"
#define XmNxrtGearColumnMoveAllow "xrtGearColumnMoveAllow"
#define XmNxrtGearColumnMoveCallback "xrtGearColumnMoveCallback"
#define XmNxrtGearColumnOrderList "xrtGearColumnOrderList"
#define XmNxrtGearColumnPreferredVisibleCount "xrtGearColumnPreferredVisibleCount"
#define XmNxrtGearColumnSelected "xrtGearColumnSelected"
#define XmNxrtGearColumnSelectionCallback "xrtGearColumnSelectionCallback"
#define XmNxrtGearColumnSpacing "xrtGearColumnSpacing"
#define XmNxrtGearCornerPercent "xrtGearCornerPercent"
#define XmNxrtGearCornerSize "xrtGearCornerSize"
#define XmNxrtGearCursor "xrtGearCursor"
#define XmNxrtGearCursorResizeWidth "xrtGearCursorResizeWidth"
#define XmNxrtGearCursorTracking "xrtGearCursorTracking"
#define XmNxrtGearCursorTrackingCallback "xrtGearCursorTrackingCallback"
#define XmNxrtGearDebug "xrtGearDebug"
#define XmNxrtGearDelay "xrtGearDelay"
#define XmNxrtGearDisplayCallback "xrtGearDisplayCallback"
#define XmNxrtGearDoubleBuffer "xrtGearDoubleBuffer"
#define XmNxrtGearEditType "xrtGearEditType"
#define XmNxrtGearEditor "xrtGearEditor"
#define XmNxrtGearEditNode "xrtGearEditNode"
#define XmNxrtGearEditColumn "xrtGearEditColumn"
#define XmNxrtGearFirstVisibleTab "xrtGearFirstVisibleTab"
#define XmNxrtGearFolderShortcutShow "xrtGearFolderShortcutShow"
#define XmNxrtGearFolderState "xrtGearFolderState"
#define XmNxrtGearFolderStateCallback "xrtGearFolderStateCallback"
#define XmNxrtGearFolderStateMask "xrtGearFolderStateMask"
#define XmNxrtGearFolderStates "xrtGearFolderStates"
#define XmNxrtGearFontList "xrtGearFontList"
#define XmNxrtGearFontListSelected "xrtGearFontListSelected"
#define XmNxrtGearForeground "xrtGearForeground"
#define XmNxrtGearForegroundSelected "xrtGearForegroundSelected"
#define XmNxrtGearGroup "xrtGearGroup"
#define XmNxrtGearHeightPreferredCount "xrtGearHeightPreferredCount"
#define XmNxrtGearHeightResizePolicy "xrtGearHeightResizePolicy"
#define XmNxrtGearHeightSizingPolicy "xrtGearHeightSizingPolicy"
#define XmNxrtGearHeightVirtual "xrtGearHeightVirtual"
#define XmNxrtGearHighlightOnDrag "xrtGearHighlightOnDrag"
#define XmNxrtGearHighlightThickness "xrtGearHighlightThickness"
#define XmNxrtGearIcon "xrtGearIcon"
#define XmNxrtGearIconClosed "xrtGearIconClosed"
#define XmNxrtGearIconClosedSelected "xrtGearIconClosedSelected"
#define XmNxrtGearIconItem "xrtGearIconItem"
#define XmNxrtGearIconItemSelected "xrtGearIconItemSelected"
#define XmNxrtGearIconOpen "xrtGearIconOpen"
#define XmNxrtGearIconOpenSelected "xrtGearIconOpenSelected"
#define XmNxrtGearImportCallback "xrtGearImportCallback"
#define XmNxrtGearIndicator "xrtGearIndicator"
#define XmNxrtGearIndicatorMaskList "xrtGearIndicatorMaskList"
#define XmNxrtGearIndicatorPixmapList "xrtGearIndicatorPixmapList"
#define XmNxrtGearInsensitiveStyle "xrtGearInsensitiveStyle"
#define XmNxrtGearLabel "xrtGearLabel"
#define XmNxrtGearLabelAlignment "xrtGearLabelAlignment"
#define XmNxrtGearLabelFormat "xrtGearLabelFormat"
#define XmNxrtGearLabelFormatCallback "xrtGearLabelFormatCallback"
#define XmNxrtGearLabelPixmap "xrtGearLabelPixmap"
#define XmNxrtGearLabelShow "xrtGearLabelShow"
#define XmNxrtGearLabelType "xrtGearLabelType"
#define XmNxrtGearLastVisibleTab "xrtGearLastVisibleTab"
#define XmNxrtGearLayoutSpacing "xrtGearLayoutSpacing"
#define XmNxrtGearLeftSpace "xrtGearLeftSpace"
#define XmNxrtGearLineColor "xrtGearLineColor"
#define XmNxrtGearLineStyle "xrtGearLineStyle"
#define XmNxrtGearLineWidth "xrtGearLineWidth"
#define XmNxrtGearMarginHeight "xrtGearMarginHeight"
#define XmNxrtGearMarginLeft "xrtGearMarginLeft"
#define XmNxrtGearMarginRight "xrtGearMarginRight"
#define XmNxrtGearMarginWidth "xrtGearMarginWidth"
#define XmNxrtGearMask "xrtGearMask"
#define XmNxrtGearMaximum "xrtGearMaximum"
#define XmNxrtGearMenuCallback "xrtGearMenuCallback"
#define XmNxrtGearMenuList "xrtGearMenuList"
#define XmNxrtGearMinimum "xrtGearMinimum"
#define XmNxrtGearNodeAlignment "xrtGearNodeAlignment"
#define XmNxrtGearNodeCheckForDuplicates "xrtGearNodeCheckForDuplicates"
#define XmNxrtGearNodeChildList "xrtGearNodeChildList"
#define XmNxrtGearNodeCompareProc "xrtGearNodeCompareProc"
#define XmNxrtGearNodeCreateCallback "xrtGearNodeCreateCallback"
#define XmNxrtGearNodeCurrent "xrtGearNodeCurrent"
#define XmNxrtGearNodeCurrentChangedCallback "xrtGearNodeCurrentChangedCallback"
#define XmNxrtGearNodeEnterCellCallback "xrtGearNodeEnterCellCallback"
#define XmNxrtGearNodeFolderData "xrtGearNodeFolderData"
#define XmNxrtGearNodeHeight "xrtGearNodeHeight"
#define XmNxrtGearNodeImportPolicy "xrtGearNodeImportPolicy"
#define XmNxrtGearNodeIndent "xrtGearNodeIndent"
#define XmNxrtGearNodeIndentPolicy "xrtGearNodeIndentPolicy"
#define XmNxrtGearNodeMoveCallback "xrtGearNodeMoveCallback"
#define XmNxrtGearNodeMovePolicy "xrtGearNodeMovePolicy"
#define XmNxrtGearNodeSpacing "xrtGearNodeSpacing"
#define XmNxrtGearNodeStyle "xrtGearNodeStyle"
#define XmNxrtGearNodeStyleDefault "xrtGearNodeStyleDefault"
#define XmNxrtGearNodeStyleList "xrtGearNodeStyleList"
#define XmNxrtGearNodeTop   "xrtGearNodeTop"
#define XmNxrtGearNodeValidateCallback "xrtGearNodeValidateCallback"
#define XmNxrtGearNodeVisibleList "xrtGearNodeVisibleList"
#define XmNxrtGearNumStates "xrtGearNumStates"
#define XmNxrtGearOrientation "xrtGearOrientation"
#define XmNxrtGearOutlineBackground "xrtGearOutlineBackground"
#define XmNxrtGearPSFontMapList "xrtGearPSFontMapList"
#define XmNxrtGearPageAttachPolicy "xrtGearPageAttachPolicy"
#define XmNxrtGearPageCallback "xrtGearPageCallback"
#define XmNxrtGearPageNumber "xrtGearPageNumber"
#define XmNxrtGearPagePosition "xrtGearPagePosition"
#define XmNxrtGearPageWidget "xrtGearPageWidget"
#define XmNxrtGearPaneResizeCallback "xrtGearPaneResizeCallback"
#define XmNxrtGearPickList "xrtGearPickList"
#define XmNxrtGearPickListIndex "xrtGearPickListIndex"
#define XmNxrtGearPixmapRotation "xrtGearPixmapRotation"
#define XmNxrtGearPosition "xrtGearPosition"
#define XmNxrtGearPrintCallback "xrtGearPrintCallback"
#define XmNxrtGearProgressCallback "xrtGearProgressCallback"
#define XmNxrtGearProgressTimeOut "xrtGearProgressTimeOut"
#define XmNxrtGearProgressType "xrtGearProgressType"
#define XmNxrtGearRecomputeSize "xrtGearRecomputeSize"
#define XmNxrtGearRepaint "xrtGearRepaint"
#define XmNxrtGearResizeCallback "xrtGearResizeCallback"
#define XmNxrtGearResizeHeight "xrtGearResizeHeight"
#define XmNxrtGearResizeWidth "xrtGearResizeWidth"
#define XmNxrtGearRightSpace "xrtGearRightSpace"
#define XmNxrtGearRowSpacing "xrtGearRowSpacing"
#define XmNxrtGearSashIndent "xrtGearSashIndent"
#define XmNxrtGearSashHeight "xrtGearSashHeight"
#define XmNxrtGearSashShadowThickness "xrtGearSashShadowThickness"
#define XmNxrtGearSashWidth "xrtGearSashWidth"
#define XmNxrtGearScrollBarHoriz "xrtGearScrollBarHoriz "
#define XmNxrtGearScrollBarHorizDisplayPolicy "xrtGearScrollBarHorizDisplayPolicy"
#define XmNxrtGearScrollBarVert "xrtGearScrollBarVert"
#define XmNxrtGearScrollBarVertDisplayPolicy "xrtGearScrollBarVertDisplayPolicy"
#define XmNxrtGearSearchPolicy "xrtGearSearchPolicy"
#define XmNxrtGearSelectColor "xrtGearSelectColor"
#define XmNxrtGearSelected "xrtGearSelected"
#define XmNxrtGearSelectedFontList "xrtGearSelectedFontList"
#define XmNxrtGearSelectedNodeList "xrtGearSelectedNodeList"
#define XmNxrtGearSelectionCallback "xrtGearSelectionCallback"
#define XmNxrtGearSelectionPolicy "xrtGearSelectionPolicy"
#define XmNxrtGearSelectionRestrictions "xrtGearSelectionRestrictions"
#define XmNxrtGearSeparatorShow "xrtGearSeparatorShow"
#define XmNxrtGearShadowThickness "xrtGearShadowThickness"
#define XmNxrtGearShortcutColor "xrtGearShortcutColor"
#define XmNxrtGearShortcutShow "xrtGearShortcutShow"
#define XmNxrtGearShortcutSize "xrtGearShortcutSize"
#define XmNxrtGearSkipAdjust "xrtGearSkipAdjust"
#define XmNxrtGearSnapNoShapeClip "xrtGearSnapNoShapeClip"
#define XmNxrtGearSpacing "xrtGearSpacing"
#define XmNxrtGearState "xrtGearState"
#define XmNxrtGearStateChangedCallback "xrtGearStateChangedCallback"
#define XmNxrtGearStringLayout "xrtGearStringLayout"
#define XmNxrtGearStringRotation "xrtGearStringRotation"
#define XmNxrtGearStyle "xrtGearStyle"
#define XmNxrtGearTabResize "xrtGearTabResize"
#define XmNxrtGearTabRotation "xrtGearTabRotation"
#define XmNxrtGearTabSide "xrtGearTabSide"
#define XmNxrtGearTabSpacing "xrtGearTabSpacing"
#define XmNxrtGearTabStretch "xrtGearTabStretch"
#define XmNxrtGearText "xrtGearText"
#define XmNxrtGearTextEditor "xrtGearTextEditor"
#define XmNxrtGearTextField "xrtGearTextField"
#define XmNxrtGearTextHorizClipPolicy "xrtGearTextHorizClipPolicy"
#define XmNxrtGearTextRelief "xrtGearTextRelief"
#define XmNxrtGearTipsBorderType "xrtGearTipsBorderType"
#define XmNxrtGearTopSpace "xrtGearTopSpace"
#define XmNxrtGearTreeData "xrtGearTreeData"
#define XmNxrtGearUnselectColor "xrtGearUnselectColor"
#define XmNxrtGearValuePercent "xrtGearValuePercent"
#define XmNxrtGearVisibleItemCount "xrtGearVisibleItemCount"
#define XmNxrtGearWidgetPosition "xrtGearWidgetPosition"
#define XmNxrtGearWidthChar "xrtGearWidthChar"
#define XmNxrtGearWidthList "xrtGearWidthList"
#define XmNxrtGearWidthMaximum "xrtGearWidthMaximum"
#define XmNxrtGearWidthMinimum "xrtGearWidthMinimum"
#define XmNxrtGearWidthPreferredCount "xrtGearWidthPreferredCount"
#define XmNxrtGearWidthResizePolicy "xrtGearWidthResizePolicy"
#define XmNxrtGearWidthSizingPolicy "xrtGearWidthSizingPolicy"
#define XmNxrtGearWidthVirtual "xrtGearWidthVirtual"


/*
 * Class names
 */
#define XmCXrtGearActive "XrtGearActive"
#define XmCXrtGearActivePageNumber "XrtGearActivatePageNumber"
#define XmCXrtGearActivePageWidget "XrtGearActivePageWidget"
#define XmCXrtGearActiveTabWidget "XrtGearActiveTabWidget"
#define XmCXrtGearAlignBaseline "XrtGearAlignBaseline"
#define XmCXrtGearAlignerAlignment "XrtGearAlignerAlignment"
#define XmCXrtGearAlignment "XrtGearAlignment"
#define XmCXrtGearAllowResize "XrtGearAllowResize"
#define XmCXrtGearAnchorSide "XrtGearAnchorSide"
#define XmCXrtGearArmMask "XrtGearArmMask"
#define XmCXrtGearArmPixmap "XrtGearArmPixmap"
#define XmCXrtGearArrowDisplayPolicy "XrtGearArrowDisplayPolicy"
#define XmCXrtGearArrowHeight "XrtGearArrowHeight"
#define XmCXrtGearArrowType "XrtGearArrowType"
#define XmCXrtGearArrowWidth "XrtGearArrowWidth"
#define XmCXrtGearAutoSort "XrtGearAutoSort"
#define XmCXrtGearBackground "XrtGearBackground"
#define XmCXrtGearBackgroundSelected "XrtGearBackgroundSelected"
#define XmCXrtGearBarCount "XrtGearBarCount"
#define XmCXrtGearBarSpacing "XrtGearBarSpacing"
#define XmCXrtGearBorderLocation "XrtGearBorderLocation"
#define XmCXrtGearBorderType "XrtGearBorderType"
#define XmCXrtGearBottomSpace "XrtGearBottomSpace"
#define XmCXrtGearChildType "XrtGearChildType"
#define XmCXrtGearColumnLabelsShow "XrtGearColumnLabelsShow"
#define XmCXrtGearColumnLabelsSpacing "XrtGearColumnLabelsSpacing"
#define XmCXrtGearColumnList "XrtGearColumnList"
#define XmCXrtGearColumnMoveAllow "XrtGearColumnMoveAllow"
#define XmCXrtGearColumnMoveCallback "XrtGearColumnMoveCallback"
#define XmCXrtGearColumnPreferredVisibleCount "XrtGearColumnPreferredVisibleCount"
#define XmCXrtGearColumnSelected "XrtGearColumnSelected"
#define XmCXrtGearColumnSelectionCallback "XrtGearColumnSelectionCallback"
#define XmCXrtGearColumnSpacing "XrtGearColumnSpacing"
#define XmCXrtGearCornerPercent "XrtGearCornerPercent"
#define XmCXrtGearCornerSize "XrtGearCornerSize"
#define XmCXrtGearCursorTracking "XrtGearCursorTracking"
#define XmCXrtGearDebug "XrtGearDebug"
#define XmCXrtGearDelay "XrtGearDelay"
#define XmCXrtGearDisplayCallback "XrtGearDisplayCallback"
#define XmCXrtGearDoubleBuffer "XrtGearDoubleBuffer"
#define XmCXrtGearEditType "XrtGearEditType"
#define XmCXrtGearEditor "XrtGearEditor"
#define XmCXrtGearEditNode "XrtGearEditNode"
#define XmCXrtGearEditColumn "XrtGearEditColumn"
#define XmCXrtGearFirstVisibleTab "XrtGearFirstVisibleTab"
#define XmCXrtGearFolderState "XrtGearFolderState"
#define XmCXrtGearFolderStateMask "XrtGearFolderStateMask"
#define XmCXrtGearFolderStates "XrtGearFolderStates"
#define XmCXrtGearFontList "XrtGearFontList"
#define XmCXrtGearFontListSelected "XrtGearFontListSelected"
#define XmCXrtGearForeground "XrtGearForeground"
#define XmCXrtGearForegroundSelected "XrtGearForegroundSelected"
#define XmCXrtGearGroup "XrtGearGroup"
#define XmCXrtGearHeightPreferredCount  "XrtGearHeightPreferredCount"
#define XmCXrtGearHeightResizePolicy "XrtGearHeightResizePolicy"
#define XmCXrtGearHeightSizingPolicy "XrtGearHeightSizingPolicy"
#define XmCXrtGearHeightVirtual "XrtGearHeightVirtual"
#define XmCXrtGearHighlightOnDrag "XrtGearHighlightOnDrag"
#define XmCXrtGearHighlightThickness "XrtGearHighlightThickness"
#define XmCXrtGearIcon "XrtGearIcon"
#define XmCXrtGearImportCallback "XrtGearImportCallback"
#define XmCXrtGearIndicator "XrtGearIndicator"
#define XmCXrtGearIndicatorMaskList "XrtGearIndicatorMaskList"
#define XmCXrtGearIndicatorPixmapList "XrtGearIndicatorPixmapList"
#define XmCXrtGearInsensitiveStyle "XrtGearInsensitiveStyle"
#define XmCXrtGearLabel "XrtGearLabel"
#define XmCXrtGearLabelAlignment "XrtGearLabelAlignment"
#define XmCXrtGearLabelFormat "XrtGearLabelFormat"
#define XmCXrtGearLabelFormatCallback "XrtGearLabelFormatCallback"
#define XmCXrtGearLabelPixmap "XrtGearLabelPixmap"
#define XmCXrtGearLabelShow "LabelShow"
#define XmCXrtGearLabelType "XrtGearLabelType"
#define XmCXrtGearLastVisibleTab "XrtGearLastVisibleTab"
#define XmCXrtGearLayoutSpacing "XrtGearLayoutSpacing"
#define XmCXrtGearLeftSpace "XrtGearLeftSpace"
#define XmCXrtGearLineColor "XrtGearLineColor"
#define XmCXrtGearLineStyle "XrtGearLineStyle"
#define XmCXrtGearLineWidth "XrtGearLineWidth"
#define XmCXrtGearMarginHeight "XrtGearMarginHeight"
#define XmCXrtGearMarginLeft "XrtGearMarginLeft"
#define XmCXrtGearMarginRight "XrtGearMarginRight"
#define XmCXrtGearMarginWidth "XrtGearMarginWidth"
#define XmCXrtGearMask "XrtGearMask"
#define XmCXrtGearMaximum "XrtGearMaximum"
#define XmCXrtGearMinimum "XrtGearMinimum"
#define XmCXrtGearNodeCheckForDuplicates "XrtGearNodeCheckForDuplicates"
#define XmCXrtGearNodeChildList "XrtGearNodeChildList"
#define XmCXrtGearNodeCompareProc "XrtGearNodeCompareProc"
#define XmCXrtGearNodeCurrent "XrtGearNodeCurrent"
#define XmCXrtGearNodeFolderData "XrtGearNodeFolderData"
#define XmCXrtGearNodeHeight "XrtGearNodeHeight"
#define XmCXrtGearNodeImportPolicy "XrtGearNodeImportPolicy"
#define XmCXrtGearNodeIndent "XrtGearNodeIndent"
#define XmCXrtGearNodeIndentPolicy "    XrtGearNodeIndentPolicy"
#define XmCXrtGearNodeMovePolicy "XrtGearNodeMovePolicy"
#define XmCXrtGearNodeSpacing "XrtGearNodeSpacing"
#define XmCXrtGearNodeStyle "XrtGearNodeStyle"
#define XmCXrtGearNodeStyleList  "XrtGearNodeStyleList"
#define XmCXrtGearNodeTop "XrtGearNodeTop"
#define XmCXrtGearNodeVisibleList "XrtGearNodeVisibleList"
#define XmCXrtGearNumStates "XrtGearNumStates"
#define XmCXrtGearObject "XrtGearObject"
#define XmCXrtGearOrientation "XrtGearOrientation"
#define XmCXrtGearOutlineBackground "XrtGearOutlineBackground"
#define XmCXrtGearPSFontMapList "XrtGearPSFontMapList"
#define XmCXrtGearPageAttachPolicy "XrtGearPageAttachPolicy"
#define XmCXrtGearPageCallback "XrtGearPageCallback"
#define XmCXrtGearPageNumber "XrtGearPageNumber"
#define XmCXrtGearPagePosition "XrtGearPagePosition"
#define XmCXrtGearPageWidget "XrtGearPageWidget"
#define XmCXrtGearPaneResizeCallback "XrtGearPaneResizeCallback"
#define XmCXrtGearPickList "XrtPickList"
#define XmCXrtGearPickListIndex "XrtPickListIndex"
#define XmCXrtGearPixmapRotation "XrtGearPixmapRotation"
#define XmCXrtGearPosition "XrtGearPosition"
#define XmCXrtGearProgressCallback "XrtGearProgressCallback"
#define XmCXrtGearProgressMaximum "XrtGearProgressMaximum"
#define XmCXrtGearProgressMinimum "XrtGearProgressMinimum"
#define XmCXrtGearProgressTimeOut "XrtGearProgressTimeOut"
#define XmCXrtGearProgressType "XrtGearProgressType"
#define XmCXrtGearProgressValue "XrtGearProgressValue"
#define XmCXrtGearRecomputeSize "XrtGearRecomputeSize"
#define XmCXrtGearRepaint "XrtGearRepaint"
#define XmCXrtGearResizeHeight "XrtGearResizeHeight"
#define XmCXrtGearResizeWidth "XrtGearResizeWidth"
#define XmCXrtGearRightSpace "XrtGearRightSpace"
#define XmCXrtGearRowSpacing "XrtGearRowSpacing"
#define XmCXrtGearSashIndent "XrtGearSashIndent"
#define XmCXrtGearSashHeight "XrtGearSashHeight"
#define XmCXrtGearSashShadowThickness "XrtGearSashShadowThickness"
#define XmCXrtGearSashWidth "XrtGearSashWidth"
#define XmCXrtGearScrollBarHoriz "XrtGearNodeScrollBarHoriz"
#define XmCXrtGearScrollBarHorizDisplayPolicy "XrtGearScrollBarHorizDisplayPolicy"
#define XmCXrtGearScrollBarVert "XrtGearScrollBarVert"
#define XmCXrtGearScrollBarVertDisplayPolicy "XrtGearScrollBarVertDisplayPolicy"
#define XmCXrtGearSearchPolicy "XrtGearSearchPolicy"
#define XmCXrtGearSelectColor "XrtGearSelectColor"
#define XmCXrtGearSelected "XrtGearSelected"
#define XmCXrtGearSelectedNodeList "XrtGearSelectedNodeList"
#define XmCXrtGearSelectionAuto "XrtGearSelectionAuto"
#define XmCXrtGearSelectionPolicy "XrtGearSelectionPolicy"
#define XmCXrtGearSelectionRestrictions "XrtGearSelectionRestrictions"
#define XmCXrtGearSeparatorShow "XrtGearSeparatorShow"
#define XmCXrtGearShadowThickness "XrtGearShadowThickness"
#define XmCXrtGearShortcutColor "XrtGearShortcutColor"
#define XmCXrtGearSnapNoShapeClip "XrtGearSnapNoShapeClip"
#define XmCXrtGearSpacing "XrtGearSpacing"
#define XmCXrtGearState "XrtGearState"
#define XmCXrtGearStateChangedCallback "XrtGearStateChangedCallback"
#define XmCXrtGearString "XrtGearString"
#define XmCXrtGearStringLayout "XrtGearStringLayout"
#define XmCXrtGearStringRotation "XrtGearStringRotation"
#define XmCXrtGearStyle "XrtGearStyle"
#define XmCXrtGearTabResize "XrtGearTabResize"
#define XmCXrtGearTabRotation "XrtGearTabRotation"
#define XmCXrtGearTabSide "XrtGearTabSide"
#define XmCXrtGearTabSpacing "XrtGearTabSpacing"
#define XmCXrtGearTabStretch "XrtGearTabStretch"
#define XmCXrtGearText "XrtGearText"
#define XmCXrtGearTextEditor "XrtGearTextEditor"
#define XmCXrtGearTextHorizClipPolicy "XrtGearTextHorizClipPolicy"
#define XmCXrtGearTextRelief "XrtGearTextRelief"
#define XmCXrtGearTipsBorderType "XrtGearTipsBorderType"
#define XmCXrtGearTopSpace "XrtGearTopSpace"
#define XmCXrtGearUnselectColor "XrtGearUnselectColor"
#define XmCXrtGearValuePercent "XrtGearValuePercent"
#define XmCXrtGearVisibleItemCount "XrtGearVisibleItemCount"
#define XmCXrtGearWidgetList "XrtGearWidgetList"
#define XmCXrtGearWidgetPosition "XrtGearWidgetPosition"
#define XmCXrtGearWidthChar "XrtGearWidthChar"
#define XmCXrtGearWidthMaximum "XrtGearWidthMaximum"
#define XmCXrtGearWidthMinimum "XrtGearWidthMinimum"
#define XmCXrtGearWidthPreferredCount "XrtGearWidthPreferredCount"
#define XmCXrtGearWidthResizePolicy "XrtGearWidthResizePolicy"
#define XmCXrtGearWidthSizingPolicy "XrtGearWidthSizingPolicy"
#define XmCXrtGearWidthVirtual "XrtGearWidthVirtual"




/*
 * Representation types
 */
#define XmRXrtColumnList "GearColumnList"
#define XmRXrtGearActivePageNumber "GearActivePageNumber"
#define XmRXrtGearAlignerAlignment "GearAlignerAlignment"
#define XmRXrtGearAlignment "GearAlignment"
#define XmRXrtGearAllowResize "GearAllowResize"
#define XmRXrtGearAnchorSide "GearAnchorSide"
#define XmRXrtGearArrowType "GearArrowType"
#define XmRXrtGearBorderLocation "GearBorderLocation"
#define XmRXrtGearBorderType "GearBorderType"
#define XmRXrtGearChildType "GearChildType"
#define XmRXrtGearColumn "GearColumn"
#define XmRXrtGearColumnList "GearColumnList"
#define XmRXrtGearColumnResizePolicy "GearColumnResizePolicy"
#define XmRXrtGearDisplayPolicy "GearDisplayPolicy"
#define XmRXrtGearEditType "GearEditType"
#define XmRXrtGearFloat "GearFloat"
#define XmRXrtGearFolderState "GearFolderState"
#define XmRXrtGearFolderStateMask "GearFolderStateMask"
#define XmRXrtGearFolderStates "GearFolderStates"
#define XmRXrtGearFolderTypeMask "GearFolderTypeMask"
#define XmRXrtGearGroup "GearGroup"
#define XmRXrtGearIcon "GearIcon"
#define XmRXrtGearImportPolicy "GearImportPolicy"
#define XmRXrtGearIndentPolicy "GearIndentPolicy"
#define XmRXrtGearIndicator "GearIndicator"
#define XmRXrtGearIndicatorMaskList "GearIndicatorMaskList"
#define XmRXrtGearIndicatorPixmapList "GearIndicatorPixmapList"
#define XmRXrtGearInsensitiveStyle "GearInsensitiveStyle"
#define XmRXrtGearLabel "GearLabel"
#define XmRXrtGearLineStyle "GearLineStyle"
#define XmRXrtGearList "GearList"
#define XmRXrtGearMask "GearMask"
#define XmRXrtGearMenuAlignment "GearMenuAlignment"
#define XmRXrtGearMovePolicy "GearMovePolicy"
#define XmRXrtGearNodeChildList "GearNodeChildList"
#define XmRXrtGearNodeCompareProc "GearNodeCompareProc"
#define XmRXrtGearNodeStyle "GearNodeStyle"
#define XmRXrtGearNodeStyleList "GearNodeStyleList"
#define XmRXrtGearObject "GearStringObject"
#define XmRXrtGearPSFontMapList "GearPSFontMapList"
#define XmRXrtGearPageAttachPolicy "GearPageAttachPolicy"
#define XmRXrtGearPagePosition "GearPagePosition"
#define XmRXrtGearPixmap "GearPixmap"
#define XmRXrtGearProgressType 	"GearProgressType"
#define XmRXrtGearRotation "GearRotation"
#define XmRXrtGearSearchPolicy "GearSearchPolicy"
#define XmRXrtGearScrollPolicy "GearScrollPolicy"
#define XmRXrtGearSelectionPolicy "GearSelectionPolicy"
#define XmRXrtGearSelectionRestrictions "GearSelectionRestrictions"
#define XmRXrtGearSizingPolicy "GearSizingPolicy"
#define XmRXrtGearState "GearState"
#define XmRXrtGearString "GearString"
#define XmRXrtGearStringLayout "GearStringLayout"
#define XmRXrtGearStyle "GearStyle"
#define XmRXrtGearTabRotation XmRXrtGearRotation
#define XmRXrtGearTabSide "GearTabSide"
#define XmRXrtGearTextHorizClipPolicy "GearTextHorizClipPolicy"
#define XmRXrtGearTextRelief "GearTextRelief"
#define XmRXrtGearType "GearType"
#define XmRXrtGearUlong "GearUlong"
#define XmRXrtGearUlong "GearUlong"
#define XmRXrtGearWidget "GearWidget"
#define XmRXrtGearWidgetList "GearWidgetList"
#define XmRXrtGearWidgetResizePolicy "GearWidgetResizePolicy"
/*
 * Import/Export Targets
 */
#define XRTGEAR_TGT_NODE		 	"XRTGEAR_TARGET_NODE"
#define XRTGEAR_TGT_SELECTION	 	"XRTGEAR_TARGET_SELECTION"
#define XRTGEAR_TGT_COLUMN	 		"XRTGEAR_TARGET_COLUMN"
#define XRTGEAR_TGT_COMPOUND_TEXT 	"COMPOUND_TEXT"
#define XRTGEAR_TGT_TEXT          	"TEXT"
#define XRTGEAR_TGT_STRING        	"STRING"

/*
 * Common enumerations
 */
				
/** Enum for HXmNxrtGearLineStyle */
typedef enum {
  XRTGEAR_LINESTYLE_NONE,
  XRTGEAR_LINESTYLE_DOTTED,
  XRTGEAR_LINESTYLE_SOLID
} XrtGearLineStyle;
#define XrtGearLineStyle unsigned char

/** Enum for #XmNxrtGearFolderState and #XmNxrtGearFolderStates */
typedef enum {
	XRTGEAR_FOLDERSTATE_INVALID        = 0,
	XRTGEAR_FOLDERSTATE_CLOSED		   = (1<<0),
	XRTGEAR_FOLDERSTATE_OPEN_FOLDERS   = (1<<1),
	XRTGEAR_FOLDERSTATE_OPEN_ITEMS	   = (1<<2),
	XRTGEAR_FOLDERSTATE_OPEN_ALL	   = (1<<3)
} XrtGearFolderState;
#define XrtGearFolderState unsigned char

/** Enum for #XmNxrtGearBorderLocation */
typedef enum {
    XRTGEAR_BORDER_LOC_LABELS,
    XRTGEAR_BORDER_LOC_NODES,
    XRTGEAR_BORDER_LOC_LABELS_SEPARATED_FROM_NODES,
	XRTGEAR_BORDER_LOC_EACH_LABEL_SEPARATED_FROM_NODES,
	XRTGEAR_BORDER_LOC_EACH_LABEL,
    XRTGEAR_BORDER_LOC_LABELS_AND_NODES
} XrtGearBorderLocation;
#define XrtGearBorderLocation unsigned char

/** Structure for use with any XmNxrtGearIcon* resource */
typedef struct {
	Pixmap icon;
	Pixmap icon_mask;
} XrtGearIcon;

typedef struct {
	String font_name;
	String tag;
	String PS_font;
	double point_size;
} XrtGearPSFontMap;

#define 	XRTGEAR_REASON_LIST_ADD 			0
#define 	XRTGEAR_REASON_LIST_DELETED 		1
#define 	XRTGEAR_REASON_LIST_MOVE 			2
#define 	XRTGEAR_REASON_LIST_PENDING_DELETE 	3
#define 	XRTGEAR_REASON_LIST_SET 			4

#define XRTGEAR_START_REASON 200
/** Callback reason */
typedef enum {
    XRTGEAR_REASON_ACTIVATE = XRTGEAR_START_REASON,
    XRTGEAR_REASON_COLUMN_MOVE_BEGIN,
    XRTGEAR_REASON_COLUMN_MOVE_END,
    XRTGEAR_REASON_COLUMN_SELECT_BEGIN,
    XRTGEAR_REASON_COLUMN_SELECT_END,
	XRTGEAR_REASON_CURSOR_EDGE_LEFT,
	XRTGEAR_REASON_CURSOR_EDGE_RIGHT,
	XRTGEAR_REASON_CURSOR_INSIDE,
	XRTGEAR_REASON_CURSOR_LEAVE,
    XRTGEAR_REASON_DISPLAY_BEGIN,
    XRTGEAR_REASON_DISPLAY_END,
	XRTGEAR_REASON_EXPORT_DRAG_BEGIN,
	XRTGEAR_REASON_EXPORT,
	XRTGEAR_REASON_EXPORT_DRAG_END,
	XRTGEAR_REASON_EXPOSE_BEGIN,
	XRTGEAR_REASON_EXPOSE_END,
    XRTGEAR_REASON_FOCUS_IN_BEGIN,
    XRTGEAR_REASON_FOCUS_IN_END,
    XRTGEAR_REASON_FOCUS_OUT,
    XRTGEAR_REASON_FOLDER_CHANGE_BEGIN,
    XRTGEAR_REASON_FOLDER_CHANGE_END,
	XRTGEAR_REASON_FORMAT_LABEL_BEGIN,
	XRTGEAR_REASON_FORMAT_LABEL_END,
	XRTGEAR_REASON_IMPORT_DRAG_MOTION,
	XRTGEAR_REASON_IMPORT_BEGIN,
	XRTGEAR_REASON_IMPORT_END,
	XRTGEAR_REASON_MENU_BEGIN,
	XRTGEAR_REASON_MENU_END,
    XRTGEAR_REASON_NODE_CHANGE_BEGIN,
    XRTGEAR_REASON_NODE_CHANGE_END,
    XRTGEAR_REASON_NODE_CREATE_BEGIN,
    XRTGEAR_REASON_NODE_CREATE_END,
	XRTGEAR_REASON_NODE_ENTER_CELL_BEGIN,
	XRTGEAR_REASON_NODE_ENTER_CELL_END,
    XRTGEAR_REASON_NODE_MOVE_BEGIN,
    XRTGEAR_REASON_NODE_MOVE_END,
	XRTGEAR_REASON_NODE_VALIDATE_BEGIN,
	XRTGEAR_REASON_NODE_VALIDATE_END,
    XRTGEAR_REASON_PAGE_BEGIN,
    XRTGEAR_REASON_PAGE_END,
    XRTGEAR_REASON_PAGE_PRINT_BEGIN,
    XRTGEAR_REASON_PAGE_PRINT_END,
    XRTGEAR_REASON_PROGRESS,
    XRTGEAR_REASON_PROGRESS_BEGIN,
    XRTGEAR_REASON_PROGRESS_COMPLETE,
    XRTGEAR_REASON_RESIZE_BEGIN,
    XRTGEAR_REASON_RESIZE_END,
    XRTGEAR_REASON_SELECT_BEGIN,
    XRTGEAR_REASON_SELECT_END,
    XRTGEAR_REASON_STATE_BEGIN,
    XRTGEAR_REASON_STATE_END,
    XRTGEAR_REASON_UNSELECT_BEGIN,
    XRTGEAR_REASON_UNSELECT_END
} XrtGearReason;
#define XrtGearReason int

#define XRTGEAR_REASON_RESIZE XRTGEAR_REASON_RESIZE_END

/** Enum for #XmNxrtGearSearchPolicy. */
typedef enum {
    XRTGEAR_SEARCH_SINGLE,
    XRTGEAR_SEARCH_MULTICHAR
} XrtGearSearchPolicy;
#define XrtGearSearchPolicy unsigned char

/** Enum for #XmNxrtGearLabelType */
typedef enum {
	XRTGEAR_TYPE_UNSPECIFIED,
	XRTGEAR_TYPE_STRING,
	XRTGEAR_TYPE_PIXMAP,
    XRTGEAR_TYPE_STRING_PIXMAP
} XrtGearType;
#define XrtGearType unsigned char

/** Structures associated with #XmNxrtGearResizeCallback. */
typedef struct {
	XrtGearReason reason;
	XEvent *event;
	Dimension width;
	Dimension height;
} XrtGearResizeCallbackStruct;

typedef struct {
	XrtGearReason reason;
	XEvent *event;
	Dimension width;
	Dimension height;
	Dimension old_height;
	Dimension old_width;
	Boolean doit;
} XrtGearEnhancedSizeCallbackStruct;

/**
 * Enum for #XmNxrtGearTabRotation, #XmNxrtGearStringRotation
 * and #XmNxrtGearPixmapRotation.
 */
typedef enum {
	XRTGEAR_ROTATE_NONE,
	XRTGEAR_ROTATE_90,
	XRTGEAR_ROTATE_180,
	XRTGEAR_ROTATE_270,
	XRTGEAR_ROTATE_UNSPECIFIED
} XrtGearRotation;
#define XrtGearRotation unsigned char

/** Enum for XmNxrtGear[Width|Height]SizingPolicy resources. */
typedef enum {
	XRTGEAR_SIZE_PIXEL,			/**< Value (in pixels) obtained from
									 XmNxrtGear[Width|Height}PreferedCount. */
	XRTGEAR_SIZE_CHAR,          /**< Value obtained from XmNxrtGear[Width|Height}Char
									 x XmNxrtGear[Width|Height}PreferredCount. */
	XRTGEAR_SIZE_NODE,          /**< Prefered \b height of the node area is
									 calculated as follows:
									 \arg The number of nodes, specified by
										  #XmNxrtGearHeightPreferredCount, is
										  multiplied by the value of #XmNxrtGearNodeHeight.
									 \arg The following is then added: <TT>
									      (#XmNxrtGearHeightPreferredCount - 1) x
										  #XmNxrtGearNodeSpacing</TT>.
									 \arg Finally, twice the value of #XmNhighlightThickness
									      is added.
									 <P> Basically, this is the size of the nodes to be
									 displayed, added to the size of the space between
									 the nodes, addded to the space needed to display
									 the focus highlight. */
	XRTGEAR_SIZE_COLUMN,        /**< The average \b width of the columns is multiplied
									 by the value of #XmNxrtGearWidthPreferredCount to
									 yield the preferred \b width of the node area. */
	XRTGEAR_SIZE_LABEL_VARIABLE, /**< The \b width of the \b column is set to the width
									  of the column's label. */
	XRTGEAR_SIZE_VARIABLE		/**< The [width|height] of all non-collapsed nodes
									 are added together to produce the preferred
									 [width|height] of the node area. */
} XrtGearSizingPolicy;
#define XrtGearSizingPolicy unsigned char

/** Enum for #XmNxrtGearStringLayout. */
typedef enum {
	XRTGEAR_STRING_CENTER,
	XRTGEAR_STRING_TOP,
	XRTGEAR_STRING_LEFT,
	XRTGEAR_STRING_BOTTOM,
	XRTGEAR_STRING_RIGHT
} XrtGearStringLayout;
#define XrtGearStringLayout unsigned char

/** Enum for #XmNxrtGearAlignment */
typedef enum {
    XRTGEAR_ALIGN_BEGINNING = 0,
    XRTGEAR_ALIGN_CENTER,
    XRTGEAR_ALIGN_END
} XrtGearAlignment;
#define XrtGearAlignment unsigned char

/** Enum for #XmNxrtGearAlignerAlignment */
typedef enum {
    /* The first three are for backwards compatibility
       with XRT/gear 2.0.2. */
    XRTGEAR_ALIGNER_BEGINNING = 0,
    XRTGEAR_ALIGNER_CENTER,
    XRTGEAR_ALIGNER_END,
    /* These are the new values and should be used by anyone
       writting a new XRT/gear 3.0.0 or later application. */
    XRTGEAR_ALIGNER_TOPRIGHT,        /* Layout (Both Horizontal and Vertical)  */
    XRTGEAR_ALIGNER_MIDDLERIGHT,     /*----------------------------------------*/
    XRTGEAR_ALIGNER_BOTTOMRIGHT,     /*  TOPLEFT      TOPCENTER    TOPRIGHT    */
    XRTGEAR_ALIGNER_TOPCENTER,       /*                                        */
    XRTGEAR_ALIGNER_MIDDLECENTER,    /*  MIDDLELEFT   MIDDLECENTER MIDDLERIGHT */
    XRTGEAR_ALIGNER_BOTTOMCENTER,    /*                                        */
    XRTGEAR_ALIGNER_TOPLEFT,         /*  BOTTOMLEFT   BOTTOMCENTER BOTTOMRIGHT */
    XRTGEAR_ALIGNER_MIDDLELEFT,      /*----------------------------------------*/
    XRTGEAR_ALIGNER_BOTTOMLEFT       /* Layout (Both Horizontal and Vertical)  */
} XrtGearAlignerAlignment;
#define XrtGearAlignerAlignment unsigned char

/** Enum for #XmNxrtGearBorderType and #XmNxrtGearTipsBorderType */
typedef enum {
    XRTGEAR_BORDER_NONE,
    XRTGEAR_BORDER_ETCHED_IN,
    XRTGEAR_BORDER_ETCHED_OUT,
    XRTGEAR_BORDER_IN,
    XRTGEAR_BORDER_OUT,
    XRTGEAR_BORDER_FRAME_IN,
    XRTGEAR_BORDER_FRAME_OUT,
    XRTGEAR_BORDER_BEVEL,
    XRTGEAR_BORDER_PLAIN,
    XRTGEAR_BORDER_SHADOW
} XrtGearBorderType;
#define XrtGearBorderType unsigned char

/** Enum for #XmNxrtGearScrollbarHorizDisplayPolicy
   and #XmNxrtGearScrollBarVertDisplayPolicy */
typedef enum {
  XRTGEAR_DISPLAY_AS_NEEDED,
  XRTGEAR_DISPLAY_ALWAYS,
  XRTGEAR_DISPLAY_NEVER
} XrtGearDisplayPolicy;
#define XrtGearDisplayPolicy unsigned char

/** #Enum for XmNxrtGearEditType */
typedef enum {
	XRTGEAR_EDIT_TYPE_WINDOWS = 0,  /**< Make sure this is always first */
	XRTGEAR_EDIT_TYPE_MOTIF	 		/**< Make sure this is always last */
} XrtGearEditType;
#define XrtGearEditType unsigned char

/** Enum for #XmNxrtGearSelectionRestrictions */
typedef enum {
	XRTGEAR_RESTRICT_NOTHING = 0,
	XRTGEAR_RESTRICT_ITEMS = (1<<0),
	XRTGEAR_RESTRICT_FOLDERS = (1<<1),
	XRTGEAR_RESTRICT_MULTI_LEVEL = (1<<2),
	XRTGEAR_RESTRICT_ALL =  XRTGEAR_RESTRICT_ITEMS |
	XRTGEAR_RESTRICT_FOLDERS | XRTGEAR_RESTRICT_MULTI_LEVEL
} XrtGearSelectionRestrictions;
#define XrtGearSelectionRestrictions unsigned char

/** Enum for #XmNxrtGearTextHorizClipPolicy */
typedef enum {
	XRTGEAR_TRUNCATE,
	XRTGEAR_TRUNCATE_WITH_ARROW,
	XRTGEAR_COMPRESS_WITH_ELLIPSIS
} XrtGearTextClipPolicy;
#define XrtGearTextClipPolicy unsigned char

/** Enum for #XmNxrtGearImportPolicy */
typedef enum {
	XRTGEAR_IMPORT_NOTHING,
	XRTGEAR_IMPORT_ANYTHING,
	XRTGEAR_IMPORT_WITHIN_APP,
    XRTGEAR_IMPORT_WITHIN_WIDGET
} XrtGearImportPolicy;
#define XrtGearImportPolicy unsigned char

/** Enum for #XmNxrtGearNodeIndentPolicy */
typedef enum {
	XRTGEAR_INDENT_PIXEL,
	XRTGEAR_INDENT_CHAR,
	XRTGEAR_INDENT_NONE
} XrtGearIndentPolicy;
#define XrtGearIndentPolicy unsigned char

/** Enum for XrtGearNodeFromXEvent() and XrtGearNodeFromXY() */
typedef enum {
	XRTGEAR_LOCATION_ON_NODE,
	XRTGEAR_LOCATION_ON_SHORTCUT,
	XRTGEAR_LOCATION_ON_LABEL,
	XRTGEAR_LOCATION_NOWHERE
} XrtGearLocation;
#define XrtGearLocation unsigned char

/** Enum for #XmNxrtGearNodeMovePolicy */
typedef enum {
	XRTGEAR_MOVE_NOWHERE,
    XRTGEAR_MOVE_WITHIN_LEVEL,
    XRTGEAR_MOVE_WITHIN_WIDGET,
	XRTGEAR_MOVE_WITHIN_APP
} XrtGearMovePolicy;
#define XrtGearMovePolicy unsigned char

/** Enum for #XmNxrtGearSelectionPolicy */
typedef enum {
	XRTGEAR_SELECTION_POLICY_NONE,
	XRTGEAR_SELECTION_POLICY_SINGLE,
    XRTGEAR_SELECTION_POLICY_SINGLE_AUTO_SELECT,
	XRTGEAR_SELECTION_POLICY_RANGE,
	XRTGEAR_SELECTION_POLICY_MULTIPLE,
	XRTGEAR_SELECTION_POLICY_MULTIPLE_AUTO_UNSELECT
} XrtGearSelectionPolicy;
#define XrtGearSelectionPolicy unsigned char

/** Enum for #XmNxrtGear*ResizePolicy */
typedef enum {
	XRTGEAR_WIDGET_RESIZE_VARIABLE,
	XRTGEAR_WIDGET_RESIZE_GROW_ONLY,
	XRTGEAR_WIDGET_RESIZE_FIXED
} XrtGearWidgetResizePolicy;
#define XrtGearWidgetResizePolicy unsigned char

/** Enum for #XmNxrtGearArrowType */
typedef enum {
	XRTGEAR_ARROW_NONE,
	XRTGEAR_ARROW_WEDGE,
	XRTGEAR_ARROW_WITH_UNDERBAR,
	XRTGEAR_ARROW_CUSTOM
} XrtGearArrowType;
#define XrtGearArrowType unsigned char


/** Enum for #XmNxrtGearMenuAlignment */
typedef enum _XrtGearMenuAlignment{
	XRTGEAR_MENU_ALIGN_BEGINNING = 0,
	XRTGEAR_MENU_ALIGN_BOTH,
    XRTGEAR_MENU_ALIGN_END
} XrtGearMenuAlignment;
#define XrtGearMenuAlignment unsigned char

/** Enum for #XmNxrtGearPageAttachPolicy */
typedef enum _XrtGearPageAttachPolicy {
	XRTGEAR_ATTACH_ALWAYS,
	XRTGEAR_ATTACH_NONE
} XrtGearPageAttachPolicy;
#define XrtGearPageAttachPolicy unsigned char
/* for Toggle Button resource XmNxrtGearState */
#define XRTGEAR_STATE_OFF 0
#define XRTGEAR_STATE_ON 1
#define XRTGEAR_STATE_INDETERMINATE 2

/* for Tab Manager resource XmNxrtGearActivePageNumber */
#define XRTGEAR_PAGE_FIRST -1
#define XRTGEAR_PAGE_LAST -2

/* for converter */
#define XRTGEAR_NOTFOUND 	-999
#define XRTGEAR_NOVALUE 	-999

typedef Pixmap *XrtGearIndicatorPixmapList;
typedef Pixmap *XrtGearIndicatorMaskList;


/* ???? #@@#$#$ ???? */

#ifndef _xrtgear_object_h_
typedef void * XrtGearObjectClass;
typedef void * XrtGearObject;
#endif

/** XrtGear*VaDrawPS() arguments and values */

typedef enum {
	XRTGEAR_PS_ALL = 1,
	XRTGEAR_PS_BORDER_TYPE,
	XRTGEAR_PS_CM,
	XRTGEAR_PS_COLOR,
	XRTGEAR_PS_COLUMN_PAGE_BREAK_LIST,
	XRTGEAR_PS_EDGE_PAGES,
	XRTGEAR_PS_FOOTER,
	XRTGEAR_PS_FOOTER_FONT,
	XRTGEAR_PS_FOOTER_MARGIN,
	XRTGEAR_PS_FOOTER_POINT_SIZE,
	XRTGEAR_PS_HEADER,
	XRTGEAR_PS_HEADER_FONT,
	XRTGEAR_PS_HEADER_MARGIN,
	XRTGEAR_PS_HEADER_POINT_SIZE,
	XRTGEAR_PS_INCHES,
	XRTGEAR_PS_LANDSCAPE,
	XRTGEAR_PS_MARGIN_BOTTOM,
	XRTGEAR_PS_MARGIN_LEFT,
	XRTGEAR_PS_MARGIN_RIGHT,
	XRTGEAR_PS_MARGIN_TOP,
	XRTGEAR_PS_MONO,
	XRTGEAR_PS_NODE_PAGE_BREAK_LIST,
	XRTGEAR_PS_NONE,
	XRTGEAR_PS_NUM_COPIES,
	XRTGEAR_PS_ORIENTATION,
	XRTGEAR_PS_PAPERSIZE_HEIGHT,
	XRTGEAR_PS_PAPERSIZE_WIDTH,
	XRTGEAR_PS_PORTRAIT,
	XRTGEAR_PS_SCALE,
	XRTGEAR_PS_SHOWPAGE,
	XRTGEAR_PS_SHOW_COLUMN_LABELS,
	XRTGEAR_PS_SHOW_START_NODE,
	XRTGEAR_PS_START_NODE,
	XRTGEAR_PS_UNITS
} XrtGearDrawPSarg;


#define XRTGEAR_PS_FIT_TO_PAGE         0.0
#define XRTGEAR_PS_FIT_TO_PAGE_WIDTH  -1.0
#define XRTGEAR_PS_FIT_TO_PAGE_HEIGHT -2.0

typedef struct {
	XrtGearDrawPSarg name;
	XtArgVal value;
} XrtGearPSarg;

#define XrtGearSetPSarg(arg, n, v) \
    ((void)( (arg).name = (n), (arg).value = (XtArgVal)(v) ))

#if defined(__cplusplus)
extern "C" {
#endif

extern Cardinal XrtGearMrmInitialize(
#ifndef _NO_PROTO
        void
#endif
);

extern Boolean XrtGearIconLoadFromXpmData(
#ifndef _NO_PROTO
    Widget widget, String *data, String name, XrtGearIcon *icon
#endif
);

extern Boolean XrtGearIconLoadFromXpmFile(
#ifndef _NO_PROTO
    Widget widget, String name, XrtGearIcon *icon
#endif
);

extern Boolean XrtGearIconGetSize(
#ifndef _NO_PROTO
    Display *display, XrtGearIcon *icon, Dimension *width, Dimension *height
#endif
);

extern XrtGearIcon XrtGearArgValToIcon(
#ifndef _NO_PROTO
	XtArgVal val
#endif
);

extern  XtArgVal XrtGearIconToArgVal(
#ifndef _NO_PROTO
	XrtGearIcon	icon
#endif
);

extern XmString XrtGearCvtStringToXmString(
#ifndef _NO_PROTO
    const String string
#endif
);

extern String XrtGearCvtXmStringToString(
#ifndef _NO_PROTO
    const XmString string
#endif
);

extern Boolean XrtGearIsEnabled(
#ifndef _NO_PROTO
	WidgetClass gear_widget_class 
#endif
);

extern Boolean XrtGearTipsIsEnabled();


#if defined(__cplusplus)
}
#endif

#endif /* _XrtGear_h */









