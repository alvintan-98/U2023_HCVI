//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************
// Dec 11, 2000
//DPCPinControl::
//	BOOL KeepAliveStatus ( void )
//	const DDP_PIN_DATA GetKeepAliveData ( void )
//	BOOL GetMultiplexStatus( void )
//	const DDP_CLOCK_SET GetClock( void )

#ifndef INC_DPCPCONTROL
#define INC_DPCPCONTROL

#include "CBoard.h"
#include "DdpCommon.h"
#include "DpcBase.h"


// the constant below defines 1lsb of vernier register
#define VERNLSBNSEC (double)	0.21525
#define VERNHALFLSBNSEC			VERNLSBNSEC/2.0

typedef struct {
    unsigned short count;
    unsigned short vernier;
} DDP_TIMING_BITS;

typedef enum {
    DDTimingStart,
    DDTimingEnd
} DDTimingType;

class DDPDLL_API DPCPinControl : public BaseReference
{
public:


	// Timing Control

	const DDP_FORMAT GetShadowFormat ( void );

	BOOL GetShadowMultiplexStatus( void );

	void SetHVDPStatus(BOOL value);

	BOOL SetTimingValues ( const int tsetNum, const DDP_TIMING_EDGE timing,
        const double startTime, const double stopTime, const double period, const BOOL calFlag );
	void GetShadowTimingValues (const int tsetNum,  const DDP_TIMING_EDGE edgeType, 
		double * startTime, double *stopTime);
    void CvtTimingValueToBits (const double value, const double period, DDP_TIMING_BITS *bitVals);
    const double  CvtTimingBitsToValue (const DDP_TIMING_BITS *bitVals, const double period );
	void SetTimingBits ( const int tsetNum,  const DDP_TIMING_EDGE timing, const DDTimingType,
        const double period, DDP_TIMING_BITS *bitVals );
	void GetTimingBits ( const int tsetNum, const DDP_TIMING_EDGE timing, const DDTimingType,
        const double period, DDP_TIMING_BITS *bitVals );
    const double GetCalVal (const int tsetNum, const DDP_PIN_DELAYS calType);

    void KeepAliveData    (const DDP_PIN_DATA kaData);
    void KeepAliveDisable (void);
	BOOL KeepAliveStatus (void);

    void FailureEnable  (void);
    void FailureDisable (void);
    void Format (const DDP_FORMAT format);
	const DDP_CLOCK_SET GetShadowClock ( void );
    void SetPinControl (const DDP_PIN_VALUE pinValue, const int state );
	const int GetShadowPinControl ( const DDP_PIN_VALUE pinValue );
    void SetPinNumber(const unsigned short n) {m_pinNumber = n;}
	void SetTsetNumber (const int tsetNum);
	const unsigned int GetFailCounter (void);

	void SetDCLTmTerm ();

private:
	int m_pinNumber;

};

#endif //INC_DPCPCONTROL
