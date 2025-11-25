#include "CSCMultiWaveEightCardDDS.h"  
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveDLog.h"
 
using namespace std;

using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDDS

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardDDS::CSCMultiWaveEightCardDDS(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardClock::CSCMultiWaveEightCardDDS" << (void*)p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDDS

@param

@return 

*****************************************************************************/

CSCMultiWaveEightCardDDS::~CSCMultiWaveEightCardDDS()
{
	MW_LOG << "CSCMultiWaveEightCardClock::~CSCMultiWaveEightCardDDS" << MW_LOG_END;
}
 
/**
******************************************************************************

@brief initRegister

@param

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDS::initRegister()
{
	MW_LOG << "CSCMultiWaveEightCardClock::initRegister" << MW_LOG_END;
	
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

void CSCMultiWaveEightCardDDS::init()
{
	MW_LOG << "CSCMultiWaveEightCardClock::init" << MW_LOG_END;
	
	if(m_card->isOnline() == false)
	{
		unitMemoryLogic<csc::UINT32> *unitBicorLogic = m_card->getLogic()->getUnitBicor();
		
		((validRegister*)m_register->CFR1)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->CFR2_LOW)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->CFR2_HIGH)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->PCR0_LOW)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->PCR0_HIGH)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->PCR7_LOW)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->PCR7_HIGH)->setMemoryLogic(unitBicorLogic);
	}
} 

/**
******************************************************************************

@brief setRefFrequency

@param multiwave::dds::clock_e clk,double fd

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDS::setRefFrequency(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk,double fd)
{  
	MW_LOG << "CSCMultiWaveEightCardClock::setRefFrequency" << signalId << (unsigned int)clk << fd << MW_LOG_END;

	// 
	
	if( (fd<315E+6) || (fd>390E+6) )
	{
		std::ostringstream message;
		message << "CSCMultiWaveEightCardDDS::setRefFrequency: Error input frequency of " << (double)(fd/1E+6) << "MHz " << " is not in range of 315 to 390 MHz. ";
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
		
		default:
					std::ostringstream message;

					message << "CSCMultiWaveEightCardDDS::setRefFrequency: Error unknown Clock!"; 
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
					break;
	};
	
	m_ddsSetupShadow[clk] = CSCMultiWaveDDSSetup(fd,true);
		
	// calc
	static long double RATIO = 1e8L / (1LL << 42); // = 16.0L * 400e6L / (1LL << 48); // < 1.0 to retain best precision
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

void CSCMultiWaveEightCardDDS::setRefFrequency_AML(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk,double fd)
{
	setRefFrequency(signalId,clk,fd / getDDSMultiplier());	// auto divide with correct multiplier
}

/**
******************************************************************************

@brief enableRefClock

@param multiwave::dds::clock_e clk,bool enable

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDS::enableRefClock(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk,bool enable)
{ 
	MW_LOG << "CSCMultiWaveEightCardClock::enableRefClock" << signalId << (unsigned int)clk << enable << MW_LOG_END;
	
	if( !m_card->calculateChannelMask(signalId) )
		return;

	csc::UINT32 baseAddress;
	
	switch(clk)
	{
		case CSC::DMD::CLOCK_1:	baseAddress = m_card->getChannelAddress(0); break;
		case CSC::DMD::CLOCK_2:	baseAddress = m_card->getChannelAddress(3); break;
		
		default:	std::ostringstream message;

					message << "CSCMultiWaveEightCardDDS::enableRefClock: Error unknown Clock!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
					break;
	};
	
	m_ddsSetupShadow[clk].setEnabled(enable);
	
	csc::UINT32 dataLow;
	
	m_card->readReg(baseAddress + m_register->CFR2_LOW ,dataLow ,0.0);
	
	
	if(enable == true)	// enable clock output 
	{
		dataLow  |= m_register->CFR2_LOW_BITS.CLOCK_DRIVER_INPUT;
	}
	else				// disasble clock output n
	{
		dataLow  &=  ~(m_register->CFR2_LOW_BITS.CLOCK_DRIVER_INPUT);
	}
	
	m_card->writeReg(baseAddress + m_register->CFR2_LOW ,dataLow ,0.0);
}

/**
******************************************************************************

@brief powerUpRefClock

@param multiwave::dds::clock_e clk,bool enable

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDS::powerUpRefClock(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk,bool enable)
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

					message << "CSCMultiWaveEightCardDDS::powerUpRefClock: Error unknown Clock!";
	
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
                dataLow= 0x020CF007 ;   // work arround by FX   
                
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

@brief getPLLState

@param multiwave::dds::clock_e clk

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCardDDS::getPLLState(CSC::DMD::CSCClockSelection clk)
{
	MW_LOG << "CSCMultiWaveEightCardClock::getPLLState" << (unsigned int)clk << MW_LOG_END;
	
	csc::UINT32 baseAddress;
	
	switch(clk)
	{
		case CSC::DMD::CLOCK_1:	baseAddress = m_card->getChannelAddress(0); break;
		case CSC::DMD::CLOCK_2:	baseAddress = m_card->getChannelAddress(3); break;
		
		default:	std::ostringstream message;

					message << "CSCMultiWaveEightCardDDS::getPLLState: Error unknown Clock!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
					break;
	};
	
	csc::UINT32 data;
	
	m_card->readReg(baseAddress  + m_register->CFR2_LOW ,data ,0.0);
	
	return (data & m_register->CFR2_LOW_BITS.LOCK_DETECT_MODE)?false:true;
}
// dds setup

/**
******************************************************************************

@brief CSCMultiWaveDDSSetup

@param

@return 

*****************************************************************************/

CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::CSCMultiWaveDDSSetup()  
{
	MW_LOG << "CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::CSCMultiWaveDDSSetup" << MW_LOG_END;
}

/**
******************************************************************************

@brief CSCMultiWaveDDSSetup

@param long double frequency,bool used ,bool enabled

@return 

*****************************************************************************/

CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::CSCMultiWaveDDSSetup(long double frequency,bool used ,bool enabled) 
{
	MW_LOG << "CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::CSCMultiWaveDDSSetup" << frequency << used << enabled << MW_LOG_END;
	 
	setFrequency(frequency);
	setUsed(used);
	setEnabled(enabled); 
}
	
/**
******************************************************************************

@brief ~CSCMultiWaveDDSSetup

@param

@return 

*****************************************************************************/

CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::~CSCMultiWaveDDSSetup()
{
	MW_LOG << "CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::~CSCMultiWaveDDSSetup" << MW_LOG_END;
}
/**
******************************************************************************

@brief setFrequency

@param long double frequency

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::setFrequency(long double frequency)
{
	MW_LOG << "CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::setFrequency" << frequency << MW_LOG_END;
	
	m_frequency = frequency;
}

/**
******************************************************************************

@brief setUsed

@param bool used

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::setUsed(bool used)
{
	MW_LOG << "CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::setUsed" << used << MW_LOG_END;
	
	m_used = used;
}

/**
******************************************************************************

@brief setEnabled

@param bool enabled

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::setEnabled(bool enabled)
{
	MW_LOG << "CSCMultiWaveEightCardDDS::CSCMultiWaveDDSSetup::setEnabled" << enabled << MW_LOG_END;
	
	m_enabled = enabled;
}

csc::UINT32 CSCMultiWaveEightCardDDS::getDDSMultiplier()
{
	return 4;
}
