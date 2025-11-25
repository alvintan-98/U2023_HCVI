/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightPartsManager.h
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

#ifndef CSC_MW_EIGHT_CARD_PARTS_MANAGER_H
#define CSC_MW_EIGHT_CARD_PARTS_MANAGER_H

#include <set>
#include <vector>
#include <string>
#include <map>

#include "CSCMultiWaveBrownies.h"
#include <stdarg.h>
#include <sstream>
#include <iostream>

// class

class CSCMultiWaveCardParts;
class CSCMultiWaveEightCard;
class CSCMultiWaveRegister;
          
class CSCMultiWaveCardPartsManager 
{
	friend class CSCMultiWaveCardParts;

	public:		~CSCMultiWaveCardPartsManager();
				CSCMultiWaveCardPartsManager();
				
				void initCardsParts(CSCMultiWaveEightCard *card);
				multiwave::extended::validator *getValidator()
				{
					return &m_validator;
				}
	protected:
				void addCardPart(CSCMultiWaveCardParts*);
				void releaseCardPart(CSCMultiWaveCardParts*);
	
	private:	
				
				typedef std::set<CSCMultiWaveCardParts*> 				cardParts_t;
				typedef std::map<CSCMultiWaveEightCard*,cardParts_t>	cardPartsMap_t;
				
				typedef cardParts_t::iterator				cardPartsIt_t;
				typedef cardPartsMap_t::iterator			cardPartsMapIt_t;
				
				multiwave::extended::validator	m_validator;
				
				cardPartsMap_t m_cardPartsMap;
};
     
#endif
