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

#ifndef _ui_h
#define _ui_h

typedef enum	{
	STATE_OK,
	STATE_CAUTION,
	STATE_LOSER,
	STATE_WINNER
} Bomb_state;

extern XtAppContext		app_context;
extern Boolean			mono;
extern Widget			table_w;

extern void start_timer();
extern void clear_timer();
extern void stop_timer();

#ifdef _NO_PROTO
extern void set_bomb_state();
extern void set_level();
extern void ui_setup();
extern void set_counter();
#else
extern void set_bomb_state(Bomb_state state);
extern void set_level(int level);
extern void ui_setup(Widget top);
extern void set_counter(int value);
#endif

#if defined(UI) && defined(NDEBUG)
static char sccsid_h[] = "@(#)ui.h	5.3	00/03/22	KL Group Inc.";
#endif

#endif
