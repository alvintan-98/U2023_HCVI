/******************************************************************************

	    COPYRIGHT (c) 1988, 1990 by Globetrotter Software Inc.
	This software has been provided pursuant to a License Agreement
	containing restrictions on its use.  This software contains
	valuable trade secrets and proprietary information of 
	Globetrotter Software Inc and is protected by law.  It may 
	not be copied or distributed in any form or medium, disclosed 
	to third parties, reverse engineered or used in any manner not 
	provided for in said License Agreement except with the prior 
	written authorization from Globetrotter Software Inc.

 *****************************************************************************/
/*	
 *	Module:	lm_select.h v3.8
 *
 *	Description: 	Macros/typedefs to make "select" argument handling
 *			transparent across systems.
 *
 *	M. Christiano
 *	7/26/88
 *
 *	Last changed:  11 Jul 1994
 *
 */

#ifndef _LM_SELECT_H_
#define _LM_SELECT_H_

#ifdef USE_WINSOCK 

#include <winsock.h>
typedef fd_set *SELECT_MASK;
#define	MASK_INIT(j, fd)	{ FD_ZERO(j); FD_SET(fd, j); }
#define ANY_SET(j)		j->fd_count
#define MASK_CREATE(mask)	mask = (SELECT_MASK) malloc((unsigned) \
						   (sizeof(fd_set)))
#define MASK_DESTROY(mask)	(void) free(mask)
#define MASK_COPY(dest, src)	{ *dest = *src; }
#define IS_SET(set, fd)		FD_ISSET( fd, set )
#define MASK_CLEAR(set, fd)	FD_CLR( fd, set )
#define MASK_SET(set, fd)	{ if (!FD_ISSET(fd, set)) FD_SET(fd, set); }
#define MASK_ZERO(set)		FD_ZERO(set)
#else
typedef int *SELECT_MASK;

#define IS_SET(mask, bit)	((mask)[(bit)/lm_bpi] & (1 << ((bit) % lm_bpi)))
#define MASK_SET(mask, bit)	(mask)[(bit)/lm_bpi] |= (1 << ((bit) % lm_bpi))
#define MASK_INIT(mask, bit)	MASK_ZERO(mask) \
				(mask)[(bit)/lm_bpi] = (1 << ((bit) % lm_bpi))
#define MASK_CLEAR(mask, bit)	(mask)[(bit)/lm_bpi] &= ~(1 << ((bit) % lm_bpi))
#define MASK_ZERO(mask)		{ int _i; for (_i = 0; _i < lm_max_masks; _i++)\
					(mask)[_i] = 0; }
#define MASK_COPY(dest, src)	{ int _i; for (_i = 0; _i < lm_max_masks; _i++)\
					(dest)[_i] = (src)[_i]; }
#define MASK_CREATE(mask)	mask = (SELECT_MASK) malloc((unsigned) \
						   (lm_max_masks * sizeof(int)))
#define MASK_DESTROY(mask)	(void) free(mask)

#define ANY_SET(mask)	l_any_set(mask, lm_max_masks)

#endif /* USE_WINSOCK */
  
extern int lm_nofile;		
extern int lm_bpi;		
extern int lm_max_masks;	
#endif
