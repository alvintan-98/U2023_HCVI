#include "CSCMultiWaveEightGeneratorV1.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveDLog.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext

using namespace CSC::DMD;
using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightCardGeneratorV1

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardGeneratorV1::CSCMultiWaveEightCardGeneratorV1(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardGenerator(p)
{
	MW_LOG << "CSCMultiWaveEightCardGeneratorV1::CSCMultiWaveEightCardGeneratorV1" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardGeneratorV1

@param 

@return 

*****************************************************************************/


CSCMultiWaveEightCardGeneratorV1::~CSCMultiWaveEightCardGeneratorV1()
{
	MW_LOG << "CSCMultiWaveEightCardGeneratorV1::~CSCMultiWaveEightCardGeneratorV1" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV1::initRegister()
{
	m_register->DAC_HF_BASE_P	= 0x348;
	m_register->DAC_HF_BASE_N	= 0x34C;
	
	m_register->DAC_LF_BASE_P	= 0x344;
	m_register->DAC_LF_BASE_N	= 0x340;
	m_register->DAC_SCALE		= 0x780;	
	
	m_register->CTRL_REG_INT_DAC	= 0x1c4;
	
	m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_PD		= 1<<0;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL		= 1<<1;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA		= 1<<2;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_ARM			= 1<<3;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA	= 1<<4;
	m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP		= 1<<5;
	m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL		= 1<<6;
	m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL			= 1<<7;
	m_register->CTRL_REG_INT_DAC_BITS.SINE_RAMP_SEL		= 1<<8;
	m_register->CTRL_REG_INT_DAC_BITS.RAM_CLK_RESET		= 1<<9;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_RESET		= 1<<10;
	
	m_register->DAC_SAMPLE_START_ADDR					= 0x740;
	m_register->DAC_SAMPLE_END_ADDR						= 0x744;
	m_register->DAC_SAMPLE_INCREMENT_POS				= 0x748;
	m_register->DAC_SAMPLE_START_OFFSET					= 0x74c;
	m_register->DAC_LOOP_COUNTER_LOW					= 0x750;
	m_register->DAC_LOOP_COUNTER_HIGH					= 0x754;
	
	m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_COUNT	= 0x0f;
	m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_FOREVER	= 0x20;
	
	m_register->DAC_RAMP_START_VALUE					= 0x760;
	m_register->DAC_RAMP_END_VALUE						= 0x764;
	m_register->DAC_RAMP_INCREMENT_POS					= 0x768;
	m_register->DAC_RAMP_START_OFFSET_VALUE				= 0x76C;
	m_register->DAC_RAMP_INCREMENT_NEG					= 0x770;
	
        m_register->MEAS_DAC_PAR_CLK						= 0x38c;
	m_register->MEAS_DCM_DAC_CLK						= 0x394;
	m_register->MEAS_DAC_CLK						= 0x384;	
        
	m_register->MW_TOP_CTRL								= 0x44;
	m_register->MV_TOP_CTRL_BITS.DAC_CLK_DCM_RESET 		= 1<<0;
	
	((multiwave::extended::validRegister*)m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_HF)->forbid();	// v2
	((multiwave::extended::validRegister*)m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_LF)->forbid();	// v2
	((multiwave::extended::validRegister*)m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA_HF)->forbid();	// v2
	((multiwave::extended::validRegister*)m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA_LF)->forbid();	// v2
	
	m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA	 =  1<<0;
	m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA	 =  1<<2;
	
	for(unsigned int i = 0;i < m_register->mc_dacCalLfRangeCount;i++) 		// i = range (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalLfFilterCount;j++)	// j = filter (8)
		{
			m_register->DAC_LF_CAL_GAIN_R_XX_F_XX[i][j]			= 0xb00 + (i * 0x4) + (j * 0x10);
			m_register->DAC_LF_CAL_OFFSET_R_XX_F_XX[i][j]		= 0xb80 + (i * 0x4) + (j * 0x10);	// not used
			
			// base line
			
			m_register->DAC_LF_BASE_N_OFFSET_R_XX_F_XX[i][j]	= 0xe00 + (i * 4) + (j * 0x10);
			m_register->DAC_LF_BASE_P_OFFSET_R_XX_F_XX[i][j]	= 0xe80 + (i * 4) + (j * 0x10);
		}
	}
	
	for(unsigned int i = 0;i < m_register->mc_dacCalHfRangeCount;i++) 		// i = range (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalHfFilterCount;j++)	// j = filter (4)
		{
			m_register->DAC_HF_CAL_GAIN_R_XX_F_XX[i][j]			= 0xc00 + (i * 0x4) + (j * 0x10);
			m_register->DAC_HF_CAL_OFFSET_R_XX_F_XX[i][j]		= 0xc40 + (i * 0x4) + (j * 0x10); 	// not used
			
			// base line
			
			m_register->DAC_HF_BASE_N_OFFSET_R_XX_F_XX[i][j]	= 0xd80 + (i * 4) + (j * 0x10);
			m_register->DAC_HF_BASE_P_OFFSET_R_XX_F_XX[i][j]	= 0xdc0 + (i * 4) + (j * 0x10);
		}
	}
	
	m_register->DAC_HF_BASE_N_GAIN = 0xf00;  
	m_register->DAC_HF_BASE_P_GAIN = 0xf04;  
	
	m_register->DAC_LF_BASE_N_GAIN = 0xf08;  
	m_register->DAC_LF_BASE_P_GAIN = 0xf0c;
	
	// awg trigger mux mux mux ...
	
	m_register->AWG_TRIGGER_CON = 0x60;
	
	m_register->AWG_TRIGGER_CON_BITS.START_BP_LB_MUX		= 1 << 0; 
	m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_0		= 1 << 1; 
	m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_1		= 1 << 2; 
	m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_0		= 1 << 3; 
	m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_1		= 1 << 4; 
			
	m_register->AWG_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX		= 1 << 5; 
	m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0		= 1 << 6; 
	m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1		= 1 << 7; 
			
	m_register->AWG_TRIGGER_CON_BITS.LOOP_BP_LB_MUX			= 1 << 8; 
	m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_0		= 1 << 9; 
	m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_1		= 1 << 10; 
	
	m_register->AWG_TRIGGER_CON_BITS.DAC_MODE				= 1 << 11; 
	m_register->AWG_TRIGGER_CON_BITS.START_ENABLE_TRIGGER 	= 1 << 12; 
	m_register->AWG_TRIGGER_CON_BITS.SW_DO_TRIGGER		 	= 1 << 15; 
}

/**
******************************************************************************

@brief setLfFilter

@param csc::SignalID signalId,CSC::DMD::CSCFilterSelections filter

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV1::setLfFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections filter)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value;	

	csc::UINT32 mask = (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0	|	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1	|	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A2) << 16	;
	
	switch(filter)
	{
	
		case BYPASS:		value = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A2 | mask;
												break;

		case F_1P4_KHZ:	value = mask;
												break;

		case F_5_KHZ:	value = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0 | mask;
												break;
						
		case F_10_KHZ: 	value = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1 | mask;
												break;
						
		case F_25_KHZ:	value = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1 | mask;
												break;
						
 		case F_110_KHZ:	value = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A2 | mask;
												break;

		default			:
							std::ostringstream message;
					
							message << "CSCMultiWaveEightCardGeneratorV1::setLfLowPassFilter: wrong filter!";
						
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
					
							throw e;
						 	break;
	}
	
	// write
	
	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_PMU_CONVERT,value,0.0);	// write value
    LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.waitForTag(reg.getTag(0));
}

/**
 * getLfFilter
 *
 * @param channel 	channel
 * @param filter 	filter
 *
 */

void CSCMultiWaveEightCardGeneratorV1::getLfFilter(csc::UINT32 channel,CSC::DMD::CSCFilterSelections &filter)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizerV1::getLfFilter: Error, get a ADC Channel for a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32 value;
	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	
	m_card->readReg(channelBaseAddress +  m_register->CTRL_REG_PMU_CONVERT,value,0.0);
	
	csc::UINT32 a0 = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0 & value;
	csc::UINT32 a1 = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1 & value;
	csc::UINT32 a2 = m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A2 & value;
	
	
	if(!a2 && !a1 && !a0)		// 000 = 0
	{
		filter = F_1P4_KHZ;
	}
	else if(!a2 && !a1 && a0)	// 001 = 1
	{
		filter = F_5_KHZ;
	}
	else if(!a2 && a1 && !a0)	// 010 = 2
	{
		filter = F_10_KHZ;
	}
	else if(!a2 && a1 && a0)	// 011 = 3 
	{
		filter = F_25_KHZ;
	}
	else if(a2 && !a1 && !a0)	// 100 = 4
	{
		filter = F_110_KHZ;
	}
	else if(a2 && !a1 && a0) 	// 101 = 5 
	{
		filter = BYPASS;
	}
	else
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizerV1::getLfFilter: Error, cant read valid filter from Hardware!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}

