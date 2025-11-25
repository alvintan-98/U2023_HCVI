#include "CSCMultiWaveEightCardClock.h"  
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

#include "testerbus/hwaccess/HWContext.h"       // HWContext

using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief CSCMultiWaveEightCardClock

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardClock::CSCMultiWaveEightCardClock(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardClock::CSCMultiWaveEightCardClock" << (void*)p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardClock

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardClock::~CSCMultiWaveEightCardClock()
{
	MW_LOG << "CSCMultiWaveEightCardClock::~CSCMultiWaveEightCardClock" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardClock::initRegister()
{
	MW_LOG << "CSCMultiWaveEightCardClock::initRegister" << MW_LOG_END;

	m_register->DAC_HIGH_CNT	= 0x240;
	m_register->DAC_LOW_CNT		= 0x244;
	m_register->DAC_CLK_START_PHASE	= 0x24C;

	m_register->ADC_HIGH_CNT	= 0x260;
	m_register->ADC_LOW_CNT		= 0x264;
	m_register->ADC_CLK_START_PHASE	= 0x26C;

	m_register->GBS_HIGH_CNT	= 0x270;
	m_register->GBS_LOW_CNT		= 0x274;
	m_register->GBS_CLK_START_PHASE	= 0x27C;

	m_register->CLK_SWITCHES	= 0x220;

//	m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA = 1<<0;
//	m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA = 1<<2;

	m_register->CLK_SWITCHES_2 = 0x224;

	m_register->CLK_SWITCHES_2_BITS.DAC_LD  = 0x0001;
	m_register->CLK_SWITCHES_2_BITS.DAC_ENA = 0x0002;
	m_register->CLK_SWITCHES_2_BITS.GBS_LD  = 0x0010;
	m_register->CLK_SWITCHES_2_BITS.GBS_ENA = 0x0020;
	m_register->CLK_SWITCHES_2_BITS.ADC_LD  = 0x0100;
	m_register->CLK_SWITCHES_2_BITS.ADC_ENA = 0x0200;
}

/**
******************************************************************************

@brief init

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardClock::init()
{
	MW_LOG << "CSCMultiWaveEightCardClock::init" << MW_LOG_END;
	
	if(m_card->isOnline() == false)
	{
		unitMemoryLogic<csc::UINT32> *unitBicorLogic = m_card->getLogic()->getUnitBicor();
		
		((validRegister*)m_register->DAC_HIGH_CNT)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_LOW_CNT)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_CLK_START_PHASE)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_HIGH_CNT)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_LOW_CNT)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_CLK_START_PHASE)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->CLK_SWITCHES)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->CLK_SWITCHES_2)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->GBS_HIGH_CNT)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->GBS_LOW_CNT)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->GBS_CLK_START_PHASE)->setMemoryLogic(unitBicorLogic);
	}
} 

/**
******************************************************************************

@brief setClockDivider

@param csc::UINT32 signalId,multiwave::dds::clock_e clk,unsigned int divider

@return 

*****************************************************************************/

void CSCMultiWaveEightCardClock::setClockDivider(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk,unsigned int divider)
{
	MW_LOG << "CSCMultiWaveEightCardClock::setClock" << signalId << (unsigned int)clk << divider << MW_LOG_END;
	LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
	//divider = ((divider - 1) / 2); // high/low count compensation  FX
	//csc::UINT32 dividerLow  = divider; // at the moment equal  FX
	//csc::UINT32 dividerHigh = divider; // at the moment equal  FX
	csc::UINT32 dividerLow  = (divider >> 1) - 1 + (divider & 1); // now unsymetrical dividers ok
	csc::UINT32 dividerHigh = (divider >> 1) - 1; // now unsymetrical dividers ok

	// write
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	if (m_card->setActiveAdcGroup(signalId)) {
		csc::UINT32 ddsSelect;
		if (clk == CSC::DMD::CLOCK_1)
			ddsSelect = m_register->CTRL_REG_ADC_BITS.ADC_DDS_SEL << 16;
		else
			ddsSelect = m_register->CTRL_REG_ADC_BITS.ADC_DDS_SEL;
		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_ADC, ddsSelect, 0.0);	// selection

		m_card->writeReg(channelBaseAddress + m_register->ADC_HIGH_CNT, dividerHigh, 0.0); // divider h
		m_card->writeReg(channelBaseAddress + m_register->ADC_LOW_CNT,  dividerLow , 0.0);	// divider l
		m_card->writeReg(channelBaseAddress + m_register->GBS_HIGH_CNT, dividerHigh, 0.0); // divider h
		m_card->writeReg(channelBaseAddress + m_register->GBS_LOW_CNT,  dividerLow,  0.0);	// divider l

		m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES_2, (m_register->CLK_SWITCHES_2_BITS.ADC_LD | m_register->CLK_SWITCHES_2_BITS.GBS_LD), 0.0);
		reg.waitForTag(reg.getTag(100));
		m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES_2,(m_register->CLK_SWITCHES_2_BITS.ADC_LD | m_register->CLK_SWITCHES_2_BITS.GBS_LD ) << 16, 0.0);
		reg.waitForTag(reg.getTag(100));
	}

	if (m_card->setActiveDacGroup(signalId)) {
		csc::UINT32 ddsSelect;
		if (clk == CSC::DMD::CLOCK_1)
			ddsSelect = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_DDS_SEL << 16;
		else
			ddsSelect = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_DDS_SEL;
		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT ,ddsSelect ,0.0);	// select clock

		m_card->writeReg(channelBaseAddress + m_register->DAC_HIGH_CNT ,dividerHigh,0.0); 	// divider h
		m_card->writeReg(channelBaseAddress + m_register->DAC_LOW_CNT  ,dividerLow ,0.0);	// divider l

		m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES_2,m_register->CLK_SWITCHES_2_BITS.DAC_LD, 0.0);
		reg.waitForTag(reg.getTag(100));
		m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES_2,m_register->CLK_SWITCHES_2_BITS.DAC_LD << 16, 0.0);
		reg.waitForTag(reg.getTag(100));
	}
}

