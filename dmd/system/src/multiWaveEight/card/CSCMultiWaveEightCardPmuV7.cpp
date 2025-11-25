#include "CSCMultiWaveEightCardPmuV7.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveDLog.h"
#include "hwaccess/HWContext.h"       // HWContext

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::pmu;

/**
******************************************************************************

@brief CSCMultiWaveEightCardPmuV7

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/
CSCMultiWaveEightCardPmuV7::CSCMultiWaveEightCardPmuV7(multiwave::CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardPmuV5(p)
{
	MW_LOG << "CSCMultiWaveEightCardPmuV7::CSCMultiWaveEightCardPmuV7" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardPmuV7

@param 

@return 

*****************************************************************************/
CSCMultiWaveEightCardPmuV7::~CSCMultiWaveEightCardPmuV7()
{
	MW_LOG << "CSCMultiWaveEightCardPmuV7::~CSCMultiWaveEightCardPmuV7" << MW_LOG_END;
}

/**
******************************************************************************

@brief rangeEnumToVoltage

@param pmu_range_voltage range

@return double

*****************************************************************************/
double CSCMultiWaveEightCardPmuV7::rangeEnumToVoltage(range_voltage range, bool *isOk)
{
	if(isOk)
		*isOk = true;

	if      (range == PMU_V15v)
		return 15.0;
	else if (range == PMU_V7p5v)
		return 7.5;

	if (isOk)
		*isOk = false;
	return 0.0;
}

/**
******************************************************************************

@brief setVMeasRange

@param csc::UINT32 channel,multiwave::pmu::range_voltage &range

@return bool

*****************************************************************************/
void CSCMultiWaveEightCardPmuV7::setVMeasRange(csc::UINT32 signalId, range_voltage range)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	csc::UINT32 rangeBits = 0;

	if (m_card->setActiveAdcGroup(signalId)) { // ADC
		if      (range == PMU_V15v)
			rangeBits = m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB << 16;
		else if (range == PMU_V7p5v)
			rangeBits = m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB; // 2u
		else {
			char const msg[] = "CSCMultiWaveEightCardPmu::setForceMode: Unknown Range!";
			CSCErrorMultiWaveException exc(msg);
			exc.setFormattedMessage(exc.getFormat(), msg);
			THROW_FORMAT(exc);
		}

		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT, rangeBits, 0.0); // write value
		LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.waitForTag(reg.getTag(0));
	}

	if (m_card->setActiveDacGroup(signalId)) { // DAC
		if      (range == PMU_V15v)
			rangeBits = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA << 16; // 2u
		else if (range == PMU_V7p5v)
			rangeBits = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA; // 2u
		else {
			char const msg[] = "CSCMultiWaveEightCardPmu::setForceMode: Unknown Range!";
			CSCErrorMultiWaveException exc(msg);
			exc.setFormattedMessage(exc.getFormat(), msg);
			THROW_FORMAT(exc);
		}

		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT, rangeBits, 0.0); // write value
		LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.waitForTag(reg.getTag(0));
	}
}

/**
 * getVMeasRange
 *
 * @param channel channel
 * @param range return range
 *
 */
void CSCMultiWaveEightCardPmuV7::getVMeasRange(csc::UINT32 channel, range_voltage &range)
{
	// is not called by type
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

	csc::UINT32 rangeBits;
	m_card->readReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT, rangeBits, 0.0);

	if (m_card->isChannelAdc(channel)) { // ADC
		if (rangeBits & m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB)
			range = PMU_V7p5v;
		else
			range = PMU_V15v;
	}
	else { // DAC
		if (rangeBits & m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA)
			range = PMU_V7p5v;
		else
			range = PMU_V15v;
	}
}

/**
******************************************************************************

@brief getVRange

@param csc::UINT32 channel,multiwave::pmu::range_voltage &range

@return bool

*****************************************************************************/
bool CSCMultiWaveEightCardPmuV7::getVRange(csc::UINT32 channel, range_voltage &range)
{
	// is not called by type
	csc::UINT32 mModeBits;
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	m_card->readReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT, mModeBits, 0.0); // write value

	if (m_card->isChannelAdc(channel)) { // ADC
		if (m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB & mModeBits)
			range = PMU_V7p5v;
		else
			range = PMU_V15v;
	}
	else { // DAC
		if (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA & mModeBits)
			range = PMU_V7p5v;
		else
			range = PMU_V15v;
	}

	return true;
}

range_voltage CSCMultiWaveEightCardPmuV7::rangeVoltageToEnum(double range, bool *isOk)
{
	if (range > 15.0 || range < -5.0) {
		if (isOk)
			*isOk = false;
		return VOLTAGE_RANGE_INVALID;
	}

	if (isOk)
		*isOk = true;
	return (range <= 7.5 && range >= -2.5) ? PMU_V7p5v : PMU_V15v; // eFX
}

/**
******************************************************************************

@brief voltageDoubleTo32

@param double &voltage,double &range

@return csc::UINT32

*****************************************************************************/
csc::UINT32 CSCMultiWaveEightCardPmuV7::voltageDoubleTo32(double &voltage, double &range)
{
  double drange = range - 7.5;
  if (drange < 0)
    drange = -drange;
	if (drange < 1e-9)
		voltage *= 2.0;

	return CSCMultiWaveEightCardPmu::voltageDoubleTo32(voltage, range);
}
