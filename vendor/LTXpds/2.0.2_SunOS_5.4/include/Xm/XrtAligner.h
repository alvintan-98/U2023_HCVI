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

#ifndef _Aligner_h
#define _Aligner_h

#include <Xm/Xm.h>
#include <Xm/Label.h>
#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include <XrtGear.h>
#endif

#ifdef ALIGNER_C
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)XrtAligner.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef XmIsXrtAligner
#define XmIsXrtAligner(w) XtIsSubclass(w, xmXrtAlignerWidgetClass)
#endif

externalref WidgetClass xmXrtAlignerWidgetClass;

typedef struct _XmXrtAlignerClassRec *XmXrtAlignerWidgetClass;
typedef struct _XmXrtAlignerRec *XmXrtAlignerWidget;

#ifdef _NO_PROTO

extern Widget XmCreateXrtAligner();

#else

extern Widget XmCreateXrtAligner(Widget, char*, Arg*, Cardinal);

#endif /* _NO_PROTO */

#ifdef __cplusplus
}  /* Close scope of 'extern "C"' declaration which encloses file. */
#endif

#endif /* _Aligner_h */

