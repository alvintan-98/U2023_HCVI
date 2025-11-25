#include "CSCMultiWaveEightCardPmu.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightEEPROM.h"
#include "CSCMultiWaveDLog.h"
#include "hwaccess/HWContext.h"       // HWContext

using namespace CSC::DMD;

using namespace multiwave;
using namespace multiwave::pmu;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;
                         
/**
******************************************************************************

@brief CSCMultiWaveEightCardPmu

@param CSCMultiWaveEightCard *card 

@return 

*****************************************************************************/

CSCMultiWaveEightCardPmu::CSCMultiWaveEightCardPmu(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardPmu::CSCMultiWaveEightCardPmu" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardPmu

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardPmu::~CSCMultiWaveEightCardPmu()
{
	MW_LOG << "CSCMultiWaveEightCardPmu::~CSCMultiWaveEightCardPmu" << MW_LOG_END;
}


/**
******************************************************************************

@brief initRegister

@param

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::initRegister()
{
	// register setup (polymorph between constructors!)
	
	m_register->DAC_VFORCE			= 0x100;
	m_register->DAC_IFORCE			= 0x104;
	m_register->DAC_PCLAMP			= 0x108;
	m_register->DAC_NCLAMP			= 0x10C;
	
	m_register->ADC_VFORCE			= 0x110;
	m_register->ADC_IFORCE			= 0x114;
	m_register->ADC_PCLAMP			= 0x118;
	m_register->ADC_NCLAMP			= 0x11C;
	
	m_register->DAC_REGISTER					= 0x120;
	
	m_register->DAC_REGISTER_BITS.DISABLE	= 1<<0;
	m_register->DAC_REGISTER_BITS.HI_ZMSR	= 1<<1;
	m_register->DAC_REGISTER_BITS.HI_ZFORCE	= 1<<2;
	m_register->DAC_REGISTER_BITS.CLENABLE	= 1<<3;
	m_register->DAC_REGISTER_BITS.RS0		= 1<<4;
	m_register->DAC_REGISTER_BITS.RS1		= 1<<5;
	m_register->DAC_REGISTER_BITS.RS2		= 1<<6;
	m_register->DAC_REGISTER_BITS.MMODE		= 1<<7;
	m_register->DAC_REGISTER_BITS.FMODE		= 1<<8;
	m_register->DAC_REGISTER_BITS.INMODE		= 1<<9;
	
	m_register->ADC_REGISTER					= 0x124;
	
	m_register->ADC_REGISTER_BITS.DISABLE	= 1<<0;
	m_register->ADC_REGISTER_BITS.HI_ZMSR	= 1<<1;
	m_register->ADC_REGISTER_BITS.HI_ZFORCE	= 1<<2;
	m_register->ADC_REGISTER_BITS.CLENABLE	= 1<<3;
	m_register->ADC_REGISTER_BITS.RS0		= 1<<4;
	m_register->ADC_REGISTER_BITS.RS1		= 1<<5;
	m_register->ADC_REGISTER_BITS.RS2		= 1<<6;
	m_register->ADC_REGISTER_BITS.MMODE		= 1<<7;
	m_register->ADC_REGISTER_BITS.FMODE		= 1<<8;
	m_register->ADC_REGISTER_BITS.INMODE		= 1<<9;

	m_register->DAC_DATA				= 0x140;
	m_register->DAC_PMU_NUM_OF_SAMPLES	= 0x148;
	m_register->DAC_STATUS			= 0x14c;

	m_register->DAC_SAMPLE_FREQ		= 0x150;
	m_register->ADC_DATA				= 0x180;
	m_register->ADC_PMU_NUM_OF_SAMPLES	= 0x188;
	m_register->ADC_STATUS			= 0x18c;
	m_register->ADC_SAMPLE_FREQ		= 0x190;
	
	m_register->MEAS_START			= 0x1b0;
	
	m_register->MEAS_START_BITS.ADC_MEAS_START	= 1 << 1;
	m_register->MEAS_START_BITS.DAC_MEAS_START	= 1 << 0;

	m_register->CTRL_REG_PMU_CONVERT	= 0x1c0;
	
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_SENSE_SELECT	= 1 << 0;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE		= 1 << 1;
	m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_SENSE_SELECT	= 1 << 2;
	m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE		= 1 << 3;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA		= 1 << 4;
	m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB		= 1 << 5;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_DDS_SEL		= 1 << 6;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_GND_S_SEL		= 1 << 7;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_HF_VCOM_SEL	= 1 << 8;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0	= 1 << 9;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1	= 1 << 10;
	
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0	= 1 << 11;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1	= 1 << 12;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_VCOM_SEL	= 1 << 13;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_HF_PD			= 1 << 14;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_RAM_ZZ		= 1 << 15;

	((multiwave::extended::validRegister*)m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A2)->forbid();	// v1
	
		 
}

/**
******************************************************************************

@brief init

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::init()
{
	if(m_card->isOnline() == false)
	{
		// unit bicor
	
		unitMemoryLogic<csc::UINT32> *unitBicorLogic = m_card->getLogic()->getUnitBicor();
		
		((validRegister*)m_register->DAC_REGISTER)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_REGISTER)->setMemoryLogic(unitBicorLogic);
		
		((validRegister*)m_register->DAC_DATA)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->ADC_DATA)->setMemoryLogic(unitBicorLogic);
	
		((validRegister*)m_register->MEAS_START)->setMemoryLogic(unitBicorLogic);
		
		((validRegister*)m_register->CTRL_REG_PMU_CONVERT)->setMemoryLogic(unitBicorLogic); 
		
		// fixed
		
		unitMemoryLogic<csc::UINT32> *unitFixedValueLogic = m_card->getLogic()->getUnitFixedValue(0x0);
		
		((validRegister*)m_register->ADC_STATUS)->setMemoryLogic(unitFixedValueLogic);	// return ever 0	
		((validRegister*)m_register->DAC_STATUS)->setMemoryLogic(unitFixedValueLogic);	// return ever 0	
		
		// unit logic 
		
		unitMemoryLogic<csc::UINT32> *unitLogic = m_card->getLogic()->getUnit();
		
		((validRegister*)m_register->DAC_SAMPLE_FREQ)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->ADC_SAMPLE_FREQ)->setMemoryLogic(unitLogic);
		
		((validRegister*)m_register->ADC_PMU_NUM_OF_SAMPLES)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->DAC_PMU_NUM_OF_SAMPLES)->setMemoryLogic(unitLogic);
		
		((validRegister*)m_register->DAC_VFORCE)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->DAC_IFORCE)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->DAC_PCLAMP)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->DAC_NCLAMP)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->ADC_VFORCE)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->ADC_IFORCE)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->ADC_PCLAMP)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->ADC_NCLAMP)->setMemoryLogic(unitLogic);

		// cal
		
		((validRegister*)m_register->GAIN_ADC_PMU_MEAS_2uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_MEAS_20uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_MEAS_200uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_MEAS_2mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_MEAS_25mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_MEAS_V)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_MEAS_2uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_MEAS_20uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_MEAS_200uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_MEAS_2mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_MEAS_25mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_MEAS_V)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_FORCE_2uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_FORCE_20uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_FORCE_200uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_FORCE_2mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_FORCE_25mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_FORCE_V)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_FORCE_2uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_FORCE_20uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_FORCE_200uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_FORCE_2mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_FORCE_25mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_FORCE_V)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_MEAS_2uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_MEAS_20uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_MEAS_200uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_MEAS_2mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_MEAS_25mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_MEAS_V)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_MEAS_2uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_MEAS_20uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_MEAS_200uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_MEAS_2mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_MEAS_25mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_MEAS_V)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_FORCE_2uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_FORCE_20uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_FORCE_200uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_FORCE_2mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_FORCE_25mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_FORCE_V)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_FORCE_2uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_FORCE_20uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_FORCE_200uA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_FORCE_2mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_FORCE_25mA)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_FORCE_V)->setMemoryLogic(unitLogic);

		((validRegister*)m_register->OFFSET_ADC_PMU_CLAMP_P)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_ADC_PMU_CLAMP_N)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_CLAMP_P)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->OFFSET_DAC_PMU_CLAMP_N)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_CLAMP_P)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_ADC_PMU_CLAMP_N)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_CLAMP_P)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->GAIN_DAC_PMU_CLAMP_N)->setMemoryLogic(unitLogic);


	}
}


/**
******************************************************************************

@brief setForceMode

@param csc::UINT32 signalId,const CSC::DMD::CSCForceMode mode

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::setForceMode(csc::UINT32 signalId,const CSC::DMD::CSCForceMode mode)
{
	MW_LOG << "CSCMultiWaveEightCardPmu::setForceMode(" << signalId << "," << (int) mode << ");" << MW_LOG_END;

	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();

	csc::UINT32 forceBits = 0;
	csc::UINT32 measBits  = 0;
		
	if(m_card->setActiveAdcGroup(signalId) == true)
	{	
		switch (mode)
		{
			case IFVM: 	forceBits |= (m_register->ADC_REGISTER_BITS.INMODE << 16) | m_register->ADC_REGISTER_BITS.FMODE;
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB << 16) | m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE;
						break;
						
			case VFIM: 	forceBits |= (m_register->ADC_REGISTER_BITS.FMODE << 16)  | m_register->ADC_REGISTER_BITS.INMODE;
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA << 16) | m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE;	
						break;
						
			case IFIM: 	forceBits |= (m_register->ADC_REGISTER_BITS.INMODE << 16) | m_register->ADC_REGISTER_BITS.FMODE;
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA << 16) | m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE;	
						break;
						
			case VFVM: 	forceBits |= (m_register->ADC_REGISTER_BITS.FMODE << 16)  | m_register->ADC_REGISTER_BITS.INMODE;
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB << 16) | m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE;
						break;
						
			default:
						std::ostringstream message;

						message << "CSCMultiWaveEightCardPmu::setForceMode: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
	
						CSCErrorMultiWaveException e(message.str());
						e.setFormattedMessage(e.getFormat(), message.str().c_str());

						throw e;
						break;
				
		} 

		m_card->writeReg(channelBaseAddress + m_register->ADC_REGISTER,forceBits, PMU_REG_WRITE_WAIT);	// write value
		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,measBits,0.0);
		LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.waitForTag(reg.getTag(0));
	}

	if(m_card->setActiveDacGroup(signalId) == true)
	{
		switch (mode)
		{
			case IFVM: 	forceBits |= (m_register->DAC_REGISTER_BITS.INMODE << 16) | m_register->DAC_REGISTER_BITS.FMODE;	
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE);						break;
						
			case VFIM: 	forceBits |= (m_register->DAC_REGISTER_BITS.FMODE << 16)  | m_register->DAC_REGISTER_BITS.INMODE;	
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE << 16) | (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA);						break;					
						
			case IFIM: 	forceBits |= (m_register->DAC_REGISTER_BITS.INMODE << 16) | m_register->DAC_REGISTER_BITS.FMODE;	
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE << 16) |(m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA);						break;		
						break;
						
			case VFVM: 	forceBits |= (m_register->DAC_REGISTER_BITS.FMODE << 16)  | m_register->DAC_REGISTER_BITS.INMODE;	
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE);
						break;
			
			default:
						std::ostringstream message;

						message << "CSCMultiWaveEightCardPmu::setForceMode: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
	
						CSCErrorMultiWaveException e(message.str());
						e.setFormattedMessage(e.getFormat(), message.str().c_str());

						throw e;
						break;
						
		} 
		
		m_card->writeReg(channelBaseAddress + m_register->DAC_REGISTER,forceBits,PMU_REG_WRITE_WAIT);	// write value
		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,measBits,0.0);
		LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.waitForTag(reg.getTag(0));
	}
}

/**
******************************************************************************

@brief getForceMode

@param csc::UINT32 channel

@return CSC::DMD::CSCForceMode

*****************************************************************************/

CSC::DMD::CSCForceMode CSCMultiWaveEightCardPmu::getForceMode(csc::UINT32 channel)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	bool forceVoltage = false;
	bool forceFail = false;
	
	bool measVoltage = false;
	bool measFail = false;
	
	csc::UINT32 readBits;
	
	// get force mode & measmode
	
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		// get force
	
		m_card->readReg(channelBaseAddress + m_register->ADC_REGISTER,readBits,0.0);	// write value
		
		if(readBits & m_register->ADC_REGISTER_BITS.INMODE)
		{
			forceVoltage = true;
		}
		else if(readBits & m_register->ADC_REGISTER_BITS.FMODE)
		{
			forceVoltage = false;	
		}
		else
		{
			forceFail = true;
		}
		
		// get meas
		
		m_card->readReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,readBits,0.0);
		
		if(	!(m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB & readBits) &&
		 	((m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE & readBits) ))
		{
			 measVoltage = true;
		}
		else if
		(	!(m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA & readBits) &&
		 	(m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE & readBits))
		{
			measVoltage = false;
		}
		else
		{
			measFail = true;
		}
		
	} 
	else	// DAC
	{
		// get force
	
		m_card->readReg(channelBaseAddress + m_register->DAC_REGISTER,readBits,0.0);	// write value
		
		if(readBits & m_register->DAC_REGISTER_BITS.INMODE)
		{
			forceVoltage = true;
		}
		else if(readBits & m_register->DAC_REGISTER_BITS.FMODE)
		{
			forceVoltage = false;	
		}
		else
		{
			forceFail = true;
		}
		
		// get meas
		
		m_card->readReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,readBits,0.0);
		
		if (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE & readBits)
		{
			 measVoltage = true;
		}
		else if
		(	(m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA & readBits) &&
		 	!(m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE & readBits))
		{
			measVoltage = false;
		}
		else
		{
			measFail = true;
		}
	}
	
	if(forceFail == true)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardPmu::getForceMode: Pmu is not set to a Forcemode!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	if(measFail == true)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardPmu::getForceMode: Pmu is not set to a Measmode!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// calc enum
	
	if     ( forceVoltage == false && measVoltage == true  ) 
	{
		return IFVM;
	}
	else if( forceVoltage == true  && measVoltage == false ) 
	{
		return VFIM;	
	}
	else if( forceVoltage == false && measVoltage == false ) 
	{
		return IFIM;
	}
	else 
	{
		return VFVM;
	}
}

