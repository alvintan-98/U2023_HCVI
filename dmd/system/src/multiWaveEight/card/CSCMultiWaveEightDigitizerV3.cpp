#include "CSCMultiWaveEightDigitizerV3.h"
#include "system/include/API/CSCMultiWaveArbitrary.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

#include "testerbus/hwaccess/HWContext.h"       // HWContext

//#define MW_DEBUG_TIME
#ifdef MW_DEBUG_TIME
#include "cosmlib/time/CpuTickTime.h"
#endif

using namespace CSC::DMD;
using namespace multiwave::digitizer;
using namespace multiwave;

namespace {
	double const RangeUser0V      = 0.0;
	double const RangeHfUser0p5V  = 0.5 , RangeHfHw0p5V  = 0.5137;
	double const RangeHfUser1V    = 1.0 , RangeHfHw1V    = 1.015;
	double const RangeHfUser3p33V = 3.33, RangeHfHw3p33V = 3.384;
	double const RangeLfUser1p25V = 1.25, RangeLfHw1p25V = 1.5234;
	double const RangeLfUser2p5V  = 2.5 , RangeLfHw2p5V  = 3.0459;
	double const RangeLfUser5V    = 5.0 , RangeLfHw5V    = 6.0974;
	double const RangeLfUser10V   =10.0 , RangeLfHw10V   = 12.336;
}

/**
******************************************************************************

@brief CSCMultiWaveEightCardDigitizerV3

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizerV3::CSCMultiWaveEightCardDigitizerV3(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardDigitizerV2(p)
{
	MW_LOG << "CSCMultiWaveEightCardDigitizerV3::CSCMultiWaveEightCardDigitizerV3" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDigitizerV3

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizerV3::~CSCMultiWaveEightCardDigitizerV3()
{
	MW_LOG << "CSCMultiWaveEightCardDigitizerV3::~CSCMultiWaveEightCardDigitizerV3" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizerV3::initRegister()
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
	m_register->OSR_FILTER2_BITS.CDIV_LA		= 1 << 5;

	m_register->OSR_FILTER_R1               = 0x404;
	m_register->OSR_FILTER_R2               = 0x408;

	m_register->ADC_ACTUAL_SAMPLE_COUNT = 0x590;
    m_register->ADC_SEGMENT_COUNT       = 0x598;
	m_register->ADC_CTRL				= 0x580;

	m_register->ADC_CTRL_BITS.ADC_CLK_SEL		= 1<<1;
	m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL		= 1<<2;
	m_register->ADC_CTRL_BITS.ADC_ARM		= 1<<3;
	m_register->ADC_CTRL_BITS.SAMPLE_CNT_ENA	= 1<<4;
	m_register->ADC_CTRL_BITS.WRITE_TO_RAM		= 1<<5;
	m_register->ADC_CTRL_BITS.DRDY_LF_ENA		= 1<<6;
    m_register->ADC_CTRL_BITS.COMP1_SEL			= 1<<7;
	m_register->ADC_CTRL_BITS.COMP2_SEL			= 1<<8;
	
	m_register->HF_PATH_RELAYS			= 0x208;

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
				m_register->ADC_LF_CAL_OFFSET_R_XX_F_XX[i][j][m]	=   	0x900 + (i * 0x8) + (j * 0x20) + (m * 0x4);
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
	
	m_register->ADC_DATA_MIN		= 0x548; // deprecated
	m_register->ADC_DATA_MAX		= 0x54c; // deprecated
	
	m_register->ADC_COMP1_LOW		= 0x550;
	m_register->ADC_COMP1_HIGH		= 0x554;
	
	m_register->ADC_COMP2_LOW		= 0x558;
	m_register->ADC_COMP2_HIGH		= 0x55c;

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
 * setHfRange
 *
 * @param signalId 									signalId
 * @param multiwave::digitizer::hf::range_t 		range
 * @param CSC::DMD::CSCChannelConfiguration 		mode
 *
 */

