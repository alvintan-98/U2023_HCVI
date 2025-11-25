#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightGeneratorV4.h"

#include "CSCMultiWaveDLog.h"
#include <cmath>

#define MAX_SCALE	0x800000

using namespace CSC::DMD;
using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightCardGeneratorV4

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardGeneratorV4::CSCMultiWaveEightCardGeneratorV4(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardGeneratorV3(p)
{
	MW_LOG << "CSCMultiWaveEightCardGeneratorV4::CSCMultiWaveEightCardGeneratorV4" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardGeneratorV4

@param 

@return 

*****************************************************************************/


CSCMultiWaveEightCardGeneratorV4::~CSCMultiWaveEightCardGeneratorV4()
{
	MW_LOG << "CSCMultiWaveEightCardGeneratorV4::~CSCMultiWaveEightCardGeneratorV4" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardGeneratorV4::initRegister()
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
