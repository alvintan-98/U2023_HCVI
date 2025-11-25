/***************************************************************************************
 *
 *  Name:  	tpe_ELEC.h
 *
 *  Date:	5/15/01
 *
 *  Author:	Stephanie Griffin
 * 
 *  Description:  ELEC function prototypes	
 *
 *
 *  Revision History:	
 *
 *	5/15/01; S. Griffin;  Moved from tpe_usr.h	
 *
 *  Copyright (c) 1996,1997 Credence Memory Systems
 *
 ***************************************************************************************/
 
#ifndef _tpe_ELEC_H_
#define _tpe_ELEC_H_

#include "ktypes.h"

/*
 * ELEC utility functions interface
 */
void ElecCpy(ELEC *dest, ELEC *src);
const char *ElecStr(ELEC *elec);
int ElecDivide(ELEC *result, ELEC *val);
int ElecMultiply(ELEC *result, ELEC *val);
int ElecAdd(ELEC *result, ELEC *val);
int ElecSubtract(ELEC *result, ELEC *val);
BOOL IsVolts(ELEC *elec);
BOOL IsAmps(ELEC *elec);
BOOL IsSeconds(ELEC *elec);
BOOL ElecUnitsMatch(ELEC *elec1, ELEC *elec2);
void ElecSetAmps(ELEC *elec, double val);
void ElecSetVolts(ELEC *elec, double val);
void ElecSetSeconds(ELEC *elec, double val);
void ElecSetScalar(ELEC *elec, double val);



#endif /* tpe_ELEC_H_ */
/* DO NOT ADD ANYTHING BELOW THIS LINE */