void CSCMultiWaveEightCardDigitizerV3::setHfRange(csc::SignalID signalId,double range  ,CSC::DMD::CSCChannelConfiguration mode)
{

	if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	bool isOk; 
	hf::range_t hfRange = hfVoltageToEnum(range,&isOk);
	 
	if (!isOk) {
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveEightCardDigitizerV3::setHfRange() - invalid Range");
		exc.setFormattedMessage(exc.getFormat(), range, RangeUser0V, RangeHfUser3p33V);
		THROW_FORMAT(exc);
	}
	
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value=0;

	value =	(	( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1     )|
				( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2     )|
				( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN3     )|
				( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4     ))	<<16;
				
				
				
	switch(hfRange)            // FX
	{
		case digitizer::hf::R_0P5V 	:  	if( mode == CSC::DMD::DIFFERENTIAL )
										{
											value |= ( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2     );
										}
															else if( mode == CSC::DMD::SINGLE_ENDED )
										{
											value |= ( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1     );
										} 
										else
										{
											std::ostringstream message;
			
											message << "CSCMultiWaveEightCardDigitizerV3::setHfRange: wrong range!";
				
											CSCErrorMultiWaveException e(message.str());
											e.setFormattedMessage(e.getFormat(), message.str().c_str());
			
											throw e;
										}
														
														break;
		
		case digitizer::hf::R_1V 	:	 if( mode == CSC::DMD::DIFFERENTIAL )
										{
											value |= ( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4     );
										}
															else if( mode == CSC::DMD::SINGLE_ENDED )
										{
											value |= ( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2     );
				
										} 
										else
										{
											std::ostringstream message;
			
											message << "CSCMultiWaveEightCardDigitizerV3::setHfRange: wrong range!";
				
											CSCErrorMultiWaveException e(message.str());
											e.setFormattedMessage(e.getFormat(), message.str().c_str());
			
											throw e;
										}
											
										break;

		case digitizer::hf::R_3P33V:
			if (mode == CSC::DMD::DIFFERENTIAL)
										{
											value |= ( m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN3     );
										}
										else if( mode == CSC::DMD::SINGLE_ENDED )
										{
			
										} 
										else
										{
											std::ostringstream message;
			
											message << "CSCMultiWaveEightCardDigitizerV3::setHfRange: wrong range!";
				
											CSCErrorMultiWaveException e(message.str());
											e.setFormattedMessage(e.getFormat(), message.str().c_str());
			
											throw e;
										}
														
														break;
		default			: 	
							std::ostringstream message;
							
							message << "CSCMultiWaveEightCardDigitizerV3::setHfRange: wrong range!";
								
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
							
							throw e;
							break;

	}

	m_card->writeReg(unitBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);	// write value
}

/**
 * getHfRange
 *
 * @param channel 									channel
 * @param multiwave::digitizer::hf::range_t 		&range
 *
 */

void CSCMultiWaveEightCardDigitizerV3::getHfRange(csc::UINT32 channel,multiwave::digitizer::hf::range_t &hfRange)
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
										m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN3 |
										m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4 ) ;
	
	
		csc::UINT32 m0_5 	= m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN1;
		csc::UINT32 m1 		= m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN2;
		csc::UINT32 m2	    	= m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN4;
                csc::UINT32 m3 		= 0;
		csc::UINT32 m6		= m_register->HF_PATH_RELAYS_BITS.ADC_HF_GAIN3;
		
		
		value &= rangeMask;
		
		if(value		== m0_5)
		{
			hfRange = digitizer::hf::R_0P5V;
		}
		else if(value	== m1)
		{
			hfRange = digitizer::hf::R_1V;
		}
		else if(value	== m2)
		{
			hfRange = digitizer::hf::R_2V;
		}
		else if(value	== m3)
		{
			hfRange = digitizer::hf::R_3P33V;
		}
		else if(value	== m6)
		{
			hfRange = digitizer::hf::R_6P66V;
		}
		else
		{
			std::ostringstream message;
							
			message << "CSCMultiWaveEightCardDigitizerV1::getHfRange: Error, get Invalid Range from Hardware!";
								
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());
							
			throw e;
		}
}

