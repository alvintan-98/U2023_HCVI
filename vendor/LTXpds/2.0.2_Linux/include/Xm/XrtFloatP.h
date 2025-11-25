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

#ifndef _XrtFloatP_h
#define _XrtFloatP_h

#include "XrtFieldP.h"

#ifdef XRTFLOAT_C
static char	sccsid_h_floatp[] = "@(#)XrtFloatP.h	2.2	00/03/21	KL Group Inc.";
#endif

/*
 * Offset macros for Float part instance in XrtFloat.c
 */
#define GetFloatImpl(w)		(&(XmField(w, xrtfld_float_offsets, \
								   XmXrtFloatField, float_inst, XrtFloatImpl)))
#define XmXrtFloatFieldIndex		(XmXrtFieldIndex + 1)
extern XmOffsetPtr xrtfld_float_offsets;
typedef struct xrtfld_float_impl XrtFloatImpl;

struct xrtfld_float_impl {
    /* resources */
	double				counter_increment;
	int					decimal_places;
	double				default_value;
	String				display_format_string;
	double				internal_value;
	Boolean				leading_zero;
	double				min, max;
	XrtFldNegFormat		negative_format;
	double *			picklist;

	/* private */
	Widget		 		widget;		 /* back pointer to widget fields */
	String *			picklist_string;	/* String form of picklist */
};

typedef struct {
    XtPointer					extension;
} XrtFloatClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtFloatFieldClassRec {
    CoreClassPart			core_class;
    XmPrimitiveClassPart	primitive_class;
    XmTextClassPart 		text_class;
    XrtFieldClassPart		field_class;
    XrtFloatClassPart		float_class;
} XmXrtFloatFieldClassRec;

externalref XmXrtFloatFieldClassRec xmXrtFloatFieldClassRec;

/*  
 *	The Float instance record  
 */
typedef struct _XmXrtFloatFieldPart {
	XrtFloatImpl		float_inst;
} XmXrtFloatFieldPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtFloatFieldRec {
    CorePart			core;
    XmPrimitivePart		primitive;
    XmTextPart 			text;
    XmXrtFieldPart		field_part;
    XmXrtFloatFieldPart	float_part;
} XmXrtFloatFieldRec;

#endif /* _FloatP_h */
