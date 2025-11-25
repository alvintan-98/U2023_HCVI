#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveTypeEEPROM.h"
#include "CSCMultiWaveEightEEPROM.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveType.h"

using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveTypeEEPROM

@param CSCMultiWaveType *type 

@return

*****************************************************************************/

CSCMultiWaveTypeEEPROM::CSCMultiWaveTypeEEPROM(CSCMultiWaveType *type)
{
	MW_LOG << "CSCMultiWaveTypeEEPROM::CSCMultiWaveTypeEEPROM" << (void*)type << MW_LOG_END;

	m_type = type;
}

/**
******************************************************************************

@brief ~CSCMultiWaveTypeEEPROM

@param 

@return

*****************************************************************************/

CSCMultiWaveTypeEEPROM::~CSCMultiWaveTypeEEPROM()
{
	MW_LOG << "CSCMultiWaveTypeEEPROM::~CSCMultiWaveTypeEEPROM" << MW_LOG_END;
}
/**
******************************************************************************

@brief write

@param csc::UINT32 signalId,csc::UINT32 adr,csc::UINT32 value

@return

*****************************************************************************/

void CSCMultiWaveTypeEEPROM::writeBufferd(csc::UINT32 signalId,csc::UINT32 adr,csc::UINT32 value)
{
	MW_LOG << "CSCMultiWaveTypeEEPROM::writeBufferd" << signalId << adr << value <<MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->eeprom()->writeBufferd(signalId,adr,value);
	}
}

/**
******************************************************************************

@brief read

@param csc::UINT32 signalId,csc::UINT32 adr,csc::UINT32 &value

return bool

*****************************************************************************/
	
bool CSCMultiWaveTypeEEPROM::read(csc::UINT32 signalId,csc::UINT32 adr,csc::UINT32 &value)
{
	MW_LOG << "CSCMultiWaveTypeEEPROM::read" << signalId << adr << value <<MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	 
	m_type->sigToBrdChan(signalId, "read()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
    return card->eeprom()->read(channel,adr,value); 
}

/**
 * flush all writes (bufferd writes will be written to eeprom)
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveTypeEEPROM::flushBuffer(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypeEEPROM::flushBuffer" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->eeprom()->flushBuffer(signalId);
	}
}
void CSCMultiWaveTypeEEPROM::setCalFlags(csc::UINT32 signalId,const multiwave::eeprom::storeFlags_t &flags)
{
	MW_LOG << "CSCMultiWaveTypeEEPROM::setCalFlags" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->eeprom()->setCalFlags(signalId,flags);
	}
}
void CSCMultiWaveTypeEEPROM::getCalFlags(csc::UINT32 signalId,multiwave::eeprom::storeFlags_t &flags)
{
	MW_LOG << "CSCMultiWaveTypeEEPROM::getCalFlags" << signalId  << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	 
	m_type->sigToBrdChan(signalId, "getCalFlags()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
    card->eeprom()->getCalFlags(channel,flags); 
}

void CSCMultiWaveTypeEEPROM::setBoardInformation(csc::UINT32 signalId,multiwave::eeprom::boardInformations_t bInfo)
{
	MW_LOG << "CSCMultiWaveTypeEEPROM::setBoardInformations" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->eeprom()->setBoardInformation(signalId,bInfo);
	}
}

void CSCMultiWaveTypeEEPROM::getBoardInformation(csc::UINT32 signalId,multiwave::eeprom::boardInformations_t &bInfo)
{
	MW_LOG << "CSCMultiWaveTypeEEPROM::getBoardInformation" << signalId  << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	 
	m_type->sigToBrdChan(signalId, "getBoardInformation()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
    card->eeprom()->getBoardInformation(channel,bInfo); 
}
