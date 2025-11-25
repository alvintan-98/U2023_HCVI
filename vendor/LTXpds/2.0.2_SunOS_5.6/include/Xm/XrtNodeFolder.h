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

#ifndef _XrtNodeFolder_h_
#define _XrtNodeFolder_h_

#include <stdio.h>
#include <stdlib.h>

#ifdef _XrtNodeFolder_c_
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)XrtNodeFolder.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

externalref WidgetClass xmXrtNodeFolderObjectClass;

typedef struct _XmXrtNodeFolderClassRec * XmXrtNodeFolderObjectClass;
typedef struct _XmXrtNodeFolderRec      * XmXrtNodeFolderObject;

#ifndef XmIsXrtNodeFolder
#define XmIsXrtNodeFolder(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtNodeFolderObjectClass))
#endif /* XtIsXrtFolderNode */

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtNodeFolder(
#ifndef _NO_PROTO 
		Widget parent, String name,  Arg *arglist, Cardinal nargs
#endif
);

#if !defined(DEC_ULTRIX)  

extern void XrtGearNodeChangeFolderState(
#ifndef _NO_PROTO
   Widget folder, XrtGearFolderState state
#endif
);

extern Widget XrtGearNodeCreateTreeFromBuffer(
#ifndef _NO_PROTO
    Widget parent, char *buffer, Boolean full_path,
	XrtGearFolderState initial_state, String indent, String separator,
    String open_escape, String close_escape
#endif
);

extern Widget XrtGearNodeCreateTreeFromStream(
#ifndef _NO_PROTO
    Widget parent, FILE *stream, Boolean full_path,
	XrtGearFolderState initial_state, String indent, String separator,
    String open_escape, String close_escape
#endif
);

extern Widget XrtGearNodeGetChild(
#ifndef _NO_PROTO
    Widget node, int child_index
#endif
);

extern int XrtGearNodeGetNumChildren(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern String XrtGearNodeWriteTreeToBuffer(
#ifndef _NO_PROTO
	Widget root, char *buffer,
	Boolean write_root, Boolean full_path,
	String indent, String separator, String open_escape, String close_escape,
	int *length
#endif
);

extern Boolean XrtGearNodeWriteTreeToStream(
#ifndef _NO_PROTO
    Widget root, FILE *stream,
	Boolean write_root, Boolean full_path,
	String indent, String separator, String open_escape, String close_escape,
	int *length
#endif
);

#endif /* !defined (DEC_ULTRIX) */


#if defined(__cplusplus)
}
#endif

#endif /* _XrtNodeFolder_h_ */
