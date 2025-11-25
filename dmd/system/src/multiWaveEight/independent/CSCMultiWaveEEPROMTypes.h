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
\par        $Date: 2007-04-24 16:01:42 +0200 (Tue, 24 Apr 2007) $
\version    1.0
\par        $Revision: 2011 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTI_WAVE_EEPROM_TYPES_H
#define CSC_MULTI_WAVE_EEPROM_TYPES_H

namespace multiwave
{
	namespace eeprom
	{
		typedef enum
		{
		    SF_CLEAR = 0,
			
			SF_PMU	= 1 << 0,
			SF_AWG	= 1 << 1,
			SF_ACP	= 1 << 2,
			SF_CRES	= 1 << 3,
			SF_ADC 	= 1 << 4,
			SF_DAC 	= 1 << 5
			
		} storeFlags_t;
		
		typedef enum
		{
			K_GRADE		= 1 << 0
		}
		boardInformations_t;
	};
};

#endif
