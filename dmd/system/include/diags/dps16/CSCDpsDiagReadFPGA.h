#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagReadFPGA.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Tom Chang
//
//    Description:      The header file of class  CSCDpsDiagReadFPGA.cpp. This file
//                              displays the FPGA firmware revisions. 
//
//--------------------------------------------------------------------------------------------------------------
#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagReadFPGA_H_HEADER_INCLUDED_BFE8AA5B
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagReadFPGA_H_HEADER_INCLUDED_BFE8AA5B

#include "CSCDpsDiagBaseClass.h"
//##ModelId=4123AAF40166

namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    class CSCDpsDiagReadFPGA : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=4123AAF700D4
		    CSCDpsDiagReadFPGA( const std::string &configuration,
					int                slot,
					CTaskBase         *dcInterface = 0 );

		    //##ModelId=4123AAF700E8
		    ~CSCDpsDiagReadFPGA();

		    //##ModelId=4123AAF700EA
		    teDiagResult  runTest();

		    //##ModelId=4123AAF700CC
		    teDiagResult m_diagStatus;

		protected:

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagReadFPGA_H_HEADER_INCLUDED_BFE8AA5B */
