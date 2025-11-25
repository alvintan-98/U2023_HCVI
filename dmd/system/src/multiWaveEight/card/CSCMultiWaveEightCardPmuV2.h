/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypePmuV2.h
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
      
#ifndef MULTIWAVE_8_CARD_PMU_V2_H
#define MULTIWAVE_8_CARD_PMU_V2_H

using namespace std;

#include "CSCMultiWaveEightCardPmuV1.h"

// class

class CSCMultiWaveEightCardPmuV2 : public CSCMultiWaveEightCardPmuV1
{
	public:
				CSCMultiWaveEightCardPmuV2(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardPmuV2();	
				
				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardPmuV2"; }
				
				virtual void setVMeasRange(csc::UINT32 signalId,multiwave::pmu::range_voltage range);
				virtual void setForceMode(csc::UINT32 signalId,const CSC::DMD::CSCForceMode mode);
				
				virtual CSC::DMD::CSCForceMode getForceMode(csc::UINT32 channel);
				virtual bool getVRange(csc::UINT32 channel,multiwave::pmu::range_voltage &range);

				virtual void getVMeasRange(csc::UINT32 channel,multiwave::pmu::range_voltage &range);



	
};

#endif
