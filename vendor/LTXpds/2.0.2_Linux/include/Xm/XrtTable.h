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

#ifndef _XrtTable_h
#define _XrtTable_h

/** \file XrtTable.h
 * XRT/table widget public include file.
 * \version 5.5
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * This header is the only public file required when a user is creating
 * an application that uses XRT/table. It contains all the resource
 * definitions and <B>should</b> contain all public structure definitions.
 *
 * Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 *
 */
#include <stdio.h>              /* needed for FILE below */
#include <Xm/Xm.h>
#include <Xm/ScrollBar.h>
#include <X11/Core.h>
#include <Xm/XrtLabel.h>

/* for XRT/graph and XRT/3d */
#ifndef MOTIF
#define MOTIF 1
#endif
#ifndef INTRINSICS
#define INTRINSICS 1
#endif

#ifdef XRTTABLE_C
#ifdef NDEBUG
static char	sccsid_h_xrttable[] = "@(#)XrtTable.h	5.5	00/03/21	KL Group Inc.";
#endif
#endif

/*
 *  Version numbers and strings, in case developers need
 *  to have any version dependent code.  This scheme allows
 *  for 99 revisions, 9 point updates.  Also provide a
 *  string, for printing purposes.
 */
#define XRTTBL_VERSION		3
#define XRTTBL_REVISION		0
#define XRTTBL_POINT		0
#define XRTTBL_RELEASE		\
					(XRTTBL_VERSION * 1000 + XRTTBL_REVISION*10 + XRTTBL_POINT)
#define XRTTBL_RELEASE_STRING	"3.0.0"

#define XmNxrtTblAlignmentContext "xrtTblAlignmentContext"
#define XmNxrtTblAlignmentSeries "xrtTblAlignmentSeries"
#define XmNxrtTblAllowCellResize "xrtTblAllowCellResize"
#define XmNxrtTblAllowResize "xrtTblAllowResize"
#define XmNxrtTblArgListContext "xrtTblArgListContext"
#define XmNxrtTblArgListSeries "xrtTblArgListSeries"
#define XmNxrtTblBackgroundContext "xrtTblBackgroundContext"
#define XmNxrtTblBackgroundPixelContext "xrtTblBackgroundPixelContext"
#define XmNxrtTblBackgroundSeries "xrtTblBackgroundSeries"
#define XmNxrtTblBackingStore "xrtTblBackingStore"
#define XmNxrtTblBorderSidesContext "xrtTblBorderSidesContext"
#define XmNxrtTblBorderSidesSeries "xrtTblBorderSidesSeries"
#define XmNxrtTblBorderTypeContext "xrtTblBorderTypeContext"
#define XmNxrtTblBorderTypeSeries "xrtTblBorderTypeSeries"
#define XmNxrtTblBottomOffset "xrtTblBottomOffset"
#define XmNxrtTblBottomShadowContext "xrtTblBottomShadowContext"
#define XmNxrtTblCaseContext "xrtTblCaseContext"
#define XmNxrtTblCaseSeries "xrtTblCaseSeries"
#define XmNxrtTblCellHeightContext	   "xrtTblCellHeightContext"
#define XmNxrtTblCellLocationX1Context "xrtTblCellLocationX1Context"
#define XmNxrtTblCellLocationX2Context "xrtTblCellLocationX2Context"
#define XmNxrtTblCellLocationY1Context "xrtTblCellLocationY1Context"
#define XmNxrtTblCellLocationY2Context "xrtTblCellLocationY2Context"
#define XmNxrtTblCellValueCallback "xrtTblCellValueCallback"
#define XmNxrtTblCellValueContext "xrtTblCellValueContext"
#define XmNxrtTblCellValueFunc "xrtTblCellValueFunc"
#define XmNxrtTblCellValues "xrtTblCellValues"
#define XmNxrtTblCellWidthContext	   "xrtTblCellWidthContext"
#define XmNxrtTblCharHeightContext "xrtTblCharHeightContext"
#define XmNxrtTblCharHeightSeries "xrtTblCharHeightSeries"
#define XmNxrtTblCharWidthContext "xrtTblCharWidthContext"
#define XmNxrtTblCharWidthSeries "xrtTblCharWidthSeries"
#define XmNxrtTblClipChildren "xrtTblClipChildren"
#define XmNxrtTblClipChildrenPersistent "xrtTblClipChildrenPersistent"
#define XmNxrtTblClipPixmapContext "xrtTblClipPixmapContext"
#define XmNxrtTblClipPixmapSeries "xrtTblClipPixmapSeries"
#define XmNxrtTblColumnLabelOffset "xrtTblColumnLabelOffset"
#define XmNxrtTblColumnLabelPlacement "xrtTblColumnLabelPlacement"
#define XmNxrtTblColumnLabels "xrtTblColumnLabels"
#define XmNxrtTblContext "xrtTblContext"
#define XmNxrtTblContextValueCallback "xrtTblContextValueCallback"
#define XmNxrtTblCreateWidgetCallback "xrtTblCreateWidgetCallback"
#define XmNxrtTblCurrencyPickListContext "xrtTblCurrencyPickListContext"
#define XmNxrtTblCurrencyPickListSeries "xrtTblCurrencyPickListSeries"
#define XmNxrtTblCursorCorner "xrtTblCursorCorner"
#define XmNxrtTblCursorHorizontal "xrtTblCursorHorizontal"
#define XmNxrtTblCursorNontraversable "xrtTblCursorNontraversable"
#define XmNxrtTblCursorTraversable "xrtTblCursorTraversable"
#define XmNxrtTblCursorVertical "xrtTblCursorVertical"
#define XmNxrtTblDataTypeContext "xrtTblDataTypeContext"
#define XmNxrtTblDataTypeList "xrtTblDataTypeList"
#define XmNxrtTblDataTypeSeries "xrtTblDataTypeSeries"
#define XmNxrtTblDatePickListContext "xrtTblDatePickListContext"
#define XmNxrtTblDatePickListSeries "xrtTblDatePickListSeries"
#define XmNxrtTblDebug "xrtTblDebug"
#define XmNxrtTblDisplayClipArrows "xrtTblDisplayClipArrows"
#define XmNxrtTblDisplayHorizScrollBar "xrtTblDisplayHorizScrollBar"
#define XmNxrtTblDisplayVertScrollBar "xrtTblDisplayVertScrollBar"
#define XmNxrtTblDisplayWidgetCallback "xrtTblDisplayWidgetCallback"
#define XmNxrtTblDoRepaint "xrtTblDoRepaint"
#define XmNxrtTblDoubleBuffer "xrtTblDoubleBuffer"
#define XmNxrtTblEditableContext "xrtTblEditableContext"
#define XmNxrtTblEditableSeries "xrtTblEditableSeries"
#define XmNxrtTblEnterCellCallback "xrtTblEnterCellCallback"
#define XmNxrtTblExportTargets "xrtTblExportTargets"
#define XmNxrtTblExportCallback "xrtTblExportCallback"
#define XmNxrtTblExportDelimiter "xrtTblExportDelimiter"
#define XmNxrtTblExposeCallback "xrtTblExposeCallback"
#define XmNxrtTblFieldArgListContext "xrtTblFieldArgListContext"
#define XmNxrtTblFieldArgListSeries "xrtTblFieldArgListSeries"
#define XmNxrtTblFloatPickListContext "xrtTblFloatPickListContext"
#define XmNxrtTblFloatPickListSeries "xrtTblFloatPickListSeries"
#define XmNxrtTblFontListContext "xrtTblFontListContext"
#define XmNxrtTblFontListSeries "xrtTblFontListSeries"
#define XmNxrtTblForegroundContext "xrtTblForegroundContext"
#define XmNxrtTblForegroundPixelContext "xrtTblForegroundPixelContext"
#define XmNxrtTblForegroundSeries "xrtTblForegroundSeries"
#define XmNxrtTblFrameBorderType "xrtTblFrameBorderType"
#define XmNxrtTblFrameShadowThickness "xrtTblFrameShadowThickness"
#define XmNxrtTblFrozenColumnPlacement "xrtTblFrozenColumnPlacement"
#define XmNxrtTblFrozenColumns "xrtTblFrozenColumns"
#define XmNxrtTblFrozenRowPlacement "xrtTblFrozenRowPlacement"
#define XmNxrtTblFrozenRows "xrtTblFrozenRows"
#define XmNxrtTblHorizScrollBarLeftAttachment "xrtTblHorizScrollBarLeftAttachment"
#define XmNxrtTblHorizScrollBarPlacement "xrtTblHorizScrollBarPlacement"
#define XmNxrtTblHorizScrollBarPosition "xrtTblHorizScrollBarPosition"
#define XmNxrtTblHorizScrollBarRightAttachment "xrtTblHorizScrollBarRightAttachment"
#define XmNxrtTblHorizontalScrollBar "xrtTblHorizontalScrollBar"
#define XmNxrtTblImportTargets   "xrtTblImportTargets"
#define XmNxrtTblImportCallback  "xrtTblImportCallback"
#define XmNxrtTblImportDelimiter "xrtTblImportDelimiter"
#define XmNxrtTblIntPickListContext "xrtTblIntPickListContext"
#define XmNxrtTblIntPickListSeries "xrtTblIntPickListSeries"
#define XmNxrtTblJumpScroll "xrtTblJumpScroll"
#define XmNxrtTblLabelContext "xrtTblLabelContext"
#define XmNxrtTblLabelCreateCallback "xrtTblLabelCreateCallback"
#define XmNxrtTblLabelCreateFunc "xrtTblLabelCreateFunc"
#define XmNxrtTblLeftColumn "xrtTblLeftColumn"
#define XmNxrtTblLeftOffset "xrtTblLeftOffset"
#define XmNxrtTblLocation "xrtTblLocation"
#define XmNxrtTblMarginHeight "xrtTblMarginHeight"
#define XmNxrtTblMarginWidth "xrtTblMarginWidth"
#define XmNxrtTblMaxLengthContext "xrtTblMaxLengthContext"
#define XmNxrtTblMaxLengthSeries "xrtTblMaxLengthSeries"
#define XmNxrtTblMinCellVisibility "xrtTblMinCellVisibility"
#define XmNxrtTblMinFlexibleHeight "xrtTblMinFlexibleHeight"
#define XmNxrtTblMinFlexibleWidth "xrtTblMinFlexibleWidth"
#define XmNxrtTblMode "xrtTblMode"
#define XmNxrtTblMultilineContext "xrtTblMultilineContext"
#define XmNxrtTblMultilineSeries "xrtTblMultilineSeries"
#define XmNxrtTblNumColumns "xrtTblNumColumns"
#define XmNxrtTblNumRows "xrtTblNumRows"
#define XmNxrtTblOverflowContext "xrtTblOverflowContext"
#define XmNxrtTblOverflowSeries "xrtTblOverflowSeries"
#define XmNxrtTblPSFontListContext "xrtTblPSFontListContext"
#define XmNxrtTblPSFontListSeries "xrtTblPSFontListSeries"
#define XmNxrtTblPSFontMapList "xrtTblPSFontMapList"
#define XmNxrtTblPixelHeightContext "xrtTblPixelHeightContext"
#define XmNxrtTblPixelHeightSeries "xrtTblPixelHeightSeries"
#define XmNxrtTblPixelWidthContext "xrtTblPixelWidthContext"
#define XmNxrtTblPixelWidthSeries "xrtTblPixelWidthSeries"
#define XmNxrtTblPixmapContext "xrtTblPixmapContext"
#define XmNxrtTblPixmapLayoutContext "xrtTblPixmapLayoutContext"
#define XmNxrtTblPixmapLayoutSeries "xrtTblPixmapLayoutSeries"
#define XmNxrtTblPixmapSeries "xrtTblPixmapSeries"
#define XmNxrtTblPixmapShadowContext "xrtTblPixmapShadowContext"
#define XmNxrtTblPixmapShadowSeries "xrtTblPixmapShadowSeries"
#define XmNxrtTblPreviewScrolling "xrtTblPreviewScrolling"
#define XmNxrtTblPrintCallback "xrtTblPrintCallback"
#define XmNxrtTblPrintWidgetCallback "xrtTblPrintWidgetCallback"
#define XmNxrtTblRangeContext "xrtTblRangeContext"
#define XmNxrtTblRepaint "xrtTblRepaint"
#define XmNxrtTblRepeatBackgroundColors "xrtTblRepeatBackgroundColors"
#define XmNxrtTblRepeatForegroundColors "xrtTblRepeatForegroundColors"
#define XmNxrtTblResizeCallback "xrtTblResizeCallback"
#define XmNxrtTblResizeCellCallback "xrtTblResizeCellCallback"
#define XmNxrtTblResizeToCell "xrtTblResizeToCell"
#define XmNxrtTblRightOffset "xrtTblRightOffset"
#define XmNxrtTblRowLabelOffset "xrtTblRowLabelOffset"
#define XmNxrtTblRowLabelPlacement "xrtTblRowLabelPlacement"
#define XmNxrtTblRowLabels "xrtTblRowLabels"
#define XmNxrtTblScrollCallback "xrtTblScrollCallback"
#define XmNxrtTblSelectCallback "xrtTblSelectCallback"
#define XmNxrtTblSelectedBackground "xrtTblSelectedBackground"
#define XmNxrtTblSelectedCellList "xrtTblSelectedCellList"
#define XmNxrtTblSelectedForeground "xrtTblSelectedForeground"
#define XmNxrtTblSelectionPolicy "xrtTblSelectionPolicy"
#define XmNxrtTblSensitiveContext "xrtTblSensitiveContext"
#define XmNxrtTblSensitiveSeries "xrtTblSensitiveSeries"
#define XmNxrtTblSetTextCursorPos "xrtTblSetTextCursorPos"
#define XmNxrtTblShadowThickness "xrtTblShadowThickness"
#define XmNxrtTblStringPickListContext "xrtTblStringPickListContext"
#define XmNxrtTblStringPickListSeries "xrtTblStringPickListSeries"
#define XmNxrtTblSortCallback "xrtTblSortCallback"
#define XmNxrtTblSpace "xrtTblSpace"
#define XmNxrtTblSpanList "xrtTblSpanList"
#define XmNxrtTblText "xrtTblText"
#define XmNxrtTblTextInitSelect "xrtTblTextInitSelect"
#define XmNxrtTblTopOffset "xrtTblTopOffset"
#define XmNxrtTblTopRow "xrtTblTopRow"
#define XmNxrtTblTopShadowContext "xrtTblTopShadowContext"
#define XmNxrtTblTrackCursor "xrtTblTrackCursor"
#define XmNxrtTblTrackCursorCallback "xrtTblTrackCursorCallback"
#define XmNxrtTblTraversableContext "xrtTblTraversableContext"
#define XmNxrtTblTraversableSeries "xrtTblTraversableSeries"
#define XmNxrtTblTraverseCellCallback "xrtTblTraverseCellCallback"
#define XmNxrtTblUserDataContext "xrtTblUserDataContext"
#define XmNxrtTblUserDataSeries "xrtTblUserDataSeries"
#define XmNxrtTblUseXmGetColors "xrtTblUseXmGetColors"
#define XmNxrtTblValidateCellCallback "xrtTblValidateCellCallback"
#define XmNxrtTblValidatePolicy "xrtTblValidatePolicy"
#define XmNxrtTblVertScrollBarBottomAttachment "xrtTblVertScrollBarBottomAttachment"
#define XmNxrtTblVertScrollBarPlacement "xrtTblVertScrollBarPlacement"
#define XmNxrtTblVertScrollBarPosition "xrtTblVertScrollBarPosition"
#define XmNxrtTblVertScrollBarTopAttachment "xrtTblVertScrollBarTopAttachment"
#define XmNxrtTblVerticalScrollBar "xrtTblVerticalScrollBar"
#define XmNxrtTblVisibleColumns "xrtTblVisibleColumns"
#define XmNxrtTblVisibleRows "xrtTblVisibleRows"
#define XmNxrtTblWidgetClassList "xrtTblWidgetClassList"
#define XmNxrtTblWidgetContext "xrtTblWidgetContext"
#define XmNxrtTblWidgetLocation "xrtTblWidgetLocation"
#define XmNxrtTblWidgetSeries "xrtTblWidgetSeries"
#define XmNxrtTblWidgetSetValueCallback "xrtTblWidgetSetValueCallback"
#define XmNxrtTblWidgetShadowContext "xrtTblWidgetShadowContext"
#define XmNxrtTblWidgetShadowSeries "xrtTblWidgetShadowSeries"
#define XmNxrtTblWordWrapContext "xrtTblWordWrapContext"
#define XmNxrtTblWordWrapSeries "xrtTblWordWrapSeries"
#define XmNxrtTblXmStringGetMode "xrtTblXmStringGetMode"
#define XmNxrtTblXmStringSetMode "xrtTblXmStringSetMode"
#if KEY
#define XmNxrtTblKey "xrtTblKey"
#endif

