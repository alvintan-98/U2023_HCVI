#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsCpDiag_2A_LoopHi.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     K Ladwig
//
//    Description:    The header file of class  CSCDpsCpDiags_2A_Loop.cpp. This file
//                             tests the DPSCP Board continuity to the DPS board 
//--------------------------------------------------------------------------------------------------------------

#ifndef _DPS16CP2ALOOPHIDIAGS
#define _DPS16CP2ALOOPHIDIAGS

#include "CSCDpsDiagBaseClass.h"


namespace CSC {
    namespace Diag { 
	namespace Dps16 {


	    //##ModelId=40170404021E
	    class CSCDpsCp2ADiagsLoopHi : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=401705AA0243
		    CSCDpsCp2ADiagsLoopHi(  const std::string &configuration, 
					       int slot,
					       CTaskBase* dcInterface = 0 );
   
		    //##ModelId=40BCE5D602A0
		    ~CSCDpsCp2ADiagsLoopHi();
   
		    //##ModelId=4017059C00DC
		    teDiagResult runTest();

 //  	    int runOpenTest();

		    int digitize ( );

		    //##ModelId=40BCE5D70020
		    void verifyCal();

		    //##ModelId=40BCE5D60105
		    double m_ADCIBitWeight[4][16];
		    //##ModelId=40BCE5D60141
		    double m_ADCIOffset[4][16];

		protected:
		    void cleanup ( );

		    void initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
					   DisplayStruct& display,
					   CSCDiagControl& control );

		    void setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam );

		    void initDisplayParam ( DisplayStruct& display,
					    CSCDiagControl& control );


		    bool testAcurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange,
					     double                       vForceHi, 
					     double                       vForceLow,
					     double                       incrementSize,
					     DpsMeasureParameter&         dpsVoltMsrParam,
					     DpsMeasureParameter&         dpsMsrParam, 
					     DisplayStruct&               displayStruct,
					     CSCDiagControl&              control,
					     int&                         hdrflag );

		    void getMeasurements ( csc::UINT32 signalID, int dpsNum,
					   DpsMeasureParameter& dpsVoltMsrParam,
					   DpsMeasureParameter& dpsCurrentMsrParam,
					   double votForce,
					   double& voltMeasured,
					   double& currentMeasured, 
					   double& currentExpected, 
					   double resistor );

		    double measureVoltage (  int dpsNum, DpsMeasureParameter& msrParam,
					   double vForce, double resistor);

		    double measureCurrent (  int dpsNum, 
					   DpsMeasureParameter& msrParam,
					   double currentRange,
					   double vForce,
					   double resistor);

		    CSC::Diag::teDiagResult
			displayResult  ( int dpsNum,
					 double measuredValue,
					 double expectValue,
					 DisplayStruct& displayStruct,
					 CSCDiagControl control,
					 int hdrflag );

		    bool dps16CpMeasSetup( double     vForce, 
						 double                   rLoad,
						 DpsMeasureParameter&     msrParam,
						 DisplayStruct&           display,
						 CSCDiagControl&          control,
						 int&                     hdrflag );

		private:
		    static double m_rngError[ dps16::numOfCurrentRanges ];
		    static double m_offsetAdj[ dps16::numOfCurrentRanges ];
		    static std::string m_currentRangeStr[ dps16::numOfCurrentRanges ];

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* _DPS16CP2ALOOPHIDIAGS */
