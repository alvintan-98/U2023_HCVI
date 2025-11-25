/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCardRegisters.h
\par        Project:
               Multiwave
\brief      register
\author     Marten Wobst
\par        $Date: 2008-06-24 10:18:09 +0200 (Tue, 24 Jun 2008) $
\version    1.0
\par        $Revision: 3732 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_CARD_REGISTERS_H
#define MULTIWAVE_8_CARD_REGISTERS_H

// dmd
#include "CSCBasicTypes.h"

// mw
#include "CSCMultiWaveValidator.h"
#include <vector>
#include <string>
#include <stdarg.h>
#include <sstream>
#include <iostream>
#include "abstractMemoryAccess.h"

namespace multiwave
{
	namespace extended
	{	
		class validRegister : public abstractValid
		{
			public:		
						validRegister();
						virtual ~validRegister();
						
						virtual void valueRead();
						virtual void valueWrite();
						
						void setMemoryLogic(memorysimulation::abstractMemoryAccess<csc::UINT32> *);
						memorysimulation::abstractMemoryAccess<csc::UINT32> *getMemoryLogic();
						
			private:	memorysimulation::abstractMemoryAccess<csc::UINT32> *m_abstractMemoryAccess;
		};
	
	}
	
	typedef extended::valid<csc::UINT32,extended::validRegister> mw_register_t;
	
} // namespaces

namespace multiwave
{
	namespace register_offset
	{
		typedef struct
		{
			multiwave::mw_register_t	MEM_ADDR_BUS_W;
			multiwave::mw_register_t	MEM_ADDR_BUS_R;
			multiwave::mw_register_t	MEM_DATA;
			multiwave::mw_register_t	MEM_SYNC;
			multiwave::mw_register_t	MEM_DATA_R;
			multiwave::mw_register_t	MEM_SYNC_R;
			multiwave::mw_register_t	MEM_BLOCK_XFER_CSR;
			multiwave::mw_register_t	MEM_ADDR_BLOCK_COUNT;
			multiwave::mw_register_t	MEM_SYNC_DATA_W;
		} MEM_OFFSET_T;
	}

	namespace register_bits
	{
		typedef struct
		{
			multiwave::mw_register_t	CLAMP_4P;
			multiwave::mw_register_t	CLAMP_4N;
			multiwave::mw_register_t	CLAMP_11P;
			multiwave::mw_register_t	CLAMP_11N;
			multiwave::mw_register_t	CLAMP_15P;
			multiwave::mw_register_t	CLAMP_15N;
			multiwave::mw_register_t	RAM_CLK_LSYNC;
			multiwave::mw_register_t	DDS_LSYNC;
			multiwave::mw_register_t	ADC_CLK_LSYNC;
			multiwave::mw_register_t	DAC_CLK_LSYNC;
			multiwave::mw_register_t	TRIGGER_STATUS_0;
			multiwave::mw_register_t	TRIGGER_STATUS_1;
			multiwave::mw_register_t	DATA_STATUS_0;
			multiwave::mw_register_t	DATA_STATUS_1;
			multiwave::mw_register_t	DAC_CLK_INT_LSYNC;
				
		} ALARM_CHANNEL_BITS_T;
	
		typedef struct
		{
			multiwave::mw_register_t	DAC_CLK_DCM_RESET;
			
		} MV_TOP_CTRL_BITS_T;
	
		typedef struct 
		{
			multiwave::mw_register_t  DISABLE;
			multiwave::mw_register_t  HI_ZMSR;
			multiwave::mw_register_t  HI_ZFORCE;
			multiwave::mw_register_t  CLENABLE;
			multiwave::mw_register_t  RS0;
			multiwave::mw_register_t  RS1;
			multiwave::mw_register_t  RS2;
			multiwave::mw_register_t  MMODE;
			multiwave::mw_register_t  FMODE;
			multiwave::mw_register_t  INMODE;
			
		} DAC_REGISTER_BITS_T;
		
		typedef struct  
		{
			multiwave::mw_register_t  DISABLE;
			multiwave::mw_register_t  HI_ZMSR;
			multiwave::mw_register_t  HI_ZFORCE;
			multiwave::mw_register_t  CLENABLE;
			multiwave::mw_register_t  RS0;
			multiwave::mw_register_t  RS1;
			multiwave::mw_register_t  RS2;
			multiwave::mw_register_t  MMODE;
			multiwave::mw_register_t  FMODE;
			multiwave::mw_register_t  INMODE;
				
		} ADC_REGISTER_BITS_T;
		
		typedef struct  
		{
			multiwave::mw_register_t  DAC_SENSE_SELECT;
			multiwave::mw_register_t  DAC_MEAS_MODE;
			multiwave::mw_register_t  ADC_SENSE_SELECT;
			multiwave::mw_register_t  ADC_MEAS_MODE;
			multiwave::mw_register_t  DAC_PMU_HIZA;
			multiwave::mw_register_t  ADC_PMU_HIZB;
			multiwave::mw_register_t  DAC_DDS_SEL;
			multiwave::mw_register_t  DAC_GND_S_SEL;
			multiwave::mw_register_t  DAC_HF_VCOM_SEL;
			multiwave::mw_register_t  DAC_LF_FILTER_A0;
			multiwave::mw_register_t  DAC_LF_FILTER_A1;
			multiwave::mw_register_t  DAC_LF_FILTER_A2;	// v1
			multiwave::mw_register_t  DAC_LF_RANGE_A0;
			multiwave::mw_register_t  DAC_LF_RANGE_A1;
			multiwave::mw_register_t  DAC_LF_VCOM_SEL;
			multiwave::mw_register_t  DAC_HF_PD;
			multiwave::mw_register_t  DAC_RAM_ZZ;			// v0 (not used)
											
		} CTRL_REG_PMU_CONVERT_BITS_T; 
		
		typedef struct 
		{
			multiwave::mw_register_t  DAC_MEAS_START;
			multiwave::mw_register_t  ADC_MEAS_START;
		} MEAS_START_BITS_T;
		
