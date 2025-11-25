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

#ifndef _XrtStringP_h
#define _XrtStringP_h

#include "XrtFieldP.h"

#ifdef XRTSTRING_C
static char	sccsid_h_stringp[] = "@(#)XrtStringP.h	2.2	00/03/21	KL Group Inc.";
#endif

/*
 * Offset macros for String part instance in XrtString.c
 */
#define GetStringImpl(w)		(&(XmField(w, xrtfld_string_offsets, \
								   XmXrtString, string, XrtStringImpl)))
#define XmXrtStringIndex		(XmXrtFieldIndex + 1)
extern XmOffsetPtr xrtfld_string_offsets;

typedef struct xrtfld_string_impl XrtStringImpl;

struct xrtfld_string_impl {
    /* resources */
	String				default_value;
	String				internal_value;
	String				min, max;
	String *			picklist;

	/* private */
	Widget		 		widget;		 /* back pointer to widget fields */
	String *			picklist_ext;
};

typedef struct {
    XtPointer			extension;
} XrtStringClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtStringFieldClassRec {
    CoreClassPart			core_class;
    XmPrimitiveClassPart	primitive_class;
    XmTextClassPart 		text_class;
    XrtFieldClassPart		field_class;
    XrtStringClassPart		string_class;
} XmXrtStringFieldClassRec;

externalref XmXrtStringFieldClassRec xmXrtStringFieldClassRec;

/*  
 *	The String instance record  
 */
typedef struct _XmXrtStringPart {
	XrtStringImpl		string;
} XmXrtStringPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtStringFieldRec {
    CorePart		core;
    XmPrimitivePart	primitive;
    XmTextPart 		text;
    XmXrtFieldPart	field_part;
    XmXrtStringPart	string_part;
} XmXrtStringFieldRec;

#endif /* _FieldP_h */
