/*
 * Copyright (c) 2000, KL GROUP INC.  
 * ALL RIGHTS RESERVED 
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
 * KL GROUP MAKES NO REPRESENTATIONS AND EXTENDS NO WARRANTIES, EX-
 * PRESS OR IMPLIED, WITH RESPECT TO THE SOFTWARE, INCLUDING, BUT
 * NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
 * FITNESS FOR ANY PARTICULAR PURPOSE, AND THE WARRANTY AGAINST IN-
 * FRINGEMENT OF PATENTS OR OTHER INTELLECTUAL PROPERTY RIGHTS.  THE
 * SOFTWARE IS PROVIDED "AS IS", AND IN NO EVENT SHALL KL GROUP OR
 * ANY OF ITS AFFILIATES BE LIABLE FOR ANY DAMAGES, INCLUDING ANY
 * LOST PROFITS OR OTHER INCIDENTAL OR CONSEQUENTIAL DAMAGES 
 * RELATING TO THE USE OF THIS SOFTWARE.
 */

#ifdef PLAY
#ifdef NDEBUG
static char sccsid_h_play[] = "@(#)play.h	3.3	00/03/22 KL Group Inc.";
#endif
#endif

typedef struct	{
	char		*name;				/* name of list */
	int			nres;				/* number in list */
	XtResource	**res;				/* list of resources */
	Widget		mwidget;			/* manager */
	Widget		*twidget;			/* text widgets */
} List;

typedef struct	{
	char		*title;
	int			offset;
	int			nlists;
	List		*list;
	List		*cur_list;
	Widget		selector;
	Widget		radio_box;
} Collection;

typedef struct {
	WidgetClass		*widget_class;
	Collection		*collection;
	int				ncolls;
	XtResource		*resources;
	Cardinal		num_resources;
	XtResource		*extra_resources;
	Cardinal		num_extra;
} WidgetGroup;

extern char			*rfile;
extern WidgetGroup	group[];
extern int			ngroups;
extern int			cur_group;
extern Widget		toplevel;
extern Widget		cur_widget;
extern Widget		graph_win, xrt_widget;

#ifdef _NO_PROTO
extern void			convert_and_assign();
extern void			put_in_text();
extern void			extract_list();
extern void			extract_current();
extern void			select_group();
#else

extern void			convert_and_assign(Widget w, XtResource *resource, 
												XrmValue *rvalue);
extern void			put_in_text(WidgetGroup *grp, XtResource *res, char *value);
extern void			extract_list(List *list);
extern void			extract_current();
extern void			select_group(int which);
#endif
