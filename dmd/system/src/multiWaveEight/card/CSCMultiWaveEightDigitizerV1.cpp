#include "CSCMultiWaveEightDigitizerV1.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

#include "testerbus/hwaccess/HWContext.h"       // HWContext

using namespace multiwave;
using namespace multiwave::digitizer;
using namespace CSC::DMD;

/**
******************************************************************************

@brief CSCMultiWaveEightCardDigitizerV1

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizerV1::CSCMultiWaveEightCardDigitizerV1(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardDigitizer(p)
{
	MW_LOG << "CSCMultiWaveEightCardDigitizerV1::CSCMultiWaveEightCardDigitizerV1" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDigitizerV1

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizerV1::~CSCMultiWaveEightCardDigitizerV1()
{
	MW_LOG << "CSCMultiWaveEightCardDigitizerV1::~CSCMultiWaveEightCardDigitizerV1" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizerV1::initRegister()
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
	m_register->ADC_CTRL_BITS.DRDY_LF_ENA		= 1<<6;
	m_register->ADC_CTRL_BITS.COMP1_SEL			= 1<<7;
	m_register->ADC_CTRL_BITS.COMP2_SEL			= 1<<8;
	
	m_register->HF_PATH_RELAYS					= 0x208;

	m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1		= 1<<0;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2		= 1<<1;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_1M2	= 1<<2;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_12M	= 1<<3;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_FILTER_50M	= 1<<4;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_BYPASS		= 1<<5;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN3		= 1<<6;
	m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4		= 1<<7;
	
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
	
	m_register->CTRL_REG_ADC	= 0x1e4;
	
	m_register->CTRL_REG_ADC_BITS.ADC_DDS_SEL			= 1<<0;
	m_register->CTRL_REG_ADC_BITS.ADC_GND_S_SEL			= 1<<1;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF_A0		= 1<<2;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF_A1		= 1<<3;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0		= 1<<4;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1		= 1<<5;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A2		= 1<<6;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_GND_SEL		= 1<<7;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_INPUT_SEL		= 1<<8;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A0		= 1<<9;
	m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A1		= 1<<10;
	m_register->CTRL_REG_ADC_BITS.ADC_HF_SHDN			= 1<<11;
	m_register->CTRL_REG_ADC_BITS.GIGA_SAMPLER_CLK_SEL	= 1<<12;
	m_register->CTRL_REG_ADC_BITS.DAC_LF_FS_LINK_P		= 1<<13;
	m_register->CTRL_REG_ADC_BITS.DAC_LF_FS_LINK_N		= 1<<14;
	
	((multiwave::extended::validRegister*)m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF)->forbid();		// only v 0
	((multiwave::extended::validRegister*)m_register->CTRL_REG_ADC_BITS.ADC_LF_PD)->forbid();		// only v 0
	((multiwave::extended::validRegister*)m_register->CTRL_REG_ADC_BITS.ADC_RAM_ZZ)->forbid();		// only v 0
        
    m_register->MEAS_ADC_PAR_CLK						= 0x388;
	m_register->MEAS_ADC_CLK 							= 0x380;
	
	m_register->AD7760_RESET_REG					= 0x418;
	
	m_register->AD7760_RESET_REG_BITS.RESET 		= 1<<0;
	m_register->AD7760_RESET_REG_BITS.SYNC			= 1<<1;
	
	// cal
	
	for(unsigned int m = 0;m < m_register->mc_adcCalModeCount;m++)					// m = mode 	(2)
	{	
		for(unsigned int i = 0;i < m_register->mc_adcCalLfRangeCount;i++)  		// i = range    (4)
		{
			for(unsigned int j = 0;j < m_register->mc_adcCalLfFilterCount;j++)		// j = filter   (8)
			{                                                                   
				m_register->ADC_LF_CAL_GAIN_R_XX_F_XX[i][j][m] 		=	0x800 + (i * 0x8) + (j * 0x20) + (m * 0x4); 
				m_register->ADC_LF_CAL_OFFSET_R_XX_F_XX[i][j][m]	=   0x900 + (i * 0x8) + (j * 0x20) + (m * 0x4); 
			}
		}
		
		for(unsigned int i = 0;i < m_register->mc_adcCalHfRangeCount;i++)  		// i = range 	(4)
		{
			
			for(unsigned int j = 0;j < m_register->mc_adcCalHfFilterCount;j++)		// j = filter	(4)
			{	
				m_register->ADC_HF_CAL_GAIN_R_XX_F_XX[i][j][m]		=	0xA00 	+ (i * 0x8) + (j * 0x20) + (m * 0x4); 
				m_register->ADC_HF_CAL_OFFSET_R_XX_F_XX[i][j][m]	=	0xA80 	+ (i * 0x8) + (j * 0x20) + (m * 0x4); 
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
	
	m_register->ADC_DATA_MIN_BITS.COMP_LINE_0	= 1 << 31;	
	m_register->ADC_DATA_MIN_BITS.COMP_LINE_1	= 1 << 30;	
	m_register->ADC_DATA_MIN_BITS.COMP_LINE_2	= 1 << 29;	
	m_register->ADC_DATA_MIN_BITS.COMP_LINE_3	= 1 << 28;	
	m_register->ADC_DATA_MIN_BITS.COMP_1_HYST	= 1 << 27;	
	m_register->ADC_DATA_MIN_BITS.COMP_2_HYST	= 1 << 26;	
	
	// adc trigger mux mux mux ...
	
	m_register->ADC_TRIGGER_CON = 0x70;
	
	m_register->ADC_TRIGGER_CON_BITS.START_BP_LB_MUX		= 1 << 0; 
	m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_0		= 1 << 1; 
	m_register->ADC_TRIGGER_CON_BITS.START_MODE_MUX_1		= 1 << 2; 
	m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_0		= 1 << 3; 
	m_register->ADC_TRIGGER_CON_BITS.START_EDGE_MUX_1		= 1 << 4; 
			
	m_register->ADC_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX		= 1 << 5; 
	m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0		= 1 << 6; 
	m_register->ADC_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1		= 1 << 7; 
		
	m_register->ADC_TRIGGER_CON_BITS.ADC_MODE				= 1 << 11; 
	m_register->ADC_TRIGGER_CON_BITS.START_ENABLE_TRIGGER 	= 1 << 12;
	m_register->ADC_TRIGGER_CON_BITS.SW_DO_TRIGGER		 	= 1 << 15; 
}

/**
 * getLfRangeMode
 *
 * @param channel	channel 
 * @param mode		mode
 *
 */

