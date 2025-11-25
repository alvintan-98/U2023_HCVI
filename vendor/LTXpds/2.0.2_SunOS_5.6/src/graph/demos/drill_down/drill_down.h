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

#ifdef DRILL_DOWN
#ifdef NDEBUG
static char sccsid_h[] = "@(#)drill_down.h	4.12	00/03/22	KL Group Inc.";
#endif
#endif

#define BUFSIZE 256

typedef struct globdata {
	int					num_points;
	int					num_sets;
	int					num_pointdata;
	int					num_setdata;
	char				*header;
	XrtAnnoMethod		axis_type;
	XrtTimeUnit			time_unit;
	time_t				base;
	time_t				step;
} globdata_t;

typedef struct pointdata {
	char				*point_label;
	int					num_points;
} pointdata_t;

typedef struct setdata {
	char				*set_label;
	char				**use;
	XrtFloat			*data;
	Renderer			renderer;
	char				*params;
} setdata_t;

typedef struct path {
	int					set, point;
	setdata_t			*set_node;
	struct path			*next;
} path_t;

typedef struct info {
	int					num_sets, num_points;
	int					start_point, point_level;
	setdata_t			*current;
} info_t;

typedef enum { forward, backward, up, down, left, right } direction_t;

/* Exported variables */
#define NUM_GRAPH		6
extern Widget			graph[NUM_GRAPH];

extern pointdata_t		*pointdata;
extern setdata_t		*setdata;
extern globdata_t		globdata;
extern setdata_t		*root;

#ifndef _NO_PROTO
int compar_setdata(const void *, const void *);
int compar_pointdata(const void *, const void *);
char *get_float(char *string, XrtFloat *float_ptr);
int imod(int x, int y);
#else
int compar_setdata();
int compar_pointdata();
char *get_float();
int imod();
#endif