/**
******************************************************************************

@brief arm

@param csc::SignalID signalId,bool setIt

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV1::arm(csc::SignalID signalId,bool setIt)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value = m_register->CTRL_REG_INT_DAC_BITS.DAC_ARM;
	
	if(setIt == false)
	{
		value <<= 16;// clear
		m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_INT_DAC,value,0.0); 	// arm
	}
	else
	{
		m_card->writeReg(unitBaseAddress + m_register->MW_TOP_CTRL,m_register->MV_TOP_CTRL_BITS.DAC_CLK_DCM_RESET,0.0); 	     															// reset DAC data logic and DCM 
		m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_INT_DAC,m_register->CTRL_REG_INT_DAC_BITS.RAM_CLK_RESET | m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_RESET,0.0); 			// reset RAM clk and DAC clk 

		m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_INT_DAC,(m_register->CTRL_REG_INT_DAC_BITS.RAM_CLK_RESET | m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_RESET) << 16,0.0);		// reset RAM clk and DAC clk
		m_card->writeReg(unitBaseAddress + m_register->MW_TOP_CTRL,0,0.0); 																													// clear reset DAC data logic and DCM 
		m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_INT_DAC,value,0.0); 	// arm
	}
    LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.waitForTag(reg.getTag(0));
}

/**
******************************************************************************

@brief setHfClock

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV1::setHfClock(csc::SignalID  ,bool )
{
   //fprintf(stderr,"CSCMultiWaveEightGeneratorV1::setHFclock: NOT IMPLEMENTED in this Boardversion\n");
}


/**
******************************************************************************

@brief setLfClock

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV1::setLfClock(csc::SignalID  ,bool )
{
   //fprintf(stderr,"CSCMultiWaveEightGeneratorV1::setLFClock: NOT IMPLEMENTED in this Boardversion\n");
}

/**
 * setCalibrationGain
 *
 * @param signalId 	signalId
 * @param path 		signal path
 * @param value 	gain
 *
 */