void CSCMultiWaveEightCardDigitizerV1::getLfRangeMode(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		std::ostringstream message;
							
		message << "CSCMultiWaveEightCardDigitizerV1::getLfRangeMode: Error, get a DAC Channel for a ADC Command!";
																						
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());
																					
		throw e;
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress + m_register->CTRL_REG_ADC,value,0.0);

	if(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF_A0)
	{
		mode = CSC::DMD::SINGLE_ENDED;
	}
	else
	{
		mode = CSC::DMD::DIFFERENTIAL;
	}
}

/**
******************************************************************************

@brief setLfRange

@param csc::SignalID signalId,multiwave::digitizer::lf::range_t range

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDigitizerV1::setLfRange(csc::SignalID signalId,double range, CSC::DMD::CSCChannelConfiguration mode)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	
	bool isOk;
	lf::range_t lfRange = lfVoltageToEnum(range,&isOk);
	
	if (!isOk) {
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveEightCardDigitizerV1::setLfRange() - invalid Range");
		exc.setFormattedMessage(exc.getFormat(), range, 0.0, 10.0);
		THROW_FORMAT(exc);
	}
	
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value;
	
	
	csc::UINT32 mask =  (m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A1 | m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A0 | 
							m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF_A0 | m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF_A1) << 16;
	
			
	switch(lfRange)
	{
		case	digitizer::lf::R_10V	:	value = mask;							break;
		case	digitizer::lf::R_5V		:	value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A0;	break;
		case	digitizer::lf::R_2P5V	:	value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A1;	break;
		case	digitizer::lf::R_1P25V	:	value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A1 | m_register->CTRL_REG_ADC_BITS.ADC_LF_RANGE_A0;	break;
		
		default			: 
							std::ostringstream message;
												
							message << "CSCMultiWaveEightCardDigitizerV1::setLfRange: wrong range!";
																											
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
																										
							throw e;
							break; 
	}
	
	switch( mode )
	{
		case CSC::DMD::SINGLE_ENDED   : value = value |m_register->CTRL_REG_ADC_BITS.ADC_LF_DIFF_A0; break;
		case CSC::DMD::DIFFERENTIAL   : value = value;                                               break;
	
		default			:	std::ostringstream message;
												
							message << "CSCMultiWaveEightCardDigitizerV1::setLfRange: wrong mode!";
																																
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
																															
							throw e;
							break; 
	}
		
	
	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_ADC,value,0.0);	// write value	
}

/**
 * setHfRange
 *
 * @param signalId 	signalId
 * @param range		range
 * @param mode		mode
 *
 */

