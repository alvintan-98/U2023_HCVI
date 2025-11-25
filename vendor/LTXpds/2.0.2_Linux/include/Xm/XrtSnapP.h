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

#ifndef _SnapP_h
#define _SnapP_h

#include "XrtSnap.h"

#ifdef SNAP_C
static char sccsid_hp[] = "@(#)XrtSnapP.h	4.2 00/03/21    KL Group Inc.";
#endif

#define XRTGEAR_SNAP_RELEASE_STRING "1.0.0"

typedef struct {
    int             landscape;
    int             num_copies;
    char            *msg;
    double          scale;
    double          paper_width;
    double          paper_height;
    double          margin_top;
    double          margin_bottom;
    double          margin_left;
    double          margin_right;
    Boolean         default_margin_top;
    Boolean         default_margin_bottom;
    Boolean         default_margin_left;
    Boolean         default_margin_right;
    XrtGearSnapDrawArg orientation;
    XrtGearSnapDrawArg units;
    XrtGearSnapDrawArg showpage;
    XrtGearSnapDrawArg color;
} PSArgs;

typedef struct {
	Boolean			no_shape_clip;
} XrtGearSnapResources;

#endif
