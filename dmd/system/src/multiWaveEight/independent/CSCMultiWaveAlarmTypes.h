/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveAlarmTypes.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2006-02-21 13:26:17 +0100 (Tue, 21 Feb 2006) $
\version    1.0
\par        $Revision: 508 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTI_WAVE_8_ALARM_TYPES_H
#define CSC_MULTI_WAVE_8_ALARM_TYPES_H

#include <bitset>

namespace multiwave
{     
	namespace alarm
	{
		typedef enum
		{
			CLAMP_4P,
			CLAMP_4N,
			CLAMP_11P,
			CLAMP_11N,
			CLAMP_15P,
			CLAMP_15N,
			RAM_CLK_LSYNC,
			DDS_LSYNC,
			ADC_CLK_LSYNC,
			DAC_CLK_LSYNC,
			TRIGGER_STATUS_0,
			TRIGGER_STATUS_1,
			DATA_STATUS_0,
			DATA_STATUS_1,
			DAC_CLK_INT_LSYNC,
			
			CHANNEL_ALARM_END
		} 
		channel_alarm_t;
	};
	
	typedef std::bitset<multiwave::alarm::CHANNEL_ALARM_END>		channelAlarmBits_t;
};

#endif
