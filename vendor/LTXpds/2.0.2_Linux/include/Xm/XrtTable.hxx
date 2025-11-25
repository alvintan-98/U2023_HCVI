/*
 * Copyright (c) 2000, KL GROUP INC.
 * ALL RIGHTS RESERVED
 *
 * This file is provided for demonstration and educational uses only.
 * Permission to use, copy, modify and distribute this file for
 * any purpose and without fee is hereby granted, provided that the
 * above copyright notice and this permission notice appear in all
 * copies, and that the name of KL Group not be used in advertising
 * or publicity pertaining to this material without the specific,
 * prior written permission of an authorized representative of
 * KL Group.
 *
 * KL GROUP MAKES NO REPRESENTATIONS AND EXTENDS NO WARRANTIES, EX-
 * PRESS OR IMPLIED, WITH RESPECT TO THE SOFTWARE, INCLUDING, BUT
 * NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
 * FITNESS FOR ANY PARTICULAR PURPOSE, AND THE WARRANTY AGAINST IN-
 * FRINGEMENT OF PATENTS OR OTHER INTELLECTUAL PROPERTY RIGHTS.  THE
 * SOFTWARE IS PROVIDED "AS IS", AND IN NO EVENT SHALL KL GROUP OR
 * ANY OF ITS AFFILIATES BE LIABLE FOR ANY DAMAGES, INCLUDING ANY
 * LOST PROFITS OR OTHER INCIDENTAL OR CONSEQUENTIAL DAMAGES
 * RELATING TO THE USE OF THIS SOFTWARE.
 */

/** \file XrtTable.hxx
 * XRT/table C++ wrapper class definition.
 * \version 5.4
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#ifndef _XrtTable_hxx
#define _XrtTable_hxx

#include <Xm/XrtTable.h>

#ifdef XRTTABLE_CXX
static char	sccsid_h[] = "@(#)XrtTable.hxx	5.4	00/03/21	KL Group Inc.";
#endif

// Token pasting macro:
// NOTE: If you are using older CC compiler from Sun, then use
// -DTOKEN_PASTING_BROKEN in the Makefile

#ifdef TOKEN_PASTING_BROKEN
#	define XRTTBL_NAME2(a,b) a/**/b
#else
#	define XRTTBL_NAME2(a,b) a##b
#endif

