#include "CSCMultiWaveEightGenerator.h"
#include "CSCMultiWaveTypeGenerator.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightEEPROM.h"
#include "OutputImpl.h"

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;

//TODO dlam: CSC159655, versioning mechanism is not well designed: only cards are versionned, thus contains version specific registers and parameter limits/validation. But some parameters are validated in type layer which is not versioned, thus validation in type is working for one version only. Same issue applies to api docs (not versioned) describing one version only. For now type will only apply to latest version (6 as of now).

/**
******************************************************************************

@brief CSCMultiWaveTypeGenerator

@param CSCRM_ResMapInterface *pRsMap

@return

*****************************************************************************/

CSCMultiWaveTypeGenerator::CSCMultiWaveTypeGenerator(CSCRM_ResMapInterface *pRsMap) : CSCMultiWaveTypeDigitizer(pRsMap)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::CSCMultiWaveTypeGenerator" << (void*)pRsMap << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveTypeGenerator

@param 

@return

*****************************************************************************/

CSCMultiWaveTypeGenerator::~CSCMultiWaveTypeGenerator()
{
	MW_LOG << "CSCMultiWaveTypeGenerator::~CSCMultiWaveTypeGenerator" << MW_LOG_END;
}
/**
******************************************************************************

@brief setAwgHfFilter

@param csc::SignalID signalId,CSCFilterSelections filter

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setAwgHfFilter(csc::SignalID signalId,CSCFilterSelections filter)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgHfFilter" << signalId << (unsigned int)filter << MW_LOG_END;

	// check
	if (F_100_MHZ == filter) {
		std::string const msg("In OutputCtrl()->setHfFilter(): filter value F_100_MHZ is deprecated and is replaced with filter value F_50_MHZ.");
		CSCWarningException exc(msg);
		exc.setFormattedMessage(exc.getFormat(), msg.c_str());
		CSCOutputImpl::getInstance()->output(csc::Warning_T, exc.getMessage().c_str());
		filter = F_50_MHZ;
	}
	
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
		message << "setHfFilter: Wrong filter, valid values are ( " << getEnumerationNames(checkArgs) << ") (depends on board version)";
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setHfFilter(signalId,filter);
		cards[i]->awg()->refresh(signalId);	// temporary fpga fix
	}
}                                                          

/**
******************************************************************************

@brief setAwgHfRange

@param csc::SignalID signalId,double range

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setAwgHfRange(csc::SignalID signalId,double range)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgHfRange" << signalId << range<< MW_LOG_END;

	multiwave::generator::hf::range_t hfRange;
	
/* version 0
      	if(range >=0 && range <= 0.250)
	{
		hfRange = multiwave::generator::hf::R_0P125V;
	}
	else if (range >=0 && range <= 0.5)
	{
		hfRange = multiwave::generator::hf::R_0P5V;
	}
	else if (range >=0 && range <= 1.0)
	{
		hfRange = multiwave::generator::hf::R_1V;
	}
	else if (range >=0 && range <= 3.0)
	{
		hfRange = multiwave::generator::hf::R_3V;
	}
*//* version 0 bis
      	if(range >=0 && range <= 0.550)
	{
		hfRange = multiwave::generator::hf::R_0P125V;
	}
	else if (range >=0 && range <= 1.1)
	{
		hfRange = multiwave::generator::hf::R_0P5V;
	}
	else if (range >=0 && range <= 2.2)
	{
		hfRange = multiwave::generator::hf::R_1V;
	}
	else if (range >=0 && range <= 4.4)
	{
		hfRange = multiwave::generator::hf::R_3V;
	}
	else
	{
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveTypeGenerator::setHfRange() - invalid Range");
		exc.setFormattedMessage(exc.getFormat(), range, 0.0, 3.0);
		THROW_FORMAT(exc);
	}
*/
	// version 3
	if (range < 0 || range > 3.4) { // hw limit is 4.1V but specs limit is 3.4V
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveTypeGenerator::setHfRange() - invalid Range");
		exc.setFormattedMessage(exc.getFormat(), range, 0.0, 3.4);
		THROW_FORMAT(exc);
	}
	else if (range <= 0.5)
		hfRange = multiwave::generator::hf::R_0P5V;
	else if (range <= 1.0)
		hfRange = multiwave::generator::hf::R_1V;
	else if (range <= 2.0)
		hfRange = multiwave::generator::hf::R_2V;
	else
		hfRange = multiwave::generator::hf::R_3P4V;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setHfRange(signalId,hfRange);
		cards[i]->awg()->refresh(signalId);	// temporary fpga fix
	}
}

