
/* 
 * TPA CPU board specific stuff for 68040 boards
 * MMS  10/18/93
 */

#include <stdio.h>
#include <stdarg.h>
#include <tpa.h>

int 
cal_ftoi( float value, float offset, float lsb)
{
	return((int) ((value - offset) *lsb));
}


