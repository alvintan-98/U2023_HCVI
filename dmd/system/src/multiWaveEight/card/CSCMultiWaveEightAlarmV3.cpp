#include "CSCMultiWaveEightAlarmV3.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::alarm;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;


/**
******************************************************************************

@brief CSCMultiWaveEightCardAlarmV3

@param CSCMultiWaveCardPartsParamter_t *p

@return 

*****************************************************************************/

CSCMultiWaveEightCardAlarmV3::CSCMultiWaveEightCardAlarmV3(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardAlarm(p)
{
	MW_LOG << "CSCMultiWaveEightCardAlarmV3::CSCMultiWaveEightCardAlarmV3" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardAlarm

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardAlarmV3::~CSCMultiWaveEightCardAlarmV3()
{
	MW_LOG << "CSCMultiWaveEightCardAlarmV3::~CSCMultiWaveEightCardAlarmV3" << MW_LOG_END;
}
 
/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardAlarmV3::initRegister()
{
	m_register->ALARM_CHANNEL_BITS.CLAMP_4P				= 1<<0;
	m_register->ALARM_CHANNEL_BITS.CLAMP_4N				= 1<<1;          
	m_register->ALARM_CHANNEL_BITS.CLAMP_11P			= 1<<2;
	m_register->ALARM_CHANNEL_BITS.CLAMP_11N			= 1<<3;
	m_register->ALARM_CHANNEL_BITS.CLAMP_15P			= 1<<4;
	m_register->ALARM_CHANNEL_BITS.CLAMP_15N			= 1<<5;
	m_register->ALARM_CHANNEL_BITS.RAM_CLK_LSYNC		= 1<<7;
	m_register->ALARM_CHANNEL_BITS.DDS_LSYNC			= 1<<8;
	m_register->ALARM_CHANNEL_BITS.ADC_CLK_LSYNC		= 1<<9;
	m_register->ALARM_CHANNEL_BITS.DAC_CLK_LSYNC		= 1<<10;
	m_register->ALARM_CHANNEL_BITS.TRIGGER_STATUS_0		= 1<<11;
	m_register->ALARM_CHANNEL_BITS.TRIGGER_STATUS_1		= 1<<12;
	m_register->ALARM_CHANNEL_BITS.DATA_STATUS_0		= 1<<13;
	m_register->ALARM_CHANNEL_BITS.DATA_STATUS_1		= 1<<14;
	m_register->ALARM_CHANNEL_BITS.DAC_CLK_INT_LSYNC	= 1<<15;
	
	m_register->READ_ALARM	        = 0x310;	
	m_register->READ_STORED_ALARM	= 0x314;
	m_register->STORE_ALARM_ENABLE	= 0x320;
	m_register->CLEAR_ALARMS	= 0x324;
}
