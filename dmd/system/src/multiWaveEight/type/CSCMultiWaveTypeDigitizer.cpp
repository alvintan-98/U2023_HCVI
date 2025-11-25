#include "CSCMultiWaveTypeDigitizer.h"
#include "CSCMultiWaveEightCardClock.h"
#include "CSCMultiWaveEightDigitizer.h"
#include <stdio.h>
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightEEPROM.h"
#include "OutputImpl.h"

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;

//TODO dlam: CSC159655, versioning mechanism is not well designed: only cards are versionned, thus contains version specific registers and parameter limits/validation. But some parameters are validated in type layer which is not versioned, thus validation in type is working for one version only. Same issue applies to api docs (not versioned) describing one version only. For now type will only apply to latest version (6 as of now).

CSCMultiWaveTypeDigitizer::osrFiltersMap_t *CSCMultiWaveTypeDigitizer::m_osrFiltersMap = NULL;

/**
******************************************************************************

@brief CSCMultiWaveTypeDigitizer

@param CSCMultiWaveType *type

@return

*****************************************************************************/

CSCMultiWaveTypeDigitizer::CSCMultiWaveTypeDigitizer(CSCRM_ResMapInterface *pRsMap) : CSCMultiWaveEightSuperType(pRsMap)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::CSCMultiWaveTypeDigitizer" << (void*)pRsMap  << MW_LOG_END;

	initOSRfilterMap();
}

/**
******************************************************************************

@brief ~CSCMultiWaveTypeDigitizer

@param

@return

*****************************************************************************/

CSCMultiWaveTypeDigitizer::~CSCMultiWaveTypeDigitizer()
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::~CSCMultiWaveTypeDigitizer" << MW_LOG_END;

	delete m_osrFiltersMap;
	m_osrFiltersMap = NULL;
}

/**
******************************************************************************

@brief initOSRfilterMap

@param

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::initOSRfilterMap()
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::initOSRfilterMap" << MW_LOG_END;

	if (!m_osrFiltersMap)
	{
		OSRFilterRow_t filters[] = {
			// CSC127784 mode by4 Partial Filter={4,1,1} cannot be supported on MW
			//{4,  1, 1},
			{4,  1, 2},
			{4,  2, 1},
			{4,  2, 2},
			{4,  4, 1},
			{4,  4, 2},
			{4,  8, 1},
			{4,  8, 2},
			{4, 16, 1},
			{4, 16, 2},
			{4, 32, 1},
			{4, 32, 2},
		};

		unsigned int osrFilterRowCount = sizeof(filters) / sizeof(OSRFilterRow_t);
		m_osrFiltersMap = new osrFiltersMap_t;
		for (unsigned int idx = 0; idx < osrFilterRowCount; ++idx)
		{
			OSRFilterRow_t &row = filters[idx];
			unsigned int product = row.f1 * row.f2 * row.f3;
			(*m_osrFiltersMap)[product].push_back(row);
		}
	}
}

/**
******************************************************************************

@brief isOSRPartial

@param OSRFilterRow_t &filterRow

@return bool

*****************************************************************************/

bool CSCMultiWaveTypeDigitizer::isOSRPartial(OSRFilterRow_t &filterRow)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::isOSRPartial" << MW_LOG_END;
	return filterRow.f3 == 1;
}