		typedef struct  
		{
			multiwave::mw_register_t CLOCK_DRIVER_INPUT;
			multiwave::mw_register_t CLK_DRIVER_PWD;
			multiwave::mw_register_t CLK_DIVIDER_PWD;
			multiwave::mw_register_t CHARGE_PMUP_B1;
			multiwave::mw_register_t LOCK_DETECT_MODE;
	
		} CFR2_LOW_BITS_T;
		
		typedef struct  
		{
			multiwave::mw_register_t ADC_CH;
			multiwave::mw_register_t DAC_P_LOOP;
			multiwave::mw_register_t DAC_HF_HI;	
			multiwave::mw_register_t DAC_LF_HI;	
			multiwave::mw_register_t DAC_LF_HS;
			multiwave::mw_register_t PMU_S_DAC_P;
			multiwave::mw_register_t PMU_F_DAC_P;
			multiwave::mw_register_t DAC_CH;
			multiwave::mw_register_t DAC_HF_LO;	
			multiwave::mw_register_t DAC_N_LOOP;
			multiwave::mw_register_t DAC_LF_LO;	
			multiwave::mw_register_t DAC_LF_LS;	
			multiwave::mw_register_t PMU_S_DAC_N;
			multiwave::mw_register_t PMU_F_DAC_N;
			multiwave::mw_register_t DAC_COMM;
			multiwave::mw_register_t PMU_S_DAC_P_EXT;
                                
					
		} RELAYS1_BITS_T;
		
		typedef struct  
		{
			multiwave::mw_register_t PMU_S_ADC_P;
			multiwave::mw_register_t PMU_F_ADC_P;	
			multiwave::mw_register_t ADC_P_LOOP;	
			multiwave::mw_register_t ADC_LF_HI;
			multiwave::mw_register_t ADC_HF_HI;
			multiwave::mw_register_t ADC_LF_LO;
			multiwave::mw_register_t ADC_HF_LO;	
			multiwave::mw_register_t ADC_N_LOOP;	
			multiwave::mw_register_t PMU_F_ADC_N;
			multiwave::mw_register_t PMU_S_ADC_N;
			multiwave::mw_register_t CAL_P_LOOP;	
			multiwave::mw_register_t CAL_N_LOOP;	
			multiwave::mw_register_t ADC_HF_TERM_M;	
			multiwave::mw_register_t ADC_HF_HI_TERM;
			multiwave::mw_register_t ADC_HF_LO_TERM;
			multiwave::mw_register_t PMU_S_DAC_N_EXT;
			
		} RELAYS2_BITS_T; 
		
		typedef struct  
		{
			multiwave::mw_register_t ADC_DDS_SEL;
			multiwave::mw_register_t ADC_GND_S_SEL;
			multiwave::mw_register_t ADC_LF_DIFF;
			multiwave::mw_register_t ADC_LF_DIFF_A0; 		// v 1
			multiwave::mw_register_t ADC_LF_DIFF_A1;		// v 1
			multiwave::mw_register_t ADC_LF_FILTER_A0;
			multiwave::mw_register_t ADC_LF_FILTER_A1; 
			multiwave::mw_register_t ADC_LF_FILTER_A2;		// v 1 
			multiwave::mw_register_t ADC_LF_GND_SEL;
			multiwave::mw_register_t ADC_LF_INPUT_SEL;
			multiwave::mw_register_t ADC_LF_RANGE_A0;
			multiwave::mw_register_t ADC_LF_RANGE_A1;
			multiwave::mw_register_t ADC_HF_SHDN;
			multiwave::mw_register_t ADC_LF_PD;   			// v 0 (not used)
			multiwave::mw_register_t ADC_RAM_ZZ;			// v 0 (not used)
			multiwave::mw_register_t GIGA_SAMPLER_CLK_SEL;
			multiwave::mw_register_t DAC_LF_FS_LINK_P;
			multiwave::mw_register_t DAC_LF_FS_LINK_N;
			
		} CTRL_REG_ADC_BITS_T;
		
		typedef struct  
		{
			multiwave::mw_register_t DAC_LD;
			multiwave::mw_register_t DAC_ENA;
			multiwave::mw_register_t ADC_LD;
			multiwave::mw_register_t ADC_ENA;
			multiwave::mw_register_t GBS_LD;
			multiwave::mw_register_t GBS_ENA;
		} CLK_SWITCHES_2_BITS_T;
		
		typedef struct  
		{
			multiwave::mw_register_t ADC_CLK_ENA;
			multiwave::mw_register_t ADC_CLK_ENA_LF;
			multiwave::mw_register_t ADC_CLK_ENA_HF;
			multiwave::mw_register_t DAC_CLK_ENA;
			multiwave::mw_register_t DAC_CLK_ENA_LF;
			multiwave::mw_register_t DAC_CLK_ENA_HF;
                        
				
		} CLK_SWITCHES_BITS_T;
		
		typedef struct  
		{
			multiwave::mw_register_t	WIP;
			multiwave::mw_register_t	WEL;
			multiwave::mw_register_t	BL0;
			multiwave::mw_register_t	BL1;
			multiwave::mw_register_t	WPEN;
				
		} CTRL_EEPROM_STATUS_BITS_T;
		
		typedef struct 
		{
			multiwave::mw_register_t	WRITE_ACCESS;
			multiwave::mw_register_t	READ_ACCESS;
				
		} CTRL_EEPROM_MODE_BITS_T;
		
		typedef struct
		{
			multiwave::mw_register_t	F3;
			multiwave::mw_register_t	F1;
			multiwave::mw_register_t	F2_2;
			multiwave::mw_register_t	F2_4;
			multiwave::mw_register_t	F2_8;
			multiwave::mw_register_t	F2_16;
			multiwave::mw_register_t	F2_32;
	
		} OSR_FILTER_BITS_T;
		
		typedef struct
		{
			multiwave::mw_register_t	D1PD;
			multiwave::mw_register_t	BIT2;
			multiwave::mw_register_t	LPWR;
			multiwave::mw_register_t	PD;
			multiwave::mw_register_t	BIT4;
			multiwave::mw_register_t	CDIV_LA;
			
		
		} OSR_FILTER2_BITS_T;
		
