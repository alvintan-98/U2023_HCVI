#include "CSCMultiWaveEightSupplyMonitor.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;


/**
******************************************************************************

@brief CSCMultiWaveEightCardSupplyMonitor

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardSupplyMonitor::CSCMultiWaveEightCardSupplyMonitor(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardSupplyMonitor::CSCMultiWaveEightCardSupplyMonitor" << (void*) p << MW_LOG_END;

	m_card = getCard();
	m_register  = m_card->getRegister();	
}
/**
******************************************************************************

@brief ~CSCMultiWaveEightCardSupplyMonitor

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardSupplyMonitor::~CSCMultiWaveEightCardSupplyMonitor()
{
	MW_LOG << "CSCMultiWaveEightCardSupplyMonitor::~CSCMultiWaveEightCardSupplyMonitor" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardSupplyMonitor::initRegister()
{
	for(unsigned int i = 0;i < mc_lowSupplySensorCount;i++)
	{
		m_register->SUPPLY_MEAS[i]	= (i * 4) + 0x880;
		m_register->SUPPLY_STO[i]	= (i * 4) + 0x900;
	}
	
	for(unsigned int i = mc_lowSupplySensorCount; i < mc_supplySensorCount;i++)
	{
		 ((multiwave::extended::validRegister*)m_register->SUPPLY_MEAS[i])->forbid();	// only v3
		 ((multiwave::extended::validRegister*)m_register->SUPPLY_STO[i])->forbid();	// only v3
	}
}

/**
******************************************************************************

@brief init

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardSupplyMonitor::init()
{
	if(m_card->isOnline() == false)
	{
		fixedValueMemoryLogic<csc::UINT32> 	*fixedLogic = m_card->getLogic()->getFixedValue(0x0);
		
		for(unsigned int i = 0;i < mc_supplySensorCount;i++)
		{
			((validRegister*)m_register->SUPPLY_MEAS[i])->setMemoryLogic(fixedLogic);
			((validRegister*)m_register->SUPPLY_STO[i])->setMemoryLogic(fixedLogic);
		}
	}
	
}

/**
******************************************************************************

@brief getSupplyMeas

@param csc::UINT32 signalId,unsigned int sensor

@return double

*****************************************************************************/

double	CSCMultiWaveEightCardSupplyMonitor::getSupplyMeas(csc::UINT32 ,unsigned int sensor)
{
	if(sensor >= mc_supplySensorCount)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardSupplyMonitor::getSupplyMeas: Unknown Sensor!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
				
	csc::UINT32 value;
	m_card->readReg(m_register->SUPPLY_MEAS[sensor],value,0.0);// get value	8 Bit
	
	double factor;
	
	switch(sensor)
	{
		case   8:	factor = 0.5;	break;
		case   9:	factor = 0.5;	break;
		
		case   12:	factor = 0.33;	break;
		case   13:	factor = 0.5;	break;
		
		case   16:	factor = 0.33;	break;
		case   17:	factor = 0.5;	break;
		case   18:	factor = 0.5;	break;
		case   19:	factor = 0.5;	break;
		case   20:	factor = 0.5;	break;
		
		case   23:	factor = 0.5;	break;
		case   24:	factor = 0.5;	break;
		case   25:	factor = 0.5;	break;
		
		case   28:	factor = 0.33;	break;
		case   29:	factor = 0.5;	break;
		
		default:	factor = 1.0;
					break;
	};
	
	// ext b -> l 
	
	signed int valueSigned = value << (32-12);
	valueSigned  = valueSigned >> (32-12);
		
	return ((double)valueSigned) / (factor * 204.8); 
	
		
}

/**
******************************************************************************

@brief getSupplyStored

@param csc::UINT32 signalId,unsigned int sensor

@return double

*****************************************************************************/

double	CSCMultiWaveEightCardSupplyMonitor::getSupplyStored(csc::UINT32 ,unsigned int sensor)
{
	if(sensor >= mc_supplySensorCount)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardSupplyMonitor::getSupplyMeas: Unknown Sensor!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
				
	csc::UINT32 value;
	m_card->readReg(m_register->SUPPLY_STO[sensor],value,0.0);// get value 8 Bit
	
	double factor;
	
	switch(sensor)
	{
		case   8:	factor = 0.5;	break;
		case   9:	factor = 0.5;	break;
		
		case   12:	factor = 0.33;	break;
		case   13:	factor = 0.5;	break;
		
		case   16:	factor = 0.33;	break;
		case   17:	factor = 0.5;	break;
		case   18:	factor = 0.5;	break;
		case   19:	factor = 0.5;	break;
		case   20:	factor = 0.5;	break;
		
		case   23:	factor = 0.5;	break;
		case   24:	factor = 0.5;	break;
		case   25:	factor = 0.5;	break;
		
		case   28:	factor = 0.33;	break;
		case   29:	factor = 0.5;	break;
		
		default:	factor = 1.0;
					break;
	};
	
	// ext b -> l 
	
	signed int valueSigned = value << (32-12);
	valueSigned  = valueSigned >> (32-12);
		
	return ((double)valueSigned) / (factor * 204.8); 
}

/**
 * return count of sensors
 *
 * @retrun sensor count
 *
 */

unsigned int CSCMultiWaveEightCardSupplyMonitor::getSensorCount()
{
	return mc_lowSupplySensorCount;	// in this board version only 32
}