/**
******************************************************************************

@brief setAwgHfBaseline

@param csc::SignalID signalId,double baseP, double baseN

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setAwgHfBaseline(csc::SignalID signalId,double baseP, double baseN )
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgHfBaseline" << signalId << baseP << baseN << MW_LOG_END;

	// hw limit is 5.0V but specs limit is 3.4V
	if (baseP > 3.4 || baseP < -3.4) {
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveTypeGenerator::setAwgHfBaseline() - invalid HF positive baseline offset");
		exc.setFormattedMessage(exc.getFormat(), baseP, -3.4, 3.4);
		THROW_FORMAT(exc);
	}
	if (baseN > 3.4 || baseN < -3.4) {
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveTypeGenerator::setAwgHfBaseline() - invalid HF negative baseline offset");
		exc.setFormattedMessage(exc.getFormat(), baseN, -3.4, 3.4);
		THROW_FORMAT(exc);
	}

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setHfBaseline(signalId,baseP,baseN);
	}
}

/**
******************************************************************************

@brief setAwgLfFilter

@param csc::SignalID signalId,CSCFilterSelections filter

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setAwgLfFilter(csc::SignalID signalId,CSCFilterSelections filter)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgLfFilter" << signalId << (unsigned int)filter << MW_LOG_END;

	// check
	
	static rtyped_class<CSCFilterSelections> checkArgs[] = 
	{
		rtyped_class<CSCFilterSelections>(BYPASS,"BYPASS"),
		rtyped_class<CSCFilterSelections>(F_1P4_KHZ,"F_1P4_KHZ"),
		rtyped_class<CSCFilterSelections>(F_5_KHZ,"F_5_KHZ"),
		rtyped_class<CSCFilterSelections>(F_10_KHZ,"F_10_KHZ"),
		rtyped_class<CSCFilterSelections>(F_25_KHZ,"F_25_KHZ"),
		rtyped_class<CSCFilterSelections>(F_110_KHZ,"F_110_KHZ"),
		rtyped_class<CSCFilterSelections>()
	};
	
	if(checkEnumerations<CSCFilterSelections>(checkArgs,filter) == false)
	{
		std::ostringstream message;
		message << "setLfFilter: Wrong filter, valid values are ( " << getEnumerationNames(checkArgs) << ") (depends on board version)";
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setLfFilter(signalId,filter);
		cards[i]->awg()->refresh(signalId);	// temporary fpga fix
	}
}

/**
******************************************************************************

@brief setAwgLfRange

@param csc::SignalID signalId,double range

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setAwgLfRange(csc::SignalID signalId,double range)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgLfRange" << signalId << range << MW_LOG_END;

	multiwave::generator::lf::range_t lfRange;
	
	if(range >=0 && range <= 1.25)
	{
		lfRange = multiwave::generator::lf::R_1P25V;
	}
	else if (range >=0 && range <= 2.5)
	{
		lfRange = multiwave::generator::lf::R_2P5V;
	}
	else if (range >=0 && range <= 5)
	{
		lfRange = multiwave::generator::lf::R_5V;
	}
	else if (range >=0 && range <= 10)
	{
		lfRange = multiwave::generator::lf::R_10V;
	}
	else
	{
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveTypeGenerator::setLfRange() - invalid Range");
		exc.setFormattedMessage(exc.getFormat(), range, 0.0, 10.0);
		THROW_FORMAT(exc);
	}
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setLfRange(signalId,lfRange);
		cards[i]->awg()->refresh(signalId);	// temporary fpga fix
	}
}

/**
******************************************************************************

@brief setAwgLfBaseline

@param csc::SignalID signalId,double baseP, double baseN

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setAwgLfBaseline(csc::SignalID signalId,double baseP, double baseN )
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgLfBaseline" << signalId << baseP << baseN << MW_LOG_END;

	if (baseP > 10.0 || baseP < -10.0) {
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveTypeGenerator::setAwgLfBaseline() - invalid LF positive baseline offset");
		exc.setFormattedMessage(exc.getFormat(), baseP, -10.0, 10.0);
		THROW_FORMAT(exc);
	}
	if (baseN > 10.0 || baseN < -10.0) {
		CSCErrorServicesVOutOfRngException exc("CSCMultiWaveTypeGenerator::setAwgLfBaseline() - invalid LF negative baseline offset");
		exc.setFormattedMessage(exc.getFormat(), baseN, -10.0, 10.0);
		THROW_FORMAT(exc);
	}

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setLfBaseline(signalId,baseP,baseN);
	}
}

/**
******************************************************************************

@brief startAwg

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::startAwg(csc::SignalID signalId)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::startAwg" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->start(signalId);
	}
}

/**
******************************************************************************

@brief stopAwg

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::stopAwg(csc::SignalID signalId)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::stopAwg" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->stop(signalId);
	}
}

/**
******************************************************************************

@brief applyAwg

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::applyAwg(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::applyAwg" << signalId << (void*) r << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->apply(signalId,r);
	}
}

/**
******************************************************************************

@brief setGain

@param csc::SignalID signalId,CSC::DMD::CSCSignalPath path,double amplitude,double gain

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setGain(csc::SignalID signalId,CSC::DMD::CSCSignalPath path,double amplitude,double gain)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setGain" << signalId << (void*)path << amplitude << gain << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setGain(signalId, path, amplitude, gain);
	}
}

/**
******************************************************************************

@brief setGain

@param csc::SignalID signalId,double gain

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setGain(csc::SignalID signalId,double gain)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setGain" << signalId << gain << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setGain(signalId, gain);
	}
}

/**
******************************************************************************

@brief armAwg

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::armAwg(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::armAwg" << signalId << (void*) r << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->arm(signalId,r);
	}
}

/**
******************************************************************************

@brief armAwg

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::armAwg(csc::SignalID signalId)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::armAwg" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->arm(signalId);
	}
}

/**
******************************************************************************

@brief measRamDataClk

@param csc::UINT32 signalId,double &f

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::measDacParClk(csc::SignalID signalId,double &f)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::measDacParClk" << signalId << MW_LOG_END;
	
	int			 	boardIndex;
	csc::Channel	channel;
	 
	sigToBrdChan(signalId, "measDacParClk()", boardIndex, channel);
	CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
	
    card->awg()->measDacParClk(channel,f);
}
/**
******************************************************************************

@brief measDacClk

@param csc::UINT32 signalId,double &f

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::measDacClk(csc::SignalID signalId,double &f)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::measDacClk" << signalId << MW_LOG_END;
	
	int			 	boardIndex;
	csc::Channel	channel;
	 
	sigToBrdChan(signalId, "measDacClk()", boardIndex, channel);
	CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
	
    card->awg()->measDacClk(channel,f);
}

/**
 * setMeasDacParClk
 *
 * @param signalId	signalId
 * @param t			t
 *
 */

