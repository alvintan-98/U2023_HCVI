#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagCleanUpTest.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) LTX-Credence Systems Inc., 2012
//
//    Version:    1.0
//
//    Author:     
//
//    Description:
//
//--------------------------------------------------------------------------------------------------------------

#ifndef  __CSCDPS_DIAG_CLEANUP_TEST_H__ 
#define  __CSCDPS_DIAG_CLEANUP_TEST_H__ 


#include "CSCDpsDiagBaseClass.h"

namespace CSC {
    namespace Diag { 
	namespace Dps16 {
	    
	    class CSCDpsDiagCleanUpTest : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:

		    CSCDpsDiagCleanUpTest(
					const std::string &configuration, 
					int                slot,
					CTaskBase         *dcInterface = 0 );
   

		    ~CSCDpsDiagCleanUpTest();
   
		    teDiagResult  runTest();

		private:

		    void cleanup ( );

		}; // class


	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif // __CSCDPS_DIAG_SITE_MASK_H__ 
