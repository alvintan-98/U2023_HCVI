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

#ifndef  _XrtLWNodeP_h
#define _XrtLWNodeP_h

#if defined(NDEBUG) && defined(_XrtLWNode_c_)
static char	sccsid_p[] = "@(#)XrtLWNodeP.h	2.6 98/05/26    KL Group Inc.";
#endif


typedef enum {
	XRTGEAR_NODE_XOBJECT,
	XRTGEAR_NODE_LIGHTWEIGHT
} XrtGearNodeType;

/*
 *	The XrtNodeLW instance record
 */

typedef struct _XrtNodeLWStruct {
	/* Object header */
	XrtGearObjectClass	class;
	Widget				parent;
	String				name;

    /* Public Resources */
    XtPointer			user_data;	    /* equiv of XmNuserData          */
    XrtGearObject		label;			/* equiv of XmNxrtGearLabel      */
    Boolean				selected;		/* equiv of XmNxrtGearSelected   */
    Widget				style;			/* equiv of XmNxrtGearNodeStyle  */
	Boolean				editable;		/* equiv. of XmNeditable */

	/* Private Resources */
} XrtNodeLWStruct;

/*
 * Class definition
 */
extern XrtGearObjectClass XrtGearNodeObjectClass;

/*
 * Function prototypes
 */
extern Boolean xrtgear_node_isNode(Widget node);
extern void xrtgear_node_destroy(XrtGearObject node);
extern Widget XrtGearNodeCopyLW(Widget node, String name);
extern Boolean xrtgear_LWNode_setValues(Widget node, ArgList args, Cardinal num_args);
#endif  /* _XrtLWNodeP_h */

