/*****************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightDigitizerV2.h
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
      
#ifndef MULTIWAVE_8_CARD_DIGITIZER_V2_H
#define MULTIWAVE_8_CARD_DIGITIZER_V2_H

#include "CSCMultiWaveEightDigitizerV1.h"
 
class CSCMultiWaveEightCardDigitizerV2 : public CSCMultiWaveEightCardDigitizerV1
{
	public:
				CSCMultiWaveEightCardDigitizerV2(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDigitizerV2();

				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardDigitizerV2"; }	
				
				virtual void setHfClock(csc::SignalID signalId ,bool on);
				virtual void setLfClock(csc::SignalID signalId ,bool on);
				
				virtual void apply(csc::SignalID signalId,CSCMultiWaveRipples *r);
				virtual void clockPath(csc::SignalID signalId, CSC::DMD::CSCSignalPath path, bool isReset = false);
				virtual void arm(csc::SignalID signalId,CSC::DMD::CSCSignalPath path);
				virtual void stop(csc::SignalID signalId);
};

#endif

