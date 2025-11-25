#include "CSCMultiWaveEightEventRoute.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;


/**
******************************************************************************

@brief CSCMultiWaveEightCardEventRoute

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardEventRoute::CSCMultiWaveEightCardEventRoute(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardEventRoute::CSCMultiWaveEightCardEventRoute" << (void*) p << MW_LOG_END;

	m_card = getCard();
	m_register  = m_card->getRegister();
	
}
/**
******************************************************************************

@brief ~CSCMultiWaveEightCardEventRoute

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardEventRoute::~CSCMultiWaveEightCardEventRoute()
{
	MW_LOG << "CSCMultiWaveEightCardEventRoute::~CSCMultiWaveEightCardEventRoute" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardEventRoute::initRegister()
{
	/*m_register->TRIGGER_MUX_ACP_TS			= 0x1500;
	m_register->TRIGGER_MUX_ACP_PMU_TS      = 0x1504;
	m_register->TRIGGER_MUX_ACP_PMU_GATE_TS = 0x1508;
	m_register->TRIGGER_MUX_AWG_TS          = 0x150c;
	m_register->TRIGGER_MUX_AWG_CTRL_TS     = 0x1510;
	m_register->TRIGGER_MUX_AWG_PMU_TS      = 0x1514;
	m_register->TRIGGER_MUX_AWG_PMU_GATE_TS = 0x1518;   */
	
	m_register->TRIGGER_MUX_DAC_START_TS		= 0x1500;
	m_register->TRIGGER_MUX_DAC_TRIGGER_TS		= 0x1504;
	m_register->TRIGGER_MUX_DAC_LOOP_TS			= 0x1508;
	m_register->TRIGGER_MUX_ADC_START_TS		= 0x150c;
	m_register->TRIGGER_MUX_ADC_TRIGGER_TS		= 0x1510;
	m_register->TRIGGER_MUX_DAC_PMU_GATE_TS		= 0x1514;
	m_register->TRIGGER_MUX_DAC_PMU_TRIGGER_TS	= 0x1518;
	m_register->TRIGGER_MUX_ADC_PMU_GATE_TS		= 0x151c;
	m_register->TRIGGER_MUX_ADC_PMU_TRIGGER_TS	= 0x1520;
	
	for(unsigned int i = 0;i < m_register->mc_triggerLineCount;i++)
	{
		m_register->BP_LINE[i] = (0x1540 + i * 4);
	}     
}

/**
******************************************************************************

@brief init

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardEventRoute::init()
{
	if(m_card->isOnline() == false)
	{
		// fixed
		
		normalMemoryLogic<csc::UINT32> *normalLogic = m_card->getLogic()->getNormal();
			
		((validRegister*)m_register->TRIGGER_MUX_DAC_START_TS)->setMemoryLogic(normalLogic);	
		((validRegister*)m_register->TRIGGER_MUX_DAC_TRIGGER_TS)->setMemoryLogic(normalLogic);	
		((validRegister*)m_register->TRIGGER_MUX_DAC_LOOP_TS)->setMemoryLogic(normalLogic);	
		((validRegister*)m_register->TRIGGER_MUX_ADC_START_TS)->setMemoryLogic(normalLogic);	
		((validRegister*)m_register->TRIGGER_MUX_ADC_TRIGGER_TS)->setMemoryLogic(normalLogic);	
		((validRegister*)m_register->TRIGGER_MUX_DAC_PMU_GATE_TS)->setMemoryLogic(normalLogic);	
		((validRegister*)m_register->TRIGGER_MUX_DAC_PMU_TRIGGER_TS)->setMemoryLogic(normalLogic);
		((validRegister*)m_register->TRIGGER_MUX_ADC_PMU_GATE_TS)->setMemoryLogic(normalLogic);	
		((validRegister*)m_register->TRIGGER_MUX_ADC_PMU_TRIGGER_TS)->setMemoryLogic(normalLogic);	
		
		for(unsigned int i = 0;i < m_register->mc_triggerLineCount;i++)
		{
			((validRegister*)m_register->BP_LINE[i])->setMemoryLogic(normalLogic);	
		}   
	}  
}

/**
 * set source line
 *
 * @param channel			channel
 * @param line				line
 * @param sourceType		sourceType
 *
 */