/**
******************************************************************************

@brief setVForce

@param csc::UINT32 signalId,csc::UINT32 voltage,multiwave::pmu::range_voltage range

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::setVForce(csc::UINT32 signalId,csc::UINT32 voltage,multiwave::pmu::range_voltage )
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();

	if(m_card->setActiveAdcGroup(signalId) == true)
	{
		m_card->writeReg(channelBaseAddress + m_register->ADC_VFORCE,voltage,0.0);
	}

	if(m_card->setActiveDacGroup(signalId) == true)
	{
		m_card->writeReg(channelBaseAddress + m_register->DAC_VFORCE,voltage,0.0);// write value
	}
}

/**
******************************************************************************

@brief setVRange

@param csc::UINT32 signalId,multiwave::pmu::range_voltage range

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCardPmu::setVRange(csc::UINT32 ,multiwave::pmu::range_voltage )
{
	// nothing to do

	return true;
}

/**
******************************************************************************

@brief getVForce

@param csc::UINT32 channel,csc::UINT32 &forceInt

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::getVForce(csc::UINT32 channel,csc::UINT32 &forceInt)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		m_card->readReg(channelBaseAddress + m_register->ADC_VFORCE,forceInt,0.0);// get value	
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->DAC_VFORCE,forceInt,0.0);// get value	
	}
	
}

/**
******************************************************************************

@brief getVRange

@param csc::UINT32 channel,multiwave::pmu::range_voltage &range

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCardPmu::getVRange(csc::UINT32 ,multiwave::pmu::range_voltage &range)
{
	// there is only one vrange so its at the moment impossible to set anything in hardware

	range = PMU_V15v;
	
	return true;
}

/**
******************************************************************************

@brief setIForce

@param csc::UINT32 signalId,csc::UINT32 current,multiwave::pmu::range_current range

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::setIForce(csc::UINT32 signalId,csc::UINT32 current,multiwave::pmu::range_current )
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();

	if(m_card->setActiveAdcGroup(signalId) == true)
	{
		m_card->writeReg(channelBaseAddress + m_register->ADC_IFORCE,current,0.0);
	}

	if(m_card->setActiveDacGroup(signalId) == true)
	{
		m_card->writeReg(channelBaseAddress + m_register->DAC_IFORCE,current,0.0);// write value
	}
}

/**
******************************************************************************

@brief setIRange

@param csc::UINT32 signalId,multiwave::pmu::range_current range

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCardPmu::setIRange(csc::UINT32 signalId,multiwave::pmu::range_current range)
{

	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	csc::UINT32 rangeBits;	
	
	if(m_card->setActiveAdcGroup(signalId) == true) // m_register->ADC_
	{
		if		(range == PMU_I2u)		rangeBits = ((m_register->ADC_REGISTER_BITS.RS2 | m_register->ADC_REGISTER_BITS.RS1) << 16) | m_register->ADC_REGISTER_BITS.RS0; // 2u
		else if (range == PMU_I20u)		rangeBits = ((m_register->ADC_REGISTER_BITS.RS2 | m_register->ADC_REGISTER_BITS.RS0) << 16) | m_register->ADC_REGISTER_BITS.RS1; // 20u
		else if (range == PMU_I200u)	rangeBits = (m_register->ADC_REGISTER_BITS.RS2 << 16) | (m_register->ADC_REGISTER_BITS.RS0 | m_register->ADC_REGISTER_BITS.RS1); // 200u
		else if (range == PMU_I2m)		rangeBits = ((m_register->ADC_REGISTER_BITS.RS0 | m_register->ADC_REGISTER_BITS.RS1) << 16) | m_register->ADC_REGISTER_BITS.RS2; // 2m
		else if (range == PMU_I25m)		rangeBits = (m_register->ADC_REGISTER_BITS.RS1 << 16) | (m_register->ADC_REGISTER_BITS.RS2 | m_register->ADC_REGISTER_BITS.RS0); // 25m
		else 
		{                                                                                                               
			return false;
		}

		m_card->writeReg(channelBaseAddress + m_register->ADC_REGISTER,rangeBits, PMU_REG_WRITE_WAIT);	// write value
	}

	if(m_card->setActiveDacGroup(signalId) == true) // DAC
	{
		if		(range == PMU_I2u)		rangeBits = ((m_register->DAC_REGISTER_BITS.RS2 | m_register->DAC_REGISTER_BITS.RS1) << 16) | m_register->DAC_REGISTER_BITS.RS0; // 2u
		else if (range == PMU_I20u)		rangeBits = ((m_register->DAC_REGISTER_BITS.RS2 | m_register->DAC_REGISTER_BITS.RS0) << 16) | m_register->DAC_REGISTER_BITS.RS1; // 20u
		else if (range == PMU_I200u)	rangeBits = (m_register->DAC_REGISTER_BITS.RS2 << 16) | (m_register->DAC_REGISTER_BITS.RS0 | m_register->DAC_REGISTER_BITS.RS1); // 200u
		else if (range == PMU_I2m)		rangeBits = ((m_register->DAC_REGISTER_BITS.RS0 | m_register->DAC_REGISTER_BITS.RS1) << 16) | m_register->DAC_REGISTER_BITS.RS2; // 2m
		else if (range == PMU_I25m)		rangeBits = (m_register->DAC_REGISTER_BITS.RS1 << 16) | (m_register->DAC_REGISTER_BITS.RS2 | m_register->DAC_REGISTER_BITS.RS0); // 25m
		else 
		{                                                                                                               
			return false;
		}

		m_card->writeReg(channelBaseAddress + m_register->DAC_REGISTER,rangeBits,PMU_REG_WRITE_WAIT);	// write value
	}
	
	return true;
}

/**
******************************************************************************

@brief getIForce

@param csc::UINT32 channel,csc::UINT32 &current

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::getIForce(csc::UINT32 channel,csc::UINT32 &current)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		m_card->readReg(channelBaseAddress + m_register->ADC_IFORCE,current,0.0);
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->DAC_IFORCE,current,0.0);
	}
}

/**
******************************************************************************

@brief getIRange

@param csc::UINT32 channel,multiwave::pmu::range_current &range

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCardPmu::getIRange(csc::UINT32 channel,multiwave::pmu::range_current &range)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 rangeBits;
	
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
    	m_card->readReg(channelBaseAddress + m_register->ADC_REGISTER,rangeBits,0.0);	// get value
		
		if((m_register->ADC_REGISTER_BITS.RS0 & rangeBits) && !((m_register->ADC_REGISTER_BITS.RS1) & rangeBits) &&  !((m_register->ADC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I2u;
		}
		else if(!(m_register->ADC_REGISTER_BITS.RS0 & rangeBits) && ((m_register->ADC_REGISTER_BITS.RS1) & rangeBits) &&  !((m_register->ADC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I20u;
		}
		else if((m_register->ADC_REGISTER_BITS.RS0 & rangeBits) && ((m_register->ADC_REGISTER_BITS.RS1) & rangeBits) &&  !((m_register->ADC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I200u;
		}
		else if(!(m_register->ADC_REGISTER_BITS.RS0 & rangeBits) && !((m_register->ADC_REGISTER_BITS.RS1) & rangeBits) &&  ((m_register->ADC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I2m;
		}
		else if((m_register->ADC_REGISTER_BITS.RS0 & rangeBits) && !((m_register->ADC_REGISTER_BITS.RS1) & rangeBits) &&  ((m_register->ADC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I25m;
		}
		else
		{
			if (m_card->isOnline()) {
				char const msg[] = "CSCMultiWaveCardPmu::getIRange: Get invalid Range from Hardware!";
				CSCErrorMultiWaveException exc(msg);
				exc.setFormattedMessage(exc.getFormat(), msg);
				THROW_FORMAT(exc);
			}
			range = PMU_I25m; // else in offline: set default PMU_I25m
		}
		
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->DAC_REGISTER,rangeBits,0.0);	// get value
		
		if((m_register->DAC_REGISTER_BITS.RS0 & rangeBits) && !((m_register->DAC_REGISTER_BITS.RS1) & rangeBits) &&  !((m_register->DAC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I2u;
		}
		else if(!(m_register->DAC_REGISTER_BITS.RS0 & rangeBits) && ((m_register->DAC_REGISTER_BITS.RS1) & rangeBits) &&  !((m_register->DAC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I20u;
		}
		else if((m_register->DAC_REGISTER_BITS.RS0 & rangeBits) && ((m_register->DAC_REGISTER_BITS.RS1) & rangeBits) &&  !((m_register->DAC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I200u;
		}
		else if(!(m_register->DAC_REGISTER_BITS.RS0 & rangeBits) && !((m_register->DAC_REGISTER_BITS.RS1) & rangeBits) &&  ((m_register->DAC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I2m;
		}
		else if((m_register->DAC_REGISTER_BITS.RS0 & rangeBits) && !((m_register->DAC_REGISTER_BITS.RS1) & rangeBits) &&  ((m_register->DAC_REGISTER_BITS.RS2 & rangeBits)))
		{
			range = PMU_I25m;
		}
		else
		{
			if (m_card->isOnline()) {
				char const msg[] = "CSCMultiWaveCardPmu::getIRange: Get invalid Range from Hardware!";
				CSCErrorMultiWaveException exc(msg);
				exc.setFormattedMessage(exc.getFormat(), msg);
				THROW_FORMAT(exc);
			}
			range = PMU_I25m; // else in offline: set default PMU_I25m
		}
	}
	
	return true;
}

/**
******************************************************************************

@brief setVClampPositive

@param csc::UINT32 signalId,csc::UINT32 pClamp

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::setVClampPositive(csc::UINT32 signalId,csc::UINT32 pClamp)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	
	if(m_card->setActiveAdcGroup(signalId) == true) // m_register->ADC_
	{
	
		m_card->writeReg(channelBaseAddress + m_register->ADC_PCLAMP,pClamp,0.0);	// write value
	}

	if(m_card->setActiveDacGroup(signalId) == true) // DAC
	{

		m_card->writeReg(channelBaseAddress + m_register->DAC_PCLAMP,pClamp,0.0);	// write value
	}
	
}

/**
******************************************************************************

@brief setVClampNegative

@param csc::UINT32 signalId,csc::UINT32 nClamp

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::setVClampNegative(csc::UINT32 signalId,csc::UINT32 nClamp)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	
	if(m_card->setActiveAdcGroup(signalId) == true) // m_register->ADC_
	{
	
		m_card->writeReg(channelBaseAddress + m_register->ADC_NCLAMP,nClamp,0.0);	// write value
	}

	if(m_card->setActiveDacGroup(signalId) == true) // DAC
	{

		m_card->writeReg(channelBaseAddress + m_register->DAC_NCLAMP,nClamp,0.0);	// write value
	}
}

/**
******************************************************************************

@brief getVClampPositive

@param csc::UINT32 channel,csc::UINT32 &pClamp

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::getVClampPositive(csc::UINT32 channel,csc::UINT32 &pClamp)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		m_card->readReg(channelBaseAddress + m_register->ADC_PCLAMP,pClamp,0.0);
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->DAC_PCLAMP,pClamp,0.0);
	}
}

/**
******************************************************************************

@brief getVClampNegative

@param csc::UINT32 channel,csc::UINT32 &nClamp

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::getVClampNegative(csc::UINT32 channel,csc::UINT32 &nClamp)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		m_card->readReg(channelBaseAddress + m_register->ADC_NCLAMP,nClamp,0.0);
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->DAC_NCLAMP,nClamp,0.0);
	}
}

/**
 * isBusy
 *
 * @param channel 	channel
 * @param busy		true if busy	
 *
  */

