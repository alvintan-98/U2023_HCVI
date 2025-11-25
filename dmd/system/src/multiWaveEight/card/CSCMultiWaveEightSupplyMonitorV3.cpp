#include "CSCMultiWaveEightSupplyMonitorV3.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

// dmd


using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightCardSupplyMonitorV3

@param CSCMultiWaveCardPartsParamter_t *p

@return 

*****************************************************************************/

CSCMultiWaveEightCardSupplyMonitorV3::CSCMultiWaveEightCardSupplyMonitorV3(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardSupplyMonitorV1(p)
{
	MW_LOG << "CSCMultiWaveEightSupplyMonitorV3::CSCMultiWaveEightSupplyMonitorV3" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardSupplyMonitorV3

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardSupplyMonitorV3::~CSCMultiWaveEightCardSupplyMonitorV3()
{
	MW_LOG << "CSCMultiWaveEightSupplyMonitorV3::~CSCMultiWaveEightSupplyMonitorV3" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardSupplyMonitorV3::initRegister()
{
	for(unsigned int i = 0;i < mc_lowSupplySensorCount;i++)
	{
		m_register->SUPPLY_MEAS[i]	= (i * 4) + 0x1880;
		m_register->SUPPLY_STO[i]	= (i * 4) + 0x1900;
	}
	
	for(unsigned int i = mc_lowSupplySensorCount; i < mc_supplySensorCount;i++)
	{
		m_register->SUPPLY_MEAS[i]	= ((i - mc_lowSupplySensorCount)* 4) + 0x1680;
		m_register->SUPPLY_STO[i]	= ((i - mc_lowSupplySensorCount)* 4) + 0x1700;
	}
}

/**
******************************************************************************

@brief getSupplyMeas

@param csc::UINT32 signalId,unsigned int sensor

@return double

*****************************************************************************/

double	CSCMultiWaveEightCardSupplyMonitorV3::getSupplyMeas(csc::UINT32 ,unsigned int sensor)
{
	if(sensor >= mc_supplySensorCount)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardSupplyMonitorV3::getSupplyMeas: Unknown Sensor!";
	
				CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

				
	csc::UINT32 value;
	m_card->readReg(m_register->SUPPLY_MEAS[sensor],value,0.0);// get value	8 Bit
	
	double factor;
	
	switch(sensor)
	{
		case   0:   factor = 0.33;	break;

		case   7:	factor = 0.33;	break;
		case   8:	factor = 0.33;	break;
		case   9:	factor = 0.33;	break;
		
		case   12:	factor = 0.33;	break;
		case   13:	factor = 0.5;	break;
		
		case   16:	factor = 0.33;	break;
		case   17:	factor = 0.33;	break;
		case   18:	factor = 0.33;	break;
		case   19:	factor = 0.33;	break;
		case   20:	factor = 0.33;	break;
		
		case   23:	factor = 0.33;	break;
		case   24:	factor = 0.5;	break;
		case   25:	factor = 0.5;	break;
		
		case   28:	factor = 0.33;	break;
		case   29:	factor = 0.5;	break;

		case   40:	factor = 0.33;	break;
		case   41:	factor = 0.5;	break;
		case   42:	factor = 0.33;	break;
	
		case   44:	factor = 0.33;	break;
		case   45:	factor = 0.33;	break;
		case   46:	factor = 0.33;	break;
		case   47:	factor = 0.33;	break;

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

double	CSCMultiWaveEightCardSupplyMonitorV3::getSupplyStored(csc::UINT32 ,unsigned int sensor)
{
	if(sensor >= mc_supplySensorCount)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardSupplyMonitorV3::getSupplyMeas: Unknown Sensor!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
				
	csc::UINT32 value;
	m_card->readReg(m_register->SUPPLY_STO[sensor],value,0.0);// get value 8 Bit
	
	double factor;
	
	switch(sensor)
	{
		case   0:   factor = 0.33;	break;

		case   7:	factor = 0.33;	break;
		case   8:	factor = 0.33;	break;
		case   9:	factor = 0.33;	break;
		
		case   12:	factor = 0.33;	break;
		case   13:	factor = 0.5;	break;
		
		case   16:	factor = 0.33;	break;
		case   17:	factor = 0.33;	break;
		case   18:	factor = 0.33;	break;
		case   19:	factor = 0.33;	break;
		case   20:	factor = 0.33;	break;
		
		case   23:	factor = 0.33;	break;
		case   24:	factor = 0.5;	break;
		case   25:	factor = 0.5;	break;
		
		case   28:	factor = 0.33;	break;
		case   29:	factor = 0.5;	break;

		case   40:	factor = 0.33;	break;
		case   41:	factor = 0.5;	break;
		case   42:	factor = 0.33;	break;
	
		case   44:	factor = 0.33;	break;
		case   45:	factor = 0.33;	break;
		case   46:	factor = 0.33;	break;
		case   47:	factor = 0.33;	break;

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

unsigned int CSCMultiWaveEightCardSupplyMonitorV3::getSensorCount()
{
	return mc_supplySensorCount;
}

