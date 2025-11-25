#include "system/src/multiWaveEight/registerLogicSimulation/offsetMemoryLogic.h"
#include "system/src/multiWaveEight/registerLogicSimulation/bicorMemoryLogic.h"
#include "CSCMultiWaveEightCard.h"

#include "CSCMultiWaveDLog.h"

using namespace std;

using namespace multiwave::extended;

namespace multiwave{
namespace memorysimulation{

/**
 * constructor (this class generate a set of multiple used memory logics)
 *
 * @param card 	card
 *
 */

CSCMultiWaveCardPredefinedLogics::CSCMultiWaveCardPredefinedLogics(CSCMultiWaveEightCard *card)
{
	m_card = card;
	
	csc::UINT32 boardVersion = m_card->getBoardVersion();
	
	m_globalBaseOffset = 0;
	
	if (boardVersion >= 3) // at version 3 the is a new interface, so all non floating register are $1000 addresses higher
	{
		m_globalBaseOffset += 0x1000;
	}
	
	m_normalMemoryLogic 	= new normalMemoryLogic<csc::UINT32>(m_card);
	m_unitBicorMemoryLogic  = new unitMemoryLogic<csc::UINT32>(m_globalBaseOffset + 0x40,0x60000,0x40000,0x8000,4, new bicorMemoryLogic<csc::UINT32>(m_card), m_card);
	m_unitMemoryLogic  		= new unitMemoryLogic<csc::UINT32>(m_globalBaseOffset + 0x40,0x60000,0x40000,0x8000,4, m_card, m_card);
	m_readCacheLogic		= new readCacheMemoryLogic<csc::UINT32>(m_card);
	m_eepromPort 			= NULL;
}

/**
 * destructor (destroy logics!)
 *
 */

CSCMultiWaveCardPredefinedLogics::~CSCMultiWaveCardPredefinedLogics()
{   
	deleteLogic(m_normalMemoryLogic,m_card);
	deleteLogic(m_unitBicorMemoryLogic,m_card);
	deleteLogic(m_unitMemoryLogic,m_card);
	deleteLogic(m_eepromPort,m_card);
	deleteLogic(m_readCacheLogic,m_card);
	
	for(fixedUnitBasedValuesIt_t it = m_fixedUnitBasedValues.begin(); it != m_fixedUnitBasedValues.end(); ++it)
	{
		deleteLogic(it->second,m_card);
	}
	
	for(fixedValuesIt_t it = m_fixedValues.begin(); it != m_fixedValues.end(); ++it)
	{
		deleteLogic(it->second,m_card);
	}
}

/**
 * delete a given logic and its childs!
 *
 * @param start 	mother logic
 * @param notThis 	leaf
 *
 */

void CSCMultiWaveCardPredefinedLogics::deleteLogic(abstractMemoryAccess<csc::UINT32>* start,abstractMemoryAccess<csc::UINT32>* notThis)
{	
	if(start)
	{
		set<abstractMemoryAccess<csc::UINT32>*> deleteSet;
		
		vector<abstractMemoryAccess<csc::UINT32>*> deleteVector 	= start->traverse();	// get all
		vector_to_set<abstractMemoryAccess<csc::UINT32>*>(deleteSet,deleteVector);		// to set (remove duplicated values)
		
		for(set<abstractMemoryAccess<csc::UINT32>*>::iterator it = deleteSet.begin();it != deleteSet.end(); ++it)
		{
			abstractMemoryAccess<csc::UINT32> *accessToDelete = *it;
			if(accessToDelete != notThis)
			{
				MW_LOG << "CSCMultiWaveCardPredefinedLogics::deleteLogic: Delete Logic Named " << accessToDelete->getMemoryAccessClassName() << MW_LOG_END;
			 	delete accessToDelete;
			}
		}
	}
}


/**
 * return normal logic (normal read/write)
 *
 * @retrun logic
 *
 */

normalMemoryLogic<csc::UINT32> *CSCMultiWaveCardPredefinedLogics::getNormal()
{
	return m_normalMemoryLogic;
}

/**
 * return normal bicor (bit clear or logic) logic (upper 16 bit are clear bits lower 16 bits are or bits)
 *
 * @retrun logic
 *
 */

unitMemoryLogic<csc::UINT32> *CSCMultiWaveCardPredefinedLogics::getUnitBicor()
{
	return m_unitBicorMemoryLogic;
}

/**
 * return normal unit (read base/ write spreaded) logic
 *
 * @retrun logic
 *
 */

unitMemoryLogic<csc::UINT32> *CSCMultiWaveCardPredefinedLogics::getUnit()
{
	return m_unitMemoryLogic;
}

/**
 * return normal unit (read base/ write spreaded) logic with a fixed read value
 *
 * @retrun logic
 *
 */

unitMemoryLogic<csc::UINT32> *CSCMultiWaveCardPredefinedLogics::getUnitFixedValue(csc::UINT32 value)
{
	unitMemoryLogic<csc::UINT32>	*logic;

		fixedUnitBasedValuesIt_t it = m_fixedUnitBasedValues.find(value);
		if(it == m_fixedUnitBasedValues.end())
		{
			logic = new  unitMemoryLogic<csc::UINT32>(m_globalBaseOffset + 0x40,0x60000,0x40000,0x8000,4, new fixedValueMemoryLogic<csc::UINT32>(value), m_card);
			m_fixedUnitBasedValues[value] = logic;
		}
		else
		{
			logic = it->second;
		}
		
		return logic;
}

/**
 * return normal logic with a fixed read value
 *
 * @retrun logic
 *
 */

fixedValueMemoryLogic<csc::UINT32> *CSCMultiWaveCardPredefinedLogics::getFixedValue(csc::UINT32 value)
{
	fixedValueMemoryLogic<csc::UINT32>	*logic;

		fixedValuesIt_t it = m_fixedValues.find(value);
		if(it == m_fixedValues.end())
		{
			logic = new  fixedValueMemoryLogic<csc::UINT32>(value);
			m_fixedValues[value] = logic;
		}
		else
		{
			logic = it->second;
		}
		
		return logic;
}    

/**
 * return normal logic for a eeprom port
 *
 * @retrun logic
 *
 */

portMemoryLogic<csc::UINT32> *CSCMultiWaveCardPredefinedLogics::getEepromPortLogic(csc::UINT32 eepromPortAddress)
{
	if(!m_eepromPort)
	{
		m_eepromPort = new portMemoryLogic<csc::UINT32>(eepromPortAddress,1,1, new offsetMemoryLogic<csc::UINT32>(0x1000000,m_card),m_card);
	}

	return m_eepromPort;
}

}}
