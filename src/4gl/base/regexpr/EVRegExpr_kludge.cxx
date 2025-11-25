
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module:
		EVRegExpr_kludge.c

	Created:
		Michael D. Carney 5/9/91

	Purpose:
		This file is nothing but a kludge to deal with the regexp.h file.
		That file is not really just an 'h' file, but has routines
		coded into it. These routines are K&R-C style, and the C++ compiler
		doesn't like them.

	History:
		5/9/91	MDC	Created

 ***************************************************************************/


#define INIT register char *sp = instring;
#define GETC() (*sp++)
#define PEEKC() (*sp)
#define UNGETC(c) (--sp)
#define RETURN(c) return (c);
#define ERROR(c) return NULL;

#include <stdio.h>
#include <regex.h>