void CSCMultiWaveEightCardDigitizerV1::setHfRange(csc::SignalID signalId,double range  ,CSC::DMD::CSCChannelConfiguration mode)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
	 	return;	
	} 
	 
	bool isOk; 
	hf::range_t hfRange = hfVoltageToEnum(range,&isOk);
	 
	if (!isOk) {
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveEightCardDigitizerV1::setHfRange() - invalid Range");
		exc.setFormattedMessage(exc.getFormat(), range, 0.0, 3.0);
		THROW_FORMAT(exc);
	}
	
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value;
	
	switch(hfRange)         // FX
	{
		case digitizer::hf::R_0P5V 	:  value =  ( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1     )|
															( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2<<16 )|
															( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4     ); break;
															
		case digitizer::hf::R_1V 	:  value =  ( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1     )|
															( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2<<16 )|
															( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4<<16 ); break;
															
		case digitizer::hf::R_3P33V 	:  value =  ( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1<<16 )|
															( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2     )|
															( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4<<16 ); break;
															
		default			: 	
							std::ostringstream message;
																	
							message << "CSCMultiWaveEightCardDigitizerV1::setHfRange: wrong range!";
																																					
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
																																				
							throw e;
							break;
		
	}
        
 	switch(mode)            // FX
	{
		case CSC::DMD::DIFFERENTIAL   :  value |=   m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN3  ; break;
		
		case CSC::DMD::SINGLE_ENDED     :  value |=   m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN3<<16  ; break;
					
		default			: 	
							std::ostringstream message;
																	
							message << "CSCMultiWaveEightCardDigitizerV1::setHfRange: wrong mode!";
																																					
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
																																				
							throw e;
							break;
							
	}
 
	m_card->writeReg(unitBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);	// write value
}

/**
 * getHfRangeMode
 *
 * @param channel 	channel
 * @param mode		mode
 *
 */

void CSCMultiWaveEightCardDigitizerV1::getHfRangeMode(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizerV1::getHfRangeMode: Error, get a DAC Channel for a ADC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);

	if(value & m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN3)
	{
		mode = CSC::DMD::DIFFERENTIAL;
	}
	else
	{
		mode = CSC::DMD::SINGLE_ENDED;
	}
}

/**
 * getHfRange
 *
 * @param channel 	channel
 * @param range		range
 *
 */

void CSCMultiWaveEightCardDigitizerV1::getHfRange(csc::UINT32 channel,multiwave::digitizer::hf::range_t &hfRange)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizerV1::getHfRange: Error, get a DAC Channel for a ADC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);	// read value
	
	// only gain1 gain2 gain4 check
	
	
	csc::UINT32 rangeMask =		(	m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1 |
								 	m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2 |
									m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4 ) ;
				 
	
	if((value & rangeMask) == (m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1 | m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4)) //  g1 + g4 set
	{
		hfRange = digitizer::hf::R_0P5V;
	}
	else if((value & rangeMask) == (m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1)) // g1 set
	{
	    hfRange = digitizer::hf::R_1V;
	}	
	else if((value & rangeMask) == (m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2)) // g2 set
	{
	    hfRange = digitizer::hf::R_3P33V;
	}
}

