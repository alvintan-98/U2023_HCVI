#include "CSCMultiWaveEightAlarm.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::alarm;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

namespace multiwave
{
	char channel_alarm_names[][64] =
	{
		{"CLAMP_4P"},
		{"CLAMP_4N"},
		{"CLAMP_11P"},
		{"CLAMP_11N"},
		{"CLAMP_15P"},
		{"CLAMP_15N"},
		{"RAM_CLK_LSYNC"},
		{"DDS_LSYNC"},
		{"ADC_CLK_LSYNC"},
		{"DAC_CLK_LSYNC"},
		{"TRIGGER_STATUS_0"},
		{"TRIGGER_STATUS_1"},
		{"DATA_STATUS_0"},
		{"DATA_STATUS_1"},
		{"DAC_CLK_INT_LSYNC"}
	};
}   

/**
******************************************************************************

@brief CSCMultiWaveEightCardAlarm

@param CSCMultiWaveCardPartsParamter_t *p

@return 

*****************************************************************************/

CSCMultiWaveEightCardAlarm::CSCMultiWaveEightCardAlarm(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardAlarm::CSCMultiWaveEightCardAlarm" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardAlarm

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardAlarm::~CSCMultiWaveEightCardAlarm()
{
	MW_LOG << "CSCMultiWaveEightCardAlarm::~CSCMultiWaveEightCardAlarm" << MW_LOG_END;
}
 
/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardAlarm::initRegister()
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
	
	m_register->READ_ALARM			= 0x310;	
	m_register->READ_STORED_ALARM	= 0x314;
	m_register->STORE_ALARM_ENABLE	= 0x320;
	m_register->CLEAR_ALARMS		= 0x324;
}

/**
******************************************************************************

@brief init

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardAlarm::init()
{
	if(m_card->isOnline() == false)
	{
		unitMemoryLogic<csc::UINT32> *unitBicorLogic = m_card->getLogic()->getUnitBicor();
		
		((validRegister*)m_register->READ_ALARM)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->READ_STORED_ALARM)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->STORE_ALARM_ENABLE)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->CLEAR_ALARMS)->setMemoryLogic(unitBicorLogic);
	}
} 

/**
******************************************************************************

@brief getStored

@param csc::UINT32 channel,channelAlarmBits_t &bits

@return 

*****************************************************************************/

void CSCMultiWaveEightCardAlarm::getStored(csc::UINT32 channel,channelAlarmBits_t &bits)
{
	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress + m_register->READ_STORED_ALARM,value,0.0);
	
	regBitsToAlarmBitsetTo(value,bits);
}

/**
******************************************************************************

@brief getCurrent

@param csc::UINT32 channel,channelAlarmBits_t &bits

@return 

*****************************************************************************/

void CSCMultiWaveEightCardAlarm::getCurrent(csc::UINT32 channel,channelAlarmBits_t &bits)
{
	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress + m_register->READ_ALARM,value,0.0);
	
	regBitsToAlarmBitsetTo(value,bits);
}

/**
******************************************************************************

@brief enableStored

@param csc::UINT32 signalId,channelAlarmBits_t &bits

@return 

*****************************************************************************/

void CSCMultiWaveEightCardAlarm::enableStored(csc::UINT32 signalId,const multiwave::channelAlarmBits_t &bits)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	m_card->setActiveGroup(signalId);
		
	csc::UINT32 value = alarmBitsetToRegBits(bits);
	
	m_card->writeReg(channelBaseAddress + m_register->STORE_ALARM_ENABLE,value,0.0);
}
/**
******************************************************************************

@brief clear

@param csc::UINT32 signalId,channelAlarmBits_t &bits

@return 

*****************************************************************************/

void CSCMultiWaveEightCardAlarm::clear(csc::UINT32 signalId,const channelAlarmBits_t &bits)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	m_card->setActiveGroup(signalId);
		
	csc::UINT32 value = alarmBitsetToRegBits(bits);
	
	m_card->writeReg(channelBaseAddress + m_register->CLEAR_ALARMS,value,0.0);
}

