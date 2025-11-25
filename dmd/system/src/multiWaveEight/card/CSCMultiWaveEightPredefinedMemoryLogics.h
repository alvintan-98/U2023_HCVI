/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightPredefinedMemoryLogics.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-03-01 15:02:16 +0100 (Thu, 01 Mar 2007) $
\version    1.0
\par        $Revision: 1590 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_CARD_PREDEFINEDMEMORYLOGICS_H
#define CSC_MW_CARD_PREDEFINEDMEMORYLOGICS_H

// diamond

#include "CSCBasicTypes.h"

//std

#include <map>

//mw

#include "normalMemoryLogic.h"
#include "portMemoryLogic.h"
#include "unitMemoryLogic.h"
#include "fixedValueMemoryLogic.h"
#include "readCacheMemoryLogic.h"

// forward refs

class CSCMultiWaveEightCard;

namespace multiwave{
namespace memorysimulation{

class CSCMultiWaveCardPredefinedLogics
{
	public:	CSCMultiWaveCardPredefinedLogics(CSCMultiWaveEightCard *card);
			~CSCMultiWaveCardPredefinedLogics();
			
			normalMemoryLogic<csc::UINT32> 		*getNormal();
			unitMemoryLogic<csc::UINT32> 			*getUnitBicor();
			unitMemoryLogic<csc::UINT32> 			*getUnit();
			unitMemoryLogic<csc::UINT32> 			*getUnitFixedValue(csc::UINT32 value);
			fixedValueMemoryLogic<csc::UINT32> 	*getFixedValue(csc::UINT32 value);    
			portMemoryLogic<csc::UINT32> 			*getEepromPortLogic(csc::UINT32 eepromPortAddress);

	private:
	
			void deleteLogic(abstractMemoryAccess<csc::UINT32>* start,abstractMemoryAccess<csc::UINT32>* notThis);
	
			normalMemoryLogic<csc::UINT32>		*m_normalMemoryLogic;
			unitMemoryLogic<csc::UINT32>			*m_unitBicorMemoryLogic;
			unitMemoryLogic<csc::UINT32>			*m_unitMemoryLogic;
			portMemoryLogic<csc::UINT32>			*m_eepromPort;
			readCacheMemoryLogic<csc::UINT32>		*m_readCacheLogic;
			
			typedef std::map<csc::UINT32,unitMemoryLogic<csc::UINT32>*>		fixedUnitBasedValues_t;
			typedef fixedUnitBasedValues_t::iterator							fixedUnitBasedValuesIt_t;
			
			typedef std::map<csc::UINT32,fixedValueMemoryLogic<csc::UINT32>*>	fixedValues_t;
			typedef fixedValues_t::iterator										fixedValuesIt_t;
			
			fixedUnitBasedValues_t	m_fixedUnitBasedValues;
			fixedValues_t			m_fixedValues;
			
			CSCMultiWaveEightCard	*m_card;
			
			unsigned int m_globalBaseOffset;
};

}}

#endif

