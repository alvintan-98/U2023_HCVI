#include "CSCMultiWaveEightDigitizer.h"
#include "system/include/API/CSCMultiWaveArbitrary.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightEEPROM.h"

#include "CSCMultiWaveDLog.h"

#include "testerbus/hwaccess/HWContext.h"       // HWContext

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::digitizer;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

/**
******************************************************************************

@brief CSCMultiWaveEightCardDigitizer

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizer::CSCMultiWaveEightCardDigitizer(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardDigitizer::CSCMultiWaveEightCardDigitizer" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDigitizer

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizer::~CSCMultiWaveEightCardDigitizer()
{
	MW_LOG << "CSCMultiWaveEightCardDigitizer::~CSCMultiWaveEightCardDigitizer" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::initRegister()
{
	m_register->OSR_FILTER_BITS.F3		= 0x0010;
	m_register->OSR_FILTER_BITS.F1		= 0x0008;
	m_register->OSR_FILTER_BITS.F2_2	= 0x0001;
	m_register->OSR_FILTER_BITS.F2_4	= 0x0002;
	m_register->OSR_FILTER_BITS.F2_8	= 0x0003;
	m_register->OSR_FILTER_BITS.F2_16	= 0x0004;
	m_register->OSR_FILTER_BITS.F2_32	= 0x0005;

        m_register->OSR_FILTER2_BITS.D1PD		= 1 << 0;
	m_register->OSR_FILTER2_BITS.BIT2		= 1 << 1;
	m_register->OSR_FILTER2_BITS.LPWR		= 1 << 2;
	m_register->OSR_FILTER2_BITS.PD			= 1 << 3;
	m_register->OSR_FILTER2_BITS.BIT4		= 1 << 4;
	m_register->OSR_FILTER2_BITS.CDIV_LA	= 1 << 5;

	m_register->OSR_FILTER_R1               = 0x404;
    m_register->OSR_FILTER_R2               = 0x408;

	m_register->ADC_ACTUAL_SAMPLE_COUNT = 0x590;
	m_register->ADC_SEGMENT_COUNT       = 0x598;
	m_register->ADC_CTRL				= 0x580;

	m_register->ADC_CTRL_BITS.ADC_CLK_SEL		= 1<<1;
	m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL		= 1<<2;
	m_register->ADC_CTRL_BITS.ADC_ARM			= 1<<3;
	m_register->ADC_CTRL_BITS.SAMPLE_CNT_ENA	= 1<<4;
	m_register->ADC_CTRL_BITS.WRITE_TO_RAM		= 1<<5;
	((multiwave::extended::validRegister*)m_register->ADC_CTRL_BITS.DRDY_LF_ENA)->forbid();		// v1
	m_register->ADC_CTRL_BITS.COMP1_SEL			= 1<<7;
	m_register->ADC_CTRL_BITS.COMP2_SEL			= 1<<8;

	m_register->HF_PATH_RELAYS					= 0x208;

	m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1		= 1<<0;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2		= 1<<1;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_1M2	= 1<<2;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_12M	= 1<<3;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_50M	= 1<<4;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_BYPASS		= 1<<5;

	((multiwave::extended::validRegister*)m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN3)->forbid();			// only  v 1
	((multiwave::extended::validRegister*)m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4)->forbid();			// only  v 1

	m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1		= 1<<8;
	m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2		= 1<<9;
	m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_1M2	= 1<<10;
	m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_12M	= 1<<11;
	m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_50M	= 1<<12;
	m_register->HF_PATH_RELAYS_BITS.DAC_HF_BYPASS		= 1<<13;
	m_register->HF_PATH_RELAYS_BITS.DAC_PMU_OUT_GND = 1<<14;
	m_register->HF_PATH_RELAYS_BITS.ADC_PMU_OUT_GND = 1<<15;

	m_register->ADC_SAMPLE_START_ADDR					= 0x584;
	m_register->ADC_NUM_OF_SAMPLES						= 0x588;
	m_register->ADC_DECIMATION							= 0x58C;

	m_register->CTRL_REG_ADC	= 0x1d0;

	m_register->CTRL_REG_ADC_BITS.ADC_DDS_SEL			= 1<<0;
	m_register->CTRL_REG_ADC_BITS.ADC_GND_S_SEL			= 1<<1;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF			= 1<<2;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0		= 1<<3;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1		= 1<<4;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL		= 1<<5;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL		= 1<<6;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A0		= 1<<7;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A1		= 1<<8;
	m_register->CTRL_REG_ADC_BITS.ADC_HF_SHDN			= 1<<9;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_PD				= 1<<10;
	m_register->CTRL_REG_ADC_BITS.ADC_RAM_ZZ			= 1<<11;
	m_register->CTRL_REG_ADC_BITS.GIGA_SAMPLER_CLK_SEL	= 1<<12;
	m_register->CTRL_REG_ADC_BITS.DAC_LF_FS_LINK_P		= 1<<13;
	m_register->CTRL_REG_ADC_BITS.DAC_LF_FS_LINK_N		= 1<<14;

	((multiwave::extended::validRegister*)m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF_A0)->forbid(); // only v1
	((multiwave::extended::validRegister*)m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF_A1)->forbid(); // only v1
	((multiwave::extended::validRegister*)m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A2)->forbid(); // only v1

	m_register->MEAS_ADC_PAR_CLK						= 0x388;
	m_register->MEAS_ADC_CLK 							= 0x380;

	m_register->AD7760_RESET_REG					= 0x418;

	m_register->AD7760_RESET_REG_BITS.RESET 		= 1<<0;
	m_register->AD7760_RESET_REG_BITS.SYNC			= 1<<1;

	// cal
	for (unsigned int m = 0, mlen = m_register->mc_adcCalModeCount; m < mlen; ++m) {
		for (unsigned int i = 0, ilen = m_register->mc_adcCalLfRangeCount; i < ilen; ++i) {
			for (unsigned int j = 0, jlen = m_register->mc_adcCalLfFilterCount; j < jlen; ++j) {
				unsigned int offset = (i << 6) + (j << 3) + (m << 2);
				m_register->ADC_LF_CAL_GAIN_R_XX_F_XX[i][j][m]   = 0x800 + offset;
				m_register->ADC_LF_CAL_OFFSET_R_XX_F_XX[i][j][m] = 0x900 + offset;
			}
		}
		for (unsigned int i = 0, ilen = m_register->mc_adcCalHfRangeCount; i < ilen; ++i) {
			for (unsigned int j = 0, jlen = m_register->mc_adcCalHfFilterCount; j < jlen; ++j) {
				unsigned int offset = ((m < 2) ? 0x900 : 0xB80 /*addressOffset*/) +
				  (((m < 2) ? m : 0 /*modeOffset*/) << 4) +
				                       (i << 5) + (j << 2);
				m_register->ADC_HF_CAL_GAIN_R_XX_F_XX[i][j][m]   = offset;
				m_register->ADC_HF_CAL_OFFSET_R_XX_F_XX[i][j][m] = offset + 0x100;
			}
		}
	}

	// comparator

	m_register->ADC_ACCU_DATA_LOW	= 0x540;
	m_register->ADC_ACCU_DATA_HIGH	= 0x544;

	m_register->ADC_DATA_MIN		= 0x548;
	m_register->ADC_DATA_MAX		= 0x54c;

	m_register->ADC_COMP1_LOW		= 0x550;
	m_register->ADC_COMP1_HIGH		= 0x554;

	m_register->ADC_COMP2_LOW		= 0x558;
	m_register->ADC_COMP2_HIGH		= 0x55c;

	m_register->ADC_DATA_MIN_BITS.COMP_LINE_0 = 0x80000000;
	m_register->ADC_DATA_MIN_BITS.COMP_LINE_1 = 0x40000000;
	m_register->ADC_DATA_MIN_BITS.COMP_LINE_2 = 0x20000000;
	m_register->ADC_DATA_MIN_BITS.COMP_LINE_3 = 0x10000000;
	m_register->ADC_DATA_MIN_BITS.COMP_1_HYST = 0x08000000;
	m_register->ADC_DATA_MIN_BITS.COMP_2_HYST = 0x04000000;

	// adc trigger mux mux mux ...

	m_register->ADC_TRIGGER_CON = 0x70;
	m_register->ADC_TRIGGER_CON_BITS.START_BP_LB_MUX      = 0x0001;
	m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_0     = 0x0002;
	m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_1     = 0x0004;
	m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_0     = 0x0008;
	m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_1     = 0x0010;

	m_register->ADC_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX    = 0x0020;
	m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0   = 0x0040;
	m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1   = 0x0080;

	m_register->ADC_TRIGGER_CON_BITS.ADC_MODE             = 0x0800;
	m_register->ADC_TRIGGER_CON_BITS.START_ENABLE_TRIGGER = 0x1000;
	m_register->ADC_TRIGGER_CON_BITS.SW_DO_TRIGGER        = 0x8000;
}