void CSCMultiWaveEightCardGeneratorV1::setCalibrationGain(csc::UINT32 signalId, CSC::DMD::CSCSignalPath path,int value)
{
	csc::UINT32 uvalue = value;
	rwCalibration(signalId,path,true,true,true,false,uvalue);
}

/**
 * setCalibrationOffset
 *
 * @param signalId 	signalId
 * @param path 		signal path
 * @param value 	offset
 *
 */

void CSCMultiWaveEightCardGeneratorV1::setCalibrationOffset(csc::UINT32 signalId, CSC::DMD::CSCSignalPath path,int value)
{
	csc::UINT32 uvalue = value;
	rwCalibration(signalId,path,true,false,true,false,uvalue); 
}

/**
 * getCalibrationGain
 *
 * @param signalId 	signalId
 * @param path 		signal path
 * @param value 	gain
 *
 */

void CSCMultiWaveEightCardGeneratorV1::getCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int &value)
{
	csc::UINT32 uvalue;
	rwCalibration(signalId,path,true,true,false,false,uvalue);
	value = uvalue;
}

/**
 * getCalibrationOffset
 *
 * @param signalId 	signalId
 * @param path 		signal path
 * @param value 	offset
 *
 */

void CSCMultiWaveEightCardGeneratorV1::getCalibrationOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int &value)
{
	csc::UINT32 uvalue;
	rwCalibration(signalId,path,true,false,false,false,uvalue);
	value = uvalue;
}        

/**
 * setCalibrationBaseLineGain
 *
 * @param signalId 	signalId
 * @param path 		signal path
 * @param postive	true if plus
 * @param value 	gain
 *
 */