void CSCMultiWaveEightCardPmu::isBusy(csc::UINT32 channel, bool &busy)
{
	csc::UINT32   channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	mw_register_t regAdr;
	 
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		regAdr = channelBaseAddress + m_register->ADC_STATUS;
	}
	else // DAC
	{
		regAdr = channelBaseAddress + m_register->DAC_STATUS;
	}
	csc::UINT32 value;
	m_card->readReg(regAdr,value,0.0);
		
	busy = ((value & 1) != 0);
}

/**
******************************************************************************

@brief turnOn

@param csc::UINT32 signalId

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::turnOn(csc::UINT32 signalId)
{
	turn(signalId,true);	
}

/**
******************************************************************************

@brief turnOff

@param csc::UINT32 signalId

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::turnOff(csc::UINT32 signalId)
{
	turn(signalId,false);
}

/**
******************************************************************************

@brief turn

@param csc::UINT32 signalId,bool on

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::turn(csc::UINT32 signalId,bool on)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();

	if(m_card->setActiveAdcGroup(signalId) == true)
	{
		csc::UINT32 enableGate = (on == true)?(m_register->ADC_REGISTER_BITS.CLENABLE | m_register->ADC_REGISTER_BITS.HI_ZFORCE | m_register->ADC_REGISTER_BITS.HI_ZMSR):((m_register->ADC_REGISTER_BITS.CLENABLE | m_register->ADC_REGISTER_BITS.HI_ZFORCE | m_register->ADC_REGISTER_BITS.HI_ZMSR) << 16);
		m_card->writeReg(channelBaseAddress + m_register->ADC_REGISTER,enableGate, PMU_REG_WRITE_WAIT);
	}

	if(m_card->setActiveDacGroup(signalId) == true)
	{    
		csc::UINT32 enableGate = (on == true)?(m_register->DAC_REGISTER_BITS.CLENABLE | m_register->DAC_REGISTER_BITS.HI_ZFORCE | m_register->DAC_REGISTER_BITS.HI_ZMSR):((m_register->DAC_REGISTER_BITS.CLENABLE | m_register->DAC_REGISTER_BITS.HI_ZFORCE | m_register->DAC_REGISTER_BITS.HI_ZMSR) << 16);
		m_card->writeReg(channelBaseAddress + m_register->DAC_REGISTER,enableGate, PMU_REG_WRITE_WAIT);// write value
	}
}

/**
 * isTurnOn
 *
 * @param channel 	channel
 * @param isOn		true if on	
 *
  */

