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

#ifndef CSC_MW_CARD_SUPPLY_MONITOR_V1_H
#define CSC_MW_CARD_SUPPLY_MONITOR_V1_H

// mw

#include "CSCMultiWaveEightSupplyMonitor.h"

class CSCMultiWaveEightCardSupplyMonitorV1 : public CSCMultiWaveEightCardSupplyMonitor
{
	public:		CSCMultiWaveEightCardSupplyMonitorV1(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardSupplyMonitorV1();
				
				virtual double	getSupplyMeas(csc::UINT32 signalId,unsigned int sensor);
				virtual double	getSupplyStored(csc::UINT32 signalId,unsigned int sensor);
				
				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightCardSupplyMonitorV1"; }
};

#endif
