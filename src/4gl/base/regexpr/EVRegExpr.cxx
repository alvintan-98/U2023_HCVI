
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module:
		EVRegExpr.cxx

	Created:
		Michael D. Carney 5/9/91

	Purpose:
		Encapsulate routines to deal with regular expression processing.
		For the format of these regular expressions, see the documentation
		for sed, grep, vi, ed, or any other of a host of unix utilities
		that use regular expressions (not the C-Shell!).

	Example:
		EVRegExpr rexpr("[a-z]*EV[a-z]*");
		if (rexpr.Matches("kdjfksldskfjEVslsksdjsdlsdfk")) {
			...
		}

	History:
		5/9/91	MDC	Created

 ***************************************************************************/


#include <stdlib.h>
#include <EVRegExpr.hxx>
#include <string.h>

/* things defined in EVRegExpr_kludge.c */

/* EVRegExpr methods */
EVRegExpr::
EVRegExpr(const char *rexp)
{
	if (rexp == NULL) {
		Valid = TRUE;
		StateMachine.buffer = NULL;
	}
	else
	{
		error_code = regcomp( &StateMachine, rexp, 0);
		if( error_code == 0 ) Valid = TRUE;
		else		Valid = FALSE;
	}
}

EVRegExpr::~EVRegExpr()
{
	if( Valid && StateMachine.buffer != NULL ) regfree( &StateMachine );
}

boolean EVRegExpr::
Change(const char *rexp)
{
	if( StateMachine.buffer != NULL ) regfree( &StateMachine );
	if (rexp == NULL) {
		Valid = TRUE;
		StateMachine.buffer = NULL;
	}
	else
	{
		error_code = regcomp( &StateMachine, rexp, 0);
		if( error_code == 0 ) Valid = TRUE;
		else		Valid = FALSE;
	}
	return Valid;
}

boolean EVRegExpr::
ContainedIn(const char *string) 
{
	if (Valid) {
		if (string != NULL) {
			if( StateMachine.buffer == NULL ) return TRUE;

			error_code = regexec( &StateMachine, string, NMATCHES, pmatch, 0);
			if( error_code == 0 ) return TRUE;
			else		      return FALSE;
		}
	}
	return FALSE;
}

boolean EVRegExpr::
ExactMatch(const char *string) 
{
	if (ContainedIn(string)) {
		int len = strlen( string );
		if( StateMachine.buffer == NULL ) return TRUE;

		if(( pmatch[0].rm_so ==  '\0' ) &&
		   ( pmatch[0].rm_eo == len )) return TRUE;
		else return FALSE;
	}
	return FALSE;
}