/**
******************************************************************************

@brief getAcpStatus

@param csc::UINT32 signalId,multiwave::digitizer::status_t &status

return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::getAcpStatus(csc::UINT32 signalId,CSCRunStatus &status)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::getAcpStatus" << signalId << (unsigned int)status << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	 
	sigToBrdChan(signalId, "getStatus()", boardIndex, channel);
	CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
	
    card->acp()->getStatus(channel,status); 
}

/**
******************************************************************************

@brief setAcpLfOSRMode

@param csc::SignalID signalId,multiwave::digitizer::lf::osrDivider_t divider,multiwave::digitizer::lf::osrMode_t mode

return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::setAcpLfOSRMode(csc::SignalID signalId,unsigned int divider,CSCFilterTypeSettings mode)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpLfOSRMode" << signalId << (unsigned int)divider << (unsigned int)mode << MW_LOG_END;

 	// check divider
	static rtyped_class<unsigned int> checkArgs[] = {
		// CSC127784 mode by4 Partial Filter={4,1,1} cannot be supported on MW
		//rtyped_class<unsigned int>(  4,   "4"),
		rtyped_class<unsigned int>(  8,   "8"),
		rtyped_class<unsigned int>( 16,  "16"),
		rtyped_class<unsigned int>( 32,  "32"),
		rtyped_class<unsigned int>( 64,  "64"),
		rtyped_class<unsigned int>(128, "128"),
		rtyped_class<unsigned int>(256, "256"),
		rtyped_class<unsigned int>()
	};

	if (!checkEnumerations<unsigned int>(checkArgs, divider)) {
		std::ostringstream msg;
		msg << "setLfOSRMode: Wrong Divider, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		CSCErrorMultiWaveException exc(msg.str());
		exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
		THROW_FORMAT(exc);
	}

   // check mode
	static rtyped_class<CSCFilterTypeSettings> checkArgsMode[] = {
		rtyped_class<CSCFilterTypeSettings>(  FULLY_FILTERED,   "FULLY_FILTERED"),
		rtyped_class<CSCFilterTypeSettings>(PARTIAL_FILTERED, "PARTIAL_FILTERED"),
		rtyped_class<CSCFilterTypeSettings>()
	};
	
	if (!checkEnumerations<CSCFilterTypeSettings>(checkArgsMode, mode)) {
		std::ostringstream msg;
		msg << "setLfOSRMode: Wrong Mode, valid values are ( " << getEnumerationNames(checkArgsMode) << ")";
		CSCErrorMultiWaveException exc(msg.str());
		exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
		THROW_FORMAT(exc);
	}

	osrFiltersMapIt_t pIt = m_osrFiltersMap->find(divider);
	if (pIt == m_osrFiltersMap->end()) {
		std::ostringstream msg;
		msg << "setLfOSRMode: Invalid combination Divider=" << divider << " / OSRMode=" << checkArgsMode[mode].type() << ".";
		CSCErrorMultiWaveException exc(msg.str());
		exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
		THROW_FORMAT(exc);
	}

	osrFilterVector_t filterVector = pIt->second;
	if (filterVector.empty()) {
		std::ostringstream msg;
		msg << "setLfOSRMode: Invalid combination Divider=" << divider << " / OSRMode=" << checkArgsMode[mode].type() << ".";
		CSCErrorMultiWaveException exc(msg.str());
		exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
		THROW_FORMAT(exc);
	}
	
	OSRFilterRow_t *filter = NULL;
	for (unsigned int idx(0), len(filterVector.size()); idx < len; ++idx) {
		OSRFilterRow_t &filterRow = filterVector[idx];
		if (( isOSRPartial(filterRow) && mode == PARTIAL_FILTERED) ||
		    (!isOSRPartial(filterRow) && mode ==   FULLY_FILTERED))
			filter = &filterRow;
	}

	if (!filter) {
		std::ostringstream msg;
		msg << "setLfOSRMode: Invalid combination Divider=" << divider << " / OSRMode=" << checkArgsMode[mode].type() << ".";
		CSCErrorMultiWaveException exc(msg.str());
		exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
		THROW_FORMAT(exc);
	}

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	for (csc::UINT32 idx = 0; idx < cardCount; ++idx)
		cards[idx]->acp()->setLfOSRMode(signalId, filter->f1, filter->f2, filter->f3);
}

/**
******************************************************************************

@brief startAcp

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::startAcp(csc::SignalID signalId)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::startAcp" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->start(signalId);
	}
}

/**
******************************************************************************

@brief stopAcp

@param csc::SignalID signalId

return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::stopAcp(csc::SignalID signalId)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::stopAcp" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->stop(signalId);
	}
}

/**
******************************************************************************

@brief setAcpHfLowPassFilter

@param csc::SignalID signalId, CSCFilterSelection filter

return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::setAcpHfLowPassFilter(csc::SignalID signalId, CSCFilterSelections filter)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpHfLowPassFilter" << signalId << (unsigned int)filter << MW_LOG_END;

	// check
	
	static rtyped_class<CSCFilterSelections> checkArgs[] = 
	{
		rtyped_class<CSCFilterSelections>(BYPASS,"BYPASS"),
		rtyped_class<CSCFilterSelections>(F_1P2_MHZ,"F_1P2_MHZ"),
		rtyped_class<CSCFilterSelections>(F_12_MHZ,"F_12_MHZ"),
		rtyped_class<CSCFilterSelections>(F_50_MHZ,"F_50_MHZ"),
		rtyped_class<CSCFilterSelections>()
	};
	
	if(checkEnumerations<CSCFilterSelections>(checkArgs,filter) == false)
	{
		std::ostringstream message;
		message << "setHfLowPassFilter: Wrong filter, valid values are ( " << getEnumerationNames(checkArgs) << ") (depends on board version)";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setHfLowPassFilter(signalId,filter);
	}
}

/**
******************************************************************************

@brief setAcpHfRange

@param csc::SignalID signalId,double range

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::setAcpHfRange(csc::SignalID signalId,double range  ,CSCChannelConfiguration mode )
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpHfRange" << signalId << range << MW_LOG_END;

	// check
	
	static rtyped_class<CSCChannelConfiguration> checkArgs[] = 
	{
		rtyped_class<CSCChannelConfiguration>(DIFFERENTIAL,"DIFFERENTIAL"),
		rtyped_class<CSCChannelConfiguration>(SINGLE_ENDED,"SINGLE_ENDED"),
		rtyped_class<CSCChannelConfiguration>()
	};
	
	if(checkEnumerations<CSCChannelConfiguration>(checkArgs,mode) == false)
	{
		std::ostringstream message;
		message << "setHfRange: Wrong mode, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
		
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setHfRange(signalId, range , mode );
	}
}

/**
******************************************************************************

@brief setAcpHfInputTermination

@param csc::SignalID signalId,CSCChannelConfiguration mode

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::setAcpHfInputTermination(csc::SignalID signalId,CSCChannelConfiguration mode)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpHfInputTermination" << signalId << (unsigned int)mode << MW_LOG_END;

	// check
	
	static rtyped_class<CSCChannelConfiguration> checkArgs[] = 
	{
		rtyped_class<CSCChannelConfiguration>(DIFFERENTIAL,"DIFFERENTIAL"),
		rtyped_class<CSCChannelConfiguration>(SINGLE_ENDED,"SINGLE_ENDED"),
		rtyped_class<CSCChannelConfiguration>()
	};
	
	if(checkEnumerations<CSCChannelConfiguration>(checkArgs,mode) == false)
	{
		std::ostringstream message;
		message << "setHfInputTermination: Wrong mode, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setHfInputTermination(signalId,mode);
	}
}

/**
******************************************************************************

@brief setAcpHfTermMinus

@param csc::SignalID signalId,multiwave::digitizer::hf::termination_t term

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::setAcpHfTermMinus(csc::SignalID signalId,CSCDIGHighFreqTermination term)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpHfTermMinus" << signalId << (unsigned int)term << MW_LOG_END;

	// check
	
	static rtyped_class<CSCDIGHighFreqTermination> checkArgs[] = 
	{
		rtyped_class<CSCDIGHighFreqTermination>(DIG_HF_TERMINATION_50,"DIG_HF_TERMINATION_50"),
		rtyped_class<CSCDIGHighFreqTermination>(DIG_HF_TERMINATION_500,"DIG_HF_TERMINATION_500"),
		rtyped_class<CSCDIGHighFreqTermination>()
	};
	
	if(checkEnumerations<CSCDIGHighFreqTermination>(checkArgs,term) == false)
	{
		std::ostringstream message;
		message << "setHfTermMinus: Wrong termination, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setHfTermMinus(signalId,term);
	}
}

/**
******************************************************************************

@brief setAcpHfTermPlus

@param csc::SignalID signalId,multiwave::digitizer::hf::termination_t term

return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::setAcpHfTermPlus(csc::SignalID signalId,CSCDIGHighFreqTermination term)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpHfTermPlus" << signalId << (unsigned int)term << MW_LOG_END;

	// check
	
	static rtyped_class<CSCDIGHighFreqTermination> checkArgs[] = 
	{
		rtyped_class<CSCDIGHighFreqTermination>(DIG_HF_TERMINATION_50,"DIG_HF_TERMINATION_50"),
		rtyped_class<CSCDIGHighFreqTermination>(DIG_HF_TERMINATION_500,"DIG_HF_TERMINATION_500"),
		rtyped_class<CSCDIGHighFreqTermination>()
	};
	
	if(checkEnumerations<CSCDIGHighFreqTermination>(checkArgs,term) == false)
	{
		std::ostringstream message;
		message << "setHfTermPlus: Wrong termination, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setHfTermPlus(signalId,term);
	}
}

/**
******************************************************************************

@brief setAcpLfLowPassFilter

@param csc::SignalID signalId, CSCFilterSelection filter

return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::setAcpLfLowPassFilter(csc::SignalID signalId, CSCFilterSelections filter)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpLfLowPassFilter" << signalId << (unsigned int)filter << MW_LOG_END;

	// check
	if (F_22_KHZ == filter) {
		std::string const msg("In InputCtrl()->setLfLowPassFilter(): filter value F_22_KHZ is deprecated and is replaced with filter value F_25_KHZ.");
		CSCWarningException exc(msg);
		exc.setFormattedMessage(exc.getFormat(), msg.c_str());
		CSCOutputImpl::getInstance()->output(csc::Warning_T, exc.getMessage().c_str());
		filter = F_25_KHZ;
	}

	static rtyped_class<CSCFilterSelections> checkArgs[] = 
	{
		rtyped_class<CSCFilterSelections>(BYPASS,"BYPASS"),
		rtyped_class<CSCFilterSelections>(NOTCH,"NOTCH"),
		rtyped_class<CSCFilterSelections>(F_25_KHZ,"F_25_KHZ"),
		rtyped_class<CSCFilterSelections>(F_100_KHZ,"F_100_KHZ"),
		rtyped_class<CSCFilterSelections>(F_250_KHZ,"F_250_KHZ"),
		rtyped_class<CSCFilterSelections>()
	};
	
	if(checkEnumerations<CSCFilterSelections>(checkArgs,filter) == false)
	{
		std::ostringstream message;
		message << "setLfLowPassFilter: Wrong filter, valid values are ( " << getEnumerationNames(checkArgs) << ") (depends on board version)";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setLfLowPassFilter(signalId,filter);
	}
}

/**
******************************************************************************

@brief setAcpLfRange

@param csc::SignalID signalId,double range

@return

*****************************************************************************/
  
