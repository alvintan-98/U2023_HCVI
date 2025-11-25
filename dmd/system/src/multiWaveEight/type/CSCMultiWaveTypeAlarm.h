/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveTypeAlarm.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2008-06-24 10:18:09 +0200 (Tue, 24 Jun 2008) $
\version    1.0
\par        $Revision: 3732 $
\par        $Source:   $
\par        $Header:   $

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_TYPE_8_ALARM_H
#define MULTIWAVE_TYPE_8_ALARM_H

#include "CSCMultiWaveAlarmTypes.h"
#include "CSCBasicTypes.h"

class CSCMultiWaveType;

// class
class CSCMultiWaveTypeAlarm
{
public:
  CSCMultiWaveTypeAlarm(CSCMultiWaveType *);
  ~CSCMultiWaveTypeAlarm();

  void getStored( csc::UINT32 signalId, multiwave::channelAlarmBits_t &bits);
  void getCurrent(csc::UINT32 signalId, multiwave::channelAlarmBits_t &bits);

  void enableStored( csc::UINT32 signalId, const multiwave::channelAlarmBits_t &bits);
  void clear(csc::UINT32 signalId, const multiwave::channelAlarmBits_t &bits);
private:
  class CSCMultiWaveType *m_type;
};
#endif
