/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveTypGenerator.h
\par        Project:
               Multiwave
\brief      MultiWaveTypGenerator
\author     Marten Wobst
\par        $Date: 2007-06-29 11:41:14 +0200 (Fri, 29 Jun 2007) $
\version    1.0
\par        $Revision: 2224 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTIWAVE_MULTIWAVE_8_GEN_TYPE_H
#define CSC_MULTIWAVE_MULTIWAVE_8_GEN_TYPE_H

#include "CSCMultiWaveTypeDigitizer.h"
#include "CSCMultiWaveGeneratorTools.h"
#include <stdio.h>

class CSCMultiWaveRipples;
class CSCMultiWaveTypeGenerator : public CSCMultiWaveTypeDigitizer
{
	public:		CSCMultiWaveTypeGenerator(CSCRM_ResMapInterface *pRsMap);
			    ~CSCMultiWaveTypeGenerator();
				// hf / filter
				
				void setAwgHfFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections);
				void setAwgHfRange(csc::SignalID signalId,double range);
				void setAwgHfBaseline(csc::SignalID signalId,double baseP, double baseN );

				
				// lf / filter
				
				void setAwgLfFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections);
				void setAwgLfRange(csc::SignalID signalId,double range);
				void setAwgLfBaseline(csc::SignalID signalId,double baseP, double baseN );


				void startAwg(csc::SignalID signalId);
				void stopAwg(csc::SignalID signalId);
				void applyAwg(csc::SignalID signalId,CSCMultiWaveRipples *);
				void setGain(csc::SignalID signalId,CSC::DMD::CSCSignalPath path,double amplitude,double gain);
				void setGain(csc::SignalID signalId,double gain);
				
				void armAwg(csc::SignalID signalId,CSCMultiWaveRipples *r);
				void armAwg(csc::SignalID signalId);
				
				// meas clock
				
				void measDacParClk(csc::SignalID signalId,double &f);
				void measDacClk(csc::SignalID signalId,double &f);
				
				void setMeasDacParClk(csc::UINT32 signalId,double f);
				void setMeasDacClk(csc::UINT32 signalId,double f);
				
				void setAwgHfClock(csc::SignalID signalId,bool on);
				void setAwgLfClock(csc::SignalID signalId,bool on);
				
				// void doAwgSoftwareTrigger(csc::SignalID signalId);	// obsolete
				
				void setAwgCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				void setAwgCalibrationBaseLinePositiveGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				void setAwgCalibrationBaseLinePositiveOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				void setAwgCalibrationBaseLineNegativeGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);
				void setAwgCalibrationBaseLineNegativeOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath path,int value);


				void readAwgCalDataFromEeprom(csc::UINT32 signalId);
				void writeAwgCalDataToEeprom(csc::UINT32 signalId);
};

#endif