void CSCMultiWaveEightCardPmu::isTurnOn(csc::UINT32 channel,bool &isOn)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	csc::UINT32 enabledGates;
	
	if(m_card->isChannelAdc(channel) == true)	// ADC
	{
		m_card->readReg(channelBaseAddress + m_register->ADC_REGISTER,enabledGates,0.0);
		
		csc::UINT32 offMask = m_register->ADC_REGISTER_BITS.CLENABLE | m_register->ADC_REGISTER_BITS.HI_ZFORCE | m_register->ADC_REGISTER_BITS.HI_ZMSR;
		if((offMask & enabledGates) == 0)
		{
			isOn = false;
		}
		else
		{
			isOn = true;
		}
		
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->DAC_REGISTER,enabledGates,0.0);	
		
		csc::UINT32 offMask = m_register->DAC_REGISTER_BITS.CLENABLE | m_register->DAC_REGISTER_BITS.HI_ZFORCE | m_register->DAC_REGISTER_BITS.HI_ZMSR;
		if((offMask & enabledGates) == 0)
		{
			isOn = false;
		}
		else
		{
			isOn = true;
		}
	}
}

/**
******************************************************************************

@brief linkFS

@param csc::UINT32 signalId,bool on

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::linkFS(csc::UINT32 signalId,bool on)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
    csc::UINT32 writeBits;
	
	if(m_card->setActiveAdcGroup(signalId) == true)
	{
	 	writeBits = (on == false)?(csc::UINT32)m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_SENSE_SELECT:(csc::UINT32)(m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_SENSE_SELECT << 16);
		
		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,writeBits,0.0);
        LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.waitForTag(reg.getTag(0));
	}

	if(m_card->setActiveDacGroup(signalId) == true)
	{    
        writeBits = (on == false)?(csc::UINT32)m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_SENSE_SELECT:(csc::UINT32)(m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_SENSE_SELECT << 16);
		
		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,writeBits,0.0);// write value
        LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.waitForTag(reg.getTag(0));
	}	
}

/**
 * islinkFS
 *
 * @param channel 	channel
 * @param isOn		true if on	
 *
  */

void CSCMultiWaveEightCardPmu::islinkFS(csc::UINT32 channel,bool &isOn)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	csc::UINT32 enabledGates;
	
	if(m_card->isChannelAdc(channel) == true)	// ADC
	{
		m_card->readReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,enabledGates,0.0);
		
		csc::UINT32 offMask = m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_SENSE_SELECT;	
		if((offMask & enabledGates) == 0)
		{
			isOn = false;
		}
		else
		{
			isOn = true;
		}
		
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,enabledGates,0.0);	
		
		csc::UINT32 offMask = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_SENSE_SELECT;
		if((offMask & enabledGates) == 0)
		{
			isOn = false;
		}
		else
		{
			isOn = true;
		}
	}
}

/**
******************************************************************************

@brief setMultiple

@param csc::UINT32 signalId,csc::UINT32 count

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::setMultiple(csc::UINT32 signalId,csc::UINT32 count)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	
	if(count >= (1 << 16))
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardPmu::setMultiple: Error illegal multipile range (valid is 0..65535)";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	if(m_card->setActiveAdcGroup(signalId) == true)
	{
		m_card->writeReg(channelBaseAddress + m_register->ADC_PMU_NUM_OF_SAMPLES,count,0.0);	
	}
	
	if(m_card->setActiveDacGroup(signalId) == true)
	{
		m_card->writeReg(channelBaseAddress + m_register->DAC_PMU_NUM_OF_SAMPLES,count,0.0);	// write value
	}
}

/**
******************************************************************************

@brief getMultiple

@param csc::UINT32 channel,csc::UINT32 &count

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::getMultiple(csc::UINT32 channel,csc::UINT32 &count)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		m_card->readReg(channelBaseAddress + m_register->ADC_PMU_NUM_OF_SAMPLES,count,0.0);	
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->DAC_PMU_NUM_OF_SAMPLES,count,0.0);	
	}
}

/**
******************************************************************************

@brief trigger

@param csc::UINT32 signalId

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::trigger(csc::UINT32 signalId)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	
	if(m_card->setActiveAdcGroup(signalId) == true)
	{
		m_card->writeReg(channelBaseAddress + m_register->MEAS_START,m_register->MEAS_START_BITS.ADC_MEAS_START,0.0);	
	}
	
	if(m_card->setActiveDacGroup(signalId) == true)
	{
		m_card->writeReg(channelBaseAddress + m_register->MEAS_START,m_register->MEAS_START_BITS.DAC_MEAS_START,0.0);	
	}
}

/**
******************************************************************************

@brief getMeasValueV

@param csc::UINT32 channel,csc::UINT32 &value,csc::UINT32 &count

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::getMeasValueV(csc::UINT32 channel,csc::UINT32 &value,csc::UINT32 &count)
{
	getMeasValue(channel,value,count);
}

/**
******************************************************************************

@brief getMeasValueI

@param csc::UINT32 channel,csc::UINT32 &value,csc::UINT32 &count

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::getMeasValueI(csc::UINT32 channel,csc::UINT32 &value,csc::UINT32 &count)
{
	getMeasValue(channel,value,count);
}

/**
******************************************************************************

@brief getMeasValue

@param csc::UINT32 channel,csc::UINT32 &value,csc::UINT32 &count

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmu::getMeasValue(csc::UINT32 channel,csc::UINT32 &value,csc::UINT32 &count)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	bool waitFail;
	
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		m_card->readReg(channelBaseAddress + m_register->ADC_PMU_NUM_OF_SAMPLES,count,0.0);
		
		waitFail = pollMeas(channel,count);
		
		m_card->readReg(channelBaseAddress + m_register->ADC_DATA,value,0.0);
	}
	else // DAC
	{
		m_card->readReg(channelBaseAddress + m_register->DAC_PMU_NUM_OF_SAMPLES,count,0.0);
		
		waitFail = pollMeas(channel,count);
		
		m_card->readReg(channelBaseAddress + m_register->DAC_DATA,value,0.0);
	}
	
	if(waitFail == true)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardPmu::getMeasValueV/getMeasValueI: Measend-Poll timeout!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}	
}	

/**
******************************************************************************

@brief pollMeas

@param csc::UINT32 channel,csc::UINT32 count

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCardPmu::pollMeas(csc::UINT32 channel,csc::UINT32 count)
{
	csc::UINT32   channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	mw_register_t regAdr;
	 
	if(m_card->isChannelAdc(channel) == true)	// m_register->ADC_
	{
		regAdr = channelBaseAddress + m_register->ADC_STATUS;
	}
	else // DAC
	{
		regAdr = channelBaseAddress + m_register->DAC_STATUS;
	}
	
	csc::UINT32 maxPollCount;
	bool waitFail = true;
		
	
	for(maxPollCount = 0;maxPollCount < count;maxPollCount++)
	{
		csc::UINT32 value;
		m_card->readReg(regAdr,value,0.0);
		
		if((value & 1) == 0) 	// not busy
		{
			waitFail = false;
			break;
		}
		m_card->wait(1.2E-5); // 0.01ms
	}
	
	return waitFail;
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardPmu::setVMeasRange(csc::UINT32 ,multiwave::pmu::range_voltage )
{
	fprintf(stderr,"CSCMultiWaveEightCardPmu::setVMeasRange: NOT IMPLEMENTED in this Boardversion\n");
}

/**
 * setIMeasRange
 *
 * @param signalId	signalId
 * @param range		range
 *
 */