void CSCMultiWaveTypeDigitizer::setAcpLfRange(csc::SignalID signalId,double range,CSCChannelConfiguration mode )
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpLfRange" << signalId << range << MW_LOG_END;
	
	// check
	
	static rtyped_class<CSCChannelConfiguration> checkArgs[] = 
	{
		rtyped_class<CSCChannelConfiguration>(DIFFERENTIAL,"DIFFERENTIAL"),
		rtyped_class<CSCChannelConfiguration>(SINGLE_ENDED,"SINGLE_ENDED"),
		rtyped_class<CSCChannelConfiguration>()
	};
	
	if(checkEnumerations<CSCChannelConfiguration>(checkArgs,mode) == false)
	{
		std::ostringstream message;
		message << "setLfRange: Wrong mode, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setLfRange(signalId, range, mode);
	}
}
/**
******************************************************************************

@brief applyAcp

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::applyAcp(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::applyAcp" << signalId << (void*)r << MW_LOG_END;

	if(!r)
	{		
		std::ostringstream message;

		message << "apply (arm): Error, @parameter CSCMultiWaveRipples* is NULL!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	if(!dynamic_cast<CSCMultiWaveArbitraryWave*>(r))
	{
		std::ostringstream message;

		message << "apply (arm): Error, @parameter CSCMultiWaveRipples* is not a CSCMultiWaveArbitraryWave!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->apply(signalId,r);
	}
}

/**
******************************************************************************

@brief setup DIG clock path

@param csc::SignalID signalId, CSCSignalPath path, bool isReset

@return

*****************************************************************************/
void CSCMultiWaveTypeDigitizer::setAcpClockPath(csc::SignalID signalId, CSCSignalPath path, bool isReset)
{
  MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpClockPath" << signalId << (unsigned int)path << isReset << MW_LOG_END;

  // check
  static rtyped_class<CSCSignalPath> checkArgs[] = {
    rtyped_class<CSCSignalPath>(LOW_FREQUENCY, "LOW_FREQUENCY"),
    rtyped_class<CSCSignalPath>(HIGH_FREQUENCY, "HIGH_FREQUENCY"),
    rtyped_class<CSCSignalPath>()
  };

  if (!checkEnumerations<CSCSignalPath>(checkArgs, path)) {
    std::ostringstream message;
    message << "setAcpClockPath: Wrong Signalpath, valid values are ( " << getEnumerationNames(checkArgs) << ")";
    CSCErrorMultiWaveException exc(message.str());
    exc.setFormattedMessage(exc.getFormat(), message.str().c_str());
    throw exc;
  }

  multiWaveCards_t cards = getCards();
  csc::UINT32 cardCount = getCardCount();
  for(csc::UINT32 idx(0); idx < cardCount; ++idx)
    cards[idx]->acp()->clockPath(signalId, path, isReset);
}