/**
******************************************************************************

@brief getHfRange

@param csc::SignalID signalId,double &range

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDigitizerV1::getHfRange(csc::UINT32 channel,double &range)
{
	hf::range_t hfRange;
	
	getHfRange(channel,hfRange);
	range = hfEnumToVoltage( hfRange );
}

/**
******************************************************************************

@brief clockPath

@param csc::SignalID signalId,CSC::DMD::CSCSignalPath path, bool isReset = false

@return

*****************************************************************************/
void CSCMultiWaveEightCardDigitizerV1::clockPath(csc::SignalID signalId, CSC::DMD::CSCSignalPath path, bool isReset)
{
  if (!m_card->setActiveAdcGroup(signalId, this))	// check and do nothig if no channel for this board is selected
    return;

  csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
  csc::UINT32 adcSetup = 0;

  if (isReset)
    adcSetup = (m_register->ADC_CTRL_BITS.ADC_CLK_SEL | m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL |
                m_register->ADC_CTRL_BITS.ADC_ARM | m_register->ADC_CTRL_BITS.SAMPLE_CNT_ENA |
                m_register->ADC_CTRL_BITS.DRDY_LF_ENA) << 16;
  else {
    csc::UINT32 clockSwitch = 0;
    if(path ==  LOW_FREQUENCY) {
      clockSwitch |= m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA << 16;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_CLK_SEL << 16;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL;
      adcSetup |= m_register->ADC_CTRL_BITS.DRDY_LF_ENA; // FX fuer DRDY_LF_ENA
    }
    else {
      clockSwitch |= m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_CLK_SEL;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL << 16;
      adcSetup |= m_register->ADC_CTRL_BITS.DRDY_LF_ENA << 16; // FX fuer !DRDY_LF_ENA
    }
    m_card->writeReg(unitBaseAddress + m_register->CLK_SWITCHES, clockSwitch, 0.0); // set clock
  }

  m_card->writeReg(unitBaseAddress + m_register->ADC_CTRL, adcSetup, 0.0); // setup
  LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
  reg.waitForTag(reg.getTag(0));
}

/**
 * arm acp for given path
 *
 * @param signalId 	signalId
 * @param path		filter
 *
 */
	
void CSCMultiWaveEightCardDigitizerV1::arm(csc::SignalID signalId,CSC::DMD::CSCSignalPath path)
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
 * setLfLowPassFilter
 *
 * @param signalId 	signalId
 * @param filter	filter
 *
 */

void CSCMultiWaveEightCardDigitizerV1::setLfLowPassFilter(csc::SignalID signalId, CSC::DMD::CSCFilterSelections filter)
{
	 if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	 {
	 	return;	
	 } 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
		
	csc::UINT32 value;	
	const csc::UINT32 mask = ( m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0 | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1 | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A2 ) << 16;
	
	switch(filter)
	{
		case	BYPASS		: value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A2; 												 break;
		case    F_25_KHZ	: value = mask;	                                                                                                 break;
		case    F_100_KHZ	: value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0;												break;
		case	F_250_KHZ	: value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1;                                                 break;
		case    NOTCH		: value = mask | m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0| m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1; break;
		
		default			:
							std::ostringstream message;
					
							message << "CSCMultiWaveEightCardDigitizerV1::setLfLowPassFilter: Error, wrong filter!";
						
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
					
							throw e;
						 	break; 
	}
	
	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_ADC,value,0.0);	// write value	
}

/**
 * getLfLowPassFilter
 *
 * @param channel 	channel
 * @param filter	retrun filter
 *
 */

void CSCMultiWaveEightCardDigitizerV1::getLfLowPassFilter(csc::UINT32 channel, CSC::DMD::CSCFilterSelections &filter)
{
	if(m_card->isChannelAdc(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizerV1::getLfLowPassFilter: Error, get a DAC Channel for a ADC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress + m_register->CTRL_REG_ADC,value,0.0);
	
	if( !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1) && !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0) && (value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A2))
	{
		filter = BYPASS;
	}
	else if( !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1) && !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0) && !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A2))
	{
		filter = F_25_KHZ;
	}
	else if( !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1) && (value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0) && !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A2))
	{
		filter = F_100_KHZ;
	}
	else if( (value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1) && !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0) && !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A2))
	{
		filter = F_250_KHZ;
	}
	else if( (value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A1) && (value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A0) && !(value & m_register->CTRL_REG_ADC_BITS.ADC_LF_FILTER_A2))
	{
		filter = NOTCH;
	}
}

