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

#ifndef _XrtLWFolder_h
#define _XrtLWFolder_h

#ifdef _XrtLWFolder_c
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)XrtLWFolder.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

extern Boolean XrtGearIsNodeFolder(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern XrtGearFolderState XrtGearNodeGetFolderState(
#ifndef _NO_PROTO
    Widget node
#endif
);

extern XrtGearObject XrtGearNodeGetChildren(
#ifndef _NO_PROTO
    Widget node
#endif
);

#if !defined(DEC_ULTRIX)

extern Widget XrtGearFolderCreateLW(
#ifndef _NO_PROTO
    Widget parent, String name, XrtGearObject label,
	XrtGearFolderState initial_state
#endif
);

extern Widget XrtGearNodeCreateLWTreeFromBuffer(
#ifndef _NO_PROTO
    Widget parent, char *buffer, Boolean full_path,
	XrtGearFolderState initial_state, String indent, String separator,
    String open_escape, String close_escape
#endif
);

extern Widget XrtGearNodeCreateLWTreeFromStream(
#ifndef _NO_PROTO
    Widget parent, FILE *stream, Boolean full_path,
	XrtGearFolderState initial_state, String indent, String separator,
    String open_escape, String close_escape
#endif
);

#endif /* !defined (DEC_ULTRIX) */

#if defined(__cplusplus)
}
#endif

#endif /* _XrtLWFolder_h */

