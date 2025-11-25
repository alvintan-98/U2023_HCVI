#ifndef DEBUG_STATEMENT_H
#define DEBUG_STATEMENT_H

/***************************************************************************

	%P%

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	Created: Mei-Mei Su Thu Jul 25 14:20:00 PDT 1991

	debug_statement.h is a file that can be used to bypass some of
	the features in the build  or to add needed functions that is 
	required in pre-integration stages. Having this blank include
	file in the system is better than keeping two separate set of
	code, one with the #include <debug_statement.h> and one without.
	

 ***************************************************************************/

/*** example of use: If a statement_id is required, but the project is not */
/*** ready yet, then just define it with a #define here.                   */

/* #ifndef EV_CAL_DEBUG				*/
/* #define EV_CAL_DEBUG	0xFFFFFFFF		*/
/* #endif					*/

#endif /*!DEBUG_STATEMENT_H */
