/*****************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightGeneratorV1.h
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
      
#ifndef MULTIWAVE_8_CARD_GENERATOR_V1_H
#define MULTIWAVE_8_CARD_GENERATOR_V1_H

#include "CSCMultiWaveEightGenerator.h"
 
class CSCMultiWaveEightCardGeneratorV1 : public CSCMultiWaveEightCardGenerator
{
	public:
				CSCMultiWaveEightCardGeneratorV1(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardGeneratorV1();

				void initRegister();
				std::string className() { return "CSCMultiWaveEightCardGeneratorV1"; }	
				
				virtual void setLfFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections filter);
				virtual void getLfFilter(csc::UINT32 channel,CSC::DMD::CSCFilterSelections &filter);
								
				virtual void arm(csc::SignalID signalId,bool setIt);
				
				virtual void setHfClock(csc::SignalID signalId ,bool on);
				virtual void setLfClock(csc::SignalID signalId ,bool on);
				
				virtual void setCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				virtual void setCalibrationOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				
				virtual void setCalibrationBaseLineGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int value);
				virtual void setCalibrationBaseLineOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int value);
		
				virtual void getCalibrationGain(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,int &value);
				virtual void getCalibrationOffset(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,int &value);
				
				virtual void getCalibrationBaseLineGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int &value);
				virtual void getCalibrationBaseLineOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int &value);
				
				virtual void refresh(csc::UINT32 signalId);
				
    private:
 				void rwCalibration(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,bool gain,bool store,bool baseLine,csc::UINT32 &value);                            
			       
};

#endif

