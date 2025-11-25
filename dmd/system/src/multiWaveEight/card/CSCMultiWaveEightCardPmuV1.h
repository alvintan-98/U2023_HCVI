/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypePmuV1.h
\par        Project:
               Multiwave
\brief      pmu
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_CARD_PMU_V1_H
#define MULTIWAVE_8_CARD_PMU_V1_H

#include "CSCMultiWaveEightCardPmu.h"

// class

class CSCMultiWaveEightCardPmuV1 : public CSCMultiWaveEightCardPmu
{
	public:
				CSCMultiWaveEightCardPmuV1(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardPmuV1();	
				
				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardPmuV1"; }	
};

#endif
