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

#ifndef _XrtNodeStyle_h
#define _XrtNodeStyle_h

#ifdef _XrtNodeStyle_c
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)XrtNodeStyle.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

externalref WidgetClass xmXrtNodeStyleObjectClass;

typedef struct _XmXrtNodeStyleClassRec * XmXrtNodeStyleObjectClass;
typedef struct _XmXrtNodeStyleRec      * XmXrtNodeStyleObject;

#ifndef XmIsXrtNodeStyle
#define XmIsXrtNodeStyle(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtNodeStyleObjectClass))
#endif /* XtIsXrtNodeStyle */

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtNodeStyle(
#ifndef _NO_PROTO
    Widget parent, char *name, ArgList arglist, Cardinal argcount
#endif
);

extern Widget XrtGearNodeStyleFromName(
#ifndef _NO_PROTO
	Widget outliner, String name
#endif
);

#define XRTGEAR_NODE_STYLE_DEFAULT "DefaultStyle"

#if defined(__cplusplus)
}
#endif

#endif
