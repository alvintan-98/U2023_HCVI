 /******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveCALTypes.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2006-02-21 13:26:17 +0100 (Tue, 21 Feb 2006) $
\version    1.0
\par        $Revision: 508 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTI_WAVE_8_CAL_TYPES_H
#define CSC_MULTI_WAVE_8_CAL_TYPES_H

namespace multiwave
{
	namespace cal
	{
		typedef enum // cal resistor type
		{
			// rev0
		
			ROPEN	,
			R1M    	,
			R100k  	,
			R10k    ,
			R1k 	,
			R80R   ,
			
			// rev1
			
			R0R,
			R200R,
			R500R,
			R5k,
			R50k,
			R500k,
			R10M
			
			
					
		} restype_t;
		
		typedef enum
		{
			CAL_OPEN			= 0x0000,
			CAL_PMU_DAC1_SENSE	= 0x0008,
			CAL_PMU_DAC2_SENSE	= 0x000a,
			CAL_PMU_DAC3_SENSE	= 0x000c,
			CAL_PMU_DAC4_SENSE	= 0x000e,
			CAL_PMU_ADC1_SENSE	= 0x0009,
			CAL_PMU_ADC2_SENSE	= 0x000b,
			CAL_PMU_ADC3_SENSE	= 0x000d,
			CAL_PMU_ADC4_SENSE	= 0x000f,
	
		} sense_t;
	}
};

#endif

