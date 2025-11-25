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
      
#ifndef MULTIWAVE_8_CARD_DIGITIZER_V3_H
#define MULTIWAVE_8_CARD_DIGITIZER_V3_H

#include "CSCMultiWaveEightDigitizerV2.h"
 
class CSCMultiWaveEightCardDigitizerV3 : public CSCMultiWaveEightCardDigitizerV2
{
	public:
				CSCMultiWaveEightCardDigitizerV3(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDigitizerV3();
	
				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardDigitizerV3"; }
	
	
				virtual void setHfRange(csc::SignalID signalId,double range,CSC::DMD::CSCChannelConfiguration mode);
				virtual void getHfRange(csc::UINT32 channel,multiwave::digitizer::hf::range_t &range);
				virtual void getHfRange(csc::UINT32 channel,double &range);
				virtual void getHfRangeMode(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode);
				
				virtual void apply(csc::SignalID signalId,CSCMultiWaveRipples *r);
				
				// convert
				
				virtual multiwave::digitizer::lf::range_t lfVoltageToEnum(double range,bool *isOk = NULL);
				virtual multiwave::digitizer::hf::range_t hfVoltageToEnum(double range,bool *isOk = NULL);
			
				virtual double lfEnumToVoltage(multiwave::digitizer::lf::range_t range,bool *isOk = NULL);
				virtual double hfEnumToVoltage(multiwave::digitizer::hf::range_t range,bool *isOk = NULL);
	
	private:
		 
				virtual void rwCalibration(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool gain,bool store,csc::UINT32 &value);

};

#endif

