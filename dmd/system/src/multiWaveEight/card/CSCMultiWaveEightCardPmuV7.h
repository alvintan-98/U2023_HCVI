/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypePmuV7.h
\par        Project:
               Multiwave
\brief      pmu
\author     Marten Wobst
\par        $Date: 2008-04-29 08:25:51 +0200 (Tue, 29 Apr 2008) $
\version    1.0
\par        $Revision: 3617 $
\par        $Source:   $
\par        $Header:   $


Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_8_CARD_PMU_V7_H
#define MULTIWAVE_8_CARD_PMU_V7_H

#include "CSCMultiWaveEightCardPmuV5.h"

class CSCMultiWaveEightCardPmuV7 : public CSCMultiWaveEightCardPmuV5
{
public:
	CSCMultiWaveEightCardPmuV7(multiwave::CSCMultiWaveCardPartsParamter_t *);
	virtual ~CSCMultiWaveEightCardPmuV7();

	virtual double rangeEnumToVoltage(multiwave::pmu::range_voltage range, bool *isOk = 0);
	virtual void setVMeasRange(csc::UINT32 signalId, multiwave::pmu::range_voltage range);
	virtual void getVMeasRange(csc::UINT32 channel, multiwave::pmu::range_voltage &range);
	virtual bool getVRange(csc::UINT32 channel, multiwave::pmu::range_voltage &range);
	virtual multiwave::pmu::range_voltage rangeVoltageToEnum(double range, bool *isOk);
	virtual csc::UINT32 voltageDoubleTo32(double &voltage, double &range);

	std::string className() { return "CSCMultiWaveEightCardPmuV7"; }
};
#endif
