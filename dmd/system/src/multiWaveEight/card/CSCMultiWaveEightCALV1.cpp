#include "CSCMultiWaveEightCALV1.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightEEPROM.h"

#include "CSCMultiWaveDLog.h"

using namespace multiwave::cal;
using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightCardCALV1

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardCALV1::CSCMultiWaveEightCardCALV1(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardCAL(p)
{
	MW_LOG << "CSCMultiWaveEightCardCALV1::CSCMultiWaveEightCardCALV1" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardCALV1

@param 

@return

*****************************************************************************/

CSCMultiWaveEightCardCALV1::~CSCMultiWaveEightCardCALV1()
{
	MW_LOG << "CSCMultiWaveEightCardCALV1::~CSCMultiWaveEightCardCALV1" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return

*****************************************************************************/

void CSCMultiWaveEightCardCALV1::initRegister()
{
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

@brief connectRes

@param restype_t  calResistor

@return

*****************************************************************************/

void CSCMultiWaveEightCardCALV1::connectRes(restype_t  calResistor)
{
	MW_LOG << "CSCMultiWaveEightCardCALV1::connectRes" << (unsigned int) calResistor << MW_LOG_END;

	csc::UINT32 data = 0;  
		
 	switch( calResistor )
	{
		case ROPEN:   data = 0; break;										// 0x0000
	
		case R200R:   data =   	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN ; break;
				
		case R500R:   data =   	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0 ; break;
				
		case R5k:     data =   	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1 ; break;
				
		case R50k:    data =   	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1 |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0 ; break;
				
		case R500k:   data =   	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2 ; break;
	
				
		case R1M:     data =   	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2 |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0 ; break;	
				
				
		case R10M:    data =   	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2 |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1 ; break;	
	
				
				
		case R0R:     data =  	m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_EN |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A2 |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A1 |
								m_register->CAL_MUX_SWITCH_BITS.CAL_MUX_A0 ; break;

 		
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

void CSCMultiWaveEightCardCALV1::writeCalResistorDataToEeprom(csc::UINT32 signalId,multiwave::cal::restype_t calResistor,const csc::UINT32 value)
{
	if(!m_card->calculateChannelMask(signalId))	// not this board
	{
		return;
	}

	csc::UINT32 pos;

	switch( calResistor )
	{
		case R200R:   pos =  0;break;
		case R500R:   pos =  1;break; 
		case R5k:     pos =  2;break;	
		case R50k:    pos =  3;break;	
		case R500k:   pos =  4;break;
		case R1M:     pos =  5;break;
		case R10M:    pos =  6;break;
		case R0R:     pos =  7;break;

 		
		default : 
			
					std::ostringstream message;
			
					message << "CSCMultiWaveEightCardCAL::writeCalResistorDataToEeprom: Resistor out of Range or not Supported in this Boardversion!\n";
				
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());
			
					throw e;	
	}	
	
	m_card->eeprom()->setCalResistor(signalId,pos,value);
}

void CSCMultiWaveEightCardCALV1::readCalResistorDataFromEeprom(csc::UINT32 signalId,multiwave::cal::restype_t calResistor,csc::UINT32 &value)
{
	csc::UINT32 pos;

	switch( calResistor )
	{
		case R200R:   pos =  0;break;
		case R500R:   pos =  1;break; 
		case R5k:     pos =  2;break;	
		case R50k:    pos =  3;break;	
		case R500k:   pos =  4;break;
		case R1M:     pos =  5;break;
		case R10M:    pos =  6;break;
		case R0R:     pos =  7;break;

 		
		default : 
					std::ostringstream message;
						
					message << "CSCMultiWaveEightCardCAL::writeCalResistorDataToEeprom: Resistor out of Range or not Supported in this Boardversion!\n";
							
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());
						
					throw e;	
	
	}	
	
	m_card->eeprom()->getCalResistor(signalId,pos,value);	
}