void CSCMultiWaveEightCardEventRoute::setSource(unsigned int channel,unsigned int line,CSC::DMD::CSCEventType sourceType)
{
	MW_LOG << "CSCMultiWaveEightCardEventRoute::setSource(" << channel << line << (int) sourceType << ");" << MW_LOG_END;
     
	csc::UINT32 value = 0;
		
	/*
	    fedcba9876543210
		       DDCCBBAAE
		
		E  = Enable
		AA = SYNC0
		AB = SYNC1
		AC = SYNC2
		AD = SYNC3
		
	*/
	
	// awg sync out ?
	
	if(	sourceType == EVTTYPE_MW_SYNC_OUT0 ||
		sourceType == EVTTYPE_MW_SYNC_OUT1 ||
		sourceType == EVTTYPE_MW_SYNC_OUT2 ||
		sourceType == EVTTYPE_MW_SYNC_OUT3)
	{
	
		value |= (1 << 7) << 16;		// clear (Unknown bits but i have to clear this bits ??)
		value |= (1 << 8) << 16;		// clear (Unknown bits but i have to clear this bits ??)
	
		// set awg syncout 0  - 3
	
		switch(sourceType)
		{
			case EVTTYPE_MW_SYNC_OUT0       : value = 0 << 3; break;
			case EVTTYPE_MW_SYNC_OUT1       : value = 1 << 3; break;
			case EVTTYPE_MW_SYNC_OUT2       : value = 2 << 3; break;
			case EVTTYPE_MW_SYNC_OUT3       : value = 3 << 3; break;
			default: break;
		}
		
		// enable
		
		value |= 1;
		
		// 0 -> AWG 0
		// 1 -> INVALID
		// 2 -> AWG 1
		// 3 -> INVALID
		// 4 -> AWG 2
		// 5 -> INVALID
		// 6 -> AWG 3
		// 7 -> INVALID
		
		switch(channel)
		{
			case 0: 	value |= 0 << 1; break;
			case 2:     value |= 1 << 1; break;
			case 4:     value |= 2 << 1; break;
			case 6:     value |= 3 << 1; break;
			default:	
						std::ostringstream message;
			
						message << "CSCMultiWaveEightCardEventRoute::setSource: wrong channel for this event!";
				
						CSCErrorMultiWaveException e(message.str());
						e.setFormattedMessage(e.getFormat(), message.str().c_str());
			
						throw e;
		};
			
		m_card->writeReg(m_register->BP_LINE[line],value,0.0); 
	}
	else if(sourceType == EVTTYPE_MW_COMP1_DIG_HI 		||
			sourceType == EVTTYPE_MW_COMP1_DIG_LO		||
			sourceType == EVTTYPE_MW_COMP2_DIG_HI 		||
			sourceType == EVTTYPE_MW_COMP2_DIG_LO		
			)
	{
	
		// disable 	
	
		value = 0;
		
		csc::UINT32 channelBase = m_card->getChannelAddressBy8Channel(channel);
			
		if(	sourceType == EVTTYPE_MW_COMP1_DIG_HI 		||
			sourceType == EVTTYPE_MW_COMP1_DIG_LO )
		{
			value |= m_register->ADC_CTRL_BITS.COMP1_SEL << 16;		// comp1 is lo/hi selected
		}
		else
		{
			value |= m_register->ADC_CTRL_BITS.COMP2_SEL << 16;		// comp2 is lo/hi selected
		}
		
		// clear selected comperator	
		
		if(value)
		{
			m_card->writeReg(channelBase + m_register->ADC_CTRL,value,0.0); 
		}
		
		// set channel
		
		value = 0;
		
		value |= (1 << 7) << 16;		// clear (Unknown bits but i have to clear this bits ??)
		value |= (1 << 8) << 16;		// clear (Unknown bits but i have to clear this bits ??)
		
		switch(channel)
		{
			case 1: 	value |= 0 << 1; break;
			case 3:     value |= 1 << 1; break;
			case 5:     value |= 2 << 1; break;
			case 7:     value |= 3 << 1; break;
			default:	
						std::ostringstream message;
			
						message << "CSCMultiWaveEightCardEventRoute::setSource: wrong channel for this event!";
				
						CSCErrorMultiWaveException e(message.str());
						e.setFormattedMessage(e.getFormat(), message.str().c_str());
			
						throw e;
		};
		
		// set enable
		
		value |= 1;
		
		// write down for selected comperator
		
		if(			sourceType == EVTTYPE_MW_COMP1_DIG_LO )
		{
			value |= 4 << 3;	// select comp1 lo
		}
		else if(	sourceType == EVTTYPE_MW_COMP1_DIG_HI )
		{
			value |= 5 << 3;	// select comp1 hi
		}
		else if(	sourceType == EVTTYPE_MW_COMP2_DIG_LO )
		{
			value |= 6 << 3;	// select comp2 lo
		} 
		else if(	sourceType == EVTTYPE_MW_COMP2_DIG_HI )
		{
			value |= 7 << 3;	// select comp2 hi
		}  
		
		m_card->writeReg(m_register->BP_LINE[line],value,0.0); 
	
	}else if(sourceType == EVTTYPE_MW_COMP1_DIG_HYST ||
			 sourceType == EVTTYPE_MW_COMP2_DIG_HYST)
	{
		// disable 	
	
		csc::UINT32 channelBase = m_card->getChannelAddressBy8Channel(channel);
			
		value = 0;
		
		if(	sourceType == EVTTYPE_MW_COMP1_DIG_HYST  )
		{
			value |= m_register->ADC_CTRL_BITS.COMP1_SEL;		// comp1 is hyst selected
		}
		else
		{
			value |= m_register->ADC_CTRL_BITS.COMP2_SEL;		// comp2 is hyst selected
		}
		
		// clear selected comperator	
		
		if(value)
		{
			m_card->writeReg(channelBase + m_register->ADC_CTRL,value,0.0); 
		}
	
		// set channel
		
		value = 0;
		
		value |= (1 << 7) << 16;		// clear (Unknown bits but i have to clear this bits ??)
		value |= (1 << 8) << 16;		// clear (Unknown bits but i have to clear this bits ??)
		
		switch(channel)
		{
			case 1: 	value |= 0 << 1; break;
			case 3:     value |= 1 << 1; break;
			case 5:     value |= 2 << 1; break;
			case 7:     value |= 3 << 1; break;
			default:	
						std::ostringstream message;
			
						message << "CSCMultiWaveEightCardEventRoute::setSource: wrong channel for this event!";
				
						CSCErrorMultiWaveException e(message.str());
						e.setFormattedMessage(e.getFormat(), message.str().c_str());
			
						throw e;
		};
		
		// set enable
		
		value |= 1;
		
		// write down for selected comperator
		
		if(	sourceType == EVTTYPE_MW_COMP1_DIG_HYST )
		{
			value |= 5 << 3;	// select comp1
		}
		else
		{
			value |= 7 << 3;	// select comp1
		} 
		
		m_card->writeReg(m_register->BP_LINE[line],value,0.0); 
	}
	else
	{
		std::ostringstream message;
			
		message << "CSCMultiWaveEightCardEventRoute::setSource: unknown source type!";
				
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());
			
		throw e;
	}

}

