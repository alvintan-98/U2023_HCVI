//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb_constants.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-01-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// xdb
#include "XDB/Phoenix/derived/registers/HBDIG.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTANTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
	namespace DIGHB
	{
		// delays
		const double DELAY_RELAYS							= 100e-6;											// 100 us
		const unsigned short DELAY_DDS 				= 50;													// TBD in us

		// ranges
		const double MAX_INPUT_RANGE					= 1.0;												// TBD
		const double MAX_INPUT_VOLTAGE				= 1.0;												// TBD

		// sampling
		const unsigned long MIN_SAMPLES				= 1;													// 16 is actually the minimum in hardware
		const unsigned long MAX_SAMPLES				= 64*1024*1024;								// 64 MS
		const unsigned long MAX_SAMPLES_DDC		= MAX_SAMPLES / 2;						// 32 MS
		const unsigned short MAX_UTP_AVERAGES	= 512;                       	// 512 UTP averages (1024 complex)
		const unsigned long MAX_LOOP_COUNTS		= 65535;											// 65535 loops
		const double MIN_CONVERTER_RATE				= 125e6;											// 125 MHz
		const double SWITCH_CONVERTER_RATE		= 250e6;											// 250 MHz
		const double MAX_CONVERTER_RATE				= 400e6;											// 400 MHz
		const double MIN_SAMPLE_RATE					= MIN_CONVERTER_RATE / 256.0;	// 488.28125 kHz (125 MHz / 2^8)
		const double MAX_SAMPLE_RATE					= MAX_CONVERTER_RATE * 11.0;	// 4.4 Ghz (400 MHz * 11)
		const double MAX_SAMPLE_RATE_DDC			= MAX_CONVERTER_RATE / 2.0;		// 200 MHz

		const unsigned64 MAX_DDC_TUNING_WORD = 0xFFFFFFFFFFFF; //48 bits

		// filter
		const double FILTER_1_FREQUENCY       = 150e6;											// 150MHz Band Pass
		const double FILTER_2_FREQUENCY       = 300e6;											// 300MHz Band Pass
        const int FIR_FILTER_SAMPLES = 192;

		// ADC 250
		const unsigned long DAT0_14						= 0x00002FAF;									// FTW=200MHz
		const unsigned long DAT1_10						= 0x19020099;									// SDO ACTIVE + LONG INSTRUCTION
		const unsigned long DAT1_11						= 0x00000090;									// PD HSTL + PD SYSCLK PLL
		const unsigned long DAT1_12						= 0x00060012;									// VCO RANGE + N-DIVIDER=18
		const unsigned long DAT1_13						= 0x00000000;									// S-DIVIDER/2
		const unsigned long DAT1_14						= 0x08000000; 								// FTW=200MHz
		const unsigned long DAT1_15						= 0x00000005; 								// HSTL=1 (???)
		const unsigned long DAT1_16						= 0x000001FF;									// DAC CURRENT=0x1FF
		const unsigned long DAT1_17						= 0x00000000;
		const unsigned long DAT1_18						= 0x00000000;

		// debug
		const unsigned short DEBUG_FILE 			= 0x01;
		const unsigned short DEBUG_POWER_UP 	= 0x02;
		const unsigned short DEBUG_TRACE 			= 0x04;
		const unsigned short DEBUG_REGISTERS	= 0x08;
		const unsigned short DEBUG_MEMORY			= 0x10;
	}
}

