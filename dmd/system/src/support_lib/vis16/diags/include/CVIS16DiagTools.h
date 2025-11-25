#pragma once
#if !defined(_CVIS16_DIAG_TOOLS_H_)
#define      _CVIS16_DIAG_TOOLS_H_

/*******************************************************************************
 *             Copyright(C) 2018 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   Task01.h
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains a base class for all VIS16 diags and calls.
 *     It extends CTaskBase with some VIS16 specific stuff.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * Aug 16, 2005 Raimund Baltin       -  Created
 * Mar 26, 2018 Eric Lau             -  Diags now run for selected pin list
 *-------------------------------------------------------------------------------
 * INCLUDES
 */

#include <iostream> 
#include "dcTaskBase.h"
#include <VIS16Type.h>
#include <set>
#include <map>
#include <vector>
#include <string>
#include <stdexcept>
#include <sstream>
#include <bitset>
#include <exception>

//#include "rtts_stubs.h"				// /vobs/src/include/rtts_stubs.h //low level tester r/w
//#include "TestExecApi.h"			// For "tester->"

using namespace DCV;

#define LOGFILE (std::cout)
#define ML_BEGIN    do {                     // start of a measurement loop
//#define ML_END(x)   } while(loopMsmnt(x));   // end of measurement loop, loops if x == false
											 // user wants to repeat measurem
											 // TODO: This is temporarty solution for ReportMsrmntResult
#define ML_END(x)\
	} while(loopMsmnt(x));\
	if(DiagSupportLib::DiagUserReset()){\
		m_dlog->DLogTestMessage(1,"%s Interrupted By User",DiagSupportLib::GetExternalName());\
		return keTR_ABORTED;\
	}

                                             
