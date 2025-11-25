#include "CSCMultiWaveEightDMMV3.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace multiwave;
using namespace multiwave::dmm;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief CSCMultiWaveEightCardDMMV3

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardDMMV3::CSCMultiWaveEightCardDMMV3(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardDMM(p)
{
	MW_LOG << "CSCMultiWaveEightCardDMMV3::CSCMultiWaveEightCardDMMV3" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDMMV3

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardDMMV3::~CSCMultiWaveEightCardDMMV3()
{
	MW_LOG << "CSCMultiWaveEightCardDMMV3::~CSCMultiWaveEightCardDMMV3" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDMMV3::initRegister()
{
	m_register->CALS_TO_DMM_REL							= 0x19d0;
	
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_HI_GUARD	= 1<<0;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_LO_GUARD	= 1<<1;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FH			= 1<<2;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_FL			= 1<<3;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SL			= 1<<4;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_SH			= 1<<5;
	m_register->CALS_TO_DMM_REL_BITS.CAL_LO_F_AGND		= 1<<6;
	m_register->CALS_TO_DMM_REL_BITS.REL_CAL_N			= 1<<7;
}
