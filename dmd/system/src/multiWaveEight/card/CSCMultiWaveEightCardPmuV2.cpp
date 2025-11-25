#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightCardPmuV2.h"
#include "CSCMultiWaveDLog.h"
#include "hwaccess/HWContext.h"       // HWContext

using namespace CSC::DMD;

using namespace multiwave;
using namespace multiwave::pmu;

/**
******************************************************************************

@brief CSCMultiWaveEightCardPmuV2

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardPmuV2::CSCMultiWaveEightCardPmuV2(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardPmuV1(p) 
{
	MW_LOG << "CSCMultiWaveEightCardPmuV2::CSCMultiWaveEightCardPmuV2" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardPmuV2

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardPmuV2::~CSCMultiWaveEightCardPmuV2()
{
	MW_LOG << "CSCMultiWaveEightCardPmuV2::~CSCMultiWaveEightCardPmuV2" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmuV2::initRegister()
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
	
	m_register->DAC_REGISTER				= 0x120;
	
	m_register->DAC_REGISTER_BITS.DISABLE	= 1<<0;
	m_register->DAC_REGISTER_BITS.HI_ZMSR	= 1<<1;
	m_register->DAC_REGISTER_BITS.HI_ZFORCE	= 1<<2;
	m_register->DAC_REGISTER_BITS.CLENABLE	= 1<<3;
	m_register->DAC_REGISTER_BITS.RS0		= 1<<4;
	m_register->DAC_REGISTER_BITS.RS1		= 1<<5;
	m_register->DAC_REGISTER_BITS.RS2		= 1<<6;
	m_register->DAC_REGISTER_BITS.MMODE		= 1<<7;
	m_register->DAC_REGISTER_BITS.FMODE		= 1<<8;
	m_register->DAC_REGISTER_BITS.INMODE	= 1<<9;
	
	m_register->ADC_REGISTER				= 0x124;
	
	m_register->ADC_REGISTER_BITS.DISABLE	= 1<<0;
	m_register->ADC_REGISTER_BITS.HI_ZMSR	= 1<<1;
	m_register->ADC_REGISTER_BITS.HI_ZFORCE	= 1<<2;
	m_register->ADC_REGISTER_BITS.CLENABLE	= 1<<3;
	m_register->ADC_REGISTER_BITS.RS0		= 1<<4;
	m_register->ADC_REGISTER_BITS.RS1		= 1<<5;
	m_register->ADC_REGISTER_BITS.RS2		= 1<<6;
	m_register->ADC_REGISTER_BITS.MMODE		= 1<<7;
	m_register->ADC_REGISTER_BITS.FMODE		= 1<<8;
	m_register->ADC_REGISTER_BITS.INMODE	= 1<<9;

	m_register->DAC_DATA					= 0x140;
	m_register->DAC_PMU_NUM_OF_SAMPLES		= 0x148;
	m_register->DAC_STATUS					= 0x14c;

	m_register->DAC_SAMPLE_FREQ				= 0x150;
	m_register->ADC_DATA					= 0x180;
	m_register->ADC_PMU_NUM_OF_SAMPLES		= 0x188;
	m_register->ADC_STATUS					= 0x18c;
	m_register->ADC_SAMPLE_FREQ				= 0x190;
	
	m_register->MEAS_START					= 0x1b0;
	
	m_register->MEAS_START_BITS.ADC_MEAS_START	= 1 << 1;
	m_register->MEAS_START_BITS.DAC_MEAS_START	= 1 << 0;

	m_register->CTRL_REG_PMU_CONVERT		= 0x1e0;
	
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
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A2	= 1 << 11;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0	= 1 << 12;
        
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1	= 1 << 13;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_VCOM_SEL	= 1 << 14;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_HF_PD			= 1 << 15;
	
	((multiwave::extended::validRegister*)m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_RAM_ZZ)->forbid();	// v0
}


/**
******************************************************************************

@brief setVMeasRange

@param csc::UINT32 channel,multiwave::pmu::range_voltage &range

@return bool

*****************************************************************************/

void CSCMultiWaveEightCardPmuV2::setVMeasRange(csc::UINT32 signalId,multiwave::pmu::range_voltage range)
{
   	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();
	csc::UINT32 rangeBits = 0;	
	
	if(m_card->setActiveAdcGroup(signalId) == true) // m_register->ADC_
	{
		if	(range == PMU_V15v)			rangeBits =  (m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB) << 16;
		else {
			char const msg[] = "setVMeasRange: Error, not supported Range!";
			CSCErrorMultiWaveException exc(msg);
			exc.setFormattedMessage(exc.getFormat(), msg);
			THROW_FORMAT(exc);
		}

		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,rangeBits,0.0);	// write value
		LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.waitForTag(reg.getTag(0));
	}

	if(m_card->setActiveDacGroup(signalId) == true) // DAC
	{
		if	(range == PMU_V15v)			rangeBits = (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA << 16); // 2u.DAC_PMU_HIZA) << 16); // 2u
		else {
			char const msg[] = "setVMeasRange: Error, not supported Range!";
			CSCErrorMultiWaveException exc(msg);
			exc.setFormattedMessage(exc.getFormat(), msg);
			THROW_FORMAT(exc);
		}

		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,rangeBits,0.0);	// write value
		LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.waitForTag(reg.getTag(0));
	}
}

