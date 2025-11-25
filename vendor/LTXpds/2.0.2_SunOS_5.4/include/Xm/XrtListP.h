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

#ifndef _XrtListP_h_
#define _XrtListP_h_

#ifdef NDEBUG
static char listp_sccsid_h[] = "@(#)XrtListP.h	4.2 00/03/21    KL Group Inc.";
#endif

#define BUFFER_LEAP    10

typedef struct {
    XrtGearDisplayObjectClassRec *class;
    /* Public resources */
    XrtGearListItemCompareProc compare_proc;
	XrtGearListItemDestroyProc destroy_proc;
	XrtGearListChangedProc	   changed_proc;
	XtPointer		   user_data;
    int                item_count;
    XtPointer          items;
    size_t             item_size;
    Boolean            sorted;
    /* Private Variables */
    int				   list_size; /* this is the internal actual size
									 of the allocated list */
    XtPointer		   item_buffer;
} XrtGearListStruct;

typedef XrtGearListStruct * XrtGearList;

#endif /* _XrtListP_h_ */


