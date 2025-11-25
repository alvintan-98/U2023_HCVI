#pragma once
//
//**************************************************************
//
//  Workfile:   CSCDibuDiagVerify.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//--------------------------------------------------------------

#if !defined( __CSCDIBU_DIAG_VERIFY_BPM_CLASS_H__ )
#define __CSCDIBU_DIAG_VERIFY_BPM_CLASS_H__ 



#include "CSCDibuDiagBaseClass.h"

class CTaskBase;
 
namespace CSC {
    namespace Diag { 
	namespace Dibu {

	    const unsigned int testVersionInfo = 0x01;
	    const unsigned int testFailMask    = 0x02;
	    const unsigned int testFailGroup   = 0x04;

	    class CSCDibuDiagBpmVerify : CSCDibuDiagBaseClass {

	    public:
		CSCDibuDiagBpmVerify(int slot, CTaskBase *dcInterface);

		virtual ~CSCDibuDiagBpmVerify ( );

		int  runTest( );

		bool canRunTriggerTest ( unsigned int slot );

		bool canRunFailMaskTest ( unsigned int slot );

		bool canRunFailGroupTest ( unsigned int slot );

		void setTestToRun ( unsigned int testsToRun );
	    
	    private:
		CSCDibuDiagBpmVerify ( );
		CSCDibuDiagBpmVerify ( CSCDibuDiagBpmVerify& );
		CSCDibuDiagBpmVerify& operator== ( CSCDibuDiagBpmVerify& );
		
		void verifyVersionInfo ( bool& overAllTestPassed );

		void getAllFailMask ( unsigned int& failMask );

		void verifySetFailMaskFalse ( int test_id, bool& overAllTestPassed );

		void verifySetFailMaskTrue ( int test_id, bool& overAllTestPassed );

		void verifyFailMask ( bool& overAllTestPassed );

		void getAllFailGroup ( std::vector<unsigned int>& failGroup );

		void verifyAllFailGroup ( int test_id, bool& overAllTestPassed );

		void verifyWalkFailGroup ( int test_id, bool& overAllTestPassed );

		void verifyFailGroup ( bool& overAllTestPassed );

		void initForAtestRun ( );

		void cleanup ( );

		void reportTestStatus ( const std::string& testName,
					bool oneTestPassed,
					bool& overAlltestPassed );

		private :
		int m_currentModule;
		    unsigned int  m_testsToRun;
            CTaskBase *   m_dcInterface;
	    };

	} // Dibu

    } // Diag

} // CSC

#endif // __CSCDIBU_DIAG_VERIFY_BPM_CLASS_H__ 
