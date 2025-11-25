/*
 *  Copyright (c) Tektronix Inc, 1989, All Rights Reserved
 *  Copyright (c) 1991 Credence Systems Corp.
 */
#pragma once

#include "dsp_defs.h"

typedef int     Token;

typedef struct scan_state {

/*	Scanner internal state						      */

	char curChar;	/* character about to be scanned */
	int  curLoc;		/* number chars scanned since initialization */

	unsigned int CRCLookupTable[256];	/* For computing CRC check sum */
	unsigned int crc;		/* current value of crc calculation */

/*	Special input to the scanner					      */

	int	format;		/* conversion format for hex bit numbers and
				definite length arbitrary block response data */
	int	isHexBitNum; /* 1 if scanning hexidecimal bit numbers, else 0 */
	int  blockData; /* number of bytes remaining to scan for
			definite length arbitrary block response data */

/*	Information passed back from the scanner to the parser 		      */

	char	id[13];		/* buffer for last identifier (label) */
	struct {
		char	chars[255];	/* buffer for strings */
		int 	length;		/* length of string in byffer */
		} string;		/* last string scanned */
	Num	number;		/* value of last number scanned */
	}	ScanState, *ScanState_ptr;
