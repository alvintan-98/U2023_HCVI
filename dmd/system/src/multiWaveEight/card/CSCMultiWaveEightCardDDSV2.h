/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCardDDSV2.h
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
      
#ifndef MULTIWAVE_8_CARD_DDS_V2_H
#define MULTIWAVE_8_CARD_DDS_V2_H

using namespace std;

#include "CSCMultiWaveEightCardDDSV1.h"

// class

class CSCMultiWaveEightCardDDSV2 : public CSCMultiWaveEightCardDDSV1
{
	public:
				CSCMultiWaveEightCardDDSV2(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDDSV2();	
                                
                virtual void powerUpRefClock(csc::UINT32 signalId,CSC::DMD::CSCClockSelection,bool enable);
				virtual void setRefFrequency(csc::UINT32 signalId,CSC::DMD::CSCClockSelection,double);

                virtual csc::UINT32 getDDSMultiplier();
				
				void initRegister();
 
				std::string className() { return "CSCMultiWaveEightCardDDSV2"; }
                                
                                
                                
                                 	
};

#endif
