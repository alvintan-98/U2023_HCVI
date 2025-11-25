#include "CSCMultiWaveEightDigitizerV4.h"
#include "system/include/CException.h"
#include "CSCMultiWaveEightCardRegister.h"

#include "CSCMultiWaveDLog.h"

using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightCardDigitizerV4

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizerV4::CSCMultiWaveEightCardDigitizerV4(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardDigitizerV3(p)
{
	MW_LOG << "CSCMultiWaveEightCardDigitizerV4::CSCMultiWaveEightCardDigitizerV4" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardDigitizerV4

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardDigitizerV4::~CSCMultiWaveEightCardDigitizerV4()
{
	MW_LOG << "CSCMultiWaveEightCardDigitizerV4::~CSCMultiWaveEightCardDigitizerV4" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/
                                    
void CSCMultiWaveEightCardDigitizerV4::initRegister()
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
 * lf range to double
 *
 * @param range as enum
 * @param isOk  if not zero the content will set to true if range convertion pass
 *
 * @retrun voltage
 *
 */

double CSCMultiWaveEightCardDigitizerV4::lfEnumToVoltage(multiwave::digitizer::lf::range_t range,bool *isOk)
{
	if(isOk)
		*isOk = true;

    double vRange = 0.0;

	switch(range)
	{
		case multiwave::digitizer::lf::R_1P25V	: vRange = 1.5234;		break;
		case multiwave::digitizer::lf::R_2P5V	: vRange = 3.0459;		break;
		case multiwave::digitizer::lf::R_5V		: vRange = 6.0974;		break;
		case multiwave::digitizer::lf::R_10V	: vRange = 12.336;	break;

		default:	if(isOk)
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

double CSCMultiWaveEightCardDigitizerV4::hfEnumToVoltage(multiwave::digitizer::hf::range_t range,bool *isOk)
{
	if(isOk)
		*isOk = true;

    double vRange  = 0.0;
		
	switch(range)
	{
		case multiwave::digitizer::hf::R_0P5V	: vRange = 0.565;		break;
		case multiwave::digitizer::hf::R_1V		: vRange = 1.035;		break;
		case multiwave::digitizer::hf::R_3P33V: vRange = 3.384;		break;
		
		// for differntial mode no real ranges
		case multiwave::digitizer::hf::R_2V		: vRange = 2.048;		break;
		case multiwave::digitizer::hf::R_6P66V: vRange = 6.760;		break;

		//

		default:	if(isOk)
						*isOk = false;
					break;
	}

	return vRange;
}



