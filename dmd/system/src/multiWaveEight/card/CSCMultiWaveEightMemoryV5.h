/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
 ******************************************************************************
\file       MultiWaveEightMemoryV5.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-12-06 15:01:42 +0100 (Thu, 06 Dec 2007) $
\version    1.0
\par        $Revision: 3245 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

 ******************************************************************************
 */

#ifndef MULTIWAVE_CARD_MEMORY_V5_H
#define MULTIWAVE_CARD_MEMORY_V5_H

// mw

#include "CSCMultiWaveEightMemoryV4.h"

// dmd


// std

#include <vector>
#include <string>
#include <map>

class CSCMultiWaveEightCardMemoryV5 : public CSCMultiWaveEightCardMemoryV4
{
	public:
		CSCMultiWaveEightCardMemoryV5(multiwave::CSCMultiWaveCardPartsParamter_t *p);
		virtual ~CSCMultiWaveEightCardMemoryV5();
								
		void initRegister();
		std::string className() { return "CSCMultiWaveEightCardMemoryV5"; }	
};  

#endif

