#ifndef __EV_CAL_H__
#define __EV_CAL_H__

/* This include file is for the calibration BFT routines to interface with */
/* the world. */

#include <tr_typedefs.h>

typedef tr_float_t ev_cal_type;		/* type of the caliburation factors stored in the BFT */
					/* make sure this is the same size as BASE_TYPE */

#define EV_MAX_CAL_PINS		256	/* maximum number of pins that is in the BFT */


#endif /*  __EV_CAL_H__ */
