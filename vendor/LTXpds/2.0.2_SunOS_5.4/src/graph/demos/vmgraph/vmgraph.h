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

#ifdef VMGRAPH
#ifdef NDEBUG
static char sccsid_h[] = "@(#)vmgraph.h	4.11 00/03/22 KL Group Inc.";
#endif
#endif

#define MAX_HISTORY		20
#define NSETS			 3
#define NPOINTS_CPU		 2
#define NPOINTS_PAG		 3

typedef enum {
    SHOW_ALL,
    SHOW_CPU,
    SHOW_FAULTS,
    SHOW_PAGING
} Show;
 
/* Globals defined in vmgraph.c */

extern	XtAppContext		app_context;
extern	Widget				cpu_gr, flt_gr, pag_gr;
extern	XrtDataHandle		cpu_data, flt_data, pag_data;
extern	int					sample_time;    /* Current sample time (seconds) */
extern	int					count;  		/* incremented each sample */
extern	Show				show;
extern	Boolean				cpu_transposed;
extern	Boolean				pag_transposed;

extern char *unique_name();
