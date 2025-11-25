/***************************************************************************************
 *
 *  Name:  	tpe_DPS.h
 *
 *  Date:	5/15/01
 *
 *  Author:	Stephanie Griffin
 * 
 *  Description:	DPS Definitions
 *
 *
 *  Revision History:	
 *
 *	5/15/01; S. Griffin;  Moved DPS info from tpe_usr.h	
 *
 *  Copyright (c) 1996,1997 Credence Memory Systems
 *
 ***************************************************************************************/
 
#ifndef _tpe_DPS_H_
#define _tpe_DPS_H_

#ifdef K1_RT_COMPAT
#include <k1_rt_compat\k1_rt_analog.h>
#else
#include "rt_pmudps.h"
#endif

/*
 * DPS interface functions
 */
int TPESetDpsVoltage(RtDps dps, REAL voltage);
int TPESetDpsState(RtDps dps_unit, DpsState dpsState);
int TPEDpsConnectPmu(RtDps dps_unit);
int TPEDpsDisconPmu(void);
int TPEGetDpsMeasurement(RtDps dps, ELEC *meas);



#endif /* tpe_DPS_H_ */
/* DO NOT ADD ANYTHING BELOW THIS LINE */