/**
******************************************************************************

@brief alarmBitsetToRegBits

@param channelAlarmBits_t &alarmbitSet

@return csc::UINT32 

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCardAlarm::alarmBitsetToRegBits(const channelAlarmBits_t &alarmbitSet)
{
	csc::UINT32 result = 0;

	for(int bitC = 0 ; bitC < CHANNEL_ALARM_END; bitC ++)
	{
	    csc::UINT32 regData = 0;
		
		bool isSet = alarmbitSet[(channel_alarm_t) bitC];
	
		switch((channel_alarm_t) bitC)
		{
			case	CLAMP_4P			: regData = m_register->ALARM_CHANNEL_BITS.CLAMP_4P;break;	
			case	CLAMP_4N			: regData = m_register->ALARM_CHANNEL_BITS.CLAMP_4N;break;
			case	CLAMP_11P			: regData = m_register->ALARM_CHANNEL_BITS.CLAMP_11P;break;
			case	CLAMP_11N			: regData = m_register->ALARM_CHANNEL_BITS.CLAMP_11N;break;
			case	CLAMP_15P			: regData = m_register->ALARM_CHANNEL_BITS.CLAMP_15P;break;
			case	CLAMP_15N			: regData = m_register->ALARM_CHANNEL_BITS.CLAMP_15N;break;
			case	RAM_CLK_LSYNC		: regData = m_register->ALARM_CHANNEL_BITS.RAM_CLK_LSYNC;break;
			case	DDS_LSYNC			: regData = m_register->ALARM_CHANNEL_BITS.DDS_LSYNC;break;
			case	ADC_CLK_LSYNC		: regData = m_register->ALARM_CHANNEL_BITS.ADC_CLK_LSYNC;break;
			case	DAC_CLK_LSYNC		: regData = m_register->ALARM_CHANNEL_BITS.DAC_CLK_LSYNC;break;
			case	TRIGGER_STATUS_0	: regData = m_register->ALARM_CHANNEL_BITS.TRIGGER_STATUS_0;break;
			case	TRIGGER_STATUS_1	: regData = m_register->ALARM_CHANNEL_BITS.TRIGGER_STATUS_1;break;
			case	DATA_STATUS_0		: regData = m_register->ALARM_CHANNEL_BITS.DATA_STATUS_0;break;
			case	DATA_STATUS_1		: regData = m_register->ALARM_CHANNEL_BITS.DATA_STATUS_1;break;
			case	DAC_CLK_INT_LSYNC	: regData = m_register->ALARM_CHANNEL_BITS.DAC_CLK_INT_LSYNC;break;
			
			default:

					std::ostringstream message;

					message << "CSCMultiWaveEightCardAlarm::alarmBitsetToRegBits: Error, unknown alarm bit!\n";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;	
		}
		
		if(isSet == true)
		{
			result |= regData;  
		}
	}
		
	return  result;
}

/**
******************************************************************************

@brief regBitsToAlarmBitsetTo

@param csc::UINT32 regBits,channelAlarmBits_t &alarmbitSet

@return 

*****************************************************************************/

void CSCMultiWaveEightCardAlarm::regBitsToAlarmBitsetTo(csc::UINT32 regBits,channelAlarmBits_t &alarmbitSet)
{
	alarmbitSet.reset();

	if(m_register->ALARM_CHANNEL_BITS.CLAMP_4P & regBits) 			
		alarmbitSet.set(CLAMP_4P);
		
	if(m_register->ALARM_CHANNEL_BITS.CLAMP_4N & regBits) 			
		alarmbitSet.set(CLAMP_4N); 
		
	if(m_register->ALARM_CHANNEL_BITS.CLAMP_11P & regBits) 			
		alarmbitSet.set(CLAMP_11P); 

	if(m_register->ALARM_CHANNEL_BITS.CLAMP_11N & regBits) 			
		alarmbitSet.set(CLAMP_11N); 
		
	if(m_register->ALARM_CHANNEL_BITS.CLAMP_15P & regBits) 			
		alarmbitSet.set(CLAMP_15P); 
		
	if(m_register->ALARM_CHANNEL_BITS.CLAMP_15N & regBits) 			
		alarmbitSet.set(CLAMP_15N); 
		
	if(m_register->ALARM_CHANNEL_BITS.RAM_CLK_LSYNC & regBits) 		
		alarmbitSet.set(RAM_CLK_LSYNC); 
		
	if(m_register->ALARM_CHANNEL_BITS.DDS_LSYNC & regBits) 			
		alarmbitSet.set(DDS_LSYNC); 
		
	if(m_register->ALARM_CHANNEL_BITS.ADC_CLK_LSYNC & regBits) 		
		alarmbitSet.set(ADC_CLK_LSYNC); 
		
	if(m_register->ALARM_CHANNEL_BITS.DAC_CLK_LSYNC & regBits) 		
		alarmbitSet.set(DAC_CLK_LSYNC); 
		
	if(m_register->ALARM_CHANNEL_BITS.TRIGGER_STATUS_0 & regBits) 	
		alarmbitSet.set(TRIGGER_STATUS_0); 
		
	if(m_register->ALARM_CHANNEL_BITS.TRIGGER_STATUS_1 & regBits) 	
		alarmbitSet.set(TRIGGER_STATUS_1); 
		
	if(m_register->ALARM_CHANNEL_BITS.DATA_STATUS_0 & regBits) 		
		alarmbitSet.set(DATA_STATUS_0); 
		
	if(m_register->ALARM_CHANNEL_BITS.DATA_STATUS_1 & regBits) 		
		alarmbitSet.set(DATA_STATUS_1); 
		
	if(m_register->ALARM_CHANNEL_BITS.DAC_CLK_INT_LSYNC & regBits) 	
		alarmbitSet.set(DAC_CLK_INT_LSYNC); 
}

