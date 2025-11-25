#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsVerifyADC.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Tom Chang
//
//    Description:      The header file of class  CSCDpsVerifyADC.cpp. This file
//                               verifies  each of the 16 ADC on the DPS by connecting the 
//                               ADC to the reference 3v and gnd.
//--------------------------------------------------------------------------------------------------------------

#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGVERIFYADC_H_HEADER_INCLUDED_BFE8AA5B
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGVERIFYADC_H_HEADER_INCLUDED_BFE8AA5B

#include "CSCDpsDiagBaseClass.h"
#include "system/include/diags/common/CSCAbortTestException.h"

namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    //##ModelId=401702D303DD
	    class CSCDpsDiagVerifyADC : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=4017031D0348
		    CSCDpsDiagVerifyADC( const std::string &configuration,
					 int                slot,
					 CTaskBase         *dcInterface = 0 );

		    //##ModelId=40490E700374
		    ~CSCDpsDiagVerifyADC();

		    //##ModelId=40170318015F
		    teDiagResult runTest();

		protected:

		    void initForAtestRun ( DpsMeasureParameter& dpsMsrParam );
			  

		    void cleanup ( );

		    teDiagResult runTestForOneAdcRange ( dps16::MeasSource msrSource,
							 DpsMeasureParameter dpsMsrParam);


		    void setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam );

		    void initDisplayParam ( );

		    teDiagResult displayResult ( std::vector<double>& data,
						 double v_expect,
						 DisplayStruct& displayStruct );
						
		private:

		    bool m_displayHeader;

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC


#endif // SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagVerifyADC_H_HEADER_INCLUDED_BFE8AA5B 
