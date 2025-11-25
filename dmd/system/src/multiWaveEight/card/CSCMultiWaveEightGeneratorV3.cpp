#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightGeneratorV3.h"

#include "CSCMultiWaveDLog.h"
#include <cmath>


//#define MAX_SCALE	0x10000

#define MAX_SCALE	0x800000

using namespace CSC::DMD;
using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightCardGeneratorV3

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardGeneratorV3::CSCMultiWaveEightCardGeneratorV3(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardGeneratorV2(p)
{
	MW_LOG << "CSCMultiWaveEightCardGeneratorV3::CSCMultiWaveEightCardGeneratorV3" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardGeneratorV3

@param 

@return 

*****************************************************************************/


CSCMultiWaveEightCardGeneratorV3::~CSCMultiWaveEightCardGeneratorV3()
{
	MW_LOG << "CSCMultiWaveEightCardGeneratorV3::~CSCMultiWaveEightCardGeneratorV3" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::initRegister()
{
	m_register->DAC_HF_BASE_P	= 0x348;
	m_register->DAC_HF_BASE_N	= 0x34C;
	
	m_register->DAC_LF_BASE_P	= 0x340;
	m_register->DAC_LF_BASE_N	= 0x344;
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
	m_register->MEAS_DAC_CLK							= 0x384;	
        
	m_register->MW_TOP_CTRL								= 0x44;
	m_register->MV_TOP_CTRL_BITS.DAC_CLK_DCM_RESET 		= 1<<0;
        
	m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_HF     =  1<<0;
	m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_LF     =  1<<1;
	m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA_HF     =  1<<2;
	m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA_LF     =  1<<3;
	 
	((extended::validRegister*)m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA)->forbid();	// v0/v1
	((extended::validRegister*)m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA)->forbid();	// v0/v1       
	
	for(unsigned int i = 0;i < m_register->mc_dacCalLfRangeCount;i++) 		// i = range (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalLfFilterCount;j++)	// j = filter (8)
		{
			m_register->DAC_LF_CAL_GAIN_R_XX_F_XX[i][j]		= 0xb00 + (i * 0x4) + (j * 0x10);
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
			m_register->DAC_HF_CAL_GAIN_R_XX_F_XX[i][j]		= 0xc00 + (i * 0x4) + (j * 0x10);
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

@brief apply

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::apply(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
	CSCMultiWaveArbitraryWave 	*aWave = dynamic_cast<CSCMultiWaveArbitraryWave*>(r);
	CSCMultiWaveRampWave 		*aRamp = dynamic_cast<CSCMultiWaveRampWave*>(r);
	CSCMultiWaveSineWave 		*aSine = dynamic_cast<CSCMultiWaveSineWave*>(r);
	
	if(aWave)
	{
		apply(signalId,aWave);
	}
	else if(aRamp)
	{
		apply(signalId,aRamp);
	}
	else if(aSine)
	{
		apply(signalId,aSine);
	}
	else
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardGeneratorV3::apply: Illegal Waveobject!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}

/**
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveArbitraryWave *wave

DAC Scale setting is in setGain and setGain is called after calling apply

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::apply(csc::SignalID signalId,CSCMultiWaveArbitraryWave *wave)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		// there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
			if(m_card->isChannelDac(channel)==false)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardGeneratorV3::apply: There is a ADC Channel in a DAC Command!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			CSCSignalPath path = wave->getPath(); 
			
			// set path / clk-switches
			
			csc::UINT32 regDacData 	= 0;
			
			regDacData = 	(
								(m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16) 	| 
								(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL << 16)		|
								(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL) 		|
								(m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP)
							);
			
			
			if(path == LOW_FREQUENCY)
			{
 			regDacData =   ((m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16) 	|    // FX  
					(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL    << 16)		|
					(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL)        	|
					(m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP)                  |
                                        (m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL      )       |
                                        (m_register->CTRL_REG_INT_DAC_BITS.DAC_ARM        << 16 )       |
           				(m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA  )
                                       );	         
                              
    			}
			else
			{
 			regDacData =   ((m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16) 	|    // FX  
					(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL    )		|
					(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL)        	|
					(m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP)                  |
                                        (m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL    << 16    )       |
                                        (m_register->CTRL_REG_INT_DAC_BITS.DAC_ARM        << 16 )       |
           				(m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA  << 16       )
                                       );	         
 			}
			
			// eFX m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES ,clockSwitch,0.0); 	// set clock
			m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,regDacData,0.0); 	// set path 
			
			// start address and length
			
			void *allocatedMem = m_card->getMemoryManager(channel)->adrByName(wave->getName());
						
			//csc::UINT32 len		= wave->getDspWaveform()->getElementCount();
            csc::UINT32 len		= wave->getLength();
                        
			if(path == HIGH_FREQUENCY)
			{
				len = len / 2; 
			}

                        
			csc::UINT32 increment	= wave->getIncrement();
			csc::UINT32 offset	= wave->getOffset();
			
			// 32_to_64_porting
			/*
			allocateMem is hardware pointer which comes from adrByName member function of CSCMultiWaveMemoryManager class.
			This funcrion used custom alloc member function of the same CSCMultiWaveMemoryManager class which returns offset instead a pointer.
			*/
			m_card->writeReg(channelBaseAddress + m_register->DAC_SAMPLE_START_ADDR,reinterpret_cast<uintptr_t>(allocatedMem),0.0);		// ram start address // 32_to_64_porting
			m_card->writeReg(channelBaseAddress + m_register->DAC_SAMPLE_END_ADDR,(reinterpret_cast<uintptr_t>(allocatedMem)) + len - 1,0.0);	// ram end address // 32_to_64_porting
			m_card->writeReg(channelBaseAddress + m_register->DAC_SAMPLE_INCREMENT_POS,increment,0.0);   					// incrmenent
			m_card->writeReg(channelBaseAddress + m_register->DAC_SAMPLE_START_OFFSET,offset,0.0);							// offset
			
			// set loop count
			
			double	loop   = wave->getLoop();
			
			if(loop == LOOP_FOREVER)
			{
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_FOREVER,0.0);				//  loop forever
			}
			else
			{
				unsigned long long loop37 = (unsigned long long) (loop * ((double) len));
				if (path == LOW_FREQUENCY)
					++loop37; // + 1
				else
					--(--loop37); // - 2

				signed int loopLow  = (loop37 & 0xffffffff);
				signed int loopHigh = (loop37 >> 32);
				
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_LOW,loopLow,0.0);				//  loop low
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,loopHigh,0.0);				//  loop high
			}
		}
	}
}

        
        