void CSCMultiWaveEightCardGeneratorV1::setCalibrationBaseLineGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int value)
{
	csc::UINT32 uvalue = value;
	rwCalibration(signalId,path,positive,true,true,true,uvalue);
}

/**
 * setCalibrationBaseLineGain
 *
 * @param signalId 	signalId
 * @param path 		signal path
 * @param postive	true if plus
 * @param value 	offset
 *
 */

void CSCMultiWaveEightCardGeneratorV1::setCalibrationBaseLineOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int value)
{
	csc::UINT32 uvalue = value;
	rwCalibration(signalId,path,positive,false,true,true,uvalue);

}

/**
 * getCalibrationBaseLineGain
 *
 * @param signalId 	signalId
 * @param path 		signal path
 * @param postive	true if plus
 * @param value 	gain
 *
 */

void CSCMultiWaveEightCardGeneratorV1::getCalibrationBaseLineGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int &value)
{
	csc::UINT32 uvalue;
	rwCalibration(signalId,path,positive,true,false,true,uvalue);
	value = uvalue;
}

/**
 * getCalibrationBaseLineOffset
 *
 * @param signalId 	signalId
 * @param path 		signal path
 * @param postive	true if plus
 * @param value 	offset
 *
 */

void CSCMultiWaveEightCardGeneratorV1::getCalibrationBaseLineOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int &value)
{
	csc::UINT32 uvalue;
	rwCalibration(signalId,path,positive,false,false,true,uvalue);
	value = uvalue;
}

// fpga fix function

void CSCMultiWaveEightCardGeneratorV1::refresh(csc::UINT32 signalId)
{
	int channel 			= 0;
	csc::UINT32 channelMask	= 0;
	csc::UINT32	v1;

	channelMask = m_card->calculateChannelMask(signalId);
	
	for(;channelMask;channelMask = channelMask >> 1,channel++)		
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
		
			if (!m_card->isChannelDac(channel)) {
				if (!m_card->ignoreMixedChannels()) {
					std::string const msg("CSCMultiWaveEightCardDigitizerV1::refresh: Error, get a ADC Channel for a DAC Command!");
					CSCErrorMultiWaveException exc(msg);
					exc.setFormattedMessage(exc.getFormat(), msg.c_str());
					THROW_FORMAT(exc);
				}
				continue;
			}

			m_card->readReg(channelBaseAddress + m_register->DAC_HF_BASE_P,v1,0.0);
			m_card->writeReg(channelBaseAddress + m_register->DAC_HF_BASE_P,v1,0.0);
			
			m_card->readReg(channelBaseAddress + m_register->DAC_HF_BASE_N,v1,0.0);
			m_card->writeReg(channelBaseAddress + m_register->DAC_HF_BASE_N,v1,0.0);
		
			m_card->readReg(channelBaseAddress + m_register->DAC_LF_BASE_P,v1,0.0);
			m_card->writeReg(channelBaseAddress + m_register->DAC_LF_BASE_P,v1,0.0);
			
			m_card->readReg(channelBaseAddress + m_register->DAC_LF_BASE_N,v1,0.0);
			m_card->writeReg(channelBaseAddress + m_register->DAC_LF_BASE_N,v1,0.0);
		}
	}
}

/**
 * getCalibrationBaseLineOffset
 *
 * @param signalId 	signalId (if store false its a channel)
 * @param path 		signal path
 * @param postive	true if plus
 * @param gain		true if gain / false if force
 * @param store		true if in store mode
 * @param baseline  true if in baseline mode
 * @param value     value to read or write (independent on store bool)
 *
 */

