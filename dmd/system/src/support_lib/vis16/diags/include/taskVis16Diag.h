#pragma once
#if !defined(_TASKVIS16DIAG_H_)
#define      _TASKVIS16DIAG_H_

///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2005-2018 by Xcerra, Milpitas, California.               //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    Xcerra reserves all rights, title and interest with respect        //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////

/*
 *
 * FILE   taskVis16Diags.h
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
 * Dec 20, 2017 Eric Lau             -  Added Functions for Vi1x compatibility
 *-------------------------------------------------------------------------------
 * INCLUDES
 */

#include "CVIS16DiagTools.h"
#include "vector"
#include "string"
#include "CSCDMMInterface.h"
 
 
// 	cout << "Run Test Read Versions " << endl;
//  	TestVersionRegister.run(0);
// 
// 	cout << "Run Test Registertest " << endl;
//  	TestTestRegister.run(0);
// 
// 	cout << "Run Test Temperatursensortest " << endl;
//  	TestTempSensor.run(0);
// 
//    //	for ( int i = 0; i < loops ; i++ )
//       {
// 	cout << "Run parallel STMux Test       " << endl;
//  	testStMux2.run(32);
// 
// 	cout << "Run parallel MeasureTestSingle" << endl;
// 	testVITestMeasureTestParallelSingle.run(32);
// 
// 	cout << "Run parallel MeasureTestMultiple" << endl;
// 	testVITestMeasureTestParallelMultiple.run(32);
// 
// 	cout << "Run parallel MeasureTestPeriod" << endl;
// 	testVITestMeasureTestParallelPeriod.run(32);
// 
//    cout << "Run parallel Pulsed Test"  << endl;
// 	testTestParallelVpulsed.run(32);
// 
//         if (getVersion()  >= 4) {
//    cout << "Run parallel Kelvintest" << endl;
//       testVITestKelvintest.run(32);
//    cout << "Run BPM Trigger Out/In Connection" << endl;
//       testTestTrigOutInConnection.run(0);
// cout << "Run parallel TMU Base Test" << endl;
//       testtmsBaseTest.run(32);
//    cout << "Run parallel Slewrate Measurement" << endl;
//       testTestMeasSlewRateTMU.run(32);
// 
// 	}
// 	cout << "Run Test SlewrateTest " << endl;
// 	testTestMeasureSlewRateParallel.run(32);
// 
// 
//        	for ( ch = startCh; ch <= stopCh; ch++ )
// 	{
// 		cout << "Run Test calForce Current        Channel: " << ch << endl;
//  		testcalMuxTest_ForceCurrent.run(ch);
// 
// 		cout << "Run Test calForce Voltage        Channel: " << ch << endl;
//  		testcalMuxTest_ForceVoltage.run(ch);
// 
// 		cout << "Run Voltage Comparator Tests     Channel: " << ch << endl;
//  		testVCompTestGoNogo.run(ch);
// 
// 		cout << "Run Current Comparator Tests     Channel: " << ch << endl;
// 		testICompTestGoNogo.run(ch);
// 
// 	}    // for ch
// 
// 	// test all diffamp channels
//       	for ( ch = 0; ch <= 7; ch++ )
// 	    {
//       cout << "Run Test diffAmp                 Channel: " << ch << endl;
//          testdiffAmpTest.run(ch+24);			// channel 0/1 .. 14/1
//       cout << "Run Test diffAmp CMRR            Channel: " << ch << endl;
//          testdiffAmpCMRRTest.run(ch+24);			// channel 0/1 .. 14/1
//           }
// 
//         if (getVersion()  >= 4) {
// 		cout << "Run parallel ADC InputFilter" << endl;
// 		testTestADCInputfilter.run(32);
// 		cout << "Run parallel Sinewave Voltage Modulation " << endl;
// 		testTestSinewaveGenerator.run(32);
// 		}
// 
// 	cout << "Run Test Output Leakage Current " << endl;


class Vis16TestVersionRegister:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestVersionRegister()
   {
   }
   ~Vis16TestVersionRegister()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vi1SmartMatrixTestVersionRegister:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vi1SmartMatrixTestVersionRegister()
   {
   }
   ~Vi1SmartMatrixTestVersionRegister()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16TestTestRegister:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestTestRegister()
   {
   }
   ~Vis16TestTestRegister()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};
 

class Vis16TestTempSensor:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestTempSensor()
   {
   }
   ~Vis16TestTempSensor()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};



