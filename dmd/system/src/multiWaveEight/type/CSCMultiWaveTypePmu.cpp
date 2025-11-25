// mw

#include "CSCMultiWaveType.h"
#include "CSCMultiWaveTypePmu.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightCardPmu.h"
#include <stdio.h>
#include "CSCMultiWaveEightEEPROM.h"

//std

#include <algorithm>

using namespace CSC::DMD;

using namespace multiwave;
using namespace multiwave::pmu;

/**
******************************************************************************

@brief CSCMultiWaveTypePmu

@param CSCMultiWaveType *type

@return 

*****************************************************************************/

CSCMultiWaveTypePmu::CSCMultiWaveTypePmu(CSCMultiWaveType *type)
{
	MW_LOG << "CSCMultiWaveTypePmu::CSCMultiWaveTypePmu" << (void*)type << MW_LOG_END;

	m_type		= type;
}

/**
******************************************************************************

@brief ~CSCMultiWaveTypePmu

@param 

@return 

*****************************************************************************/

CSCMultiWaveTypePmu::~CSCMultiWaveTypePmu()
{
	MW_LOG << "CSCMultiWaveTypePmu::~CSCMultiWaveTypePmu" << MW_LOG_END;
}

/**
******************************************************************************

@brief setForceMode

@param csc::UINT32 signalId,const CSC::DMD::CSCForceMode mode

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::setForceMode(csc::UINT32 signalId,const CSC::DMD::CSCForceMode mode)
{
	MW_LOG << "CSCMultiWaveTypePmu::setForceMode" << signalId << (unsigned int)mode << MW_LOG_END;

	switch (mode)
	{
		case IFVM: break;
		case VFIM: break;
		case IFIM: break;
		case VFVM: break;
		
		default:	
					std::ostringstream message;
			
					message << "setForceMode: wrong mode (only IFVM, VFIM, IFIM, VFVM are valid)!";
				
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());
			
					throw e;
	}

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setForceMode(signalId,mode);
	}
}

/**
******************************************************************************

@brief setVForce

@param csc::UINT32 signalId,double voltage,double range

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::setVForce(csc::UINT32 signalId,double voltage,double range)
{
	MW_LOG << "CSCMultiWaveTypePmu::setVForce" << signalId << voltage << range << MW_LOG_END;

	// data spec is -4.4..14.4 but hw spec is -5..15, restrict to data specs in type only
	if (range > 14.4 || range < -4.4) {
		std::ostringstream msg;
		msg << "setVForce: Invalid Range " << range << "V. Valid range is between +14.4V and -4.4V.";
		CSCErrorMultiWaveException exc(msg.str());
		exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
		THROW_FORMAT(exc);
	}

	multiWaveCards_t cards = m_type->getCards();
	csc::UINT32 cardCount = m_type->getCardCount();
	for (csc::UINT32 idx = 0; idx < cardCount; ++idx) {
		CSCMultiWaveEightCardPmu *pmu = cards[idx]->pmu();

		// check
		bool rangeOk;
		multiwave::pmu::range_voltage eRange = pmu->rangeVoltageToEnum(range, &rangeOk);
		if (!rangeOk ||
		    (rangeOk && ((PMU_V15v  == eRange && (voltage > 14.4 || voltage < -4.4)) ||
		                 (PMU_V7p5v == eRange && (voltage > 7.5 || voltage < -2.5)) || // v7
		                 (PMU_V15v  != eRange && PMU_V7p5v != eRange)))) {
			std::ostringstream msg;
			msg << "setVForce: Invalid Range " << range << "V or Force Voltage " << voltage << "V. Valid range and force voltage are between +14.4V and -4.4V.";
			CSCErrorMultiWaveException exc(msg.str());
			exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
			THROW_FORMAT(exc);
		}

		double r = pmu->rangeEnumToVoltage(eRange);
		csc::UINT32 voltageInt = pmu->voltageDoubleTo32(voltage, r);

		// set
		pmu->setVForce(signalId, voltageInt, eRange);
	} 
}

/**
******************************************************************************

@brief setIForce

@param csc::UINT32 signalId,double current,double range

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::setIForce(csc::UINT32 signalId,double current,double range)
{
	MW_LOG << "CSCMultiWaveTypePmu::setIForce" << signalId << current << range << MW_LOG_END;
	
	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		CSCMultiWaveEightCard *card = cards[i];
	
		// check
	
		bool rangeOk;
		multiwave::pmu::range_current eRange = card->pmu()->rangeCurrentToEnum(range,&rangeOk);
		
		if(rangeOk == false)
		{
			std::ostringstream message;

			message << "setIForce: Invalid Range!\n";
	
			CSCErrorMultiWaveException e(message.str());
			e.setFormattedMessage(e.getFormat(), message.str().c_str());

			throw e;
		}
			
		double r = card->pmu()->rangeEnumToCurrent( eRange );
		if (current > r || current < -r) {
			char const msg[] = "setIForce: Current value out of Range!";
			CSCErrorMultiWaveException exc(msg);
			exc.setFormattedMessage(exc.getFormat(), msg);
			THROW_FORMAT(exc);
		}

		csc::UINT32 forceInt = card->pmu()->forceDoubleTo32(current,r);
	
	    // set
		
		cards[i]->pmu()->setIRange(signalId,eRange);
		cards[i]->pmu()->setIForce(signalId,forceInt,eRange);
	}
}

/**
******************************************************************************

@brief setVClampPositive

@param csc::UINT32 signalId,double pClamp

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::setVClampPositive(csc::UINT32 signalId,double pClamp)
{
	MW_LOG << "CSCMultiWaveTypePmu::setVClampPositive" << signalId << pClamp << MW_LOG_END;

	// check
	if (pClamp < -1e-10 || pClamp > (15.0 + 1e-10)) { // should not be 1e-10 but 1/2 LSB
		std::ostringstream msg;
		msg << "setVClampPositive: Clamp " << pClamp << " is out of range of 0V to 15V!";
		CSCErrorMultiWaveException exc(msg.str());
		exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
		THROW_FORMAT(exc);
	}

	multiWaveCards_t cards = m_type->getCards();
	csc::UINT32 cardCount = m_type->getCardCount();
	for (csc::UINT32 idx = 0; idx < cardCount; ++idx) {
		CSCMultiWaveEightCardPmu *pmu = cards[idx]->pmu();
		csc::UINT32 ipClamp = pmu->pclampDoubleTo32(pClamp);
		pmu->setVClampPositive(signalId, ipClamp);
	}
}

/**
******************************************************************************

@brief setVClampNegative

@param csc::UINT32 signalId,double nClamp

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::setVClampNegative(csc::UINT32 signalId,double nClamp)
{
	MW_LOG << "CSCMultiWaveTypePmu::setVClampNegative" << signalId << nClamp << MW_LOG_END;

	// check
	if (nClamp > 1e-10 || nClamp < (-5.0 - 1e-10)) { // should not be 1e-10 but 1/2 LSB
		std::ostringstream msg;
		msg << "setVClampNegative: Clamp " << nClamp << " is out of range of -5V to 0V!";
		CSCErrorMultiWaveException exc(msg.str());
		exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
		THROW_FORMAT(exc);
	}

	multiWaveCards_t cards = m_type->getCards();
	csc::UINT32 cardCount = m_type->getCardCount();
	for (csc::UINT32 idx = 0; idx < cardCount; ++idx) {
		CSCMultiWaveEightCardPmu *pmu = cards[idx]->pmu();
		csc::UINT32 inClamp = pmu->nclampDoubleTo32(nClamp);
		pmu->setVClampNegative(signalId, inClamp);
	}
}

/**
******************************************************************************

@brief turnOn

@param csc::UINT32 signalId

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::turnOn(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypePmu::turnOn" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->turnOn(signalId);
	}
}

/**
******************************************************************************

@brief turnOff

@param csc::UINT32 signalId

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::turnOff(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypePmu::turnOff" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->turnOff(signalId);
	}
}

/**
******************************************************************************

@brief linkFS

@param csc::UINT32 signalId,bool on

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::linkFS(csc::UINT32 signalId,bool on)
{
	MW_LOG << "CSCMultiWaveTypePmu::linkFS" << signalId << MW_LOG_END;
	
	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->linkFS(signalId,on);
	}
}

/**
******************************************************************************

@brief setMultiple

@param csc::UINT32,csc::UINT32

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::setMultiple(csc::UINT32 signalId,csc::UINT32 count)
{
	MW_LOG << "CSCMultiWaveTypePmu::setMultiple" << signalId << count << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setMultiple(signalId,count);
	}
}

/**
******************************************************************************

@brief getMeasValueV

@param csc::UINT32 channel,double &value

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::getMeasValueV(csc::UINT32 signalId,double &value)
{
	MW_LOG << "CSCMultiWaveTypePmu::getMeasValueV" << signalId << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	
	m_type->sigToBrdChan(signalId, "getMeasValueV()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
	CSCMultiWaveEightCardPmu *pmu = card->pmu();
	
	multiwave::pmu::range_voltage	vRange;
	csc::UINT32						voltageUnsigned;
	csc::UINT32						count = 2048;	// poll count
	
	pmu->getVRange(channel,vRange);
   	pmu->getMeasValueV(channel,voltageUnsigned,count);
	
	signed int voltage = voltageUnsigned;
	
	value = (double) ((double)voltage)/((double)count);
        
    switch(vRange)  // FX
	{
		case PMU_V5v:	value = value / 32768.0 * 3.352 / 0.953 + 1.6756;	break;
		case PMU_V7p5v:	value = (value / 32768.0 * 10.0 / 0.953 + 5.0) / 2.0; break; // eFX
		case PMU_V15v:  value = value / 32768.0 * 10.0 / 0.953 + 5.0; 		break;
		
		default:	
					std::ostringstream message;
						
					message << "getMeasValueV: Invalid PMU Range!\n";
							
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());
						
					throw e;
					break;
	}
}

/**
******************************************************************************

@brief getMeasValueI

@param csc::UINT32 signalId,double &value

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::getMeasValueI(csc::UINT32 signalId,double &value)
{
	int			 	boardIndex;
	csc::Channel	channel;
	
	m_type->sigToBrdChan(signalId, "getMeasValueI()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
	CSCMultiWaveEightCardPmu *pmu = card->pmu();
	
	multiwave::pmu::range_current	iRange;
	csc::UINT32								currentUnsigned,count;
	
	pmu->getIRange(channel,iRange);
    pmu->getMeasValueI(channel,currentUnsigned,count);
	
	signed int current = currentUnsigned;
	
	bool rangeOk;
	double range = card->pmu()->rangeEnumToCurrent(iRange,&rangeOk);
	
	if(rangeOk == false)
	{
		std::ostringstream message;
						
		message << "getMeasValueI: Invalid PMU Range!\n";
							
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());
						
		throw e;
	}
	
	value = (double) ((double)current)/((double)count);
	value = value / 32768.0 * range * -1 / 0.953;
	
	MW_LOG << "CSCMultiWaveTypePmu::getMeasValueI" << signalId << value << MW_LOG_END;
}

/**
******************************************************************************

@brief trigger

@param csc::UINT32

@return 

*****************************************************************************/

