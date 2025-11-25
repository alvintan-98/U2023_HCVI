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

#if defined(CONTROLS) && defined(NDEBUG)
static char sccsid_h[] = "@(#)controls.h	2.16 00/04/28 KL Group Inc.";
#endif

#define NUMX 21
#define NUMY 21
#define DEFAULT_NUM_INTERPOLATE	20
#define MAX_INTERPOLATE 64

typedef struct {
	Widget	form;
	Widget	text;
	Widget	up_arrow, down_arrow;
	int		min, max;
	int		value;
} Counter;

typedef struct _coordinate		Coordinate;
typedef struct _selected_point	SelectedPoint;

struct _coordinate {
	Widget			form;
	Widget			text;
	SelectedPoint	*parent;
	double			min, max;
	double			value;
};

struct _selected_point {
	Widget			form;
	Coordinate		*x_coord;
	Coordinate		*y_coord;
	double			zvalue;
	int				pix_x;
	int				pix_y;
};

typedef struct {
	Widget	form;
	Widget	label;
	Widget	text;
} Entry;

extern Boolean	at_least_one_drawn;

#ifdef _NO_PROTO

extern Widget	CreateControls();
extern void		CreateNewGC();
extern void		ProcessInputData();
extern void		ExposeCB();
extern void		ResetDrag();
extern void		MoveLine();
extern void		StartDrag();
extern void		ApplyDrag();
extern void		EndDrag();
extern char *	UniqueName();

#else

extern Widget	CreateControls(Widget parent);
extern void		CreateNewGC(Widget xrt_3d);
extern void		ProcessInputData(Xrt3dData *xrt_data);
extern void		ExposeCB(Widget w, XtPointer client_data, 
								Xrt3dCallbackStruct *cbs);
extern void		ResetDrag();
extern void		MoveLine(Widget w, XEvent *event, String *params, Cardinal *nparams);
extern void		StartDrag(Widget w, XEvent *event, String *params, Cardinal *nparams);
extern void		ApplyDrag(Widget w, XEvent *event, String *params, Cardinal *nparams);
extern void		EndDrag(Widget w, XEvent *event, String *params, Cardinal *nparams);
extern char *	UniqueName();
#endif
