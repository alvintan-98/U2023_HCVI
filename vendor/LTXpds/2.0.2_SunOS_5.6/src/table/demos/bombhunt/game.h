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

#ifndef _game_h
#define _game_h

#ifdef _NO_PROTO
extern void change_flag();
extern void preview_cell();
extern void preview_region();
extern void change_preview_region();
extern void expose_region();
extern void game_start();
extern void game_level();
extern void select_cell();
extern void check_region();
#else
extern void change_flag(Widget w, int row, int col);
extern void preview_cell(Widget w, int row, int col, Boolean flag);
extern void preview_region(Widget w, int row, int col, Boolean flag);
extern void change_preview_region(Widget w, int r1, int c1, int r2, int c2);
extern void expose_region(Widget w, int row, int col);
extern void game_start();
extern void game_level(int level);
extern void select_cell(Widget w, int row, int col);
extern void check_region(Widget w, int row, int col);
#endif

#if defined(GAME) && defined(NDEBUG)
static char sccsid_h[] = "@(#)game.h	5.3	00/03/22	KL Group Inc.";
#endif

#endif
