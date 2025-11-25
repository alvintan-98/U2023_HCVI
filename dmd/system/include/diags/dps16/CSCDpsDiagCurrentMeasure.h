#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagCurrentMeasure.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Tom Chang
//
//    Description:    The header file of class  CSCDpsDiagCurrentMeasure.cpp. This file
//                             tests the current measurement circuitry of the DPS.  Different current
//                             is forced across the 4 internal load resistors. The current range
//                             tested are from 20uA to 2A.
//--------------------------------------------------------------------------------------------------------------

#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGCURRENTMEASURE_H_HEADER_INCLUDED_BFE8A1CD
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGCURRENTMEASURE_H_HEADER_INCLUDED_BFE8A1CD

#include "CSCDpsDiagBaseClass.h"
#include "system/include/diags/common/CSCAbortTestException.h"


namespace CSC {
    namespace Diag {
	namespace Dps16 {


	    //##ModelId=40170404021E
	    class CSCDpsDiagCurrentMeasure : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=401705AA0243
		    CSCDpsDiagCurrentMeasure(  const std::string &configuration,
					       int slot,
					       CTaskBase* dcInterface = 0 );

		    //##ModelId=40BCE5D602A0
		    ~CSCDpsDiagCurrentMeasure();

		    //##ModelId=4017059C00DC
		    teDiagResult runTest();

		    //##ModelId=40BCE5D60105
		    double m_ADCIBitWeight[4][16];
		    //##ModelId=40BCE5D60141
		    double m_ADCIOffset[4][16];

		protected:
		    void cleanup ( );

		    void initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
					   DisplayStruct& display );

		    void setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam );

		    void initDisplayParam ( DisplayStruct& display,
					    CSCDiagControl& control );


		    CSC::Diag::teDiagResult
			testAcurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange,
					    double                       vForceHi,
					    double                       vForceLow,
					    double                       incrementSize,
					    DpsMeasureParameter&         dpsVoltMsrParam,
					    DpsMeasureParameter&         dpsMsrParam,
					    DisplayStruct&               displayStruct );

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

		private:
		    static double m_rngError[ dps16::numOfCurrentRanges ];
		    static double m_offsetAdj[ dps16::numOfCurrentRanges ];
		    static std::string m_currentRangeStr[ dps16::numOfCurrentRanges ];

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGCURRENTMEASURE_H_HEADER_INCLUDED_BFE8A1CD */
