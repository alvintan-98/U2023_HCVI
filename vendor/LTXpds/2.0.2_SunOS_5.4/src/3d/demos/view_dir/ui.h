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

#ifdef _UI_
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)ui.h	3.2	00/03/22	KL Group Inc.";
#endif
#endif

typedef struct {
	Widget	form, text, up_arrow, down_arrow;
	int		min, max;
} Counter;

typedef struct {
	Widget	form, label, text;
} Entry;



#ifdef _NO_PROTO

extern void CounterCreate();
extern void SetEntryValue();
extern int	GetCounterValue();

#else

extern void	CounterCreate(Counter *counter, Widget parent, String label, 
									int min, int max);
extern void	SetEntryValue(Widget w, int value);
extern int	GetCounterValue(Counter *counter);

#endif
