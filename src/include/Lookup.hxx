#ifndef LOOKUP_HXX
#define LOOKUP_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: Lookup.hxx - Definition for the Lookup procedure which
		performs symbol table access for the expression processor.

	Created: Mike Carney - at some unrecorded date.

	History:
		7/30/90 - DVO - added fourth parameter.

 ***************************************************************************/

#include <stdio.h>
#include "expr.hxx"

ExprPtr Lookup(char *obj, char *q1 = NULL, char *q2 = NULL, char *q3 = NULL, char *q4 = NULL, char *q5 = NULL);
#endif