/**
******************************************************************************

@brief init

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::init()
{
	if(m_card->isOnline() == false)
	{
		unitMemoryLogic<csc::UINT32> *unitBicorLogic = m_card->getLogic()->getUnitBicor();

		((validRegister*)m_register->OSR_FILTER_R1)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->OSR_FILTER_R2)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_CTRL)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->HF_PATH_RELAYS)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_DECIMATION)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->CTRL_REG_ADC)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->MEAS_ADC_PAR_CLK)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->MEAS_ADC_CLK)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->AD7760_RESET_REG)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_SAMPLE_START_ADDR)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_NUM_OF_SAMPLES)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_TRIGGER_CON)->setMemoryLogic(unitBicorLogic);

		fixedValueMemoryLogic<csc::UINT32> *fixed2Logic = m_card->getLogic()->getFixedValue(2);

		((validRegister*)m_register->ADC_SEGMENT_COUNT)->setMemoryLogic(fixed2Logic); 	// ever 2 (will sub by 1 so 1 segment is ever sampled)

		fixedValueMemoryLogic<csc::UINT32> *fixedLogic = m_card->getLogic()->getFixedValue(0xffffffff);

		((validRegister*)m_register->ADC_ACTUAL_SAMPLE_COUNT)->setMemoryLogic(fixedLogic); 	// ever finished

		unitMemoryLogic<csc::UINT32> *unitLogic = m_card->getLogic()->getUnit();

		((validRegister*)m_register->ADC_ACCU_DATA_LOW)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->ADC_ACCU_DATA_HIGH	)->setMemoryLogic(unitLogic);

		((validRegister*)m_register->ADC_DATA_MIN)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->ADC_DATA_MAX)->setMemoryLogic(unitLogic);

		((validRegister*)m_register->ADC_COMP1_LOW)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->ADC_COMP1_HIGH)->setMemoryLogic(unitLogic);

		((validRegister*)m_register->ADC_COMP2_LOW)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->ADC_COMP2_HIGH)->setMemoryLogic(unitLogic);

		// cal
		for (unsigned int m = 0, mlen = m_register->mc_adcCalModeCount; m < mlen; ++m) {
			for (unsigned int i = 0, ilen = m_register->mc_adcCalLfRangeCount; i < ilen; ++i) {
				for (unsigned int j = 0, jlen = m_register->mc_adcCalLfFilterCount; j < jlen; ++j) {
					static_cast<validRegister *>(m_register->ADC_LF_CAL_GAIN_R_XX_F_XX[i][j][m])->setMemoryLogic(unitLogic);
					static_cast<validRegister *>(m_register->ADC_LF_CAL_OFFSET_R_XX_F_XX[i][j][m])->setMemoryLogic(unitLogic);
				}
			}
			for (unsigned int i = 0, ilen = m_register->mc_adcCalHfRangeCount; i < ilen; ++i) {
				for (unsigned int j = 0, jlen = m_register->mc_adcCalHfFilterCount; j < jlen; ++j) {
					static_cast<validRegister *>(m_register->ADC_HF_CAL_GAIN_R_XX_F_XX[i][j][m])->setMemoryLogic(unitLogic);
					static_cast<validRegister *>(m_register->ADC_HF_CAL_OFFSET_R_XX_F_XX[i][j][m])->setMemoryLogic(unitLogic);
				}
			}
		}
	}
}

/**
******************************************************************************

@brief clearSampleCount

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::clearSampleCount(csc::SignalID signalId)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	m_card->writeReg(unitBaseAddress + m_register->ADC_ACTUAL_SAMPLE_COUNT, 0, 0.0);
}

/**
******************************************************************************

@brief setLfOSRMode

@param csc::SignalID signalId,unsigned int f1,unsigned int f2,unsigned int f3

@return

*****************************************************************************/


void CSCMultiWaveEightCardDigitizer::setLfOSRMode(csc::SignalID signalId,unsigned int f1,unsigned int f2,unsigned int f3)
{
	 if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	 {
	 	return;
	 }

	 csc::UINT32 osrBits=0;

	 if(f1 != 1)            osrBits |= m_register->OSR_FILTER_BITS.F1;

	 if(f2 == 2)		osrBits |= m_register->OSR_FILTER_BITS.F2_2;
	 else if(f2 == 4)	osrBits |= m_register->OSR_FILTER_BITS.F2_4;
	 else if(f2 == 8)	osrBits |= m_register->OSR_FILTER_BITS.F2_8;
	 else if(f2 == 16)	osrBits |= m_register->OSR_FILTER_BITS.F2_16;
	 else if(f2 == 32)	osrBits |= m_register->OSR_FILTER_BITS.F2_32;

	 if(f3 != 1)		osrBits |= m_register->OSR_FILTER_BITS.F3;

   osrBits |= 0x1f0000;

  csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
  m_card->writeReg(unitBaseAddress + m_register->OSR_FILTER_R1 , osrBits, 0.0);
  LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
  reg.waitForTag(reg.getTag(0));
}

