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

#ifndef _XrtMvc_h_
#define _XrtMvc_h_

#if defined(_XrtMvc_c_) && defined(NDEBUG)
static char sccsid_h[] = "@(#)XrtMvc.h	1.17 00/03/22    KL Group Inc.";
#endif

#include <X11/Intrinsic.h>
#include <Xm/Xm.h>
#include <Xm/XrtGraph.h>
#include <Xm/Xrt3d.h>
#include <Xm/XrtTable.h>

#define XRTMVC_VALUE_UNDEFINED	XRT3D_HUGE_VAL
#define XRTMVC_LAST_ROW			XRTTBL_MAXINT
#define XRTMVC_LAST_COLUMN		XRTTBL_MAXINT
#define XRTMVC_LABEL			XRTTBL_LABEL
#define XRTMVC_UNSPECIFIED_ROW  -1
#define XRTMVC_UNSPECIFIED_COLUMN -1

typedef XtPointer XrtMvc;
typedef XtPointer XrtMvcViewClass;

typedef enum {
	XRTMVC_DISPLAY_ALL,
	XRTMVC_DISPLAY_RANGE,
	XRTMVC_DISPLAY_NOTHING
} XrtMvcDisplayPolicy;

typedef struct {
	int start_row;
	int start_column;
	int end_row;
	int end_column;
} XrtMvcRange;

typedef struct {
	Widget w;
	Boolean transpose;
	XrtMvcDisplayPolicy display_policy;
	XrtMvcRange			range;
	XrtMvcRange			rational_range;
	Boolean				editable;
	XtPointer			user_data;

	/*
	 * Private variables
	 */
	XrtMvc mvc; /* back pointer to mvc object */
	/*
	 * View Specific variables
	 */
	XrtMvcViewClass view_class;
	XtPointer		view_user_data;
	XtPointer 		view_data;  /* view specific variables */
} XrtMvcViewStruct;

typedef XrtMvcViewStruct * XrtMvcView;

typedef enum {
	XRTMVC_APPENDED_COLUMNS,
	XRTMVC_APPENDED_COLUMN_LABELS,
	XRTMVC_APPENDED_ROWS,
	XRTMVC_APPENDED_ROW_LABELS,
	XRTMVC_CHANGED_ALL,
	XRTMVC_DELETED_COLUMNS,
	XRTMVC_DELETED_COLUMN_LABELS,
	XRTMVC_DELETED_ROWS,
	XRTMVC_DELETED_ROW_LABELS,
	XRTMVC_INSERTED_COLUMNS,
	XRTMVC_INSERTED_COLUMN_LABELS,
	XRTMVC_INSERTED_ROWS,
	XRTMVC_INSERTED_ROW_LABELS,
	XRTMVC_LABELS_CHANGED,
	XRTMVC_MOVED_COLUMNS,
	XRTMVC_MOVED_COLUMN_LABELS,
	XRTMVC_MOVED_ROWS,
	XRTMVC_MOVED_ROW_LABELS,
	XRTMVC_VALUES_CHANGED
} XrtMvcChangeAction;

typedef struct {
	XrtMvcChangeAction action;
	XrtMvcRange range;
}XrtMvcChangeStruct ;

