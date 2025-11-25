/*****************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightGeneratorV2.h
\par        Project:
               Multiwave
\brief      ....
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_CARD_GENERATOR_V2_H
#define MULTIWAVE_8_CARD_GENERATOR_V2_H

#include "CSCMultiWaveEightGeneratorV1.h"
 
class CSCMultiWaveEightCardGeneratorV2 : public CSCMultiWaveEightCardGeneratorV1
{
	public:
				CSCMultiWaveEightCardGeneratorV2(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardGeneratorV2();

				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardGeneratorV2"; }	
				
				virtual void setHfClock(csc::SignalID signalId ,bool on);
				virtual void setLfClock(csc::SignalID signalId ,bool on);
				
				virtual void arm(csc::SignalID signalId,bool setIt);
				virtual void apply(csc::SignalID signalId,CSCMultiWaveRipples *r);
				virtual void getLfRange(csc::UINT32 channel,multiwave::generator::lf::range_t &range);
				virtual void getLfRange(csc::UINT32 channel,double &range);


         private:
				void apply(csc::SignalID signalId,CSCMultiWaveArbitraryWave*);
				void apply(csc::SignalID signalId,CSCMultiWaveRampWave*);
				void apply(csc::SignalID signalId,CSCMultiWaveSineWave*);



       
};

#endif