/**
 * setCalibrationGain
 *
 * @param signalId 	signalid
 * @param path		signal path
 * @param value		value to write
 *
 */

void CSCMultiWaveEightCardDigitizerV1::setCalibrationGain(csc::UINT32 signalId,CSCSignalPath path,int value)
{
	csc::UINT32 uvalue = value;
	rwCalibration(signalId,path,true,true,uvalue);
}

/**
 * setCalibrationOffset
 *
 * @param signalId 	signalid
 * @param path		signal path
 * @param value		value to write
 *
 */

void CSCMultiWaveEightCardDigitizerV1::setCalibrationOffset(csc::UINT32 signalId,CSCSignalPath path,int value)
{
	csc::UINT32 uvalue = value;
	rwCalibration(signalId,path,false,true,uvalue);
}

/**
 * getCalibrationGain
 *
 * @param signalId 	signalid
 * @param path		signal path
 * @param value		value to read
 *
 */

void CSCMultiWaveEightCardDigitizerV1::getCalibrationGain(csc::UINT32 signalId,CSCSignalPath path,int &value)
{
	csc::UINT32 uvalue;
	rwCalibration(signalId,path,true,false,uvalue);
	
	value = uvalue;
}

/**
 * getCalibrationOffset
 *
 * @param signalId 	signalid
 * @param path		signal path
 * @param value		value to read
 *
 */

void CSCMultiWaveEightCardDigitizerV1::getCalibrationOffset(csc::UINT32 signalId,CSCSignalPath path,int &value)
{
	csc::UINT32 uvalue;
	rwCalibration(signalId,path,false,false,uvalue);
	
	value = uvalue;
}
 
/**
 * read or write calibration for acp
 *
 * @param signalId 	if store is true this is the signal id if store is false this is the channel
 * @param path		signal path
 * @param gain		true if gain/ false if force
 * @param store		if true this is a store operation
 * @param value		value to read or write
 *
 */
 