/**
 * set destination line
 *
 * @param channel			channel
 * @param line				line
 * @param destType		destType
 *
 */

void CSCMultiWaveEightCardEventRoute::setDestination(unsigned int channel, unsigned int line, CSC::DMD::CSCEventType destType, bool isUnset)
{
	MW_LOG << "CSCMultiWaveEightCardEventRoute::setDestination(" << channel << line << (int) destType << ");" << MW_LOG_END;
	
	multiwave::mw_register_t destRegister;
	
	switch( destType )
	{
		case EVTTYPE_MW_DIG_START	: destRegister = m_register->TRIGGER_MUX_ADC_START_TS; 		break;
		case EVTTYPE_MW_DIG_TRIG	: destRegister = m_register->TRIGGER_MUX_ADC_TRIGGER_TS;	break;
		case EVTTYPE_MW_AWG_TRIG	: destRegister = m_register->TRIGGER_MUX_DAC_TRIGGER_TS;	break;
		case EVTTYPE_MW_AWG_START	: destRegister = m_register->TRIGGER_MUX_DAC_START_TS;		break;
		case EVTTYPE_MW_LOOP_CTRL	: destRegister = m_register->TRIGGER_MUX_DAC_LOOP_TS;		break;
		
		default:
			std::ostringstream message;

			message << "CSCMultiWaveEightCardEventRoute::setDestination: unknown/not implemented destination type!";
	
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());

			throw e;
	}

	csc::UINT32 channelShift = (channel >> 1) << 2;
	csc::UINT32 value = (isUnset) ? 0 : ((line + 1) << channelShift);
	csc::UINT32 mask  = 0xf << (channelShift + 16);
	m_card->writeReg(destRegister, value | mask, 0.0); 

	// tbd
	
	// m_register->TRIGGER_MUX_DAC_PMU_GATE_TS		= 0x1514;
	// m_register->TRIGGER_MUX_DAC_PMU_TRIGGER_TS	= 0x1518;
	// m_register->TRIGGER_MUX_ADC_PMU_GATE_TS		= 0x151c;
	// m_register->TRIGGER_MUX_ADC_PMU_TRIGGER_TS	= 0x1520;
}

