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

#ifndef  _XrtLWFolderP_h
#define _XrtLWFolderP_h

#if defined(NDEBUG) && defined(_XrtLWFolder_c_)
static char	sccsid_p[] = "@(#)XrtLWFolderP.h	4.2 00/03/21    KL Group Inc.";
#endif

#include "XrtLWNodeP.h"

/*  
 *	The XrtFolderLW instance record  
*/

typedef struct _XrtFolderLWStruct {
	XrtNodeLWStruct	node;

    /* Public Resources */
	XrtGearObject	children;
	XrtGearFolderState state;

	/* Private Resources */
} XrtFolderLWStruct;

/* 
 * Class definition
 */
extern XrtGearObjectClass XrtGearFolderObjectClass; 

/*
 * Function prototypes
 */
extern Boolean xrtgear_folder_isNodeFolder(Widget node);
extern Boolean xrtgear_folder_setState(Widget node, XrtGearFolderState state);
extern void XrtGearNodeFolderDestroy(Widget folder);
extern void xrtgear_folder_destroy(XrtGearObject folder);
extern Widget XrtGearFolderCopyLW(Widget folder, String name);

#endif  /* _XrtLWFolderP_h */

