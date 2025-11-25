#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsCpDiagContinuity.h $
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

#ifndef _DPS16CPCONTINUITYDIAGS
#define _DPS16CPCONTINUITYDIAGS

#include "CSCDpsDiagBaseClass.h"


namespace CSC {
    namespace Diag {
	namespace Dps16 {


	    //##ModelId=40170404021E
	    class CSCDpsCpContinuityDiags : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=401705AA0243
		    CSCDpsCpContinuityDiags(  const std::string &configuration,
					       int slot,
					       CTaskBase* dcInterface = 0 );

		    //##ModelId=40BCE5D602A0
		    ~CSCDpsCpContinuityDiags();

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



#endif /* _DPS16CPCONTINUITYDIAGS */
