#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightCardDDSV1.h"  

#include "CSCMultiWaveDLog.h"
 
#include <cmath>

using namespace std;

using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightCardDDSV1

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardDDSV1::CSCMultiWaveEightCardDDSV1(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardDDS(p)
{
	MW_LOG << "CSCMultiWaveEightCardDDSV1::CSCMultiWaveEightCardDDSV1" << (void*)p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDDSV1

@param

@return 

*****************************************************************************/

CSCMultiWaveEightCardDDSV1::~CSCMultiWaveEightCardDDSV1()
{
	MW_LOG << "CSCMultiWaveEightCardDDSV1::~CSCMultiWaveEightCardDDSV1" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDSV1::initRegister()
{
	MW_LOG << "CSCMultiWaveEightCardDDSV1::initRegister" << MW_LOG_END;
	
	m_register->CFR1		= 0x280;
	m_register->CFR2_LOW	= 0x288;
	
	m_register->CFR2_LOW_BITS.CLOCK_DRIVER_INPUT	= 0x000c0000;
	m_register->CFR2_LOW_BITS.CLK_DRIVER_PWD		= 0x00100000;
	m_register->CFR2_LOW_BITS.CLK_DIVIDER_PWD		= 0x00800000;
	m_register->CFR2_LOW_BITS.CHARGE_PMUP_B1		= 0x00000010;
	m_register->CFR2_LOW_BITS.LOCK_DETECT_MODE		= 0x01000000;
	
	m_register->CFR2_HIGH	= 0x28C;
	m_register->PCR0_LOW	= 0x2B0;
	m_register->PCR0_HIGH	= 0x2B4;
	m_register->PCR7_LOW	= 0x2E8;
	m_register->PCR7_HIGH	= 0x2EC;
}
