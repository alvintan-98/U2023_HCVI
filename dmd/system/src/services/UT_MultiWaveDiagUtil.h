//************************************************************************
//
//   Revision Information:
//
//   $Revision: 482 $
//   $Date: 2006-02-13 17:38:32 +0100 (Mon, 13 Feb 2006) $
//   $Author: marten $
//
//************************************************************************
//
//   $Workfile: VIS16DiagUtil.h $
//
//------------------------------------------------------------------------
//
//   Copyright(c) Credence-SZ Systems GmbH, 2004
//
//   Version:       1.0
//
//   Date:          May, 07, 2004
//
//   Author:        Raimund Baltin
//
//   Description:   Utilities for simple diag or advanced unit test.
//
//
//
//************************************************************************

#ifndef _UT_MULTI_WAVEDIAGUTIL_H_
#define _UT_MULTI_WAVEDIAGUTIL_H_

#include "UT_CSimpleDiagUtil.h"
#include "CSCMultiWaveTypeAll.h"
#include <vector>
#include <string>
#include <sstream>
#include <CSCHP34401AMeter.h>


#define CH_LOOP     for( mw_chIdx=0;mw_chIdx<8;mw_chIdx++) { if(sig() & ( 1<<mw_chIdx)) { loopSignal = (sig()&0xFF000000) | (1<<mw_chIdx);
#define AWG_LOOP    for( mw_chIdx=0;mw_chIdx<4;mw_chIdx++) { if( sig() & ( 1<<(mw_chIdx*2))) { loopSignal = (sig()&0xFF000000) | (1<<(mw_chIdx*2));
#define ACP_LOOP(a)    for( mw_chIdx=0;mw_chIdx<4;mw_chIdx++) { if( a & ( 1<<(mw_chIdx*2+1))) { loopSignal = (a&0xFF000000) | (1<<(mw_chIdx*2+1));

#define LOOP_END    }}

#define     regWait     0.001

#define  T1     gettimeofday(&tv1, &tz);
#define  T2     gettimeofday(&tv2, &tz);
#define  T3     gettimeofday(&tv3, &tz);
#define  T4     gettimeofday(&tv4, &tz);

#define  T1T2  cout << "     dt T1-> T2 : "<<     getTdiff( tv1,tv2) /1000.0 << "ms" <<endl;
#define  T1T3  cout << "     dt T1-> T3 : "<<     getTdiff( tv1,tv3) /1000.0 << "ms" <<endl;

#define C_BLUE    "\033[39;34;1m"
#define C_YELLOW  "\033[39;33;1m"
#define C_GREEN   "\033[39;32;1m"
#define C_RED     "\033[39;31;1m"
#define C_OFF     "\033[0m"




class MultiWaveTest : public UTTest<CSCMultiWaveType>
{
   public:
      typedef csc::UINT32 CalValues[16];
      MultiWaveTest(csc::UINT32 key, const std::string description);
      virtual ~MultiWaveTest();

      virtual bool test() = 0;
      
   bool saveAsAWAV(vector<double> data, const string& filename,
                             const std::string& name, double sampleOffset,
                             const std::string& xUnit, const std::string& yUnit);

      static int getNumberOfMultiWaveInstruments ( );
      static void loadDiagonalResMap();

   protected:
      virtual csc::SignalID channelToSignal(csc::UINT32 channel);
      virtual csc::UINT32 allChannels() {return 0;}; // did not fine "All Channels" sin signal map definition so just use the first one
	
      static  int mgtMultiplier;
static  long mw_chIdx;
static  csc::UINT32 loopSignal;
static  int hdr;
static  int hdr2;
static  bool dispPassRes;
static  double mgtFreq;
static  double defaultFrequ;

static  double highGB;
static  double lowGB;
static  double offsetAdj ;
static  double rngError;
static  int    useFsrError;
static  double fsrError;
static  double fsRange;
static  int    calVal;
static  int    digits;

      
        
	public:
			// moved from normal ut
	
			 int displayDcData(int channel,const std::string& testName,int &testNameflag,const std::string& resultName,const std::string& unit,int	digits,double expectValue,double actualValue,double highGB,double lowGB,double offsetAdj,double rngError,int useFsrError,double fsrError,double fsRange,int    &hdrflag,int calVal,int module,int slot);
			 int displayRegData(int channel,const std::string& testName,int    &testNameflag,const std::string& resultName,const std::string& unit,int	digits,csc::UINT32 actualValue,csc::UINT32 vHiLimit,csc::UINT32 vLoLimit,	int &hdrflag,int calVal,int module, int slot);
			 int dlogDcData(int channel,const std::string& testName,const std::string& resultName,const std::string& unit, double expectValue,double actualValue,double offsetAdj);
			 void  logMessage (std::stringstream& sout) ;
			 void  printDCMeasureHdr();
			
			 double  normToUnit (  const std::string& unitStr,double inValue);
                         void setDMMPath(long mode, long busDMM, long guardOn);
			 
			 void setDMMVoltMode(double vRange, long mode, long sample, double &measTime);

			 double MWmeasDMM(double measTime);
                         void enableMWLog(bool enable);
                         CSC::DMD::CSCRunStatus  wait4Digitizer( long signals );
                         void setClk( csc::UINT32 signals ,CSC::DMD::CSCSignalPath  sigPath, double freq, CSC::DMD::CSCClockSelection dds ,bool onOff);

};


#endif