		typedef struct
		{	
			multiwave::mw_register_t	ADC_CLK_SEL;
			multiwave::mw_register_t	ADC_LF_HF_SEL;
			multiwave::mw_register_t	ADC_ARM;
			multiwave::mw_register_t	SAMPLE_CNT_ENA;
			multiwave::mw_register_t	WRITE_TO_RAM;
			multiwave::mw_register_t	DRDY_LF_ENA;
			multiwave::mw_register_t	COMP1_SEL;
			multiwave::mw_register_t	COMP2_SEL;
			
		} ADC_CTRL_BITS_T;
		
		typedef struct
		{
			multiwave::mw_register_t	ADC_HF_GAIN1;
			multiwave::mw_register_t	ADC_HF_GAIN2;
			multiwave::mw_register_t	ADC_HF_FILTER_1M2;
			multiwave::mw_register_t	ADC_HF_FILTER_12M;
			multiwave::mw_register_t	ADC_HF_FILTER_50M;
			multiwave::mw_register_t	ADC_HF_BYPASS;
			multiwave::mw_register_t	ADC_HF_GAIN3;
			multiwave::mw_register_t	ADC_HF_GAIN4;
	
			multiwave::mw_register_t	DAC_HF_RANGE1;
			multiwave::mw_register_t	DAC_HF_RANGE2;
			multiwave::mw_register_t	DAC_HF_FILTER_1M2;
			multiwave::mw_register_t	DAC_HF_FILTER_12M;
			multiwave::mw_register_t	DAC_HF_FILTER_50M;
			multiwave::mw_register_t	DAC_HF_BYPASS;
			multiwave::mw_register_t	DAC_PMU_OUT_GND;
			multiwave::mw_register_t	ADC_PMU_OUT_GND;
		} HF_PATH_RELAYS_BITS_T;
		
		typedef struct
		{
			multiwave::mw_register_t	DAC_CLK_PD;
			multiwave::mw_register_t	DAC_CLK_SEL;
			multiwave::mw_register_t	DAC_LF_ENA;
			multiwave::mw_register_t	DAC_ARM;
			multiwave::mw_register_t	DAC_SAMPLE_ENA;
			multiwave::mw_register_t	COUNTER_UP;
			multiwave::mw_register_t	RAM_RAMP_SEL;
			multiwave::mw_register_t	LF_HF_SEL;
			multiwave::mw_register_t	SINE_RAMP_SEL;
			multiwave::mw_register_t	RAM_CLK_RESET;
			multiwave::mw_register_t	DAC_CLK_RESET;

		} CTRL_REG_INT_DAC_BITS_T;
		
		typedef struct
		{	
			multiwave::mw_register_t	LOOP_COUNT;
			multiwave::mw_register_t	LOOP_FOREVER;
			
		} DAC_LOOP_COUNTER_HIGH_BITS_T;
		
		
		typedef struct
		{
			multiwave::mw_register_t	REL_CAL_HI_GUARD;
			multiwave::mw_register_t	REL_CAL_LO_GUARD;
			multiwave::mw_register_t	REL_CAL_FH;
			multiwave::mw_register_t	REL_CAL_FL;
			multiwave::mw_register_t	REL_CAL_SL;
			multiwave::mw_register_t	REL_CAL_SH;
			multiwave::mw_register_t	CAL_LO_F_AGND;
			multiwave::mw_register_t	REL_CAL_N;

		} CALS_TO_DMM_REL_BITS_T;
		
		typedef struct
		{
			multiwave::mw_register_t	CAL_PMU_A0;
			multiwave::mw_register_t	CAL_PMU_A1;
			multiwave::mw_register_t	CAL_PMU_A2;
			multiwave::mw_register_t	CAL_PMU_EN;
			
		} CAL_PMU_SWITCH_BITS_T;
		
		typedef struct
		{
			multiwave::mw_register_t	CAL_MUX_A0;
			multiwave::mw_register_t	CAL_MUX_A1;
			multiwave::mw_register_t	CAL_MUX_A2;
			multiwave::mw_register_t	CAL_MUX_EN;
			
		} CAL_MUX_SWITCH_BITS_T;
		
		typedef struct
		{
			multiwave::mw_register_t	INIT_CAL_DATA;
			
		} TOP_CTRL_REG_BITS_T;
		
		typedef struct
		{
			multiwave::mw_register_t	RESET;
			multiwave::mw_register_t	SYNC;
			
		} AD7760_RESET_REG_BITS_T;
		
		typedef struct
		{   
			multiwave::mw_register_t	START_BP_LB_MUX;
			multiwave::mw_register_t	START_MODE_MUX_0;  
			multiwave::mw_register_t	START_MODE_MUX_1;	
			multiwave::mw_register_t	START_EDGE_MUX_0;
			multiwave::mw_register_t	START_EDGE_MUX_1;
			
			multiwave::mw_register_t	TRIGGER_BP_LB_MUX;
			multiwave::mw_register_t	TRIGGER_EDGE_MUX_0;
			multiwave::mw_register_t	TRIGGER_EDGE_MUX_1;
			
			multiwave::mw_register_t	LOOP_BP_LB_MUX;
			multiwave::mw_register_t	LOOP_MODE_MUX_0;  
			multiwave::mw_register_t	LOOP_MODE_MUX_1;
			
			multiwave::mw_register_t	DAC_MODE;
			
			multiwave::mw_register_t	START_ENABLE_TRIGGER;
			multiwave::mw_register_t	SW_DO_TRIGGER;
		
		} AWG_TRIGGER_CON_BITS_T;
		
		typedef struct
		{   
			multiwave::mw_register_t	START_BP_LB_MUX;
			multiwave::mw_register_t	START_MODE_MUX_0;  
			multiwave::mw_register_t	START_MODE_MUX_1;	
			multiwave::mw_register_t	START_EDGE_MUX_0;
			multiwave::mw_register_t	START_EDGE_MUX_1;
			
			multiwave::mw_register_t	TRIGGER_BP_LB_MUX;
			multiwave::mw_register_t	TRIGGER_EDGE_MUX_0;
			multiwave::mw_register_t	TRIGGER_EDGE_MUX_1;
	
			multiwave::mw_register_t	ADC_MODE;
			
			multiwave::mw_register_t	START_ENABLE_TRIGGER;
			multiwave::mw_register_t	SW_DO_TRIGGER;
		
		} ADC_TRIGGER_CON_BITS_T;
		
