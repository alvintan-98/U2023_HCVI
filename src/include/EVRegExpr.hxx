#ifndef EV_REGEXPR_HXX
#define EV_REGEXPR_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module:
		EVRegExpr.hxx

	Created:
		Michael D. Carney	5/9/91

	Purpose:
		Encapsulate regular expressions for enVision use

	History:
		5/9/91	MDC	Created

 ***************************************************************************/

#include <stdio.h>
#include <tr_typedefs.h>

#ifdef LINUX
#include <regex.h>
#endif

#define EV_REGEXP_BUFSIZE 1024
#define NMATCHES 32

class EVRegExpr {
	private:
#ifdef LINUX
		regex_t StateMachine;
		regmatch_t pmatch[NMATCHES];
#else
		char StateMachine[EV_REGEXP_BUFSIZE];				/* the compiled state machine for this regular expression */
#endif
		boolean Valid;										/* is the current regular expression valid for use */
		int error_code;
	public:
		EVRegExpr(const char *rexp = NULL);
		~EVRegExpr(); 

		boolean Change(const char *rexp = NULL);			/* changes the state machine to match 'rexp' */
															/* note that if (rexp == NULL), all strings match */
															/* in the ExactMatch() && ContanedIn() methods. */
		boolean ContainedIn(const char *string);		/* checks to see if StateMachine is a substring of 'string' */
		boolean ExactMatch(const char *string);		/* checks 'string' for exact match */

};

extern EVRegExpr EV_BlankString;							/* given a string it will say if it is all blanks. a NULL
															pointer does not count as a blank string and must be checked
															separately */
#endif
