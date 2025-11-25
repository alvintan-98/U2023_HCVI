/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klg.com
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

#if defined(PROFILE) && defined(NDEBUG)
static char sccsid_h[] = "@(#)profile.h	2.17 00/04/28 KL Group Inc.";
#endif

typedef enum {
	ACTION_READ,
	ACTION_SAVE,
	ACTION_PRINT_3D,
	ACTION_PRINT_GRAPH,
	ACTION_3D_DRAW_MESH,
	ACTION_3D_DRAW_SHADED,
	ACTION_3D_DRAW_CONTOURS,
	ACTION_3D_DRAW_ZONES,
	ACTION_3D_DRAW_SOLID,
	ACTION_3D_AUTO_SCALE,
	ACTION_AB_DEMO,
	ACTION_AB_XRT_3D,
	ACTION_AB_XRT_GRAPH,
	ACTION_EXIT
} Action;

#ifdef _NO_PROTO
extern void		DoInterpolation();
#else
extern void		DoInterpolation(double x_start, double y_start, double x_end,
					double y_end, int n);
#endif
