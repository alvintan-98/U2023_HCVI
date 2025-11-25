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

#if defined(PLAY) && defined(NDEBUG)
static char sccsid_h[] = "@(#)play.h	5.2	00/03/22 KL Group Inc.";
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

extern Collection 	collections[];
extern int		  	ncolls;
extern char			*rfile, *scriptFile;
extern Widget		toplevel, graph_win, xrt_widget, routine_dialog;
extern XtResource	*resources;
extern Cardinal		num_resources;
extern Boolean		nores;

#ifndef _NO_PROTO
extern Boolean		convert_and_assign(Widget w, XtResource *, XrmValue *, Arg *);
extern void			put_in_text(XtResource *, String value);
extern void			extract_list(List *);
extern void			extract_current(void);

#else
extern Boolean		convert_and_assign();
extern void			put_in_text();
extern void			extract_list();
extern void			extract_current();

#endif
