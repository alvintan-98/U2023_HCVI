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

#ifndef CSC_MW_CARD_SUPPLY_MONITOR_V3_H
#define CSC_MW_CARD_SUPPLY_MONITOR_V3_H

// mw

#include "CSCMultiWaveEightSupplyMonitorV1.h"

class CSCMultiWaveEightCardSupplyMonitorV3 : public CSCMultiWaveEightCardSupplyMonitorV1
{
	public:		CSCMultiWaveEightCardSupplyMonitorV3(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardSupplyMonitorV3();

				virtual void initRegister();
				virtual std::string className() { return "CSCMultiWaveEightCardSupplyMonitorV3"; }
				
				virtual double	getSupplyMeas(csc::UINT32 signalId,unsigned int sensor);
				virtual double	getSupplyStored(csc::UINT32 signalId,unsigned int sensor);
				virtual unsigned int getSensorCount();
};

#endif
