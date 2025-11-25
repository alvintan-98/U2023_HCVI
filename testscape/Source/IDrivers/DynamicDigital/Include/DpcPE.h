//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DPC_PE_H
#define DPC_PE_H


#include "DdpCommon.h"
#include "CBoard.h"

#define DDPMUMaxV   ((double)7.25)
#define DDPMUMinV   ((double)2.25)
#define DDPMURangeV (DDPMUMaxV + DDPMUMinV)
#define DDPMUNbits  12
#define DDPMUNCodes ((1<<DDPMUNbits)-1)
#define DDPMUFIRangeV   ((double)8.475)

class DDPDLL_API DPCPEControl : public BaseReference
{
public:

	// Pin Electronics and Relay Control


    void SetPinRelay (const int pinNum, DDP_PIN_RELAY relay, DDP_RELAY_STATE state);
    const unsigned short GetPinRelays (const int pinNum);

    void SetPinControl (const DDP_PIN_VALUE pinValue, const DDP_RELAY_STATE state );
    DDP_RELAY_STATE  GetPinControl (const DDP_PIN_VALUE pinValue );

	void SetTMUStartEnable ( unsigned short mask );
	BOOL GetTMUStartEnable ( void );
	void SetTMUStartSelect ( unsigned short mask );

	BOOL GetShadowTMUStop1Enable( void );
	int GetShadowTMUStop1Comp( void );
	int GetShadowTMUStop1Chan( void );


	void SetDCLLeak (const int pinNum, DCL_LEAK_MODE val);


};



class DDPDLL_API DPCPEMeasure : public BaseReference
{
public:

    
    void SetMeasureI ( const DDP_PMU_I_RANGE,	const double voltage, BOOL calFLag );
    void SetMeasureV ( const DDP_PMU_I_RANGE, const double	current, BOOL calFLag);
    const double Measure (BOOL calFLag, BOOL CM_CalFlag = TRUE);

    void SetPEPMUControl ( int pinNum, register_t bitMask, register_t bitValue );
	const register_t GetPMUData ( void );
	void SetPMUFVBits ( register_t dacBits );
	const register_t GetPMUFVBits ( void );
	void SetPMUFIBits ( register_t dacBits );
	const register_t GetPMUFIBits ( void );
	
	void SetPMUFVValue ( double	volts, BOOL calFlag);
	
	void SetPMUFIValue (const DDP_PMU_I_RANGE, double current, BOOL calFlag );

    const double ApplyCalForceVolts     ( const double volts );
    const double ApplyCalForceCurrent   ( const DDP_PMU_I_RANGE, const double current);
    const double ApplyCalMeasureVolts   ( const double volts );
    const double ApplyCalMeasureCurrent ( const DDP_PMU_I_RANGE, const double current);
    const double ApplyCMCalMeasureCurrent ( const DDP_PMU_I_RANGE, const double current, const double volts);
    const double UnApplyCalForceVolts     ( const double volts );
    const double UnApplyCalForceCurrent   ( const DDP_PMU_I_RANGE, const double current);

    const unsigned short CvtVoltsToBits( const double volts);
    const double CvtBitsToVolts ( const unsigned short bits );
    const unsigned short CvtCurrentToBits(const DDP_PMU_I_RANGE, const double current);
    const double CvtBitsToCurrent (const DDP_PMU_I_RANGE, const unsigned short bits);

	void SetGnGEnable (const int pinNum, BOOL val);
	void SetClEnable (const int pinNum, BOOL val);
};

#endif // DPC_PE_H