#define XmCxrtTblAlignment "XrtTblAlignment"
#define XmCxrtTblAlignmentSeries "XrtTblAlignmentSeries"
#define XmCxrtTblAllowCellResize "XrtTblAllowCellResize"
#define XmCxrtTblAllowResize "XrtTblAllowResize"
#define XmCxrtTblArgList "XrtTblArgList"
#define XmCxrtTblArgListSeries "XrtTblArgListSeries"
#define XmCxrtTblBorderSides "XrtTblBorderSides"
#define XmCxrtTblBorderSidesSeries "XrtTblBorderSidesSeries"
#define XmCxrtTblBorderType "XrtTblBorderType"
#define XmCxrtTblBorderTypeSeries "XrtTblBorderTypeSeries"
#define XmCxrtTblCase "XrtTblCase"
#define XmCxrtTblCaseSeries "XrtTblCaseSeries"
#define XmCxrtTblCellValue "XrtTblCellValue"
#define XmCxrtTblCellValues "XrtTblCellValues"
#define XmCxrtTblClipChildrenPersistent "XrtTblClipChildrenPersistent"
#define XmCxrtTblColorSeries "XrtTblCellColorSeries"
#define XmCxrtTblColumnPlacement "XrtTblColumnPlacement"
#define XmCxrtTblContext "XrtTblContext"
#define XmCxrtTblCurrencyPickList "XrtTblCurrencyPickList"
#define XmCxrtTblCurrencyPickListSeries "XrtTblCurrencyPickListSeries"
#define XmCxrtTblDataType "XrtTblDataType"
#define XmCxrtTblDataTypeList "XrtTblDataTypeList"
#define XmCxrtTblDataTypeSeries "XrtTblDataTypeSeries"
#define XmCxrtTblDatePickList "XrtTblDatePickList"
#define XmCxrtTblDatePickListSeries "XrtTblDatePickListSeries"
#define XmCxrtTblDebug "XrtTblDebug"
#define XmCxrtTblDelimiter "XrtTblDelimiter"
#define XmCxrtTblDispScrollBar "XrtTblDispScrollBar"
#define XmCxrtTblDisplayClipArrows "XrtTblDisplayClipArrows"
#define XmCxrtTblDoubleBuffer "XrtTblDoubleBuffer"
#define XmCxrtTblEditabilitySeries "XrtTblEditabilitySeries"
#define XmCxrtTblEditable "XrtTblEditable"
#define XmCxrtTblFieldArgListContext "XrtTblFieldArgListContext"
#define XmCxrtTblFieldArgListSeries "XrtTblFieldArgListSeries"
#define XmCxrtTblFloatPickList "XrtTblFloatPickList"
#define XmCxrtTblFloatPickListSeries "XrtTblFloatPickListSeries"
#define XmCxrtTblFontListSeries "XrtTblFontListSeries"
#define XmCxrtTblFrozenColumns "XrtTblFrozenColumns"
#define XmCxrtTblFrozenRows "XrtTblFrozenRows"
#define XmCxrtTblHeight "XrtTblHeight"
#define XmCxrtTblIntPickList "XrtTblIntPickList"
#define XmCxrtTblIntPickListSeries "XrtTblIntPickListSeries"
#define XmCxrtTblJumpScroll "XrtTblJumpScroll"
#define XmCxrtTblLeftColumn "XrtTblLeftColumn"
#define XmCxrtTblLocation "XrtTblLocation"
#define XmCxrtTblMaxLengthSeries "XrtTblMaxLengthSeries"
#define XmCxrtTblMinCellVisibility "XrtTblMinCellVisibility"
#define XmCxrtTblMinFlexibleHeight "XrtTblMinFlexibleHeight"
#define XmCxrtTblMinFlexibleWidth "XrtTblMinFlexibleWidth"
#define XmCxrtTblMode "XrtTblMode"
#define XmCxrtTblMultiline "XrtTblMultiline"
#define XmCxrtTblNumColumns "XrtTblNumColumns"
#define XmCxrtTblNumRows "XrtTblNumRows"
#define XmCxrtTblOffset "XrtTblOffset"
#define XmCxrtTblOverflow "XrtTblOverflow"
#define XmCxrtTblOverflowSeries "XrtTblOverflowSeries"
#define XmCxrtTblPixmapLayout "XrtTblPixmapLayout"
#define XmCxrtTblPixmapLayoutSeries "XrtTblPixmapLayoutSeries"
#define XmCxrtTblPixmapSeries "XrtTblPixmapSeries"
#define XmCxrtTblPixmapShadow "XrtTblPixmapShadow"
#define XmCxrtTblPixmapShadowContext "XrtTblPixmapShadowContext"
#define XmCxrtTblPixmapShadowSeries "XrtTblPixmapShadowSeries"
#define XmCxrtTblPreviewScrolling "XrtTblPreviewScrolling"
#define XmCxrtTblPSFontMapList "XrtTblPSFontMapList"
#define XmCxrtTblRangeContext "XrtTblRangeContext"
#define XmCxrtTblRangeList "XrtTblRangeList"
#define XmCxrtTblRepaint "XrtTblRepaint"
#define XmCxrtTblRowPlacement "XrtTblRowPlacement"
#define XmCxrtTblScrollBarAttachment "XrtTblScrollBarAttachment"
#define XmCxrtTblScrollBarPosition "XrtTblScrollBarPosition"
#define XmCxrtTblSelectedBackground "XrtTblSelectedBackground"
#define XmCxrtTblSelectedForeground "XrtTblSelectedForeground"
#define XmCxrtTblSensitive "XrtTblSensitive"
#define XmCxrtTblSetTextCursorPos "XrtTblSetTextCursorPos"
#define XmCxrtTblSizeSeries "XrtTblSizeSeries"
#define XmCxrtTblStringPickList "XrtTblStringPickList"
#define XmCxrtTblStringPickListSeries "XrtTblStringPickListSeries"
#define XmCxrtTblStringSeries "XrtTblStringSeries"
#define XmCxrtTblStringTable "XrtTblStringTable"
#define XmCxrtTblTargets   "XrtTblTargets"
#define XmCxrtTblText "XrtTblText"
#define XmCxrtTblTextInitSelect "XrtTblTextInitSelect"
#define XmCxrtTblTopRow "XrtTblTopRow"
#define XmCxrtTblTrackCursor "XrtTblTrackCursor"
#define XmCxrtTblTraversable "XrtTblTraversable"
#define XmCxrtTblUserDataSeries "XrtTblUserDataSeries"
#define XmCxrtTblUseXmGetColors "XrtTblUseXmGetColors"
#define XmCxrtTblValidatePolicy "XrtTblValidatePolicy"
#define XmCxrtTblVisibleColumns "XrtTblVisibleColumns"
#define XmCxrtTblVisibleRows "XrtTblVisibleRows"
#define XmCxrtTblWidget "XrtTblWidget"
#define XmCxrtTblWidgetClassList "XrtTblWidgetClassList"
#define XmCxrtTblWidgetSeries "XrtTblWidgetSeries"
#define XmCxrtTblWidgetShadow "XrtTblWidgetShadow"
#define XmCxrtTblWidgetShadowSeries "XrtTblWidgetShadowSeries"
#define XmCxrtTblWidth "XrtTblWidth"
#define XmCxrtTblWordWrap "XrtTblWordWrap"
#define XmCxrtTblWordWrapSeries "XrtTblWordWrapSeries"
#define XmCxrtTblXmStringGetMode "XrtTblXmStringGetMode"
#define XmCxrtTblXmStringList "XrtTblXmStringList"
#define XmCxrtTblXmStringSetMode "XrtTblXmStringSetMode"