void CSCMultiWaveTypePmu::trigger(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypePmu::trigger" << signalId << MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->trigger(signalId);
	}
}

/**
 * setVMeasRange
 *
 * @param signalId	signalId
 * @param p			range
 *
 */

void CSCMultiWaveTypePmu::setVMeasRange(csc::UINT32 signalId, double range, double) // second double is not used
{
	MW_LOG << "CSCMultiWaveTypePmu::setVMeasRange" << signalId << MW_LOG_END;

	// data spec is -4.4..14.4 but hw spec is -5..15, restrict to data specs in type only
	if (range > 14.4 || range < -4.4) {
		std::ostringstream msg;
		msg << "setVMeasRange: Invalid Range " << range << "V. Valid range is between +14.4V and -4.4V.";
		CSCErrorMultiWaveException exc(msg.str());
		exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
		THROW_FORMAT(exc);
	}

	multiWaveCards_t cards = m_type->getCards();
	csc::UINT32 cardCount = m_type->getCardCount();
	for (csc::UINT32 idx = 0; idx < cardCount; ++idx) {
		CSCMultiWaveEightCardPmu *pmu = cards[idx]->pmu();

		// check
		bool rangeOk;
		multiwave::pmu::range_voltage eRange = pmu->rangeVoltageToEnum(range, &rangeOk);
		if (!rangeOk) {
			std::ostringstream msg;
			msg << "setVMeasRange: Invalid Range " << range << "V. Valid range is between +14.4V and -4.4V.";
			CSCErrorMultiWaveException exc(msg.str());
			exc.setFormattedMessage(exc.getFormat(), msg.str().c_str());
			THROW_FORMAT(exc);
		}

		pmu->setVMeasRange(signalId, eRange);
	}
}

