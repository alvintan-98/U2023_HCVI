#pragma once
//**************************************************************
//  //  Revision Information:
//
//  $Revision: 1 $
//  $Author:    Tom Chang $
//
//**************************************************************
//
//  $Workfile:   CSCDpsDiagForceVoltage.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Author:     Tom Chang
//
//  Description:    The header file of class CSCDpsDiagForceVoltage.cpp. This diags test if the DPS can
//                          force a voltage from 0-6 volts.
//
//--------------------------------------------------------------
#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGFORCEVOLTAGE_H_HEADER_INCLUDED_BFE95DC5
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGFORCEVOLTAGE_H_HEADER_INCLUDED_BFE95DC5

#include "CSCDpsDiagBaseClass.h"
#include "system/include/diags/common/CSCAbortTestException.h"
//#include "idTranslations.h"                  //    ID translations



namespace CSC {
    namespace Diag {
	namespace Dps16 {

	    //##ModelId=4123BA220041
	    class CSCDpsDiagForceVoltage : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=4123BA240261
		    CSCDpsDiagForceVoltage(  const std::string &configuration,
					     int                slot,
					     CTaskBase* dcInterface = 0 );

		    //##ModelId=4123BA24026C
		    ~CSCDpsDiagForceVoltage();

		    // This method executes the diagnostics.
		    //##ModelId=4123BA240275
		    teDiagResult runTest(void);

		    void measureVoltage(csc::UINT32 slot, std::vector<double>& voltages);

		    void measureCurrent(csc::UINT32 slot, std::vector<double>& current);

		    void measureAndDisplayVI(csc::UINT32 slot);

		protected:

		    void initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
					   DisplayStruct& grndDisplay,
					   CSCDiagControl& Control );

		    void cleanup ( );

		    void initDisplayParam ( DisplayStruct& display,
					    CSCDiagControl& control );

		    void setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam);

		    CSC::Diag::teDiagResult
			displayResult ( std::vector<double>& data,
					double v_expect,
					DisplayStruct& displayStruct);
		private:
		    bool m_displayHeader;

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC

#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGFORCEVOLTAGE_H_HEADER_INCLUDED_BFE95DC5 */
