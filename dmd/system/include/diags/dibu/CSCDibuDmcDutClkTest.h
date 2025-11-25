#pragma once
#if !defined (_DIBU_DIAG_DMC_DUT_CLK_SEL_)
#define _DIBU_DIAG_DMC_DUT_CLK_SEL_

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

	    class CSCDibuDiagDmcDutClkTest : public CSCDibuDiagBaseClass
		{

		public:

		    unsigned int test1, test2, test3;

		    static const unsigned int dibu_base_addr = 0xc00;

		    CSCDibuDiagDmcDutClkTest(int slot, CTaskBase *dcInterface);

		    ~CSCDibuDiagDmcDutClkTest( );

		    int runTest();

		protected:

		private:

		    int checkDmcDutClk_present ( );

		    int checkDmcDutClk_non_present ( );

		    int setSlot9Cbits ( unsigned int long long  cbitValue,
					unsigned int            cbitsStartPos,
					unsigned int            numberOfCbits,
					unsigned int long long& actualCbitValue);

		    void setupForAtestRun( );

		    void turnOnPowerSupplies ( );

		    void turnOffPowerSupplies ( );

		    void turnOnDutClock ( );

		    void turnOffDutClock ( );

		    void enableDutClockToDmc ( );

		    void disableDutClockToDmc ( );

		    void switchTesterToDutClock ( );

		    void switchTesterToInternalClk ( );

		    int cleanup ( );

		    void turnOffCbits ( );

		    unsigned int read_Dmc_reg ( unsigned int adrs,
						     unsigned int page = 0);

		    void write_Dmc_reg ( unsigned int adrs,
					 unsigned int data,
					 unsigned int page = 0);

		    unsigned int read_Dmc_status_reg ( );

		    void clearDmcError ( );

		    unsigned int read_Dmc_dut_clk_reg ( );

		    unsigned int read_Dmc_ref_clk_reg ( );

		    int reset_Dmc_to_default_state ( );

		    int display_debug_message( unsigned int dmcClockStatusRegData );

		    void setupResultDisplay ( );

	       private:

	            bool        m_D40_Test_System;
		    int    	m_hdrFlag ;

		};

	    class CSCDibuDiagDmcDutClkTestWrapper : public CTaskBase
		{
		public:
		    CSCDibuDiagDmcDutClkTestWrapper ( ) {;}

		    void registerTask();

		    int runTask();
		};

	} // namespace dibu
    } // namespace Diags
} // namespace CSC

#endif // _DIBU_DIAG_DMC_DUT_CLK_SEL_