void CSCMultiWaveEightCardPmu::setIMeasRange(csc::UINT32 signalId,multiwave::pmu::range_current range)
{
	setIRange(signalId,range);	
}

/**
 * getVMeasRange
 *
 * @param channel 	channel
 *
 */

void CSCMultiWaveEightCardPmu::getVMeasRange(csc::UINT32 channel,multiwave::pmu::range_voltage &)
{
	fprintf(stderr,"CSCMultiWaveEightCardPmu::getVMeasRange: NOT IMPLEMENTED in this Boardversion\n");
}

/**
 * getIMeasRange
 *
 * @param channel 	channel
 * @param range		return range
 *
 */

void CSCMultiWaveEightCardPmu::getIMeasRange(csc::UINT32 channel,multiwave::pmu::range_current &range)
{
	getIRange(channel,range);
}

/**
 * setMeasGain
 *
 * @param signalId	signalId
 * @param value		gain
 *
 */

void CSCMultiWaveEightCardPmu::setMeasGain(csc::UINT32 signalId,int value)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			CSC::DMD::CSCForceMode fMode = getForceMode(channel);

			if(m_card->isChannelDac(channel)==false)	// adc
			{
				// adc mease gain +

				if(fMode == IFIM || fMode == VFIM) // i force
				{
					multiwave::pmu::range_current iRange;
					getIRange(channel,iRange); 				// get Irange

					switch(iRange)
					{
						case PMU_I2u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_2uA,value,0.0);		break;
						case PMU_I20u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_20uA,value,0.0);	break;
						case PMU_I200u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_200uA,value,0.0);	break;
						case PMU_I2m:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_2mA,value,0.0);		break;
						case PMU_I25m:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_25mA,value,0.0);	break;

						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setMeasGain: Get unknown I-Range!";

									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}
				}
				else if(fMode == IFVM || fMode == VFVM)	// v force
			    {
					multiwave::pmu::range_voltage vRange;
					getVRange(channel,vRange);

					switch(vRange)
					{
						case PMU_V15v:			m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_V,value,0.0);	break;

						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setMeasGain: Get unknown V-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}
				}
				else
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardPmu::setMeasGain: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";

					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}
			}
			else //	dac
			{
				// dac mease gain + 

				if(fMode == IFIM || fMode == VFIM) // i meas
				{
					multiwave::pmu::range_current iRange;
					getIRange(channel,iRange); 				// get Irange
					
					switch(iRange)
					{
						case PMU_I2u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_2uA,value,0.0);	break;
						case PMU_I20u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_20uA,value,0.0);	break;
						case PMU_I200u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_200uA,value,0.0);	break;
						case PMU_I2m:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_2mA,value,0.0);	break;
						case PMU_I25m:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_25mA,value,0.0);	break;
						
						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setMeasGain: Get unknown I-Range!";

									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}
				}
				else if(fMode == IFVM || fMode == VFVM)	// v meas
			    {
					multiwave::pmu::range_voltage vRange;
					getVRange(channel,vRange);

					switch(vRange)
					{
						case PMU_V15v:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_V,value,0.0);	break;

						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setMeasGain: Get unknown V-Range!";

									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}
				}
				else
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardPmu::setMeasGain: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";

					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}
			}
		}
	}
}

/**
 * setMeasOffset
 *
 * @param signalId	signalId
 * @param value		offset
 *
 */

void CSCMultiWaveEightCardPmu::setMeasOffset(csc::UINT32 signalId,int value)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			CSC::DMD::CSCForceMode fMode = getForceMode(channel);

			if(m_card->isChannelDac(channel)==false)	// adc
			{
				// adc mease offset +

				if(fMode == IFIM || fMode == VFIM) // i meas
				{
					multiwave::pmu::range_current iRange;
					getIRange(channel,iRange); 				// get Irange

					switch(iRange)
					{
						case PMU_I2u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_2uA,value,0.0);	break;
						case PMU_I20u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_20uA,value,0.0);	break;
						case PMU_I200u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_200uA,value,0.0);	break;
						case PMU_I2m:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_2mA,value,0.0);	break;
						case PMU_I25m:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_25mA,value,0.0);	break;
						
						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setMeasOffset: Get unknown I-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}
				}
				else if(fMode == IFVM || fMode == VFVM)	// v meas 
			    {
					multiwave::pmu::range_voltage vRange;
					getVRange(channel,vRange);
					
					switch(vRange)
					{
						case PMU_V15v:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_V,value,0.0);	break;
						
						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setMeasOffset: Get unknown V-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}	
				}
				else
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardPmu::setMeasOffset: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}
				
			}
			else //	dac
			{
				 // dac mease offset + 
			
				if(fMode == IFIM || fMode == VFIM) // i meas
				{
					multiwave::pmu::range_current iRange;
					getIRange(channel,iRange); 				// get Irange
					
					switch(iRange)
					{
						case PMU_I2u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_2uA,value,0.0);	break;
						case PMU_I20u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_20uA,value,0.0);	break;
						case PMU_I200u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_200uA,value,0.0);	break;
						case PMU_I2m:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_2mA,value,0.0);	break;
						case PMU_I25m:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_25mA,value,0.0);	break;
						
						default:
									std::ostringstream message;

									message <<"CSCMultiWaveEightCardPmu::setMeasOffset: Get unknown I-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}
				}
				else if(fMode == IFVM || fMode == VFVM)	// v meas 
			    {
					multiwave::pmu::range_voltage vRange;
					getVRange(channel,vRange);
					
					switch(vRange)
					{
						case PMU_V15v:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_V,value,0.0);	break;
						
 						default:
									std::ostringstream message;

									message <<"CSCMultiWaveEightCardPmu::setMeasOffset: Get unknown V-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}	
				}
				else
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardPmu::setMeasOffset: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}
			}
		}	
	}
}

/**
 * setForceGain
 *
 * @param signalId	signalId
 * @param value		gain
 *
 */

void CSCMultiWaveEightCardPmu::setForceGain(csc::UINT32 signalId,int value)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
			CSC::DMD::CSCForceMode fMode = getForceMode(channel);
				
			if(m_card->isChannelDac(channel)==false)	// adc
			{
				// adc mease gain + 
			
				if(fMode == IFVM || fMode == IFIM) // i force
				{
					multiwave::pmu::range_current iRange;
					getIRange(channel,iRange); 				// get Irange
					
					switch(iRange)
					{
						case PMU_I2u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_2uA,value,0.0);	break;
						case PMU_I20u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_20uA,value,0.0);	break;
						case PMU_I200u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_200uA,value,0.0);	break;
						case PMU_I2m:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_2mA,value,0.0);	break;
						case PMU_I25m:		m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_25mA,value,0.0);	break;
						
						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setForceGain: Get unknown I-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}
				}
				else if(fMode == VFIM || fMode == VFVM)	// v force 
			    {
					multiwave::pmu::range_voltage vRange;
					getVRange(channel,vRange);
					
					switch(vRange)
					{
						case PMU_V15v:			m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_V,value,0.0);	break;
						
						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setForceGain: Get unknown V-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}	
				}
				else
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardPmu::setForceGain: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}
			}
			else //	dac
			{
				// dac mease gain + 
			
				if(fMode == IFVM || fMode == IFIM) // i force
				{
					multiwave::pmu::range_current iRange;
					getIRange(channel,iRange); 				// get Irange
					
					switch(iRange)
					{
						case PMU_I2u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_2uA,value,0.0);	break;
						case PMU_I20u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_20uA,value,0.0);	break;
						case PMU_I200u:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_200uA,value,0.0);	break;
						case PMU_I2m:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_2mA,value,0.0);	break;
						case PMU_I25m:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_25mA,value,0.0);	break;
						
						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setForceGain: Get unknown I-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}
				}
				else if(fMode == VFIM || fMode == VFVM)	// v force 
			    {
					multiwave::pmu::range_voltage vRange;
					getVRange(channel,vRange);
					
					switch(vRange)
					{
						case PMU_V15v:		m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_V,value,0.0);	break;
						
						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setForceGain: Get unknown V-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}	
				}
				else
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardPmu::setForceGain: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}
			}
		}	
	}
}

/**
 * setForceOffset
 *
 * @param signalId	signalId
 * @param value		offset
 *
 */

