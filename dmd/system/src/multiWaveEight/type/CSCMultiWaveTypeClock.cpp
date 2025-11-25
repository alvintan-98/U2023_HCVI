#include "CSCMultiWaveTypeClock.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightCardClock.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveType.h"

#include <sstream>

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;

/**
******************************************************************************

@brief CSCMultiWaveTypeClock

@param CSCMultiWaveType *type

@return

*****************************************************************************/

CSCMultiWaveTypeClock::CSCMultiWaveTypeClock(CSCMultiWaveType *type)
{
	MW_LOG << "CSCMultiWaveTypeClock::CSCMultiWaveTypeClock" << (void*)type << MW_LOG_END;
	
	m_type = type;
}

/**
******************************************************************************

@brief ~CSCMultiWaveTypeClock

@param 

@return

*****************************************************************************/

CSCMultiWaveTypeClock::~CSCMultiWaveTypeClock()
{
	MW_LOG << "CSCMultiWaveTypeClock::~CSCMultiWaveTypeClock" << MW_LOG_END;
}

/**
******************************************************************************

@brief setClockDivider

@param csc::UINT32 signalId,multiwave::dds::clock_e clk,unsigned int divider

@return

*****************************************************************************/

void CSCMultiWaveTypeClock::setClockDivider(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk,unsigned int divider)
{
	MW_LOG << "CSCMultiWaveTypeClock::setClockDivider" << signalId  << (unsigned int) clk << divider << MW_LOG_END;

	// check
	
	static rtyped_class<CSCClockSelection> checkArgs[] = 
	{
		rtyped_class<CSCClockSelection>(CLOCK_1,"CLOCK_1"),
		rtyped_class<CSCClockSelection>(CLOCK_2,"CLOCK_2"),
		rtyped_class<CSCClockSelection>()
	};
	
	if(checkEnumerations<CSCClockSelection>(checkArgs,clk) == false)
	{
		std::ostringstream message;
		message << "setClockDivider: Wrong Clockselection, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->clock()->setClockDivider(signalId,clk,divider);
	}
}

/**
******************************************************************************

@brief setClockEnable

@param csc::UINT32 signalId,bool enable

@return

*****************************************************************************/

void CSCMultiWaveTypeClock::setClockEnable(csc::UINT32 signalId,bool enable)
{
	MW_LOG << "CSCMultiWaveType::setClockEnable" << signalId << enable << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->clock()->setClockEnable(signalId,enable);
	}
}