		typedef struct
		{
			multiwave::mw_register_t	COMP_LINE_0;
			multiwave::mw_register_t	COMP_LINE_1;
			multiwave::mw_register_t	COMP_LINE_2;
			multiwave::mw_register_t	COMP_LINE_3;
			multiwave::mw_register_t	COMP_1_HYST;
			multiwave::mw_register_t    COMP_2_HYST;
			
		} ADC_DATA_MIN_BITS_T;
	}
}

class CSCMultiWaveRegister
{
	private:
			multiwave::extended::cstringContainer  	stringContainer;
			multiwave::extended::validator 			*m_validator;

	public:
				// const values
	
				static const unsigned long mc_supplySensorCount = 48;
				static const unsigned long mc_triggerLineCount  = 10;
				
				// adc cal
				
				static const unsigned long mc_adcCalModeCount		= 2;	
				
				static const unsigned long mc_adcCalLfFilterCount	= 5;	
				static const unsigned long mc_adcCalLfRangeCount	= 4;

				static const unsigned long mc_adcCalHfFilterCount	= 4;
				static const unsigned long mc_adcCalHfRangeCount	= 4;
				
				// dac cal
				
				static const unsigned long mc_dacCalLfRangeCount	= 4;
				static const unsigned long mc_dacCalLfFilterCount	= 8;
	
				static const unsigned long mc_dacCalHfRangeCount	= 4;
				static const unsigned long mc_dacCalHfFilterCount	= 4;

				// cal resistors
				
				static const unsigned long mc_calResCount			= 8;
				
				//
	
				CSCMultiWaveRegister(multiwave::extended::validator	*validator);
				~CSCMultiWaveRegister();
				
				multiwave::extended::cstringContainer	m_registerArgumentHash;
				
	// REAL REGISTERS
	
	// pmu dac adc (mix)

	multiwave::mw_register_t	DAC_VFORCE;
	multiwave::mw_register_t	DAC_IFORCE;
	multiwave::mw_register_t	DAC_PCLAMP;
	multiwave::mw_register_t	DAC_NCLAMP;
	multiwave::mw_register_t	ADC_VFORCE;
	multiwave::mw_register_t	ADC_IFORCE;
	multiwave::mw_register_t	ADC_PCLAMP;
	multiwave::mw_register_t	ADC_NCLAMP;
	multiwave::mw_register_t	DAC_REGISTER;
	multiwave::mw_register_t	ADC_REGISTER;
	multiwave::mw_register_t	DAC_DATA;
	
	multiwave::mw_register_t	DAC_PMU_NUM_OF_SAMPLES;
	multiwave::mw_register_t	DAC_STATUS;
	multiwave::mw_register_t	DAC_SAMPLE_FREQ;	
	multiwave::mw_register_t	ADC_DATA;	
	multiwave::mw_register_t	ADC_NUM_OF_SAMPLES;
	multiwave::mw_register_t	ADC_STATUS;
	multiwave::mw_register_t	ADC_SAMPLE_FREQ;
	multiwave::mw_register_t	MEAS_START;
	multiwave::mw_register_t	CTRL_REG_PMU_CONVERT;	
	multiwave::mw_register_t	CTRL_REG_ADC;
	
	multiwave::mw_register_t	ADC_PMU_NUM_OF_SAMPLES;
	
	multiwave::mw_register_t	DAC_PMU_START_DLY;
	multiwave::mw_register_t	ADC_PMU_START_DLY;
	
	multiwave::register_bits::DAC_REGISTER_BITS_T			DAC_REGISTER_BITS;
	multiwave::register_bits::CTRL_REG_PMU_CONVERT_BITS_T	CTRL_REG_PMU_CONVERT_BITS;

	multiwave::register_bits::MEAS_START_BITS_T				MEAS_START_BITS;
	multiwave::register_bits::ADC_REGISTER_BITS_T			ADC_REGISTER_BITS;
	multiwave::register_bits::CFR2_LOW_BITS_T				CFR2_LOW_BITS;
	multiwave::register_bits::RELAYS1_BITS_T				RELAYS1_BITS;
	multiwave::register_bits::RELAYS2_BITS_T				RELAYS2_BITS;
	multiwave::register_bits::CTRL_REG_ADC_BITS_T			CTRL_REG_ADC_BITS;
	multiwave::register_bits::CLK_SWITCHES_2_BITS_T			CLK_SWITCHES_2_BITS;
	multiwave::register_bits::CLK_SWITCHES_BITS_T			CLK_SWITCHES_BITS;
	
	// dds
	
	multiwave::mw_register_t	CFR1;
	multiwave::mw_register_t	CFR2_LOW;
	multiwave::mw_register_t	CFR2_HIGH;
	multiwave::mw_register_t	PCR0_LOW;
	multiwave::mw_register_t	PCR0_HIGH;
	multiwave::mw_register_t	PCR7_LOW;
	multiwave::mw_register_t	PCR7_HIGH;
	
	// mux
	
	multiwave::mw_register_t	IO_MUX_RELAYS1;
	multiwave::mw_register_t	IO_MUX_RELAYS2;
	
	// clock
	
	multiwave::mw_register_t	DAC_HIGH_CNT;
	multiwave::mw_register_t	DAC_LOW_CNT;
	multiwave::mw_register_t	GBS_HIGH_CNT;
	multiwave::mw_register_t	GBS_LOW_CNT;
	multiwave::mw_register_t	ADC_HIGH_CNT;
	multiwave::mw_register_t	ADC_LOW_CNT;
	multiwave::mw_register_t 	CLK_SWITCHES;
	multiwave::mw_register_t	CLK_SWITCHES_2;
	multiwave::mw_register_t	DAC_CLK_START_PHASE;
	multiwave::mw_register_t	ADC_CLK_START_PHASE;
	multiwave::mw_register_t	GBS_CLK_START_PHASE;

	// supply monitor if 
			
