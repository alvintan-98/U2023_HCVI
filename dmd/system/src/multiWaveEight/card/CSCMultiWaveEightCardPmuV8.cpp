#include "CSCMultiWaveEightCardPmuV8.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveDLog.h"

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::pmu;

namespace {
	const csc::UINT32 virtualChannelCount = 8;
	double startDly[virtualChannelCount];
}

/**
******************************************************************************

@brief CSCMultiWaveEightCardPmuV8

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/
CSCMultiWaveEightCardPmuV8::CSCMultiWaveEightCardPmuV8(multiwave::CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardPmuV7(p)
{
	MW_LOG << "CSCMultiWaveEightCardPmuV8::CSCMultiWaveEightCardPmuV8" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardPmuV8

@param 

@return 

*****************************************************************************/
CSCMultiWaveEightCardPmuV8::~CSCMultiWaveEightCardPmuV8()
{
	MW_LOG << "CSCMultiWaveEightCardPmuV8::~CSCMultiWaveEightCardPmuV8" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmuV8::initRegister()
{
	// register setup (polymorph between constructors!)

	CSCMultiWaveEightCardPmuV7::initRegister();

	// registers only in board v50+
	m_register->DAC_PMU_START_DLY = 0x1AC;
	m_register->ADC_PMU_START_DLY = 0x1B4;

	// read the fixed start delay registers
	for(csc::UINT32 channel = 0;channel < virtualChannelCount;++channel)
	{
		csc::UINT32 dlyValue;
		csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
		if(m_card->isChannelAdc(channel) == true)
		{
			m_card->readReg(channelBaseAddress + m_register->ADC_PMU_START_DLY,dlyValue,0.0);
		}
		else // DAC
		{
			m_card->readReg(channelBaseAddress + m_register->DAC_PMU_START_DLY,dlyValue,0.0);
		}
		startDly[channel] = 1E-6 * dlyValue;
	}
}	

/**
******************************************************************************

@brief pollMeas

@param csc::UINT32 channel,csc::UINT32 count

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCardPmuV8::pollMeas(csc::UINT32 channel,csc::UINT32 count)
{
	csc::UINT32   channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	mw_register_t regAdr;

	if(m_card->isChannelAdc(channel) == true)
	{
		regAdr = channelBaseAddress + m_register->ADC_STATUS;
	}
	else // DAC
	{
		regAdr = channelBaseAddress + m_register->DAC_STATUS;
	}
	
	csc::UINT32 maxPollCount;
	bool waitFail = true;

	// The estimated time to read all samples is the measure delay (5us) multiplied by the sample count.
	// Additionally, an extra delay is required to account for the measure start delay caused by the FW measure mode change.
	m_card->wait(startDly[channel] + 5E-6 * count);

	// Check if the measurement is complete
	for(maxPollCount = 0;maxPollCount < count;maxPollCount++)
	{
		csc::UINT32 value;
		m_card->readReg(regAdr,value,0.0);
		
		if((value & 1) == 0) 	// not busy
		{
			waitFail = false;
			break;
		}
		m_card->wait(5E-6); // 5us
	}
	
	return waitFail;
}
