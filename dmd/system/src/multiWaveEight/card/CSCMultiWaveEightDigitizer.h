/*****************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightDigitizer.h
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
      
#ifndef MULTIWAVE_8_CARD_DIGITIZER_H
#define MULTIWAVE_8_CARD_DIGITIZER_H


// mw

#include "CSCMultiWaveEightParts.h"
#include <stdarg.h>
#include <sstream>
#include <iostream>
#include "CSCMultiWaveDigitizerTools.h"
#include "CardImpBase.h"
#include <stdio.h>

// dmd


// std

#include <vector>
#include <string>
#include <map>

// class

class CSCMultiWaveRipples;
class CSCMultiWaveEightCardDigitizer : public CSCMultiWaveCardParts
{
	public:
				CSCMultiWaveEightCardDigitizer(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDigitizer();

				virtual void initRegister();
				void init();
				virtual std::string className() { return "CSCMultiWaveEightCardDigitizer"; }	

				// get
				
				virtual void getStatus(csc::UINT32 channel,CSC::DMD::CSCRunStatus &);
				virtual bool waitForCaptureFinish(csc::SignalID signalId,csc::UINT32 loopCount);

				// set

				virtual void setLfOSRMode(csc::SignalID signalId,unsigned int f1,unsigned int f2,unsigned int f3);

				virtual void clockPath(csc::SignalID signalId, CSC::DMD::CSCSignalPath path, bool isReset = false);
				virtual void arm(csc::SignalID signalId,CSC::DMD::CSCSignalPath path);
				
				virtual void start(csc::SignalID signalId);
				virtual void stop(csc::SignalID signalId);
				
				// hf /filter
				
				virtual void setHfLowPassFilter(csc::SignalID signalId, CSC::DMD::CSCFilterSelections filter);
				virtual void setHfRange(csc::SignalID signalId,double range,CSC::DMD::CSCChannelConfiguration mode);
				virtual void setHfInputTermination(csc::SignalID signalId,CSC::DMD::CSCChannelConfiguration mode);	// renamed
				virtual void setHfTermMinus(csc::SignalID signalId,CSC::DMD::CSCDIGHighFreqTermination term);
				virtual void setHfTermPlus(csc::SignalID signalId,CSC::DMD::CSCDIGHighFreqTermination term);
				
				virtual void getHfInputTermination(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode);
				
				virtual void getLfRangeMode(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode);
				virtual void getHfRangeMode(csc::UINT32 channel,CSC::DMD::CSCChannelConfiguration &mode);
				
				//virtual void getXFRangeDivider(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,double &divider);
				
				// lf /filter
				
				virtual void setLfLowPassFilter(csc::SignalID signalId, CSC::DMD::CSCFilterSelections filter);  
				virtual void setLfRange(csc::SignalID signalId,double range,CSC::DMD::CSCChannelConfiguration mode);
				//virtual void setLfInputMode(csc::SignalID signalId,CSC::DMD::CSCChannelConfiguration mode);	// obsolete
				
				virtual void apply(csc::SignalID signalId,CSCMultiWaveRipples *r);
				
				// 
				
				virtual void powerUpLf(csc::SignalID signalId,bool powerUp);
				
				// 
				
				virtual void getHfRange(csc::UINT32 channel,double &range);
				virtual void getLfRange(csc::UINT32 channel,double &range);
				
				virtual void getHfRange(csc::UINT32 channel,multiwave::digitizer::hf::range_t &range);
				virtual void getLfRange(csc::UINT32 channel,multiwave::digitizer::lf::range_t &range);
				
				virtual void getHfLowPassFilter(csc::UINT32 channel, CSC::DMD::CSCFilterSelections &filter);
				virtual void getLfLowPassFilter(csc::UINT32 channel, CSC::DMD::CSCFilterSelections &filter);
				
				// not in type 
				
				virtual void clearSampleCount(csc::SignalID signalId);
				virtual double getApplyRange(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,bool *isOk = NULL);
				
				//
				
				virtual void resetLf(csc::UINT32 signalId);
				
				// meas clock
				
				virtual void measAdcParClk(csc::UINT32 channel,double &f);
				virtual void measAdcClk(csc::UINT32 channel,double &f);
				
				virtual void setMeasAdcParClk(csc::UINT32 signalId,double f);
				virtual void setMeasAdcClk(csc::UINT32 signalId,double f);
				
				virtual void setHfClock(csc::UINT32 signalId,bool on);
				virtual void setLfClock(csc::UINT32 signalId,bool on);
				
				// cal
				
				virtual void setCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				virtual void setCalibrationOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				
				virtual void getCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int &value);
				virtual void getCalibrationOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int &value);
				
				//
				
				virtual void writeCalDataToEeprom(csc::UINT32 signalId);
				virtual void readCalDataFromEeprom(csc::UINT32 signalId);
				
				// trigger (obsolete)
				
				// virtual void setTriggerMode(csc::SignalID signalId	, const CSC::DMD::CSCTriggerMode	&);
				// virtual void connectTriggerEvent(csc::SignalID signalId	, const CSC::DMD::CSCEventType	&,	const CSC::DMD::CSCTriggerSource &, const CSC::DMD::CSCTriggerCondition &);
	
				// trigger
				
				virtual void selectStartInput(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &);
				virtual void selectStepTrigger(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &);
				virtual void selectRampCtrl(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &);
				
				
				// accu meas
				
				virtual void getMin(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,double &f);
				virtual void getMax(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,double &f);
				virtual void getAverage(csc::UINT32 channel,CSC::DMD::CSCSignalPath path,double &f);
				
				// convert
				
				virtual multiwave::digitizer::lf::range_t lfVoltageToEnum(double range,bool *isOk = NULL);
				virtual multiwave::digitizer::hf::range_t hfVoltageToEnum(double range,bool *isOk = NULL);
			
				virtual double lfEnumToVoltage(multiwave::digitizer::lf::range_t range,bool *isOk = NULL);
				virtual double hfEnumToVoltage(multiwave::digitizer::hf::range_t range,bool *isOk = NULL);
				
				virtual void getSegmentCount(csc::UINT32 channel,csc::UINT32 &segmentCount);
				
				//
				
				virtual void forceEvent(csc::UINT32 signalId,CSC::DMD::CSCTriggerForceEvent fe);
				
				// comparator
				
				virtual void setVOH(csc::UINT32 signalId,const CSC::DMD::CSCComparatorSelection &comp,double voltage);
				virtual void setVOL(csc::UINT32 signalId,const CSC::DMD::CSCComparatorSelection &comp,double voltage);
				virtual void setHystEnable(csc::UINT32 signalId,const CSC::DMD::CSCComparatorSelection &comp,bool enable);
				
				virtual void getVOH(csc::UINT32 channel,const CSC::DMD::CSCComparatorSelection &comp,double &voltage);
				virtual void getVOL(csc::UINT32 channel,const CSC::DMD::CSCComparatorSelection &comp,double &voltage);
				virtual void getHystEnable(csc::UINT32 channel,const CSC::DMD::CSCComparatorSelection &comp,bool &enable);
		
				
	protected:
				
				class ComparatorSetup
				{
					public:	 	ComparatorSetup()
								{
									setVOH(0.0);
									setVOL(0.0);
									setHystEnable(0.0);
								}
								
								~ComparatorSetup()
								{
								}
					
								void setVOH(double v)
								{
									m_voh = v;
								}
								
								double getVOH()
								{
									return m_voh;
								}
								
								void setVOL(double v)
								{
									m_vol = v;
								}
								
								double getVOL()
								{
									return m_vol;
								}
								
								void setHystEnable(bool e)
								{
									m_hystEnable = e;
								}
								
								bool getHystEnable()
								{
									return m_hystEnable;
								} 
								
					private:
								double m_voh;
								double m_vol;
								bool   m_hystEnable;
				};
	
				typedef std::map<CSC::DMD::CSCComparatorSelection,ComparatorSetup> 	comparatorSetups_t;
				typedef std::map<csc::UINT32,comparatorSetups_t>					allComparatorSetups_t;
				
				allComparatorSetups_t	m_allComparatorSetups;
				
				typedef std::map<CSC::DMD::CSCSignalPath,double>				pathPerRange_t;
				typedef std::map<csc::UINT32,pathPerRange_t>					rangePerChannel_t;
				
				typedef pathPerRange_t::iterator								pathPerRangeIt_t;
				typedef rangePerChannel_t::iterator								rangePerChannelIt_t;
				
				rangePerChannel_t		m_applyRangeByChannel;
				
};

#endif

