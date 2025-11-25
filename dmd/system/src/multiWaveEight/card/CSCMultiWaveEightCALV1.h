/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypeCALV1.h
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
      
#ifndef MULTIWAVE_8_CARD_CAL_V1_H
#define MULTIWAVE_8_CARD_CAL_V1_H

#include "CSCMultiWaveEightCAL.h"

class CSCMultiWaveEightCardCALV1 : public CSCMultiWaveEightCardCAL
{
	public:		CSCMultiWaveEightCardCALV1(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardCALV1();
				
				virtual void connectRes		(multiwave::cal::restype_t  calResistor);
				
				virtual void writeCalResistorDataToEeprom(csc::UINT32 signalId,multiwave::cal::restype_t ,const csc::UINT32 value);
				virtual void readCalResistorDataFromEeprom(csc::UINT32 signalId,multiwave::cal::restype_t ,csc::UINT32 &value);
				
				void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightCardCALV1"; }	
};

#endif

