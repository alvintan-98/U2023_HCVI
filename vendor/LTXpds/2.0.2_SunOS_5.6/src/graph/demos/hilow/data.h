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

#ifdef DATA
#ifdef NDEBUG
static char sccsid_h[] = "@(#)data.h	4.11 00/03/22 KL Group Inc.";
#endif
#endif

#ifndef _NO_PROTO
extern int data_get_bounds(float *min1, float *max1, float *min2, float *max2);
extern void data_set_bounds(float min1, float max1, float min2, float max2,
				int use_default);
extern void data_mark(void);
extern void data_set_header(void);
extern void data_init(void);
extern void data_add_set(int index, int recalc_bounds);
extern void data_rebuild(void);
extern void data_build_about_data(XrtData *data);
#else
extern int data_get_bounds();
extern void data_set_bounds();
extern void data_mark();
extern void data_set_header();
extern void data_init();
extern void data_add_set();
extern void data_rebuild();
extern void data_build_about_data();
#endif
