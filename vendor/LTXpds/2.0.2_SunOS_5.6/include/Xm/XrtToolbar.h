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

#ifndef _Toolbar_h
#define _Toolbar_h

#include <Xm/Xm.h>
#include <Xm/Label.h>
#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include <XrtGear.h>
#endif

#ifdef ALIGNER_C
static char	sccsid_h[] = "@(#)XrtToolbar.h	4.2 00/03/21    KL Group Inc.";
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef XmIsXrtToolbar
#define XmIsXrtToolbar(w) XtIsSubclass(w, xmXrtToolbarWidgetClass)
#endif

externalref WidgetClass xmXrtToolbarWidgetClass;

typedef struct _XmXrtToolbarClassRec *XmXrtToolbarWidgetClass;
typedef struct _XmXrtToolbarRec *XmXrtToolbarWidget;

#ifdef _NO_PROTO

extern Widget XmCreateXrtToolbar();

#else

extern Widget XmCreateXrtToolbar(Widget, char*, Arg*, Cardinal);

#endif /* _NO_PROTO */

#ifdef __cplusplus
}  /* Close scope of 'extern "C"' declaration which encloses file. */
#endif

#endif /* _Toolbar_h */