	multiwave::extended::sector<multiwave::mw_register_t,mc_supplySensorCount>	SUPPLY_MEAS;
	multiwave::extended::sector<multiwave::mw_register_t,mc_supplySensorCount>	SUPPLY_STO;
		
	// temp sensor

	multiwave::mw_register_t	TEMP_SENSOR_1;
	multiwave::mw_register_t	TEMP_SENSOR_2;
	multiwave::mw_register_t	TEMP_SENSOR_3;
	multiwave::mw_register_t	TEMP_SENSOR_4;
	
	// eeprom

	multiwave::register_bits::CTRL_EEPROM_STATUS_BITS_T		CTRL_EEPROM_STATUS_BITS;
	multiwave::register_bits::CTRL_EEPROM_MODE_BITS_T		CTRL_EEPROM_MODE_BITS;
	
	multiwave::mw_register_t	CAL_EEPROM_MODE;
	multiwave::mw_register_t	CAL_EEPROM_ADDRESS;
	multiwave::mw_register_t	CAL_EEPROM_DATA;
	multiwave::mw_register_t	CAL_EEPROM_STATUS;
	
	// digitizer , adc , acp

	multiwave::register_bits::OSR_FILTER_BITS_T		OSR_FILTER_BITS;
	multiwave::register_bits::OSR_FILTER2_BITS_T	OSR_FILTER2_BITS;
        
	multiwave::mw_register_t   OSR_FILTER_R1;
	multiwave::mw_register_t   OSR_FILTER_R2;
	
	// adc
	
	multiwave::mw_register_t	ADC_ACTUAL_SAMPLE_COUNT;
	multiwave::mw_register_t	ADC_SEGMENT_COUNT;
	multiwave::mw_register_t	ADC_CTRL;
	
	multiwave::register_bits::ADC_CTRL_BITS_T ADC_CTRL_BITS;
	
	// filter
	
	multiwave::mw_register_t	HF_PATH_RELAYS;
	
	multiwave::register_bits::HF_PATH_RELAYS_BITS_T HF_PATH_RELAYS_BITS;
	
	// dac
	
	multiwave::mw_register_t	DAC_HF_BASE_P;
	multiwave::mw_register_t	DAC_HF_BASE_N;
	
	multiwave::mw_register_t	DAC_LF_BASE_P;
	multiwave::mw_register_t	DAC_LF_BASE_N;

	multiwave::mw_register_t	CTRL_REG_INT_DAC;
	
	multiwave::mw_register_t	DAC_SCALE;
	
	multiwave::mw_register_t	DAC_SAMPLE_START_ADDR;
	multiwave::mw_register_t	DAC_SAMPLE_END_ADDR;
	multiwave::mw_register_t	DAC_SAMPLE_INCREMENT_POS;
	multiwave::mw_register_t	DAC_SAMPLE_START_OFFSET;
	multiwave::mw_register_t	DAC_LOOP_COUNTER_LOW;
	multiwave::mw_register_t	DAC_LOOP_COUNTER_HIGH;
	
	multiwave::register_bits::DAC_LOOP_COUNTER_HIGH_BITS_T DAC_LOOP_COUNTER_HIGH_BITS;
	multiwave::register_bits::CTRL_REG_INT_DAC_BITS_T CTRL_REG_INT_DAC_BITS;
	
	multiwave::mw_register_t	DAC_RAMP_START_VALUE;
	multiwave::mw_register_t	DAC_RAMP_END_VALUE;
	multiwave::mw_register_t	DAC_RAMP_INCREMENT_POS;
	multiwave::mw_register_t	DAC_RAMP_START_OFFSET_VALUE;
	multiwave::mw_register_t	DAC_RAMP_INCREMENT_NEG;

	// memory
	
	multiwave::mw_register_t	ADC_MEM_BASE;
	multiwave::mw_register_t	DAC_MEM_BASE;

	multiwave::register_offset::MEM_OFFSET_T	MEM_OFFSET;

    // adc memory
	
	multiwave::mw_register_t	ADC_SAMPLE_START_ADDR;
	multiwave::mw_register_t	ADC_DECIMATION;
	
	// dmm
	
	multiwave::mw_register_t	CALS_TO_DMM_REL;
	multiwave::register_bits::CALS_TO_DMM_REL_BITS_T	CALS_TO_DMM_REL_BITS;
	
	// cal
	
	multiwave::mw_register_t	CAL_PMU_SWITCH;
	multiwave::register_bits::CAL_PMU_SWITCH_BITS_T	CAL_PMU_SWITCH_BITS;
	
	multiwave::mw_register_t	CAL_MUX_SWITCH;
	multiwave::register_bits::CAL_MUX_SWITCH_BITS_T	CAL_MUX_SWITCH_BITS;
	
	// calibration

	 //  force
	 
	multiwave::mw_register_t		GAIN_DAC_PMU_FORCE_2uA;	
	multiwave::mw_register_t		GAIN_DAC_PMU_FORCE_20uA;	
	multiwave::mw_register_t		GAIN_DAC_PMU_FORCE_200uA;
	multiwave::mw_register_t		GAIN_DAC_PMU_FORCE_2mA;	
	multiwave::mw_register_t		GAIN_DAC_PMU_FORCE_25mA;	
	multiwave::mw_register_t		GAIN_DAC_PMU_FORCE_V;	
	
	multiwave::mw_register_t		GAIN_DAC_PMU_CLAMP_P;
	multiwave::mw_register_t		GAIN_DAC_PMU_CLAMP_N;	
	
	multiwave::mw_register_t		GAIN_ADC_PMU_FORCE_2uA;	
	multiwave::mw_register_t		GAIN_ADC_PMU_FORCE_20uA;
	multiwave::mw_register_t		GAIN_ADC_PMU_FORCE_200uA;	
	multiwave::mw_register_t		GAIN_ADC_PMU_FORCE_2mA;	
	multiwave::mw_register_t		GAIN_ADC_PMU_FORCE_25mA;	
	multiwave::mw_register_t		GAIN_ADC_PMU_FORCE_V;	
	
