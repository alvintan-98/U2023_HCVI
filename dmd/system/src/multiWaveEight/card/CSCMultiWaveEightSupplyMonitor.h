/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveEightSupplyMonitor.h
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

#ifndef CSC_MW_CARD_SUPPLY_MONITOR_H
#define CSC_MW_CARD_SUPPLY_MONITOR_H

// mw

#include "CSCMultiWaveEightParts.h"

// dmd

#include "CSCBasicTypes.h"

// class

class CSCMultiWaveEightCardSupplyMonitor : public CSCMultiWaveCardParts
{
	public:		CSCMultiWaveEightCardSupplyMonitor(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardSupplyMonitor();
						
				virtual void initRegister();
				void init();
				virtual std::string className() { return "CSCMultiWaveEightCardSupplyMonitor"; }
				
				virtual double	getSupplyMeas(csc::UINT32 signalId,unsigned int sensor);
				virtual double	getSupplyStored(csc::UINT32 signalId,unsigned int sensor);
				virtual unsigned int getSensorCount();
				
	protected:	static const unsigned int mc_supplySensorCount 	= 48;
				static const unsigned int mc_lowSupplySensorCount 	= 32;

};

#endif