/**
 * setIMeasRange
 *
 * @param signalId	signalId
 * @param range		range
 *
 */

void CSCMultiWaveTypePmu::setIMeasRange(csc::UINT32 signalId,double range)
{
	MW_LOG << "CSCMultiWaveTypePmu::setIMeasRange" << signalId << MW_LOG_END;

	bool rangeOk = true;
	if (range < -0.025 || range > 0.025)
		rangeOk = false;

	if(rangeOk == false)
	{
		std::ostringstream message;
						
		message << "setIMeasRange: Invalid Range!\n";
							
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());
						
		throw e;
	}
	
	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		multiwave::pmu::range_current eRange = cards[i]->pmu()->rangeCurrentToEnum(range,&rangeOk);
		cards[i]->pmu()->setIMeasRange(signalId,eRange);
	}
}

/**
 * setMeasGain
 *
 * @param signalId	signalId
 * @param value		gain
 *
 */

void CSCMultiWaveTypePmu::setMeasGain(csc::UINT32 signalId,int value)
{
	MW_LOG << "CSCMultiWaveTypePmu::setMeasGain(" << signalId << "," << value << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setMeasGain(signalId,value);
	}
}

/**
 * setMeasGain
 *
 * @param signalId	signalId
 * @param value		offset
 *
 */

