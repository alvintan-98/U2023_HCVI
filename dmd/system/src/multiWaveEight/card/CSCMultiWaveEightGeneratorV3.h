/*****************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightGeneratorV3.h
\par        Project:
               Multiwave
\brief      ....
\author     Marten Wobst
\par        $Date: 2007-08-13 09:27:48 +0200 (Mon, 13 Aug 2007) $
\version    1.0
\par        $Revision: 2408 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/
      
#ifndef MULTIWAVE_8_CARD_GENERATOR_V3_H
#define MULTIWAVE_8_CARD_GENERATOR_V3_H

#include "CSCMultiWaveEightGeneratorV2.h"
 
class CSCMultiWaveEightCardGeneratorV3 : public CSCMultiWaveEightCardGeneratorV2
{
	public:
				CSCMultiWaveEightCardGeneratorV3(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardGeneratorV3();

				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardGeneratorV3"; }	
			
				virtual void apply(csc::SignalID signalId,CSCMultiWaveRipples *r);
				virtual void setGain(csc::SignalID signalId,CSC::DMD::CSCSignalPath path,double amplitude,double gain);
				virtual void setGain(csc::SignalID signalId,double gain);
				virtual void getLfRange(csc::UINT32 channel,multiwave::generator::lf::range_t &range);
				virtual void getLfRange(csc::UINT32 channel,double &range);
				virtual void getHfRange(csc::UINT32 channel,multiwave::generator::hf::range_t &range);
				virtual void getHfRange(csc::UINT32 channel,double &range);


	private:
				void apply(csc::SignalID signalId,CSCMultiWaveArbitraryWave*);
				void apply(csc::SignalID signalId,CSCMultiWaveRampWave*);
				void apply(csc::SignalID signalId,CSCMultiWaveSineWave*);
};

#endif

