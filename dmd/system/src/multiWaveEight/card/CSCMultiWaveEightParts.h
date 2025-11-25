/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightParts.h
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

#ifndef CSC_MW_EIGHT_CARD_PARTS_H
#define CSC_MW_EIGHT_CARD_PARTS_H

#include <vector>
#include <string>
#include <map>

#include "CSCMultiWaveBrownies.h"

// class refs

class CSCMultiWaveEightCard;
class CSCMultiWaveRegister;
          
// class

namespace multiwave
{
	typedef enum
	{
		MW_CARD_PARAM
	}
	
	multiWavecardPartsID_e;
	
	typedef multiwave::extended::typed_class< multiwave::multiWavecardPartsID_e, multiwave::extended::variant> CSCMultiWaveCardPartsParamter_t;
}

class CSCMultiWaveCardParts
{
	public:	  	CSCMultiWaveCardParts(multiwave::CSCMultiWaveCardPartsParamter_t *params);
				virtual ~CSCMultiWaveCardParts();
				
				virtual void initRegister() = 0;
				virtual void init() = 0;
				virtual std::string className() = 0;
				
				CSCMultiWaveEightCard 	*getCard();
	protected:	
				CSCMultiWaveEightCard 	*m_card;	
				CSCMultiWaveRegister	*m_register;
				
				
};

#endif

