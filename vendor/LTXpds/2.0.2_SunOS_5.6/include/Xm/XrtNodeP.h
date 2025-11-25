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

#ifndef  _XmXrtNodeP_h
#define _XmXrtNodeP_h

#if defined(NDEBUG) && defined(_XrtNode_c_)
static char	sccsid_p[] = "@(#)XrtNodeP.h	4.2	00/03/21	KL Group Inc.";
#endif

#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>
#include "XrtGearString.h"
typedef struct _XmXrtNodeClassPart
{
   caddr_t extension;
} XmXrtNodeClassPart;

typedef struct _XmXrtNodeClassRec {
    ObjectClassPart             object_class;
    XmXrtNodeClassPart        	node_class;
} XmXrtNodeClassRec;

externalref XmXrtNodeClassRec xmXrtNodeClassRec;

/*
 *	The XrtNode instance record
*/

typedef struct _XrtNodeImpl {
    /* Resources */
    XtPointer       user_data;	    /* XmNuserData          */
    XrtGearObject	label;			/* XmNxrtGearLabel      */
    Boolean			selected;		/* XmNxrtGearSelected   */
    Widget			style;			/* XmNxrtGearNodeStyle  */
	Boolean			editable;		/* XmNeditable */
} XrtNodeImpl;

typedef struct _XmXrtNodePart
{
	XrtNodeImpl			impl;
} XmXrtNodePart;

typedef struct _XmXrtNodeRec
{
    ObjectPart              object;
	XmXrtNodePart			node;
} XmXrtNodeRec;

#define XrtNode_IMPL(w)	&((XmXrtNodeRec *) (w))->node.impl

typedef Widget XrtNodeObject;

/*
 * Prototypes
 */
extern Boolean xrtgear_node_addToParent(Widget parent,
										Widget child, Widget sibling);
extern Boolean xrtgear_node_removeFromParent(Widget child);


#endif  /* _XmXrtNode_h */

