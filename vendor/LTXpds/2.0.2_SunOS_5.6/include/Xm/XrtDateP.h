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

#ifndef _XrtDateP_h
#define _XrtDateP_h

#include "XrtFieldP.h"

#ifdef XRTDATE_C
#ifdef NDEBUG
static char	sccsid_xrtdateh[] = "@(#)XrtDateP.h	2.3	00/03/21	KL Group Inc.";
#endif
#endif

/*
 * Offset macros for Date part instance in XrtDate.c
 */
#define GetDateImpl(w)		(&(XmField(w, xrtfld_date_offsets, \
								   XmXrtDateField, date, XrtDateImpl)))
#define XmXrtDateFieldIndex		(XmXrtFieldIndex + 1)
extern XmOffsetPtr xrtfld_date_offsets;
typedef struct xrtfld_date_impl XrtDateImpl;

struct xrtfld_date_impl {
    /* resources */
	Widget				calendar;	/* read-only id of calendar popup */
	XtCallbackList		calendar_callback;
	struct tm *			counter_increment;
	struct tm *			default_value;
	String				display_format_ext;
	String *			enter_format_list;
	struct tm *			internal_value;
	long				internal_value_long;
	struct tm *			min, *max;
	struct tm **		picklist;
	XrtFldSpinPolicy	spin_policy;
	int					threshold;

	/* private */
	Widget		 		widget;	   	/* back pointer to widget fields */
	String				display_format;
	String *			picklist_string;	/* String form of picklist */
	int					adjusted_tm_mday; 	/* tm_mday value stored
											   before adjustment for
											   max days-in-month */ 
    Boolean				in_counter;
											   
};

typedef struct {
    XtPointer					extension;
} XrtDateClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtDateFieldClassRec {
    CoreClassPart			core_class;
    XmPrimitiveClassPart	primitive_class;
    XmTextClassPart 		text_class;
    XrtFieldClassPart		field_class;
    XrtDateClassPart		date_class;
} XmXrtDateFieldClassRec;

externalref XmXrtDateFieldClassRec xmXrtDateFieldClassRec;

/*  
 *	The Date instance record  
 */
typedef struct _XmXrtDateFieldPart {
	XrtDateImpl		date;
} XmXrtDateFieldPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtDateFieldRec {
    CorePart			core;
    XmPrimitivePart		primitive;
    XmTextPart 			text;
    XmXrtFieldPart		field_part;
    XmXrtDateFieldPart	date_part;
} XmXrtDateFieldRec;

#endif /* _DateP_h */
