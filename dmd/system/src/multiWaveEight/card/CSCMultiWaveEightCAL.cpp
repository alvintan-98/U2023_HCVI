#include "CSCMultiWaveEightCAL.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveDLog.h"

using namespace multiwave;
using namespace multiwave::cal;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief CSCMultiWaveEightCardCAL

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardCAL::CSCMultiWaveEightCardCAL(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardCAL::CSCMultiWaveEightCardCAL" << (void*) p <<  MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardCAL

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardCAL::~CSCMultiWaveEightCardCAL()
{
	MW_LOG << "CSCMultiWaveEightCardCAL::~CSCMultiWaveEightCardCAL" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return

*****************************************************************************/

void CSCMultiWaveEightCardCAL::initRegister()
{
	MW_LOG << "CSCMultiWaveEightCardCAL::initRegister" << MW_LOG_END;

	m_register->CAL_PMU_SWITCH							= 0x50304;
	 
	m_register->CAL_PMU_SWITCH_BITS.CAL_PMU_A0			= 1<<0;
	m_register->CAL_PMU_SWITCH_BITS.CAL_PMU_A1			= 1<<1;
	m_register->CAL_PMU_SWITCH_BITS.CAL_PMU_A2			= 1<<2;
	m_register->CAL_PMU_SWITCH_BITS.CAL_PMU_EN			= 1<<3;
	 
	m_register->CAL_MUX_SWITCH							= 0x48300;
	
	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0			= 1<<0;
	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1			= 1<<1;
	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2			= 1<<2;
	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN			= 1<<3;
}

/**
******************************************************************************

@brief init

@param 

@return

*****************************************************************************/

void CSCMultiWaveEightCardCAL::init()
{
	MW_LOG << "CSCMultiWaveEightCardCAL::init" << MW_LOG_END;
	
	if(m_card->isOnline() == false)
	{
		normalMemoryLogic<csc::UINT32> 		*normalLogic = m_card->getLogic()->getNormal();
	
		((validRegister*)m_register->CAL_PMU_SWITCH)->setMemoryLogic(normalLogic);
		((validRegister*)m_register->CAL_MUX_SWITCH)->setMemoryLogic(normalLogic);
	}
}


/**
******************************************************************************

@brief connectRes

@param restype_t  calResistor

@return

*****************************************************************************/

void CSCMultiWaveEightCardCAL::connectRes(restype_t  calResistor)
{
	MW_LOG << "CSCMultiWaveEightCardCAL::connectRes" << (unsigned int) calResistor << MW_LOG_END;

	csc::UINT32 data = 0;  
		
 	switch( calResistor )
	{
		case ROPEN: data = 0; break;										// 0x0000
		case R1M:   data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2 ; break;	// 0x000c
		case R100k: data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1 | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0; break;	// 0x000b
		case R10k:  data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1; break;				// 0x000a
		case R1k:   data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0; break; 				// 0x0009
		case R80R:  data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN; break;								// 0x0008
		
		default :  return;
	}

	data = (((~data) & 0xf)<<16) | data;  	// remove other
	
	m_card->writeReg(m_register->CAL_MUX_SWITCH,data,0.0);
		
	if(calResistor == ROPEN)
	{
		m_card->writeReg(m_register->CALS_TO_DMM_REL,m_register->CALS_TO_DMM_REL_BITS.CAL_LO_F_AGND << 16,0.0); // open K1
	}
	else
	{
		m_card->writeReg(m_register->CALS_TO_DMM_REL,m_register->CALS_TO_DMM_REL_BITS.CAL_LO_F_AGND,0.0); 		// close K1
	}
}

/**
******************************************************************************

@brief connectSense

@param sense_t type

@return

*****************************************************************************/

void CSCMultiWaveEightCardCAL::connectSense(sense_t type)
{
	MW_LOG << "CSCMultiWaveEightCardCAL::connectSense" << (unsigned int) type << MW_LOG_END;

	csc::UINT32 data = 0;  
		
 	switch( type )
	{  
        case CAL_OPEN			: data = 0; break;
		case CAL_PMU_DAC1_SENSE	: data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN; break;
		case CAL_PMU_ADC1_SENSE	: data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0;break;
		case CAL_PMU_DAC2_SENSE	: data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1;break;
		case CAL_PMU_ADC2_SENSE	: data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1 | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0;break;
		case CAL_PMU_DAC3_SENSE	: data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2 ;break;
		case CAL_PMU_ADC3_SENSE	: data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2 | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0 ;break;
		case CAL_PMU_DAC4_SENSE	: data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2 | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1 ;break;
		case CAL_PMU_ADC4_SENSE	: data = m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2 | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1 | m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0 ;break;
		
		default :  return;
	}
	
	data = (((~data) & 0xf)<<16) | data;  	// remove other

	m_card->writeReg(m_register->CAL_PMU_SWITCH,data,0.0);
}

void CSCMultiWaveEightCardCAL::writeCalResistorDataToEeprom(csc::UINT32 signalId,multiwave::cal::restype_t ,const csc::UINT32 value)
{
	fprintf(stderr,"CSCMultiWaveEightCardCAL::writeCalResistorDataToEeprom: Warning, this function is not supported in this Boardversion\n");
}

void CSCMultiWaveEightCardCAL::readCalResistorDataFromEeprom(csc::UINT32 signalId,multiwave::cal::restype_t ,csc::UINT32 &value)
{
		fprintf(stderr,"CSCMultiWaveEightCardCAL::readCalResistorDataFromEeprom: Warning, this function is not supported in this Boardversion\n");
}
