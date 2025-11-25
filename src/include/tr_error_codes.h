#ifndef TR_ERROR_CODES_H
#define TR_ERROR_CODES_H

/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: tr_error_codes.h

    Created:  Mark Deome,  Date: 3-14-90

    Purpose: Error code enumeration for RTLS and RTTS routines. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-27-90 .MED.	Added some levels and primitive RTLS error codes.
	5-17-94  vas    Added RTLS error codes for pin group mix checking
	4-23-95  vas    Added RTTS error code for no data read

   ***************************************************************************** */
#include <tr_typedefs.h>

enum  tr_error_codes_t {
						/* RTLS error codes */
  EVe_NO_ERROR,
  EVe_LIMIT_ERROR,			/* limit check error */
  EVe_MULTI_VALUES,			/* multiple values found */
  EVe_BAD_REG_NAME,			/* bad register name */
  EVe_PG_NOT_ALLOC,			/* pin_group not allocated */
  EVe_PG_ALLOC,				/* pin_group already allocated */
  EVe_PG_SMALL_SIZE,			/* pin_group not that big */
  EVe_PG_BAD_VALUE,			/* pin_group number too big or small */
  EVe_DPS_NAME,				/* dps_def not allocated */
  EVe_BAD_PIN_NUMBER,			/* pin_number not allocated */
  EVe_NO_AUX_RELAY,			/* channel not containing aux relay */
  EVe_BAD_TESTER_PIN,			/* tester pin not allocated */
  EVe_UNKNOWN,				/* unknown failure */
  EVe_BAD_RESOURCE,			/* resource bad for system_reset */
  EVe_UNIT_CONTROL,			/* unit control error */
  EVe_WRONG_BOARD,			/* configuration - wrong board in slot */
  EVe_BOARD_MIX,			/* configuration - mix of boards */
  EVe_BAD_CRATE,			/* initialize_tester - crate parameter */
  EVe_INIT_MODE,			/* initialize_tester - mode parameter */
  EVe_CONFIG_OVER,			/* config not enough error */
  EVe_LIMIT_FAIL,			/* relational check failure */
  EVe_RANGE_FAIL,			/* relational range check failure */
  EVe_ODD_MUX_PIN,			/* odd pin passed as mux pin */
  EVe_MUX_PAIR_USED,			/* mux pair being used */
  EVe_STD_LEVELS_ERROR,			/* constraint check failure */
  EVe_GT_LIMIT_FAIL,			/* greater than failure */
  EVe_LT_LIMIT_FAIL,			/* less than failure */
  EVe_AGT_LIMIT_FAIL,			/* absolute greater than failure */
  EVe_ALT_LIMIT_FAIL,			/* absolute less than failure */
  EVe_PG_NOT_SIG,                       /* pin_group does not contain only device signal pins */
  EVe_PG_NOT_PWR,                       /* pin_group does not contain only device power pins */
  EVe_HCOVI_PINS_ERROR,                  /* expacted only one HCOVI channel on each board */
  EVe_DPS_MISSING_RESOURCE,             /* corresponding cbit source not available */

						/* RTTS error codes */
  EVe_RTTS_ERRORS = INT_MAX - 100,	/* start of RTTS error codes */
  EVe_FIFO_FULL,			/* TPA fifo memory full error */
  TRE_TPA_MEMORY,			/* TPA memory full error */
  TRE_PG_NOT_FOUND,			/* pin_group not found */
  TRE_PG_RECURSIVE,			/* recursive pin group error */
  TRE_PG_OVERFLOW,			/* No more pin group number */
  EVe_BID_CHANGE,			/* board id change occured */
  EVe_BID_ARRAY_ERROR,			/* BID array too small */
  EVe_PT_MEM_FULL,			/* pattern memory full */
  EVe_PT_BAD_ID,			/* bad pid or pmid */
  EVe_PT_SHARED_ID,			/* operation on shared pid */
  EVe_TPA_NON_SYNC,			/* TPAs cannot be synced up */
  EVe_NO_DATA_READ,			/* register read was not performed */
  EVe_PT_SHARED_MISSING,		/* expected shared ID not found */
  EVe_UNRESOLVED_CAL,
  EVe_FX1_NO_AUX_RELAY,                 /* There is no Auxillary relay on X-series testers*/
  EVe_SILENT_ERROR                      /* this error was already reported, just reporting faulting condition */
};

#endif				/* ifndef TR_ERROR_CODES_H */
