/*****************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightGeneratorV4.h
\par        Project:
               Multiwave
\brief      ....
\author     Marten Wobst
\par        $Date: 2007-08-13 09:27:48 +0200 (Mon, 13 Aug 2007) $
\version    1.0
\par        $Revision: 2408 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_CARD_GENERATOR_V4_H
#define MULTIWAVE_8_CARD_GENERATOR_V4_H

#include "CSCMultiWaveEightGeneratorV3.h"
 
class CSCMultiWaveEightCardGeneratorV4 : public CSCMultiWaveEightCardGeneratorV3
{
	public:
				CSCMultiWaveEightCardGeneratorV4(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardGeneratorV4();

				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardGeneratorV4"; }	
			
};

#endif

