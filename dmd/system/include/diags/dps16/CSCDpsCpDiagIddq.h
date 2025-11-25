#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsCpDiagIddq.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     K Ladwig
//
//    Description:    The header file of class  CSCDpsCpDiags.cpp. This file
//                             tests the DPSCP Board continuity to the DPS board
//--------------------------------------------------------------------------------------------------------------

#ifndef _DPS16CPIDDQDIAGS
#define _DPS16CPIDDQDIAGS

#include "CSCDpsDiagBaseClass.h"


namespace CSC {
    namespace Diag {
	namespace Dps16 {


	    //##ModelId=40170404021E
	    class CSCDpsCpIddqDiags : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=401705AA0243
		    CSCDpsCpIddqDiags(  const std::string &configuration,
					       int slot,
					       CTaskBase* dcInterface = 0 );

		    //##ModelId=40BCE5D602A0
		    ~CSCDpsCpIddqDiags();

		    //##ModelId=4017059C00DC
		    teDiagResult runTest();

 //  	    int runOpenTest();

		    int digitize ( );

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
			displayResult  ( int dpsNum,
					 double measuredValue,
					 double expectValue,
					 DisplayStruct& displayStruct );

		    CSC::Diag::teDiagResult
			dps16CpMeasSetup( double     vForce,
					  double                   rLoad,
					  DpsMeasureParameter&     msrParam,
					  DisplayStruct&           display );

		private:
		    static double m_rngError[ dps16::numOfCurrentRanges ];
		    static double m_offsetAdj[ dps16::numOfCurrentRanges ];
		    static std::string m_currentRangeStr[ dps16::numOfCurrentRanges ];

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* _DPS16CPIDDQDIAGS */
