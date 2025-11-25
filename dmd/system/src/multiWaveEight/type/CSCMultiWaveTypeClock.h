/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveTypeClock.h
\par        Project:
               Multiwave
\brief      clock
\author     Marten Wobst
\par        $Date: 2008-06-24 10:18:09 +0200 (Tue, 24 Jun 2008) $
\version    1.0
\par        $Revision: 3732 $
\par        $Source:   $
\par        $Header:   $

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_TYPE_8_CLOCK_H
#define MULTIWAVE_TYPE_8_CLOCK_H

#include "CSCBasicTypes.h"
#include "CscDmdApi.h"

class CSCMultiWaveType;

// class
class CSCMultiWaveTypeClock
{
public:
  CSCMultiWaveTypeClock(CSCMultiWaveType *);
  ~CSCMultiWaveTypeClock();
  void setClockDivider(csc::UINT32 signalId, CSC::DMD::CSCClockSelection clk, unsigned int divider);
  void setClockEnable(csc::UINT32 signalId, bool enable);

private:
  class CSCMultiWaveType *m_type;
};
#endif