// Set, Get resource
#define XRTTBL_SG_RESOURCE(NAME,TYPE) 	\
  void XRTTBL_NAME2(set,NAME) (TYPE val) { \
    XtSetArg(args[0], XRTTBL_NAME2(XmNxrtTbl,NAME), val); \
	XtSetValues(widget, args, 1); \
  } \
  TYPE XRTTBL_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; \
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTTBL_NAME2(XmNxrtTbl,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

// Get resource
#define XRTTBL_G_RESOURCE(NAME,TYPE) 	\
  TYPE XRTTBL_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; 	\
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTTBL_NAME2(XmNxrtTbl,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }

//This is used for casting static methods that are being pass in
//sortTable(int column, int (*compare)(const void *, const void *))
extern "C" {
typedef int(*Compare_sortTable)(const void*, const void*);
}


/**
 * A base class for any XRT/table widget class wrappers.
 * The protected member \c widget is the widget that this class is
 * wrapped around and that all the member functions operate on.
 */
class XrtTableBase
{
public:
	/** Empty constructor. */
	XrtTableBase() {}
	/** Empty destructor. */
	~XrtTableBase() {}
	
	/*----------------------------------------------------------------
	 * Widget Routines, Nothing Specific to an XRT/table widget.
	 ----------------------------------------------------------------*/
	
	/**
	 * Add a callback to the widget.
	 * This member function will call XtAddCallback() on the widget with
	 * the provided parameters.
	 * \param name The name of the callback (of the form XmN....).
	 * \param callback The callback procedure to be called.
	 * \param client_data Any extra data to be passed to the callback
	 *        routine. Can be NULL.
	 */
	void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
	{
		XtAddCallback(widget, name, callback, client_data);
	}
	
	/**
	 * Call XtDestroyWidget() on the internal widget.
	 */
	void destroy(void)			{ XtDestroyWidget(widget); }
	/**
	 * Calls XtDisplay() on the internal widget.
	 * \return The Display thie widget is attached to.
	 */
	Display * getDisplay(void) 	{ return XtDisplay(widget); }
	/**
	 * Calls XtName() on the internal widget.
	 * \return The name given to \c widget at creation time.
	 */
	String getName(void)		{ return XtName(widget); }
	/**
	 * Calls XtParent() on the internal widget.
	 * \return The parent of \c widget.
	 */
	Widget getParent(void)		{ return XtParent(widget); }
	/**
	 * Calls XtIsManaged() on the internal widget.
	 * \return \c True is \c widget is managed and \c False if it is not.
	 */
	Boolean isManaged(void)		{ return XtIsManaged(widget); }
	/**
	 * Calls XtIsRealized() on the internal widget.
	 * \return \c True is \c widget is realized and \c False if it is not.
	 */
	Boolean isRealized(void)	{ return XtIsRealized(widget); }
	/**
	 * Calls XtManageChild() on the internal widget.
	 */
	void manageChild(void)		{ XtManageChild(widget); }	
	/**
	 * Returns the internal widget.
	 */
	Widget getWidget() { return (widget); }
	
protected:
	/**
	 * The Widget this class is wrapped around.
	 */
	Widget widget;
};

/**
 * A C++ wrapper class around the XRT/table widget.
 */
class XrtTable : public XrtTableBase
{
public:

/** Constructor */
XrtTable(Widget parent, char *name, Arg *arglist, int nargs)
{
	widget = XmCreateXrtTable(parent, name, arglist, nargs);
}

// 2001-02-12, BOBG, Added constructor for case when widget has already been created
XrtTable(Widget w)
{
	widget = w;
}

/** Destructor */
~XrtTable() { XtDestroyWidget(widget); }

// RESOURCES
XRTTBL_G_RESOURCE(ClipChildren, Widget *)

XRTTBL_SG_RESOURCE(AlignmentContext,XrtTblAlignment)
XRTTBL_SG_RESOURCE(AlignmentSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(AllowCellResize,Boolean)
XRTTBL_SG_RESOURCE(AllowResize,XrtTblResize)
XRTTBL_SG_RESOURCE(ArgListContext,ArgList)
XRTTBL_SG_RESOURCE(ArgListSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(BackgroundContext,String)
XRTTBL_SG_RESOURCE(BackgroundPixelContext,Pixel)
XRTTBL_SG_RESOURCE(BackgroundSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(BorderSidesContext,XrtTblBorderSides)
XRTTBL_SG_RESOURCE(BorderSidesSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(BorderTypeContext,XrtTblBorderType)
XRTTBL_SG_RESOURCE(BorderTypeSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(BottomShadowContext,Pixel)
XRTTBL_SG_RESOURCE(CaseContext,XrtTblCase)
XRTTBL_SG_RESOURCE(CaseSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(CellValueCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(CellValueContext,XmString)
XRTTBL_SG_RESOURCE(CellValueFunc,XrtTblXmStringProc)
XRTTBL_SG_RESOURCE(CellValues,XrtTblCellValues *)
XRTTBL_SG_RESOURCE(CharHeightContext,int)
XRTTBL_SG_RESOURCE(CharHeightSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(CharWidthContext,int)
XRTTBL_SG_RESOURCE(CharWidthSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(ClipChildrenPersistent, Boolean)
XRTTBL_SG_RESOURCE(ClipPixmapContext, Pixmap)
XRTTBL_SG_RESOURCE(ClipPixmapSeries, XrtTblSeries *)
XRTTBL_SG_RESOURCE(ColumnLabelOffset,int)
XRTTBL_SG_RESOURCE(ColumnLabelPlacement,XrtTblRowPlacement)
XRTTBL_SG_RESOURCE(ColumnLabels,XrtTblXmStringList *)
XRTTBL_SG_RESOURCE(Context,XrtTblContext *)
XRTTBL_SG_RESOURCE(ContextValueCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(CreateWidgetCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(CurrencyPickListContext,double *)
XRTTBL_SG_RESOURCE(CurrencyPickListSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(CursorCorner,Cursor)
XRTTBL_SG_RESOURCE(CursorHorizontal,Cursor)
XRTTBL_SG_RESOURCE(CursorNontraversable,Cursor)
XRTTBL_SG_RESOURCE(CursorTraversable,Cursor)
XRTTBL_SG_RESOURCE(CursorVertical,Cursor)
XRTTBL_SG_RESOURCE(DataTypeContext,XrtTblDataType)
XRTTBL_SG_RESOURCE(DataTypeList,XrtTblDataTypeRoutine *)
XRTTBL_SG_RESOURCE(DataTypeSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(DatePickListContext,struct tm **)
XRTTBL_SG_RESOURCE(DatePickListSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(Debug,Boolean)
XRTTBL_SG_RESOURCE(DisplayClipArrows,Boolean)
XRTTBL_SG_RESOURCE(DisplayHorizScrollBar,XrtTblDispScrollBar)
XRTTBL_SG_RESOURCE(DisplayVertScrollBar,XrtTblDispScrollBar)
XRTTBL_SG_RESOURCE(DisplayWidgetCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(DoubleBuffer,XrtTblDoubleBuffer)
XRTTBL_SG_RESOURCE(EditableContext,Boolean)
XRTTBL_SG_RESOURCE(EditableSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(EnterCellCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(ExportCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(ExportDelimiter,String)
XRTTBL_SG_RESOURCE(ExportTargets,XrtTblImportExportStruct **)
XRTTBL_SG_RESOURCE(ExposeCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(FieldArgListContext,ArgList)
XRTTBL_SG_RESOURCE(FieldArgListSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(FloatPickListContext,double *)
XRTTBL_SG_RESOURCE(FloatPickListSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(FontListContext,XmFontList)
XRTTBL_SG_RESOURCE(FontListSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(ForegroundContext,String)
// 2000-08-25, JHJ, Missing ForegroundPixelContext resource.
XRTTBL_SG_RESOURCE(ForegroundPixelContext,Pixel)
XRTTBL_SG_RESOURCE(ForegroundSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(FrameBorderType,XrtTblBorderType)
XRTTBL_SG_RESOURCE(FrameShadowThickness,Dimension)
XRTTBL_SG_RESOURCE(FrozenColumnPlacement,XrtTblColumnPlacement)
XRTTBL_SG_RESOURCE(FrozenColumns,int)
XRTTBL_SG_RESOURCE(FrozenRowPlacement,XrtTblRowPlacement)
XRTTBL_SG_RESOURCE(FrozenRows,int)
XRTTBL_SG_RESOURCE(HorizScrollBarLeftAttachment,XrtTblAttachment)
XRTTBL_SG_RESOURCE(HorizScrollBarPlacement,XrtTblRowPlacement)
XRTTBL_SG_RESOURCE(HorizScrollBarPosition,XrtTblSBPosition)
XRTTBL_SG_RESOURCE(HorizScrollBarRightAttachment,XrtTblAttachment)
XRTTBL_SG_RESOURCE(HorizontalScrollBar,Widget)
XRTTBL_SG_RESOURCE(ImportCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(ImportDelimiter,String)
XRTTBL_SG_RESOURCE(ImportTargets,XrtTblImportExportStruct **)
XRTTBL_SG_RESOURCE(IntPickListContext,int *)
XRTTBL_SG_RESOURCE(IntPickListSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(JumpScroll,XrtTblJumpScroll)
XRTTBL_SG_RESOURCE(LabelContext,XmString)
XRTTBL_SG_RESOURCE(LabelCreateCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(LabelCreateFunc,XrtTblXmStringProc)
XRTTBL_SG_RESOURCE(LeftColumn,int)
XRTTBL_SG_RESOURCE(Location,XrtTblLocation)
XRTTBL_SG_RESOURCE(MarginHeight,Dimension)
XRTTBL_SG_RESOURCE(MarginWidth,Dimension)
XRTTBL_SG_RESOURCE(MaxLengthContext,int)
XRTTBL_SG_RESOURCE(MaxLengthSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(MinCellVisibility,int)
XRTTBL_SG_RESOURCE(MinFlexibleHeight,Dimension)
XRTTBL_SG_RESOURCE(MinFlexibleWidth,Dimension)
XRTTBL_SG_RESOURCE(Mode,XrtTblMode)
XRTTBL_SG_RESOURCE(MultilineContext,Boolean)
XRTTBL_SG_RESOURCE(MultilineSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(NumColumns,int)
XRTTBL_SG_RESOURCE(NumRows,int)
XRTTBL_SG_RESOURCE(OverflowContext,XrtTblOverflow)
XRTTBL_SG_RESOURCE(OverflowSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(PSFontListContext,String)
XRTTBL_SG_RESOURCE(PSFontListSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(PSFontMapList,XrtTblPSFontMap *)
XRTTBL_SG_RESOURCE(PixelHeightContext,int)
XRTTBL_SG_RESOURCE(PixelHeightSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(PixelWidthContext,int)
XRTTBL_SG_RESOURCE(PixelWidthSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(PixmapContext,Pixmap)
XRTTBL_SG_RESOURCE(PixmapLayoutContext,XrtTblPixmapLayout)
XRTTBL_SG_RESOURCE(PixmapLayoutSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(PixmapSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(PixmapShadowContext,Boolean)
XRTTBL_SG_RESOURCE(PixmapShadowSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(PreviewScrolling,XrtTblPreviewScroll)
XRTTBL_SG_RESOURCE(PrintCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(PrintWidgetCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(RangeContext,XrtTblRange *)
XRTTBL_SG_RESOURCE(Repaint,XrtTblRepaint)
XRTTBL_SG_RESOURCE(RepeatBackgroundColors,String *)
XRTTBL_SG_RESOURCE(RepeatForegroundColors,String *)
XRTTBL_SG_RESOURCE(ResizeCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(ResizeCellCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(RowLabelOffset,int)
XRTTBL_SG_RESOURCE(RowLabelPlacement,XrtTblRowPlacement)
XRTTBL_SG_RESOURCE(RowLabels,XrtTblXmStringList *)
XRTTBL_SG_RESOURCE(ScrollCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(SelectCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(SelectedBackground,String)
XRTTBL_SG_RESOURCE(SelectedCellList,XrtTblRange **)
XRTTBL_SG_RESOURCE(SelectedForeground,String)
XRTTBL_SG_RESOURCE(SelectionPolicy,XrtTblSelectionPolicy)
XRTTBL_SG_RESOURCE(SensitiveContext,Boolean)
XRTTBL_SG_RESOURCE(SensitiveSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(SetTextCursorPos,Boolean)
XRTTBL_SG_RESOURCE(ShadowThickness,Dimension)
XRTTBL_SG_RESOURCE(SortCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(Space,Dimension)
XRTTBL_SG_RESOURCE(SpanList,XrtTblRange **)
XRTTBL_SG_RESOURCE(StringPickListContext,String *)
XRTTBL_SG_RESOURCE(StringPickListSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(Text,Widget)
XRTTBL_SG_RESOURCE(TextInitSelect,Boolean)
XRTTBL_SG_RESOURCE(TopRow,int)
XRTTBL_SG_RESOURCE(TopShadowContext,Pixel)
XRTTBL_SG_RESOURCE(TrackCursor,Boolean)
XRTTBL_SG_RESOURCE(TrackCursorCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(TraversableContext,Boolean)
XRTTBL_SG_RESOURCE(TraversableSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(TraverseCellCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(UseXmGetColors,Boolean)
XRTTBL_SG_RESOURCE(UserDataContext,XtPointer)
XRTTBL_SG_RESOURCE(UserDataSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(ValidateCellCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(ValidatePolicy,XrtTblValidatePolicy)
XRTTBL_SG_RESOURCE(VertScrollBarBottomAttachment,XrtTblAttachment)
XRTTBL_SG_RESOURCE(VertScrollBarPlacement,XrtTblColumnPlacement)
XRTTBL_SG_RESOURCE(VertScrollBarPosition,XrtTblSBPosition)
XRTTBL_SG_RESOURCE(VertScrollBarTopAttachment,XrtTblAttachment)
XRTTBL_SG_RESOURCE(VerticalScrollBar,Widget)
XRTTBL_SG_RESOURCE(VisibleColumns,int)
XRTTBL_SG_RESOURCE(VisibleRows,int)
XRTTBL_SG_RESOURCE(WidgetClassList,XrtTblWidgetClass *)
XRTTBL_SG_RESOURCE(WidgetContext,Widget)
XRTTBL_SG_RESOURCE(WidgetSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(WidgetSetValueCallback,XtCallbackList)
XRTTBL_SG_RESOURCE(WidgetShadowContext,Boolean)
XRTTBL_SG_RESOURCE(WidgetShadowSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(WordWrapContext,Boolean)
XRTTBL_SG_RESOURCE(WordWrapSeries,XrtTblSeries *)
XRTTBL_SG_RESOURCE(XmStringGetMode,XrtTblXmStringGet)
XRTTBL_SG_RESOURCE(XmStringSetMode,XrtTblXmStringSet)

// Procedures

void setContext(int row, int column)
{
	setContext(XrtTblSetContext(row, column));
}
void setRange(int row1, int col1, int row2, int col2)
{
	setRangeContext(XrtTblSetRange(row1, col1, row2, col2));
}
Boolean addColumns(int position, int num_columns, Boolean shift_labels, void **values, int num_values)
{
	return XrtTblAddColumns(widget, position, num_columns, shift_labels, values, num_values);
}
Boolean addRows(int position, int num_rows, Boolean shift_labels, void **values, int num_values)
{
	return XrtTblAddRows(widget, position, num_rows, shift_labels, values, num_values);
}
Boolean cancelEdit(Boolean unmap)
{
	return XrtTblCancelEdit(widget, unmap);
}
// 2000-08-25, JHJ, Removed extra unused parameter generating compiler warning.
XmString getCell(int row, int column)
{
	return XrtTblGetCell(widget, row, column);
}
Boolean getCellDimensions(int row, int column, int *pixel_width, int *pixel_height, int *char_width, int *char_height)
{
	return XrtTblGetCellDimensions(widget, row, column, pixel_width, pixel_height, char_width, char_height);
}
Boolean commitEdit(Boolean unmap)
{
	return XrtTblCommitEdit(widget, unmap);
}
XmString createSpreadsheetLabel(int row, int column)
{
	return XrtTblCreateSpreadsheetLabel(widget, row, column);
}
Boolean deleteColumns(int position, int num_rows, Boolean shift_labels)
{
	return XrtTblDeleteColumns(widget, position, num_rows, shift_labels);
}
Boolean deleteRows(int position, int num_rows, Boolean shift_labels)
{
	return XrtTblDeleteRows(widget, position, num_rows, shift_labels);
}
int drawPS(FILE *file, XrtTblPSarg *arglist, int argcount)
{
	return XrtTblDrawPS(widget, file, arglist, argcount);
}
Boolean eventToRowCol(XEvent *event, int *row, int *column)
{
	return XrtTblEventToRowCol(widget, event, row, column);
}
Boolean flash(XrtTblContext *context, int count, String bg_color, String fg_color, unsigned long on_duration, unsigned long off_duration)
{
	return XrtTblFlash(widget, context, count, bg_color, fg_color, on_duration, off_duration);
}
XrtTblCellValues *getCellValues(int start_row, int start_column, int	end_row, int end_column, Boolean convert_to_String)
{
	return XrtTblGetCellValues(widget, start_row, start_column, end_row, end_column, convert_to_String);
}
Boolean getCurrentCell(int *row, int *column)
{
	return XrtTblGetCurrentCell(widget, row, column);
}
Boolean getRangeSize(int row1, int col1, int row2, int col2, int *width, int *height)
{
	return XrtTblGetRangeSize(widget, row1, col1, row2, col2, width, height);
}
Boolean getRowColLocation(int row, int column, Window *window, int *table_x, int *table_y, int *window_x, int *window_y )
{
	return XrtTblGetRowColLocation(widget, row, column, window, table_x, table_y, window_x, window_y);
}
Boolean getSelectedRange(int index, XrtTblRange *range)
{
	return XrtTblGetSelectedRange(widget, index, range);
}
Boolean getSpanByRowCol(int row, int column, XrtTblRange *range)
{
	return XrtTblGetSpanByRowCol(widget, row, column, range);
}
Widget getWidgetByRowCol(int row, int column)
{
	return XrtTblGetWidgetByRowCol(widget, row, column);
}
Widget getXrtFieldByType(XrtTblDataType type)
{
	return XrtTblGetXrtFieldByType(widget, type);
}
Boolean isCellSelected(int row, int column, int *range_index, XrtTblRange *range)
{
	return XrtTblIsCellSelected(widget, row, column, range_index, range);
}
Boolean isCellTraversable(int row, int column)
{
	return XrtTblIsCellTraversable(widget, row, column);
}
Boolean isCellVisible(int row, int column)
{
	return XrtTblIsCellVisible(widget, row, column);
}
Boolean makeCellVisible(int row, int column)
{
	return XrtTblMakeCellVisible(widget, row, column);
}
Boolean moveColumns(int position, int num_columns, int destination, Boolean shift_labels)
{
	return XrtTblMoveColumns(widget, position, num_columns, destination, shift_labels);
}
Boolean moveRows(int position, int num_rows, int destination, Boolean shift_labels)
{
	return XrtTblMoveRows(widget, position, num_rows, destination, shift_labels);
}
XrtTblCellValues *readAscii(FILE *fp, char delimiter)
{
	return XrtTblReadAscii(widget, fp, delimiter);
}
Boolean repaintRange(XrtTblRange  *range)
{
	return XrtTblRepaintRange(widget, range);
}
Boolean readResources(String filename)
{
	return XrtTblReadResources(widget, filename);
}
Boolean sortTable(int column, int (*compare)(const void *, const void *))
{
	return XrtTblSortTable(widget, column,(Compare_sortTable) compare);
}
Boolean setCellValues(int start_row, int start_column, XrtTblCellValues *values, Boolean resize)
{
	return XrtTblSetCellValues(widget, start_row, start_column, values, resize);
}
void setCell(int row, int column, XmString value, Boolean validate, Boolean redraw)
{
	XrtTblSetCell(widget, row, column, value, validate, redraw);
}
Boolean traverseToCell(int row, int column, Boolean select)
{
	return XrtTblTraverseToCell(widget, row, column, select);
}
Boolean writeAscii(FILE *fp, char delimiter, XrtTblRange *range_ptr)
{
	return XrtTblWriteAscii(widget, fp, delimiter, range_ptr);
}
Boolean writeResources(FILE *fp, String prefix, Boolean write_inherited)
{
	return XrtTblWriteResources(widget, fp, prefix, write_inherited);
}
Boolean writeSylk(FILE *fp, XrtTblRange *range_ptr)
{
	return XrtTblWriteSylk(widget, fp, range_ptr);
}
Boolean XYtoRowCol(int root_x, int root_y, int *row, int *column)
{
	return XrtTblXYtoRowCol(widget, root_x, root_y, row, column);
}
int rangeListFind(XrtTblRange ** range, int row, int column) {
	return XrtTblRangeListFind(range, row, column);
}
int rangeListFindRange(XrtTblRange **range, XrtTblRange *request) {
	return XrtTblRangeListFindRange(range, request);
}
void setPreviewProperties(Pixel fg, Pixel bg, XmFontList fl, XrtTblBorderType border) {
	XrtTblSetPreviewProperties(widget, fg, bg, fl, border);
}
void getPreviewProperties(Pixel *fg, Pixel *bg, XmFontList *fl, XrtTblBorderType *border) {
	XrtTblGetPreviewProperties(widget, fg, bg, fl, border);
}
void setAllCursors(Cursor cursor) {
	XrtTblSetAllCursors(widget, cursor);
}
void restoreAllCursors() {
	XrtTblRestoreAllCursors(widget);
}

private:
	Arg args[1]; 	/**< \internal
					 *	 Needed for inline methods XRTTBL_SG_RESOURCE
	                 *   and XRTTBL_G_RESOURCE
					 */
};

#undef XRTTBL_NAME2
#undef XRTTBL_SG_RESOURCE
#undef XRTTBL_G_RESOURCE

#endif

