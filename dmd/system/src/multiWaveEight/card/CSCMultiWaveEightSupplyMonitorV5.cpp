#include "CSCMultiWaveEightSupplyMonitorV5.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

// dmd


using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightCardSupplyMonitorV5

@param CSCMultiWaveCardPartsParamter_t *p

@return 

*****************************************************************************/

CSCMultiWaveEightCardSupplyMonitorV5::CSCMultiWaveEightCardSupplyMonitorV5(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardSupplyMonitorV4(p)
{
	MW_LOG << "CSCMultiWaveEightSupplyMonitorV5::CSCMultiWaveEightSupplyMonitorV5" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardSupplyMonitorV5

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardSupplyMonitorV5::~CSCMultiWaveEightCardSupplyMonitorV5()
{
	MW_LOG << "CSCMultiWaveEightSupplyMonitorV5::~CSCMultiWaveEightSupplyMonitorV5" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardSupplyMonitorV5::initRegister()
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
