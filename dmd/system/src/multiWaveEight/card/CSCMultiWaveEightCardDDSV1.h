/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCardDDSV1.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_CARD_DDS_V1_H
#define MULTIWAVE_8_CARD_DDS_V1_H

using namespace std;

#include "CSCMultiWaveEightCardDDS.h"

// class

class CSCMultiWaveEightCardDDSV1 : public CSCMultiWaveEightCardDDS
{
	public:
				CSCMultiWaveEightCardDDSV1(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDDSV1();	
               
				
				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardDDSV1"; }
};

#endif