void CSCMultiWaveTypeGenerator::setMeasDacParClk(csc::UINT32 signalId,double t)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setMeasDacParClk" << signalId << t <<  MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setMeasDacParClk(signalId,t);
	}
}
/**
 * setMeasDacClk
 *
 * @param signalId	signalId
 * @param t			t
 *
 */

void CSCMultiWaveTypeGenerator::setMeasDacClk(csc::UINT32 signalId,double t)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setMeasDacClk" << signalId << t <<  MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setMeasDacClk(signalId,t);
	}	
}

/**
******************************************************************************

@brief setAwgHfClock

@param csc::UINT32 signalId,double &f

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setAwgHfClock(csc::SignalID signalId,bool on)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgHfClock" << signalId << on <<  MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setHfClock(signalId,on);
	}
}

/**
******************************************************************************

@brief setAwgLfClock

@param csc::UINT32 signalId,double &f

@return

*****************************************************************************/

void CSCMultiWaveTypeGenerator::setAwgLfClock(csc::SignalID signalId,bool on)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgLfClock" << signalId << on <<  MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setLfClock(signalId,on);
	}
}
/**
 * setAwgCalibrationGain
 *
 * @param signalId	signalId
 * @param path		signal path
 * @param value		gain
 *
 */

void CSCMultiWaveTypeGenerator::setAwgCalibrationGain(csc::UINT32 signalId,CSCSignalPath path,int value)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgCalibrationGain" << signalId << (int)path << value <<  MW_LOG_END;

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
		message << "setAwgCalibrationGain: Wrong Signalpath, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setCalibrationGain(signalId,path,value);
	}
}
/**
 * write calibration datas to eeprom
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveTypeGenerator::readAwgCalDataFromEeprom(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::readAwgCalDataFromEeprom" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->readCalDataFromEeprom(signalId);
	}
}

/**
 * write calibration datas to eeprom
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveTypeGenerator::writeAwgCalDataToEeprom(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::writeAwgCalDataToEeprom" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->writeCalDataToEeprom(signalId);
		cards[i]->eeprom()->setCalFlags(signalId,multiwave::eeprom::SF_AWG);
	}
}

/**
 * do a software trigger OBSOLETE 
 *
 * @param signalId	signalId
 *
 */