	multiwave::mw_register_t		GAIN_ADC_PMU_CLAMP_P;
	multiwave::mw_register_t		GAIN_ADC_PMU_CLAMP_N;
	
	multiwave::mw_register_t		OFFSET_DAC_PMU_FORCE_2uA;	
	multiwave::mw_register_t		OFFSET_DAC_PMU_FORCE_20uA;	
	multiwave::mw_register_t		OFFSET_DAC_PMU_FORCE_200uA;
	multiwave::mw_register_t		OFFSET_DAC_PMU_FORCE_2mA;
	multiwave::mw_register_t		OFFSET_DAC_PMU_FORCE_25mA;
	multiwave::mw_register_t		OFFSET_DAC_PMU_FORCE_V;
	
	multiwave::mw_register_t		OFFSET_DAC_PMU_CLAMP_P;	
	multiwave::mw_register_t		OFFSET_DAC_PMU_CLAMP_N;
	multiwave::mw_register_t		OFFSET_ADC_PMU_FORCE_2uA;
	multiwave::mw_register_t		OFFSET_ADC_PMU_FORCE_20uA;	
	multiwave::mw_register_t		OFFSET_ADC_PMU_FORCE_200uA;
	multiwave::mw_register_t		OFFSET_ADC_PMU_FORCE_2mA;
	multiwave::mw_register_t		OFFSET_ADC_PMU_FORCE_25mA;
	multiwave::mw_register_t		OFFSET_ADC_PMU_FORCE_V;
	
	multiwave::mw_register_t		OFFSET_ADC_PMU_CLAMP_P;	
	multiwave::mw_register_t		OFFSET_ADC_PMU_CLAMP_N;	
	
	// meas
	
	multiwave::mw_register_t		GAIN_DAC_PMU_MEAS_2uA;	
	multiwave::mw_register_t		GAIN_DAC_PMU_MEAS_20uA;	
	multiwave::mw_register_t		GAIN_DAC_PMU_MEAS_200uA;
	multiwave::mw_register_t		GAIN_DAC_PMU_MEAS_2mA;
	multiwave::mw_register_t		GAIN_DAC_PMU_MEAS_25mA;
	multiwave::mw_register_t		GAIN_DAC_PMU_MEAS_V;
	
	multiwave::mw_register_t		GAIN_ADC_PMU_MEAS_2uA;
	multiwave::mw_register_t		GAIN_ADC_PMU_MEAS_20uA;
	multiwave::mw_register_t		GAIN_ADC_PMU_MEAS_200uA;
	multiwave::mw_register_t		GAIN_ADC_PMU_MEAS_2mA;
	multiwave::mw_register_t		GAIN_ADC_PMU_MEAS_25mA;
	multiwave::mw_register_t		GAIN_ADC_PMU_MEAS_V;
	
	multiwave::mw_register_t		OFFSET_DAC_PMU_MEAS_2uA;	
	multiwave::mw_register_t		OFFSET_DAC_PMU_MEAS_20uA;	
	multiwave::mw_register_t		OFFSET_DAC_PMU_MEAS_200uA;
	multiwave::mw_register_t		OFFSET_DAC_PMU_MEAS_2mA;
	multiwave::mw_register_t		OFFSET_DAC_PMU_MEAS_25mA;
	multiwave::mw_register_t		OFFSET_DAC_PMU_MEAS_V;
	
	multiwave::mw_register_t		OFFSET_ADC_PMU_MEAS_2uA;
	multiwave::mw_register_t		OFFSET_ADC_PMU_MEAS_20uA;	
	multiwave::mw_register_t		OFFSET_ADC_PMU_MEAS_200uA;
	multiwave::mw_register_t		OFFSET_ADC_PMU_MEAS_2mA;
	multiwave::mw_register_t		OFFSET_ADC_PMU_MEAS_25mA;
	multiwave::mw_register_t		OFFSET_ADC_PMU_MEAS_V;
	
	// ADC_CAL (ACP_CAL)
	
	// lf
	
	typedef multiwave::extended::sector<
			multiwave::extended::sector<
			multiwave::extended::sector< multiwave::mw_register_t, mc_adcCalModeCount>, mc_adcCalLfFilterCount>,mc_adcCalLfRangeCount>
			
			adcCalLf_t;
	
	// direct
			
	adcCalLf_t  ADC_LF_CAL_GAIN_R_XX_F_XX;
	adcCalLf_t	ADC_LF_CAL_OFFSET_R_XX_F_XX;
	
	// eeprom
	
	adcCalLf_t  ADC_LF_EEPROM_GAIN_R_XX_F_XX;
	adcCalLf_t  ADC_LF_EEPROM_OFFSET_R_XX_F_XX;
	
	// hf
	
	typedef multiwave::extended::sector<
			multiwave::extended::sector<
			multiwave::extended::sector< multiwave::mw_register_t, mc_adcCalModeCount>, mc_adcCalHfFilterCount>,mc_adcCalHfRangeCount>
			
			adcCalHf_t;
	
	// direct

	adcCalHf_t	ADC_HF_CAL_GAIN_R_XX_F_XX;
	adcCalHf_t	ADC_HF_CAL_OFFSET_R_XX_F_XX;
	
	// eeprom
	
	adcCalHf_t	ADC_HF_EEPROM_GAIN_R_XX_F_XX;
	adcCalHf_t	ADC_HF_EEPROM_OFFSET_R_XX_F_XX;    
	
	// DAC_CAL (AWG_CAL)  -----------------
	
	// lf
	
	typedef multiwave::extended::sector<
			multiwave::extended::sector< multiwave::mw_register_t, mc_dacCalLfFilterCount>, mc_dacCalLfRangeCount>
			
			dacCalLf_t;
		
	// direct
				
	dacCalLf_t		DAC_LF_CAL_GAIN_R_XX_F_XX;
	dacCalLf_t		DAC_LF_CAL_OFFSET_R_XX_F_XX;
	
	dacCalLf_t		DAC_LF_BASE_N_OFFSET_R_XX_F_XX;
	dacCalLf_t		DAC_LF_BASE_P_OFFSET_R_XX_F_XX;
	