#define XmRxrtTblAlignment "xrtTblAlignment"
#define XmRxrtTblAlignmentSeries "xrtTblAlignmentSeries"
#define XmRxrtTblArgList "xrtTblArgList"
#define XmRxrtTblArgListSeries "xrtTblArgListSeries"
#define XmRxrtTblAttachment "xrtTblAttachment"
#define XmRxrtTblBooleanSeries "xrtTblBooleanSeries"
#define XmRxrtTblBorderSides "xrtTblBorderSides"
#define XmRxrtTblBorderSidesSeries "xrtTblBorderSidesSeries"
#define XmRxrtTblBorderType "xrtTblBorderType"
#define XmRxrtTblBorderTypeSeries "xrtTblBorderTypeSeries"
#define XmRxrtTblCase "xrtTblCase"
#define XmRxrtTblCaseSeries "xrtTblCaseSeries"
#define XmRxrtTblCellSize "xrtTblCellSize"
#define XmRxrtTblCellSizeSeries "xrtTblCellSizeSeries"
#define XmRxrtTblCellValues "xrtTblCellValues"
#define XmRxrtTblClipPixmap "xrtTblClipPixmap"
#define XmRxrtTblClipPixmapSeries "xrtTblClipPixmapSeries"
#define XmRxrtTblColorSeries "xrtTblColorSeries"
#define XmRxrtTblColumnPlacement "xrtTblColumnPlacement"
#define XmRxrtTblContext "xrtTblContext"
#define XmRxrtTblCurrencyPickList "xrtTblCurrencyPickList"
#define XmRxrtTblCurrencyPickListSeries "xrtTblCurrencyPickListSeries"
#define XmRxrtTblDataType "xrtTblDataType"
#define XmRxrtTblDataTypeList "xrtTblDataTypeList"
#define XmRxrtTblDataTypeSeries "xrtTblDataTypeSeries"
#define XmRxrtTblDatePickList "xrtTblDatePickList"
#define XmRxrtTblDatePickListSeries "xrtTblDatePickListSeries"
#define XmRxrtTblDispScrollBar "xrtTblDispScrollBar"
#define XmRxrtTblDoubleBuffer "xrtTblDoubleBuffer"
#define XmRxrtTblFloatPickList "xrtTblFloatPickList"
#define XmRxrtTblFloatPickListSeries "xrtTblFloatPickListSeries"
#define XmRxrtTblFontListSeries "xrtTblFontListSeries"
#define XmRxrtTblInt "xrtTblInt"
#define XmRxrtTblIntSeries "xrtTblIntSeries"
#define XmRxrtTblIntPickList "xrtTblIntPickList"
#define XmRxrtTblIntPickListSeries "xrtTblIntPickListSeries"
#define XmRxrtTblJumpScroll "xrtTblJumpScroll"
#define XmRxrtTblLabels "xrtTblLabels"
#define XmRxrtTblLocation "xrtTblLocation"
#define XmRxrtTblMode "xrtTblMode"
#define XmRxrtTblOverflow "xrtTblOverflow"
#define XmRxrtTblOverflowSeries "xrtTblOverflowSeries"
#define XmRxrtTblPixmapLayout "xrtTblPixmapLayout"
#define XmRxrtTblPixmapLayoutSeries "xrtTblPixmapLayoutSeries"
#define XmRxrtTblPixmapSeries "xrtTblPixmapSeries"
#define XmRxrtTblPointerSeries "xrtTblPointerSeries"
#define XmRxrtTblPreviewScrolling "xrtTblPreviewScrolling"
#define XmRxrtTblPSFontMapList "xrtTblPSFontMapList"
#define XmRxrtTblRange "xrtTblRange"
#define XmRxrtTblRangeList "xrtTblRangeList"
#define XmRxrtTblRepaint "xrtTblRepaint"
#define XmRxrtTblResize "xrtTblResize"
#define XmRxrtTblRowPlacement "xrtTblRowPlacement"
#define XmRxrtTblScrollBarPosition "xrtTblScrollBarPosition"
#define XmRxrtTblSelectionPolicy "xrtTblSelectionPolicy"
#define XmRxrtTblStringPickList "xrtTblStringPickList"
#define XmRxrtTblStringPickListSeries "xrtTblStringPickListSeries"
#define XmRxrtTblStringSeries "xrtTblStringSeries"
#define XmRxrtTblTargets "xrtTblTargets"
#define XmRxrtTblValidatePolicy "xrtTblValidatePolicy"
#define XmRxrtTblWidget "xrtTblWidget"
#define XmRxrtTblWidgetClassList "xrtTblWidgetClassList"
#define XmRxrtTblWidgetSeries "xrtTblWidgetSeries"
#define XmRxrtTblWidgetShadowSeries "xrtTblWidgetShadowSeries"
#define XmRxrtTblXmStringGetMode "xrtTblXmStringGetMode"
#define XmRxrtTblXmStringList "xrtTblXmStringList"
#define XmRxrtTblXmStringSeries "xrtTblXmStringSeries"
#define XmRxrtTblXmStringSetMode "xrtTblXmStringSetMode"

/* Class record constants */

/**
 * extern reference to the XRT/table class structure
 */						
externalref WidgetClass xtXrtTableWidgetClass;
					
/**
 * Motif'ized version of the name of the XRT/table widget class
 */
#define xmXrtTableWidgetClass xtXrtTableWidgetClass

typedef struct _XtXrtTableClassRec * XtXrtTableWidgetClass;
typedef struct _XtXrtTableRec      * XtXrtTableWidget;

/* XmRxrtTblInt values */
#define XRTTBL_VARIABLE 33001
#define XRTTBL_AS_IS	33000
#define XRTTBL_FLEXIBLE	33002

/* series values */
#define XRTTBL_ALL 		     	 	-998 /**< all cells and labels in a row or column */
#define XRTTBL_ALLCELLS      	 	-997 /**< all cells (but not labels) in a row or column */
#define XRTTBL_LABEL 	     	 	-1   /**< a row or column label */
#define XRTTBL_MAXINT				 2147483647
#define XRTTBL_NOTFOUND      	 	-999
#define XRTTBL_NOVALUE			 	-999
#define XRTTBL_REMOVE 	     	 	-996
#define XRTTBL_REPEAT_ROW_PIXEL	 	(Pixel)-995
#define XRTTBL_REPEAT_COLUMN_PIXEL	(Pixel)-994

/* string values */
#define XRTTBL_REPEAT_ROW    		"REPEAT_ROW"
#define XRTTBL_REPEAT_COLUMN 		"REPEAT_COLUMN"

/*
 * Default String Names of Atoms used as targets by XRT/table
 */

/* Standard supported transfer target names */
#define XRTTBL_TGT_COMPOUND_TEXT "COMPOUND_TEXT"
#define XRTTBL_TGT_TEXT          "TEXT"
#define XRTTBL_TGT_STRING        "STRING"
#define XRTTBL_TGT_PIXMAP        "PIXMAP"

/* XRT/table specific transfer targets */
/* special information only targets (there are no default converters */
/* associated with them */
#define XRTTBL_TGT_RANGE         "XRTTBL_RANGE"
#define XRTTBL_TGT_COLUMNS       "XRTTBL_COLUMNS"
#define XRTTBL_TGT_ROWS          "XRTTBL_ROWS"
/* targets associated with data */
#define XRTTBL_TGT_CELLS         "XRTTBL_CELLS"     /* XmString cells */
#define XRTTBL_TGT_ROWLABELS     "XRTTBL_ROWLABELS"
#define XRTTBL_TGT_COLUMNLABELS  "XRTTBL_COLLABELS"
#define XRTTBL_TGT_FOREGROUNDS   "XRTTBL_FOREGROUNDS"
#define XRTTBL_TGT_BACKGROUNDS   "XRTTBL_BACKGROUNDS"
#define XRTTBL_TGT_FONTLISTS     "XRTTBL_FONTLISTS"
#define XRTTBL_TGT_PIXMAPS       "XRTTBL_PIXMAPS"
/* Special target to allow highspeed internalized drag/drop operation */
#define XRTTBL_TGT_INTERNALMOVE  "XRTTBL_INTERNALMOVE"

/* Other XRT/widget supported types */
#define XRTTBL_TGT_GRAPH_DATA        "XRT_DATA"
#define XRTTBL_TGT_GRAPH_DATA2       "XRT_DATA2"
#define XRTTBL_TGT_GRAPH_POINTLABELS "XRT_POINT_LABELS"
#define XRTTBL_TGT_GRAPH_SET_LABELS  "XRT_SET_LABELS"
#define XRTTBL_TGT_GRAPH_DATASTYLES  "XRT_DATA_STYLES"
#define XRTTBL_TGT_GRAPH_DATASTYLES2 "XRT_DATA_STYLES2"

/* special values for the delimiter */
#define XRTTBL_DELIMIT_BY_WHITESPACE "DELIMIT_BY_WHITESPACE"
#define XRTTBL_DELIMIT_NONE          ""
#define XRTTBL_DELIMIT_DEFAULT       NULL

/*
 * Labels used in transportable format for XRT/table data
 */
#define XRTTBL_IE_DIMENSIONS_LABEL "DIM"
#define XRTTBL_IE_ROWLABELS_LABEL  "RLB"
#define XRTTBL_IE_COLLABELS_LABEL  "CLB"
#define XRTTBL_IE_XMSTRING_LABEL   "XMS"
#define XRTTBL_IE_STRING_LABEL     "STR"
#define XRTTBL_IE_FOREGROUND_LABEL "FCL"
#define XRTTBL_IE_BACKGROUND_LABEL "BCL"
#define XRTTBL_IE_PIXMAP_LABEL     "PIX"
#define XRTTBL_IE_FONTLIST_LABEL   "FTL"

