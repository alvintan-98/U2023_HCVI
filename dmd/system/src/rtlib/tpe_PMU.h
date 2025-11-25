/***************************************************************************************
 *
 *  Name:  	tpu_PMU.h
 *
 *  Date:	5/15/01
 *
 *  Author:	S. Griffin
 * 
 *  Description:	PMU stuctures and defn's.
 *
 *
 *  Revision History:	
 *
 *	5/15/01 S. Griffin:	Moved PMUTest I/F and PMU I/F from tpe_usr.h
 *
 *  Copyright (c) 1996,1997 Credence Memory Systems
 *
 ***************************************************************************************/
 
#ifndef _tpe_PMU_H_
#define _tpe_PMU_H_

#include "ktypes.h"

/*
 * PMUTEST interface
 */
RESULT TPEGetPmuTestResult(void);
int TPEGetPmuMeasurement(ELEC *emval);
RESULT TPEJudgeResult(const ELEC *meas, const LIMIT *ulim, const LIMIT *llim);
int TPEGetPmutestForceValue(ELEC *fval);
RESULT TPEExecPmutest(void);


/*
 * PMU interface
 */
int TPEPmuSetBumpV(REAL rval);
int TPEPmuBumpUp(void);
int TPEPmuBumpDown(void);
int TPESetPmuVoltage(REAL voltage);
int TPESetPmuCurrent(REAL amp);
int TPESetAdcSampleInterval(UINT usec);
int TPEGetPmuForceValue(ELEC *elec);
RESULT TPEAdcMeasure(void);
PUBLISH_CHOOK int TPEGetAdcMval(INT adc_addr, ELEC *meas);


#endif /* tpe_PMU_H_ */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
