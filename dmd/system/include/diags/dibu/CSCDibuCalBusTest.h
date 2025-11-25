#pragma once
#if !defined (_DIBU_DIAG_CALBUS_CHECK_)
#define _DIBU_DIAG_CALBUS_CHECK_

#include "CSCDibuDiagBaseClass.h"
#include <fstream>                           //    file stream
#include <sstream>
#include <time.h>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <unistd.h>
#include <vector>
#include <sys/time.h>
#include <map>
#include <string>

namespace CSC {
    namespace Diag {
	namespace Dibu {

	    class CSCDibuDiagCalbuschks : public CSCDibuDiagBaseClass
		{

		public:
		    
		    CSCDibuDiagCalbuschks(int slot, CTaskBase *dcInterface);

		    ~CSCDibuDiagCalbuschks( );

		    int runTest();
		    
		    int setup_DMM_resMeasMode (eWire wire, eRrng range, int sample);

		protected:

		private:
		    
		    void setupForAtestRun ( );

		    int cleanup( ) ;

		    void turnOffCbits ( );

		    void turnOnPowerSupplies( ) ;

		    void turnOffPowerSupplies( );

		    CSC::Diag::teDiagResult checkCalbusForceConnect ( );

		    CSC::Diag::teDiagResult checkCalbusSenseConnect ( );

		    double measureResistance ( unsigned int long long  cbitValue,
					       unsigned int            cbitsStartPos,
					       unsigned int            numberOfCbits,
					       unsigned int long long& actualCbitValue);

		    void setupResultDisplay ( );

		    bool displayOneResMeasureResult ( double expectedValue,
						      double actualValue );
		    
		    void createSlotSigName(std::string &name, const std::string &sigName);

		private:
		
		    bool              m_D40_Test_System;
	    
		    double            m_forceLineXpectedRes;

		    double            m_senseLineXpectedRes;

		    DisplayStruct     m_displayStruct;

		};

	    class CSCDibuDiagCalbuschksWrapper : public CTaskBase 
		{
		public:
		    CSCDibuDiagCalbuschksWrapper ( ) {;}

		    void registerTask();

		    int runTask();
		};

	} // namespace dibu
    } // namespace Diags
} // namespace CSC

#endif // _DIBU_DIAG_CALBUS_CHECK_
