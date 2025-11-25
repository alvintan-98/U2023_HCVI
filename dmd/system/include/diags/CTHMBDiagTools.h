
#if !defined(_CTHMB_DIAG_TOOLS_H_)
#define      _CTHMB_DIAG_TOOLS_H_

/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   Task01.h
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains a base class for all THMB diags and calls.
 *     It extends CTaskBase with some THMB specific stuff.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * Oct 04, 2007 Raimund Baltin       -  Created
 *-------------------------------------------------------------------------------
 * INCLUDES
 */

#include <iostream> 
#include "dcTaskBase.h"
#include <DIBUType.h>
#include <DIBUCardImp.h>
#include <DIBURegDef.h>
#include <CSCHP34401AMeter.h>
#include <stdexcept>
#include <sstream>
#include <iostream> 
#include <bitset>
#include <exception>

#include <UDSDiagSupport.h>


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
                                             
class CSCHP34401AMeter;
namespace CSC {
namespace Diag {
class CSCDiagSigGroup;
}}

namespace CSC {
namespace Services {
namespace THMB {
class THMBInterfaceImp;
}}}


class AbortTestException: public std::exception
{
   public:
      AbortTestException(const std::string& name = "unknown", const std::string& meas = "") :
         m_name(name), m_measurement(meas) {};
      virtual ~AbortTestException() throw() {};
      const std::string& testName() const {return m_name;};
      const std::string& measurement() const {return m_measurement;};
      
   private:
      std::string m_name;
      std::string m_measurement;
};

class CSCTHMBTaskBase: public CTaskBase
{
public:
    enum LogLevel {LOG_NONE = 0, LOG_PASS = 1, LOG_FAIL = 2, LOG_ALL = 255};
    enum TraceLevel {TRACE_NONE, TRACE_VERBOSE = 1, TRACE_EXPANDED=2, TRACE_MODERATE=4,
                     TRACE_TERSE=8, TRACE_ALL=255};
    CSCTHMBTaskBase();
    ~CSCTHMBTaskBase();
    
    virtual bool test() = 0;
    int runTask();
    
    void UpdateCharParams();

    void loadDiagonalResMap(int mod, int slot) throw ( std::domain_error );
    CSC::Services::Dibu::DIBUType* inst() {return m_inst;};
    CSC::Services::THMB::THMBInterfaceImp* thmb() {return m_thmb;};
    int  module() {return m_module;};
    int  slot() {return m_slot;};
    bool result() {return m_result;};
    void setResult(bool pass) {m_result = pass;};
    void setPass() {m_result = true;};
    void setFail() {m_result = false;};
    CSCHP34401AMeter* vm(); 
    bool loopMsmnt(bool passed) throw (AbortTestException);
    void check() throw (AbortTestException);
    

protected:
    void log(const std::stringstream& s, LogLevel l = LOG_ALL);
    void log(const std::string& str, LogLevel l = LOG_ALL);
    void trace(const std::stringstream& s, TraceLevel t = TRACE_ALL);   void trace(const std::string& s, TraceLevel t = TRACE_ALL);
    std::stringstream& msg() {return m_msgStream;};
    void newMsg() {m_msgStream.clear(),m_msgStream.str("");}; 
    std::stringstream& msg(const std::string& newStr) {m_msgStream.clear(),m_msgStream.str("");m_msgStream << newStr;return m_msgStream;};
    int breakLevel() {return m_breakLevel;};
    
    static void waitms(double waitTime);
    static void wait(double waitTime);
    void breakpoint(const std::string& message,  int stopLevel=0);
    void dispTestHeader(int testNr, const std::string& str);
    void printDCMeasureHdr();
    int displayRegData(const std::string& testName, int &testNameflag,
                       const std::string& resultName,	const std::string& unit,
                       int digits, csc::UINT32 actualValue, 	csc::UINT32 vLoLimit,
                       csc::UINT32 vHiLimit, int &hdrflag);
    int displayDcDataGlobal(const std::string& testName,int &testNameflag,
                      const std::string& resultName, const std::string& unit, int	digits,
                      double expectValue, double actualValue,
                      double offsetAdj, double rngError,
                      int useFsrError, double fsrError, double fsRange,int &hdrflag);
    int displayDcData(const std::string& testName,int &testNameflag,
                      const std::string& resultName, const std::string& unit, int	digits,
                      double expectValue, double actualValue,
                      double offsetAdj, double rngError, int &hdrflag);
    int displayDcDataFSR(std::string& testName,int &testNameflag,
                      const std::string& resultName, const std::string& unit, int	digits,
                      double expectValue, double actualValue,
                      double fsrError, double fsRange,int &hdrflag);
    int displayDcDataAbslimit(int channel, const std::string& testName,	int   &testNameflag,
                              const std::string& resultName, const std::string& unit,
                              int digits,	double actualValue, double vLoLimit, double vHiLimit,
                              int &hdrflag, int calVal);
    double normToUnit(const std::string& unitStr,double inValue);
    std::string graphRes(double result, double lowLimit, double highLimit);
    double gbl() {return m_gbl;};
    double gbh() {return m_gbh;};
    
private:
    void release();
    static int getNumberOfInstruments ( );
    int getLogLevel(LogLevel l);
    int getTraceLevel(TraceLevel t);

    CSC::Services::Dibu::DIBUType* m_inst; 
    CSC::Services::THMB::THMBInterfaceImp* m_thmb;
    int m_module;
    int m_slot;
    CSC::Diag::CSCDiagSigGroup* m_cscSigGroup;
    std::stringstream m_msgStream;
    bool m_result;
    CSCHP34401AMeter* m_vm;
    csc::teOnlineMode m_testerMode;
    int m_breakLevel;
    double m_gbl;
    double m_gbh;
    char** m_args;
};

#endif   //   _CTHMB_DIAG_TOOLS_H_