/*
 * valid parameters to the "drag" Action
 */
#define XRTTBL_DRAG_MOVE "Move"
#define XRTTBL_DRAG_COPY "Copy"
#define XRTTBL_DRAG_NOACTION "NoAction"
#define XRTTBL_DRAG_LINK "Link" /* Not supported at this time */

/* Convenience macros */

/**
 * Evaluates to True if the provided \c row and \c col are a cell (as opposed
 * to a label).
 * \param row The row to check
 * \param col The column to check
 */
#define IS_CELL(row, col) 	((row) >= 0 && (col) >= 0)

/**
 * Evaluates to True if the provided \c row and \c col are a label (as opposed
 * to a cell).
 * \param row The row to check
 * \param col The column to check
 */
#define IS_LABEL(row, col) 	(row == XRTTBL_LABEL ? col >= 0 \
							 : (col == XRTTBL_LABEL ? row >= 0 \
								: False))

/**
 * Evaluates to True if the provided \c row and \c col are a row label (as opposed
 * to a cell or a column label).
 * \param row The row to check
 * \param col The column to check
 */
#define IS_ROWLABEL(row, col) 	(IS_LABEL(row, col) && col == XRTTBL_LABEL)

/**
 * Evaluates to True if the provided \c row and \c col are a column label (as
 * opposed to a cell or a row label).
 * \param row The row to check
 * \param col The column to check
 */							
#define IS_COLUMNLABEL(row, col) 	(IS_LABEL(row, col) && row == XRTTBL_LABEL)

/**
 * Evaluates to True if the provided \c row and \c col in the \c cells structure
 * is a valid cell location.
 * \param cells The XrtTblCellValues structure to check
 * \param row The row to check
 * \param col The column to check
 */
#define CELL_VALUE_EXISTS(cells, row, column) \
        (cells && \
         (row) >= 0 && row < (cells)->rows && \
		 (cells)->values[row] && \
         (column) >= 0 && (column) < (cells)->values[row]->length)

/**
 * Returns the value of the cell at \c row and \c column, if it exists, otherwise
 * NULL is returned
 * \param cells The XrtTblCellValues structure to check
 * \param row The row to check
 * \param col The column to check
 */
#define CELL_VALUE(cells, row, column)  \
		(CELL_VALUE_EXISTS(cells, row, column) \
         ? (cells)->values[row]->list[column] \
        : NULL)

/**
 * Evaluates to True if the provided \c pos label list structure
 * is a valid label location.
 * \param labels The XrtTblXmStringList structure to check
 * \param pos index of the value to return
 */
#define LABEL_VALUE_EXISTS(labels, pos) \
		(labels && pos >= 0 && pos < labels->length)

/**
 * returns the value of the label at \c pos, if it exists. If it
 * does not, then NULL is returned
 * \param labels The XrtTblXmStringList structure to check
 * \param pos index of the value to return
 */
#define LABEL_VALUE(labels, pos)  \
		(LABEL_VALUE_EXISTS(labels, pos) ? labels->list[pos] : NULL)

/* Compatibility with older versions */
#define XRTTBL_REASON_ENTERCELL XRTTBL_REASON_ENTER_CELL_BEGIN
#define XRTTBL_REASON_SELECT XRTTBL_REASON_SELECT_END
#define XRTTBL_REASON_TRAVERSECELL XRTTBL_REASON_TRAVERSE_CELL
#define XRTTBL_REASON_VALIDATECELL XRTTBL_REASON_VALIDATE_CELL_BEGIN
#define XRTTBL_REASON_VALIDATE_CELL XRTTBL_REASON_VALIDATE_CELL_BEGIN

/**
 * Used in most callbacks to fill in the reason structure member.
 */
/* Stay out of range of the Motif reasons */
typedef enum {
	XRTTBL_REASON_CELLVALUE = 100, 			
	XRTTBL_REASON_CONTEXTVALUE,				
	XRTTBL_REASON_CREATE_WIDGET_BEGIN,
	XRTTBL_REASON_CREATE_WIDGET_END,		
	XRTTBL_REASON_CURSOR_EDGE,
	XRTTBL_REASON_CURSOR_INSIDE,
	XRTTBL_REASON_CURSOR_LEAVE,
	XRTTBL_REASON_DISPLAY_WIDGET,
	XRTTBL_REASON_ENTER_CELL_BEGIN,
	XRTTBL_REASON_ENTER_CELL_END,
	XRTTBL_REASON_EXPORT_DRAG_BEGIN,
	XRTTBL_REASON_EXPORT_TARGET,
	XRTTBL_REASON_EXPORT_DRAG_END,
	XRTTBL_REASON_EXPOSE_BEGIN,
	XRTTBL_REASON_EXPOSE_END,
	XRTTBL_REASON_IMPORT_DRAG_MOTION,
	XRTTBL_REASON_IMPORT_BEGIN,
	XRTTBL_REASON_IMPORT_TARGET,
	XRTTBL_REASON_IMPORT_DROP_END,
	XRTTBL_REASON_LABELCREATE,
	XRTTBL_REASON_PRINTWIDGET_BEGIN,
	XRTTBL_REASON_PRINTWIDGET_END,
	XRTTBL_REASON_PRINT_BEGIN,
	XRTTBL_REASON_PRINT_END,
	XRTTBL_REASON_RESIZE_BEGIN,
	XRTTBL_REASON_RESIZE_DONE,
	XRTTBL_REASON_RESIZE_END,
	XRTTBL_REASON_SCROLL_BEGIN,
	XRTTBL_REASON_SCROLL_END,
	XRTTBL_REASON_SELECT_BEGIN,
	XRTTBL_REASON_SELECT_END,
	XRTTBL_REASON_SELECT_EXTEND,
	XRTTBL_REASON_SETVALUE_BEGIN,
	XRTTBL_REASON_SETVALUE_END,
	XRTTBL_REASON_SORT,
	XRTTBL_REASON_TRAVERSE_CELL,
	XRTTBL_REASON_UNSELECT,
	XRTTBL_REASON_VALIDATE_CELL_BEGIN,
	XRTTBL_REASON_VALIDATE_CELL_END
} XrtTblReason;

/**
 * Aligns text (or widgets) in table cells
 */
typedef enum {
	XRTTBL_ALIGNMENT_TOPBEGIN = XmALIGNMENT_BEGINNING,
	XRTTBL_ALIGNMENT_TOPCENTER = XmALIGNMENT_CENTER,
	XRTTBL_ALIGNMENT_TOPEND = XmALIGNMENT_END,
	XRTTBL_ALIGNMENT_MIDDLEBEGIN,
	XRTTBL_ALIGNMENT_MIDDLECENTER,
	XRTTBL_ALIGNMENT_MIDDLEEND,
	XRTTBL_ALIGNMENT_BOTTOMBEGIN,
	XRTTBL_ALIGNMENT_BOTTOMCENTER,
	XRTTBL_ALIGNMENT_BOTTOMEND
} XrtTblAlignment;
#define XrtTblAlignment	unsigned char

#define XRTTBL_ALIGNMENT_BEGINNING 	XRTTBL_ALIGNMENT_TOPBEGIN
#define XRTTBL_ALIGNMENT_CENTER 	XRTTBL_ALIGNMENT_TOPCENTER
#define XRTTBL_ALIGNMENT_END 		XRTTBL_ALIGNMENT_TOPEND

/**
 * Used in context value callback
 */
typedef enum {
	XRTTBL_ACTION_CALCULATE,			
	XRTTBL_ACTION_DRAW					
} XrtTblAction;

/**
 * Scollbar attachments
 */
typedef enum {
	XRTTBL_ATTACH_CELLS,				/* Attach directly to the cells */
	XRTTBL_ATTACH_SIDE					/* Attach to the side of the widget */
} XrtTblAttachment;
#define XrtTblAttachment unsigned char

/**
 * Border locations for cells
 */
typedef enum {
	XRTTBL_BORDERSIDE_NONE = 0,
	XRTTBL_BORDERSIDE_LEFT = 1,
	XRTTBL_BORDERSIDE_TOP = 2,
	XRTTBL_BORDERSIDE_BOTTOM = 4,
	XRTTBL_BORDERSIDE_RIGHT = 8,
	XRTTBL_BORDERSIDE_ALL = XRTTBL_BORDERSIDE_LEFT
		+ XRTTBL_BORDERSIDE_TOP + XRTTBL_BORDERSIDE_BOTTOM
		+ XRTTBL_BORDERSIDE_RIGHT		/* 15 */
} XrtTblBorderSides;
#define XrtTblBorderSides unsigned char

/**
 * Border types for cells
 */
typedef enum {
	XRTTBL_BORDER_NONE,
	XRTTBL_BORDER_ETCHED_IN,
	XRTTBL_BORDER_ETCHED_OUT,
	XRTTBL_BORDER_IN,
	XRTTBL_BORDER_OUT,
	XRTTBL_BORDER_PLAIN,
	XRTTBL_BORDER_FRAME_IN,
	XRTTBL_BORDER_FRAME_OUT
} XrtTblBorderType;
#define XrtTblBorderType unsigned char

/**
 * Automatic case conversion when editng cells
 */
typedef enum {
	XRTTBL_CASE_AS_IS,
	XRTTBL_CASE_LOWER,
	XRTTBL_CASE_UPPER
} XrtTblCase;
#define XrtTblCase unsigned char

/**
 * Frozen column placement
 */
typedef enum {
	XRTTBL_PLACE_LEFT,
	XRTTBL_PLACE_RIGHT
} XrtTblColumnPlacement;
#define XrtTblColumnPlacement unsigned char

/**
 * Values required by the context value callback
 */
typedef enum {
	XRTTBL_CONTEXT_ALIGNMENT,
	XRTTBL_CONTEXT_ARGLIST,
	XRTTBL_CONTEXT_BACKGROUND,
	XRTTBL_CONTEXT_BORDERSIDES,
	XRTTBL_CONTEXT_BORDERTYPE,
	XRTTBL_CONTEXT_BOTTOMSHADOW,
	XRTTBL_CONTEXT_CASE,
	XRTTBL_CONTEXT_CHAR_HEIGHT,
	XRTTBL_CONTEXT_CHAR_WIDTH,
	XRTTBL_CONTEXT_CLIP_PIXMAP,
	XRTTBL_CONTEXT_CURRENCYPICKLIST,
	XRTTBL_CONTEXT_DATATYPE,
	XRTTBL_CONTEXT_DATEPICKLIST,
	XRTTBL_CONTEXT_EDITABLE,
	XRTTBL_CONTEXT_FIELD_ARGLIST,
	XRTTBL_CONTEXT_FLOATPICKLIST,
	XRTTBL_CONTEXT_FOREGROUND,
	XRTTBL_CONTEXT_INTPICKLIST,
	XRTTBL_CONTEXT_MAXLENGTH,
	XRTTBL_CONTEXT_MULTILINE,
	XRTTBL_CONTEXT_PIXEL_HEIGHT,
	XRTTBL_CONTEXT_PIXEL_WIDTH,
	XRTTBL_CONTEXT_PIXMAP,
	XRTTBL_CONTEXT_PIXMAP_LAYOUT,
	XRTTBL_CONTEXT_PIXMAP_SHADOW,
	XRTTBL_CONTEXT_PS_FONTLIST,
	XRTTBL_CONTEXT_SENSITIVE,
	XRTTBL_CONTEXT_STRINGPICKLIST,
	XRTTBL_CONTEXT_TOP_SHADOW,
	XRTTBL_CONTEXT_USERDATA,
	XRTTBL_CONTEXT_WIDGET_SHADOW,
	XRTTBL_CONTEXT_WORDWRAP
} XrtTblContextReason;