/**
 * clear routes
 *
 */

void CSCMultiWaveEightCardEventRoute::clear()
{
	MW_LOG << "CSCMultiWaveEightCardEventRoute::clear();" << MW_LOG_END;
	
	m_card->writeReg(m_register->TRIGGER_MUX_DAC_START_TS,0xffff0000,0.0);
	m_card->writeReg(m_register->TRIGGER_MUX_DAC_TRIGGER_TS,0xffff0000,0.0);
	m_card->writeReg(m_register->TRIGGER_MUX_DAC_LOOP_TS,0xffff0000,0.0);
	m_card->writeReg(m_register->TRIGGER_MUX_ADC_START_TS,0xffff0000,0.0);
	m_card->writeReg(m_register->TRIGGER_MUX_ADC_TRIGGER_TS,0xffff0000,0.0);
	m_card->writeReg(m_register->TRIGGER_MUX_DAC_PMU_GATE_TS,0xffff0000,0.0);
	m_card->writeReg(m_register->TRIGGER_MUX_DAC_PMU_TRIGGER_TS,0xffff0000,0.0);
	m_card->writeReg(m_register->TRIGGER_MUX_ADC_PMU_GATE_TS,0xffff0000,0.0);
	m_card->writeReg(m_register->TRIGGER_MUX_ADC_PMU_TRIGGER_TS,0xffff0000,0.0);
	
	for(unsigned int i = 0;i < m_register->mc_triggerLineCount;i++)
	{
		m_card->writeReg(m_register->BP_LINE[i],0xffff0000,0.0);
	}    
}

void CSCMultiWaveEightCardEventRoute::setLineDriver(csc::UINT32 signalId,unsigned int line,bool enable)
{
	if(!m_card->calculateChannelMask(signalId)) 	// nothing to do
	{
		return;
	}
	
	csc::UINT32 value = (enable==true)?0x100:0x100 << 16; // on/off

	m_card->writeReg(m_register->BP_LINE[ line ],value,0.0);	
}

void CSCMultiWaveEightCardEventRoute::enableLineDriver(csc::UINT32 signalId,unsigned int line,bool enable)
{
	if(!m_card->calculateChannelMask(signalId)) 	// nothing to do
	{
		return;
	}
	
	csc::UINT32 value = (enable==true)?0x1:0x1 << 16; // on/off

	m_card->writeReg(m_register->BP_LINE[ line ],value,0.0);	
}


