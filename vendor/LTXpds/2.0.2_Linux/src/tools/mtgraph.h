/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This file is provided for demonstration and educational uses only.
* Permission to use, copy, modify and distribute this file for
* any purpose and without fee is hereby granted, provided that the
* above copyright notice and this permission notice appear in all
* copies, and that the name of KL Group not be used in advertising
* or publicity pertaining to this material without the specific,
* prior written permission of an authorized representative of
* KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY USERS AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef _mtgraph_h_
#define _mtgraph_h_

#ifdef MTGRAPH
#ifdef NDEBUG
static char sccsid_h[] = "@(#)mtgraph.h	4.15 00/03/22 KL Group Inc."
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

#ifdef _NO_PROTO
extern void     MtShowStylesDialog();
extern Boolean	MtGraphTransposeData();
#else
extern void		MtShowStylesDialog(Widget parent, Widget target_widget, int n,
								   void (*func)());
extern Boolean	MtGraphTransposeData(Widget w, XrtDataHandle data,
									 XrtDataHandle data2, Boolean sw_labels,
									 Boolean sw_markers, Boolean sw_text);
#endif

#if defined(__cplusplus)
}
#endif

#endif