/* OBSOLETE void CSCMultiWaveTypeGenerator::doAwgSoftwareTrigger(csc::SignalID signalId)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::doAwgSoftwareTrigger" << (void*)signalId << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->doSoftwareTrigger(signalId);
	}
} */

/**
 * setAwgCalibrationBaseLinePositiveGain
 *
 * @param signalId	signalId
 * @param path		signal path
 * @param value		gain
 *
 */

void CSCMultiWaveTypeGenerator::setAwgCalibrationBaseLinePositiveGain(csc::UINT32 signalId,CSCSignalPath path,int value)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgCalibrationBaseLinePositiveGain" << signalId << (int)path << value <<  MW_LOG_END;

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
		message << "setAwgCalibrationBaseLinePositiveGain: Wrong Signalpath, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setCalibrationBaseLineGain(signalId,path,true,value);
	}
}

/**
 * setAwgCalibrationBaseLinePositiveOffset
 *
 * @param signalId	signalId
 * @param path		signal path
 * @param value		offset
 *
 */

void CSCMultiWaveTypeGenerator::setAwgCalibrationBaseLinePositiveOffset(csc::UINT32 signalId,CSCSignalPath path,int value)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgCalibrationBaseLinePositiveOffset" << signalId << (int)path << value <<  MW_LOG_END;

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
		message << "setAwgCalibrationBaseLinePositiveOffset: Wrong Signalpath, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setCalibrationBaseLineOffset(signalId,path,true,value);
	}
}
/**
 * setAwgCalibrationBaseLineNegativeGain
 *
 * @param signalId	signalId
 * @param path		signal path
 * @param value		gain
 *
 */

void CSCMultiWaveTypeGenerator::setAwgCalibrationBaseLineNegativeGain(csc::UINT32 signalId,CSCSignalPath path,int value)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgCalibrationBaseLineNegativeGain" << signalId << (int)path << value <<  MW_LOG_END;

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
		message << "setAwgCalibrationBaseLineNegativeGain: Wrong Signalpath, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setCalibrationBaseLineGain(signalId,path,false,value);
	}
}

/**
 * setAwgCalibrationBaseLineNegativeOffset
 *
 * @param signalId	signalId
 * @param path		signal path
 * @param value		offset
 *
 */

void CSCMultiWaveTypeGenerator::setAwgCalibrationBaseLineNegativeOffset(csc::UINT32 signalId,CSCSignalPath path,int value)
{
	MW_LOG << "CSCMultiWaveTypeGenerator::setAwgCalibrationBaseLineNegativeOffset" << signalId << (int)path << value <<  MW_LOG_END;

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
		message << "setAwgCalibrationBaseLineNegativeOffset: Wrong Signalpath, valid values are ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->awg()->setCalibrationBaseLineOffset(signalId,path,false,value);
	}
}

