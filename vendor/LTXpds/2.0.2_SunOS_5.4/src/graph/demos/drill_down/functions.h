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

#ifdef FUNCTIONS
#ifdef NDEBUG
static char sccsid_h[] = "@(#)functions.h	4.12 00/03/22 KL Group Inc.";
#endif
#endif

#include <stdio.h>
#include <Xm/XrtGraph.h>

#ifdef XRT_USE_FLOAT
#define XrtFloat float
#else
#define XrtFloat double
#endif

#if defined(sun) && !defined(SOLARIS) && defined(__GNUC__)
int fprintf(FILE *stream, char *format, ...);
#endif

#ifndef _NO_PROTO
typedef XrtFloat (*Renderer)(XrtFloat **, int, int, char *);

extern Renderer function_by_name(char *name);
#else
typedef XrtFloat (*Renderer)();

extern Renderer function_by_name();
#endif
