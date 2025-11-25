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

#ifdef CONTROLS
#ifdef NDEBUG
static char sccsid_h[] = "@(#)controls.h	3.2 00/03/22 KL Group Inc.";
#endif
#endif

typedef struct _coordinate		Coordinate;
typedef struct _selected_point	SelectedPoint;

struct _coordinate {
	char			*name;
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
	Widget				graph;
	Xrt3dData			*data;
	Xrt3dInterpMethod	spline_method;
/*=these are resources that will be set=*/
	Boolean				draw_contours;
	Boolean				hash_distn;
	Xrt3dZoneMethod		zone_method;
	Xrt3dDistnTable		*distn_table;
/*======================================*/
	Boolean				used;
	Boolean				original;
	double				xstart, xend;
	double				ystart, yend;
	int					nx, ny;
} SplineGraph;

extern	SplineGraph			graph_table[];
extern	int 				num_graphs;
extern	Xrt3dInterpMethod   SplineMethod;
extern	Boolean             hash_distn;
extern	Boolean             draw_contours;
extern	Xrt3dZoneMethod     zone_method;



#ifndef _NO_PROTO
extern void		GetPixBoundaries(Widget w, XtPointer client_data, 
					XtPointer call_data);
extern void		CreateNewGC(Widget xrt3d);
extern void		UpdateSpline(void);
extern void		CreateAndUpdateInfoArea(SplineGraph *sgraph);
extern void		ProcessData(Xrt3dData *xrt_data, Boolean set_sgraph);
extern char *	CreateName(char *name, char *type);
extern void		ResetDrag(void);
extern void 	MoveLine(Widget w, XEvent *event);
extern void		StartDrag(Widget w, XEvent *event);
extern void		ApplyDrag(Widget w, XEvent *event);
extern void		EndDrag(Widget w, XEvent *event);
extern void		ExposeCB(Widget w, XtPointer client_data,
						 Xrt3dCallbackStruct *cbs);
extern void		CreateParamsDialog(Widget parent, Boolean popup);
extern void		ParamsApplyCB(Widget w, XtPointer client_data, 
								XtPointer call_data);

#else
extern void		GetPixBoundaries();
extern void		CreateNewGC();
extern void		UpdateSpline();
extern void		CreateAndUpdateInfoArea();
extern void		ProcessData();
extern char *	CreateName();
extern void		ResetDrag();
extern void		MoveLine();
extern void		StartDrag();
extern void		ApplyDrag();
extern void		EndDrag();
extern void		ExposeCB();
extern void		CreateParamsDialog();
extern void     ParamsApplyCB();
#endif
