//************************************************************************
//
//   Revision Information:
//
//   $Revision: 1 $
//   $Date: $
//   $Author: raimund $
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

#ifndef _UT_VIS16DIAGUTIL_H_
#define _UT_VIS16DIAGUTIL_H_

#include "UT_CSimpleDiagUtil.h"
#include <VIS16Type.h>
#include <VIS16CardImp.h>
#include <vector>
#include <string>
#include <sstream>
#include <CSCHP34401AMeter.h>


class VIS16Test : public UTTest<CSCVIS16Type>
{
   public:
      typedef csc::UINT32 CalValues[16];
      VIS16Test(csc::UINT32 key, const std::string description);
      virtual ~VIS16Test();

      virtual bool test() = 0;

      static bool saveAsAWAV(std::vector<double> data, const std::string& filename,
                             const std::string& name = "", double sampleOffset=1.0,
                             const std::string& xUnit = "x", const std::string& yUnit = "y");
 
      static int getNumberOfVis16Instruments ( );
      static void loadDiagonalResMap();
      void printCalValues();




   private:
      void printCalValue(const std::string& name, CalValues&  values);
      void getCalRegs(csc::UINT32 reg, CalValues& values);
void  logMessage (std::stringstream& sout);
void  printDCMeasureHdr();


   protected:
      virtual csc::SignalID channelToSignal(csc::UINT32 channel);
      virtual csc::UINT32 allChannels() {return 32;};
int displayDcData2( 	int channel);

int displayDcData( 	int channel,
			const std::string& testName,
			int    &testNameflag,
			const std::string& resultName,
			const std::string& unit,
			int	digits,
			double expectValue,
			double actualValue,
			double highGB,
			double lowGB,
			double offsetAdj,
			double rngError,
			int useFsrError,
			double fsrError,
			double fsRange,
			int    &hdrflag,
			int calVal);

int displayDcDataAbslimit( 	int channel,
				const std::string& testName,
				int   &testNameflag,
				const std::string& resultName,
				const std::string& unit,
				int	digits,
				double actualValue,
				double vLoLimit,
				double vHiLimit,
				int    &hdrflag,
				int calVal);


int displayRegData( 	int channel,
				const std::string& testName,
				int    &testNameflag,
				const std::string& resultName,
				const std::string& unit,
				int	digits,
				csc::UINT32 actualValue,
				csc::UINT32 vHiLimit,
				csc::UINT32 vLoLimit,
				int    &hdrflag,
				int calVal);

//int VIS16Test::compareRegData( 
//				int: slot,
//				int: channel,
//				std::string testName,
//                                int    &testNameflag,
//				string resultName,
//                                csc::UINT32 write_data,
//                                csc::UINT32 expect_data,
//                                csc::UINT32 actual_data,
//                                int &hdrflag
//                                );
double  normToUnit (  const std::string& unitStr,
                                     double inValue);
bool checkVCompBinarySearch(csc::SignalID sigID, 		// binary search of switching point
				long VNr, 			// number of Comp 1=V1,   2=V2
				double forceRange, 		// force and meas range  2V,6V, 20V, 60V
				double forceValue, 		// forced voltage = expected comparator switch voltage
				long nReadings,			// number of reading per voltage
				long nrOfIntegrations,		// number of komplete circle integrations - not supported until now
				long hystereOn,			// measue hystere 0=off,  1=from low to high,  2=from high to low
				long &readCompSwiched,		// read status whether comparator switched, 1= swiched ok
				double &voltageAtEnd,
				const std::string& message 		// meassage for breakpoint
				);

void  dispTestHeader(int channel, int testNr, const std::string& str);      
      void readAndDisplayRam(const std::string& message, csc::SignalID sig );
      void setPowerAmpVolt(int channel );
      void setup();
      void setdown();
      long getVersion();
      bool checkVComp(csc::SignalID sigID, 		// linear search of switching point
					long VNr, 					// number of Comp 1=V1,   2=V2
					double vExpect, 			// forced voltage = expected comparator switch voltage
					double vRange, 				// force and meas range  2V,6V, 20V, 60V
					double vDelta,  			// +-volage for comparator voltage regarding vExpect
											// start = vRange-vDelta;  stop= vRange+vDelta
					long vSteps,				// number of voltage steps
					long nReadings,		// number of reading per voltage
					double breakLimit,		// reading limit for break , typ 0.5
					long &readCompSwiched,		// read status whether comparator switched, 1= swiched ok
					double &readCompAtBreak,
					double &voltageAtBreak,
					 csc::UINT32 module,
					 csc::UINT32 slot);
		void gateOffVMode(csc::SignalID sig );
		void gateOffIMode(csc::SignalID sig );
		void VIonOff(csc::SignalID sig );
		double triggerAndMeasure(const std::string& message,  int stoplevel,  csc::SignalID sig,
							double delay, double waitUntilMeasureReady);
		double triggerAndMeasure(csc::SignalID sig, double delay, double waitUntilMeasureReady);
		double VIonMeasureAndOff(const std::string& message,  int stoplevel,  csc::SignalID sig,
						double delay, double waitUntilMeasureReady);
		void dispString(const std::string& str);
		void checkAndDisp(double value, double lowLim, double highLim,  const std::string& str);
		void checkAndDispResult(double value, double lowLim, double highLim,  const std::string& str);
		void checkAndDispResultCurr(double value, double lowLim, double highLim, const std::string& str);
		void checkAndDispResultTemp(double value, double lowLim, double highLim, const std::string& str);
		void checkAndDispCalError(const std::string& str1, double value, const std::string& unit, double fsRange,
						double lowLim, double highLim, const std::string& str2, const std::string& str3);
		csc::UINT32 convert2twoComp_15bit(double value);
		csc::UINT32 convert2twoComp_12bit(double value);
		double getResistorValue(	vis16::CSCVIS16StCalLoad resist);
		double vis16measDMM(double measTime);
		void setDMMVoltMode(double vRange, long mode, long sample, double &measTime);
		void setDMMPath(long mode, long busDMM, long guardOn);
		
};


#endif