/**
******************************************************************************

@brief setClockEnable

@param csc::UINT32 signalId,bool enable

@return 

*****************************************************************************/

void CSCMultiWaveEightCardClock::setClockEnable(csc::UINT32 signalId,bool enable)
{
	MW_LOG << "CSCMultiWaveEightCardClock::setClockEnable" << signalId << enable << MW_LOG_END;

	// write
	LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	csc::UINT32 enableData;
		
	if(m_card->setActiveAdcGroup(signalId) == true)
	{
		if(enable == false)
		{
			enableData = m_register->CLK_SWITCHES_2_BITS.ADC_ENA<<16;
		}
		else
		{
			enableData = m_register->CLK_SWITCHES_2_BITS.ADC_ENA;
		}
		
		m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES_2,enableData,0.0);
        reg.waitForTag(reg.getTag(100));
	}
	
	if(m_card->setActiveDacGroup(signalId) == true)
	{
		if(enable == false)
		{
			enableData = m_register->CLK_SWITCHES_2_BITS.DAC_ENA<<16;
		}
		else
		{
			enableData = m_register->CLK_SWITCHES_2_BITS.DAC_ENA;
		}
		
		m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES_2,enableData,0.0);
		reg.waitForTag(reg.getTag(100));
	}
}

/**
******************************************************************************
@brief enableOutputClock
@param csc::UINT32 signalId,bool enable
@return 
*****************************************************************************/
void CSCMultiWaveEightCardClock::enableOutputClock(csc::UINT32 signalId, bool enable)
{
  MW_LOG << "CSCMultiWaveEightCardClock::enableOutputClock" << signalId << enable << MW_LOG_END;

  if (!m_card->setActiveAdcGroup(signalId))
    return;

  csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
  csc::UINT32 enableData;
  if (!enable)
    enableData = m_register->CLK_SWITCHES_2_BITS.GBS_ENA << 16;
  else
    enableData = m_register->CLK_SWITCHES_2_BITS.GBS_ENA;
  m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES_2, enableData, 0.0);
}