/**
******************************************************************************

@brief powerUpLf

@param csc::SignalID signalId,bool powerUp

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::powerUpLf(csc::SignalID signalId,bool powerUp)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 writeBits = 0;

	if(powerUp == true)
	{
		writeBits = m_register->OSR_FILTER2_BITS.BIT2 | m_register->OSR_FILTER2_BITS.CDIV_LA;
                writeBits |= 0xFFFF0000 - (writeBits << 16); // FX
		//( (m_register->OSR_FILTER2_BITS.D1PD |  m_register->OSR_FILTER2_BITS.LPWR | m_register->OSR_FILTER2_BITS.PD | m_register->OSR_FILTER2_BITS.BIT4) << 16);
		//0x1d0022;
	}
	else
	{
		writeBits = m_register->OSR_FILTER2_BITS.D1PD | m_register->OSR_FILTER2_BITS.BIT2 | m_register->OSR_FILTER2_BITS.LPWR | m_register->OSR_FILTER2_BITS.PD | m_register->OSR_FILTER2_BITS.CDIV_LA |
		            (m_register->OSR_FILTER2_BITS.BIT4 << 16);
		//0x10002f;
	}

	m_card->writeReg(unitBaseAddress + m_register->OSR_FILTER_R2 , writeBits, 0.0);
}

/**
******************************************************************************

@brief getStatus

@param csc::UINT32 channel,multiwave::digitizer::status_t &status

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::getStatus(csc::UINT32 channel, CSC::DMD::CSCRunStatus &status)
{
	if (!m_card->isChannelAdc(channel)) {
		char const message[] = "CSCMultiWaveEightCardDigitizer::getStatus:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException exc(message);
		exc.setFormattedMessage(exc.getFormat(), message);
		THROW_FORMAT(exc);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	csc::UINT32 length;
	m_card->readReg(channelBaseAddress + m_register->ADC_NUM_OF_SAMPLES, length, 0.0); // sample length
	m_card->readReg(channelBaseAddress + m_register->ADC_ACTUAL_SAMPLE_COUNT, value, 0.0); // sample count

	// is running
	if      (value == length)
		status = CSC::DMD::ARMED; // sample count equal init value, so the digitizer is armed
	else if (value != 0xffffffff)
		status = CSC::DMD::BUSY; // sample count not init value, so the digitizer is running
	else if (value == 0xffffffff)
		status = CSC::DMD::READY; // ready
	else
		status = CSC::DMD::UNKNOWN_STATUS; // unknown status
}

/**
 * wait for acp caputre finish
 *
 * @param signalId	signalId
 * @param loopCount	timeout in ms
 *
 * @return false if timeout
 *
 */

bool CSCMultiWaveEightCardDigitizer::waitForCaptureFinish(csc::SignalID signalId, csc::UINT32 loopCount)
{
	if(loopCount == 0)	// 0 is bad
	{
		loopCount++;
	}

	do
	{
		csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
		bool waitAgain = false;

		for (int channel = 0; channelMask; channelMask >>= 1, ++channel)
		{
			if(channelMask & 1)	// valid channel ??
			{
				CSC::DMD::CSCRunStatus channelStatus;
				getStatus(channel,channelStatus);

				if(channelStatus != CSC::DMD::READY)
				{
					waitAgain = true;
					break;
				}
			}
		}

		if(waitAgain == true)
		{
			m_card->wait(0.001); // never change
		}
		else
		{
			return true;
		}

	}while( --loopCount );

	return false;	// timeout occured
}

/**
******************************************************************************

@brief clockPath

@param csc::SignalID signalId,CSC::DMD::CSCSignalPath path, bool isReset = false

@return

*****************************************************************************/
void CSCMultiWaveEightCardDigitizer::clockPath(csc::SignalID signalId, CSC::DMD::CSCSignalPath path, bool isReset)
{
  if (!m_card->setActiveAdcGroup(signalId, this)) // check and do nothig if no channel for this board is selected
    return;

  csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
  csc::UINT32 adcSetup = 0;

  if (isReset)
    adcSetup = (m_register->ADC_CTRL_BITS.ADC_CLK_SEL | m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL |
                m_register->ADC_CTRL_BITS.ADC_ARM | m_register->ADC_CTRL_BITS.SAMPLE_CNT_ENA) << 16;
  else {
    csc::UINT32 clockSwitch = 0;
    if(path ==  LOW_FREQUENCY) {
      clockSwitch |= m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA << 16;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_CLK_SEL << 16;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL;
    }
    else {
      clockSwitch |= m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_CLK_SEL;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL<< 16;
    }
    m_card->writeReg(unitBaseAddress + m_register->CLK_SWITCHES, clockSwitch, 0.0); // set clock
  }

  m_card->writeReg(unitBaseAddress + m_register->ADC_CTRL, adcSetup, 0.0); // setup
  LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
  reg.waitForTag(reg.getTag(0));
}

