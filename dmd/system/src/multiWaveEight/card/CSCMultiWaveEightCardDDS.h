/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCardDDS.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2006-02-16 15:41:19 +0100 (Thu, 16 Feb 2006) $
\version    1.0
\par        $Revision: 496 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_8_DDS_H
#define MULTIWAVE_8_DDS_H

// mw

#include "CSCMultiWaveEightParts.h"

// dmd

#include "CSCBasicTypes.h"
#include "CscDmdApi.h"

// std

#include <map>

// class

class CSCMultiWaveEightCardDDS : public CSCMultiWaveCardParts
{
	public:
				CSCMultiWaveEightCardDDS(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardDDS();
				
				// dds
				
				virtual void setRefFrequency(csc::UINT32 signalId,CSC::DMD::CSCClockSelection,double);
				virtual void setRefFrequency_AML(csc::UINT32 signalId,CSC::DMD::CSCClockSelection,double);
				virtual void enableRefClock(csc::UINT32 signalId,CSC::DMD::CSCClockSelection,bool enable);
				virtual void powerUpRefClock(csc::UINT32 signalId,CSC::DMD::CSCClockSelection,bool enable);
				
				virtual bool getPLLState(CSC::DMD::CSCClockSelection);
				
				void initRegister();
				void init();
				std::string className() { return "CSCMultiWaveEightCardDDS"; }
				
				virtual csc::UINT32 getDDSMultiplier();
				
	protected:	
	
				class CSCMultiWaveDDSSetup
				{
					public:	  	CSCMultiWaveDDSSetup();
								CSCMultiWaveDDSSetup(long double frequency,bool used = false,bool enabled = false);
									
								~CSCMultiWaveDDSSetup();
								void setFrequency(long double frequency);
								void setUsed(bool used);
								void setEnabled(bool enabled);
								
								
					private:	long double m_frequency;
								bool		m_used;
								bool		m_enabled;
				};
				
				std::map<CSC::DMD::CSCClockSelection,CSCMultiWaveDDSSetup>		m_ddsSetupShadow;
};

#endif
