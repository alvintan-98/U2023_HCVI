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

#ifndef _load_h_
#define _load_h_

#ifdef NDEBUG
static char load_sccsid_h[] = "@(#)load.h	4.3 00/03/22 KL Group Inc.";
#endif

extern Widget build_tree(
#ifndef _NO_PROTO
		Widget tree, String current_path, Boolean show_hidden
#endif
);

extern String constructPath(
#ifndef _NO_PROTO
		Widget root, Widget node, String separator, String buffer
#endif
);

extern Boolean load_dir(
#ifndef _NO_PROTO
		Widget tree, Widget parent, String path, Boolean show_hidden
#endif
);

/*
 * A little magic to make SunOS compile free of warnings with gcc -Wall
 */
#if defined(sun) && !defined(SOLARIS) && defined(__GNUC__) 
/* && !defined(_NO_PROTO) */

int		fprintf		(FILE *stream, char *format, ...);
int		rename		(char *path1, char *path2);
char* 	strerror	(int errnum);
int 	lstat		(char *path, struct stat *buf);
int 	fork		();
int 	fread		(char *ptr, int size, int nitems, FILE *stream);
int 	fwrite		(char *ptr, int size, int nitems, FILE *stream);
#endif


#ifndef __VMS
    /* Unix path name */
#	define PATH_FORMAT "%s:%s/"
#	define SEPARATOR   "/"
#	define DIRTOKENS "/"
#	define PATH_PREFIX "/"
#	define BACKSEARCHCHAR '/'
#	define CURRENT_DIR 	"./"
#	define ROOT_DIR 	"/"
#else
    /* VMS path name */
#	define PATH_FORMAT "%s:[%s]"
#	define SEPARATOR   "."
#	define DIRTOKENS "[.]"
#	define PATH_PREFIX "????:"
#	define CURRENT_DIR 	"[.]"
#endif


#endif /* _load_h_ */
