/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWavePmuTypes.h
\par        Project:
               Multiwave
\brief      pmu
\author     Marten Wobst
\par        $Date: 2008-06-24 10:18:09 +0200 (Tue, 24 Jun 2008) $
\version    1.0
\par        $Revision: 3732 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTI_WAVE_8_PMU_TYPES_H
#define CSC_MULTI_WAVE_8_PMU_TYPES_H

namespace multiwave
{
	namespace pmu
	{
		typedef enum
		{
			PMU_I2u,
			PMU_I20u,
			PMU_I200u,
			PMU_I2m,
			PMU_I25m,
			CURRENT_RANGE_INVALID
		} 
		range_current;
	
		typedef enum
		{
			PMU_V15v,
			PMU_V7p5v,
			PMU_V5v,
			VOLTAGE_RANGE_INVALID      
		} 
		range_voltage;
		
	};
};

#endif