/**
******************************************************************************

@brief arm

@param csc::SignalID signalId,CSC::DMD::CSCSignalPath path

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::arm(csc::SignalID signalId,CSC::DMD::CSCSignalPath path)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	clockPath(signalId, path);
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	m_card->writeReg(unitBaseAddress + m_register->ADC_CTRL, m_register->ADC_CTRL_BITS.ADC_ARM, 0.0); // arm
    LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.waitForTag(reg.getTag(0));
}

/**
******************************************************************************

@brief start

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::start(csc::SignalID signalId)
{
	 if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	 {
	 	return;
	 }

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	m_card->writeReg(unitBaseAddress + m_register->ADC_CTRL, m_register->ADC_CTRL_BITS.SAMPLE_CNT_ENA,0.0); // start
}

/**
******************************************************************************

@brief stop

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::stop(csc::SignalID signalId)
{
	 if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	 {
	 	return;
	 }

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	m_card->writeReg(unitBaseAddress + m_register->ADC_CTRL, m_register->ADC_CTRL_BITS.SAMPLE_CNT_ENA << 16,0.0); // stop
}

/**
******************************************************************************

@brief setHfLowPassFilter

@param csc::SignalID signalId, CSC::DMD::CSCFilterSelections filter

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::setHfLowPassFilter(csc::SignalID signalId, CSC::DMD::CSCFilterSelections filter)
{
	 if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	 {
	 	return;
	 }

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value;
	const csc::UINT32 mask = (m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_1M2 |
	                          m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_12M |
	                          m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_50M |
	                          m_register->HF_PATH_RELAYS_BITS.ADC_HF_BYPASS) << 16; // clear

	switch( filter )
	{
	case BYPASS:    value = mask | m_register->HF_PATH_RELAYS_BITS.ADC_HF_BYPASS;     break; // bit 2 ADC_HF_BYPASS
	case F_1P2_MHZ: value = mask | m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_1M2; break; // bit 3 ADC_HF_FILTER_1M2
	case F_12_MHZ:  value = mask | m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_12M; break; // bit 4 ADC_HF_FILTER_12M
	case F_50_MHZ:  value = mask | m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_50M; break; // bit 5 ADC_HF_FILTER_50M
	default:
		char const message[] = "CSCMultiWaveEightCardDigitizer::setHfLowPassFilter: wrong filter!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	 	break;
	}

	m_card->writeReg(unitBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);	// write value
}

/**
******************************************************************************

@brief setLfLowPassFilter

@param csc::SignalID signalId, CSC::DMD::CSCFilterSelections filter

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::setLfLowPassFilter(csc::SignalID signalId, CSC::DMD::CSCFilterSelections filter)
{
	 if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	 {
	 	return;
	 }

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value;
	const csc::UINT32 mask = ( m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0 | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1 ) << 16;

	switch(filter)
	{
	case BYPASS:    value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1; break;
	case F_25_KHZ:  value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0 | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1; break;
	case F_150_KHZ: value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0; break;
	case NOTCH:     value = mask; break;
	default:
		char const message[] = "CSCMultiWaveEightCardDigitizer::setLfLowPassFilter: wrong filter!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	 	break;
	}

	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_ADC,value,0.0);	// write value
}

/**
******************************************************************************

@brief setHfRange

@param csc::SignalID signalId,multiwave::digitizer::hf::range_t range

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::setHfRange(csc::SignalID signalId,double range,CSC::DMD::CSCChannelConfiguration )
{
 	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	 {
	 	return;
	 }

	bool isOk;
	hf::range_t hfRange = hfVoltageToEnum(range,&isOk);

	if (!isOk) {
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveEightCardDigitizer::setHfRange() - invalid Range");
		exc.setFormattedMessage(exc.getFormat(), range, 0.00, 3.33);
		THROW_FORMAT(exc);
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value;

	const csc::UINT32 mask = (m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1 | m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2) << 16;

	switch(hfRange)
	{
	case digitizer::hf::R_1V: value = mask | m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2; break;
	case digitizer::hf::R_3P33V: value = mask | m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1; break;
	default:
		char const message[] = "CSCMultiWaveEightCardDigitizer::setHfRange: wrong range!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	  	break;
	}

	m_card->writeReg(unitBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);	// write value
}

/**
******************************************************************************

@brief getHfRange

@param csc::SignalID signalId,double &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::getHfRange(csc::UINT32 channel,double &range)
{
	hf::range_t hfRange;

	getHfRange(channel,hfRange);
	range = hfEnumToVoltage( hfRange );
}

/**
******************************************************************************

@brief getHfRange

@param csc::SignalID signalId,multiwave::digitizer::hf::range_t &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::getHfRange(csc::UINT32 channel,hf::range_t &hfRange)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getHfRange:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);	// read value

	if(value &  m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2)
	{
		hfRange = digitizer::hf::R_1V;
	}
	else if(value & m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1)
	{
	    hfRange = digitizer::hf::R_3P33V;
	}
}

/**
******************************************************************************

@brief setLfRange

@param csc::SignalID signalId,multiwave::digitizer::lf::range_t range

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::setLfRange(csc::SignalID signalId,double range, CSC::DMD::CSCChannelConfiguration mode)
{
	std::cerr << "CSCMultiWaveEightCardDigitizer::setLfRange: NOT IMPLEMENTED in this Boardversion" << std::endl;
}

/**
******************************************************************************

@brief getLfRange

@param csc::SignalID signalId,double &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::getLfRange(csc::UINT32 channel,double &range)
{
	lf::range_t lfRange;

	getLfRange(channel,lfRange);
	range = lfEnumToVoltage( lfRange );
}

/**
******************************************************************************

@brief getLfRange

@param csc::SignalID signalId,multiwave::digitizer::lf::range_t &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::getLfRange(csc::UINT32 channel,lf::range_t &lfRange)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getLfRange:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress + m_register->CTRL_REG_ADC, value, 0.0); // read value

	csc::UINT32 mask =  m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A1 | m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A0;

	value = value &  mask;	// clear other not important bits

	if(value == 0)
	{
		lfRange = digitizer::lf::R_10V;
	}
	else if (value == m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A0)
	{
		lfRange = digitizer::lf::R_5V;
	}
	else if(value == m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A1)
	{
		lfRange = digitizer::lf::R_2P5V;
	}
	else if(value ==  (m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A1 | m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A0))
	{
		lfRange = digitizer::lf::R_1P25V;
	}
	else
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getLfRange: wrong range!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}
}

/**
******************************************************************************

@brief setHfInputTermination

@param csc::SignalID signalId,CSC::DMD::CSCChannelConfiguration mode

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::setHfInputTermination(csc::SignalID signalId,CSC::DMD::CSCChannelConfiguration mode)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value = m_register->RELAYS2_BITS.ADC_HF_TERM_M;

	switch(mode)
	{
	case CSC::DMD::DIFFERENTIAL: value <<= 16; break;
	case CSC::DMD::SINGLE_ENDED:               break;
	default:
		char const message[] = "CSCMultiWaveEightCardDigitizer::setHfInputTermination: wrong mode!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	  	break;
	}

	m_card->writeReg(unitBaseAddress + m_register->IO_MUX_RELAYS2,value,0.0);	// write value
}

/**
 * getHfInputTermination
 *
 * @param channel	channel
 * @param mode		mode
 *
 */

void CSCMultiWaveEightCardDigitizer::getHfInputTermination(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getHfInputTermination:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress + m_register->IO_MUX_RELAYS2,value,0.0);

	if(value & m_register->RELAYS2_BITS.ADC_HF_TERM_M)
	{
		mode = CSC::DMD::SINGLE_ENDED;
	}
	else
	{
		mode = CSC::DMD::DIFFERENTIAL;
	}
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardDigitizer::getHfRangeMode(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode)
{
	mode = CSC::DMD::SINGLE_ENDED; // not used in this board version
}

/**
 * getLfRangeMode
 *
 * @param channel	channel
 * @param mode		mode
 *
 */

void CSCMultiWaveEightCardDigitizer::getLfRangeMode(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode)
{
	std::cerr << "CSCMultiWaveEightCardDigitizer::getLfRangeMode: NOT IMPLEMENTED in this Boardversion" << std::endl;
}

/**
 * getXFRangeDivider
 *
 * @param channel	channel
 * @param path		signal path
 * @param divider	return divider by selected path
 *
 */

/*void CSCMultiWaveEightCardDigitizer::getXFRangeDivider(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,double &divider)
{
	if(path == LOW_FREQUENCY)	//	LF
	{
		CSC::DMD::CSCChannelConfiguration mode;
		getLfRangeMode(channel,mode);

		if(mode == CSC::DMD::SINGLE_ENDED)	// single ended
		{
			divider = 1.0;
		}
		else	//	differntial
		{
			divider = 2.0;
		}
	}
	else	// HF
	{
		CSC::DMD::CSCChannelConfiguration mode;
		getHfRangeMode(channel,mode);

		if(mode == CSC::DMD::SINGLE_ENDED)	// single ended
		{
			divider = 1.0;
		}
		else	//	differntial
		{
			divider = 2.0;
		}
	}
} */

/**
******************************************************************************

@brief setHfTermMinus

@param csc::SignalID signalId, const multiwave::digitizer::hf::termination_t term

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::setHfTermMinus(csc::SignalID signalId,CSCDIGHighFreqTermination term)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value = m_register->RELAYS2_BITS.ADC_HF_LO_TERM;

	switch(term)
	{
	case DIG_HF_TERMINATION_50:                break; // set bit 14 ADC_HF_LO_TERM
	case DIG_HF_TERMINATION_500: value <<= 16; break; // clear bit 14 ADC_HF_LO_TERM
	default:
		char const message[] = "CSCMultiWaveEightCardDigitizer::setHfTermMinus: wrong termination!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
		break;
	}

	m_card->writeReg(unitBaseAddress + m_register->IO_MUX_RELAYS2,value,0.0);	// write value
}

/**
******************************************************************************

@brief setHfTermPlus

@param csc::SignalID signalId, const multiwave::digitizer::hf::termination_t term

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::setHfTermPlus(csc::SignalID signalId,CSCDIGHighFreqTermination term)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value = m_register->RELAYS2_BITS.ADC_HF_HI_TERM;

	switch(term)
	{
	case DIG_HF_TERMINATION_50:                break; // set bit 14 ADC_HF_LO_TERM
	case DIG_HF_TERMINATION_500: value <<= 16; break; // clear bit 14 ADC_HF_LO_TERM
	default:
		char const message[] = "CSCMultiWaveEightCardDigitizer::setHfTermPlus: wrong termination!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
		break;
	}

	m_card->writeReg(unitBaseAddress + m_register->IO_MUX_RELAYS2,value,0.0);	// write value
}

/**
******************************************************************************

@brief getApplyRange

@param csc::UINT32 channel,CSC::DMD::CSCSignalPath path,bool *isOk

@return range

*****************************************************************************/