void CSCMultiWaveTypePmu::setMeasOffset(csc::UINT32 signalId,int value)
{
	MW_LOG << "CSCMultiWaveTypePmu::setMeasOffset(" << signalId << "," << value << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setMeasOffset(signalId,value);
	}
}

/**
 * setForceGain
 *
 * @param signalId	signalId
 * @param value		gain
 *
 */
	
void CSCMultiWaveTypePmu::setForceGain(csc::UINT32 signalId,int value)
{
	MW_LOG << "CSCMultiWaveTypePmu::setForceGain(" << signalId << "," << value << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setForceGain(signalId,value);
	}
}

/**
 * setForceOffset
 *
 * @param signalId	signalId
 * @param value		offset
 *
 */

void CSCMultiWaveTypePmu::setForceOffset(csc::UINT32 signalId,int value)
{
	MW_LOG << "CSCMultiWaveTypePmu::setForceOffset(" << signalId << "," << value << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setForceOffset(signalId,value);
	}
}

/**
 * getMeasGain
 *
 * @param signalId	signalId
 * @param value		gain (return)
 *
 */

void CSCMultiWaveTypePmu::getMeasGain(csc::UINT32 signalId,int &value)
{
	MW_LOG << "CSCMultiWaveTypePmu::getMeasGain(" << signalId << ");" <<  MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	              
	m_type->sigToBrdChan(signalId, "getMeasGain()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
	card->pmu()->getMeasGain(channel,value);
}
/**
 * read pmu caldata from eeprom
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveTypePmu::readCalDataFromEeprom(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypePmu::readCalDataFromEeprom(" << signalId << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->readCalDataFromEeprom(signalId);
	}
}

/**
 * write pmu caldata to eeprom
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveTypePmu::writeCalDataToEeprom(csc::UINT32 signalId)
{
	MW_LOG << "CSCMultiWaveTypePmu::writeCalDataToEeprom(" << signalId << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->writeCalDataToEeprom(signalId);
		cards[i]->eeprom()->setCalFlags(signalId,multiwave::eeprom::SF_PMU);
	}
}

/**
 * getMultiple
 *
 * @param signalId	signalId
 * @param multiple return multiple count
 *
 */
 			
void CSCMultiWaveTypePmu::getMultiple(csc::UINT32 signalId,csc::UINT32 &count)
{
	MW_LOG << "CSCMultiWaveTypePmu::getMultiple(" << signalId << ");" <<  MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	
	m_type->sigToBrdChan(signalId, "getMultiple()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
	card->pmu()->getMultiple(channel,count);
}

/**
 * isBusy
 *
 * @param signalId	signalId
 * @param on return on
 *
 */

void CSCMultiWaveTypePmu::isBusy(csc::UINT32 signalId,bool &busy)
{
	MW_LOG << "CSCMultiWaveTypePmu::isBusy(" << signalId << ");" <<  MW_LOG_END;

	int	 	boardIndex;
	csc::Channel	channel;
	
	m_type->sigToBrdChan(signalId, "isBusy()", boardIndex, channel);
	CSCMultiWaveEightCard *card = m_type->getCardFormBoardIndex(boardIndex);
	
	card->pmu()->isBusy(channel, busy);
}

/**
 * setClampOffsetP
 *
 * @param signalId	signalId
 * @param value		offset
 *
 */

void CSCMultiWaveTypePmu::setClampOffsetP(csc::UINT32 signalId,int value)
{
	MW_LOG << "CSCMultiWaveTypePmu::setClampOffsetP(" << signalId << "," << value << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setClampOffsetP(signalId,value);
	}
}


/**
 * setClampOffsetN
 *
 * @param signalId	signalId
 * @param value		offset
 *
 */

void CSCMultiWaveTypePmu::setClampOffsetN(csc::UINT32 signalId,int value)
{
	MW_LOG << "CSCMultiWaveTypePmu::setClampOffsetN(" << signalId << "," << value << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setClampOffsetN(signalId,value);
	}
}


/**
 * setClampGainP
 *
 * @param signalId	signalId
 * @param value		offset
 *
 */

void CSCMultiWaveTypePmu::setClampGainP(csc::UINT32 signalId,int value)
{
	MW_LOG << "CSCMultiWaveTypePmu::setClampGainP(" << signalId << "," << value << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setClampGainP(signalId,value);
	}
}


/**
 * setClampGainN
 *
 * @param signalId	signalId
 * @param value		offset
 *
 */

void CSCMultiWaveTypePmu::setClampGainN(csc::UINT32 signalId,int value)
{
	MW_LOG << "CSCMultiWaveTypePmu::setClampGainN(" << signalId << "," << value << ");" <<  MW_LOG_END;

	multiWaveCards_t	cards		= m_type->getCards();
	csc::UINT32		    cardCount	= m_type->getCardCount();

	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->pmu()->setClampGainN(signalId,value);
	}
}


