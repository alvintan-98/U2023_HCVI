//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DSQ_TMU_H
#define DSQ_TMU_H

#include "DdpCommon.h"
#include "DpcSys.h"

class DDPDLL_API DSQTMU: public BaseReference
{

public:
	DSQTMU ();
// low level register access

    void SetAddrLO (const unsigned short val);
    const unsigned short GetAddrLO (void);
    void SetAddrHI (const unsigned short val);
    const unsigned short GetAddrHI(void);

    void SetData0 (const unsigned short val);
    const unsigned short GetData0 (void);
    void SetData1 (const unsigned short val);
    const unsigned short GetData1 (void);
    void SetControl (const unsigned short val);
    const unsigned short GetControl (void);
    void SetStatus (const unsigned short val);
    const unsigned short GetStatus (void);
// Board Level Functions Available to User
	void DSQTMUReset ( void );
	void DSQTMUInit ( void );
	void DSQTmuEnableArm ( DDP_TMU_ARM_SRC armSrc );
	void DSQTMUTDCReset ( void );
	void DSQTMUModeClear ( DDP_TMU_MODE mode );
	BOOL TMUSetFreqCount ( const unsigned short count_hi, const unsigned short count_low );
	BOOL TMUSetRange ( DDP_TMU_RANGES range );
	BOOL TMUSetMode ( DDP_TMU_MODE mode, DDP_TMU_PRESCALER prescaler );
	BOOL DSQMUXSelect ( unsigned short select );
	BOOL DSQGetMUXSelect ( unsigned short *select );
	BOOL DSQHOLDOFFSet ( unsigned short set_to );
	BOOL DSQHOLDOFFSet ( unsigned short set_def, const double set_to );
    BOOL DSQTMUSetArmChannel ( DDP_TMU_COMP comp, 
                            DDP_TMU_SLOPE slope, 
                            DpcSys * dpc,
                            short chanNum,
							const BOOL busConnect);
	BOOL TMUSetFalling (
							DDP_TMU_ARM_SRC armSrc,             // TMU trigger
							short  chanNum,
							double          expectValue,    // expected measure result
							DpcSys          * dpc,
							const BOOL      calFlag);
	BOOL TMUSetFrequency (
							DpcSys      * dpc,
                            short       chanNum,
							DDP_TMU_ARM_SRC armSrc,         // TMU arm source
							DDP_TMU_SLOPE  slope,          // START edge
							double      gateTime,       // Seconds
							DDP_TMU_COMP   comp,           // comparator
							double      expectFreq,     // expected freq, Hz
							const BOOL  calFlag,
							const BOOL busConnect);
	BOOL TMUSetPulse (
							DpcSys      * dpc,
							short       chanNum,
							DDP_TMU_ARM_SRC armSrc,         // TMU trigger
							DDP_TMU_SLOPE  slopeStart,     // edge start event
							DDP_TMU_SLOPE  slopeStop,      // edge stop event
							DDP_TMU_COMP   compStart,      // comparator to start measure
							DDP_TMU_COMP   compStop,       // comparator to stop measure
							double      holdOffTime,    // hold off time value
							double      expectTime,     // expected time, seconds
							const BOOL  calFlag);
	BOOL TMUSetDelay (
							DpcSys      * dpc_1,
							DpcSys      * dpc_2,
							short       chanNum_1,
							short       chanNum_2,
							DDP_TMU_ARM_SRC armSrc,         // TMU trigger
							DDP_TMU_SLOPE  slope1,         // START Edge
							DDP_TMU_SLOPE  slope2,         // STOP Edge
							DDP_TMU_COMP   compStart,      // START comparator
							DDP_TMU_COMP   compStop,       // STOP comparator
							double      holdOffTime,    // hold off time value
							double      expectTime,     // expected time, seconds
							const BOOL  calFlag,
							const BOOL	busStart,
							const BOOL	busStop);

    double			cal_fudge_factor[5];
};

#endif // DSQ_TMU_H