/**
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveRampWave *ramp

DAC Scale setting is in setGain and setGain is called after calling apply

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::apply(csc::SignalID signalId,CSCMultiWaveRampWave *ramp)
{	
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		// there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
			if(m_card->isChannelDac(channel)==false)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardGeneratorV3::apply: There is a ADC Channel in a DAC Command!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			CSCSignalPath path = ramp->getPath();
			
			// get Range
			
			double fRange;
			
			if(path == LOW_FREQUENCY)
			{
				getLfRange(channel,fRange);
			}
			else
			{
				getHfRange(channel,fRange);
			}
			
			if(fRange == 0.0)
			{
				char const message[] = "CCSCMultiWaveEightCardGeneratorV3::apply: Range is 0.0!";
				CSCErrorMultiWaveException e(message);
				e.setFormattedMessage(e.getFormat(), message);
				THROW_FORMAT(e);
			}
			
			double dmin = ramp->getMin();
			double dmax = ramp->getMax();

			double midRange = (path == LOW_FREQUENCY) ? 0x7FFFFF : 0x7FFF; // lf:(1 << 23) - 1 or hf:(1 << 15) - 1
			double resolution = fRange / midRange;

			signed int imin = (signed int) ((dmin / resolution) + 0.5);
			signed int imax = (signed int) ((dmax / resolution) + 0.5);
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_START_VALUE,imin,0.0);
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_END_VALUE,imax,0.0);

			double pSlewRate = ramp->getSlewRatePositive();
			double nSlewRate = ramp->getSlewRateNegative();
			
			double dpSlewRate = ((pSlewRate / resolution) + 0.5);
			double dnSlewRate =  ((nSlewRate / resolution) + 0.5);
                        
			signed int ipSlewRate = (signed int)dpSlewRate;
			signed int inSlewRate = (signed int)dnSlewRate;
                        
 			if(path == LOW_FREQUENCY) // lf
			{
                                               ipSlewRate = ipSlewRate<<8;       // shift because ranp counter has 32 bit resolution 
                                               inSlewRate = inSlewRate<<8;       // but rounded values are used at the moment
			}
			else	// hf
			{
                                               ipSlewRate = ipSlewRate<<16;      // shift because ranp counter has 32 bit resolution 
                                               inSlewRate = inSlewRate<<16;
			}

			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_INCREMENT_POS,ipSlewRate,0.0);
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_INCREMENT_NEG,inSlewRate,0.0);
			
			double dStartOffset = ramp->getStartOffset();
			                                                                                                                         
			signed int iStartOffset = (signed int) ((dStartOffset / resolution) + 0.5);

			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_START_OFFSET_VALUE,iStartOffset,0.0);
			
			CSCMultiWaveRampWave::rampDirection_t direction = ramp->getStartDirection();
			
			if( direction == CSCMultiWaveRampWave::DIRECTION_POSITIVE)
			{
				m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP,0.0);
			}
			else
			{
				m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP << 16,0.0);
			}
			
			// set loop count
			
			double	loop   = ramp->getLoop();
			
			if(loop == LOOP_FOREVER)
			{
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_FOREVER,0.0);	//  loop forever
			}
			else
			{
				if(ipSlewRate == 0.0 || nSlewRate == 0.0)	// marten! nix eps
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardGeneratorV3::apply: not LOOP_FOREVER!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}
			
				double deltaM = dmax - dmin;
				double length = deltaM / pSlewRate +  deltaM / nSlewRate;
			
				unsigned long long loop37 = (unsigned long long) (loop * ((double) length));
				if (path == LOW_FREQUENCY)
					++loop37; // + 1
				else
					--(--loop37); // - 2

				signed int loopLow  = (loop37 & 0xffffffff);
				signed int loopHigh = (loop37 >> 32);  
				
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_LOW,loopLow,0.0);				//  loop low
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,loopHigh,0.0);				//  loop high   
			}
		
			// set path / clk-switches
			
			csc::UINT32 regDacData 	= 0;
			
			regDacData = 	(
								(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL   << 16) 	| 
								(m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16)	|
								(m_register->CTRL_REG_INT_DAC_BITS.SINE_RAMP_SEL << 16) 	
							);	
			
			
			if(path == LOW_FREQUENCY)
			{
				regDacData |= 	(
									m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL 	| 
									m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA	| 
									(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL << 16)
								);
			}
			else
			{
				regDacData |= 	(
									(m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL << 16) 	| 
									(m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA << 16)	|
									m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL
								);
			}
			
			// eFX m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES ,clockSwitch,0.0); 		// set clock //////
			m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,regDacData,0.0); 	// set path 
			
		}
	}
			
}


/**
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveSineWave *wave

DAC Scale setting is in setGain and setGain is called after calling apply

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::apply(csc::SignalID signalId,CSCMultiWaveSineWave *wave)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		// there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
			if(m_card->isChannelDac(channel)==false)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardGeneratorV3::apply: There is a ADC Channel in a DAC Command!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			csc::UINT32 len					= 1024;
			csc::UINT32 increment			= wave->getIncrement();
			csc::UINT32 offset				= wave->getOffset();
			CSCSignalPath			 path 	= wave->getPath(); 

			if (path == HIGH_FREQUENCY) // fx!
				increment <<= 1; // * 2

			// set loop count
			
			double	loop   = wave->getLoop();
			
			if(loop == LOOP_FOREVER)
			{
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_FOREVER,0.0);				//  loop forever
			}
			else
			{
				unsigned long long loop37 = (unsigned long long) (loop * ((double) len));
				if (path == LOW_FREQUENCY)
					++loop37; // + 1
				else
					--(--loop37); // - 2

				signed int loopLow  = (loop37 & 0xffffffff);
				signed int loopHigh = (loop37 >> 32);
				
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_LOW,loopLow,0.0);				//  loop low
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,loopHigh,0.0);				//  loop high
			}
			
			// start/end adr
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_START_VALUE,0,0.0);       	// start 0
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_END_VALUE,0x3ff,0.0);		// end 1023
			
			// set offset
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_START_OFFSET_VALUE,offset,0.0);    
			
			// set increment
			
//			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_INCREMENT_POS,increment,0.0);
			if(path == LOW_FREQUENCY)
			{
			    m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_INCREMENT_POS,increment<<8,0.0);
			}
			else
			{
			     m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_INCREMENT_POS,increment<<16,0.0);
			}

			// set path / clk-switches
			
			csc::UINT32 regDacData 	= 0;
			
			regDacData = 	(
								(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL   << 16) 	| 
								(m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16)	|
								(m_register->CTRL_REG_INT_DAC_BITS.SINE_RAMP_SEL) 			|
								(m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP)
							);	
			
			
			if(path == LOW_FREQUENCY)
			{
				regDacData |= 	(
									m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL 	| 
									m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA	| 
									(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL << 16)
								);
			}
			else
			{
				regDacData |= 	(
									(m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL << 16) 	| 
									(m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA << 16)	|
									m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL
								);
			}
			
			// eFX m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES ,clockSwitch,0.0); 		// set clock //////
			m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,regDacData,0.0); 	// set path 
		}
	}	
}


/**
******************************************************************************

@brief setGain

@param csc::SignalID signalId,CSC::DMD::CSCSignalPath path,double amplitude,double gain

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::setGain(csc::SignalID signalId,CSC::DMD::CSCSignalPath path,double amplitude,double gain)
{
  csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
  // there must be one or more channels for this board to alloc anything
  for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++) {
    if (channelMask & 1) { // valid channel ??
      csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
      if (m_card->isChannelDac(channel)==false) {
        std::ostringstream message;
        message << "CSCMultiWaveEightCardGeneratorV3::setGain: There is a ADC Channel in a DAC Command!";
        CSCErrorMultiWaveException e(message.str());
        e.setFormattedMessage(e.getFormat(), message.str().c_str());
        throw e;
      }

      // get Range
      double fRange;
      if (path == LOW_FREQUENCY)
        getLfRange(channel, fRange);
      else
        getHfRange(channel,fRange);
			
      if (fRange == 0.0) {
        char const message[] = "CCSCMultiWaveEightCardGeneratorV3::setGain: Range is 0.0!";
        CSCErrorMultiWaveException e(message);
        e.setFormattedMessage(e.getFormat(), message);
        THROW_FORMAT(e);
      }

      // calculate amplitude with range
      double amplitudeMultiply(amplitude / fRange);
      if(amplitudeMultiply > 1.0) {
        char const message[] = "CSCMultiWaveEightCardGeneratorV3::setGain: Range / Amplitude > 1.0";
        CSCErrorMultiWaveException e(message);
        e.setFormattedMessage(e.getFormat(), message);
        THROW_FORMAT(e);
      }
      amplitudeMultiply *= gain;
      unsigned int amp17Bit = (unsigned int) (amplitudeMultiply * (double)MAX_SCALE);
      m_card->writeReg(channelBaseAddress + m_register->DAC_SCALE,amp17Bit,0.0); // set scalevalue
    }
  }
}

/**
******************************************************************************

@brief setGain

@param csc::SignalID signalId,double gain

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::setGain(csc::SignalID signalId,double gain)
{
  csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
  // there must be one or more channels for this board to alloc anything
  for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++) {
    if (channelMask & 1) { // valid channel ??
      csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
      if (m_card->isChannelDac(channel)==false) {
        std::ostringstream message;
        message << "CSCMultiWaveEightCardGeneratorV3::setGain: There is a ADC Channel in a DAC Command!";
        CSCErrorMultiWaveException e(message.str());
        e.setFormattedMessage(e.getFormat(), message.str().c_str());
        throw e;
      }

      unsigned int amp17Bit = (unsigned int) (gain * (double)MAX_SCALE);
      m_card->writeReg(channelBaseAddress + m_register->DAC_SCALE,amp17Bit,0.0); // full scale
    }
  }
}

/**
******************************************************************************

@brief getLfRange

@param csc::UINT32 channel,generator::lf::range_t &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::getLfRange(csc::UINT32 channel,generator::lf::range_t &range)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardGeneratorV3::getLfRange: There is a ADC Channel in a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;

	m_card->readReg(channelBaseAddress +  m_register->CTRL_REG_PMU_CONVERT,value,0.0);

	// decode

	value &= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1);

	if(value ==	0)
	{
		range = generator::lf::R_1P25V;
	}
	else if(value == m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0)
	{
		range = generator::lf::R_2P5V;
	}
	else if(value == m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1)
	{
		range = generator::lf::R_5V;
	}
	else if(value == (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1))
	{
		range = generator::lf::R_10V;
	}
	else
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardGeneratorV3::getLfRange: Internal Error, got invalid value from Hardware";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}
/**
******************************************************************************

@brief getLfRange

@param csc::UINT32 channel,double &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::getLfRange(csc::UINT32 channel,double &range)
{

	generator::lf::range_t value;
	getLfRange(channel,value);

	switch(value)
	{
		case generator::lf::R_1P25V	:	range = 1.305; 	break;
		case generator::lf::R_2P5V	:	range = 2.61; 	break;
		case generator::lf::R_5V	:       range = 5.23; 	break;
		case generator::lf::R_10V	:	range = 10.45; 	break;
	}
}


/**
******************************************************************************

@brief getHfRange

@param csc::UINT32 channel,generator::hf::range_t &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::getHfRange(csc::UINT32 channel,generator::hf::range_t &range)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardGeneratorV3::getHfRange: There is a ADC Channel in a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32 value;
	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);

	m_card->readReg(channelBaseAddress +  m_register->HF_PATH_RELAYS,value,0.0);
	
	// decode

	value &= (m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2 | m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1);

	if(value == 0)
	{
		range = generator::hf::R_0P5V;
	}
	else if(value == m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1)
	{
		range = generator::hf::R_2V;
	}
	else if(value == m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2)
	{
		range = generator::hf::R_1V;
	}
	else if(value == (m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1 | m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2))
	{
		range = generator::hf::R_3P4V;
	}
	else
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardGeneratorV3::getHfRange: Internal Error, got invalid value from Hardware";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}
/**
******************************************************************************

@brief getHfRange

@param csc::UINT32 channel,double &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV3::getHfRange(csc::UINT32 channel,double &range)
{
	generator::hf::range_t value;
	getHfRange(channel,value);

	switch(value)
	{
		case generator::hf::R_0P5V: range = 0.6;  break;
		case generator::hf::R_1V  : range = 1.2;  break;
		case generator::hf::R_2V  : range = 2.05; break;
		case generator::hf::R_3P4V: range = 4.1;  break;
	}
}