	multiwave::mw_register_t	DAC_LF_BASE_N_GAIN;
	multiwave::mw_register_t	DAC_LF_BASE_P_GAIN;

	// eeprom
	
	dacCalLf_t	DAC_LF_EEPROM_GAIN_R_XX_F_XX;
	dacCalLf_t	DAC_LF_EEPROM_OFFSET_R_XX_F_XX;
	
	// baseline
	
	dacCalLf_t	DAC_LF_EEPROM_BASE_N_OFFSET_R_XX_F_XX;
	dacCalLf_t	DAC_LF_EEPROM_BASE_P_OFFSET_R_XX_F_XX;
	
	multiwave::mw_register_t	DAC_LF_EEPROM_BASE_N_GAIN;
	multiwave::mw_register_t	DAC_LF_EEPROM_BASE_P_GAIN;
 	
	
	// hf
	
	typedef multiwave::extended::sector<
			multiwave::extended::sector< multiwave::mw_register_t, mc_dacCalHfFilterCount>, mc_dacCalHfRangeCount>
			
			dacCalHf_t;

	// direct
				
	dacCalHf_t 		DAC_HF_CAL_GAIN_R_XX_F_XX;     	
	dacCalHf_t		DAC_HF_CAL_OFFSET_R_XX_F_XX;    	// offset not used
	
	dacCalHf_t		DAC_HF_BASE_N_OFFSET_R_XX_F_XX;
	dacCalHf_t		DAC_HF_BASE_P_OFFSET_R_XX_F_XX;
	
	multiwave::mw_register_t	DAC_HF_BASE_N_GAIN;
	multiwave::mw_register_t	DAC_HF_BASE_P_GAIN;
	
	
	// eeprom
	
	dacCalHf_t 	DAC_HF_EEPROM_GAIN_R_XX_F_XX;
	dacCalHf_t	DAC_HF_EEPROM_OFFSET_R_XX_F_XX;			// offset not used
	
	// baseline
	
	dacCalHf_t	DAC_HF_EEPROM_BASE_N_OFFSET_R_XX_F_XX;
	dacCalHf_t	DAC_HF_EEPROM_BASE_P_OFFSET_R_XX_F_XX;
	
	multiwave::mw_register_t	DAC_HF_EEPROM_BASE_N_GAIN;
	multiwave::mw_register_t	DAC_HF_EEPROM_BASE_P_GAIN;
	
	//
	
	multiwave::mw_register_t		MW_TOP_CTRL;
	multiwave::register_bits::MV_TOP_CTRL_BITS_T MV_TOP_CTRL_BITS;
	
	// alarm channel
	
	multiwave::register_bits::ALARM_CHANNEL_BITS_T ALARM_CHANNEL_BITS;
	
	multiwave::mw_register_t	READ_ALARM;	
	multiwave::mw_register_t	READ_STORED_ALARM;
	multiwave::mw_register_t	STORE_ALARM_ENABLE;
	multiwave::mw_register_t	CLEAR_ALARMS;
	
	// meas clock
	
	multiwave::mw_register_t	MEAS_ADC_CLK;
	multiwave::mw_register_t	MEAS_DAC_CLK;
	multiwave::mw_register_t	MEAS_ADC_PAR_CLK;
	multiwave::mw_register_t	MEAS_DAC_PAR_CLK;
	multiwave::mw_register_t	MEAS_RAM_DATA_CLK_DAC;
	multiwave::mw_register_t	MEAS_RAM_DATA_CLK_ADC;
	multiwave::mw_register_t	MEAS_DCM_DAC_CLK; 
	
	// eeprom
	
	multiwave::mw_register_t	TOP_CTRL_REG;
	multiwave::register_bits::TOP_CTRL_REG_BITS_T TOP_CTRL_REG_BITS;
	
	// eeprom offsets
	
	// meas
	
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_GAIN_2uA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_GAIN_20uA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_GAIN_200uA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_GAIN_2mA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_GAIN_25mA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_GAIN_V;
	
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_OFFSET_2uA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_OFFSET_20uA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_OFFSET_200uA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_OFFSET_2mA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_OFFSET_25mA;
	multiwave::mw_register_t	EEPROM_MEAS_ADC_PMU_OFFSET_V;
	
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_GAIN_2uA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_GAIN_20uA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_GAIN_200uA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_GAIN_2mA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_GAIN_25mA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_GAIN_V;
	
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_OFFSET_2uA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_OFFSET_20uA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_OFFSET_200uA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_OFFSET_2mA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_OFFSET_25mA;
	multiwave::mw_register_t	EEPROM_MEAS_DAC_PMU_OFFSET_V;
	
	// force
	
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_GAIN_2uA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_GAIN_20uA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_GAIN_200uA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_GAIN_2mA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_GAIN_25mA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_GAIN_V;

	multiwave::mw_register_t	EEPROM_OFFSET_DAC_PMU_CLAMP_P;
	multiwave::mw_register_t	EEPROM_OFFSET_DAC_PMU_CLAMP_N;
	multiwave::mw_register_t	EEPROM_OFFSET_ADC_PMU_CLAMP_P;
	multiwave::mw_register_t	EEPROM_OFFSET_ADC_PMU_CLAMP_N;
	multiwave::mw_register_t	EEPROM_GAIN_DAC_PMU_CLAMP_P;
	multiwave::mw_register_t	EEPROM_GAIN_DAC_PMU_CLAMP_N;
	multiwave::mw_register_t	EEPROM_GAIN_ADC_PMU_CLAMP_P;
	multiwave::mw_register_t	EEPROM_GAIN_ADC_PMU_CLAMP_N;

	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_OFFSET_2uA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_OFFSET_20uA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_OFFSET_200uA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_OFFSET_2mA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_OFFSET_25mA;
	multiwave::mw_register_t	EEPROM_FORCE_ADC_PMU_OFFSET_V;
	
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_GAIN_2uA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_GAIN_20uA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_GAIN_200uA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_GAIN_2mA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_GAIN_25mA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_GAIN_V;
	
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_OFFSET_2uA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_OFFSET_20uA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_OFFSET_200uA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_OFFSET_2mA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_OFFSET_25mA;
	multiwave::mw_register_t	EEPROM_FORCE_DAC_PMU_OFFSET_V;
	
