/*****************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightDigitizerV1.h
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
      
#ifndef MULTIWAVE_8_CARD_DIGITIZER_V1_H
#define MULTIWAVE_8_CARD_DIGITIZER_V1_H

#include "CSCMultiWaveEightDigitizer.h"
 
class CSCMultiWaveEightCardDigitizerV1 : public CSCMultiWaveEightCardDigitizer
{
	public:
				CSCMultiWaveEightCardDigitizerV1(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDigitizerV1();

				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardDigitizerV1"; }	

				virtual void setHfRange(csc::SignalID signalId,double range,CSC::DMD::CSCChannelConfiguration mode);
				
				virtual void getHfRange(csc::UINT32 channel,multiwave::digitizer::hf::range_t &range);
				virtual void getHfRange(csc::UINT32 channel,double &range);
				
				virtual void setLfRange(csc::SignalID signalId,double range, CSC::DMD::CSCChannelConfiguration mode);
				virtual void getLfRangeMode(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode);
				virtual void getHfRangeMode(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode);

				virtual void clockPath(csc::SignalID signalId, CSC::DMD::CSCSignalPath path, bool isReset = false);
				virtual void arm(csc::SignalID signalId,CSC::DMD::CSCSignalPath path);

				virtual void setLfLowPassFilter(csc::SignalID signalId, CSC::DMD::CSCFilterSelections filter);
				virtual void getLfLowPassFilter(csc::UINT32 channel, CSC::DMD::CSCFilterSelections &filter);
				
				virtual void setCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				virtual void setCalibrationOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				
				virtual void getCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int &value);
				virtual void getCalibrationOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int &value);
				
	private:
 				virtual void rwCalibration(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool gain,bool store,csc::UINT32 &value);
};

#endif