void CSCMultiWaveEightCardPmu::setForceOffset(csc::UINT32 signalId,int value)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
			CSC::DMD::CSCForceMode fMode = getForceMode(channel);
							
			if(m_card->isChannelDac(channel)==false)	// adc
			{
				// adc force offset + 
			
				if(fMode == IFVM || fMode == IFIM) // i force
				{
					multiwave::pmu::range_current iRange;
					getIRange(channel,iRange); 				// get Irange
					
					switch(iRange)
					{
						case PMU_I2u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_2uA,value,0.0);	break;
						case PMU_I20u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_20uA,value,0.0);	break;
						case PMU_I200u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_200uA,value,0.0);break;
						case PMU_I2m:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_2mA,value,0.0);	break;
						case PMU_I25m:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_25mA,value,0.0);	break;
						
						default:
									std::ostringstream message;

									message << "CSCMultiWaveEightCardPmu::setForceOffset: Get unknown I-Range!";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
					}
				}
				else if(fMode == VFIM || fMode == VFVM)	// v force 
			    {
					multiwave::pmu::range_voltage vRange;
					getVRange(channel,vRange);
					
					switch(vRange)
					{
						case PMU_V15v:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_V,value,0.0);	break;
						
						default:
									std::ostringstream message;
		
									message << "CSCMultiWaveEightCardPmu::setForceOffset: Get unknown V-Range!";
			
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
									throw e;
					}	
				}
				else
				{
					std::ostringstream message;
		
					message << "CSCMultiWaveEightCardPmu::setForceOffset: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
			
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
					throw e;
				}
				
			}
			else //	dac
			{
				 // dac force offset + 
			
				if(fMode == IFVM || fMode == IFIM) // i force
				{
					multiwave::pmu::range_current iRange;
					getIRange(channel,iRange); 				// get Irange
					
					switch(iRange)
					{
						case PMU_I2u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_2uA,value,0.0);	break;
						case PMU_I20u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_20uA,value,0.0);	break;
						case PMU_I200u:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_200uA,value,0.0);break;
						case PMU_I2m:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_2mA,value,0.0);	break;
						case PMU_I25m:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_25mA,value,0.0);	break;
						
						default:
									std::ostringstream message;
		
									message << "CSCMultiWaveEightCardPmu::setForceOffset: Get unknown I-Range!";
			
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
									throw e;
					}
				}
				else if(fMode == VFIM || fMode == VFVM)	// v force 
			    {
					multiwave::pmu::range_voltage vRange;
					getVRange(channel,vRange);
					
					switch(vRange)
					{
						case PMU_V15v:		m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_V,value,0.0);	break;
						
						default:
									std::ostringstream message;
		
									message << "CSCMultiWaveEightCardPmu::setForceOffset: Get unknown V-Range!";
			
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
									throw e;
					}	
				}
				else
				{
					std::ostringstream message;
		
					message << "CSCMultiWaveEightCardPmu::setForceOffset: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
			
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
					throw e;
				}
			}
		}	
	}
}

/**
 * getMeasGain
 *
 * @param channel	channel
 * @param sValue	gain
 *
 */

void CSCMultiWaveEightCardPmu::getMeasGain(csc::UINT32 channel,int &sValue)
{
	csc::UINT32 value = 0;

	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	
	CSC::DMD::CSCForceMode fMode = getForceMode(channel);
		
	if(m_card->isChannelDac(channel)==false)	// adc
	{
		// adc mease gain + 
	
		if(fMode == VFIM || fMode == IFIM) // i meas
		{
			multiwave::pmu::range_current iRange;
			getIRange(channel,iRange); 				// get Irange
			
			switch(iRange)
			{
				case PMU_I2u:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_2uA,value,0.0);	break;
				case PMU_I20u:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_20uA,value,0.0);	break;
				case PMU_I200u:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_200uA,value,0.0);	break;
				case PMU_I2m:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_2mA,value,0.0);	break;
				case PMU_I25m:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_25mA,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getMeasGain: Get unknown I-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}
		}
		else if(fMode == IFVM || fMode == VFVM)	// v meas 
		{
			multiwave::pmu::range_voltage vRange;
			getVRange(channel,vRange);
			
			switch(vRange)
			{
				case PMU_V15v:			m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_MEAS_V,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getMeasGain: Get unknown V-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}	
		}
		else
		{
			std::ostringstream message;
		
			message << "CSCMultiWaveEightCardPmu::getMeasGain: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
			
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
			throw e;
		}
	}
	else //	dac
	{
		// dac mease gain + 
	
		if(fMode == VFIM || fMode == IFIM) // i meas
		{
			multiwave::pmu::range_current iRange;
			getIRange(channel,iRange); 				// get Irange
			
			switch(iRange)
			{
				case PMU_I2u:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_2uA,value,0.0);	break;
				case PMU_I20u:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_20uA,value,0.0);	break;
				case PMU_I200u:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_200uA,value,0.0);	break;
				case PMU_I2m:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_2mA,value,0.0);	break;
				case PMU_I25m:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_25mA,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getMeasGain: Get unknown I-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}
		}
		else if(fMode == IFVM || fMode == VFVM)	// v meas 
		{
			multiwave::pmu::range_voltage vRange;
			getVRange(channel,vRange);
			
			switch(vRange)
			{
				case PMU_V15v:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_MEAS_V,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getMeasGain: Get unknown V-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}	
		}
		else
		{
			std::ostringstream message;
		
			message << "CSCMultiWaveEightCardPmu::getMeasGain: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
			
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
			throw e;
		}
	}	
	
	sValue = value;
}

/**
 * getMeasOffset
 *
 * @param channel	channel
 * @param sValue	offset
 *
 */

void CSCMultiWaveEightCardPmu::getMeasOffset(csc::UINT32 channel,int &sValue)
{
	csc::UINT32 value = 0;
	
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
	CSC::DMD::CSCForceMode fMode = getForceMode(channel);
					
	if(m_card->isChannelDac(channel)==false)	// adc
	{
		// adc mease offset + 
	
		if(fMode == VFIM || fMode == IFIM) // i meas
		{
			multiwave::pmu::range_current iRange;
			getIRange(channel,iRange); 				// get Irange
			
			switch(iRange)
			{
				case PMU_I2u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_2uA,value,0.0);	break;
				case PMU_I20u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_20uA,value,0.0);	break;
				case PMU_I200u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_200uA,value,0.0);	break;
				case PMU_I2m:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_2mA,value,0.0);	break;
				case PMU_I25m:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_25mA,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getMeasOffset: Get unknown I-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}
		}
		else if(fMode == IFVM || fMode == VFVM)	// v meas 
		{
			multiwave::pmu::range_voltage vRange;
			getVRange(channel,vRange);
			
			switch(vRange)
			{
				case PMU_V15v:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_MEAS_V,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getMeasOffset: Get unknown V-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}	
		}
		else
		{
			std::ostringstream message;
		
			message << "CSCMultiWaveEightCardPmu::getMeasOffset: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
			
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
			throw e;
		}
		
	}
	else //	dac
	{
			// dac mease offset + 
	
		if(fMode == VFIM || fMode == IFIM) // i meas
		{
			multiwave::pmu::range_current iRange;
			getIRange(channel,iRange); 				// get Irange
			
			switch(iRange)
			{
				case PMU_I2u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_2uA,value,0.0);	break;
				case PMU_I20u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_20uA,value,0.0);	break;
				case PMU_I200u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_200uA,value,0.0);	break;
				case PMU_I2m:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_2mA,value,0.0);	break;
				case PMU_I25m:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_25mA,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getMeasOffset: Get unknown I-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}
		}
		else if(fMode == IFVM || fMode == VFVM)	// v meas 
		{
			multiwave::pmu::range_voltage vRange;
			getVRange(channel,vRange);
			
			switch(vRange)
			{
				case PMU_V15v:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_MEAS_V,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getMeasOffset: Get unknown V-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}	
		}
		else
		{
			std::ostringstream message;
		
			message << "CSCMultiWaveEightCardPmu::getMeasOffset: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
			
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
			throw e;
		}
	}
	
	sValue = value;
}

/**
 * getForceGain
 *
 * @param channel	channel
 * @param sValue	gain
 *
 */

void CSCMultiWaveEightCardPmu::getForceGain(csc::UINT32 channel,int &sValue)
{
	csc::UINT32 value = 0;
	
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
	CSC::DMD::CSCForceMode fMode = getForceMode(channel);
		
	if(m_card->isChannelDac(channel)==false)	// adc
	{
		// adc mease gain + 
	
		if(fMode == IFVM || fMode == IFIM) // i force
		{
			multiwave::pmu::range_current iRange;
			getIRange(channel,iRange); 				// get Irange
			
			switch(iRange)
			{
				case PMU_I2u:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_2uA,value,0.0);	break;
				case PMU_I20u:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_20uA,value,0.0);	break;
				case PMU_I200u:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_200uA,value,0.0);	break;
				case PMU_I2m:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_2mA,value,0.0);	break;
				case PMU_I25m:		m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_25mA,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getForceGain: Get unknown I-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}
		}
		else if(fMode == VFVM || fMode == VFIM)	// v force 
		{
			multiwave::pmu::range_voltage vRange;
			getVRange(channel,vRange);
			
			switch(vRange)
			{
				case PMU_V15v:			m_card->readReg(channelBaseAddress + m_register->GAIN_ADC_PMU_FORCE_V,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getForceGain: Get unknown V-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}	
		}
		else
		{
			std::ostringstream message;
		
			message << "CSCMultiWaveEightCardPmu::getForceGain: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
			
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
			throw e;
		}
	}
	else //	dac
	{
		// dac mease gain + 
	
		if(fMode == IFVM || fMode == IFIM) // i force
		{
			multiwave::pmu::range_current iRange;
			getIRange(channel,iRange); 				// get Irange
			
			switch(iRange)
			{
				case PMU_I2u:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_2uA,value,0.0);	break;
				case PMU_I20u:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_20uA,value,0.0);	break;
				case PMU_I200u:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_200uA,value,0.0);	break;
				case PMU_I2m:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_2mA,value,0.0);	break;
				case PMU_I25m:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_25mA,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getForceGain: Get unknown I-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}
		}
		else if(fMode == VFVM || fMode == VFIM)	// v force 
		{
			multiwave::pmu::range_voltage vRange;
			getVRange(channel,vRange);
			
			switch(vRange)
			{
				case PMU_V15v:		m_card->readReg(channelBaseAddress + m_register->GAIN_DAC_PMU_FORCE_V,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getForceGain: Get unknown V-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}	
		}
		else
		{
			std::ostringstream message;
		
			message << "CSCMultiWaveEightCardPmu::getForceGain: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
			
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
			throw e;
		}
	}
	
	sValue = value;
}

