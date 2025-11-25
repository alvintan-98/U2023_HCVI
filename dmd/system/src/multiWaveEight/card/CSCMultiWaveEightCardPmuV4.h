/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCardPmuV4.h
\par        Project:
               Multiwave
\brief      pmu
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $


Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_8_CARD_PMU_V4_H
#define MULTIWAVE_8_CARD_PMU_V4_H

#include "CSCMultiWaveEightCardPmuV2.h"

// class
class CSCMultiWaveEightCardPmuV4 : public CSCMultiWaveEightCardPmuV2
{
public:
	CSCMultiWaveEightCardPmuV4(multiwave::CSCMultiWaveCardPartsParamter_t *);
	virtual ~CSCMultiWaveEightCardPmuV4();

	virtual void setVForce(csc::UINT32 signalId, csc::UINT32 voltage, multiwave::pmu::range_voltage range);

	void initRegister();
	std::string className() { return "CSCMultiWaveEightCardPmuV4"; }
};
#endif
