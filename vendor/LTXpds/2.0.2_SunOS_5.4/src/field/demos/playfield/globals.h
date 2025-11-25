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

#ifndef _GLOBALS_H
#define _GLOBALS_H

#ifdef _GLOBALS_C
static char sccsid_h[] = "@(#)globals.h	2.4 00/05/19 KL Group Inc.";
#endif

#define NUM_FIELDS 5

typedef enum{
  FLD_INVALID = -1,
  FLD_INT = 0,  /* MUST start at 0 because we use these values to
				 * index the pageList array */
  FLD_STRING,
  FLD_FLOAT,
  FLD_CURRENCY,
  FLD_DATE
} FIELD_TYPE;


#endif /*_GLOBALS_H*/
