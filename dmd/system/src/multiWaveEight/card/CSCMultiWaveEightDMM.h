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
      
#ifndef MULTIWAVE_8_CARD_DMM_H
#define MULTIWAVE_8_CARD_DMM_H

// mw

#include "CSCMultiWaveDMMTypes.h"
#include "CSCMultiWaveEightParts.h"

// dmd


// std

#include <vector>
#include <string>

// class

class CSCMultiWaveEightCardDMM : public CSCMultiWaveCardParts
{
	public:		CSCMultiWaveEightCardDMM(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDMM();
				
				virtual void connect(multiwave::dmm::connection_t);
				
				virtual void initRegister();
				void init();
				virtual std::string className() { return "CSCMultiWaveEightCardDMM"; }	
};

#endif
