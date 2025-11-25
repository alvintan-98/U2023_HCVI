#include "CSCMultiWaveEightDigitizerV2.h"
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

/**
******************************************************************************

@brief CSCMultiWaveEightCardDigitizerV2

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizerV2::CSCMultiWaveEightCardDigitizerV2(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardDigitizerV1(p)
{
	MW_LOG << "CSCMultiWaveEightCardDigitizerV2::CSCMultiWaveEightCardDigitizerV2" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDigitizerV2

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizerV2::~CSCMultiWaveEightCardDigitizerV2()
{
	MW_LOG << "CSCMultiWaveEightCardDigitizerV2::~CSCMultiWaveEightCardDigitizerV2" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardDigitizerV2::initRegister()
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
	m_register->ADC_DATA_MAX		= 0x54c; // deprecated
	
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
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDigitizerV2::apply(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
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
			}
			else	
			{
				getHfRange(channel,range);
			}	 
			
			m_applyRangeByChannel[channel][aWave->getPath()] = range;	// store apply range  
			
			// set comparators
			
			for(unsigned int comp = (unsigned int) CS_COMP_1; comp <= (unsigned int) CS_COMP_2; comp++)
			{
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
				
				// hyst setup
			
				csc::UINT32 value = 0;
					
				if( hystEnable == true )
				{
					if( compEnum == CS_COMP_1 )
					{
						value = m_register->ADC_DATA_MIN_BITS.COMP_1_HYST;
					}
					else
					{
						value = m_register->ADC_DATA_MIN_BITS.COMP_2_HYST;
					}
				}
			
				m_card->writeReg(channelBaseAddress + m_register->ADC_DATA_MIN,value,0.0);
							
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
			
	    	// set adc mem setup
			
			void *allocatedMem = m_card->getMemoryManager(channel)->adrByName(aWave->getName());

			// 32_to_64_porting
			/*
			allocateMem is hardware pointer which comes from adrByName member function of CSCMultiWaveMemoryManager class.
			This funcrion used custom alloc member function of the same CSCMultiWaveMemoryManager class which returns offset instead a pointer.
			*/
			m_card->writeReg(channelBaseAddress + m_register->ADC_SAMPLE_START_ADDR,reinterpret_cast<uintptr_t>(allocatedMem),0.0);		// ram start address // 32_to_64_porting
			m_card->writeReg(channelBaseAddress + m_register->ADC_NUM_OF_SAMPLES,aWave->getLength()-1,0.0);					// length
			m_card->writeReg(channelBaseAddress + m_register->ADC_DECIMATION,aWave->getIncrement()-1,0.0);     // FX -1 cause 0 means store every sample
                        
            if(aWave->getPath() == LOW_FREQUENCY)
			{
				m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES  , m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_LF,0.0); // 100000		// clr ADC_CLK_ENA  FX
			}
			else
			{
				m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES  , m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_HF,0.0);		// 1 // set ADC_CLK_ENA  FX
			}
		}
	}
}



/**
******************************************************************************

@brief stop

@param csc::SignalID signalId

@return 

*****************************************************************************/

