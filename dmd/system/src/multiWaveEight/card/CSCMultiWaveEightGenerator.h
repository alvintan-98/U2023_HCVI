/*****************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypeGenerator.h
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
      
#ifndef MULTIWAVE_8_CARD_GENERATOR_H
#define MULTIWAVE_8_CARD_GENERATOR_H

#include "CSCMultiWaveEightParts.h"
#include "CSCMultiWaveRamp.h"
#include "CSCMultiWaveSin.h"
#include "CSCMultiWaveArbitrary.h"
#include "CSCMultiWaveGeneratorTools.h"
#include "CardImpBase.h"
#include <stdio.h>

// diamond


// std

#include <vector>
#include <string>

class CSCMultiWaveRipples;
class CSCMultiWaveArbitraryWave;
class CSCMultiWaveRampWave;
class CSCMultiWaveSineWave;
class CSCMultiWaveEightCard; 
class CSCMultiWaveEightCardGenerator : public CSCMultiWaveCardParts
{
	public:
				CSCMultiWaveEightCardGenerator(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardGenerator();

				void initRegister();
				void init();
				std::string className() { return "CSCMultiWaveEightCardGenerator"; }	
				
				// status
				
				virtual void getStatus(csc::UINT32 signalId,CSC::DMD::CSCRunStatus &);
				
				// hf / filter
				
				virtual void setHfFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections);
				virtual void setHfRange(csc::SignalID signalId,multiwave::generator::hf::range_t range);
				virtual void setHfBaseline(csc::SignalID signalId,double baseP, double baseN );
				virtual void getHfRange(csc::UINT32 channel,multiwave::generator::hf::range_t &range);
				virtual void getHfRange(csc::UINT32 channel,double &range);
				virtual void getHfFilter(csc::UINT32 channel,CSC::DMD::CSCFilterSelections &filter);
				
				// lf / filter
				
				virtual void setLfFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections);
				virtual void setLfRange(csc::SignalID signalId,multiwave::generator::lf::range_t range);
				virtual void setLfBaseline(csc::SignalID signalId,double baseP, double baseN );
				virtual void getLfRange(csc::UINT32 channel,multiwave::generator::lf::range_t &range);
				virtual void getLfRange(csc::UINT32 channel,double &range);
				virtual void getLfFilter(csc::UINT32 channel,CSC::DMD::CSCFilterSelections &filter);

				virtual void start(csc::SignalID signalId);
				virtual void stop(csc::SignalID signalId);
				
				virtual void apply(csc::SignalID signalId,CSCMultiWaveRipples *r);
				virtual void setGain(csc::SignalID signalId,CSC::DMD::CSCSignalPath path,double amplitude,double gain) {}
				virtual void setGain(csc::SignalID signalId,double gain) {}
				
				virtual void arm(csc::SignalID signalId,CSCMultiWaveRipples *r);
				virtual void arm(csc::SignalID signalId);
				virtual void arm(csc::SignalID signalId,bool);
				
				// meas clock
				
				virtual void measDacParClk(csc::UINT32 channel,double &f);
				virtual void measDcmDacClk(csc::UINT32 channel,double &f);
				virtual void measDacClk(csc::UINT32 channel,double &f);
				
				virtual void setMeasDacParClk(csc::UINT32 signalId,double f);
				virtual void setMeasDcmDacClk(csc::UINT32 signalId,double f);
				virtual void setMeasDacClk(csc::UINT32 signalId,double f);
                                
				virtual void setHfClock(csc::UINT32 signalId,bool on);
				virtual void setLfClock(csc::UINT32 signalId,bool on);
				
				// cal
				
				virtual void setCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				virtual void setCalibrationOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				
				virtual void setCalibrationBaseLineGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int value);
				virtual void setCalibrationBaseLineOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int value);
				
				virtual void getCalibrationGain(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,int &value);
				virtual void getCalibrationOffset(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,int &value);
				
				virtual void getCalibrationBaseLineGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int &value);
				virtual void getCalibrationBaseLineOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,bool positive,int &value);
				
				//
				
				virtual void linkLfFSPositive(csc::UINT32 signalId,bool on);
				virtual void linkLfFSNegative(csc::UINT32 signalId,bool on);
				
				//
				
			        void dumpEeprom();
				void resetAdcDacCalData();
				bool restoreEepromCalData(csc::UINT32 signalId);
				void resetEeprom(csc::UINT32 signalId);

				virtual void writeCalDataToEeprom(csc::UINT32 signalId);
				virtual void readCalDataFromEeprom(csc::UINT32 signalId);
				
				// trigger (obsolete)
				
				/*virtual void setTriggerMode(csc::SignalID signalId	, const CSC::DMD::CSCTriggerMode	&);
				virtual void connectTriggerEvent(csc::SignalID signalId	, const CSC::DMD::CSCEventType	&,	const CSC::DMD::CSCTriggerSource &, const CSC::DMD::CSCTriggerCondition &);
				
				
				virtual void doSoftwareTrigger(csc::SignalID signalId); 	// obsolete  */
				
				virtual void forceEvent(csc::UINT32 signalId,CSC::DMD::CSCTriggerForceEvent fe);
				
				// trigger
				
				virtual void selectStartInput(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &);
				virtual void selectStepTrigger(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &);
				virtual void selectRampCtrl(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &);
			
				//
				
				virtual void refresh(csc::UINT32 signalId);
	

	private:
				virtual void apply(csc::SignalID signalId,CSCMultiWaveArbitraryWave*);
				virtual void apply(csc::SignalID signalId,CSCMultiWaveRampWave*);
				virtual void apply(csc::SignalID signalId,CSCMultiWaveSineWave*);

};

#endif

