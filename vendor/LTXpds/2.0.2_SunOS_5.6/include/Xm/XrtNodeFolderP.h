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

#ifndef  _XmXrtNodeFolderP_h
#define _XmXrtNodeFolderP_h

#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>
#include "XrtGear.h"
#include "XrtNodeP.h"
#include "XrtList.h"

#ifdef NDEBUG
static char nodefolderp_sccsid_h[] = "@(#)XrtNodeFolderP.h	4.2 00/03/21    KL Group Inc.";
#endif

typedef struct _XmXrtNodeFolderClassPart
{
   caddr_t extension;
} XmXrtNodeFolderClassPart;

typedef struct _XmXrtNodeFolderClassRec {
    ObjectClassPart             object_class;
    XmXrtNodeClassPart        	node_class;
    XmXrtNodeFolderClassPart    node_folder_class;
} XmXrtNodeFolderClassRec;

externalref XmXrtNodeFolderClassRec xmXrtNodeFolderClassRec;

/*  
 *	The XrtNodeFolder instance record  
*/

typedef struct _XrtNodeFolderImpl {
	/* Private Resource */
	Boolean				initialized;
    /* Resources */
	XrtGearObject		children;		/* XmNxrtGearNodeChildren */
	XrtGearFolderState  state;		/* XmNXrtGearFolderState  */
	/* internal flags */
	Boolean being_destroyed;
} XrtNodeFolderImpl;

typedef struct _XmXrtNodeFolderPart
{
	XrtNodeFolderImpl			impl;
} XmXrtNodeFolderPart;

typedef struct _XmXrtNodeFolderRec
{
    ObjectPart              object;
	XmXrtNodePart      		node;
	XmXrtNodeFolderPart		node_folder;
} XmXrtNodeFolderRec;

#define XrtNodeFolder_IMPL(w)	&((XmXrtNodeFolderRec *) (w))->node_folder.impl

typedef Widget XrtNodeFolderObject;

/*
 * Macro that returns is a given state is valid
 */

#define IS_VALID_FOLDER_STATE(state) (           \
	state == XRTGEAR_FOLDERSTATE_CLOSED          \
	|| state == XRTGEAR_FOLDERSTATE_OPEN_FOLDERS \
	|| state == XRTGEAR_FOLDERSTATE_OPEN_ITEMS   \
	|| state == XRTGEAR_FOLDERSTATE_OPEN_ALL     \
)

/*
 * Marco to validate that all the bits in the states variable passed
 * to it are valid states.  Additionally return False if both
 * OPEN_FOLDERS and OPEN_ITEMS are set.
 */

#define HAS_VALID_STATES(states) (                 \
    (states & XRTGEAR_FOLDERSTATE_OPEN_ITEMS)      \
	&& (states & XRTGEAR_FOLDERSTATE_OPEN_FOLDERS) \
	    ? False                                    \
	    : (states & XRTGEAR_FOLDERSTATE_CLOSED)    \
	      && (states & XRTGEAR_FOLDERSTATE_OPEN_FOLDERS) \
          && (states & XRTGEAR_FOLDERSTATE_OPEN_ITEMS)   \
	      && (states & XRTGEAR_FOLDERSTATE_OPEN_ALL)     \
)

#endif  /* _XmXrtNodeFolderP_h */