void CSCMultiWaveEightCardDigitizerV2::stop(csc::SignalID signalId)
{      
	 if(m_card->setActiveAdcGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	 {
	 	return;	
	 } 

	csc::UINT32 adcSetup=0;

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();

       adcSetup |=    (m_register->ADC_CTRL_BITS.SAMPLE_CNT_ENA << 16 ) |  ( m_register->ADC_CTRL_BITS.DRDY_LF_ENA << 16 );
       m_card->writeReg(unitBaseAddress + m_register->ADC_CTRL ,adcSetup,0.0);                                                                 // setup

}

/**
******************************************************************************

@brief clockPath

@param csc::SignalID signalId,CSC::DMD::CSCSignalPath path, bool isReset = false

@return

*****************************************************************************/
void CSCMultiWaveEightCardDigitizerV2::clockPath(csc::SignalID signalId, CSC::DMD::CSCSignalPath path, bool isReset)
{
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime startTime;
#endif
  if (!m_card->setActiveAdcGroup(signalId, this)) // check and do nothig if no channel for this board is selected
    return;

  csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
  csc::UINT32 adcSetup=0;

  if (isReset)
    adcSetup = (m_register->ADC_CTRL_BITS.ADC_CLK_SEL | m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL |
                m_register->ADC_CTRL_BITS.ADC_ARM | m_register->ADC_CTRL_BITS.SAMPLE_CNT_ENA |
                m_register->ADC_CTRL_BITS.DRDY_LF_ENA) << 16;
  else {
    csc::UINT32 clockSwitch = 0;
    if(path ==  LOW_FREQUENCY) {
      clockSwitch |= m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_HF << 16;
      clockSwitch |= m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_LF;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_CLK_SEL << 16;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL;
      adcSetup |= m_register->ADC_CTRL_BITS.DRDY_LF_ENA; // FX fuer DRDY_LF_ENA
    }
    else {
      clockSwitch |= m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_LF << 16;
      clockSwitch |= m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_HF;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_CLK_SEL;
      adcSetup |= m_register->ADC_CTRL_BITS.ADC_LF_HF_SEL<< 16;
      adcSetup |= m_register->ADC_CTRL_BITS.DRDY_LF_ENA << 16; // FX fuer !DRDY_LF_ENA
    }
    //m_card->writeReg(unitBaseAddress + m_register->CLK_SWITCHES, clockSwitch, 0.0); // set clock
  }
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime setupTime;
#endif
  m_card->writeReg(unitBaseAddress + m_register->ADC_CTRL, adcSetup, 0.0); // setup
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime writeTime;
#endif
  LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
  reg.waitForTag(reg.getTag(0));
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime stopTime;
 std::cout << "CSCMultiWaveEightCardDigitizerV2::clockPath(isReset=" << isReset
           << ") total=" << stopTime.time(startTime)
           << " + setup=" << setupTime.time(startTime)
           << " + write=" << writeTime.time(setupTime)
           << " + wait=" << stopTime.time(writeTime)
           << std::endl;
#endif
}

/**
 ******************************************************************************

 @brief arm
 
 @param csc::SignalID signalId,multiwave::SignalPath_t path
 
 @return 
 
*****************************************************************************/
         
void CSCMultiWaveEightCardDigitizerV2::arm(csc::SignalID signalId,CSCSignalPath path)
{
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime startTime;
#endif
	if(m_card->setActiveAdcGroup(signalId,this) == false)   // check and do nothig if no channel for this board is selected
	{
			return; 
	} 

	clockPath(signalId, path);
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime setupTime;
#endif
	m_card->writeReg(unitBaseAddress + m_register->ADC_CTRL, m_register->ADC_CTRL_BITS.ADC_ARM, 0.0); // arm
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime writeTime;
#endif
    LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.waitForTag(reg.getTag(0));
#ifdef MW_DEBUG_TIME
  LTXC::Cosmos::CpuTickTime stopTime;
 std::cout << "CSCMultiWaveEightCardDigitizerV2::arm(0x "
           << std::hex << signalId << std::dec
           << ((path == HIGH_FREQUENCY) ? ", HF" : ", LF")
           << ") total= " << stopTime.time(startTime)
           << " + setup= " << setupTime.time(startTime)
           << " + write= " << writeTime.time(setupTime)
           << " + wait= " << stopTime.time(writeTime)
           << std::endl;
#endif
}

/**
 * setHFClock
 *
 * @param signalId 	signalId
 * @param on		true if on
 *
 */

void CSCMultiWaveEightCardDigitizerV2::setHfClock(csc::SignalID signalId ,bool on)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)   // check and do nothig if no channel for this board is selected
	{
			return;
	} 

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();         

	if( on )
	{
		m_card->writeReg(unitBaseAddress + m_register->CLK_SWITCHES  , (m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_HF),0.0);
	}
	else
	{
		m_card->writeReg(unitBaseAddress + m_register->CLK_SWITCHES  , (m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_HF)<<16,0.0);
	
	}
}

/**
 * setLFClock
 *
 * @param signalId 	signalId
 * @param on		true if on
 *
 */

void CSCMultiWaveEightCardDigitizerV2::setLfClock(csc::SignalID signalId ,bool on)
{
	if(m_card->setActiveAdcGroup(signalId,this) == false)   // check and do nothig if no channel for this board is selected
	{
			return; 
	} 

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();         

	if( on )
	{
		m_card->writeReg(unitBaseAddress + m_register->CLK_SWITCHES  , (m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_LF),0.0);
	}
	else
	{
		m_card->writeReg(unitBaseAddress + m_register->CLK_SWITCHES  , (m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_LF)<<16,0.0);
	
	}
}
