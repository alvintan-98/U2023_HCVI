#pragma once
/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CMultiWaveDiagTools.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2006-04-04 15:09:52 +0200 (Tue, 04 Apr 2006) $
\version    1.0
\par        $Revision: 603 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MW_DIAG_TOOLS_H
#define CSC_MW_DIAG_TOOLS_H

// multiwave

#include <CSCMultiWaveTypeAll.h>

// diags

#include "CSimpleDiagTools.h"

// std

#include <iostream> 
#include <vector>
#include <string>
#include <stdexcept>
#include <sstream>
#include <bitset>
#include <exception>

// diamond



class  CSCHP34401AMeter;

// not realy nice

#define uV      *0.000001
#define mV      *0.001
#define  V      *1
#define kV      *1000

#define fA      *0.000000000000001
#define pA      *0.000000000001
#define nA      *0.000000001
#define uA      *0.000001
#define mA      *0.001
#define A       *1

#define mHz     *0.001
#define Hz      *1
#define kHz     *1000
#define MHz     *1000000
#define GHz     *1000000000

#define s       *1
#define ms      *0.001
#define us      *0.000001
#define ns      *0.000000001
#define ps      *0.000000000001

#define uOhm    *0.000001
#define mOhm    *0.001
#define Ohm     *1
#define kOhm    *1000
#define MOhm    *1000000
#define GOhm    *1000000000

#define dBc      *1
#define dB      *1
#define dBm     *1
#define dBm0    *1
#define dBm0c   *1
#define dBm0p   *1
#define dBV     *1

#define pF      *0.000000000001
#define nF      *0.000000001
#define uF      *0.000001
#define mF      *0.001
#define F       *1

#define nW      *0.000000001
#define uW      *0.000001
#define mW      *0.001
#define W       *1
#define kW      *1000
#define MW      *1000000

#define nH      *0.000000001
#define uH      *0.000001
#define mH      *0.001
//#define H       *1
#define kH      *1000

#define CH_LOOP for(std::vector<int>::const_iterator it = channels().begin(); it != channels().end(); ++it)\
				{	mw_chIdx = *it; loopSignal = channelToSignal( mw_chIdx );

#define LOOP_END	}; 	


#define AWG_LOOP for(std::vector<int>::const_iterator it = channels().begin(); it != channels().end(); ++it)\
				{	mw_chIdx = *it; loopSignal = channelToSignal( mw_chIdx );\
					if((mw_chIdx & 1)) continue;
					
																					
#define ACP_LOOP for(std::vector<int>::const_iterator it = channels().begin(); it != channels().end(); ++it)\
				{	mw_chIdx = *it; loopSignal = channelToSignal( mw_chIdx );\
					if(!(mw_chIdx & 1)) continue;					

#define ML_BEGIN    do {  
	// start of a measurement loop
#define ML_END(x)   } while(loopMsmnt(x));   
	// end of measurement loop, loops if x == false user wants to repeat measurem


// class

class CSCMultiWaveTaskBase: public CSimpleTaskBase<CSCMultiWaveType>
{
	public:
				CSCMultiWaveTaskBase();
				virtual ~CSCMultiWaveTaskBase();
				
				virtual void loadDiagonalResMap(int slot)
				{
					unsigned int channelSelection = 0;
				
					for(std::vector<int>::const_iterator it = channels().begin(); it != channels().end(); ++it)
					{
						 channelSelection |= 1 << *it;
					}
					
					CSCMultiWaveTaskBase::staticLoadDiagonalResMap(slot, getNumberOfInstruments ( ) ,channelSelection);
				}
				
				virtual bool test() = 0;
				
				// fx
				
                double measDMM(double measTime);
		bool loopMsmnt(bool passed);
				
				virtual int checkState()
				{
					return 0;
					//return CSimpleTaskBase<CSCMultiWaveType>::CheckState();
				}
		// SPR 130111 note - added to resolve crash after calling GetAnswer function from dcTaskBase.h		
     	teDcAnswer GetAnswer(const char* szQuestion, teDcAnswerChoice type, teDcAnswer defaultAnswer)
     	{return defaultAnswer; } //keDC_YES,keDC_OK keDC_CANCEL
     	// end SPR note 
     	
		void setTestName(const char *testNameStr) 
		{ 
			m_testName = testNameStr;
		}
		
	protected:
				virtual int allChannels();
				int allAwgChannels();
				int allAcpChannels();

				virtual csc::SignalID channelToSignal(csc::UINT32 channel);
			int displayDcDataOSI(	int testINumber,  
									int channel,
									const std::string& testName,
									const std::string& resultName,
									STI_UNITS unit, 
									double expectValue,
									double actualValue,
									double highGB,
									double lowGB,
									double offsetAdj,
									double rngError,
									int useFsrError,
									double fsrError,
									double fsRange,
									int calVal,
									int slot);

				int displaydBDataOSI(	int testINumber,  
									int channel,
									const std::string& testName,
									const std::string& resultName,
									STI_UNITS unit, 
									double expectValue,
									double actualValue,
									double highGB,
									double lowGB,
									double offsetAdj,
									double rngError,
									int useFsrError,
									double fsrError,
									double fsRange,
									int calVal,
									int slot);
								
				unsigned int loopSignal;
				unsigned int mw_chIdx;
	private:
				enum channelPositions
				{
					CP_ALL_CHANNELS = 8,
					CP_AWG_CHANNELS = 9,
					CP_ACP_CHANNELS = 10,
				};
	            std::string m_testName;
				static void staticLoadDiagonalResMap(int slot, int ni, unsigned int channelSelection);
		
};
	

#endif
