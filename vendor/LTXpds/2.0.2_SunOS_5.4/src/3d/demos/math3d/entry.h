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

#ifdef ENTRY
#ifdef NDEBUG
static char sccsid_h[] = "@(#)entry.h	3.3	00/03/22	KL Group Inc.";
#endif
#endif

#if defined(sun) && !defined(SOLARIS) && defined(__GNUC__)
int fprintf(FILE *stream, char *format, ...);
#endif

typedef struct {
	Widget	form, text, up_arrow, down_arrow;
	int		min, max;
} Counter;

typedef struct {
	Widget	form, label, text;
} Entry;

typedef struct {
	Widget	text;
	double	min, max;
} Range;

#ifdef _NO_PROTO
extern Widget		CreateSeparator();
extern XmFontList	UseFont();
extern char			*UniqueName();
extern double       ExtractDouble();
extern double       GetRangeValue();
extern double       GetTextWidgetValue();
extern int			GetCounterValue();
extern void			AlignFields();
extern void         CreateButton();
extern void			CreateEntry();
extern void			CreateLabel();
extern void			CreateMathCounter();
extern void			CreateRange();
extern void			CreateRowColumn();
extern void			ErrorMsg();
extern void			SetTextWidgetValue();
#else

extern Widget		CreateSeparator(Widget parent);
extern XmFontList	UseFont(Widget w, char *font_name);
extern char			*UniqueName();
extern double		ExtractDouble(Widget w);
extern double		GetRangeValue(Range *range);
extern double		GetTextWidgetValue(Widget w);
extern int			GetCounterValue(Counter *counter);
extern void			AlignFields(Widget dummy, ...);
extern void			CreateButton(Widget *button, Widget parent, char *title);
extern void			CreateEntry(Entry *entry, Widget parent,
								char *prompt, int columns);
extern void			CreateLabel(Widget *label, Widget parent, char *name);
extern void			CreateMathCounter(Counter *counter, Widget parent,
									  String label, int min, int max);
extern void			CreateRange(Range *range, Widget parent, double min,
								double max, double value, int columns);
extern void			CreateRowColumn(Widget *rowcol, Widget parent);
extern void			CreateToggle(Widget *tog, Widget parent, char *name,
								 Boolean on);
extern void			ErrorMsg(Widget parent, char *msg);
extern void			SetTextWidgetValue(Widget w, double value);
#endif