/**
 * Datatypes for the XmNxrtTblDataTypeContext resources
 */
typedef enum {
	XRTTBL_TYPE_FIELD_CURRENCY = 0,		/* XrtCurrencyField */
	XRTTBL_TYPE_FIELD_DATE,				/* XrtDateField */
	XRTTBL_TYPE_FIELD_FLOAT,			/* XrtFloatField */
	XRTTBL_TYPE_FIELD_INT,				/* XrtIntField */
	XRTTBL_TYPE_FIELD_NONE,				
	XRTTBL_TYPE_FIELD_STRING,			/* XrtStringField */
	XRTTBL_TYPE_FIELD_COMBO_CURRENCY,	/* XrtComboBox with ... */
	XRTTBL_TYPE_FIELD_COMBO_DATE,
	XRTTBL_TYPE_FIELD_COMBO_FLOAT,
	XRTTBL_TYPE_FIELD_COMBO_INT,
	XRTTBL_TYPE_FIELD_COMBO_STRING,
	XRTTBL_TYPE_FIELD_SPIN_CURRENCY,	/* XrtSpinBox with ... */
	XRTTBL_TYPE_FIELD_SPIN_DATE,
	XRTTBL_TYPE_FIELD_SPIN_FLOAT,
	XRTTBL_TYPE_FIELD_SPIN_INT,
	XRTTBL_TYPE_FIELD_SPIN_STRING,

	XRTTBL_TYPE_BOOLEAN,				/* Native table types */
	XRTTBL_TYPE_DOUBLE,
	XRTTBL_TYPE_FLOAT,
	XRTTBL_TYPE_INT,
	XRTTBL_TYPE_STRING,
	XRTTBL_TYPE_LAST = 100				/* User defined after this */
} XrtTblDataType;
#define XrtTblDataType unsigned char

/**
 * Scrollbar display policies
 */
typedef enum {
	XRTTBL_DISPSB_AS_NEEDED,
	XRTTBL_DISPSB_ALWAYS,
	XRTTBL_DISPSB_NEVER
} XrtTblDispScrollBar;
#define XrtTblDispScrollBar unsigned char

/**
 * Double buffering policies
 */
typedef enum {
	XRTTBL_DOUBLEBUFFER_NONE = False,
	XRTTBL_DOUBLEBUFFER_CELL = True,
	XRTTBL_DOUBLEBUFFER_WINDOW
} XrtTblDoubleBuffer;
#define XrtTblDoubleBuffer unsigned char

/**
 * Jump scrolling polices
 */
typedef enum {
	XRTTBL_JUMP_NONE = 0,
	XRTTBL_JUMP_HORIZONTAL = 1,
	XRTTBL_JUMP_VERTICAL = 2,
	XRTTBL_JUMP_ALL = XRTTBL_JUMP_HORIZONTAL | XRTTBL_JUMP_VERTICAL
} XrtTblJumpScroll;
#define XrtTblJumpScroll unsigned char

/**
 * Possible location for children of the table that are not in cells
 */
typedef enum {
	XRTTBL_LOCATION_NONE,
	XRTTBL_LOCATION_TOP,
	XRTTBL_LOCATION_LEFT,
	XRTTBL_LOCATION_BOTTOM,
	XRTTBL_LOCATION_RIGHT
} XrtTblLocation;
#define XrtTblLocation unsigned char

/**
 * Table mode
 */
typedef enum {
	XRTTBL_MODE_LIST,				/* Simulate XmList behaviour */
	XRTTBL_MODE_TABLE				/* Standard XRT/table behaviour */
} XrtTblMode;
#define XrtTblMode unsigned char

/**
 * Preview scrolling settings
 */
typedef enum {
	XRTTBL_PREVIEW_NONE = 0,
	XRTTBL_PREVIEW_VERTICAL = 1,
	XRTTBL_PREVIEW_HORIZONTAL = 2,
	XRTTBL_PREVIEW_BOTH = XRTTBL_PREVIEW_VERTICAL | XRTTBL_PREVIEW_HORIZONTAL
} XrtTblPreviewScroll;
#define XrtTblPreviewScroll unsigned char

/**
 * Text overflow policies
 */
typedef enum {
	XRTTBL_OVERFLOW_NONE,
	XRTTBL_OVERFLOW_HORIZONTAL
} XrtTblOverflow;
#define XrtTblOverflow unsigned char

/**
 * Pixmap layout policies
 */
typedef enum {
	XRTTBL_PIXMAP_TOPLEFT,
	XRTTBL_PIXMAP_TOPCENTER,
	XRTTBL_PIXMAP_TOPRIGHT,
	XRTTBL_PIXMAP_MIDDLELEFT,
	XRTTBL_PIXMAP_MIDDLECENTER,
	XRTTBL_PIXMAP_MIDDLERIGHT,
	XRTTBL_PIXMAP_BOTTOMLEFT,
	XRTTBL_PIXMAP_BOTTOMCENTER,
	XRTTBL_PIXMAP_BOTTOMRIGHT,
	XRTTBL_PIXMAP_TILE
} XrtTblPixmapLayout;
#define XrtTblPixmapLayout unsigned char

/**
 * Redraw and recalulation policies
 */
typedef enum {
	XRTTBL_REPAINT_OFF,
	XRTTBL_REPAINT_ON,
	XRTTBL_REPAINT_NOCALC
} XrtTblRepaint;
#define XrtTblRepaint unsigned char

/**
 * Resize policies
 */
typedef enum {
	XRTTBL_RESIZE_NONE = 0,
	XRTTBL_RESIZE_ALL,			/* backwards compatibility, so True = ALL */
	XRTTBL_RESIZE_HORIZONTAL = 2,
	XRTTBL_RESIZE_VERTICAL = 4
} XrtTblResize;
#define XrtTblResize unsigned char

/**
 * Frozen row placement
 */
typedef enum {
	XRTTBL_PLACE_TOP,
	XRTTBL_PLACE_BOTTOM
} XrtTblRowPlacement;
#define XrtTblRowPlacement unsigned char

/**
 * Scrollbar positioning policies
 */
typedef enum {
	XRTTBL_SBPOSITION_CELLS,
	XRTTBL_SBPOSITION_SIDE
} XrtTblSBPosition;
#define XrtTblSBPosition unsigned char
	
/**
 * Selection policies
 */
typedef enum {
	XRTTBL_SELECT_NONE,
	XRTTBL_SELECT_SINGLE,
	XRTTBL_SELECT_RANGE,
	XRTTBL_SELECT_MULTIRANGE
} XrtTblSelectionPolicy;
#define XrtTblSelectionPolicy unsigned char

/**
 * User input validation policies
 */
typedef enum {
	XRTTBL_VALIDATE_NEVER = 0,
	XRTTBL_VALIDATE_USER_EDIT = 1,
	XRTTBL_VALIDATE_SET = 2,
	XRTTBL_VALIDATE_ALWAYS = XRTTBL_VALIDATE_USER_EDIT | XRTTBL_VALIDATE_SET
} XrtTblValidatePolicy;
#define XrtTblValidatePolicy unsigned char

/**
 * Used as discriminated union in XrtTblAnySeries
 */
typedef enum {
	XRTTBL_VALUE_ARGLIST = 1,			/* XtArgList */
	XRTTBL_VALUE_BOOLEAN,               /* Boolean */
	XRTTBL_VALUE_COLOR,                 /* Color */
	XRTTBL_VALUE_CURRENCY_PICKLIST,     /* Currency picklist */
	XRTTBL_VALUE_DATE_PICKLIST,         /* Data picklist */
	XRTTBL_VALUE_FONTLIST,              /* FontList */
	XRTTBL_VALUE_FLOAT_PICKLIST,        /* Float picklist */
	XRTTBL_VALUE_INT_PICKLIST,          /* Integer picklist */
	XRTTBL_VALUE_INT,                   /* Integer */
	XRTTBL_VALUE_PIXMAP,                /* Pixmap */
	XRTTBL_VALUE_POINTER,               /* Pointer */
	XRTTBL_VALUE_STRING,                /* String */
	XRTTBL_VALUE_STRING_PICKLIST,       /* String picklist */
	XRTTBL_VALUE_WIDGET                 /* Widget */
} XrtTblValueType;

/**
 * XrtTblVaDrawPS() arguments and values
 */
typedef enum {
	XRTTBL_PS_ALL = 1,
	XRTTBL_PS_AS_IS,
	XRTTBL_PS_AUTO,
	XRTTBL_PS_BEST,
	XRTTBL_PS_CELL_RANGE,
	XRTTBL_PS_CM,
	XRTTBL_PS_COLOR,
	XRTTBL_PS_COL_PAGEBREAKS,
	XRTTBL_PS_EDGE_PAGES,
	XRTTBL_PS_GRID_TYPE,
	XRTTBL_PS_INCHES,
	XRTTBL_PS_LANDSCAPE,
	XRTTBL_PS_LINE,
	XRTTBL_PS_MARGIN_BOTTOM,
	XRTTBL_PS_MARGIN_LEFT,
	XRTTBL_PS_MARGIN_RIGHT,
	XRTTBL_PS_MARGIN_TOP,
	XRTTBL_PS_MONO,
	XRTTBL_PS_NONE,
	XRTTBL_PS_ORIENTATION,
	XRTTBL_PS_PAPERSIZE_HEIGHT,
	XRTTBL_PS_PAPERSIZE_WIDTH,
	XRTTBL_PS_PORTRAIT,
	XRTTBL_PS_ROW_PAGEBREAKS,
	XRTTBL_PS_SCALE,
	XRTTBL_PS_SHADOW,
	XRTTBL_PS_SHOW_COL_LABELS,
	XRTTBL_PS_SHOW_FROZEN_CELLS,
	XRTTBL_PS_SHOWPAGE,
	XRTTBL_PS_SHOW_ROW_LABELS,
	XRTTBL_PS_UNITS,
	XRTTBL_PS_SHOW_FROZEN_ROWS,
	XRTTBL_PS_SHOW_FROZEN_COLS,
	XRTTBL_PS_SHOW_PIXMAPS,
	XRTTBL_PS_SHOW_TITLES,
	XRTTBL_PS_SHOW_WIDGETS,
	XRTTBL_PS_NUM_COPIES,
	XRTTBL_PS_FOOTER,
	XRTTBL_PS_FOOTER_FONT,
	XRTTBL_PS_FOOTER_MARGIN,
	XRTTBL_PS_FOOTER_POINT_SIZE,
	XRTTBL_PS_HEADER,
	XRTTBL_PS_HEADER_FONT,
	XRTTBL_PS_HEADER_MARGIN,
	XRTTBL_PS_HEADER_POINT_SIZE
} XrtTblDrawPSarg;

/**
 * Table XmString get modes
 */
typedef enum {
	XRTTBL_GET_STRING,
	XRTTBL_GET_XMSTRING
} XrtTblXmStringGet;
#define XrtTblXmStringGet unsigned char

/**
 * Table XmString set modes
 */
typedef enum {
	XRTTBL_SET_STRING,		/* Default */
	XRTTBL_SET_EXAMINE,
	XRTTBL_SET_XMSTRING
} XrtTblXmStringSet;
#define XrtTblXmStringSet unsigned char

