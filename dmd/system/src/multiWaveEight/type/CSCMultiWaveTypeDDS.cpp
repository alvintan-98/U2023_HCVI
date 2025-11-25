#include "CSCMultiWaveTypeDDS.h"   
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightCardDDS.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveType.h"

//std

#include <algorithm>
#include <sstream>
#include <iostream>

using namespace std;
using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;


/**
******************************************************************************

@brief CSCMultiWaveTypeDDS

@param CSCMultiWaveType *type

@return 

*****************************************************************************/

CSCMultiWaveTypeDDS::CSCMultiWaveTypeDDS(CSCMultiWaveType *type)
{
	MW_LOG << "CSCMultiWaveTypeDDS::CSCMultiWaveTypeDDS" << (void*)type << MW_LOG_END;

	m_type = type;
}

/**
******************************************************************************

@brief ~CSCMultiWaveTypeDDS

@param 

@return 

*****************************************************************************/

CSCMultiWaveTypeDDS::~CSCMultiWaveTypeDDS()
{
	MW_LOG << "CSCMultiWaveTypeDDS::~CSCMultiWaveTypeDDS"  << MW_LOG_END;

}

/**
******************************************************************************

@brief setRefFrequency

@param csc::UINT32 signalId,multiwave::dds::clock_e clk ,double f

@return

*****************************************************************************/

void CSCMultiWaveTypeDDS::setRefFrequency(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk ,double f)
{
	MW_LOG << "CSCMultiWaveTypeDDS::setRefFrequency" << signalId << (unsigned int)clk << f << MW_LOG_END;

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
		message << "CSCMultiWaveTypeDDS::setRefFrequency: Wrong Clockselection, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->dds()->setRefFrequency(signalId,clk,f);
	}
}

/**
******************************************************************************

@brief powerUpRefClock

@param csc::UINT32 signalId,multiwave::dds::clock_e clk,bool enable

@return

*****************************************************************************/

void CSCMultiWaveTypeDDS::powerUpRefClock(csc::UINT32 signalId,CSC::DMD::CSCClockSelection clk,bool enable)
{
	MW_LOG << "CSCMultiWaveTypeDDS::powerUpRefClock" << signalId << (unsigned int)clk << enable <<  MW_LOG_END;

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
		message << "powerUpRefClock: Wrong Clockselection, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->dds()->powerUpRefClock(signalId,clk,enable);
	}
}