/**
******************************************************************************

@brief getHfRange

@param csc::SignalID signalId,double &range

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDigitizerV3::getHfRange(csc::UINT32 channel,double &range)
{
	hf::range_t hfRange;
	
	getHfRange(channel,hfRange);
	range = hfEnumToVoltage( hfRange );
}

/**
 * getHfRangeMode
 *
 * @param channel 	channel
 * @param mode		mode
 *
 */

void CSCMultiWaveEightCardDigitizerV3::getHfRangeMode(csc::UINT32 ,CSC::DMD::CSCChannelConfiguration &mode)
{
	fprintf(stderr,"CSCMultiWaveEightCardDigitizerV3::getHfRangeMode: not implemented in this Boardversion\n");
}

/**
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDigitizerV3::apply(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime startTime;
#endif
	CSCMultiWaveArbitraryWave *aWave = dynamic_cast<CSCMultiWaveArbitraryWave*>(r);

	if(!aWave)
	{
		std::ostringstream message;
							
		message << "CSCMultiWaveEightCardDigitizer::apply: Get a Wrong Wave (not CSCMultiWaveArbitraryWave)!";
								
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());
							
		throw e;
	}

	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		// there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
#ifdef MW_DEBUG_TIME
      LTXC::Cosmos::CpuTickTime lstartTime;
#endif
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
			if(m_card->isChannelAdc(channel)==false)
			{
				std::ostringstream message;
							
				message << "CSCMultiWaveEightCardDigitizer::apply: There is a DAC Channel in a ADC Command!";
								
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());
							
				throw e;
			}
			
			double range;
			
			if(aWave->getPath() ==  LOW_FREQUENCY)
			{
				getLfRange(channel,range);
				
				CSC::DMD::CSCChannelConfiguration mode;
				getLfRangeMode(channel,mode);  			// get mode
		
				if(mode == CSC::DMD::DIFFERENTIAL)	// single ended
				{
					 //range *= 2.0;  
                                         range *=1.93;
                                        
				}
			}
			else	
			{
				getHfRange(channel,range);
			}	 
			
			m_applyRangeByChannel[channel][aWave->getPath()] = range;	// store apply range  
#ifdef MW_DEBUG_TIME
      LTXC::Cosmos::CpuTickTime rangeTime;
#endif
			// set comparators
			
			for(unsigned int comp = (unsigned int) CS_COMP_1; comp <= (unsigned int) CS_COMP_2; comp++)
			{
#ifdef MW_DEBUG_TIME
        LTXC::Cosmos::CpuTickTime lcompbTime;
#endif
				double	compHigh;
				double	compLow;
				bool	hystEnable;
				
				CSCComparatorSelection compEnum = (CSCComparatorSelection) comp;
			
				getVOH(channel,compEnum,compHigh);
				getVOL(channel,compEnum,compLow);
				getHystEnable(channel,compEnum,hystEnable);
				
				if(compHigh > range) 
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardDigitizer::apply: Comparator Highrange is greater then Range!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}
				
				if(compLow < -range) 
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardDigitizer::apply: Comparator Lowrange is lower then Range!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}

				csc::UINT32 value = 0;
				// set l/h
				
				csc::UINT32 low = 0;
				csc::UINT32 high = 0;
				
				if(aWave->getPath() ==  LOW_FREQUENCY)
				{
					high = static_cast<unsigned int>(compHigh / range * 0x800000); // 1 << 23
					low  = static_cast<unsigned int>(compLow / range * 0x800000); // 1 << 23
				}
				else
				{
					//high = static_cast<unsigned int>(compHigh / range * 0x8000); // 1 << 15
					high = value << 8;
					
					//low = static_cast<unsigned int>(compLow / range * 0x8000); // 1 << 15
					low = value << 8;
				}
				
				// set low
				
				if( compEnum == CS_COMP_1 )
				{
					m_card->writeReg(channelBaseAddress + m_register->ADC_COMP1_HIGH,high,0.0);
					m_card->writeReg(channelBaseAddress + m_register->ADC_COMP1_LOW,low,0.0);
				}
				else
				{
					m_card->writeReg(channelBaseAddress + m_register->ADC_COMP2_HIGH,high,0.0);
					m_card->writeReg(channelBaseAddress + m_register->ADC_COMP2_LOW,low,0.0);
				}				
			}
			
			//
			
			void *allocatedMem = m_card->getMemoryManager(channel)->adrByName(aWave->getName());
				
#ifdef MW_DEBUG_TIME
      LTXC::Cosmos::CpuTickTime compTime;
#endif
			// 32_to_64_porting
			/*
			allocateMem is hardware pointer which comes from adrByName member function of CSCMultiWaveMemoryManager class.
			This funcrion used custom alloc member function of the same CSCMultiWaveMemoryManager class which returns offset instead a pointer.
			*/
			m_card->writeReg(channelBaseAddress + m_register->ADC_SAMPLE_START_ADDR,reinterpret_cast<uintptr_t>(allocatedMem),0.0);		// ram start address // 32_to_64_porting
