/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightCardAlarmV5.h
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

#ifndef MULTIWAVE_CARD_8_ALARM_IMP_V4_H
#define MULTIWAVE_CARD_8_ALARM_IMP_V4_H

// diamond

#include "CSCMultiWaveEightAlarmV3.h"
#include "system/include/services/CInstrumentType.h"

// class
 
class CSCMultiWaveEightCardAlarmV4 : public  CSCMultiWaveEightCardAlarmV3
{
	public:
				CSCMultiWaveEightCardAlarmV4(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardAlarmV4();
	
				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightCardAlarmV4"; }	

};


#endif
