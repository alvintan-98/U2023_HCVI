/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypDigitizer.h
\par        Project:
               Multiwave
\brief      MultiWaveTypDigitizer
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTIWAVE_MULTIWAVE_8_DIG_TYPE_H
#define CSC_MULTIWAVE_MULTIWAVE_8_DIG_TYPE_H

#include "CSCMultiWaveSuperType.h"

class CSCMultiWaveTypeDigitizer : public CSCMultiWaveEightSuperType
{
	public:		CSCMultiWaveTypeDigitizer(CSCRM_ResMapInterface *pRsMap);
			    ~CSCMultiWaveTypeDigitizer();
				
				// get
				
				 void getAcpStatus(csc::UINT32 signalId,CSC::DMD::CSCRunStatus &);

				// set

				 void setAcpLfOSRMode(csc::SignalID signalId,unsigned int divider,CSC::DMD::CSCFilterTypeSettings mode);
				
				 void setAcpClockPath(csc::SignalID signalId, CSC::DMD::CSCSignalPath path, bool isReset = false);
				 void armAcp(csc::SignalID signalId,CSC::DMD::CSCSignalPath path);
				 void armAcp(csc::SignalID signalId,CSCMultiWaveRipples *r);
				 
				 void startAcp(csc::SignalID signalId);
				 void stopAcp(csc::SignalID signalId);
				
				// hf /filter
				
				 void setAcpHfLowPassFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections filter);
				 void setAcpHfRange(csc::SignalID signalId,double range ,CSC::DMD::CSCChannelConfiguration mode );
				 void setAcpHfInputTermination(csc::SignalID signalId,CSC::DMD::CSCChannelConfiguration mode);  // renamed
				 void setAcpHfTermMinus(csc::SignalID signalId,CSC::DMD::CSCDIGHighFreqTermination term);
				 void setAcpHfTermPlus(csc::SignalID signalId,CSC::DMD::CSCDIGHighFreqTermination term);
				
				// lf /filter
				
				 void setAcpLfLowPassFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections filter);  
				 void setAcpLfRange(csc::SignalID signalId,double range,CSC::DMD::CSCChannelConfiguration mode);
				// void setAcpLfInputMode(csc::SignalID signalId,multiwave::digitizer::lf::inputMode_t mode);	// obsolete	
				 
				 void applyAcp(csc::SignalID signalId,CSCMultiWaveRipples *r);
				 
				 //
				 
				 void powerUpLf(csc::SignalID signalId,bool powerUp);
				 
				 // meas clock
				 
				 void measAdcParClk(csc::UINT32 signalId,double &f);
				 void measAdcClk(csc::UINT32 signalId,double &f);
				 
				void setMeasAdcParClk(csc::UINT32 signalId,double t);
				void setMeasAdcClk(csc::UINT32 signalId,double t);
				
				void setAcpHfClock(csc::SignalID signalId,bool on);
				void setAcpLfClock(csc::SignalID signalId,bool on);
				
				//
				
				void resetAcpLf(csc::SignalID signalId);
				
				// new
				void setAcpCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				void setAcpCalibrationOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);	
				void readAcpCalDataFromEeprom(csc::UINT32 signalId);
				void writeAcpCalDataToEeprom(csc::UINT32 signalId);
				
				bool waitForAcpCaptureFinish(csc::UINT32 signalId,csc::UINT32 loopCount = 2000);
  void enableOutputClock(csc::UINT32 signalId, bool enable);
	private:
				typedef struct
				{
					unsigned int f1;
					unsigned int f2;
					unsigned int f3;
					
				} OSRFilterRow_t;
	
				void initOSRfilterMap();
				bool isOSRPartial(OSRFilterRow_t &);
				
				typedef std::vector<OSRFilterRow_t>						osrFilterVector_t;
				typedef std::map<unsigned int,osrFilterVector_t> 		osrFiltersMap_t;
				typedef osrFiltersMap_t::iterator						osrFiltersMapIt_t;
				
				static osrFiltersMap_t *m_osrFiltersMap;
};

#endif