#ifdef __QNX__
#define XrtTblValueType			int
#define XrtTblDrawPSarg			int
#endif

#define FIT_TO_PAGE         0.0
#define FIT_TO_PAGE_WIDTH  -1.0
#define FIT_TO_PAGE_HEIGHT -2.0

/**
 * Used to hold PostScript printing argument name-value pairs
 */
typedef struct {
	XrtTblDrawPSarg name;			/**< XrtTblDrawPSarg enumeration */
	XtArgVal value;					/**< The value for this argument */
} XrtTblPSarg;

/**
 * Sets the name and value members of an XrtTblPSarg strcuture
 * \param arg The XrtTblPSarg structure to update
 * \param n The new value of the name member
 * \param v the new value (as an XtArgVal) of the value member
 */
#define XrtTblSetPSarg(arg, n, v) \
    ((void)( (arg).name = (n), (arg).value = (XtArgVal)(v) ))

/**
 * Structure used by XrtTblSortTable()
 */
typedef struct {
	Widget table;					/**< The XRT/table widget */
	int row;						/**< row of the cell being examined */
	int column;						/**< column of the cell being examined */
	String string;					/**< data in the cell being examined */
} XrtTblCompareStruct;

/**
 * A list of XmStrings
 */
typedef struct {
	int length;						/**< number of elements in the list */
	XmString *list;					/**< array (<b>not</b> NULL terminated) of XmStrings */
} XrtTblXmStringList;

/**
 * Used in the validation of cell with non-standard data types
 */
typedef struct {
	int type;						/**< the data type */
	XtCallbackProc routine;         /**< function pointer to the validation routine */
} XrtTblDataTypeRoutine;

/**
 * This structure holds the cell data displayed in the table
 */
typedef struct {
	int rows;						/**< number of rows in the data structure */
	XrtTblXmStringSet set_mode;     /**< the XrtTblXmStringSet mode for this structure*/
	XrtTblXmStringList **values;	/**< 2-d array of XrtTblXmStringList (row major order) */
} XrtTblCellValues;

/**
 * Structs used in series
 */
typedef struct {
	int row;						/**< row */
	int column;                     /**< column */
} XrtTblContext;

/**
 * Definition for a series type of ArgList
 */
typedef struct {
	XrtTblContext context;			/**< context this applies to */
	ArgList value;                  /**< list of XtArgVal's */
	int num_args;                   /**< number of elements in \c value */
} XrtTblArgListValue;

/**
 * Definition for a series type of Boolean
 */
typedef struct {
	XrtTblContext context;			/**< context this applies to */
	Boolean value;					/**< Boolean value */
} XrtTblBooleanValue;

/**
 * Definition for a series type of Color
 */
typedef struct {
	XrtTblContext context;			/**< context this applies to */
	/**
	 * Color values for this context
	 */
	struct {
		String name;				/* Color name */
		Pixel pixel;				/* Allocated pixel */
		Pixel top_shadow;			/* Top shadow color */
		Pixel bottom_shadow;		/* Bottom shadow color */
	} value;
} XrtTblColorValue;

/**
 * Definition for a series type of FontList
 */
typedef struct {
	XrtTblContext context;			/**< context this applies to */
	/**
	 * Fontlist values fo this context
	 */
	struct {
		XmFontList 		fontList;
		Dimension 		width, height;	/* Maximum of all fonts in list */
		XmStringCharSet *tags;
		XmFontListEntry *entries;
		int 			num_entries;
	} value;
} XrtTblFontListValue;

/**
 * Definition for a series type of integer
 */
typedef struct {
	XrtTblContext context;		/**< context this applies to */
	int value;					/**< int value for this context */
} XrtTblIntValue;

/**
 * Definition for a series type of Pixel
 */
typedef struct {
	XrtTblContext context;		/**< context this applies to */
	int width;					/**< Pixmap width */
	int height;                 /**< Pixmap height */
	int depth;                  /**< Pixmap depth */
	Pixmap value;               /**< The actual Pixmap */
} XrtTblPixmapValue;

/**
 * Definition for a series type of Pointer
 */
typedef struct {
	XrtTblContext context;		/**< context this applies to */
	XtArgVal value;				/**< the pointer value */
} XrtTblPointerValue;

/**
 * Defines a range (rectangular) of cells
 */
typedef struct {
	int start_row;				/**< staring row */
	int start_column;           /**< staring column */
	int end_row;                /**< end row */
	int end_column;             /**< end column */
} XrtTblRange;

/**
 * Definition for a series type of Picklist
 */
typedef struct {
	XrtTblContext	context; 	/**< context this applies to */
	/** the pixelist value for this context */
	union {
		struct tm **d;
		double 	*f;
		double 	*c;
		int		*i;
		String	*s;
	} value;
	XrtTblDataType	type;		/**< the type of picklist in \c value */
} XrtTblPickListValue;

/**
 * Definition for a series type of String
 */
typedef struct {
	XrtTblContext context;		/**< context this applies to */
	String value;				/**< String value for this context */
} XrtTblStringValue;

/**
 * Definition of a widget class (used for widget cloning)
 */
typedef struct {
	String name;				/**< String name of the widget */
	WidgetClass *widget_class;	/**< The actual WidgetClass */
} XrtTblWidgetClass;

/**
 * A widget position in a table. This is used by the constraint resources
 */
typedef struct {           	
	Widget widget;				/**< The widget */
	int row;                	/**< row the widget is in*/
	int column;        			/**< column the widget is in */
	Window parent_window;		/**< Current parent window */
	Boolean moved;          	/**< Whether or not the widget was recently moved */
} XrtTblWidgetPos;

/**
 * Definition for a series type of Widget. This is used in widget cloning
 */
typedef struct {
	XrtTblContext context;		/**< context this applies to */
	Window parent_window;		/**< Current parent window */
	/** Information about the widget */
	struct {
		Widget widget;
		int width, height;		/* Preferred size */
		XrtTblWidgetPos *list;	/* Currently created widgets */
		int num_list;
		String resource_string;	/* Temporary storage used internally */
	} value;
} XrtTblWidgetValue;

/**
 * A single (generic) entry in a series
 */
typedef union {
	XrtTblArgListValue arg;		/**< series is XrtTblArgListValue */
	XrtTblBooleanValue b;       /**< series is XrtTblBooleanValue */
	XrtTblColorValue color;		/**< series is XrtTblColorValue */
	XrtTblFontListValue f;		/**< series is XrtTblFontListValue */
	XrtTblIntValue i;			/**< series is XrtTblIntValue */
	XrtTblPickListValue pl;		/**< series is XrtTblPickListValue */
	XrtTblPixmapValue pm;		/**< series is XrtTblPixmapValue */
	XrtTblPointerValue p;		/**< series is XrtTblPointerValue */
	XrtTblStringValue s;		/**< series is XrtTblStringValue */
	XrtTblWidgetValue w;		/**< series is XrtTblWidgetValue */
} XrtTblAnyValue;

/**
 * The description of a series.
 */
typedef struct {
	XrtTblValueType type;		/**< value type */
	String name;				/**< resource name */
	int last_index;				/**< index of last found item in list */
	int length;					/**< number elements in list */
	XrtTblAnyValue **list;		/**< list */
} XrtTblSeries;

/**
 * Function type for something or other
 */
typedef XmString (*XrtTblXmStringProc) (
#ifndef _NO_PROTO
	Widget table, int row, int column
#endif
);

/**
 * Function type for a routine converting XRT/table data to an external type
 */
typedef Boolean (*XrtTblExportConvertProc) (
#ifndef _NO_PROTO
	Widget table,			/* The table widget */
	String target,          /* Name of target type */
	XrtTblRange *range,     /* Region of operation */
	String *processed,		/* list of targets already processed */
	XtPointer *data,        /* Returned, pointer to converted data */
	unsigned long *data_len /* Returned, length of allocated data */
#endif
);

/**
 * Function type for a routine converting external data to XRT/table data
 */
typedef Boolean (*XrtTblImportConvertProc) (
#ifndef _NO_PROTO
	Widget table,
	String target,          /* Name of target type */
	XrtTblContext *context, /* Region of operation */
	String *processed,		/* list of targets already processed */
	Boolean insert,         /* insert data if possible */
	XtPointer data,         /* pointer to data to import */
	unsigned long data_len  /* length of data to import */
#endif
);

/**
 * Function type required by custom import/export procedures.
 */
typedef void (*XrtTblImportExportConvertProc) (
#ifndef _NO_PROTO
	void
#endif
);

/**
 * Structure passed to an XmNxrtTblCellValueCallback.
 */
typedef struct {
	XrtTblReason reason;		/**< Reason this calllback was called \a (read only) */
	XEvent *event;				/**< X event that trigger it \a (read only) */
	int row;                    /**< Row requested \a (read only) */
	int column;					/**< Column requested \a (read only) */
	XmString string;			/**< String to XmString to be displayed \a (read/write) */
	Boolean store;				/**< Store this string in the table? Initially False */
	Boolean free_string;		/**< Free the string after use? Initially True */
} XrtTblCellValueCallbackStruct, XrtTblLabelCreateCallbackStruct;

/**
 * Union passed to the context value callback.
 * \sa XrtTblContextValueCallbackStruct
 */
typedef union {
	XrtTblAlignment alignment;
	ArgList arglist;
	Pixel background;
	XrtTblBorderSides border_sides;
	XrtTblBorderType border_type;
	Pixel bottom_shadow;
	int	char_height;
	int	char_width;
	Pixmap clip_pixmap;
	XrtTblDataType datatype;
	Boolean	editable;
	ArgList	field_arglist;
	Pixel foreground;
	int	maxlength;
	Boolean multiline;
	XtPointer picklist;
	int	pixel_height;
	int	pixel_width;
	Pixmap pixmap;
	XrtTblPixmapLayout pixmap_layout;
	Boolean pixmap_shadow;
	String ps_fontlist;
	XrtTblCase string_case;
	Boolean sensitive;
	Pixel top_shadow;
	XtPointer userdata;
	Boolean widget_shadow;
	Boolean wordwrap;
} XrtTblContextValue;

/**
 * Structure passed to the context value callback.
 */
typedef struct {
	XrtTblReason reason;		/**< reason this callback was called */
	int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
	XEvent *event;				/**< X event that trigger it \a (read only) */
	XrtTblAction action;
	XrtTblContextReason context_reason;
	XrtTblContextValue value;			/**< read/write */
} XrtTblContextValueCallbackStruct;

/**
 * Structure passed to the widget create callback
 */
typedef struct {
    XrtTblReason reason;		/**< reason this callback was called */
	XEvent *event;				/**< X event that trigger it \a (read only) */
    int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
	Widget parent;
	WidgetClass widget_class;	/**< If a Motif widget */
	String class_name, name;
	Widget clone_source;		/**< If cloning a widget */
	Widget new_widget;			/**< read/write */
} XrtTblCreateWidgetCallbackStruct;

/**
 * Structure passed to the create widget callback
 */
typedef struct {
    XrtTblReason reason;		/**< reason this callback was called */
	XEvent *event;				/**< X event that trigger it \a (read only) */
    int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
	Widget clone_source;		/**< If cloning a widget */
	Widget widget;				/**< read/write */
} XrtTblDisplayWidgetCallbackStruct;

/**
 * Structure passed to the enter cell cellback
 */
