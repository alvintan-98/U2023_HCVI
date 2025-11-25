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
\par        $Date: 2007-07-18 13:58:40 +0200 (Wed, 18 Jul 2007) $
\version    1.0
\par        $Revision: 2299 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_CARD_DMM_V4_H
#define MULTIWAVE_8_CARD_DMM_V4_H

// mw

#include "CSCMultiWaveEightDMMV3.h"

// class

class CSCMultiWaveEightCardDMMV4 : public CSCMultiWaveEightCardDMMV3
{
	public:		CSCMultiWaveEightCardDMMV4(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDMMV4();
				
				virtual void connect(multiwave::dmm::connection_t);
				
				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightCardDMMV4"; }	
};

#endif
