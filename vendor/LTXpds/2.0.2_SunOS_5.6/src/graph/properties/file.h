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

#ifndef __XRT_PP_FILE_H
#define __XRT_PP_FILE_H

#if defined(XRT_PP_FILE) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)file.h	4.3	00/04/25		KL Group Inc.";
#endif

#define XRT_LOAD_FILE					1
#define XRT_SAVE_FILE					2
#define XRT_LOAD_DATA_FILE				3
#define XRT_SAVE_DATA_FILE				4
#define	XRT_LOAD_IMAGE_FILE 			5
#define XRT_LOAD_DATA_AREA_IMAGE_FILE	6
#define XRT_LOAD_FOOTER_IMAGE_FILE		7
#define XRT_LOAD_GRAPH_IMAGE_FILE		8
#define XRT_LOAD_HEADER_IMAGE_FILE		9
#define XRT_LOAD_LEGEND_IMAGE_FILE		10
#define XRT_LOAD_TEXTAREA_IMAGE_FILE	11

#ifndef _NO_PROTO
extern XrtDataHandle xrt_pp_load_data_from_file(Widget, char *, char *,
												char *); 
extern void			 xrt_pp_file_entry_cb(Widget, XtPointer,
										  XrtFldExitCallbackStruct *);
extern void 		 xrt_pp_file_selection_cb(Widget, XtPointer,
											  XmPushButtonCallbackStruct *);
extern void 		 xrt_pp_generate_code_cb(Widget, XtPointer,
											 XmPushButtonCallbackStruct *);
#else
extern XrtDataHandle xrt_pp_load_data_from_file();
extern void			 xrt_pp_file_entry_cb();
extern void			 xrt_pp_file_selection_cb();
extern void			 xrt_pp_generate_code_cb();
#endif

#endif /* __XRT_PP_FILE_H */