double CSCMultiWaveEightCardDigitizer::getApplyRange(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,bool *isOk)
{
	double range = 1.0;

	if(isOk)
		*isOk = false;

    rangePerChannelIt_t channelIt = m_applyRangeByChannel.find(channel);

	if(channelIt != m_applyRangeByChannel.end())
	{
		pathPerRange_t &pathPerRange = channelIt->second;
		pathPerRangeIt_t rangeIt = pathPerRange.find(path);

		if(rangeIt != pathPerRange.end())
		{
			range = rangeIt->second;
			if(isOk)
				*isOk = true;
		}
	}

	return range;
}

/**
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizer::apply(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
	CSCMultiWaveArbitraryWave *aWave = dynamic_cast<CSCMultiWaveArbitraryWave*>(r);
    LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
	if(!aWave)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::apply: Get a Wrong Wave (not CSCMultiWaveArbitraryWave)!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for (int channel = 0; channelMask; channelMask >>= 1, ++channel) // there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			if(m_card->isChannelAdc(channel)==false)
			{
				char const message[] = "CSCMultiWaveEightCardDigitizer::apply:  Error, get a DAC Channel for a ADC Command!!";
				CSCErrorMultiWaveException e(message);
				e.setFormattedMessage(e.getFormat(), message);
				THROW_FORMAT(e);
			}

			double range;

			if(aWave->getPath() ==  LOW_FREQUENCY)
			{
				getLfRange(channel,range);

				CSC::DMD::CSCChannelConfiguration mode;
				getLfRangeMode(channel,mode);  			// get mode

				if(mode == CSC::DMD::DIFFERENTIAL)	// single ended
				{
					// range *= 2.0;   FX
                                        range *= 1.9;
				}
			}
			else
			{
				getHfRange(channel,range);

				CSC::DMD::CSCChannelConfiguration mode;
				getHfRangeMode(channel,mode);  			// get mode

				if(mode == CSC::DMD::DIFFERENTIAL)	// single ended
				{
					range *= 2.0;
				}
			}

			m_applyRangeByChannel[channel][aWave->getPath()] = range;	// store apply range

			void *allocatedMem = m_card->getMemoryManager(channel)->adrByName(aWave->getName());

			// 32_to_64_porting
			/*
			allocateMem is hardware pointer which comes from adrByName member function of CSCMultiWaveMemoryManager class.
			This funcrion used custom alloc member function of the same CSCMultiWaveMemoryManager class which returns offset instead a pointer.
			*/
			m_card->writeReg(channelBaseAddress + m_register->ADC_SAMPLE_START_ADDR,reinterpret_cast<uintptr_t>(allocatedMem),0.0);		// ram start address // 32_to_64_porting
			m_card->writeReg(channelBaseAddress + m_register->ADC_NUM_OF_SAMPLES,aWave->getLength()-1,0.0);					// length
			m_card->writeReg(channelBaseAddress + m_register->ADC_DECIMATION, aWave->getIncrement()-1, 0.0);

			if(aWave->getPath() ==  LOW_FREQUENCY)
			{
				m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES  , m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA << 16,0.0); // 100000		// clr ADC_CLK_ENA  FX
			}
			else
			{
				m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES  , m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA,0.0);		// 1 // set ADC_CLK_ENA  FX
			}
            reg.waitForTag(reg.getTag(0));
		}
	}
}

/**
 * measAdcParClk
 *
 * @param signalId	signalId
 * @param f			frequence
 *
 */

void CSCMultiWaveEightCardDigitizer::measAdcParClk(csc::UINT32 channel,double &f)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::measAdcParClk:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress + m_register->MEAS_ADC_PAR_CLK,value,0.0);
	f = value;
}

/**
 * measAdcClk
 *
 * @param signalId	signalId
 * @param f			frequence
 *
 */

void CSCMultiWaveEightCardDigitizer::measAdcClk(csc::UINT32 channel,double &f)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::measAdcClk:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress + m_register->MEAS_ADC_CLK,value,0.0);
	f = value;
}

/**
 * setMeasAdcParClk
 *
 * @param signalId	signalId
 * @param f			frequence
 *
 */

void CSCMultiWaveEightCardDigitizer::setMeasAdcParClk(csc::UINT32 signalId,double f)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value = (csc::UINT32) (f * 1E+8);
	m_card->writeReg(unitBaseAddress + m_register->MEAS_ADC_PAR_CLK, value,0.0); // start
}

/**
 * setMeasAdcClk
 *
 * @param signalId	signalId
 * @param f			frequence
 *
 */

void CSCMultiWaveEightCardDigitizer::setMeasAdcClk(csc::UINT32 signalId,double f)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value = (csc::UINT32) (f * 1E+8);
	m_card->writeReg(unitBaseAddress + m_register->MEAS_ADC_CLK, value,0.0); // start
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardDigitizer::setHfClock(csc::UINT32 ,bool )
{
	std::cerr << "CSCMultiWaveEightCardDigitizer::setHFclock: NOT IMPLEMENTED in this Boardversion" << std::endl;
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardDigitizer::setLfClock(csc::UINT32 ,bool )
{
	std::cerr << "CSCMultiWaveEightCardDigitizer::setLFclock: NOT IMPLEMENTED in this Boardversion" << std::endl;
}

/**
 * getLfLowPassFilter
 *
 * @param channel	channel
 * @param filter	filter
 *
 */

void CSCMultiWaveEightCardDigitizer::getLfLowPassFilter(csc::UINT32 channel, CSC::DMD::CSCFilterSelections &filter)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getLfLowPassFilter:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress + m_register->CTRL_REG_ADC,value,0.0);

	if( (value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1) && !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0))
	{
		filter = BYPASS;
	}
	else if( (value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1) && (value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0))
	{
		filter = F_25_KHZ;
	}
	else if( !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1) && (value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0))
	{
		filter = F_150_KHZ;
	}
	else if( !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1) && !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0))
	{
		filter = NOTCH;
	}
}

/**
 * getHfLowPassFilter
 *
 * @param channel	channel
 * @param filter	filter
 *
 */

void CSCMultiWaveEightCardDigitizer::getHfLowPassFilter(csc::UINT32 channel, CSC::DMD::CSCFilterSelections &filter)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getHfLowPassFilter:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);

	if(value & m_register->HF_PATH_RELAYS_BITS.ADC_HF_BYPASS)
	{
		filter = BYPASS;
	}
	else if(value & m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_1M2)
	{
		filter = F_1P2_MHZ;
	}
	else if(value & m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_12M)
	{
		filter = F_12_MHZ;
	}
	else if(value & m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_50M)
	{
		filter = F_50_MHZ;
	}
	else
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getHfLowPassFilter: No Filter or Bypass set in Hardware!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}
}

