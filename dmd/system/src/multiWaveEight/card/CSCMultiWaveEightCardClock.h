/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCardClock.h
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

#ifndef MULTIWAVE_CARD_8_CLOCK_H
#define MULTIWAVE_CARD_8_CLOCK_H

#include "CSCMultiWaveEightParts.h"
#include "CSCBasicTypes.h"
#include "CscDmdApi.h"

// class
class CSCMultiWaveEightCardClock : public virtual CSCMultiWaveCardParts
{
public:
  CSCMultiWaveEightCardClock(multiwave::CSCMultiWaveCardPartsParamter_t *);
  virtual ~CSCMultiWaveEightCardClock();

  void setClockDivider(csc::UINT32 signalId, CSC::DMD::CSCClockSelection clk, unsigned int divider);
  void setClockEnable(csc::UINT32 signalId, bool enable);

  void enableOutputClock(csc::UINT32 signalId, bool enable);

  void initRegister();
  void init();
  std::string className() { return "CSCMultiWaveEightCardClock"; }
};
#endif
