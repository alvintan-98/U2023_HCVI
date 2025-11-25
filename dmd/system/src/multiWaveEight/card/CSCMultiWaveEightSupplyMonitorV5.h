/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightSupplyMonitorV1.h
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

#ifndef CSC_MW_CARD_SUPPLY_MONITOR_V5_H
#define CSC_MW_CARD_SUPPLY_MONITOR_V5_H

// mw

#include "CSCMultiWaveEightSupplyMonitorV4.h"

class CSCMultiWaveEightCardSupplyMonitorV5 : public CSCMultiWaveEightCardSupplyMonitorV4
{
	public:		CSCMultiWaveEightCardSupplyMonitorV5(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardSupplyMonitorV5();

				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightCardSupplyMonitorV5"; }
};

#endif
