//////////////////////////////////
// TestDctmExecuteDCSrcCalLib.cpp
//////////////////////////////////

#ifndef RUNTIMEDATA_HXX
	#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"

#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>
#include "manager/TesterBusIf.h"

using namespace LTXC;
PinML dcPin;

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
	static bool isphx = (!(Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix ?    
	std::cout << "isphx = " << isphx << std::endl;
	if (isphx) {
        if (SYS.GetNumberOfIMAModules() > 1)
      	    SetActiveAdapterboard("my_lb_phx_Mima");
   	    else
   	       SetActiveAdapterboard("my_lb_phx");
		dcPin = PinML("dctmDC_hf");
	} else {
	    SetActiveAdapterboard("my_lb_xs");
		dcPin = PinML("dctm_hf");
    }
	CHECK(dcPin.Valid());    
}

TEST(ExecuteDCSrcCal)
{
	// display test
	printf("##### ExecuteDCSrcCal #######################################################\n");
	BoolM1D result;
	
	DSP.ExecuteDCSrcCal(dcPin, result);
	CHECK(true == result);
}