	multiwave::mw_register_t	EEPROM_CRC16;
	multiwave::mw_register_t	EEPROM_CAL_FLAGS;

	multiwave::extended::sector< multiwave::mw_register_t, mc_calResCount>	EEPROM_CAL_RES_LO_X; 	// cal resistors lo 16 bit
	multiwave::extended::sector< multiwave::mw_register_t, mc_calResCount>	EEPROM_CAL_RES_HI_X; 	// cal resistors hi 16 bit
	
	multiwave::mw_register_t	EEPROM_BOARD_INFORMATION;


	multiwave::mw_register_t	EEPROM_DAC_AGND_SHIFT;
	multiwave::mw_register_t	EEPROM_ADC_AGND_SHIFT;



	// adc lf reset/sync

	multiwave::mw_register_t	AD7760_RESET_REG;
	multiwave::register_bits::AD7760_RESET_REG_BITS_T AD7760_RESET_REG_BITS;
	
	// trigger mux
	
	multiwave::mw_register_t	TRIGGER_MUX_DAC_START_TS;
	multiwave::mw_register_t	TRIGGER_MUX_DAC_TRIGGER_TS;
	multiwave::mw_register_t	TRIGGER_MUX_DAC_LOOP_TS;
	
	multiwave::mw_register_t	TRIGGER_MUX_ADC_START_TS;
	multiwave::mw_register_t	TRIGGER_MUX_ADC_TRIGGER_TS;
	
	multiwave::mw_register_t	TRIGGER_MUX_DAC_PMU_GATE_TS;
	multiwave::mw_register_t	TRIGGER_MUX_DAC_PMU_TRIGGER_TS;
	
	multiwave::mw_register_t	TRIGGER_MUX_ADC_PMU_GATE_TS;
	multiwave::mw_register_t	TRIGGER_MUX_ADC_PMU_TRIGGER_TS;
	
	multiwave::extended::sector<multiwave::mw_register_t,mc_triggerLineCount>    BP_LINE; 
	
	// trigger mux ...
	
	multiwave::mw_register_t							AWG_TRIGGER_CON;
	multiwave::register_bits::AWG_TRIGGER_CON_BITS_T	AWG_TRIGGER_CON_BITS;
	
	multiwave::mw_register_t							ADC_TRIGGER_CON;
	multiwave::register_bits::ADC_TRIGGER_CON_BITS_T	ADC_TRIGGER_CON_BITS;
	 
	// adc calc
	
	multiwave::mw_register_t	ADC_ACCU_DATA_LOW;
	multiwave::mw_register_t	ADC_ACCU_DATA_HIGH;
	
	multiwave::mw_register_t	ADC_DATA_MAX;
	multiwave::mw_register_t	ADC_DATA_MIN;
	
	multiwave::mw_register_t	ADC_COMP1_LOW;
	multiwave::mw_register_t	ADC_COMP1_HIGH;
	
	multiwave::mw_register_t	ADC_COMP2_LOW;
	multiwave::mw_register_t	ADC_COMP2_HIGH;

	multiwave::register_bits::ADC_DATA_MIN_BITS_T	ADC_DATA_MIN_BITS;

	// ADC/DAC training delay
	multiwave::mw_register_t	EEPROM_ADC_BIT_00_DELAY;
	multiwave::mw_register_t	EEPROM_ADC_BIT_04_DELAY;
	multiwave::mw_register_t	EEPROM_ADC_BIT_08_DELAY;
	multiwave::mw_register_t	EEPROM_ADC_BIT_12_DELAY;
	multiwave::mw_register_t	EEPROM_ADC_BIT_16_DELAY;
	multiwave::mw_register_t	EEPROM_ADC_BIT_20_DELAY;
	multiwave::mw_register_t	EEPROM_ADC_BIT_24_DELAY;
	multiwave::mw_register_t	EEPROM_ADC_BIT_28_DELAY;
	multiwave::mw_register_t	EEPROM_ADC_BIT_32_DELAY;
	 
	multiwave::mw_register_t	EEPROM_DAC_BIT_00_DELAY;
	multiwave::mw_register_t	EEPROM_DAC_BIT_04_DELAY;
	multiwave::mw_register_t	EEPROM_DAC_BIT_08_DELAY;
	multiwave::mw_register_t	EEPROM_DAC_BIT_12_DELAY;
	multiwave::mw_register_t	EEPROM_DAC_BIT_16_DELAY;
	multiwave::mw_register_t	EEPROM_DAC_BIT_20_DELAY;
	multiwave::mw_register_t	EEPROM_DAC_BIT_24_DELAY;
	multiwave::mw_register_t	EEPROM_DAC_BIT_28_DELAY;
	multiwave::mw_register_t	EEPROM_DAC_BIT_32_DELAY;

	multiwave::mw_register_t	EEPROM_ADC_RAM_PIPE_SEL_00;
	multiwave::mw_register_t	EEPROM_ADC_RAM_PIPE_SEL_09;
	multiwave::mw_register_t	EEPROM_ADC_RAM_PIPE_SEL_18;
	multiwave::mw_register_t	EEPROM_ADC_RAM_PIPE_SEL_27;

	multiwave::mw_register_t	EEPROM_DAC_RAM_PIPE_SEL_00;
	multiwave::mw_register_t	EEPROM_DAC_RAM_PIPE_SEL_09;
	multiwave::mw_register_t	EEPROM_DAC_RAM_PIPE_SEL_18;
	multiwave::mw_register_t	EEPROM_DAC_RAM_PIPE_SEL_27;

	multiwave::mw_register_t	EEPROM_ADC_RESERVED_ONE;
	multiwave::mw_register_t	EEPROM_ADC_RESERVED_TWO;
	multiwave::mw_register_t	EEPROM_ADC_CAL_RAM_CSR;

	multiwave::mw_register_t	EEPROM_DAC_RESERVED_ONE;
	multiwave::mw_register_t	EEPROM_DAC_RESERVED_TWO;
	multiwave::mw_register_t	EEPROM_DAC_CAL_RAM_CSR;

};

#endif

