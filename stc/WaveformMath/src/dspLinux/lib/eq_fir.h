/************************************************************************
 *                                                                      *
 *                              eq_fir.h                                *
 *                                                                      *
 ************************************************************************
 *                                                                      *
 * Version 1.0, May 22, 1985                                            *
 * Copyright (c) Tektronix 1985                                         *
 * Copyright (c) 1991 Credence Systems Corp.                            *
 *                                                                      *
 ************************************************************************
 */

/*
 * This file contains the code for the spd include file "eq_fir.h"
 */

#define	MAXBANDS	10	/* max number of bands in filter	*/

/*
 * Filter type to be designed
 */
#define	PASSSTOP	0
#define	DIFF		1
#define	HILBERT		2
#define	FUSER		3

/*
 * Filter band structure definition
 */
struct fband	{
	double	blower;		/* frequency of lower edge of band	*/
	double	bupper;		/* frequency of upper edge of band	*/
	double	bmag;		/* band mag (1, 0) or slope if DIFF	*/
	double	bwght;		/* weighting for band			*/
};
typedef struct fband	FBAND;

/*
 * Filter specification definition
 */
struct fspec	{
	int  	flen;		/* length of filter			*/
	int  	ftype;		/* filter type PASSSTOP, DIFF, HILBERT	*/
	int  	nbands;		/* number of bands in filter		*/
	FBAND	band[MAXBANDS];	/* filter band definitions		*/
};
typedef struct fspec	FSPEC;