/**
 * getForceOffset
 *
 * @param channel	channel
 * @param sValue	offset
 *
 */

void CSCMultiWaveEightCardPmu::getForceOffset(csc::UINT32 channel,int &sValue)
{
	csc::UINT32 value = 0;
	
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
	CSC::DMD::CSCForceMode fMode = getForceMode(channel);
					
	if(m_card->isChannelDac(channel)==false)	// adc
	{
		// adc force offset + 
	
		if(fMode == IFVM || fMode == IFIM) // i force
		{
			multiwave::pmu::range_current iRange;
			getIRange(channel,iRange); 				// get Irange
			
			switch(iRange)
			{
				case PMU_I2u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_2uA,value,0.0);	break;
				case PMU_I20u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_20uA,value,0.0);	break;
				case PMU_I200u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_200uA,value,0.0);break;
				case PMU_I2m:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_2mA,value,0.0);	break;
				case PMU_I25m:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_25mA,value,0.0);	break;
				
				default:
							std::ostringstream message;
		
							message << "CSCMultiWaveEightCardPmu::getForceOffset: Get unknown I-Range!";
			
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
							throw e;
			}
		}
		else if(fMode == VFVM || fMode == VFIM)	// v force 
		{
			multiwave::pmu::range_voltage vRange;
			getVRange(channel,vRange);
			
			switch(vRange)
			{
				case PMU_V15v:		m_card->readReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_FORCE_V,value,0.0);	break;
				
				default:
							std::ostringstream message;
				
							message << "CSCMultiWaveEightCardPmu::getForceOffset: Get unknown V-Range!";
					
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
				
							throw e;
			}	
		}
		else
		{
			std::ostringstream message;
				
			message << "CSCMultiWaveEightCardPmu::getForceOffset: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
					
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());
				
			throw e;
		}
		
	}
	else //	dac
	{
			// dac force offset + 
	
		if(fMode == IFVM || fMode == IFIM) // i force
		{
			multiwave::pmu::range_current iRange;
			getIRange(channel,iRange); 				// get Irange
			
			switch(iRange)
			{
				case PMU_I2u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_2uA,value,0.0);	break;
				case PMU_I20u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_20uA,value,0.0);	break;
				case PMU_I200u:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_200uA,value,0.0);break;
				case PMU_I2m:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_2mA,value,0.0);	break;
				case PMU_I25m:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_25mA,value,0.0);	break;
				
				default:
							std::ostringstream message;
				
							message << "CSCMultiWaveEightCardPmu::getForceOffset: Get unknown I-Range!";
					
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
				
							throw e;
			}
		}
		else if(fMode == VFVM || fMode == VFIM)	// v force 
		{
			multiwave::pmu::range_voltage vRange;
			getVRange(channel,vRange);
			
			switch(vRange)
			{
				case PMU_V15v:		m_card->readReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_FORCE_V,value,0.0);	break;
				
				default:
							std::ostringstream message;
				
							message << "CSCMultiWaveEightCardPmu::getForceOffset: Get unknown V-Range!";
					
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
				
							throw e;
			}	
		}
		else
		{
			std::ostringstream message;
				
			message << "CSCMultiWaveEightCardPmu::getForceOffset: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
					
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());
				
			throw e;
		}
	}
	
	sValue = value;
}

/**
 * writeCalDataToEeprom
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveEightCardPmu::writeCalDataToEeprom(csc::UINT32 signalId)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		
    {
		CSCMultiWaveEightEeprom *eeprom = m_card->eeprom();
		csc::UINT32 eepromOffset = (channel>>1) * eeprom->getChannelOffset();   //FX
		
	
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
		
			if(m_card->isChannelDac(channel)==false)	// adc
			{
			 	// meas gain
				
				csc::UINT32 value;
			
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_2uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_2uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_20uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_20uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_200uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_200uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_2mA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_2mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_25mA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_25mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_V,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_V,value);
					
				// meas offset
				
                            m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_2uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_2uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_20uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_20uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_200uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_200uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_2mA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_2mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_25mA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_25mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_V,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_V,value);
				
				// force gain
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_2uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_2uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_20uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_20uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_200uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_200uA,value);	
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_2mA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_2mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_25mA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_25mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_V,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_V,value);


				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_CLAMP_P,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_GAIN_ADC_PMU_CLAMP_P,value);

				m_card->readReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_CLAMP_N,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_GAIN_ADC_PMU_CLAMP_N,value);





				// force offset
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_2uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_2uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_20uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_20uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_200uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_200uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_2mA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_2mA,value);	
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_25mA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_25mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_V,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_V,value);

				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_CLAMP_P,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_OFFSET_ADC_PMU_CLAMP_P,value);

				m_card->readReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_CLAMP_N,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_OFFSET_ADC_PMU_CLAMP_N,value);

				
				eeprom->flushBuffer(signalId);	// flush
	
			
			}
			else	// dac
			{
	            // meas gain
				
				csc::UINT32 value;
			
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_2uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_2uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_20uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_20uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_200uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_200uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_2mA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_2mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_25mA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_25mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_V,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_V,value);
					
				// meas offset
				
                m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_2uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_2uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_20uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_20uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_200uA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_200uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_2mA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_2mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_25mA,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_25mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_V,value,0.0);
			    eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_V,value);
				
				// force gain
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_2uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_2uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_20uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_20uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_200uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_200uA,value);	
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_2mA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_2mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_25mA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_25mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_V,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_V,value);

				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_CLAMP_P,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_GAIN_DAC_PMU_CLAMP_P,value);

				m_card->readReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_CLAMP_N,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_GAIN_DAC_PMU_CLAMP_N,value);


				// force offset
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_2uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_2uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_20uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_20uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_200uA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_200uA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_2mA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_2mA,value);	
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_25mA,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_25mA,value);
				
				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_V,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_V,value);

				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_CLAMP_P,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_OFFSET_DAC_PMU_CLAMP_P,value);

				m_card->readReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_CLAMP_N,value,0.0);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->EEPROM_OFFSET_DAC_PMU_CLAMP_N,value);


				eeprom->flushBuffer(signalId);	// flush
			}	
		}
	}	
}

/**
 * readCalDataFromEeprom
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveEightCardPmu::readCalDataFromEeprom(csc::UINT32 signalId)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		
    {
		CSCMultiWaveEightEeprom *eeprom = m_card->eeprom();
		csc::UINT32 eepromOffset = (channel>>1) * eeprom->getChannelOffset();   //FX
		
	
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
		
			if(m_card->isChannelDac(channel)==false)	// adc
			{
			 	// meas gain
				
				csc::UINT32 value;
			
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_2uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_2uA,value,0.0);
			    				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_20uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_20uA,value,0.0);
			    				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_200uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_200uA,value,0.0);
			    
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_2mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_2mA,value,0.0);
			   
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_25mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_25mA,value,0.0);
			   
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_GAIN_V,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_MEAS_V,value,0.0);
			   
					
				// meas offset
				
                		eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_2uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_2uA,value,0.0);
			   
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_20uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_20uA,value,0.0);
			    
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_200uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_200uA,value,0.0);
			    
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_2mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_2mA,value,0.0);
			   
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_25mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_25mA,value,0.0);
			   
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_ADC_PMU_OFFSET_V,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_MEAS_V,value,0.0);
			   
				
				// force gain
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_2uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_2uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_20uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_20uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_200uA,value);	
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_200uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_2mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_2mA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_25mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_25mA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_GAIN_V,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_FORCE_V,value,0.0);


				eeprom->read(channel,eepromOffset + m_register->EEPROM_GAIN_ADC_PMU_CLAMP_P,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_CLAMP_P,value,0.0);

				eeprom->read(channel,eepromOffset + m_register->EEPROM_GAIN_ADC_PMU_CLAMP_N,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_ADC_PMU_CLAMP_N,value,0.0);

				
				// force offset
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_2uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_2uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_20uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_20uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_200uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_200uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_2mA,value);	
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_2mA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_25mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_25mA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_ADC_PMU_OFFSET_V,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_FORCE_V,value,0.0);


				eeprom->read(channel,eepromOffset + m_register->EEPROM_OFFSET_ADC_PMU_CLAMP_P,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_CLAMP_P,value,0.0);

				eeprom->read(channel,eepromOffset + m_register->EEPROM_OFFSET_ADC_PMU_CLAMP_N,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_ADC_PMU_CLAMP_N,value,0.0);

			
			}
			else	// dac
			{
	            // meas gain
				
				csc::UINT32 value;
			
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_2uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_2uA,value,0.0);
			    
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_20uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_20uA,value,0.0);
			    
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_200uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_200uA,value,0.0);
			    
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_2mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_2mA,value,0.0);
			    
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_25mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_25mA,value,0.0);
			    
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_GAIN_V,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_MEAS_V,value,0.0);
			    
					
				// meas offset
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_2uA,value);
                m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_2uA,value,0.0);
			   
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_20uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_20uA,value,0.0);
			    
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_200uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_200uA,value,0.0);
			   
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_2mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_2mA,value,0.0);
			    
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_25mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_25mA,value,0.0);
			    
				eeprom->read(channel,eepromOffset + m_register->EEPROM_MEAS_DAC_PMU_OFFSET_V,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_MEAS_V,value,0.0);
			    
				// force gain
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_2uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_2uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_20uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_20uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_200uA,value);	
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_200uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_2mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_2mA,value,0.0);

				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_25mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_25mA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_GAIN_V,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_FORCE_V,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_GAIN_DAC_PMU_CLAMP_P,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_CLAMP_P,value,0.0);

				eeprom->read(channel,eepromOffset + m_register->EEPROM_GAIN_DAC_PMU_CLAMP_N,value);
				m_card->writeReg(channelBaseAddress  + m_register->GAIN_DAC_PMU_CLAMP_N,value,0.0);


				// force offset
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_2uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_2uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_20uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_20uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_200uA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_200uA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_2mA,value);	
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_2mA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_25mA,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_25mA,value,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->EEPROM_FORCE_DAC_PMU_OFFSET_V,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_FORCE_V,value,0.0);

				eeprom->read(channel,eepromOffset + m_register->EEPROM_OFFSET_DAC_PMU_CLAMP_P,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_CLAMP_P,value,0.0);

				eeprom->read(channel,eepromOffset + m_register->EEPROM_OFFSET_DAC_PMU_CLAMP_N,value);
				m_card->writeReg(channelBaseAddress  + m_register->OFFSET_DAC_PMU_CLAMP_N,value,0.0);

			}	
		}
	}	
}

/** 
******************************************************************************

@brief rangeEnumToVoltage
       
@param pmu_range_voltage range

@return double

*****************************************************************************/

