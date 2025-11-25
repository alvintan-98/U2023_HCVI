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

#ifndef _XrtLWNode_h
#define _XrtLWNode_h

#ifdef _XrtLWNode_c
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)XrtLWNode.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif


extern Boolean XrtGearIsNode(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern void XrtGearNodeDestroy(
#ifndef _NO_PROTO
	Widget node
#endif
);

extern Boolean XrtGearNodeGetSelected(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern XrtGearObject XrtGearNodeGetLabel(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern Boolean XrtGearNodeSetLabel(
#ifndef _NO_PROTO
    Widget node, XrtGearObject label
#endif
);

extern Widget XrtGearNodeGetNodeStyle(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern Boolean XrtGearNodeSetNodeStyle(
#ifndef _NO_PROTO
    Widget node, Widget style
#endif
);

extern XtPointer XrtGearNodeGetUserData(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern Boolean XrtGearNodeSetUserData(
#ifndef _NO_PROTO
    Widget node, XtPointer user_data
#endif
);

extern String XrtGearNodeGetName(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern Widget XrtGearNodeGetParent(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern Dimension XrtGearNodeGetHeight(
#ifndef _NO_PROTO
	Widget node
#endif
);

#if !defined(DEC_ULTRIX)

extern Widget XrtGearNodeCreateLW(
#ifndef _NO_PROTO
    Widget parent, String name, XrtGearObject label
#endif
);

extern Boolean XrtGearNodeSetSelected(
#ifndef _NO_PROTO
    Widget node, Boolean selected
#endif
);

extern Boolean XrtGearNodeGetEditable(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern Boolean XrtGearNodeSetEditable(
#ifndef _NO_PROTO
    Widget node, Boolean editable
#endif
);

#endif /* !defined(DEC_ULTRIX) */

#if defined(__cplusplus)
}
#endif

#endif /* _XrtLWNode_h */

