/*							
 *  Copyright (c) Tektronix 1985 - 1989
 *  Copyright (c) 1991 Credence Systems Corp.
 */					

#ifndef INCLUDE_SPD_H
#define INCLUDE_SPD_H

/*
 * This file contains the general definitions used throughout the MST Library.
 */


/*
 * General System Definitions
 */

#define VERSION "MST Library V1.0"

/*
 * Min and Max numeric values for the various number types
 */

#ifndef MINSHORT
#define MINSHORT	-32768
#endif

#ifndef MINLONG
#define MINLONG		-2147483647L
#endif

/*
 * Mask definition for random number generators
 * Defined so that generators will work when a int  type is
 * representable by at least 32 bits
 */

#define	RANDMASK	0X7FFFFFFFL

#endif