double CSCMultiWaveEightCardPmu::rangeEnumToVoltage(multiwave::pmu::range_voltage range,bool *isOk)
{
	if(isOk)
		*isOk = true;

	if(range == multiwave::pmu::PMU_V15v)
	{
		return 15.0;
	}
	else if(range == multiwave::pmu::PMU_V5v)
	{
		return 5.0;
	}
	else
	{
		if(isOk)
			*isOk = false;
			
		return 0.0;
	}
}

/** 
******************************************************************************

@brief rangeVoltageToEnum
       
@param double range

@return pmu_range_voltage

*****************************************************************************/

multiwave::pmu::range_voltage CSCMultiWaveEightCardPmu::rangeVoltageToEnum(double range,bool *isOk)
{
	if (range > 15.0 || range < -15.0) {
		if (isOk)
			*isOk = false;
		return VOLTAGE_RANGE_INVALID;
	}

	if (isOk)
		*isOk = true;
	return PMU_V15v;
}

/** 
******************************************************************************

@brief rangeEnumToCurrent
       
@param pmu_range_current current

@return double

*****************************************************************************/

double CSCMultiWaveEightCardPmu::rangeEnumToCurrent(multiwave::pmu::range_current current,bool *isOk)
{
	if(isOk)
		*isOk = true;

	if(current == multiwave::pmu::PMU_I2u)			return 2E-6;
	else if(current == multiwave::pmu::PMU_I20u)	return 2E-5;
	else if(current == multiwave::pmu::PMU_I200u)	return 2E-4;
	else if(current == multiwave::pmu::PMU_I2m)		return 2E-3;
	else if(current == multiwave::pmu::PMU_I25m)	return 2.5E-2;
	else
	{
		if(isOk)
			*isOk = false;
			
		return 0.0;
	}
}

/** 
******************************************************************************

@brief rangeCurrentToEnum
       
@param double current

@return pmu_range_current

*****************************************************************************/

multiwave::pmu::range_current CSCMultiWaveEightCardPmu::rangeCurrentToEnum(double current,bool *isOk)
{
	if(isOk)
		*isOk = true;

	if	(fabs(current) <= 0.000002)		return multiwave::pmu::PMU_I2u;        // 2u
	else if (fabs(current) <= 0.000020)	return multiwave::pmu::PMU_I20u;       // 20u
	else if (fabs(current) <= 0.000200)	return multiwave::pmu::PMU_I200u;      // 200u
	else if (fabs(current) <= 0.002000)	return multiwave::pmu::PMU_I2m;        // 2m
	else if (fabs(current) <= 0.025000)	return multiwave::pmu::PMU_I25m;       // 25m
	else 
	{
		if(isOk)
			*isOk = false;
		return multiwave::pmu::CURRENT_RANGE_INVALID;
	}
}

/** 
******************************************************************************

@brief voltageDoubleTo32
       
@param double &voltage,double &range

@return csc::UINT32

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCardPmu::voltageDoubleTo32(double &voltage,double &)
{
	return static_cast<csc::UINT32>(((voltage + 5.0) / 20.0) * 65535.0 + 0.5);
}

/** 
******************************************************************************

@brief forceDoubleTo32
       
@param double &current,double &range

@return csc::UINT32

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCardPmu::forceDoubleTo32(double &current,double &range)
{
	return static_cast<csc::UINT32>(((current / range) * (18.0 / 20.2)) * 32767.0 + 0.5) + 0x8000;
	//return static_cast<csc::UINT32>(((current / range) * (4.0 / 4.22)) * 32767.0) + 0x8000; // FX
}

/** 
******************************************************************************

@brief pclampDoubleTo32
       
@param double &pClamp

@return csc::UINT32

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCardPmu::pclampDoubleTo32(double &pClamp)
{
	return static_cast<csc::UINT32>(((pClamp + 5.0) / 20.0) * 65535.0 + 0.5);
}

/** 
******************************************************************************

@brief nclampDoubleTo32
       
@param double &nClamp

@return csc::UINT32

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCardPmu::nclampDoubleTo32(double &nClamp)
{
	return static_cast<csc::UINT32>(((nClamp + 5.0) / 20.0) * 65535.0 + 0.5);
}

/**
 * setClampGainP
 *
 * @param signalId	signalId
 * @param value		gain
 *
 */

void CSCMultiWaveEightCardPmu::setClampGainP(csc::UINT32 signalId,int value)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			if(m_card->isChannelDac(channel)==false)	// adc
			{
				m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_CLAMP_P,value,0.0);
			}
			else //	dac
			{
				m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_CLAMP_P,value,0.0);
			}
		}
	}
}

/**
 * setClampGainP
 *
 * @param signalId	signalId
 * @param value		gain
 *
 */

void CSCMultiWaveEightCardPmu::setClampGainN(csc::UINT32 signalId,int value)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			if(m_card->isChannelDac(channel)==false)	// adc
			{
				m_card->writeReg(channelBaseAddress + m_register->GAIN_ADC_PMU_CLAMP_N,value,0.0);
			}
			else //	dac
			{
				m_card->writeReg(channelBaseAddress + m_register->GAIN_DAC_PMU_CLAMP_N,value,0.0);
			}
		}
	}
}


/**
 * setClampGainP
 *
 * @param signalId	signalId
 * @param value		gain
 *
 */

void CSCMultiWaveEightCardPmu::setClampOffsetP(csc::UINT32 signalId,int value)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			if(m_card->isChannelDac(channel)==false)	// adc
			{
				m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_CLAMP_P,value,0.0);
			}
			else //	dac
			{
				m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_CLAMP_P,value,0.0);
			}
		}
	}
}

/**
 * setClampGainP
 *
 * @param signalId	signalId
 * @param value		gain
 *
 */

void CSCMultiWaveEightCardPmu::setClampOffsetN(csc::UINT32 signalId,int value)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			if(m_card->isChannelDac(channel)==false)	// adc
			{
				m_card->writeReg(channelBaseAddress + m_register->OFFSET_ADC_PMU_CLAMP_N,value,0.0);
			}
			else //	dac
			{
				m_card->writeReg(channelBaseAddress + m_register->OFFSET_DAC_PMU_CLAMP_N,value,0.0);
			}
		}
	}
}