#if defined(__cplusplus)
extern "C" {
#endif

/*
 * Function templates
 */

typedef void (*XrtMvcViewInitializeProc) (
#ifndef _NO_PROTO
    XrtMvc mvc, XrtMvcViewStruct *view
#endif
);
typedef void (*XrtMvcViewDestroyProc) (
#ifndef _NO_PROTO
    XrtMvc mvc, XrtMvcViewStruct *view
#endif
);
typedef void (*XrtMvcViewChangeEditProc) (
#ifndef _NO_PROTO
    XrtMvc mvc, XrtMvcViewStruct *view
#endif
);
typedef void (*XrtMvcViewUpdateProc) (
#ifndef _NO_PROTO
    XrtMvc mvc, XrtMvcViewStruct *view,
    XrtMvcChangeStruct *changes, int num_changed
#endif
);

/*
 * General MVC object Prototypes
 */

extern XrtMvc XrtMvcCreate(
#ifndef _NO_PROTO
    void
#endif
);

extern Boolean XrtMvcGetUpdate(
#ifndef _NO_PROTO
    XrtMvc mvc
#endif
);

extern XtPointer XrtMvcGetUserData(
#ifndef _NO_PROTO
    XrtMvc mvc
#endif
);

extern int XrtMvcGetViewCount(
#ifndef _NO_PROTO
	XrtMvc mvc
#endif
);

extern void XrtMvcSetUpdate(
#if !defined(_NO_PROTO) || defined(ultrix)
    XrtMvc mvc, Boolean update
#endif
);

extern void XrtMvcSetUserData(
#ifndef _NO_PROTO
    XrtMvc mvc, XtPointer user_data
#endif
);

extern XrtMvcView XrtMvcWidgetToView(
#ifndef _NO_PROTO
    Widget w, XrtMvc *mvc
#endif
);


/*
 * Utility Routines
 */

extern Boolean XrtMvcIntersectRanges(
#ifndef _NO_PROTO
    XrtMvcRange *range1, XrtMvcRange *range2, XrtMvcRange *overlap_range
#endif
);

/*
 * Data manipulation routines
 */

extern int XrtMvcDataAppendColumn(
#ifndef _NO_PROTO
    XrtMvc mvc, double *values, int num_values
#endif
);

extern int XrtMvcDataAppendRow(
#ifndef _NO_PROTO
    XrtMvc mvc, double *values, int num_values
#endif
);

extern void XrtMvcDataDeleteAll(
#ifndef _NO_PROTO
    XrtMvc mvc
#endif
);

extern void XrtMvcDataDeleteColumns(
#ifndef _NO_PROTO
    XrtMvc mvc, int start_column, int num_columns
#endif
);

extern void XrtMvcDataDeleteRows(
#ifndef _NO_PROTO
    XrtMvc mvc, int start_row, int num_rows
#endif
);

extern int XrtMvcDataGetColumnCount(
#ifndef _NO_PROTO
    XrtMvc mvc
#endif
);

extern void XrtMvcDataInsertColumn(
#ifndef _NO_PROTO
    XrtMvc mvc, int target_column, double *values, int num_values
#endif
);

extern void XrtMvcDataInsertRow(
#ifndef _NO_PROTO
    XrtMvc mvc, int target_row, double *values, int num_values
#endif
);

extern void XrtMvcDataMoveColumns(
#ifndef _NO_PROTO
    XrtMvc mvc, int target_column, int source_column, int num_columns
#endif
);

extern void XrtMvcDataMoveRows(
#ifndef _NO_PROTO
    XrtMvc mvc, int target_row, int source_row, int num_rows
#endif
);

extern void XrtMvcDataReadAscii(
#if !defined(_NO_PROTO) || defined(ultrix)
    XrtMvc mvc, FILE *fp, char delimiter
#endif
);

extern int XrtMvcDataGetRowCount(
#ifndef _NO_PROTO
    XrtMvc mvc
#endif
);

extern double XrtMvcDataGetValue(
#ifndef _NO_PROTO
    XrtMvc mvc, int row, int column
#endif
);

extern void XrtMvcDataSetValue(
#ifndef _NO_PROTO
    XrtMvc mvc, int row, int column, double value
#endif
);

extern Boolean XrtMvcDataWriteAscii(
#if !defined(_NO_PROTO) || defined(ultrix)
    XrtMvc mvc, FILE *fp, char delimiter,
    String format, XrtMvcRange *range_ptr
#endif
);

/*
 * Routines to Manipulate Row and Column Labels
 */

extern void XrtMvcLabelAppendColumn(
#ifndef _NO_PROTO
    XrtMvc mvc, String column_label
#endif
);

extern void XrtMvcLabelAppendRow(
#ifndef _NO_PROTO
    XrtMvc mvc, String row_label
#endif
);

extern void XrtMvcLabelDeleteAll(
#ifndef _NO_PROTO
    XrtMvc mvc
#endif
);

extern void XrtMvcLabelDeleteColumns(
#ifndef _NO_PROTO
    XrtMvc mvc, int start_column, int num_labels
#endif
);

extern void XrtMvcLabelDeleteRows(
#ifndef _NO_PROTO
    XrtMvc mvc, int start_row, int num_labels
#endif
);

extern void XrtMvcLabelInsertColumn(
#ifndef _NO_PROTO
    XrtMvc mvc, int target_column, String label
#endif
);

extern void XrtMvcLabelInsertRow(
#ifndef _NO_PROTO
    XrtMvc mvc, int target_row, String label
#endif
);

extern void XrtMvcLabelMoveColumns(
#ifndef _NO_PROTO
    XrtMvc mvc, int target_column, int source_column, int num_columns
#endif
);

extern void XrtMvcLabelMoveRows(
#ifndef _NO_PROTO
    XrtMvc mvc, int target_row, int source_row, int num_rows
#endif
);

/*
 * View Control routines
 */

extern XrtMvcView XrtMvcViewCreate(
#ifndef _NO_PROTO
    XrtMvc mvc, XrtMvcViewClass view_class, Widget widget,
	XtPointer view_user_data
#endif
);

extern void XrtMvcViewDestroy(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern XrtMvcDisplayPolicy XrtMvcViewGetDisplayPolicy(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern Boolean XrtMvcViewGetEditability(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern XrtMvcRange *XrtMvcViewGetRange(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern XtPointer XrtMvcViewGetUserData(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern Widget XrtMvcViewGetWidget(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern void XrtMvcViewRegisterAllClasses(
#ifndef _NO_PROTO
    void
#endif
);

extern XrtMvcViewClass XrtMvcViewRegisterClass(
#ifndef _NO_PROTO
	XrtMvcViewInitializeProc initialize, XrtMvcViewDestroyProc destroy,
	XrtMvcViewUpdateProc update, XrtMvcViewChangeEditProc change_edit
#endif
);

extern void XrtMvcViewSetDisplayPolicy(
#ifndef _NO_PROTO
    XrtMvcView view, XrtMvcDisplayPolicy display_policy
#endif
);

extern void XrtMvcViewSetEditability(
#if !defined(_NO_PROTO) || defined(ultrix)
    XrtMvcView view, Boolean editable
#endif
);

extern void XrtMvcViewSetRange(
#ifndef _NO_PROTO
    XrtMvcView view, XrtMvcRange *range
#endif
);

extern void XrtMvcViewSetUserData(
#ifndef _NO_PROTO
    XrtMvcView view, XtPointer user_data
#endif
);

/*
 * XRT/graph Specific Control Routines
 */

extern int XrtMvcViewXrtGraphGetXValuesRow(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern void XrtMvcViewXrtGraphRegister(
#ifndef _NO_PROTO
    void
#endif
);

extern void XrtMvcViewXrtGraphSetXValuesRow(
#ifndef _NO_PROTO
    XrtMvcView view, int row
#endif
);

/*
 * XRT/3d Specific Control Routines
 */

extern int XrtMvcViewXrt3dGetXValuesRow(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern int XrtMvcViewXrt3dGetYValuesColumn(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern void XrtMvcViewXrt3dRegister(
#ifndef _NO_PROTO
    void
#endif
);

extern void XrtMvcViewXrt3dSetXValuesRow(
#ifndef _NO_PROTO
    XrtMvcView view, int row
#endif
);

extern void XrtMvcViewXrt3dSetYValuesColumn(
#ifndef _NO_PROTO
    XrtMvcView view, int column
#endif
);

/*
 * XRT/table specific Control Routines
 */
extern String XrtMvcViewXrtTableGetDisplayFormat(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern String XrtMvcViewXrtTableGetScanFormat(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern String XrtMvcViewXrtTableGetUndefinedString(
#ifndef _NO_PROTO
    XrtMvcView view
#endif
);

extern void XrtMvcViewXrtTableRegister(
#ifndef _NO_PROTO
    void
#endif
);

extern void XrtMvcViewXrtTableSetDisplayFormat(
#ifndef _NO_PROTO
    XrtMvcView view, String str
#endif
);

extern void XrtMvcViewXrtTableSetScanFormat(
#ifndef _NO_PROTO
    XrtMvcView view, String str
#endif
);

extern void XrtMvcViewXrtTableSetUndefinedString(
#ifndef _NO_PROTO
    XrtMvcView view, String str
#endif
);


/*
 * Public class pointers
 */
#ifndef _xrtmvc_threed_c_
extern XrtMvcViewClass XrtMvcXrt3dViewClass;
#endif
#ifndef _xrtmvc_graph_c_
extern XrtMvcViewClass XrtMvcXrtGraphViewClass;
#endif
#ifndef _xrtmvc_table_c_
extern XrtMvcViewClass XrtMvcXrtTableViewClass;
#endif

#if defined(__cplusplus)
}
#endif


#endif /* _XrtMvc_h_ */