/**
******************************************************************************

@brief armDIG

@param csc::SignalID signalId,CSCSignalPath path

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::armAcp(csc::SignalID signalId,CSCSignalPath path)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::armAcp" << signalId << (unsigned int)path << MW_LOG_END;

	// check
	
	static rtyped_class<CSCSignalPath> checkArgs[] = 
	{
		rtyped_class<CSCSignalPath>(LOW_FREQUENCY,"LOW_FREQUENCY"),
		rtyped_class<CSCSignalPath>(HIGH_FREQUENCY,"HIGH_FREQUENCY"),
		rtyped_class<CSCSignalPath>()
	};
	
	if(checkEnumerations<CSCSignalPath>(checkArgs,path) == false)
	{
		std::ostringstream message;
		message << "arm: Wrong Signalpath, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->arm(signalId,path);
	}
}

/**
******************************************************************************

@brief armDIG

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::armAcp(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::armAcp" << signalId << (void*)r << MW_LOG_END;

	applyAcp(signalId,r);
	armAcp(signalId,((CSCMultiWaveArbitraryWave*)r)->getPath());
}

/**
******************************************************************************

@brief powerUpLf

@param csc::SignalID signalId,bool powerUp

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::powerUpLf(csc::SignalID signalId,bool powerUp)
 {
 	 MW_LOG << "CSCMultiWaveTypeDigitizer::powerUp" << signalId << powerUp << MW_LOG_END;
	 
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->powerUpLf(signalId,powerUp);
	}
 }
 
 /**
******************************************************************************

@brief measAdcParClk

@param csc::UINT32 signalId,double &f

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::measAdcParClk(csc::SignalID signalId,double &f)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::measAdcParClk" << signalId << MW_LOG_END;
	
	int			 	boardIndex;
	csc::Channel	channel;
	 
	sigToBrdChan(signalId, "measAdcParClk()", boardIndex, channel);
	CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
	
    card->acp()->measAdcParClk(channel,f);
}
/**
******************************************************************************

@brief measAdcClk

@param csc::UINT32 signalId,double &f

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::measAdcClk(csc::SignalID signalId,double &f)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::measAdcClk" << signalId << MW_LOG_END;
	
	int			 	boardIndex;
	csc::Channel	channel;
	 
	sigToBrdChan(signalId, "measAdcClk()", boardIndex, channel);
	CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
	
    card->acp()->measAdcClk(channel,f);
}

void CSCMultiWaveTypeDigitizer::setMeasAdcParClk(csc::UINT32 signalId,double f)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setMeasAdcParClk" << signalId << f << MW_LOG_END;
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setMeasAdcParClk(signalId,f);
	}
}

void CSCMultiWaveTypeDigitizer::setMeasAdcClk(csc::UINT32 signalId,double f)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setMeasAdcClk" << signalId << f << MW_LOG_END;
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setMeasAdcClk(signalId,f);
	}
}

/**
******************************************************************************

@brief setAcpHfClock

@param csc::UINT32 signalId,double &f

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::setAcpHfClock(csc::SignalID signalId,bool on)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpHfClock" << signalId << on <<  MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setHfClock(signalId,on);
	}
}

/**
******************************************************************************

@brief setAcpLfClock

@param csc::UINT32 signalId,double &f

@return

*****************************************************************************/

