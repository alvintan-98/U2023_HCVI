#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagSiteCtrl.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:
//
//    Description:
//
//--------------------------------------------------------------------------------------------------------------

#ifndef CSCDPS__DIAG__SITECTRL__H
#define CSCDPS__DIAG__SITECTRL__H

#include "CSCDpsDiagBaseClass.h"
#include "system/include/diags/common/CSCAbortTestException.h"


namespace CSC {
    namespace Diag {
	namespace Dps16 {


	    //##ModelId=40170404021E
	    class CSCDpsDiagSiteCtrl : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:

		    CSCDpsDiagSiteCtrl(  const std::string &configuration,
					 int                slot,
					 CTaskBase         *dcInterface = 0 );


		    ~CSCDpsDiagSiteCtrl();

		    teDiagResult  runTest();

		    int runOpenTest();

		    void verifyCal();

		    teDiagResult m_diagStatus;

		private:
		    void cleanup ( );

		    void initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
					   DisplayStruct&       display,
					   CSCDiagControl&       control );

		    void setupMeasurementParmameters ( DpsMeasureParameter& vmsrParam,
						       DpsMeasureParameter& imsrParam );

		    void initDisplayParam ( DisplayStruct&  display,
					    CSCDiagControl& control );

		    void checkSetVforce ( DpsMeasureParameter vmsrParam,
					  DisplayStruct&      display,
					  CSCDiagControl&     control,
					  int&                hdrflag,
					  bool&               testPassed );

		    void check2AmpSetVforce ( DpsMeasureParameter vmsrParam,
					      DisplayStruct&      display,
					      CSCDiagControl&     control,
					      int&                hdrflag,
					      bool&               testPassed );

		    void checkGangMode4AmpSetVforce ( DpsMeasureParameter vmsrParam,
						      DisplayStruct&      display,
						      CSCDiagControl&     control,
						      int&                hdrflag,
						      bool&               testPassed );

		    void checkGangMode8AmpSetVforce ( DpsMeasureParameter vmsrParam,
						      DisplayStruct&      display,
						      CSCDiagControl&     control,
						      int&                hdrflag,
						      bool&               testPassed );

		    void checkGangMode16AmpSetVforce ( DpsMeasureParameter vmsrParam,
						      DisplayStruct&      display,
						      CSCDiagControl&     control,
						      int&                hdrflag,
						      bool&               testPassed );

		    void checkSetVforceCommon ( DpsMeasureParameter vmsrParam,
						DisplayStruct&      display,
						CSCDiagControl&     control,
						int&                hdrflag,
						bool&               testPassed,
						double*             forceVoltage,
						const int*          testID,
						unsigned int*       dpsToCheck );


		    void checkSetIClamp ( DpsMeasureParameter vmsrParam,
					  DisplayStruct&      display,
					  CSCDiagControl&     control,
					  int&                hdrflag,
					  bool&               testPassed );

		    void check2AmpSetIClamp ( DpsMeasureParameter vmsrParam,
					      DisplayStruct&      display,
					      CSCDiagControl&     control,
					      int&                hdrflag,
					      bool&               testPassed );

		    void checkGangMode16AmpSetIClamp ( DpsMeasureParameter vmsrParam,
						      DisplayStruct&      display,
						      CSCDiagControl&     control,
						      int&                hdrflag,
						      bool&               testPassed );

		    void checkSetIClampCommon ( DpsMeasureParameter vmsrParam,
						DisplayStruct&      display,
						CSCDiagControl&     control,
						int&                hdrflag,
						bool&               testPassed,
						double*             forceVoltage,
						const int*          testID,
						unsigned int*       dpsToCheck );

		}; // class


	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* CSCDPS__DIAG__IDDQ__H */
