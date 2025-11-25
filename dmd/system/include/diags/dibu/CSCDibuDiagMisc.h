#pragma once
//
//**************************************************************
//
//  Workfile:   CSCDibuMisc.h
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2007
//
//--------------------------------------------------------------

#if !defined ( __CSC_DIBU_DIAG_MISC_H__ )
#define __CSC_DIBU_DIAG_MISC_H__


#include "CSCDibuDiagBaseClass.h"

namespace CSC {
    namespace Diag {
	namespace Dibu {

	    class CSCDibuDiagMisc : public CSCDibuDiagBaseClass {
	    public:
		CSCDibuDiagMisc(unsigned int slot, CTaskBase *dcInterface);

		~CSCDibuDiagMisc ( );

		int runClockTest( );

		int runCalGaurdTest ( );

		int runBpmThmbCommunication ( );
		
		int runTest( ) { return 0; }

	    private:

		void setupResultDisplay ( );

		void setupForAtestRun ( );

		void cleanup( ) ;

		void turnOnPowerSupplies( ) ;

		void turnOffPowerSupplies( ) ;

		teTaskResult testBpmThmbConnection ( );

		teTaskResult check400MhzClock ( );

		teTaskResult check10MhzClock ( );

		void testOneModuleBpmThmbConnection ( bool&        testPassed,
						      unsigned int moduleNum);

		int compareAndDisplayOneResult ( unsigned int  expectedValue,
						 unsigned int  readValue,
						 unsigned int  mask );

		void compareAndDisplayOneResult ( unsigned int  expectedValue,
						 unsigned int  readValue,
						 unsigned int  mask,
						 bool&         testPassed );
	    };

	    class CSCDibuDiagMiscWrapper : public CTaskBase {
	    public:
		CSCDibuDiagMiscWrapper ( ) {;}

		void registerTask();
		
		int runTask();
	    };

	    class CSCDibuDiagCalBusGardTestWrapper : public CTaskBase {
	    public:
		CSCDibuDiagCalBusGardTestWrapper ( ) {;}

		void registerTask();

		int runTask();
	    };


	    class CSCDibuDiagBpmThmbCommunicationWrapper : public CTaskBase {
	    public:
		CSCDibuDiagBpmThmbCommunicationWrapper ( ) {;}

		void registerTask();
		
		int runTask();
	    };

	} // namespace dibu
    } // namespace Diags
} // namespace CSC

#endif // __CSC_DIBU_DIAG_MISC_H__