void CSCMultiWaveTypeDigitizer::setAcpLfClock(csc::SignalID signalId,bool on)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpLfClock" << signalId << on <<  MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setLfClock(signalId,on);
	}
}

/**
 * reset acp lf
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveTypeDigitizer::resetAcpLf(csc::SignalID signalId)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::resetAcpLf" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->resetLf(signalId);
	}
}

/**
 * setAcpCalibrationGain
 *
 * @param signalId	signalId
 * @param path		signal path
 * @param value     gain
 *
 */

void CSCMultiWaveTypeDigitizer::setAcpCalibrationGain(csc::UINT32 signalId,CSCSignalPath path,int value)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpCalibrationGain" << signalId << (int)path << value << MW_LOG_END;

	// check
	
	static rtyped_class<CSCSignalPath> checkArgs[] = 
	{
		rtyped_class<CSCSignalPath>(LOW_FREQUENCY,"LOW_FREQUENCY"),
		rtyped_class<CSCSignalPath>(HIGH_FREQUENCY,"HIGH_FREQUENCY"),
		rtyped_class<CSCSignalPath>()
	};
	
	if(checkEnumerations<CSCSignalPath>(checkArgs,path) == false)
	{
		std::ostringstream message;
		message << "setAcpCalibrationGain: Wrong Signalpath, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setCalibrationGain(signalId,path,value);
	}
}

