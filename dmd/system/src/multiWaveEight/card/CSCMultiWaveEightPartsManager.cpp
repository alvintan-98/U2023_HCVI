#include "CSCMultiWaveEightPartsManager.h"
#include "CSCMultiWaveEightParts.h"
#include <vector>
#include <string>
#include <stdarg.h>
#include <sstream>
#include "CSCMultiWaveEightCard.h"
         
#include "CSCMultiWaveDLog.h"

#include <iostream>

using namespace std;

using namespace multiwave::extended;
using namespace multiwave;
        
/**
******************************************************************************

@brief CSCMultiWaveCardPartsManager

@param

@return 

*****************************************************************************/

CSCMultiWaveCardPartsManager::CSCMultiWaveCardPartsManager() 
{
}

/**
******************************************************************************

@brief ~CSCMultiWaveCardPartsManager

@param

@return 

*****************************************************************************/

CSCMultiWaveCardPartsManager::~CSCMultiWaveCardPartsManager()
{
}

/**
******************************************************************************

@brief addCardPart

@param CSCMultiWaveCardParts *cardPart

@return

*****************************************************************************/

void CSCMultiWaveCardPartsManager::addCardPart(CSCMultiWaveCardParts *cardPart)
{
	m_cardPartsMap[cardPart->getCard()].insert(cardPart);
}

void CSCMultiWaveCardPartsManager::releaseCardPart(CSCMultiWaveCardParts *cardPart)
{
	m_cardPartsMap[cardPart->getCard()].erase(cardPart);
}

/**
******************************************************************************

@brief initCardsParts

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

void CSCMultiWaveCardPartsManager::initCardsParts(CSCMultiWaveEightCard *card)
{
	cardParts_t &cardParts =m_cardPartsMap[card];

	MW_LOG << "Found " << cardParts.size() << " Card Parts" << MW_LOG_END;
	
	// set register
	
	for(cardPartsIt_t it = cardParts.begin(); it != cardParts.end();++it)
	{
		CSCMultiWaveCardParts *cardPart = *it;
		
		MW_LOG << "CSCMultiWaveCardPartsManager::initCardsParts: initRegister Card Part named '" << cardPart->className().c_str() << "'" << MW_LOG_END;
		
		cardPart->initRegister();
	}
	
	// check register setups !

	/*if(m_validator.check(validator::CHECK_ALL) == false)
	{
		throw CSCErrorException("CSCMultiWaveEightCard::CSCMultiWaveEightCard: Register check fail!\n");
	}  */
	
	// init
	
	for(cardPartsIt_t it = cardParts.begin(); it != cardParts.end();++it)
	{
		CSCMultiWaveCardParts *cardPart = *it;
		
		MW_LOG << "CSCMultiWaveCardPartsManager::initCardsParts:Init Card Part named '" << cardPart->className().c_str() << "'" << MW_LOG_END;
		cardPart->init();
	}  
	
	// disable check to prevent performance (because check is done)
	
	m_validator.disable();
}

