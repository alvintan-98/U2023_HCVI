/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveDigitizerTools.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2008-06-24 17:13:40 +0200 (Tue, 24 Jun 2008) $
\version    1.0
\par        $Revision: 3735 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_ACP_8_TOOLS_H
#define MULTIWAVE_ACP_8_TOOLS_H

using namespace std;

// diamond

#include <iostream>

// mw


// std


// namespace + enums

namespace multiwave
{
	namespace digitizer
	{
		namespace hf
		{
			typedef enum
			{
				// old
			
				R_1V,
				R_3P33V,
				
				// new
				
				R_0P5V,
				
				// differtial ranges no real ranges
				
				R_2V,
				R_6P66V,
				
				RANGE_INVALID      
				
			
			} range_t;
		};
		
		namespace lf
		{
			typedef enum
			{
				R_1P25V,
				R_2P5V,
				R_5V,
				R_10V,
				
				RANGE_INVALID      
			
			} range_t;
		};
	}
}

#endif