class Vis16StMuxTest:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16StMuxTest()
   {
   }
   ~Vis16StMuxTest()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16TestMeasureTestSingle:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestMeasureTestSingle()
   {
   }
   ~Vis16TestMeasureTestSingle()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16TestMeasureTestMultiple:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestMeasureTestMultiple()
   {
   }
   ~Vis16TestMeasureTestMultiple()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};



class Vis16TestMeasureTestPeriod:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestMeasureTestPeriod()
   {
   }
   ~Vis16TestMeasureTestPeriod()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16TestPulsedMeasurement:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestPulsedMeasurement()
   {
   }
   ~Vis16TestPulsedMeasurement()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};



class Vis16TestKelvinUnit:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestKelvinUnit()
   {
   }
   ~Vis16TestKelvinUnit()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16TestTriggerOutConnection:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestTriggerOutConnection()
   {
   }
   ~Vis16TestTriggerOutConnection()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16TestBaseTMS:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestBaseTMS()
   {
   }
   ~Vis16TestBaseTMS()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16TestSlewRateTMS:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestSlewRateTMS()
   {
   }
   ~Vis16TestSlewRateTMS()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};



class Vis16TestMeasureSlewRate:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestMeasureSlewRate()
   {
   }
   ~Vis16TestMeasureSlewRate()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};







class Vis16TestCalMuxForceCurrent:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestCalMuxForceCurrent()
   {
   }
   ~Vis16TestCalMuxForceCurrent()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16TestCalMuxForceVoltage:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestCalMuxForceVoltage()
   {
   }
   ~Vis16TestCalMuxForceVoltage()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};
 


class Vis16TestVCompGoNogo:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestVCompGoNogo()
   {
   }
   ~Vis16TestVCompGoNogo()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};



class Vis16TestICompGoNogo:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestICompGoNogo()
   {
   }
   ~Vis16TestICompGoNogo()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};




class Vis16TestDiffAmp:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestDiffAmp()
   {
   }
   ~Vis16TestDiffAmp()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};



class Vis16TestDiffAmpCMRR:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestDiffAmpCMRR()
   {
   }
   ~Vis16TestDiffAmpCMRR()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16TestADCInputFilter:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestADCInputFilter()
   {
   }
   ~Vis16TestADCInputFilter()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};


class Vis16TestSineWaveGenerator:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16TestSineWaveGenerator()
   {
   }
   ~Vis16TestSineWaveGenerator()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16DumpCalData:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16DumpCalData()
   {
   }
   ~Vis16DumpCalData()
   {
   }

   void printMyCalValue(char *name, csc::UINT32 *values);

   void getMyCalRegs(csc::UINT32 slot,
					const csc::UINT32 reg, csc::UINT32 *values);

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16EepromStress:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16EepromStress()
   {
   }
   ~Vis16EepromStress()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};

class Vis16ConnectChk:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16ConnectChk()
   {
   }
   ~Vis16ConnectChk()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();

private:
   enum sigType {HF, HS};
   typedef enum sigType sigtype_t;
   void CheckGPIOState(int instSlot, const char* comment, int limit, int testId);
   void CheckGPIOBusy(int instSlot);
   void DelayValidation(int instSlot, int testId);
   void BusyValidation(int instSlot, int testId);
   void ErrorValidation(int instSlot, int testId);
   void Vi1xCurrentTest(UTL::PinM test_pin, int &testId, char relay[], 
                        double currentMeasRange, double vForce, double expect, 
                        double loLimit, double hiLimit, char comment[], bool adjChTest);
   void Vi1xSmartMatrixTest(utl_IPinML iPins, UTL::PinML pins, int testId);
   void CoverLowTest(int testId);
   void ConnectSmuxRelay(sigtype_t sigtype, unsigned short channel, unsigned short type);
   void DisconnectSmuxRelay(sigtype_t sigtype, unsigned short channel, unsigned short type);
   void OpenAllSmuxRelay();
};

class Vis16CleanUp:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16CleanUp()
   {
   }
   ~Vis16CleanUp()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};
/*class Vis16EEPRomStoreWrapper:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16EEPRomStoreWrapper()
   {
   }
   ~Vis16EEPRomStoreWrapper()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};
class Vis16EEPRomRestoreWrapper:public CSCVis16TaskBase
{
 public:
// Construction/destruction
   Vis16EEPRomRestoreWrapper()
   {
   }
   ~Vis16EEPRomRestoreWrapper()
   {
   }

// Overrided:
   virtual void initTestName();
   virtual void registerTask();
   virtual bool test();
};
*/
#endif   //   _TASKVIS16DIAG_H_