#ifdef MW_DEBUG_TIME
      LTXC::Cosmos::CpuTickTime sawTime;
#endif
			m_card->writeReg(channelBaseAddress + m_register->ADC_NUM_OF_SAMPLES,aWave->getLength()-1,0.0);					// length
#ifdef MW_DEBUG_TIME
      LTXC::Cosmos::CpuTickTime nswTime;
#endif
			m_card->writeReg(channelBaseAddress + m_register->ADC_DECIMATION,aWave->getIncrement()-1,0.0);  
#ifdef MW_DEBUG_TIME
      LTXC::Cosmos::CpuTickTime dewTime;
#endif
      LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
      reg.waitForTag(reg.getTag(0));
#ifdef MW_DEBUG_TIME
      LTXC::Cosmos::CpuTickTime lstopTime;
      std::cout << "CSCMultiWaveEightCardDigitizerV3::apply() channel=" << channel
                << " total=" << lstopTime.time(lstartTime)
                << " = [range=" << rangeTime.time(lstartTime)
                << " + comp=" << compTime.time(rangeTime)
                << " + setup=" << lstopTime.time(compTime)
                << " =(saw=" << sawTime.time(compTime)
                << " + nsw=" << nswTime.time(sawTime)
                << " + dew=" << dewTime.time(nswTime)
                << " + ded=" << lstopTime.time(dewTime)
                << ")]" << std::endl;
#endif
		}
	}
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime stopTime;
  std::cout << "CSCMultiWaveEightCardDigitizerV3::apply() total= " << stopTime.time(startTime) << std::endl;
#endif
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
 
void CSCMultiWaveEightCardDigitizerV3::rwCalibration(csc::UINT32 signalId,CSCSignalPath path,bool gain,bool store,csc::UINT32 &value)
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
					msg << "CSCMultiWaveEightCardDigitizer::setCalibration: Error, get a DAC Channel for a ADC Command!";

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
					
					default					:	std::ostringstream message;
							
												message << "CSCMultiWaveEightCardDigitizer::setCalibration: Wrong Filter!";
								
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

					default					:	std::ostringstream message;
							
												message << "CSCMultiWaveEightCardDigitizer::setCalibration: Wrong Range!";
															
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

				getHfRange(channel,range);
				
			
				getHfLowPassFilter(channel,filter);
				
				unsigned int filterPosition = 0;
				unsigned int rangePosition  = 0;
				unsigned int modePosition   = 0;
				
			    switch(filter)
				{
					case    F_1P2_MHZ		:	filterPosition = 0; break;
					case    F_12_MHZ		:   filterPosition = 1; break;
					case    F_50_MHZ		:   filterPosition = 2; break;
					case    BYPASS			:   filterPosition = 3; break;
					
					default					:	std::ostringstream message;
							
												message << "CSCMultiWaveEightCardDigitizer::setCalibration: Wrong Filter!";
																						
												CSCErrorMultiWaveException e(message.str());
												e.setFormattedMessage(e.getFormat(), message.str().c_str());
																					
												throw e;
						  						break; 
				}

				switch(range)
				{ 
					case    digitizer::hf::R_0P5V:	rangePosition = 3; modePosition = 0; break;
					case    digitizer::hf::R_1V:	rangePosition = 2; modePosition = 0; break;
					case    digitizer::hf::R_3P33V:	rangePosition = 1; modePosition = 0; break;	// 0 ist not used in this version
					case    digitizer::hf::R_2V:	rangePosition = 2; modePosition = 1; break; // pseudo differential mode
					case    digitizer::hf::R_6P66V:	rangePosition = 1; modePosition = 1; break; // pseudo differential mode

					default					:	std::ostringstream message;
							
												message << "CSCMultiWaveEightCardDigitizer::setCalibration: Wrong Range!";
																						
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
			if (store) {
                LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
                reg.waitForTag(reg.getTag(0));
            }
		}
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