typedef struct {
    XrtTblReason reason;		/**< reason this callback was called */
    XEvent *event;				/**< X event that trigger it \a (read only) */
    String *params;
    Cardinal num_params;
    int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
    Boolean doit;				/**< read/write */
} XrtTblEnterCellCallbackStruct;

/**
 * Structure passed to the export callback
 */
typedef struct {
	XrtTblReason reason;		/**< reason this callback was called */
	XEvent *event;				/**< X event that trigger it \a (read only) */
	int row;                    /**< Row requested \a (read only) */
	int column;					/**< Column requested \a (read only) */
	String target;
	Boolean internal;
	XrtTblRange   range;     /**< read/write */
	unsigned char operation; /**< read/write XmMOVE or XmCOPY */
	Boolean doit;            /**< read/write */
	Boolean bell;            /**< read/write */
} XrtTblExportCallbackStruct;

/**
 * Structure passed to the expose callback
 */
typedef struct {
	XrtTblReason reason;		/**< reason this callback was called */
	XEvent *event;				/**< X event that trigger it \a (read only) */
	XrtTblRange	range;
} XrtTblExposeCallbackStruct;

/**
 * Structure passed to the import callback
 */
typedef struct {
	XrtTblReason reason;		/**< reason this callback was called */
	XEvent *event;				/**< X event that trigger it \a (read only) */
	int row;                    /**< Row requested \a (read only) */
	int column;					/**< Column requested \a (read only) */
	String target;
	Boolean internal;
	unsigned char operation; /**< read/write XmMOVE or XmCOPY */
	unsigned char dropSiteStatus;   /**< read/write */
	Boolean insert;          /**< read/write */
	Boolean doit;            /**< read/write */
	Boolean bell;            /**< read/write */
} XrtTblImportCallbackStruct;

/**
 * Structure defining an import or an export target and the associated
 * converison routine.
 */
typedef struct {
	String target;
	XrtTblImportExportConvertProc converter;
} XrtTblImportExportStruct;

/**
 * Structure passed to the print callback
 */
typedef struct {
	int	reason;	
	XEvent *event;				/**< X event that trigger it \a (read only) */
	XrtTblRange	**range;
	int current_page;
	int total_pages;
	int across_pages;
	int down_pages;
	String header, footer;		/**< read/write */
	FILE *fp;					/**< read/write */
	int	page_number;			/**< read/write */
	Boolean	doit;				/**< Initially True */
	Boolean	write_file_header; 	/**< True if first page */
	Boolean	write_file_trailer;	/**< True if last page */
} XrtTblPrintCallbackStruct;

/**
 * Structure passed to the print widget callback
 */
typedef struct {
	int	reason;
	XEvent *event;				/**< X event that trigger it \a (read only) */
	Widget widget;
	FILE *fp;
	int current_page;
	int	page_number;
	int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
	Boolean	doit;				/**< Initially True */
} XrtTblPrintWidgetCallbackStruct;

/**
 * Structure passed to the resize callback
 */
typedef struct {
	XrtTblReason reason;		/**< reason this callback was called */
	XEvent *event;				/**< X event that trigger it \a (read only) */
	Dimension width, height;
	Dimension visible_width, visible_height;
} XrtTblResizeCallbackStruct;

/**
 * Structure defining a mapping between an X font and a PS font
 */
typedef struct {
	String font_name;
	String tag;
	String PS_font;
	double point_size;
} XrtTblPSFontMap;

/**
 * Structure passed to a resize cell callback
 */
typedef struct {
    XrtTblReason reason;		/**< reason this callback was called */
    XEvent *event;				/**< X event that trigger it \a (read only) */
    String *params;
    Cardinal num_params;
    int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
	int current_row_height, current_column_width;
	int new_row_height, new_column_width;	/**< read/write */
    Boolean doit;							/**< read/write */
} XrtTblResizeCellCallbackStruct;

/**
 * Structure passed to a scroll callback
 */
typedef struct {
    XrtTblReason reason;		/**< reason this callback was called */
    XEvent *event;				/**< X event that trigger it \a (read only) */
	unsigned char direction;
	int new_value;
	String	preview_text;
	XmScrollBarCallbackStruct *sb_cbs;
} XrtTblScrollCallbackStruct;

/**
 * Structure passed to a select callback
 */
typedef struct {
    XrtTblReason reason;		/**< reason this callback was called */
    XEvent *event;				/**< X event that trigger it \a (read only) */
    String *params;
    Cardinal num_params;
	int range_index;
	XrtTblRange *range;
    int row;					/**< row for the callback */
	int column;                 /**< column for the callback read/write */
	int	click_count;			/**< read/write */
    Boolean doit;				/**< read/write */
} XrtTblSelectCallbackStruct;

/**
 * Structure passed to a sort callback
 */
typedef struct {
    XrtTblReason reason;		/**< reason this callback was called */
    XEvent *event;				/**< X event that trigger it \a (read only) */
	int column;					/**< column being sorted */
	XrtTblCompareStruct *data;
	int num_rows;
} XrtTblSortCallbackStruct;

/**
 * Structure passed to an enter cell callback
 */
typedef struct {
	XrtTblReason reason;		/**< reason this callback was called */
	XEvent *event;				/**< X event that trigger it \a (read only) */
	int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
	XrtTblBorderSides sides;
	Boolean enter_cell;
	Cursor old_cursor;
	Cursor new_cursor;			/**< read/write */
} XrtTblTrackCursorCallbackStruct;

/**
 * Structure passed to a traverse cell callback
 */
typedef struct {
    XrtTblReason reason;		/**< reason this callback was called */
    XEvent *event;				/**< X event that trigger it \a (read only) */
    String *params;
    Cardinal num_params;
	int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
    int next_row;				/**< read/write */
	int next_column;			/**< read/write */
} XrtTblTraverseCellCallbackStruct;

/**
 * Structure passed to a validate cell callback
 */
typedef struct {
    XrtTblReason reason;		/**< reason this callback was called */
	XEvent *event;				/**< X event that trigger it \a (read only) */
    int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
	Boolean value_changed;
	XrtTblDataType datatype;
	XtArgVal *converted_value;
	XtPointer user_data;
    String value;				/**< read/write */
    Boolean doit;				/**< read/write */
    Boolean bell;				/**< read/write */
} XrtTblValidateCellCallbackStruct;

/**
 * Strcuture passed to a widget set values callback
 */
typedef struct {
	int	reason;
	XEvent *event;				/**< X event that trigger it \a (read only) */
	int row;					/**< row for the callback */
	int column;                 /**< column for the callback */
	Widget widget;
	Arg	*arglist;
	int	num_arglist;
	Boolean	doit;				/**< initially True */
} XrtTblWidgetSetValueCallbackStruct;


/*
 * XrtTable externs for application accessible functions
 */
/**
 * Returns True is w is an XRT/table widget or a subclass of an XRT/table widget
 * \param w The widget to examine
 * \sa XtIsXrtTable
 */
#define IsXrtTable(w) XtIsSubclass((w), xtXrtTableWidgetClass)
/**
 * Returns True is w is an XRT/table widget or a subclass of an XRT/table widget
 * \param w The widget to examine
 * \sa IsXrtTable
 */
#define XtIsXrtTable(w) XtIsSubclass((w), xtXrtTableWidgetClass)

#define XrtTblCellValuesDestroy XrtTblDestroyCellValues

#if (defined(_NO_PROTO) && !(defined(__pyrsoft)) && !defined(DEC_ULTRIX))
#if KEY
extern int 	XrtTblGetKey();
#endif
extern Boolean 			XrtTblAddColumns();
extern void 			XrtTblAddCallback();
extern Boolean 			XrtTblAddRows();
extern Boolean 			XrtTblCancelEdit();
extern Boolean 			XrtTblCommitEdit();
extern Boolean 			XrtTblDeleteRows();
extern XrtTblCellValues *XrtTblGetCellValues();
extern Boolean 			XrtTblTraverseToCell();
extern void 			XrtTblCheckIsBoolean();
extern Boolean 			XrtTblCheckIsEmpty();
extern void 			XrtTblCheckIsDouble();
extern void 			XrtTblCheckIsFloat();
extern void 			XrtTblCheckIsInt();
extern void 			XrtTblCheckDispatcher();
extern XrtTblCellValues *XrtTblCellValuesCopy();
extern XmString 		XrtTblCreateSpreadsheetLabel();
extern void 			XrtTblSetAllCursors();
extern void 			XrtTblRestoreAllCursors();
extern String 			XrtTblCvtEnumToString();
extern Boolean 			XrtTblCvtPixelToString();
extern String 			XrtTblCvtXmStringToString();
extern XmString 		XrtTblCvtStringToXmString();
extern Boolean 			XrtTblDeleteColumns();
extern int 				XrtTblDrawPS();
extern void 			XrtTblEnableXrtField();
extern XrtTblRange 		**XrtTblRangeListCopy();
extern void 			XrtTblRangeListFree();
extern XrtTblRange 		**XrtTblRangeListAdd();
extern XrtTblRange 		**XrtTblRangeListDelete();
extern int 				XrtTblRangeListFind();
extern int 				XrtTblRangeListFindRange();
extern Boolean 			XrtTblFlash();
extern Boolean 			XrtTblRepaintRange();
extern Boolean 			XrtTblSyncScrolling();
extern void 			XrtTblSetPreviewProperties();
extern void 			XrtTblGetPreviewProperties();
extern Boolean 			XrtTblEventToRowCol();
extern Widget 			XrtTblGetXrtFieldByType();
extern Boolean 			XrtTblGetRowColByWidget();
extern Boolean 			XrtTblGetCellDimensions();
extern Boolean 			XrtTblGetRowColLocation();
extern Boolean 			XrtTblGetCellValuesSize();
extern Boolean 			XrtTblGetCurrentCell();
extern Boolean 			XrtTblGetRangeSize();
extern Boolean 			XrtTblGetSelectedRange();
extern Widget 			XrtTblGetWidgetByRowCol();
extern XmString 		XrtTblGetCell();
extern void 			XrtTblSetCell();
extern Boolean 			XrtTblIsCellSelected();
extern Boolean 			XrtTblIsCellVisible();
extern Boolean 			XrtTblIsCellTraversable();
extern Boolean 			XrtTblMakeCellVisible();
extern Boolean 			XrtTblMoveColumns();
extern Boolean 			XrtTblMoveRows();
extern Boolean 			XrtTblGetSpanByRowCol();
extern Boolean 			XrtTblSeriesIterate();
extern void 			XrtTblSeriesSetValue();
extern Boolean 			XrtTblSetCellValues();
extern XrtTblRange 		*XrtTblSetRange();
extern Boolean 			XrtTblSortTable();
extern int 		    	XrtTblVaDrawPS();
extern Boolean 			XrtTblReadResources();
extern void 			XrtTblRemoveCallback();
extern void 			XrtTblRemoveAllCallbacks();
extern Boolean 			XrtTblWriteResources();
extern void 			XrtTblSetValues();
extern void 			XrtTblVaSetValues();
extern void 			XrtTblSetXmStringConverter();
extern Boolean 			XrtTblWriteAscii();
extern Boolean 			XrtTblWriteSylk();
extern Widget 			XmCreateXrtTable();
extern XrtTblCellValues *XrtTblGet3dData();
extern XrtTblCellValues *XrtTblGetGraphData();
extern XrtTblCellValues *XrtTblReadAscii();
extern XrtTblContext 	*XrtTblSetContext();
extern XrtTblSeries 	*XrtTblSeriesCopy();
extern XrtTblSeries 	*XrtTblSeriesCreate();
extern int 				XrtTblMrmInitialize();
extern int 				XrtTblSeriesFind();
extern void 			XrtTblDestroyCellValues();
extern void 			XrtTblSeriesDestroy();
extern void 			XrtTblSeriesDelete();
extern void 			XrtTblSeriesMoveColumns();
extern void 			XrtTblSeriesMoveRows();
extern void 			XrtTblSetReverseConverters();
extern void 			XrtTblSeriesAdd();
extern void 			XrtTblSeriesAddValue();
extern Boolean 			XrtTblXYtoRowCol();
extern XrtTblImportExportStruct **XrtTblImportExportListCopy();
extern void 			XrtTblImportExportListDestroy();
extern XrtTblImportExportStruct **XrtTblImportExportListDelete();
extern XrtTblImportExportStruct **XrtTblImportExportListAdd();

