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

#ifndef _XrtCurrencyP_h
#define _XrtCurrencyP_h

#include "XrtFloatP.h"

#ifdef XRTCURRENCY_C
static char	sccsid_h_currencyp[] = "@(#)XrtCurrencyP.h	2.2	00/03/21	KL Group Inc.";
#endif

/*
 * Offset macros for Currency part instance in XrtCurrency.c
 */
#define GetCurrencyImpl(w)	(&(XmField(w, xrtfld_currency_offsets, \
					   XmXrtCurrencyField, currency, XrtCurrencyImpl)))
#define XmXrtCurrencyFieldIndex		(XmXrtFloatIndex + 1)
extern XmOffsetPtr xrtfld_currency_offsets;
typedef struct xrtfld_currency_impl XrtCurrencyImpl;

struct xrtfld_currency_impl {
	/* None */
	Boolean		dummy;
};

typedef struct {
    XtPointer					extension;
} XrtCurrencyClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtCurrencyFieldClassRec {
    CoreClassPart			core_class;
    XmPrimitiveClassPart	primitive_class;
    XmTextClassPart 		text_class;
    XrtFieldClassPart		field_class;
    XrtFloatClassPart		float_class;
    XrtCurrencyClassPart	currency_class;
} XmXrtCurrencyFieldClassRec;

externalref XmXrtCurrencyFieldClassRec xmXrtCurrencyFieldClassRec;

/*  
 *	The Currency instance record  
 */
typedef struct _XmXrtCurrencyFieldPart {
	XrtCurrencyImpl		currency;
} XmXrtCurrencyFieldPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtCurrencyFieldRec {
    CorePart				core;
    XmPrimitivePart			primitive;
    XmTextPart 				text;
    XmXrtFieldPart			field_part;
    XmXrtFloatFieldPart		float_part;
    XmXrtCurrencyFieldPart	currency_part;
} XmXrtCurrencyFieldRec;

#endif /* _CurrencyP_h */