/**
 * resetLf
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveEightCardDigitizer::resetLf(csc::UINT32 signalId)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
    LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());

	m_card->writeReg(unitBaseAddress + m_register->AD7760_RESET_REG,m_register->AD7760_RESET_REG_BITS.RESET,0.0);	// set reset
    reg.waitForTag(reg.getTag(1000));

	m_card->writeReg(unitBaseAddress + m_register->AD7760_RESET_REG,m_register->AD7760_RESET_REG_BITS.RESET << 16,0.0);	// unset reset
    reg.waitForTag(reg.getTag(0));
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardDigitizer::setCalibrationGain(csc::UINT32 signalId,CSCSignalPath ,int )
{
	std::cerr << "CSCMultiWaveEightCardDigitizer::setCalibrationGain: Not implemented in this board version" << std::endl;
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardDigitizer::setCalibrationOffset(csc::UINT32 signalId,CSCSignalPath ,int )
{
	std::cerr << "CSCMultiWaveEightCardDigitizer::setCalibrationOffset: Not implemented in this board version" << std::endl;
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardDigitizer::getCalibrationGain(csc::UINT32 signalId,CSCSignalPath ,int &value)
{
	value =0;
	std::cerr << "CSCMultiWaveEightCardDigitizer::getCalibrationGain: Not implemented in this board version" << std::endl;
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardDigitizer::getCalibrationOffset(csc::UINT32 signalId,CSCSignalPath ,int &value)
{
	value =0;
	std::cerr << "CSCMultiWaveEightCardDigitizer::getCalibrationOffset: Not implemented in this board version" << std::endl;
}

/**
 * write calibration datas to eeprom
 *
 * @param signalId 	signalId
 *
 */

void CSCMultiWaveEightCardDigitizer::writeCalDataToEeprom(csc::UINT32 signalId)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for (int channel = 0; channelMask; channelMask >>= 1, ++channel)
    {
		CSCMultiWaveEightEeprom *eeprom = m_card->eeprom();
		csc::UINT32 eepromOffset = (channel>>1) * eeprom->getChannelOffset();

		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			if(m_card->isChannelAdc(channel)==true)	// is a adc
			{
				csc::UINT32 v1,v2;

				for (unsigned int m = 0, mlen = m_register->mc_adcCalModeCount; m < mlen; ++m) {
					for (unsigned int i = 0, ilen = m_register->mc_adcCalLfRangeCount; i < ilen; ++i) {
						for (unsigned int j = 0, jlen = m_register->mc_adcCalLfFilterCount; j < jlen; ++j) {
							m_card->readReg(channelBaseAddress  + m_register->ADC_LF_CAL_GAIN_R_XX_F_XX[i][j][m],v1,0.0);
							m_card->readReg(channelBaseAddress  + m_register->ADC_LF_CAL_OFFSET_R_XX_F_XX[i][j][m],v2,0.0);

							eeprom->writeBufferd(signalId,eepromOffset + m_register->ADC_LF_EEPROM_GAIN_R_XX_F_XX[i][j][m],v1);
							eeprom->writeBufferd(signalId,eepromOffset + m_register->ADC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j][m],v2);
						}
					}
					for (unsigned int i = 0, ilen = m_register->mc_adcCalHfRangeCount; i < ilen; ++i) {
						for (unsigned int j = 0, jlen = m_register->mc_adcCalHfFilterCount; j < jlen; ++j) {
							m_card->readReg(channelBaseAddress + m_register->ADC_HF_CAL_GAIN_R_XX_F_XX[i][j][m],   v1, 0.0);
							m_card->readReg(channelBaseAddress + m_register->ADC_HF_CAL_OFFSET_R_XX_F_XX[i][j][m], v2, 0.0);

							eeprom->writeBufferd(signalId,eepromOffset + m_register->ADC_HF_EEPROM_GAIN_R_XX_F_XX[i][j][m],v1);
							eeprom->writeBufferd(signalId,eepromOffset + m_register->ADC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j][m],v2);
						}
					}
				}

				eeprom->flushBuffer(signalId);	// flush
			}
		}
	}
}

/**
 * read calibration datas from eeprom
 *
 * @param signalId 	signalId
 *
 */

void CSCMultiWaveEightCardDigitizer::readCalDataFromEeprom(csc::UINT32 signalId)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for (int channel = 0; channelMask; channelMask >>= 1, ++channel)
    {
		CSCMultiWaveEightEeprom *eeprom = m_card->eeprom();
		csc::UINT32 eepromOffset = (channel>>1) * eeprom->getChannelOffset();

		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			if(m_card->isChannelAdc(channel)==true)	// is a adc
			{
				csc::UINT32 v1,v2;

				for (unsigned int m = 0, mlen = m_register->mc_adcCalModeCount; m < mlen; ++m) {
					for (unsigned int i = 0, ilen = m_register->mc_adcCalLfRangeCount; i < ilen; ++i) {
						for (unsigned int j = 0, jlen = m_register->mc_adcCalLfFilterCount; j < jlen; ++j) {
							eeprom->read(channel,eepromOffset + m_register->ADC_LF_EEPROM_GAIN_R_XX_F_XX[i][j][m],v1);
							eeprom->read(channel,eepromOffset + m_register->ADC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j][m],v2);

							m_card->writeReg(channelBaseAddress  + m_register->ADC_LF_CAL_GAIN_R_XX_F_XX[i][j][m],v1,0.0);
							m_card->writeReg(channelBaseAddress  + m_register->ADC_LF_CAL_OFFSET_R_XX_F_XX[i][j][m],v2,0.0);
						}
					}
					for (unsigned int i = 0, ilen = m_register->mc_adcCalHfRangeCount; i < ilen; ++i) {
						for (unsigned int j = 0, jlen = m_register->mc_adcCalHfFilterCount; j < jlen; ++j) {
							eeprom->read(channel,eepromOffset + m_register->ADC_HF_EEPROM_GAIN_R_XX_F_XX[i][j][m],v1);
							eeprom->read(channel,eepromOffset + m_register->ADC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j][m],v2);

							m_card->writeReg(channelBaseAddress + m_register->ADC_HF_CAL_GAIN_R_XX_F_XX[i][j][m],   v1, 0.0);
							m_card->writeReg(channelBaseAddress + m_register->ADC_HF_CAL_OFFSET_R_XX_F_XX[i][j][m], v2, 0.0);
						}
					}
				}
			}
		}
	}
}

void CSCMultiWaveEightCardDigitizer::getMin(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,double &f)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getMin:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress  + m_register->ADC_DATA_MIN ,value,0.0);

	signed int valueSigned = value & 0x00ffffff;

	valueSigned = valueSigned << 8;	// ext
	valueSigned = valueSigned >> 8; // ext

	if(path == LOW_FREQUENCY) 		// LF
	{
		getLfRange(channel,f);
		f *= ((double) valueSigned) / static_cast<double>(0x1000000); // (1 << 24) range * value (24 bit)
	}
	else 							// HF
	{
		getHfRange(channel,f);
		f *= ((double) valueSigned) / static_cast<double>(0x1000); // (1 << 12) range * value (12 bit)
	}
}

