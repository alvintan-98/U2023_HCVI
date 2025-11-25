
/***************************************************************************************
 *
 *  Name:  	tpe_misc.h
 *
 *  Date:	5/15/01
 *
 *  Author:	Stephanie Griffin
 * 
 *  Description:	Miscellaneous tpe structs
 *
 *
 *  Revision History:	
 *
 *	5/15/01; S. Griffin;	Moved from tep_usr.h
 *
 *  Copyright (c) 1996,1997 Credence Memory Systems
 *
 ***************************************************************************************/
 
#ifndef _tpe_misc_H_
#define _tpe_misc_H_

#include "ktypes.h"
 
/*
 * Misc functions
 */
int TPERunTest(const char *name);
int TPESetPinState(const char *pinlist, PinState state);



/*
 * Scratch pad ram interface
 */
UINT TPEReadScratchPad(int addr);
void TPEClearScratchPad(void);

#endif /* tpe_misc_H_ */
/* DO NOT ADD ANYTHING BELOW THIS LINE */

