#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagCurrentLimit.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Tom Chang
//
//    Description:    The header file of class  CSCDpsDiagCurrentLimit.cpp. This file
//                             tests the clamping circuitry of the DPS.
//--------------------------------------------------------------------------------------------------------------
#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGCURRENTLIMIT_H_HEADER_INCLUDED_BFE8CE43
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGCURRENTLIMIT_H_HEADER_INCLUDED_BFE8CE43

 
#include "CSCDpsDiagBaseClass.h"
#include "system/include/diags/common/CSCAbortTestException.h"

 
namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    //##ModelId=40170425013D
	    class CSCDpsDiagCurrentLimit : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=4017063D016F
		    CSCDpsDiagCurrentLimit(  const std::string &configuration, 
					     int slot,
					     CTaskBase* dcInterface = 0 );


		    //##ModelId=40BCE5D50349
		    ~CSCDpsDiagCurrentLimit();
   
		    //##ModelId=4017063302AF
		    teDiagResult runTest();

		private:
		    void cleanup ( );

		    void initForAtestRun ( DpsMeasureParameter& msrParam,
					   DisplayStruct&       display,
					   CSCDiagControl&      control );

		    void initDisplayParam ( DisplayStruct&  display,
					    CSCDiagControl& control );

		    void debug ( );
		};

	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGCURRENTLIMIT_H_HEADER_INCLUDED_BFE8CE43 */