/**
 * setAcpCalibrationOffset
 *
 * @param signalId	signalId
 * @param path		signal path
 * @param value     offset
 *
 */

void CSCMultiWaveTypeDigitizer::setAcpCalibrationOffset(csc::UINT32 signalId,CSCSignalPath path,int value)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::setAcpCalibrationOffset" << signalId << (int)path << value << MW_LOG_END;

	// check
	
	static rtyped_class<CSCSignalPath> checkArgs[] = 
	{
		rtyped_class<CSCSignalPath>(LOW_FREQUENCY,"LOW_FREQUENCY"),
		rtyped_class<CSCSignalPath>(HIGH_FREQUENCY,"HIGH_FREQUENCY"),
		rtyped_class<CSCSignalPath>()
	};
	
	if(checkEnumerations<CSCSignalPath>(checkArgs,path) == false)
	{
		std::ostringstream message;
		message << "setAcpCalibrationOffset: Wrong Signalpath, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	//
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->setCalibrationOffset(signalId,path,value);
	}
}
/**
 * readAcpCalDataFromEeprom
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveTypeDigitizer::readAcpCalDataFromEeprom(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::readAcpCalDataFromEeprom" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->readCalDataFromEeprom(signalId);
	}
}

/**
 * writeAcpCalDataToEeprom
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveTypeDigitizer::writeAcpCalDataToEeprom(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::writeAcpCalDataToEeprom" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->acp()->writeCalDataToEeprom(signalId);
		cards[i]->eeprom()->setCalFlags(signalId,multiwave::eeprom::SF_ACP);
	}
}

/**
 * wait for acp caputre finish
 *
 * @param signalId	signalId
 * @param loopCount	timeout in ms / cards
 *
 * @retrun true if timeout
 *
 */

bool CSCMultiWaveTypeDigitizer::waitForAcpCaptureFinish(csc::UINT32 signalId,csc::UINT32 loopCount)
{
	MW_LOG << "CSCMultiWaveTypeDigitizer::waitForAcpCaptureFinish" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		if(cards[i]->acp()->waitForCaptureFinish(signalId,loopCount) == false)
		{
			return false;	// timeout
		}
	}
	
	return true;
}

/**
******************************************************************************

@brief enableOutputClock

@param csc::UINT32 signalId, bool enable

@return

*****************************************************************************/
void CSCMultiWaveTypeDigitizer::enableOutputClock(csc::UINT32 signalId, bool enable)
{
  MW_LOG << "CSCMultiWaveTypeDigitizer::enableOutputClock" << signalId << enable << MW_LOG_END;

  multiWaveCards_t cards = getCards();
  csc::UINT32 cardCount = getCardCount();
  for (csc::UINT32 idx(0); idx < cardCount; ++idx)
    cards[idx]->clock()->enableOutputClock(signalId, enable);
}
