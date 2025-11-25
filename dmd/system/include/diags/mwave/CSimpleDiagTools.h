#pragma once
/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSimpleDiagTools.h
\par        Project:
               Diags
\brief      diags
\author     Marten Wobst
\par        $Date: 2006-04-04 15:09:52 +0200 (Tue, 04 Apr 2006) $
\version    1.0
\par        $Revision: 603 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSIMPLE_DIAG_TOOLS_H
#define CSIMPLE_DIAG_TOOLS_H

// std

#include <iostream> 
#include <vector>
#include <string>
#include <stdexcept>
#include <sstream>
#include <bitset>
#include <exception>

// diags




#include "dcTaskBase.h"

// other

#include <CSCHP34401AMeter.h>

// dmd

#include "DspWaveform.h" 
#include "CInstrumentManager.h"
#include "UtilImpl.h"


using namespace DCV;

// defines                     

#define LOGFILE (std::cout)
#define ML_BEGIN    do {                     // start of a measurement loop
#define ML_END(x)   } while(loopMsmnt(x));   // end of measurement loop, loops if x == false
                                             // user wants to repeat measurem
                                             
#define SERIAL_CHANNEL_LOOP_BEGIN \
   { std::vector<int>::const_iterator ch;\
   for(ch = channels().begin(); ch != channels().end();++ch)\
   {\
      setChannel(*ch);

#define SERIAL_CHANNEL_LOOP_END } setChannel(selectedChannels());}
   
// forwar refs
                                          
class  CSCHP34401AMeter;

// class

class AbortTestException: public std::exception
{
	public:
			AbortTestException(const std::string& name = "unknown", const std::string& meas = "") 
			{
				m_name 			= name;
				m_measurement 	= meas;
			}
				
			virtual ~AbortTestException()
			{
			}
			
			const std::string& testName() const 
			{
				return m_name;
			}
			
			const std::string& measurement() const 
			{
				return m_measurement;
			}
		
	private:
	
			std::string m_name;
			std::string m_measurement;
};

// class

template <class ITYPE> class CSimpleTaskBase : public CTaskBase
{
	public:
	
		
		enum LogLevel 
		{
			LOG_NONE 	= 0, 
			LOG_PASS 	= 1, 
			LOG_FAIL 	= 2, 
			LOG_ALL 	= 255
		};
		
		enum TraceLevel 
		{
			TRACE_NONE		= 0, 
			TRACE_VERBOSE 	= 1, 
			TRACE_EXPANDED	= 2, 
			TRACE_MODERATE	= 4,
			TRACE_TERSE		= 8, 
			TRACE_ALL		= 255
		};
		
		CSimpleTaskBase(csc::teInstrumentType type)
		{
			m_intrumentType	= type;
			m_inst 			= NULL;
			m_channel 		= 0;
			m_slot 			= -1;
			m_signal 		= 0;
			m_vm 			= 0;
			m_testerMode 	= csc::keOffline;
			m_title			= 0;
			// m_dlog is created in the constructor of the base class: CTaskBase
		}
		
		~CSimpleTaskBase()
		{
			// m_dlog is deleted in the destructor of the base class: CTaskBase
		}
		
		virtual bool test() = 0;
		virtual void loadDiagonalResMap(int slot) = 0;
		
		virtual int runTask();
		virtual void UpdateCharParams();
		ITYPE* inst();
		//
		
		int  slot();
		
		//
		
		csc::SignalID sig();		
		csc::SignalID sig(csc::UINT32 channel);
		
		//
		
		int channel();		
		void setChannel(int channel);
		
		//
		
		bool result();
		
		void setResult(bool result);	
		void setPass();
		void setFail();
		
		//
		
		CSCHP34401AMeter* vm();	 		
		bool loopMsmnt(bool passed);
		void check();
		
		int getSlot()
		{
			return m_slot;
 		}
		
	protected:
	
	
		int		m_title;
		virtual int allChannels() = 0;			
		virtual csc::SignalID channelToSignal(csc::UINT32 channel) = 0; 
		
		virtual void readParameters();
		
		const std::vector<int> allChannelsList();
		const std::vector<int>& channels();
		
		void log(const std::stringstream& s, LogLevel l = LOG_ALL);
		void log(const std::string& str, LogLevel l = LOG_ALL) ;
		
		void trace(const std::stringstream& s, TraceLevel t = TRACE_ALL); 		
		void trace(const std::string& s, TraceLevel t = TRACE_ALL);
		
		std::stringstream& msg();		
		void newMsg();		 
		std::stringstream& msg(const std::string& newStr);
		
		static void waitms(double waitTime)
		{
			CSCUtilImpl::DMD_wait(waitTime / 1000.0);
		}
		
		static void wait(double waitTime)
		{
			CSCUtilImpl::DMD_wait(waitTime);
		}
			
		double measDMM();		
		void setDMMVoltMode(double vRange, signed int mode, signed int sample, double &measTime);
		double normToUnit(const std::string& unitStr,double inValue);
		
		std::string graphRes(double result, double lowLimit, double highLimit);
		
		double gbl();		
		double gbh();
	
		void display(const std::vector<double>& data, const std::string& caption = "",const std::string& x = "x", const std::string& y = "y",bool logX = false, bool logY = false);
		
		void display(DspWaveform *dspWave);		
		int getNumberOfInstruments();
	
		// DCV::GenericDlog *m_dlog; // m_dlog is declared in the base class: CTaskBase

	private:
	
		int getLogLevel(LogLevel l);		
		int getTraceLevel(TraceLevel t);
		
		char* const* setupGraph(const std::string& device,const std::string& caption,const std::string& x,const std::string& y,bool logX, bool logY,bool autoIncrement,double start,double increment);
	
		ITYPE* m_inst; 
		int m_channel;
		int m_slot;
		csc::SignalID m_signal; 
		std::stringstream m_msgStream;
		bool m_result;
		CSCHP34401AMeter* m_vm;
		csc::teOnlineMode m_testerMode;
		std::vector<int> m_channels;
		double m_gbl;
		double m_gbh;
		char** m_args;
		csc::teInstrumentType	m_intrumentType;
};

#include "_CSimpleDiagTools.cpp"

#endif