void CSCMultiWaveEightCardDigitizer::getMax(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,double &f)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getMax:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress  + m_register->ADC_DATA_MAX ,value,0.0);

	signed int valueSigned = value & 0x00ffffff;

	valueSigned = valueSigned << 8;	// ext
	valueSigned = valueSigned >> 8; // ext

	if(path == LOW_FREQUENCY) 		// LF
	{
		getLfRange(channel,f);
		f *= ((double) valueSigned) / static_cast<double>(0x1000000); // (1 << 24) range * value (24 bit)
	}
	else 							// HF
	{
		getHfRange(channel,f);
		f *= ((double) valueSigned) / static_cast<double>(0x1000); // (1 << 12) range * value (12 bit)
	}
}

void CSCMultiWaveEightCardDigitizer::getAverage(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,double &f)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getAverage:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 l,h,sampleCount,currentSampleCount;

	m_card->readReg(channelBaseAddress  + m_register->ADC_ACCU_DATA_LOW ,l,0.0);
	m_card->readReg(channelBaseAddress  + m_register->ADC_ACCU_DATA_HIGH ,h,0.0);

	m_card->readReg(channelBaseAddress  + m_register->ADC_NUM_OF_SAMPLES, 		sampleCount, 0.0);
	m_card->readReg(channelBaseAddress  + m_register->ADC_ACTUAL_SAMPLE_COUNT, 	currentSampleCount, 0.0);

  if (currentSampleCount == 0xffffffff)
    currentSampleCount = sampleCount + 1;
  else
    currentSampleCount = sampleCount - currentSampleCount;

	long long lh = 0;

	lh |= l;
	lh |= (((long long)h) << 32);

	// ext 48

	lh = lh >> 16;
	lh = lh << 16;

	// divide with actual sample count
  if (currentSampleCount)
    lh = lh / currentSampleCount;

	//

	if(path == LOW_FREQUENCY) 		// LF
	{
		getLfRange(channel,f);
		f *= ((double) lh) / static_cast<double>(0x1000000); // (1 << 24) range * value (24 bit)
	}
	else 							// HF
	{
		getHfRange(channel,f);
		f *= ((double) lh) / static_cast<double>(0x1000); // (1 << 12) range * value (12 bit)
	}
}

/**
 * lf range to double
 *
 * @param range as enum
 * @param isOk  if not zero the content will set to true if range convertion pass
 *
 * @retrun voltage
 *
 */

double CSCMultiWaveEightCardDigitizer::lfEnumToVoltage(multiwave::digitizer::lf::range_t range,bool *isOk)
{
	if(isOk)
		*isOk = true;

    double vRange = 0.0;

	switch(range)
	{
	case multiwave::digitizer::lf::R_1P25V: vRange = 1.5234; break;
	case multiwave::digitizer::lf::R_2P5V:  vRange = 3.0459; break;
	case multiwave::digitizer::lf::R_5V:    vRange = 6.0974; break;
	case multiwave::digitizer::lf::R_10V:   vRange = 12.336; break;
	default:
		if (isOk)
			*isOk = false;
		break;
	}

	return vRange;
}

/**
 * hf range to double
 *
 * @param range as enum
 * @param isOk  if not zero the content will set to true if range convertion pass
 *
 * @retrun voltage
 *
 */

double CSCMultiWaveEightCardDigitizer::hfEnumToVoltage(multiwave::digitizer::hf::range_t range,bool *isOk)
{
	if(isOk)
		*isOk = true;

    double vRange  = 0.0;

	switch(range)
	{
	case multiwave::digitizer::hf::R_0P5V: vRange = 0.5689; break;
	case multiwave::digitizer::hf::R_1V:   vRange = 1.1377; break;
	case multiwave::digitizer::hf::R_3P33V: vRange = 3.522; break;

	// for differntial mode no real ranges
	case multiwave::digitizer::hf::R_2V:   vRange = 2.2754; break;
	case multiwave::digitizer::hf::R_6P66V: vRange = 6.8396; break;
	default:
		if(isOk)
			*isOk = false;
		break;
	}

	return vRange;
}

/**
 * hf double to enum
 *
 * @param double voltage
 * @param isOk  if not zero the content will set to true if range convertion pass
 *
 * @retrun voltage as enum
 *
 */

multiwave::digitizer::hf::range_t CSCMultiWaveEightCardDigitizer::hfVoltageToEnum(double range,bool *isOk)
{
	multiwave::digitizer::hf::range_t hfRange = multiwave::digitizer::hf::RANGE_INVALID;

	if(isOk)
		*isOk = true;

	if(range<=0.5 && range>0.0)
	{
		hfRange = multiwave::digitizer::hf::R_0P5V;
	}
	else if(range<=1.0 && range>0.0)
	{
		hfRange = multiwave::digitizer::hf::R_1V;
	}
	else if (range <= 3.33 && range > 0.0)
	{
		hfRange = multiwave::digitizer::hf::R_3P33V;
	}
	else
	{
		if(isOk)
			*isOk = false;
	}

	return hfRange;
}

/**
 * lf double to enum
 *
 * @param double voltage
 * @param isOk  if not zero the content will set to true if range convertion pass
 *
 * @retrun voltage as enum
 *
 */

multiwave::digitizer::lf::range_t CSCMultiWaveEightCardDigitizer::lfVoltageToEnum(double range,bool *isOk)
{
	multiwave::digitizer::lf::range_t lfRange = multiwave::digitizer::lf::RANGE_INVALID;

	if(isOk)
		*isOk = true;

	if(range<=1.25 && range>0.0)
	{
		lfRange = multiwave::digitizer::lf::R_1P25V;
	}
	else if(range<=2.5 && range>0.0)
	{
		lfRange = multiwave::digitizer::lf::R_2P5V;
	}
	else if(range<=5.0 && range>0.0)
	{
		lfRange = multiwave::digitizer::lf::R_5V;
	}
	else if(range<=10.0 && range>0.0)
	{
		lfRange = multiwave::digitizer::lf::R_10V;
	}
	else
	{
		if(isOk)
			*isOk = false;
	}

	return lfRange;
}

/**
 * get segment count
 *
 * @param channel channel
 * @param segmentCount segmentCount return
 *
 */

void CSCMultiWaveEightCardDigitizer::getSegmentCount(csc::UINT32 channel,csc::UINT32 &segmentCount)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getSegmentCount:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);

	m_card->readReg(channelBaseAddress  + m_register->ADC_SEGMENT_COUNT ,segmentCount,0.0);

	segmentCount &= 0xffff;
	segmentCount --;
}

