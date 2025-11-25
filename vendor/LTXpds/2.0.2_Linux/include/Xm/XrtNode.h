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

#ifndef _XrtNode_h
#define _XrtNode_h

#ifdef _XrtNode_c
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)XrtNode.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

externalref WidgetClass xmXrtNodeObjectClass;

typedef struct _XmXrtNodeClassRec * XmXrtNodeObjectClass;
typedef struct _XmXrtNodeRec      * XmXrtNodeObject;

#ifndef XmIsXrtNode
#define XmIsXrtNode(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtNodeObjectClass))
#endif /* XtIsXrtNode */

typedef enum {
	XRTGEAR_DIRECTION_FORWARD,
	XRTGEAR_DIRECTION_BACKWARD
} XrtGearDirection;

#if defined(__cplusplus)
extern "C" {
#endif

#if !defined(DEC_ULTRIX)

extern String XrtGearNodeConstructPath(
#ifndef _NO_PROTO
    Widget root, Widget node, Boolean include_root, String separator,
	String label_separator, String buffer
#endif
);

extern void XrtGearNodeSetValuesOnTree(
#ifndef _NO_PROTO									
	Widget root, Arg * args,  Cardinal num_args, Boolean set_on_root
#endif
);

#endif /* !defined(DEC_ULTRIX) */

extern Widget XmCreateXrtNode(
#ifndef _NO_PROTO
    Widget parent, char *name, ArgList arglist, Cardinal argcount
#endif
);

extern int XrtGearNodeCmpLabels(
#ifndef _NO_PROTO
    XtPointer item1, XtPointer item2
#endif
);

extern int XrtGearNodeCmpPositionsInTree(
#ifndef _NO_PROTO
    Widget root, Widget node1, Widget node2
#endif
);

extern int XrtGearNodeCmpLabelsAndObjectTypes(
#ifndef _NO_PROTO
    XtPointer item1, XtPointer item2
#endif
);

extern String XrtGearNodeCvtLabelToString(
#ifndef _NO_PROTO
    Widget node, String separator, String buffer
#endif
);

extern XrtGearObject XrtGearNodeCvtStringToLabel(
#ifndef _NO_PROTO
    String str, String separator
#endif
);

extern Widget XrtGearNodeGetNextInTree(
#ifndef _NO_PROTO
    Widget root, Widget node
#endif
);

extern Widget XrtGearNodeGetNextNonCollapsedInTree(
#ifndef _NO_PROTO
    Widget root, Widget node
#endif
);

extern Widget XrtGearNodeGetPreviousInTree(
#ifndef _NO_PROTO
    Widget root, Widget node
#endif
);

extern Widget XrtGearNodeGetPreviousNonCollapsedInTree(
#ifndef _NO_PROTO
    Widget root, Widget node
#endif
);

extern Widget XrtGearNodeGetFirstInTree(
#ifndef _NO_PROTO
    Widget root
#endif
);

extern Widget XrtGearNodeGetFirstNonCollapsedInTree(
#ifndef _NO_PROTO
    Widget root
#endif
);

extern Widget XrtGearNodeGetLastInTree(
#ifndef _NO_PROTO
    Widget root
#endif
);

extern Widget XrtGearNodeGetLastNonCollapsedInTree(
#ifndef _NO_PROTO
    Widget root
#endif
);

extern int XrtGearNodeGetLevel(
#ifndef _NO_PROTO
    Widget root, Widget node
#endif
);

extern XmVisibility XrtGearNodeGetVisibility(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern Widget XrtGearNodeGetWidgetParent(
#ifndef _NO_PROTO
    Widget object
#endif
);

extern Boolean XrtGearNodeIsInCollapsedBranch(
#ifndef _NO_PROTO
    Widget root, Widget node
#endif
);

extern void XrtGearNodeMakeVisible(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern Boolean XrtGearNodeSetParent(
#ifndef _NO_PROTO
	Widget node, Widget new_parent, Widget sibling
#endif
);

extern Boolean XrtGearNodeSortTree(
#ifndef _NO_PROTO
    Widget root
#endif
);

extern void XrtGearNodeTraverseTo(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern Boolean XrtGearNodeIsAncestor(
#ifndef _NO_PROTO
    Widget root, Widget ancestor, Widget node
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* _XrtNode_h */

