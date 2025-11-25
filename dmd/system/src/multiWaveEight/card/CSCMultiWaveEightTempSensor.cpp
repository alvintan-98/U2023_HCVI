#include "CSCMultiWaveEightTempSensor.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief CSCMultiWaveEightTempSensor

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightTempSensor::CSCMultiWaveEightTempSensor(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightTempSensor::CSCMultiWaveEightTempSensor" << (void*) p << MW_LOG_END;

	m_card = getCard();
	m_register  = m_card->getRegister();
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightTempSensor

@param

@return

*****************************************************************************/

CSCMultiWaveEightTempSensor::~CSCMultiWaveEightTempSensor()
{
	MW_LOG << "CSCMultiWaveEightTempSensor::~CSCMultiWaveEightTempSensor" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightTempSensor::initRegister()
{
	m_register->TEMP_SENSOR_1	= 0x100;
	m_register->TEMP_SENSOR_2	= 0x110;
	m_register->TEMP_SENSOR_3	= 0x120;
	m_register->TEMP_SENSOR_4	= 0x130;
}

/**
******************************************************************************

@brief init

@param

@return

*****************************************************************************/

void CSCMultiWaveEightTempSensor::init()
{
	if(m_card->isOnline() == false)
	{
		fixedValueMemoryLogic<csc::UINT32> 	*fixedLogic = m_card->getLogic()->getFixedValue(0x0);	
	
		((validRegister*)m_register->TEMP_SENSOR_1)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->TEMP_SENSOR_2)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->TEMP_SENSOR_3)->setMemoryLogic(fixedLogic);
		((validRegister*)m_register->TEMP_SENSOR_4)->setMemoryLogic(fixedLogic);
	}
}

/**
******************************************************************************

@brief getTemperature

@param csc::UINT32 signalId,long sensorId

@return double

*****************************************************************************/

double CSCMultiWaveEightTempSensor::getTemperature(csc::UINT32 ,signed int sensorId)
{
	csc::UINT32 value;
	mw_register_t address;
	
	switch(sensorId)
	{
		case 0:	address = m_register->TEMP_SENSOR_1; break; 
		case 1:	address = m_register->TEMP_SENSOR_2; break; 
		case 2:	address = m_register->TEMP_SENSOR_3; break; 
		case 3:	address = m_register->TEMP_SENSOR_4; break; 
		
		default:
					std::ostringstream message;

					message << "CSCMultiWaveEightCardSupplyMonitor::getTemperature: Unknown sensorId!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
		
	}	 
	
	m_card->readReg(address,value,0.0); // read sensor
	
	return (((double)value) * 0.5) / 128.0; 	
}
