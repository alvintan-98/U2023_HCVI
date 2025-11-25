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

#ifndef _XrtIntP_h
#define _XrtIntP_h

#include "XrtFieldP.h"

#ifdef XRTINT_C
static char	sccsid_h_intp[] = "@(#)XrtIntP.h	2.2	00/03/21	KL Group Inc.";
#endif

/*
 * Offset macros for Int part instance in XrtInt.c
 */
#define GetIntImpl(w)		(&(XmField(w, xrtfld_int_offsets, \
								   XmXrtIntField, int_inst, XrtIntImpl)))
#define XmXrtIntFieldIndex		(XmXrtFieldIndex + 1)
extern XmOffsetPtr xrtfld_int_offsets;
typedef struct xrtfld_int_impl XrtIntImpl;

struct xrtfld_int_impl {
    /* resources */
	long				counter_increment;
	long				default_value;
	String				display_format_string;
	long				internal_value;
	long				min, max;
	XrtFldNegFormat		negative_format;
	long *				picklist;

	/* private */
	Widget		 		widget;		 /* back pointer to widget fields */
	String *			picklist_string;	/* String form of picklist */
};

typedef struct {
    XtPointer					extension;
} XrtIntClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtIntFieldClassRec {
    CoreClassPart			core_class;
    XmPrimitiveClassPart	primitive_class;
    XmTextClassPart 		text_class;
    XrtFieldClassPart		field_class;
    XrtIntClassPart			int_class;
} XmXrtIntFieldClassRec;

externalref XmXrtIntFieldClassRec xmXrtIntFieldClassRec;

/*  
 *	The Int instance record  
 */
typedef struct _XmXrtIntFieldPart {
	XrtIntImpl		int_inst;
} XmXrtIntFieldPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtIntFieldRec {
    CorePart			core;
    XmPrimitivePart		primitive;
    XmTextPart 			text;
    XmXrtFieldPart		field_part;
    XmXrtIntFieldPart	int_part;
} XmXrtIntFieldRec;

#endif /* _IntP_h */
