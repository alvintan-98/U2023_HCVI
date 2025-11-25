/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightCardAlarm.h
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

#ifndef MULTIWAVE_CARD_8_ALARM_IMP_H
#define MULTIWAVE_CARD_8_ALARM_IMP_H

// diamond

#include "CSCBasicTypes.h"
#include <set>

// mw

#include "CSCMultiWaveEightParts.h"
#include "CSCMultiWaveAlarmTypes.h"

//std

#include <vector>
#include <map>
#include <string>

// class
 
class CSCMultiWaveEightCardAlarm : public  CSCMultiWaveCardParts
{
	public:
				CSCMultiWaveEightCardAlarm(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardAlarm();
	
				void getStored(csc::UINT32 channel,multiwave::channelAlarmBits_t &bits);
				void getCurrent(csc::UINT32 channel,multiwave::channelAlarmBits_t &bits);
				
				void enableStored(csc::UINT32 signalId,const multiwave::channelAlarmBits_t &bits);
				void clear(csc::UINT32 signalId,const multiwave::channelAlarmBits_t &bits);
				
                virtual void initRegister();
				void init();
				virtual std::string className() { return "CSCMultiWaveEightCardAlarm"; }	

				
	private:	
				csc::UINT32 alarmBitsetToRegBits(const multiwave::channelAlarmBits_t &alarmbitSet);
				void regBitsToAlarmBitsetTo(csc::UINT32 regBits,multiwave::channelAlarmBits_t &alarmbitSet);
 	
};


#endif