void CSCMultiWaveEightCardGeneratorV1::rwCalibration(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,bool gain,bool store,bool baseLine,csc::UINT32 &value)
{

	int channel 			= 0;
	csc::UINT32 channelMask	= 0;

	if(store == false)	// read by channel
	{
		channel 	= signalId; 	// get channel
		channelMask = 1;			// only one run
	}
	else	// write per channel
	{
		channelMask = m_card->calculateChannelMask(signalId);
	}
	
	for(;channelMask;channelMask = channelMask >> 1,channel++)		
    {
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);

			if (!m_card->isChannelDac(channel)) {
				if (!m_card->ignoreMixedChannels()) {
					std::string const msg("CSCMultiWaveEightCardDigitizerV1::rwCalibration: Error, get a ADC Channel for a DAC Command!");
					CSCErrorMultiWaveException exc(msg);
					exc.setFormattedMessage(exc.getFormat(), msg.c_str());
					THROW_FORMAT(exc);
				}
				continue;
			}

			if(path == LOW_FREQUENCY) // LF
			{
			    generator::lf::range_t		range;
				CSCFilterSelections			filter;
				
				getLfRange(channel,range);
				getLfFilter(channel,filter);
				
				unsigned int rangePosition  = 0;
				unsigned int filterPosition = 0;
				
				switch(range)
				{
					case generator::lf::R_1P25V	: rangePosition = 0;	break;
					case generator::lf::R_2P5V	: rangePosition = 1;	break;
					case generator::lf::R_5V	: rangePosition = 2;	break;
					case generator::lf::R_10V	: rangePosition = 3;	break;
					
					default						: 	std::ostringstream message;
								
													message << "CSCMultiWaveEightCardGeneratorV1::rwCalibration: Error unkonwn Range set!";
									
													CSCErrorMultiWaveException e(message.str());
													e.setFormattedMessage(e.getFormat(), message.str().c_str());
								
													throw e;
				}
				
				switch(filter)
				{
					
					case F_1P4_KHZ: filterPosition = 0; break;
					case F_5_KHZ	: filterPosition = 1; break;
					case F_10_KHZ	: filterPosition = 2; break;
					case F_25_KHZ	: filterPosition = 3; break;	
					case F_110_KHZ: filterPosition = 4; break;
					case BYPASS		: filterPosition = 5; break;
					
					default						: 	std::ostringstream message;
								
													message << "CSCMultiWaveEightCardGeneratorV1::rwCalibration: Error unkonwn Filter set!";
																	
													CSCErrorMultiWaveException e(message.str());
													e.setFormattedMessage(e.getFormat(), message.str().c_str());
																
													throw e;
				}
				
				if(gain == true) 				// GAIN
				{
					if(baseLine == true)		// BASELINE GAIN
					{
						if(positive == true)	// BASELINE GAIN P
						{
							if(store == true)	// BASELINE GAIN P WRITE
							{
								m_card->writeReg(channelBaseAddress + m_register->DAC_LF_BASE_P_GAIN,value,0.0);
							}
							else				// BASELINE GAIN P READ
							{
								m_card->readReg(channelBaseAddress + m_register->DAC_LF_BASE_P_GAIN,value,0.0);
							}	
						}
						else					// BASELINE GAIN N
						{
							if(store == true)	// BASELINE GAIN N WRITE
							{
								m_card->writeReg(channelBaseAddress + m_register->DAC_LF_BASE_N_GAIN,value,0.0);
							}
							else				// BASELINE GAIN N READ
							{
								m_card->readReg(channelBaseAddress + m_register->DAC_LF_BASE_N_GAIN,value,0.0);
							}
						}
					}
					else						// CAL GAIN
					{
						if(store == true)		// CAL GAIN WRITE
						{
							m_card->writeReg(channelBaseAddress + m_register->DAC_LF_CAL_GAIN_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
						}
						else					// CAL GAIN READ
						{
							m_card->readReg(channelBaseAddress + m_register->DAC_LF_CAL_GAIN_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
						}
					}
				}								// OFFSET
				else
				{
					if(baseLine == true)		// BASELINE OFFSET
					{               
						if(positive == true)	// BASELINE OFFSET P
						{
							if(store == true)	// BASELINE OFFSET P WRITE
							{
								m_card->writeReg(channelBaseAddress + m_register->DAC_LF_BASE_P_OFFSET_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
							}
							else				// BASELINE OFFSET P READ
							{
								m_card->readReg(channelBaseAddress + m_register->DAC_LF_BASE_P_OFFSET_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
							}	
						}
						else					// BASELINE OFFSET N
						{
							if(store == true)	// BASELINE OFFSET N WRITE
							{
								m_card->writeReg(channelBaseAddress + m_register->DAC_LF_BASE_N_OFFSET_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
							}
							else				// BASELINE OFFSET N READ
							{
								m_card->readReg(channelBaseAddress + m_register->DAC_LF_BASE_N_OFFSET_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
							}
						}
					}
					else						// CAL OFFSET (not used)	
					{
					}
				}

			}
			else 	// HF
			{
			    generator::hf::range_t		range;
				CSCFilterSelections			filter;
				
				getHfRange(channel,range);
				getHfFilter(channel,filter);
				
				unsigned int rangePosition  = 0;
				unsigned int filterPosition = 0;
	  
				switch(range)
				{
					case generator::hf::R_0P5V: rangePosition = 0;	break;
					case generator::hf::R_2V	: rangePosition = 1;	break;
					case generator::hf::R_1V	: rangePosition = 2;	break;
					case generator::hf::R_3P4V: rangePosition = 3;	break;
					
					default						: 	std::ostringstream message;

													message << "CSCMultiWaveEightCardGeneratorV1::rwCalibration: Error unkonwn Range set!";
									
													CSCErrorMultiWaveException e(message.str());
													e.setFormattedMessage(e.getFormat(), message.str().c_str());
								
													throw e;
				}
				
				switch(filter)
				{
					case F_1P2_MHZ: filterPosition = 0; break;
					case F_12_MHZ	: filterPosition = 1; break;
					case F_50_MHZ	: filterPosition = 2; break;
					case BYPASS		: filterPosition = 3; break;
					
					default						: 	std::ostringstream message;

													message << "CSCMultiWaveEightCardGeneratorV1::rwCalibration: Error unkonwn Filter set!";
																	
													CSCErrorMultiWaveException e(message.str());
													e.setFormattedMessage(e.getFormat(), message.str().c_str());
																
													throw e;
				}
				
				if(gain == true)
				{
					if(baseLine == true)		// BASELINE GAIN
					{
						if(positive == true)	// BASELINE GAIN P
						{
							if(store == true)	// BASELINE GAIN P WRITE
							{
								m_card->writeReg(channelBaseAddress + m_register->DAC_HF_BASE_P_GAIN,value,0.0);
							}
							else				// BASELINE GAIN P READ
							{
								m_card->readReg(channelBaseAddress + m_register->DAC_HF_BASE_P_GAIN,value,0.0);
							}	
						}
						else					// BASELINE GAIN N
						{
							if(store == true)	// BASELINE GAIN N WRITE
							{
								m_card->writeReg(channelBaseAddress + m_register->DAC_HF_BASE_N_GAIN,value,0.0);
							}
							else				// BASELINE GAIN N READ
							{
								m_card->readReg(channelBaseAddress + m_register->DAC_HF_BASE_N_GAIN,value,0.0);
							}
						}
					}
					else					// CAL GAIN
					{
						if(store == true)	// CAL GAIN WRITE
						{
							m_card->writeReg(channelBaseAddress + m_register->DAC_HF_CAL_GAIN_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
						}
						else				// CAL GAIN READ
						{
							m_card->readReg(channelBaseAddress + m_register->DAC_HF_CAL_GAIN_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
						}
						
					}
				}								// OFFSET
				else
				{
					if(baseLine == true)		// BASELINE OFFSET
					{
						if(positive == true)	// BASELINE OFFSET P
						{
							if(store == true)	// BASELINE OFFSET P WRITE
							{
								m_card->writeReg(channelBaseAddress + m_register->DAC_HF_BASE_P_OFFSET_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
							}
							else				// BASELINE OFFSET P READ
							{
								m_card->readReg(channelBaseAddress + m_register->DAC_HF_BASE_P_OFFSET_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
							}	
						}
						else					// BASELINE OFFSET N
						{
							if(store == true)	// BASELINE OFFSET N WRITE
							{
								m_card->writeReg(channelBaseAddress + m_register->DAC_HF_BASE_N_OFFSET_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
							}
							else				// BASELINE OFFSET N READ
							{
								m_card->readReg(channelBaseAddress + m_register->DAC_HF_BASE_N_OFFSET_R_XX_F_XX[rangePosition][filterPosition],value,0.0);
							}
						}
					}
					else						// CAL OFFSET (not used)	
					{
					}
				}
			}
		}
	}
}
