//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DPC_CREF_H
#define DPC_CREF_H

#include "CBoard.h"
#include "DdpCommon.h"
#include "../../Dpc/DpcBoard.h"

#define DDP_REFMaxV   ((double)9.25)
#define DDP_REFMinV   ((double)2.25)
#define DDP_REFRangeV (DDP_REFMaxV + DDP_REFMinV)
#define DDP_REFNbits  12
#define DDP_REFNCodes ((1<<DDP_REFNbits)-1)

#define DDP_REFMaxV2   ((double)9.0535)
#define DDP_REFMinV2   ((double)4.0535)
#define DDP_REFRangeV2 (DDP_REFMaxV + DDP_REFMinV)
#define DDP_REFNbits2  16
#define DDP_REFNCodes2 ((1<<DDP_REFNbits)-1)
#define DDP_PPMU_Res  160
#define DDP_DCL_Res   100

class DDPDLL_API DPCChanRef : public BaseReference
{
public:

// Reference Control

	void SetBits ( const int pin, const DDP_REF ref, const register_t dacBits );
	void SetValue ( const int pin, const DDP_REF ref, const double dacValue, const BOOL calFlag );
                           
	const register_t CvtValueToBits (const int pin, const DDP_REF ref, const double value );
    const double ApplyCal   ( const int pin, const DDP_REF ref, const double volts );
    const unsigned short CvtVoltsToBits( const double volts);


    const unsigned short CvtCurrentToBits(const double current);
    
	//dpc2 convertions
    const unsigned short CvtVoltsToBits2( const double volts);
    const unsigned short CvtCurrentToBits2(const double current);
    const double CvtBitsToCurrent2 (const unsigned short bits);

};


#endif //DPC_CREF_H
