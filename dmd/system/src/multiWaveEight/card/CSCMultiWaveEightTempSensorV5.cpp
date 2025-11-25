#include "CSCMultiWaveEightTempSensorV5.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief CSCMultiWaveEightTempSensorV5

@param CSCMultiWaveCardPartsParamter_t *p

@return

*****************************************************************************/

CSCMultiWaveEightTempSensorV5::CSCMultiWaveEightTempSensorV5(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightTempSensorV4(p)
{
	MW_LOG << "CSCMultiWaveEightTempSensorV5::CSCMultiWaveEightTempSensorV5" << (void*) p << MW_LOG_END;

	m_card 		= getCard();
	m_register  = m_card->getRegister();
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightTempSensorV5

@param

@return

*****************************************************************************/

CSCMultiWaveEightTempSensorV5::~CSCMultiWaveEightTempSensorV5()
{
	MW_LOG << "CSCMultiWaveEightTempSensor::~CSCMultiWaveEightTempSensor" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightTempSensorV5::initRegister()
{
	m_register->TEMP_SENSOR_1	= 0x1100;
	m_register->TEMP_SENSOR_2	= 0x1110;
	m_register->TEMP_SENSOR_3	= 0x1120;
	m_register->TEMP_SENSOR_4	= 0x1130;
}
