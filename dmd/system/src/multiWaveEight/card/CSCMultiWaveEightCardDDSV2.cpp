#include "CSCMultiWaveEightCardDDSV2.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace multiwave;
using namespace std;

/**
******************************************************************************

@brief CSCMultiWaveEightCardDDSV2

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardDDSV2::CSCMultiWaveEightCardDDSV2(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardDDSV1(p)
{
	MW_LOG << "CSCMultiWaveEightCardDDSV2::CSCMultiWaveEightCardDDSV2" << (void*) p << MW_LOG_END;
} 

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDDSV2

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardDDSV2::~CSCMultiWaveEightCardDDSV2()
{
	MW_LOG << "CSCMultiWaveEightCardDDSV2::~CSCMultiWaveEightCardDDSV2" << MW_LOG_END;
}



/**
******************************************************************************

@brief initRegister

@param

@return 

*****************************************************************************/


void CSCMultiWaveEightCardDDSV2::initRegister()
{
	MW_LOG << "CSCMultiWaveEightCardDDSV2::initRegister" << MW_LOG_END;
	
	m_register->CFR1		= 0x280;
	m_register->CFR2_LOW	= 0x288;
	
	m_register->CFR2_LOW_BITS.CLOCK_DRIVER_INPUT	= 0x000c0000;
	m_register->CFR2_LOW_BITS.CLK_DRIVER_PWD		= 0x00100000;
	m_register->CFR2_LOW_BITS.CLK_DIVIDER_PWD		= 0x00800000;
	m_register->CFR2_LOW_BITS.CHARGE_PMUP_B1		= 0x00000010;
	m_register->CFR2_LOW_BITS.LOCK_DETECT_MODE		= 0x01000000;
	
	m_register->CFR2_HIGH	= 0x28C;
	m_register->PCR0_LOW	= 0x2B0;
	m_register->PCR0_HIGH	= 0x2B4;
	m_register->PCR7_LOW	= 0x2E8;
	m_register->PCR7_HIGH	= 0x2EC;
}


/**
******************************************************************************

@brief init

@param

@return 

*****************************************************************************/


/**
******************************************************************************

@brief powerUpRefClock

@param multiwave::dds::clock_e clk,bool enable

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDSV2::powerUpRefClock(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk,bool enable)
{
	MW_LOG << "CSCMultiWaveEightCardClock::powerUpRefClock" << signalId << (unsigned int)clk << enable << MW_LOG_END;

	if( !m_card->calculateChannelMask(signalId) )
		return;

	csc::UINT32 baseAddress;
	
	switch(clk)
	{
		case CSC::DMD::CLOCK_1:	baseAddress = m_card->getChannelAddress(0); break;
		case CSC::DMD::CLOCK_2:	baseAddress = m_card->getChannelAddress(3); break;
		
		default:
					std::ostringstream message;

					message << "powerUpRefClock: Error unknown Clock!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());
					throw e;
					
					break;
	};
	
	csc::UINT32 dataLow, dataHigh;
	
	m_card->readReg(baseAddress  + m_register->CFR2_LOW ,dataLow ,0.0);
	m_card->readReg(baseAddress  + m_register->CFR2_HIGH ,dataHigh ,0.0);
	
	if(enable == true)	// powerUp
	{
		dataLow  &= ~(m_register->CFR2_LOW_BITS.CLK_DRIVER_PWD | m_register->CFR2_LOW_BITS.CLK_DIVIDER_PWD | m_register->CFR2_LOW_BITS.CHARGE_PMUP_B1);
		dataHigh &= ~((1 << 1) | (1 << 7));		// ???
                dataLow= 0x020C9007 ;   // work arround by FX and new setting for max 400MHz clock
                
	}
	else				// powerDown
	{
		dataLow  |=  (m_register->CFR2_LOW_BITS.CLK_DRIVER_PWD | m_register->CFR2_LOW_BITS.CLK_DIVIDER_PWD | m_register->CFR2_LOW_BITS.CHARGE_PMUP_B1);
		dataHigh |=  ((1 << 1) | (1 << 7));		// ???
	}
	
	m_card->writeReg(baseAddress + m_register->CFR2_HIGH ,dataHigh ,0.0);
	m_card->writeReg(baseAddress + m_register->CFR2_LOW ,dataLow ,0.0);
}


/**
******************************************************************************

@brief setRefFrequency

@param multiwave::dds::clock_e clk,double fd

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDSV2::setRefFrequency(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk,double fd)
{  
	MW_LOG << "CSCMultiWaveEightCardClock::setRefFrequency" << signalId << (unsigned int)clk << fd << MW_LOG_END;

	// 
	
	if( (fd<315E+6) || (fd>390E+6) )
	{
		std::ostringstream message;
		message << "setRefFrequency: Error input frequency of " << (double)(fd/1E+6) << "MHz " << " is not in range of 315 to 390 MHz. ";
		message << "Check setClock/setRegFrequency!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	if( !m_card->calculateChannelMask(signalId) )
		return;

	csc::UINT32 baseAddress;
	
	switch(clk)
	{
		case CSC::DMD::CLOCK_1:	baseAddress = m_card->getChannelAddress(0); break;
		case CSC::DMD::CLOCK_2:	baseAddress = m_card->getChannelAddress(3); break;
		
		default:	std::ostringstream message;
					
					message << "setRefFrequency: Error unknown Clock!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());
					
					throw e;
					break;
	};
	
	m_ddsSetupShadow[clk] = CSCMultiWaveDDSSetup(fd,true);
		
	// calc
	static long double RATIO = 1e9L / (1LL << 46); // = 10.0L * 400e6L / (1LL << 48); // < 1.0 to retain best precision
	long double ftw = static_cast<long double>(fd) / RATIO;

	// to 64 bit
	
	unsigned long long	ftw64	= (long long) ftw;
	
	// into 2 longs (32Bit)
	
	csc::UINT32 longLow  = (ftw64 & 0xffffffffULL);
	csc::UINT32 longHigh = (ftw64 >> 32);
	
	longHigh &=0xffff;	// only 16 bit (to prepare phase tuning word)
	
	// 
	
	m_card->writeReg(baseAddress + m_register->PCR0_HIGH,longHigh,0.0);	// PHASE TUNING = 0
	m_card->writeReg(baseAddress + m_register->PCR0_LOW ,longLow ,0.0);
}

csc::UINT32 CSCMultiWaveEightCardDDSV2::getDDSMultiplier()
{
	return 10;
}