#else /* _NO_PROTO */

#if defined(__cplusplus)
extern "C" {
#endif

#if KEY
extern int XrtTblGetKey(void);
#endif

/**
 * Standard Motif style function to create an XRT/table.
 * @param parent The parent of the XRT/table widget to be created
 * @param name The name to give the newly created XRT/table widget
 * @param arglist List of XrtArgVal resource/value pairs to provide to table
 *                on creation. This can be NULL
 * @param nargs Number of elements in \c arglist
 * @return The newly created XRT/table widget or NULL if the table could not be
 *         created.
 */
extern Widget XmCreateXrtTable(Widget parent, String name,
							   Arg *arglist, int nargs);
extern int XrtTblMrmInitialize(void);
extern void XrtTblAddCallback(Widget w, String name,
							  XtCallbackProc cb, XtPointer tag);
extern void XrtTblRemoveCallback(Widget w, String name,
								 XtCallbackProc cb, XtPointer tag);
extern void XrtTblRemoveAllCallbacks(Widget w, String name);
extern Boolean XrtTblAddColumns(Widget w, int position,
		int num_columns, Boolean shift_labels,
		void **values, int num_values);
extern Boolean XrtTblAddRows(Widget w, int position,
				 int num_rows, Boolean shift_labels,
				 void **values, int num_values);
extern void XrtTblCheckIsBoolean(Widget w, XtPointer, XtPointer);
extern Boolean XrtTblCheckIsEmpty(String string);
extern void XrtTblCheckIsDouble(Widget w, XtPointer, XtPointer);
extern void XrtTblCheckIsFloat(Widget w, XtPointer, XtPointer);
extern void XrtTblCheckIsInt(Widget w, XtPointer, XtPointer);
extern void XrtTblCheckDispatcher(Widget table, XtPointer, XtPointer cbs);
extern XrtTblCellValues *XrtTblCellValuesCopy(XrtTblCellValues *cells);
extern Boolean XrtTblCancelEdit(Widget w, Boolean unmap);
extern Boolean XrtTblCommitEdit(Widget w, Boolean unmap);
extern int XrtTblDrawPS(Widget table, FILE *file,
						XrtTblPSarg *arglist, int argcount);
#ifdef ultrix
extern int XrtTblVaDrawPS();
#else
extern int XrtTblVaDrawPS(Widget table, FILE *fp, ...);
#endif
extern void XrtTblEnableXrtField(void);
extern Widget XrtTblGetXrtFieldByType(Widget table, XrtTblDataType type);
extern Boolean XrtTblReadResources(Widget table, String filename);
extern Boolean XrtTblWriteResources(Widget w, FILE *fp, String prefix, Boolean write_inherited);
extern void XrtTblSetXmStringConverter(void);
extern void XrtTblSetValues(Widget table, ArgList list, int	argcount);
extern void XrtTblVaSetValues(Widget table, ...);
extern XrtTblRange **XrtTblRangeListCopy(XrtTblRange **list);
extern Boolean XrtTblFlash(Widget table, XrtTblContext *, int count,
		   String bg_color, String fg_color,
		   unsigned long on_duration, unsigned long off_duration);
extern void XrtTblRangeListFree(XrtTblRange **list);
extern XrtTblRange **XrtTblRangeListAdd(XrtTblRange **list,
										int pos, XrtTblRange *range);
extern XrtTblRange **XrtTblRangeListDelete(XrtTblRange **list, int pos);
extern int XrtTblRangeListFind(XrtTblRange ** range, int row, int column);
extern int XrtTblRangeListFindRange(XrtTblRange **range, XrtTblRange *request);
extern Boolean XrtTblCvtPixelToString(Widget w, Pixel value, String string);
extern String XrtTblCvtXmStringToString(const XmString string);
extern XmString XrtTblCvtStringToXmString(const String string);
extern String XrtTblCvtEnumToString(int value, String restype);
extern Boolean XrtTblDeleteColumns(Widget w, int position,
								   int num_columns, Boolean shift_labels);
extern Boolean XrtTblDeleteRows(Widget w, int position,
								int num_rows, Boolean shift_labels);
extern void XrtTblDestroyCellValues(XrtTblCellValues *cells);
extern Boolean XrtTblTraverseToCell(Widget w,
							  int row, int column, Boolean select);
extern Boolean XrtTblEventToRowCol(Widget w, XEvent *event,
								   int *row, int *column);
extern XrtTblCellValues *XrtTblGetCellValues(Widget w,
	   int start_row, int start_column, int	end_row, int end_column,
	   Boolean convert_to_String);
extern Boolean XrtTblGetCellDimensions(Widget w, int row, int column,
	 int *pixel_width, int *pixel_height, int *char_width, int *char_height);
extern Boolean XrtTblGetCurrentCell(Widget w, int *row, int *column);
extern Boolean XrtTblGetRangeSize(Widget w, int row1, int col1,
				   int row2, int col2, int *width, int *height);
extern Boolean XrtTblGetSelectedRange(Widget, int pos, XrtTblRange *range);
extern void XrtTblSeriesSetValue(XrtTblSeries *, int position,
								 XrtTblContext *context, XtArgVal value);
extern void XrtTblSeriesDelete(XrtTblSeries *, int position);
extern XrtTblCellValues *XrtTblGetGraphData(const void *data,
											const char *format);
extern XrtTblCellValues *XrtTblGet3dData(const void *data, const char *format);
extern Boolean XrtTblGetCellValuesSize(XrtTblCellValues *cells,
						int *rows, int *columns, int *longest_row);
extern Boolean XrtTblGetRowColByWidget(Widget w, Widget *table,
									 int *row, int *column);
extern Widget XrtTblGetWidgetByRowCol(Widget w, int row, int column);
extern XmString XrtTblGetCell(Widget w, int row, int column);
extern void XrtTblSetCell(Widget w, int row, int column, XmString value,
						  Boolean validate, Boolean redraw);
extern Boolean XrtTblIsCellVisible(Widget w, int row, int column);
extern Boolean XrtTblIsCellSelected(Widget w, int row, int column,
									int *range_index, XrtTblRange *range);
extern Boolean XrtTblIsCellTraversable(Widget w, int row, int column);
extern Boolean XrtTblMakeCellVisible(Widget w, int row, int column);
extern Boolean XrtTblMoveColumns(Widget w, int position,
			int num_columns, int destination, Boolean shift_labels);
extern Boolean XrtTblMoveRows(Widget w, int position,
			int num_rows, int destination, Boolean shift_labels);
extern XrtTblCellValues *XrtTblReadAscii(Widget w, FILE *fp, char delimiter);
extern Boolean XrtTblRepaintRange(Widget table, XrtTblRange *range);
extern Boolean XrtTblGetRowColLocation(Widget w, int row, int column,
   Window *window, int *table_x, int *table_y, int *window_x, int *window_y);
extern Boolean XrtTblSyncScrolling(Widget w1, Widget w2, int orientation);
extern void XrtTblSetPreviewProperties(Widget w, Pixel foreground, Pixel background,
							XmFontList fontlist, XrtTblBorderType border);
extern void XrtTblGetPreviewProperties(Widget w, Pixel *foreground, Pixel *background,
							XmFontList *fontlist, XrtTblBorderType *border);
extern XrtTblSeries * XrtTblSeriesCreate(XrtTblValueType type);
extern XrtTblSeries * XrtTblSeriesCopy(XrtTblSeries *series);
extern int XrtTblSeriesFind(XrtTblSeries *, int row, int column);
extern void XrtTblSeriesDestroy(XrtTblSeries *series);
extern Boolean XrtTblSeriesIterate(XrtTblSeries *series, int *position,
     int *row, int *column, XtArgVal *value);
extern void XrtTblSeriesAdd(XrtTblSeries *series,
							XrtTblContext *context, XtArgVal value);
extern void XrtTblSeriesAddValue(XrtTblSeries *series, int position,
								 XtArgVal value);
extern void XrtTblSetReverseConverters(void);
extern Boolean XrtTblGetSpanByRowCol(Widget w, int row, int column,
									 XrtTblRange *range);
extern Boolean XrtTblSortTable(Widget w, int column,
		int (*compare) (const void *, const void *));
extern void XrtTblSeriesMoveColumns(XrtTblSeries *,
									int from, int num, int to);
extern void XrtTblSeriesMoveRows(XrtTblSeries *,
								 int from, int num, int to);
extern Boolean XrtTblSetCellValues(Widget w,
   int start_row, int start_column, XrtTblCellValues *values, Boolean resize);
/**
 * Defines a context for use when specifying the XmNxrtTblContextResource.
 * Since this procedure returns a pointer to static, storage, the pointer
 * must <b>not</b> be freed.
 * @param row The row value of the returned XrtTblContext
 * @param column The column value of the returned XrtTblContext.
 * @return Pointer to a static XrtTblContext structure containing the
 *         provided \c row and \c column values.
 *
 * In addition to a cell index, \c row and \c column can also be assigned
 * special values:
 * \arg XRTTBL_ALL all cells and labels in a row or column
 * \arg XRTTBL_LABEL a row or column label
 * \arg XRTTBL_ALLCELLS all cells (but not labels) in a row or column
 */
extern XrtTblContext * XrtTblSetContext(int row, int column);
extern XrtTblRange * XrtTblSetRange(int start_row, int start_column,
									int end_row, int end_column);
extern Boolean XrtTblWriteAscii(Widget w, FILE *fp, char delimiter,
								XrtTblRange *range_ptr);
extern Boolean XrtTblWriteSylk(Widget w, FILE *fp, XrtTblRange *range_ptr);
extern Boolean XrtTblXYtoRowCol(Widget w, int x, int y, int *row, int *column);
extern XmString XrtTblCreateSpreadsheetLabel(Widget w, int row, int column);
extern void XrtTblSetAllCursors(Widget w, Cursor cursor);
extern void XrtTblRestoreAllCursors(Widget w);
extern XrtTblImportExportStruct
	**XrtTblImportExportListCopy(XrtTblImportExportStruct **ie_list);
extern void XrtTblImportExportListDestroy(XrtTblImportExportStruct
										  **ie_list);
extern XrtTblImportExportStruct
	**XrtTblImportExportListDelete(XrtTblImportExportStruct **ie_list,
								   String target);
extern XrtTblImportExportStruct **
	XrtTblImportExportListAdd(XrtTblImportExportStruct **ie_list,
							  int position, XrtTblImportExportStruct
							  *importExportElement);

#if defined(__cplusplus)
}
#endif

#endif /* _NO_PROTO */

#endif /* _XrtTable_h */
