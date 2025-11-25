#ifndef STATEMENT_ID
#define STATEMENT_ID

/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	statement_id.h - Header file defining the enumeration of the
		statement_ids. These ids are used throughout the Trillium
		software to identify different software modules (they do
		not have to correspond exactly with statements visible to
		a customer in the Trillium test language.

	Maintenance Information:
		The entire Trillium software system must be recompiled
		whenever their are changes (additions or deletions
		especially). Also, there is a file (named
		tpa_lib/common/enum_names.c at the time of this writing) which
		must be modified to match any modifications.

	Created: Don Organ, December 1, 1988
    
        Catagories listed below:
        -----------------------
                miscellaneous high-level functions
                run-time language support (rtls) 
                run-time tester support (rtts)
                misc support functions called by rtts functions
                hardware primitives             
                4GL modules

	History:
	  3-12-90 .MED.	Added some primitive RTLS and RTTS statements.
	  3-29-90 .MED.	Changed CPMU to PMU as per decision in SAD decision log.
          1-22-91  CEM  Added SUPER_PAT and PATTERN
          2-2-92   TRK  This file and enum_names.c now have a common include file
                        called select_statements.h, this file contains all of the
                        select statements that were in enum_names.c.  The file
                        select_statements.h is broken down into several other 
                        header files that are for common things as well as
                        things that are tester arch. dependent. As with before
                        if any thing is changed in this file or the underlying
                        parts of select_statements.h envision must be rebuilt.


 ***************************************************************************/

#define SELECT( a, b, c, d, e, f )     b,

enum  statement_id {

#include "select_statements_Stage1_2.h"
#include "DS_select.h"

LAST_ID = 1000
};

#undef SELECT

#endif				       /* STATEMENT_ID */
