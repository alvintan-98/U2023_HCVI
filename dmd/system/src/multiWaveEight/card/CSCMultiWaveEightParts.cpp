#include "CSCMultiWaveEightParts.h"
#include <vector>
#include <string>
#include <stdarg.h>
#include <sstream>
#include <iostream>
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveEightPartsManager.h"
         
#include "CSCMultiWaveDLog.h"

using namespace multiwave::extended;
using namespace multiwave;
        
/**
******************************************************************************

@brief CSCMultiWaveCardParts

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveCardParts::CSCMultiWaveCardParts(CSCMultiWaveCardPartsParamter_t *p) 
{
	MW_LOG << "CSCMultiWaveCardParts::CSCMultiWaveCardParts" << (void*) p << MW_LOG_END;

	m_card		= NULL;
	
	while(CSCMultiWaveCardPartsParamter_t *parameter = *p++)
	{
		if(parameter->type() == multiwave::MW_CARD_PARAM)
		{
			m_card = (CSCMultiWaveEightCard*) ((void*) ((variant&)*parameter));
		}	
	}
	
	
	m_register  = m_card->getRegister();
	
	m_card->getCardPartsManager()->addCardPart(this);
}

/**
******************************************************************************

@brief ~CSCMultiWaveCardParts

@param

@return 

*****************************************************************************/

CSCMultiWaveCardParts::~CSCMultiWaveCardParts()
{
	MW_LOG << "CSCMultiWaveCardParts::~CSCMultiWaveCardParts" << MW_LOG_END;
	
	//m_card->getCardPartsManager()->releaseCardPart(this);
}

/**
******************************************************************************

@brief getCard

@param

@return CSCMultiWaveEightCard

*****************************************************************************/

CSCMultiWaveEightCard *CSCMultiWaveCardParts::getCard()
{
	return m_card;
}