double CSCMultiWaveEightCardDigitizerV3::lfEnumToVoltage(multiwave::digitizer::lf::range_t range,bool *isOk)
{
  if(isOk)
    *isOk = true;

  double vRange = 0.0;
  switch(range) {
  case multiwave::digitizer::lf::R_1P25V: vRange = RangeLfHw1p25V; break;
  case multiwave::digitizer::lf::R_2P5V : vRange = RangeLfHw2p5V;  break;
  case multiwave::digitizer::lf::R_5V   : vRange = RangeLfHw5V;    break;
  case multiwave::digitizer::lf::R_10V  : vRange = RangeLfHw10V;   break;
  default:
    if(isOk)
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

double CSCMultiWaveEightCardDigitizerV3::hfEnumToVoltage(multiwave::digitizer::hf::range_t range,bool *isOk)
{
	if(isOk)
		*isOk = true;
	
    double vRange  = 0.0;
		
	switch(range)
	{
		case multiwave::digitizer::hf::R_0P5V : vRange = RangeHfHw0p5V;  break;
		case multiwave::digitizer::hf::R_1V   : vRange = RangeHfHw1V;    break;
		case multiwave::digitizer::hf::R_3P33V: vRange = RangeHfHw3p33V; break;

		// for differential mode no real ranges
		case multiwave::digitizer::hf::R_2V   : vRange = 2.032; break;
		case multiwave::digitizer::hf::R_6P66V: vRange = 6.020; break;
		
		//

		default:	if(isOk)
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

multiwave::digitizer::hf::range_t CSCMultiWaveEightCardDigitizerV3::hfVoltageToEnum(double range,bool *isOk)
{
	multiwave::digitizer::hf::range_t hfRange = multiwave::digitizer::hf::RANGE_INVALID;

	if (range < RangeUser0V || range > RangeHfUser3p33V) {
		if (isOk)
			*isOk = false;
	}
	else {
		if(isOk)
			*isOk = true;
		if      (range <= RangeHfUser0p5V)
			hfRange = multiwave::digitizer::hf::R_0P5V;
		else if (range <= RangeHfUser1V)
			hfRange = multiwave::digitizer::hf::R_1V;
		else if (range <= RangeHfUser3p33V)
			hfRange = multiwave::digitizer::hf::R_3P33V;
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

multiwave::digitizer::lf::range_t CSCMultiWaveEightCardDigitizerV3::lfVoltageToEnum(double range,bool *isOk)
{
	multiwave::digitizer::lf::range_t lfRange = multiwave::digitizer::lf::RANGE_INVALID;
	
	if (range < RangeUser0V || range > RangeLfUser10V) {
		if (isOk)
			*isOk = false;
	}
	else {
		if(isOk)
			*isOk = true;
		if      (range <= RangeLfUser1p25V)
			lfRange = multiwave::digitizer::lf::R_1P25V;
		else if (range <= RangeLfUser2p5V)
			lfRange = multiwave::digitizer::lf::R_2P5V;
		else if (range <= RangeLfUser5V)
			lfRange = multiwave::digitizer::lf::R_5V;
		else if (range <= RangeLfUser10V)
			lfRange = multiwave::digitizer::lf::R_10V;
	}
	return lfRange;
}