#define SERIAL_CHANNEL_LOOP_BEGIN \
   { utl_IPinML iPins = DiagSupportLib::GetTaskConfiguredPins();\
   for(utl_IPinMLIter pIter = iPins.Begin(); !pIter.End(); pIter++)\
   {\
      if (slot() != (*pIter).GetBoardSlot())\
        continue;\
      ch = (*pIter).GetBoardChannel();

#define SERIAL_CHANNEL_LOOP_END } setChannel(selectedChannels());}
                                             
class  CSCHP34401AMeter;

class AbortTestException: public std::exception
{
   public:
      AbortTestException(const std::string& name = "unknown", const std::string& meas = "") :
         m_name(name), m_measurement(meas) {};
      virtual ~AbortTestException() {};
      const std::string& testName() const {return m_name;};
      const std::string& measurement() const {return m_measurement;};
      
   private:
      std::string m_name;
      std::string m_measurement;
};

class CSCVis16TaskBase: public CTaskBase
{
public:
    typedef csc::UINT32 CalValues[16];
    enum LogLevel {LOG_NONE = 0, LOG_PASS = 1, LOG_FAIL = 2, LOG_ALL = 255};
    enum TraceLevel {TRACE_NONE, TRACE_VERBOSE = 1, TRACE_EXPANDED=2, TRACE_MODERATE=4,
                     TRACE_TERSE=8, TRACE_ALL=255};
    CSCVis16TaskBase();
    virtual ~CSCVis16TaskBase();
    
    virtual bool test() = 0;

    void enableTrigTriState();
    void disableTrigTriState();

    int runTask();
	virtual void UpdateCharParams(); //SMC+ support
    void loadDiagonalResMap(int slot);
    CSCVIS16Type* inst() {return m_inst;};

    int  slot() {return m_slot;}

    csc::SignalID sig() {return m_signal;};
    csc::SignalID sig(csc::UINT32 channel) {return channelToSignal(channel);};

    int channel() {return m_channel;};
    void setChannel(int ch) {m_channel = ch; m_signal = channelToSignal(m_channel);};

    bool isReadSampleRam() {return m_readSampleRam;};

    bool result() {return m_result;};
    void setResult(bool pass) {m_result = pass;};

    void setPass();
    void setFail() {m_result = false;};
    //int firstChannel() {return m_firstChannel;};
    //int lastChannel() {return m_lastChannel;};
    CSCHP34401AMeter* vm(); 
    bool loopMsmnt(bool passed);
    bool noStoreCal() {return m_noStoreCal;};
    

protected:
    bool isVi1x();
    int allChannels() {return 32;};
    int selectedChannels() {return 33;};
    const std::vector<int> allChannelsList();
    const std::vector<int>& channels() {return m_channels;};

    virtual bool initSlot(int slot);
    virtual csc::SignalID channelToSignal(csc::UINT32 channel); 
    void log(const std::string& str, LogLevel l = LOG_ALL);
    void trace(const std::string& s, TraceLevel t = TRACE_ALL);
    void traceFail( const char* message );
    std::stringstream& msg() {return m_msgStream;};
    void newMsg() {m_msgStream.clear(),m_msgStream.str("");}; 
    std::stringstream& msg(const std::string& newStr) {m_msgStream.clear(),m_msgStream.str("");m_msgStream << newStr;return m_msgStream;};

    int breakLevel() {return m_breakLevel;};
    void setBreakLevel() {DiagSupportLib::GetCharParameter("BREAK_LEVEL", m_breakLevel);};
    
    static void waitms(double waitTime);
    static void wait(double waitTime);
    double triggerAndMeasure(csc::SignalID sig,
						double delay, double waitUntilMeasureReady); 
    void readAndDisplayRam(csc::SignalID sig );
    double VIonMeasureAndOff(const char* message,  int stoplevel,  csc::SignalID sig,
						double delay, double waitUntilMeasureReady);
    void breakpoint(const std::string& message,  int stopLevel=0);
    #if 0 // SPR 129926
    int displayRegData(int channel,	const std::string& testName, int &testNameflag,
                       const std::string& resultName,	const std::string& unit,
                       int digits, csc::UINT32 actualValue, 	csc::UINT32 vLoLimit,
                       csc::UINT32 vHiLimit, int &hdrflag, int calVal);
    #else
    int displayRegData( int channel, const std::string& resultName, STI_UNITS unit,
                        csc::UINT32 actualValue, csc::UINT32 vLoLimit, csc::UINT32 vHiLimit, int testId );
    #endif
    #if 0 // SPR 129926
    int displayDcData(int channel, const std::string& testName,int &testNameflag,
                      const std::string& resultName, const std::string& unit, int	digits,
                      double expectValue, double actualValue,
                      double offsetAdj, double rngError,
                      int useFsrError, double fsrError, double fsRange,int &hdrflag, int calVal);
    #else
    int displayDcData(int channel, const std::string& resultName, STI_UNITS unit,
                      double expectValue, double actualValue,
                      double offsetAdj, double rngError,
                      int useFsrError, double fsrError, double fsRange, int testId);
    #endif
    #if 0 // SPR 129926
    int displayDcDataAbslimit(int channel, const std::string& testName,	int   &testNameflag,
                              const std::string& resultName, const std::string& unit,
                              int digits,	double actualValue, double vLoLimit, double vHiLimit,
                              int &hdrflag, int calVal);

    #else
    int displayDcDataAbslimit(int channel, const std::string& resultName, STI_UNITS units,
                              double actualValue, double vLoLimit, double vHiLimit, int testId);
    #endif
    bool checkAndDisp(double value, double lowLim, double highLim,  const char* str, int channel, STI_UNITS units );
    bool checkAndDispResultTemp(double value, double lowLim, double highLim, const std::string& str, int testId);
    bool checkAndDispInt( int readStatus, int lowLim, int highLim, const char* str, int testId );
    #if 0  // SPR 129926
    bool checkAndDispCalError(const std::string& str1, double value, const std::string& unit, double fsRange,  
						double lowLim, double highLim, const std::string& str2, const std::string& str3);
    #else
    bool checkAndDispCalError( const std::string& str1, double value, STI_UNITS units, double fsRange,  
                               double lowLim, double highLim, 
                               const std::string& str2, const std::string& str3, int testId );
    #endif
    bool checkVCompBinarySearch(csc::SignalID sigID, signed int VNr, double forceRange, double forceValue, 
                                signed int nReadings, signed int nrOfIntegrations, signed int hystereOn, signed int &readCompSwiched,
                                double &voltageAtEnd, const std::string& message);
    void setPowerAmpVolt(csc::UINT32 slot, int channel );
    double vis16measDMM(double measTime);
    void setDMMVoltMode(double vRange, signed int mode, signed int sample, double &measTime);
    void setDMMPath(signed int mode, signed int busDMM, signed int guardOn);
    csc::UINT32 convert2twoComp_15bit(double value);
    csc::UINT32 convert2twoComp_12bit(double value);
    signed int getVersion();
    double getResistorValue(vis16::CSCVIS16StCalLoad resist);
    double gbl() {return m_gbl;};
    double gbh() {return m_gbh;};
    void gateOffVMode(csc::SignalID sig );
    void display(const std::vector<double>& data, const std::string& caption = "",
                   const std::string& x = "x", const std::string& y = "y",
                   bool logX = false, bool logY = false);
    void display(DspWaveform *dspWave);

    virtual void initTestName(){m_dLog->DLogTestMessage( 1, "Child InitTestName not found!!! \nCalling parent iniTestName");}//TODO:: Remove dlogger after!
    void setTestName( std::string name ) { m_currentTestName = name; }
    std::string& getTestName() { return m_currentTestName; }
	void loadChkCalValues(csc::UINT32 slot, csc::UINT32 mask);
    
private:
    static int getNumberOfVis16Instruments ( );
    int getLogLevel(LogLevel l);
    char* const* setupGraph(const std::string& device,
                        const std::string& caption,
                        const std::string& x,
                        const std::string& y,
                        bool logX, bool logY,
                        bool autoIncrement,
                        double start,
                        double increment);

    CSCVIS16Type* m_inst; 
    int m_channel;
    //int m_firstChannel;
    //int m_lastChannel;
    int m_slot;
    csc::SignalID m_signal; 
    std::stringstream m_msgStream;
    bool m_readSampleRam;
    bool m_result;
    CSCHP34401AMeter* m_vm;
    csc::teOnlineMode m_testerMode;
    int m_breakLevel;
    std::vector<int> m_channels;
    bool m_noStoreCal;
    double m_gbl;
    double m_gbh;
    char** m_args;

    int m_curTestID;
    std::string m_currentTestName;

protected:
	DCV::GenericDlog *m_dLog;
};



#endif   //   _CVIS16_DIAG_TOOLS_H_
