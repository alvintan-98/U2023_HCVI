/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.1 $  $Date: 2004/08/23 09:04:04 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * $History: log.h $
 * 
 **************************************************************************************************
 */
#if !defined(E5DEFS_H)
#define E5DEFS_H

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <string>

// Program includes
#include "fdstypes.h"

enum HCAck_e
{
	HCACK_COMMAND_PERFORMED,
	HCACK_CMD_NOT_EXIST,
	HCACK_CANNOT_PERFORM_NOW,
	HCACK_PARAMETER_INVALID,
	HCACK_WILL_BE_PERFORMED,
	HCACK_REJECTED,
	HCACK_OBJ_NOT_EXIST
};

enum CPAck_e
{
	CPACK_NAME_NOT_EXIST = 1,
	CPACK_ILLEGAL_VALUE,
	CPACK_ILLEGAL_FORMAT
} CPACK;


#endif /* E5DEFS_H */

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