/**
 * getVMeasRange
 *
 * @param channel 	channel
 * @param range		return range
 *
 */

void CSCMultiWaveEightCardPmuV2::getVMeasRange(csc::UINT32 channel,multiwave::pmu::range_voltage &range)
{
	// is not called by type, because only one hardware range is supported with this Boardversion
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 rangeBits;

	m_card->readReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,rangeBits,0.0);
	range = PMU_V15v;
}

/**
******************************************************************************

@brief getVRange

@param csc::UINT32 channel,multiwave::pmu::range_voltage &range

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCardPmuV2::getVRange(csc::UINT32 channel,multiwave::pmu::range_voltage &range)
{
	// is not called by type, because only one hardware range is supported with this Boardversion
	csc::UINT32 mModeBits;
	csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
	m_card->readReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT, mModeBits, 0.0);

	range = PMU_V15v;
	return true;
}

/**
******************************************************************************

@brief setForceMode

@param csc::UINT32 signalId,const CSC::DMD::CSCForceMode mode

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmuV2::setForceMode(csc::UINT32 signalId,const CSC::DMD::CSCForceMode mode)
{
	csc::UINT32 channelBaseAddress = m_card->getChannelUnit();

	csc::UINT32 forceBits = 0;
	csc::UINT32 measBits  = 0;
		
	if(m_card->setActiveAdcGroup(signalId) == true)
	{	
           measBits = (m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB << 16);
           
		switch (mode)
		{
			case IFVM: 	forceBits |= (m_register->ADC_REGISTER_BITS.INMODE << 16) | m_register->ADC_REGISTER_BITS.FMODE;
						measBits  |=  m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE;
						break;
						
			case VFIM: 	forceBits |= (m_register->ADC_REGISTER_BITS.FMODE << 16)  | m_register->ADC_REGISTER_BITS.INMODE;
						measBits  |=  (m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE<<16);	
						break;
						
			case IFIM: 	forceBits |= (m_register->ADC_REGISTER_BITS.INMODE << 16) | m_register->ADC_REGISTER_BITS.FMODE;
						measBits  |=  (m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE<<16);	
						break;
						
			case VFVM: 	forceBits |= (m_register->ADC_REGISTER_BITS.FMODE << 16)  | m_register->ADC_REGISTER_BITS.INMODE;	
						measBits  |=  m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE;
						break;
						
			default:
						std::ostringstream message;

						message << "CSCMultiWaveEightCardPmu::setForceMode: Get unknown Forcemode, only IFVM, VFIM, IFIM and VFVM are allowed!";
	
						CSCErrorMultiWaveException e(message.str());
						e.setFormattedMessage(e.getFormat(), message.str().c_str());

						throw e;
						break;
				
		} 

		m_card->writeReg(channelBaseAddress + m_register->ADC_REGISTER,forceBits,PMU_REG_WRITE_WAIT);	// write value
		m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_PMU_CONVERT,measBits,0.0);
		LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.waitForTag(reg.getTag(0));
	}

	if(m_card->setActiveDacGroup(signalId) == true)
	{
           measBits = (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA<<16);
		switch (mode)
		{
			case IFVM: 	forceBits |= (m_register->DAC_REGISTER_BITS.INMODE << 16) | m_register->DAC_REGISTER_BITS.FMODE;	
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE);						break;
						
			case VFIM: 	forceBits |= (m_register->DAC_REGISTER_BITS.FMODE << 16)  | m_register->DAC_REGISTER_BITS.INMODE;	
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE << 16) ;						break;					
						
			case IFIM: 	forceBits |= (m_register->DAC_REGISTER_BITS.INMODE << 16) | m_register->DAC_REGISTER_BITS.FMODE;	
						measBits  |= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE << 16) ;						break;		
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

CSC::DMD::CSCForceMode CSCMultiWaveEightCardPmuV2::getForceMode(csc::UINT32 channel)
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
		
		if(  (m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE & readBits)    )  //FX
		{
			 measVoltage = true;
		}
		else if(!(m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE & readBits  ))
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
		
		if(	(m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE & readBits) )  //FX
		{
			 measVoltage = true;
		}
		else if ( !(m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE & readBits  ))  //FX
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

		message << "CSCMultiWaveEightCardPmu::getForceMode: Pmu is not set to a Forcemode!";
	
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

