#include "CSCMultiWaveTypeAlarm.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightAlarm.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveType.h"

using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveTypeClock

@param CSCMultiWaveType *type

@return

*****************************************************************************/

CSCMultiWaveTypeAlarm::CSCMultiWaveTypeAlarm(CSCMultiWaveType *type)
{
	MW_LOG << "CSCMultiWaveTypeAlarm::CSCMultiWaveTypeAlarm" << (void*)type << MW_LOG_END;
	
	m_type = type;
}

/**
******************************************************************************

@brief ~CSCMultiWaveTypeClock

@param 

@return

*****************************************************************************/

CSCMultiWaveTypeAlarm::~CSCMultiWaveTypeAlarm()
{
	MW_LOG << "CSCMultiWaveTypeAlarm::~CSCMultiWaveTypeAlarm" << MW_LOG_END;
}         

/**
 * get stored alarm bits
 *
 * @param signalId		signalId
 * @param bits			alarm bits 
 *
 */

void CSCMultiWaveTypeAlarm::getStored(csc::UINT32 signalId,multiwave::channelAlarmBits_t &bits)
{
	MW_LOG << "CSCMultiWaveTypeAlarm::getStored" << signalId << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	 
	m_type->sigToBrdChan(signalId, "getStored()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
    card->alarm()->getStored(channel,bits);	
}

/**
 * get current alarm bits
 *
 * @param signalId		signalId
 * @param bits			current alarm bits 
 *
 */

void CSCMultiWaveTypeAlarm::getCurrent(csc::UINT32 signalId,multiwave::channelAlarmBits_t &bits)
{
	MW_LOG << "CSCMultiWaveTypeAlarm::getCurrent" << signalId << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	 
	m_type->sigToBrdChan(signalId, "getCurrent()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
    card->alarm()->getCurrent(channel,bits);	
}

/**
 * enable stored alarm bits
 *
 * @param signalId		signalId
 * @param bits			alarm bits to enable
 *
 */

void CSCMultiWaveTypeAlarm::enableStored(csc::UINT32 signalId,const multiwave::channelAlarmBits_t &bits)
{
	MW_LOG << "CSCMultiWaveTypeAlarm::enableStored" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->alarm()->enableStored(signalId,bits);
	}
}

/**
 * clear stored alarm bits
 *
 * @param signalId		signalId
 * @param bits			alarm bits to clear
 *
 */

void CSCMultiWaveTypeAlarm::clear(csc::UINT32 signalId,const multiwave::channelAlarmBits_t &bits)
{
	MW_LOG << "CSCMultiWaveTypeAlarm::clear" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->alarm()->clear(signalId,bits);
	}
}

