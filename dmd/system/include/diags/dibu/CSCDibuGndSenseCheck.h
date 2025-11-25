#pragma once
#if !defined (_DIBU_DIAG_GND_SENSE_CHECK_)
#define _DIBU_DIAG_GND_SENSE_CHECK_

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

	    class CSCDibuDiagGndSensechks : public CSCDibuDiagBaseClass
		{

		public:
		    
		    CSCDibuDiagGndSensechks(int slot, CTaskBase *dcInterface);

		    ~CSCDibuDiagGndSensechks( );

		    int runTest();
		    
		    int setup_DMM_resMeasMode (eWire wire, eRrng range, int sample);
		    
		    int setup_DMM_voltMeasMode (eVrng range, int sample);

		protected:

		private:
		    
		    void setupForAtestRun ( );

		    int cleanup( ) ;

		    void turnOffCbits ( );

		    void turnOnPowerSupplies( ) ;

		    void turnOffPowerSupplies( );

		    int checkGndSenseConnect ( );
			
		    double measureVoltage    ( unsigned int long long  cbitValue,
					       unsigned int            cbitsStartPos,
					       unsigned int            numberOfCbits,
					       unsigned int long long& actualCbitValue);

		    void setupResultDisplay ( );

		    bool displayOneVoltageMeasureResult ( double expectedValue,
							  double actualValue );
		    
		    void createSlotSigName(std::string &name, const std::string &sigName);

		private:
		
		    bool              m_D40_Test_System;
	    
		    double            m_forceLineXpectedRes;

		    double            m_senseLineXpectedRes;

		    int               m_hdrFlag;

		    DisplayStruct     m_displayStruct;

		};

	    class CSCDibuDiagGndSensechksWrapper : public CTaskBase 
		{
		public:
		    CSCDibuDiagGndSensechksWrapper ( ) {;}

		    void registerTask();

		    int runTask();
		};

	} // namespace dibu
    } // namespace Diags
} // namespace CSC

#endif // _DIBU_DIAG_GND_SENSE_CHECK_
