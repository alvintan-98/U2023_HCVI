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

#ifndef _XrtMvcP_h_
#define _XrtMvcP_h_

#if defined(_XrtMvc_c_) && defined(NDEBUG)
static char sccsid_ph[] = "@(#)XrtMvcP.h	1.14	00/03/22    KL Group Inc.";
#endif

#include "XrtMvc.h"
#include <Xm/XrtPDSList.h>

typedef struct {
	Boolean update_views;
	int num_columns;
	XrtPDSList view_list;
	XrtPDSList row_list;
	XrtPDSList row_label_list;
	XrtPDSList column_label_list;
	XrtPDSList change_list;
	Boolean    changed_all_in_queue;
	XtPointer  user_data;
} XrtMvcStruct;

typedef struct {
	XrtMvcViewInitializeProc	initialize;
	XrtMvcViewDestroyProc		destroy;
	XrtMvcViewUpdateProc     	update;
	XrtMvcViewChangeEditProc    change_editmode;
} XrtMvcViewClassStruct;

#ifndef NDEBUG
/*
 * prototypes for DEBUG functions that are automatically compiled away when a
 * distribution version is built
 */

extern void xrtmvc_dump_data(XrtMvcStruct *mvcs);
extern void xrtmvc_dump_view(XrtMvcStruct *mvcs, Widget view);
extern void xrtmvc_dump_views(XrtMvcStruct *mvcs);
#endif /* !NDEBUG */

/*
 * private function prototypes
 */

extern void xrtmvc_register_change(XrtMvcStruct *mvcs, XrtMvcChangeAction action,
			  int start_row, int start_column, int end_row, int end_column);
extern XrtMvcViewStruct *xrtmvc_view_get(XrtMvcStruct *mvcs,
										 Widget widget, int *position);
extern void xrtmvc_view_rationalize(XrtMvcViewStruct *view);
void xrtmvc_view_rationalize_range(XrtMvc mvc,
							  XrtMvcRange *irrational, XrtMvcRange *rational);
extern void xrtmvc_update(XrtMvcStruct *mvcs);

#endif /* _XrtMvcP_h_ */
