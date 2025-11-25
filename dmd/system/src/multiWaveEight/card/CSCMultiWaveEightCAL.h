/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypeCAL.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_CARD_CAL_H
#define MULTIWAVE_8_CARD_CAL_H

// mw

#include "CSCMultiWaveCALTypes.h"
#include "CSCMultiWaveEightParts.h"

// dmd

#include "CSCBasicTypes.h"

//std

#include <vector>
#include <string>

// class

class CSCMultiWaveEightCardCAL : public CSCMultiWaveCardParts
{
	public:		CSCMultiWaveEightCardCAL(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardCAL();
				
				virtual void connectRes		(multiwave::cal::restype_t  calResistor);
				virtual void connectSense	(multiwave::cal::sense_t );
				
				virtual void writeCalResistorDataToEeprom(csc::UINT32 signalId,multiwave::cal::restype_t ,const csc::UINT32 value);
				virtual void readCalResistorDataFromEeprom(csc::UINT32 signalId,multiwave::cal::restype_t ,csc::UINT32 &value);
				
				virtual void initRegister();
				virtual void init();
				virtual std::string className() { return "CSCMultiWaveEightCardCAL"; }	
};

#endif