void CSCMultiWaveEightCardDigitizer::selectStartInput(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &qual)
{
	if (!m_card->setActiveAdcGroup(signalId,this)) // check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value = 0;

	// clear source and conditions
	value |= m_register->ADC_TRIGGER_CON_BITS.START_BP_LB_MUX 	<< 16;
	value |= m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_0  << 16;
	value |= m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_1	<< 16;
	value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_0	<< 16;
	value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_1	<< 16;
	value |= m_register->ADC_TRIGGER_CON_BITS.START_ENABLE_TRIGGER  << 16;

	switch(qual)
	{
	case TQ_SOFTWARE:
		break;                                                          // all disable
	case TQ_GATE_LB:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_0;     // normal
		value |= m_register->ADC_TRIGGER_CON_BITS.START_ENABLE_TRIGGER;	// direct
		value |= m_register->ADC_TRIGGER_CON_BITS.START_BP_LB_MUX;      // LB
		break;
	case TQ_GATE_BP:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_0;     // normal
		value |= m_register->ADC_TRIGGER_CON_BITS.START_ENABLE_TRIGGER; // direct
		break;
	case TQ_GATE_INVERTED_LB:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_0;     // inv-
		value |= m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_1;     // verted
		value |= m_register->ADC_TRIGGER_CON_BITS.START_ENABLE_TRIGGER; // direct
		value |= m_register->ADC_TRIGGER_CON_BITS.START_BP_LB_MUX;      // LB
		break;
	case TQ_GATE_INVERTED_BP:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_0;     // inv-
		value |= m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_1;     // verted
		value |= m_register->ADC_TRIGGER_CON_BITS.START_ENABLE_TRIGGER; // direct
		break;
	case TQ_RISING_EDGE_LB:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_0;     // RISING EDGE
		value |= m_register->ADC_TRIGGER_CON_BITS.START_BP_LB_MUX;      // LB
		break;
	case TQ_RISING_EDGE_BP:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_0;     // RISING EDGE
		break;
	case TQ_FALLING_EDGE_LB:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_1;     // FALING EDGE
		value |= m_register->ADC_TRIGGER_CON_BITS.START_BP_LB_MUX;      // LB
		break;
	case TQ_FALLING_EDGE_BP:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_1;     // FALING EDGE
		break;
	case TQ_ANY_EDGE_LB:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_0;     // ANY
		value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_1;     // EDGE
		value |= m_register->ADC_TRIGGER_CON_BITS.START_BP_LB_MUX;      // LB
		break;
	case TQ_ANY_EDGE_BP:
		value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_0;     // ANY
		value |= m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_1;     // EDGE
		break;
	default:
		char const message[] = "CSCMultiWaveEightCardDigitizer::selectStartInput: Undefined or not supported CSC::DMD::CSCTriggerQualification.";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
		break;
	}

	m_card->writeReg(unitBaseAddress + m_register->ADC_TRIGGER_CON, value, 0.0); // write value

}

void CSCMultiWaveEightCardDigitizer::selectStepTrigger(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &qual)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();

	// clear source and conditions
	csc::UINT32 value = (m_register->ADC_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX  |
	                     m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0 |
	                     m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1) << 16;

	switch(qual)
	{
	case TQ_SOFTWARE:
		break;
	case TQ_RISING_EDGE_LB:
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0; // RISING EDGE
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX;  // LB
		break;
	case TQ_RISING_EDGE_BP:
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0; // RISING EDGE
		break;
	case TQ_FALLING_EDGE_LB:
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1; // FALING EDGE
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX;  // LB
		break;
	case TQ_FALLING_EDGE_BP:
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1; // FALING EDGE
		break;
	case TQ_ANY_EDGE_LB:
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0; // ANY
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1; // EDGE
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX;  // LB
		break;
	case TQ_ANY_EDGE_BP:
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0; // ANY
		value |= m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1; // EDGE
		break;
	case TQ_DISABLE:
		break;                                                        // will checked later again
	default:
		char const message[] = "CSCMultiWaveEightCardDigitizer::selectStepTrigger: Undefined or not supported CSC::DMD::CSCTriggerQualification.";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
		break;
	}

	// disable check

	if(qual == TQ_DISABLE)
	{
		value |= m_register->ADC_TRIGGER_CON_BITS.ADC_MODE << 16;	// disable
	}
	else
	{
		value |= m_register->ADC_TRIGGER_CON_BITS.ADC_MODE;	// enable
	}

	m_card->writeReg(unitBaseAddress + m_register->ADC_TRIGGER_CON, value, 0.0); // write value

}

void CSCMultiWaveEightCardDigitizer::selectRampCtrl(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	char const message[] = "CSCMultiWaveEightCardDigitizer::selectRampCtrl: Error, get a DAC Channel for a ADC Command!";
	CSCErrorMultiWaveException e(message);
	e.setFormattedMessage(e.getFormat(), message);
	THROW_FORMAT(e);
}

void CSCMultiWaveEightCardDigitizer::forceEvent(csc::UINT32 signalId,CSC::DMD::CSCTriggerForceEvent fe)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();

	switch(fe)
	{
		case	FE_STEP_TRIGGER:	m_card->writeReg(unitBaseAddress + m_register->ADC_TRIGGER_CON,m_register->ADC_TRIGGER_CON_BITS.SW_DO_TRIGGER,0.0);
									break;
		case	FE_START		:	start(signalId);
									break;
		case	FE_RAMP_UP:
		case	FE_RAMP_DOWN:
		default:
			char const message[] = "CSCMultiWaveEightCardDigitizer::forceEvent: Undefined or not supported CSC::DMD::CSCTriggerForceEvent.";
			CSCErrorMultiWaveException e(message);
			e.setFormattedMessage(e.getFormat(), message);
			THROW_FORMAT(e);
			break;
 	}
}

// comparator

void CSCMultiWaveEightCardDigitizer::setVOH(csc::UINT32 signalId,const CSC::DMD::CSCComparatorSelection &comp,double voltage)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	//

	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for (int channel = 0; channelMask; channelMask >>= 1, ++channel)
	{
		if(channelMask & 1)	// valid channel ??
		{
			m_allComparatorSetups[channel][comp].setVOH(voltage);
		}
	}
}

void CSCMultiWaveEightCardDigitizer::setVOL(csc::UINT32 signalId,const CSC::DMD::CSCComparatorSelection &comp,double voltage)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	//

	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for (int channel = 0; channelMask; channelMask >>= 1, ++channel)
	{
		if(channelMask & 1)	// valid channel ??
		{
			m_allComparatorSetups[channel][comp].setVOL(voltage);
		}
	}
}

void CSCMultiWaveEightCardDigitizer::setHystEnable(csc::UINT32 signalId,const CSC::DMD::CSCComparatorSelection &comp,bool enable)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	//

	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for (int channel = 0; channelMask; channelMask >>= 1, ++channel)
	{
		if(channelMask & 1)	// valid channel ??
		{
			m_allComparatorSetups[channel][comp].setHystEnable(enable);
		}
	}
}

void CSCMultiWaveEightCardDigitizer::getVOH(csc::UINT32 channel,const CSC::DMD::CSCComparatorSelection &comp,double &voltage)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getVOH:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	voltage = m_allComparatorSetups[channel][comp].getVOH();
}

void CSCMultiWaveEightCardDigitizer::getVOL(csc::UINT32 channel,const CSC::DMD::CSCComparatorSelection &comp,double &voltage)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getVOL:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	voltage = m_allComparatorSetups[channel][comp].getVOL();
}

void CSCMultiWaveEightCardDigitizer::getHystEnable(csc::UINT32 channel,const CSC::DMD::CSCComparatorSelection &comp,bool &enable)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		char const message[] = "CSCMultiWaveEightCardDigitizer::getHystEnable:  Error, get a DAC Channel for a ADC Command!!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	enable = m_allComparatorSetups[channel][comp].getHystEnable();
}
