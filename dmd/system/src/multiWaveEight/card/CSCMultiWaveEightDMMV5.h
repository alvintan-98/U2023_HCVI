/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightDMM.h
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
      
#ifndef MULTIWAVE_8_CARD_DMM_V5_H
#define MULTIWAVE_8_CARD_DMM_V5_H

// mw

#include "CSCMultiWaveEightDMMV4.h"

// class

class CSCMultiWaveEightCardDMMV5 : public CSCMultiWaveEightCardDMMV4
{
	public:		CSCMultiWaveEightCardDMMV5(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDMMV5();
				
				
				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightCardDMMV5"; }	
};

#endif
