#include "CSCMultiWaveEightSupplyMonitorV4.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

// dmd


using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightCardSupplyMonitorV4

@param CSCMultiWaveCardPartsParamter_t *p

@return 

*****************************************************************************/

CSCMultiWaveEightCardSupplyMonitorV4::CSCMultiWaveEightCardSupplyMonitorV4(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardSupplyMonitorV3(p)
{
	MW_LOG << "CSCMultiWaveEightSupplyMonitorV4::CSCMultiWaveEightSupplyMonitorV4" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardSupplyMonitorV4

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardSupplyMonitorV4::~CSCMultiWaveEightCardSupplyMonitorV4()
{
	MW_LOG << "CSCMultiWaveEightSupplyMonitorV4::~CSCMultiWaveEightSupplyMonitorV4" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardSupplyMonitorV4::initRegister()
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