void CSCMultiWaveEightCardDigitizerV1::rwCalibration(csc::UINT32 signalId,CSCSignalPath path,bool gain,bool store,csc::UINT32 &value)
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

			if (!m_card->isChannelAdc(channel)) {
				if (!m_card->ignoreMixedChannels()) {
					std::ostringstream msg;
					msg << "CSCMultiWaveEightCardDigitizerV1::setCalibration: Error, get a DAC Channel for a ADC Command!";

					CSCErrorMultiWaveException exc(msg.str());
					exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
					THROW_FORMAT(exc);
				}
				continue;
			}
			
			if(path == LOW_FREQUENCY)
			{
				digitizer::lf::range_t				range;
				CSCFilterSelections					filter;
				CSC::DMD::CSCChannelConfiguration 	mode;
				
			    getLfRange(channel,range);
				
				getLfLowPassFilter(channel,filter);
				getLfRangeMode(channel,mode);
				
				unsigned int filterPosition = 0;
				unsigned int rangePosition  = 0;
				unsigned int modePosition	 = (mode==CSC::DMD::SINGLE_ENDED)?0:1;
				
				switch(filter)
				{
					case    F_25_KHZ	:	filterPosition = 0; break;
					case    F_100_KHZ	:	filterPosition = 1; break;
					case	F_250_KHZ	:	filterPosition = 2; break;
					case    NOTCH		:	filterPosition = 3; break;
					case	BYPASS		:	filterPosition = 4; break;
					
					default					:	
												std::ostringstream message;
												
												message << "CSCMultiWaveEightCardDigitizerV1::setCalibration: Error, wrong filter!";
													
												CSCErrorMultiWaveException e(message.str());
												e.setFormattedMessage(e.getFormat(), message.str().c_str());
												
												throw e;
						  						break; 
				}
				
				switch(range)
				{ 
					case    digitizer::lf::R_10V	:	rangePosition = 0; break;
					case    digitizer::lf::R_5V		:	rangePosition = 1; break;
					case    digitizer::lf::R_2P5V	:	rangePosition = 2; break;
					case    digitizer::lf::R_1P25V	:	rangePosition = 3; break;

					default					:	
												std::ostringstream message;
																			
												message << "CSCMultiWaveEightCardDigitizerV1::setCalibration: Error, wrong Range!";
																				
												CSCErrorMultiWaveException e(message.str());
												e.setFormattedMessage(e.getFormat(), message.str().c_str());
																			
												throw e;
						  						break; 
				}	
				
				if(gain == true)
				{
					if(store == true)
					{
						m_card->writeReg(channelBaseAddress + m_register->ADC_LF_CAL_GAIN_R_XX_F_XX[rangePosition][filterPosition][modePosition],value,0.0);
					}
					else
					{
						m_card->readReg(channelBaseAddress + m_register->ADC_LF_CAL_GAIN_R_XX_F_XX[rangePosition][filterPosition][modePosition],value,0.0);
					}
				}
				else
				{
					if(store == true)
					{
						m_card->writeReg(channelBaseAddress + m_register->ADC_LF_CAL_OFFSET_R_XX_F_XX[rangePosition][filterPosition][modePosition],value,0.0);
					}
					else
					{
						m_card->readReg(channelBaseAddress + m_register->ADC_LF_CAL_OFFSET_R_XX_F_XX[rangePosition][filterPosition][modePosition],value,0.0);
					}
				}
			}
			else
			{
				digitizer::hf::range_t 		range;
				CSCFilterSelections			filter;
				CSC::DMD::CSCChannelConfiguration 	mode;

				getHfRange(channel,range);
								
				getHfLowPassFilter(channel,filter);
				getHfRangeMode(channel,mode);
				
				unsigned int filterPosition = 0;
				unsigned int rangePosition  = 0;
				unsigned int modePosition = (mode==CSC::DMD::SINGLE_ENDED)?0:1;
				
			    switch(filter)
				{
					case    F_1P2_MHZ		:	filterPosition = 0; break;
					case    F_12_MHZ		:   filterPosition = 1; break;
					case    F_50_MHZ		:   filterPosition = 2; break;
					case    BYPASS			:   filterPosition = 3; break;
					
					default					:	
												std::ostringstream message;
																										
												message << "CSCMultiWaveEightCardDigitizerV1::setCalibration: Error, wrong Filter!";
																											
												CSCErrorMultiWaveException e(message.str());
												e.setFormattedMessage(e.getFormat(), message.str().c_str());
																										
												throw e;
						  						break; 
				}

				switch(range)
				{ 
					case    digitizer::hf::R_0P5V:	rangePosition = 3; break;
					case    digitizer::hf::R_1V:	rangePosition = 2; break;
					case    digitizer::hf::R_3P33V:	rangePosition = 1; break;     // 0 ist not used in this version
					

					default					:	
												std::ostringstream message;
																																	
												message << "CSCMultiWaveEightCardDigitizerV1::setCalibration: Error, wrong Range!";
																																		
												CSCErrorMultiWaveException e(message.str());
												e.setFormattedMessage(e.getFormat(), message.str().c_str());
																																	
												throw e;
						  						break; 
				}
				
				if(gain == true)
				{
					if(store == true)
					{
						m_card->writeReg(channelBaseAddress + m_register->ADC_HF_CAL_GAIN_R_XX_F_XX[rangePosition][filterPosition][modePosition],value,0.0);
					}
					else
					{
						m_card->readReg(channelBaseAddress + m_register->ADC_HF_CAL_GAIN_R_XX_F_XX[rangePosition][filterPosition][modePosition],value,0.0);
					}
				}
				else
				{
					if(store == true)
					{
						m_card->writeReg(channelBaseAddress + m_register->ADC_HF_CAL_OFFSET_R_XX_F_XX[rangePosition][filterPosition][modePosition],value,0.0);
					}
					else
					{
						m_card->readReg(channelBaseAddress + m_register->ADC_HF_CAL_OFFSET_R_XX_F_XX[rangePosition][filterPosition][modePosition],value,0.0);
					}
				}
			}
		}
	}	
}
