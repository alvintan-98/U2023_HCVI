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

#ifndef  _XrtGearStringP_h_
#define _XrtGearStringP_h_

#include <stdio.h>
#include <stdlib.h>

#include <X11/Intrinsic.h>
#include <Xm/XmP.h>

#ifdef NDEBUG
static char gearstringp_sccsid_h[] = "@(#)XrtGearStringP.h	4.2 00/03/21    KL Group Inc.";
#endif

typedef struct {
    XrtGearDisplayObjectClassRec *class;
    XtPointer value;
} XrtGearStringImpl;

typedef XrtGearStringImpl * XrtGearStringObject;

extern XRectangle xrtgear_set_clip_rectangle(XRectangle rect, 
											XRectangle layout_rect, Position x);

extern void xrtgear_set_default_clip_rect(XRectangle rect, 
												XRectangle *clip_rect);
#endif  /* _XrtGearStringP_h_ */

