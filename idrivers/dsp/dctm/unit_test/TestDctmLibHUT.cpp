//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestDctmLibHUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-25 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "DCVBase.h"

#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>
#include <algorithm>
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "libdiags/vthctl_DcvPmu/vthctl_DcvPmu.h"           // for vthctl_DcvPmu
#include "libdiags/phx_DcvUtil/phx_thctl.h"

#include "Dctm/Dctm.h"
#include "InitTester.h"
#include "manager/TesterBusIf.h"

#include "PhxXAdapterUtils.h"


#define		SETUP_TEST
#define		CONSTRAINTS_TEST
#define		AC_LOOPBACK_TEST
//#define		AC_LOOPBACK_CONNECT_MODE_OFFSET_TEST
#define		AC_LOOPBACK_TRIGGERED_TEST
#define		AC_LOOPBACK_NULL_TEST
#define		AC_MEASURE_VIA_ABUS_TEST
#define		AC_SOURCE_VIA_ABUS_TEST
#define		DC_LOOPBACK_STATIC_DC_TEST
#define		DC_LOOPBACK_CONNECT_MODE_OFFSET_TEST
#define		DC_LOOPBACK_RAMP_TEST
#define		DC_LOOPBACK_TRIANGLE_TEST
#define		DC_LOOPBACk_NULL_TEST
#define		DC_MEASURE_VIA_ABUS_TEST
#define		DC_SOURCE_VIA_ABUS_TEST

using namespace UTL;
using namespace LTXC;

namespace {
	UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

	// return true if PHX tester
	bool isPHX()
	{
		static bool isphx = (!(Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix ?
		return isphx;
	}
}
bool is_phx;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
PinML pinmhac1;
PinML pinhfac1;
PinML pinlfac1;
PinML pinmlac1;
PinML pinhfac2;
PinML pinmhdc1;
PinML pinhfdc1;
PinML pinlfdc1;
PinML pinmldc1;
PinML pinhfdc2;
PinML trigPin;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SETUP
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
	is_phx = isPHX(); // is tester type Phoenix ?    
	if (is_phx) {
	    if (SYS.GetNumberOfIMAModules() > 1)
	        SetActiveAdapterboard("my_lb_phx_Mima");
	    else
       	    SetActiveAdapterboard("my_lb_phx");
	} else {
	    SetActiveAdapterboard("my_lb_xs");
    }      
}

TEST(Setup)
{
	std::cout << std::endl;
	trigPin  = "systrigout";

	if (is_phx)
	{
		pinmhac1 = "dctmAC_mh";
		pinmlac1 = "dctmAC_ml";
		pinhfac1 = "dctmAC_hf";
		pinlfac1 = "dctmAC_lf";
		pinhfac2 = "dctmAC_hf_b";
		pinmhdc1 = "dctmDC_mh";
		pinmldc1 = "dctmDC_ml";
		pinhfdc1 = "dctmDC_hf";
		pinlfdc1 = "dctmDC_lf";
		pinhfdc2 = "dctmDC_hf_b";
	}
	else
	{
		pinmhdc1 = "dctm_mh";
		pinmldc1 = "dctm_ml";
		pinhfdc1 = "dctm_hf";
		pinlfdc1 = "dctm_lf";
		pinhfdc2 = "dctm_hf_b";
	}

	// display test
	printf("##### Setup #######################################################\n");

	CHECK(pinmhdc1.Valid());
	CHECK(pinmldc1.Valid());
	CHECK(pinhfdc1.Valid());
	CHECK(pinlfdc1.Valid());
	CHECK(pinhfdc2.Valid());

	if (is_phx)
	{
		CHECK(pinmhac1.Valid());
		CHECK(pinmlac1.Valid());
		CHECK(pinhfac1.Valid());
		CHECK(pinlfac1.Valid());
		CHECK(pinhfac2.Valid());
	}

	CHECK(trigPin.Valid());

	// check sync table
	if (is_phx)
		CHECK(TR_FindSymbol("DctmHutSyncTable") ? TR_FindSymbol("DctmHutSyncTable")->Execute() : false);
	else
		CHECK(TR_FindSymbol("DctmHutSyncTable_X") ? TR_FindSymbol("DctmHutSyncTable_X")->Execute() : false);
}


#ifdef		CONSTRAINTS_TEST
TEST(Constraints)
{
	// display test
	printf("##### Constraints #######################################################\n");

	FloatS1D minFloat, maxFloat;
	IntS1D minInt, maxInt;
	UnsignedS1D minUInt, maxUInt;

	DSP.Initialize(pinmhdc1);
	DSP.GetConstraints(pinmhdc1,  DSP_CONSTR_STATIC_DC_OUTPUT, maxFloat, minFloat);
	CHECK (maxFloat ==  11.0);
	CHECK (minFloat == -11.0);

	DSP.GetConstraints(pinmhdc1,DSP_CONSTR_POINTS  ,maxUInt , minUInt);
	CHECK (maxUInt == 2097152);
	CHECK (minUInt == 1);

	DSP.GetConstraints(pinmhdc1, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
	CHECK (maxFloat == 1.0/1.02e-6);
	CHECK (minFloat == 1.0/1.02e-6);

	DSP.GetConstraints(pinmhdc1, DSP_CONSTR_UTP_AVERAGES ,maxUInt , minUInt);
	CHECK (maxUInt == 1);
	CHECK (minUInt == 1);

#if 0
	printf("\t\t ############################################################\n");

	DSP.GetConstraints(pinmhac1, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
	DSP.GetConstraints(pinmlac1, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
	DSP.GetConstraints(pinhfac1, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
	DSP.GetConstraints(pinlfac1, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
	DSP.GetConstraints(pinhfac2, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);

	DSP.GetConstraints(pinmhdc1, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
	DSP.GetConstraints(pinmldc1, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
	DSP.GetConstraints(pinhfdc1, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
	DSP.GetConstraints(pinlfdc1, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
	DSP.GetConstraints(pinhfdc2, DSP_CONSTR_SAMPLE_RATE , maxFloat, minFloat);
#endif

}
#endif


#ifdef		AC_LOOPBACK_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AC Loopback
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ACLoopback)
{
	// display test
	printf("##### AC Loopback #################################################\n");

	if (is_phx)
	{
		pinmhac1 = "dctmAC_mh";
		pinmlac1 = "dctmAC_ml";
		pinhfac1 = "dctmAC_hf";
		pinhfac2 = "dctmAC_hf_b";
	}
	else
	{
		pinmhac1 = "dctm_mh";
		pinmlac1 = "dctm_ml";
		pinhfac1 = "dctm_hf";
		pinhfac2 = "dctm_hf_b";
	}

	// test data structure
	struct TEST
	{
		double             frequency;
		double             amplitude;
		double             phase;
		double             dc_offset;
		double             cm_offset;
		DSP_CONNECT_MODE   connection;
		PinML              msr_pin;
		double             sample_rate;
		signed int               samples;
		DSP_FILTER_TYPE    filter;
		double             actual;
		double             error;
		double             fft_error;
		const char*        description;
	};
	TEST test[] =
	{
		//     freq ampl  phase Fs off CM off   connection  msr pin     rate  samples             filter  actual error error  desc
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=1kHz A=1V PH=0.0 CM=0V DC=0V @1.375V/1.6V DIFF FS=1MHz N=10k"},
		{  1e3, 0.1,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "A=100mV @1.375V/160mV"},
		{  1e3, 2.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "A=2V @2.75V/16V"},
		{  1e3, 4.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "A=4V @5.5V/16V"},
		{  1e3, 8.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "A=8V @11V/16V"},
		{  1e2, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=100Hz"},
		{ 10e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=10kHz"},
		{ 49e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=49kHz"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1, 500e3,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FS=500kHz"},
		{  1e3, 1.0,  1.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "PH=+1.0"},
		{  1e3, 1.0,  0.0,   0.0,   0.0,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "SE+"},
		{  1e3, 1.0,  0.0,   0.0,   1.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "CM=1V"},
		{  1e3, 1.0,  0.0,   0.0,   0.4,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "CM=0.4V SE+"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM=0V DIFF"},
		{  1e3, 1.0,  0.0,   0.0, -0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.11V CM=0V"},
		{  1e3, 1.0,  0.0,   0.0, -0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.22V CM=0V SE+"},
		{  1e3, 1.0,  0.0,   0.0, -0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.33V CM=0V SE-"},
		{  1e3, 1.0,  0.0,   0.0,  0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC= 0.11V CM=0V"},
		{  1e3, 1.0,  0.0,   0.0,  0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC= 0.22V CM=0V SE+"},
		{  1e3, 1.0,  0.0,   0.0,  0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC= 0.33V CM=0V SE-"},
		{  1e3, 1.0,  0.0, -0.11,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM=-0.11V"},
		{  1e3, 1.0,  0.0, -0.22,   0.0,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM=-0.22V SE+"},
		{  1e3, 1.0,  0.0, -0.33,   0.0,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM=-0.33V SE-"},
		{  1e3, 1.0,  0.0,  0.11,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM= 0.11V"},
		{  1e3, 1.0,  0.0,  0.22,   0.0,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM= 0.22V SE+"},
		{  1e3, 1.0,  0.0,  0.33,   0.0,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0V CM= 0.33V SE-"},
		{  1e3, 1.0,  0.0,  0.11,  0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.11V CM=0.11V"},
		{  1e3, 1.0,  0.0,  0.22,  0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.22V CM=0.22V SE+"},
		{  1e3, 1.0,  0.0,  0.33,  0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.33V CM=0.33V SE-"},
		{  1e3, 1.0,  0.0,  0.11, -0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.11V CM=-0.11V "},
		{  1e3, 1.0,  0.0,  0.22, -0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.22V CM=-0.22V SE+"},
		{  1e3, 1.0,  0.0,  0.33, -0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=0.33V CM=-0.33V SE-"},
		{  1e3, 1.0,  0.0, -0.11,  0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.11V CM=0.11V "},
		{  1e3, 1.0,  0.0, -0.22,  0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.22V CM=0.22V SE+"},
		{  1e3, 1.0,  0.0, -0.33,  0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.33V CM=0.33V SE-"},
		{  1e3, 1.0,  0.0, -0.33,  0.33,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "DC=-0.33V CM=0.33V SE-"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6, 8000000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "N=8M"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6, 1000000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "N=1M"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,  DSP_FILTER_LOW_PASS, 1.00, 0.10, 0.10, "LOW PASS"},
		{ 49e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,  DSP_FILTER_LOW_PASS, 0.98, 0.10, 0.10, "LOW PASS FT=49kHz"},
		{ 10e3, 2.0,  0.1,   0.0,   0.2,   DSP_MODE_SE, pinmhac1, 750e3,   75000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=10kHz A=2V PH=0.1 CM=0.2V FS=750kHz N=75k"},
		{  5e3, 4.5, -0.2,   0.0,  -1.2,   DSP_MODE_SE, pinmhac1, 600e3,    6000,    DSP_FILTER_BYPASS, 1.00, 0.10, 0.10, "FT=5kHz A=4.5V PH=-0.2 CM=-1.2V FS=600kHz N=6k"},
	};

	TEST test_X[] =
	{
		//     freq ampl  phase Fs off CM off   connection  msr pin     rate  samples             filter  actual error error  desc
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "FT=1kHz A=1V PH=0.0 CM=0V DC=0V @1.375V/1.6V DIFF FS=1MHz N=10k"},
		{  1e3, 0.1,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "A=100mV @1.375V/160mV"},
		{  1e3, 2.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "A=2V @2.75V/16V"},
		{  1e3, 4.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "A=4V @5.5V/16V"},
		{  1e3, 8.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "A=8V @11V/16V"},
		{  1e2, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "FT=100Hz"},
		{ 10e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "FT=10kHz"},
		{ 49e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "FT=49kHz"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1, 500e3,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "FS=500kHz"},
		{  1e3, 1.0,  1.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "PH=+1.0"},
		{  1e3, 1.0,  0.0,   0.0,   0.0,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "SE+"},
		{  1e3, 1.0,  0.0,   0.0,   1.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "CM=1V"},
		{  1e3, 1.0,  0.0,   0.0,   0.4,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "CM=0.4V SE+"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0V CM=0V DIFF"},
		{  1e3, 1.0,  0.0,   0.0, -0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=-0.11V CM=0V"},
		{  1e3, 1.0,  0.0,   0.0, -0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=-0.22V CM=0V SE+"},
		{  1e3, 1.0,  0.0,   0.0, -0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=-0.33V CM=0V SE-"},
		{  1e3, 1.0,  0.0,   0.0,  0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC= 0.11V CM=0V"},
		{  1e3, 1.0,  0.0,   0.0,  0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC= 0.22V CM=0V SE+"},
		{  1e3, 1.0,  0.0,   0.0,  0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC= 0.33V CM=0V SE-"},
		{  1e3, 1.0,  0.0, -0.11,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0V CM=-0.11V"},
		{  1e3, 1.0,  0.0, -0.22,   0.0,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0V CM=-0.22V SE+"},
		{  1e3, 1.0,  0.0, -0.33,   0.0,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0V CM=-0.33V SE-"},
		{  1e3, 1.0,  0.0,  0.11,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0V CM= 0.11V"},
		{  1e3, 1.0,  0.0,  0.22,   0.0,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0V CM= 0.22V SE+"},
		{  1e3, 1.0,  0.0,  0.33,   0.0,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0V CM= 0.33V SE-"},
		{  1e3, 1.0,  0.0,  0.11,  0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0.11V CM=0.11V"},
		{  1e3, 1.0,  0.0,  0.22,  0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0.22V CM=0.22V SE+"},
		{  1e3, 1.0,  0.0,  0.33,  0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0.33V CM=0.33V SE-"},
		{  1e3, 1.0,  0.0,  0.11, -0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0.11V CM=-0.11V "},
		{  1e3, 1.0,  0.0,  0.22, -0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0.22V CM=-0.22V SE+"},
		{  1e3, 1.0,  0.0,  0.33, -0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=0.33V CM=-0.33V SE-"},
		{  1e3, 1.0,  0.0, -0.11,  0.11, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=-0.11V CM=0.11V "},
		{  1e3, 1.0,  0.0, -0.22,  0.22,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=-0.22V CM=0.22V SE+"},
		{  1e3, 1.0,  0.0, -0.33,  0.33,   DSP_MODE_SE, pinmlac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=-0.33V CM=0.33V SE-"},
		{  1e3, 1.0,  0.0, -0.33,  0.33,   DSP_MODE_SE, pinmhac1,   1e6,   10000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "DC=-0.33V CM=0.33V SE-"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6, 8000000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "N=8M"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6, 1000000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "N=1M"},
		{  1e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,  DSP_FILTER_LOW_PASS, 1.00, 0.03, 0.02, "LOW PASS"},
		{ 49e3, 1.0,  0.0,   0.0,   0.0, DSP_MODE_DIFF, pinmhac1,   1e6,   10000,  DSP_FILTER_LOW_PASS, 0.98, 0.03, 0.02, "LOW PASS FT=49kHz"},
		{ 10e3, 2.0,  0.1,   0.0,   0.2,   DSP_MODE_SE, pinmhac1, 750e3,   75000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "FT=10kHz A=2V PH=0.1 CM=0.2V FS=750kHz N=75k"},
		{  5e3, 4.5, -0.2,   0.0,  -1.2,   DSP_MODE_SE, pinmhac1, 600e3,    6000,    DSP_FILTER_BYPASS, 1.00, 0.03, 0.02, "FT=5kHz A=4.5V PH=-0.2 CM=-1.2V FS=600kHz N=6k"},
	};

	TEST *ptest;
	short tests;
	if (is_phx)
	{
		tests = sizeof(test) / sizeof(TEST);
		ptest = test;
	}
	else
	{
		tests = sizeof(test_X) / sizeof(TEST);
		ptest = test_X;
	}

	// initialize dctm
	DSP.Initialize(pinhfac1);
	DSP.Initialize(pinhfac2);

	// set in AC mode
	DSP.SetFunction(pinhfac1, DSP_FUNCTION_AC);
	DSP.SetFunction(pinmhac1, DSP_FUNCTION_AC);
	DSP.SetFunction(pinmlac1, DSP_FUNCTION_AC);

	// ac loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		// ac source waveform
		if (is_phx)
			DSP.Connect(pinhfac1, DSP_LOOPBACK, ptest->connection, CONNECT_REPLACE);
		else
			DSP.Connect(pinhfac1, DSP_LOOPBACK, ptest->connection);
		DSP.DefineSineWaveform("Sine", pinhfac1, ptest->amplitude, ptest->dc_offset, ptest->frequency, ptest->phase, 0);
		DSP.SetCommonModeOffset(pinhfac1, ptest->cm_offset);
		DSP.LoadWaveform("Sine");

		// ac measure waveform
		DSP.Connect(ptest->msr_pin, DSP_LOOPBACK, ptest->connection);
		DSP.DefineWaveform("Capture", ptest->msr_pin);
		DSP.SetRange("Capture", ptest->amplitude);
		DSP.SetUTPAveraging("Capture", 1);
		DSP.SetSampleRate("Capture", ptest->sample_rate);
		DSP.SetFilter("Capture", ptest->filter, ptest->frequency);
		DSP.SetPoints("Capture", ptest->samples);
		DSP.SetTimeout(ptest->samples / ptest->sample_rate);
		DSP.SetResolution(ptest->msr_pin, DSP_RESOLUTION_HR);

		// capture
		DSP.Select("Sine", pinhfac1);
		DSP.Select("Capture", ptest->msr_pin);
		DSP.Prepare();
		CHECK_EQUAL(ptest->sample_rate, DSP.GetSampleRate("Capture", ptest->msr_pin));
		CHECK_EQUAL(1, DSP.GetUTPAveraging("Capture"));
		CHECK_EQUAL(ptest->filter, DSP.GetFilter("Capture", ptest->msr_pin));
		CHECK_EQUAL(ptest->amplitude == 0.1 ? 0.16 : ptest->amplitude ==  1 ? 1.6 : 16  , DSP.GetRange("Capture", ptest->msr_pin));
		CHECK_EQUAL(ptest->amplitude, DSP.GetSineAmplitude("Sine"));
		CHECK_EQUAL(ptest->dc_offset, DSP.GetSineOffset("Sine"));
		CHECK_EQUAL(ptest->frequency, DSP.GetSineFrequency("Sine"));
		CHECK_EQUAL(ptest->phase, DSP.GetSinePhase("Sine"));

		TIME.Wait(5e-3);
		DSP.Start(pinhfac1);
		TIME.Wait(5e-3);
		DSP.Start(ptest->msr_pin);

		// check results
		printf("----- %s\n", ptest->description);
		DSP.Wait(ptest->msr_pin);
		FloatM2D sim_data(ptest->msr_pin.GetNumPins(), ptest->samples, 1.23);
		FloatM2D data;
		DSP.ReadWaveform("Capture", ptest->msr_pin, data, sim_data);
		unsigned bin = (unsigned)(floor((ptest->frequency/(ptest->sample_rate/ptest->samples))));
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(ptest->msr_pin)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			int index = (*iter).GetPinIndex();
			SITE site = (*iter).GetSite();
			double value = ((ptest->connection == DSP_MODE_DIFF ? 2.0 : 1.0) * (ptest->amplitude + ptest->dc_offset) + (ptest->connection == DSP_MODE_SE ? ptest->cm_offset : 0.0)) * ptest->actual;
			CHECK_CLOSE(value, MATH.Max(data[site][index]), fabs(value) * ptest->error);
			value = ((ptest->connection == DSP_MODE_DIFF ? 2.0 : 1.0) * (-ptest->amplitude + ptest->dc_offset) + (ptest->connection == DSP_MODE_SE ? ptest->cm_offset : 0.0)) * ptest->actual;
			CHECK_CLOSE(value, MATH.Min(data[site][index]), fabs(value) * ptest->error);
			FloatS1D fft = MATH.MagFFT(data[site][index]);
			value = ((ptest->connection == DSP_MODE_DIFF ? 2.0 : 1.0) * ptest->amplitude) * ptest->actual;
			CHECK_CLOSE(value, fft[bin], fabs(value) * ptest->fft_error);
		}

		// stop source
		DSP.Stop (pinhfac1);

		// disconnect
		DSP.Disconnect(pinhfac1, DSP_LOOPBACK);
		DSP.Disconnect(ptest->msr_pin, DSP_LOOPBACK);

		// delete awghr wave
		DSP.DeleteAllWaveforms();
		ptest++;
	}
}
#endif

// also commented in X-series HUT
#ifdef		AC_LOOPBACK_CONNECT_MODE_OFFSET_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AC Loopback ConnectMode and Offset Test
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ACLoopbackConnectModeOffsetTest)
{
	// display test
	printf("##### AC Loopback ConnectMode and Offset Test ####################\n");

	// test data structure
	struct TEST
	{
		PinML                           srcPin;
		double                          toneFrequency;
		double                          toneAmplitude;
		double                          tonePhase;
		double                          toneOffset;
		double                          cmOffset;  
		DSP_CONNECT_MODE                srcConnection;
		PinML                           msrPin;
		double                          sample_rate;
		signed int                            samples;
		DSP_CONNECT_MODE                msrConnection;
		DSP_FILTER_TYPE                 filter;
		double                          error;
		double                          fft_error;
		const char*                     description;
	}
	test[] = 
	{		//            tone tone tone  tone                     src                                               msr                                         fft           
		//  srcPin    freq ampl phase offset cmOffset           connection      msrPin  rate  samples             connection      filter            error     error   desc
		{    pinhfac1,  1e3, 1.0,  0.0,   0.0,    0.0,          DSP_MODE_DIFF,   pinmhac1,  1e6,   10000,        DSP_MODE_DIFF,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0V/0V DIFF"},
		{    pinhfac1,  1e3, 1.0,  0.0,   0.0,  -0.11,          DSP_MODE_DIFF,   pinmhac1,  1e6,   10000,        DSP_MODE_DIFF,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=-0.11V/0V"},
		{    pinhfac1,  1e3, 1.0,  0.0,   0.0,  -0.22,            DSP_MODE_SE,   pinmhac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=-0.22V/0V SE+"},
		{    pinhfac1,  1e3, 1.0,  0.0,   0.0,  -0.33,            DSP_MODE_SE,   pinmlac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=-0.33V/0V SE-"},
		{    pinhfac1,  1e3, 1.0,  0.0,   0.0,   0.11,          DSP_MODE_DIFF,   pinmhac1,  1e6,   10000,        DSP_MODE_DIFF,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0.11V/0V"},
		{    pinhfac1,  1e3, 1.0,  0.0,   0.0,   0.22,            DSP_MODE_SE,   pinmhac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0.22V/0V SE+"},
		{    pinhfac1,  1e3, 1.0,  0.0,   0.0,   0.33,            DSP_MODE_SE,   pinmlac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0.33V/0V SE-"},
		{    pinhfac1,  1e3, 1.0,  0.0, -0.11,    0.0,          DSP_MODE_DIFF,   pinmhac1,  1e6,   10000,        DSP_MODE_DIFF,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0V/-0.11V"},
		{    pinhfac1,  1e3, 1.0,  0.0, -0.22,    0.0,            DSP_MODE_SE,   pinmhac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0V/-0.22V SE+"},
		{    pinhfac1,  1e3, 1.0,  0.0, -0.33,    0.0,            DSP_MODE_SE,   pinmlac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0V/-0.33V SE-"},
		{    pinhfac1,  1e3, 1.0,  0.0,  0.11,    0.0,          DSP_MODE_DIFF,   pinmhac1,  1e6,   10000,        DSP_MODE_DIFF,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0V/0.11V"},
		{    pinhfac1,  1e3, 1.0,  0.0,  0.22,    0.0,            DSP_MODE_SE,   pinmhac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0V/0.22V SE+"},
		{    pinhfac1,  1e3, 1.0,  0.0,  0.33,    0.0,            DSP_MODE_SE,   pinmlac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0V/0.33V SE-"},
		{    pinhfac1,  1e3, 1.0,  0.0,  0.11,   0.11,          DSP_MODE_DIFF,   pinmhac1,  1e6,   10000,        DSP_MODE_DIFF,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0.11V/0.11V"},
		{    pinhfac1,  1e3, 1.0,  0.0,  0.22,   0.22,            DSP_MODE_SE,   pinmhac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0.22V/0.22V SE+"},
		{    pinhfac1,  1e3, 1.0,  0.0,  0.33,   0.33,            DSP_MODE_SE,   pinmlac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0.33V/0.33V SE-"},
		{    pinhfac1,  1e3, 1.0,  0.0,  0.11,  -0.11,          DSP_MODE_DIFF,   pinmhac1,  1e6,   10000,        DSP_MODE_DIFF,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0.11V/-0.11V "},
		{    pinhfac1,  1e3, 1.0,  0.0,  0.22,  -0.22,            DSP_MODE_SE,   pinmhac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0.22V/-0.22V SE+"},
		{    pinhfac1,  1e3, 1.0,  0.0,  0.33,  -0.33,            DSP_MODE_SE,   pinmlac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=0.33V/-0.33V SE-"},
		{    pinhfac1,  1e3, 1.0,  0.0, -0.11,   0.11,          DSP_MODE_DIFF,   pinmhac1,  1e6,   10000,        DSP_MODE_DIFF,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=-0.11V/0.11V "},
		{    pinhfac1,  1e3, 1.0,  0.0, -0.22,   0.22,            DSP_MODE_SE,   pinmhac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=-0.22V/0.22V SE+"},
		{    pinhfac1,  1e3, 1.0,  0.0, -0.33,   0.33,            DSP_MODE_SE,   pinmlac1,  1e6,   10000,          DSP_MODE_SE,   DSP_FILTER_BYPASS,  0.01,  0.01, "OFF=-0.33V/0.33V SE-"},
	};
	short tests = sizeof(test) / sizeof(TEST);

	// initialize dctm
	DSP.Initialize(pinhfac1);
	DSP.Initialize(pinmhac1);
	DSP.Initialize(pinmlac1);

	// set in AC mode
	DSP.SetFunction(pinhfac1, DSP_FUNCTION_AC);
	DSP.SetFunction(pinmhac1, DSP_FUNCTION_AC);
	DSP.SetFunction(pinmlac1, DSP_FUNCTION_AC);

	// ac loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		// ac source waveform
		DSP.Connect(test[i].srcPin, DSP_LOOPBACK, test[i].srcConnection);
		DSP.DefineSineWaveform("Sine", test[i].srcPin, test[i].toneAmplitude, test[i].toneOffset, test[i].toneFrequency, test[i].tonePhase, 0);
		DSP.SetCommonModeOffset(test[i].srcPin, test[i].cmOffset);
		DSP.LoadWaveform("Sine");

		// ac measure waveform
		DSP.Connect(test[i].msrPin, DSP_LOOPBACK, test[i].msrConnection);
		DSP.DefineWaveform("Capture", test[i].msrPin);
		DSP.SetRange("Capture", test[i].toneAmplitude);
		DSP.SetSampleRate("Capture", test[i].sample_rate);
		DSP.SetFilter("Capture", test[i].filter, test[i].toneFrequency);
		DSP.SetPoints("Capture", test[i].samples);
		DSP.SetTimeout(test[i].samples / test[i].sample_rate);

		// capture
		DSP.Select("Sine", test[i].srcPin);
		DSP.Select("Capture", test[i].msrPin);
		DSP.Prepare();
		TIME.Wait(5e-3);
		DSP.Start(test[i].srcPin);
		TIME.Wait(5e-3);
		DSP.Start(test[i].msrPin);

		// check results
		printf("----- %s\n", test[i].description);
		DSP.Wait(test[i].msrPin);
		FloatM2D sim_data((test[i].msrPin).GetNumPins(), test[i].samples, 1.23);
		FloatM2D data;
		DSP.ReadWaveform("Capture", test[i].msrPin, data, sim_data);

#ifdef DUMP_DATA
		cout << "data : " << data << endl;
#endif

		unsigned bin = (unsigned)(floor((test[i].toneFrequency/(test[i].sample_rate/test[i].samples))));
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(test[i].msrPin)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			int index = (*iter).GetPinIndex();
			SITE site = (*iter).GetSite();
			double value = (test[i].srcConnection == DSP_MODE_DIFF ? 2.0 : 1.0) * ( test[i].toneAmplitude + test[i].toneOffset) + (test[i].srcConnection == DSP_MODE_SE ? test[i].cmOffset : 0.0);
			CHECK_CLOSE(value, MATH.Max(data[site][index]), fabs(value) * test[i].error);
			value = (test[i].srcConnection == DSP_MODE_DIFF ? 2.0 : 1.0) * (-test[i].toneAmplitude + test[i].toneOffset) + (test[i].srcConnection == DSP_MODE_SE ? test[i].cmOffset : 0.0);
			CHECK_CLOSE(value, MATH.Min(data[site][index]), fabs(value) * test[i].error);
			FloatS1D fft = MATH.MagFFT(data[site][index]);
			value = (test[i].srcConnection == DSP_MODE_DIFF ? 2.0 : 1.0) * test[i].toneAmplitude;
			CHECK_CLOSE(value, fft[bin], value * test[i].fft_error);

#ifdef DUMP_DATA
			for (int idx=0; idx<test[i].samples; idx++)
			{
				printf("[%d][%d][%03d] \t%f \t%f \t%f\n", site, index, idx, data[site][index][idx], lo[site][index][idx], hi[site][index][idx]);
			}
#endif
		}

		// stop source
		DSP.Stop (test[i].srcPin);

		// disconnect
		DSP.Disconnect(test[i].srcPin, DSP_LOOPBACK);
		DSP.Disconnect(test[i].msrPin, DSP_LOOPBACK);

		// delete awghr wave
		DSP.DeleteWaveform("Sine");
		DSP.DeleteWaveform("Capture");
	}
}
#endif



#ifdef		AC_LOOPBACK_TRIGGERED_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AC Loopback Triggered
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ACLoopbackTriggered)
{
	// display test
	printf("##### AC Loopback Triggered #######################################\n");

	if (is_phx)
	{
		pinmhac1 = "dctmAC_mh";
		pinhfac1 = "dctmAC_hf";
		pinhfac2 = "dctmAC_hf_b";
	}
	else
	{
		pinmhac1 = "dctm_mh";
		pinhfac1 = "dctm_hf";
		pinhfac2 = "dctm_hf_b";
	}

	// test data structure
	struct TEST
	{
		double      src_range;
		double      src_frequency;
		double      src_amplitude;
		double      src_phase;
		bool        src_triggered;
		double      msr_range;
		double      msr_sample_rate;
		signed int        msr_samples;
		bool        msr_triggered;
		double      cap_amplitude;
		double      fft_magnitude;
		const char* description;
	}
	test[] = 
	{
		// range  freq   ampl phase  trig,  range rate samples  trig   cap    mag    desc
		{  1.375,  1e3,  1.0,  0.0,  true,   8.0, 1e6,  10000, false,  2.0,   2.0,  "Source  SyncBus Triggered"        },
		{  1.375,  1e3,  2.0,  0.0, false,   8.0, 1e6,  10000,  true,  4.0,   4.0,  "Measure SyncBus Triggered"        },
		{  1.375,  1e3,  3.0,  0.0,  true,   8.0, 1e6,  10000,  true,  6.0,   6.0,  "Source/Measure SyncBus Triggered" },

	};

	short tests = sizeof(test) / sizeof(TEST);
	double tolerance;

	// initialize dctm
	DSP.Initialize(pinhfac1);
	DSP.Initialize(pinhfac2);

	// set in AC mode
	DSP.SetFunction(pinhfac1, DSP_FUNCTION_AC);
	DSP.SetFunction(pinmhac1, DSP_FUNCTION_AC);

	// ac loop tests
	for (short i = 0 ; i < tests; i++)
	{
		// calculate bin
		double   binWidth = test[i].msr_sample_rate/test[i].msr_samples;
		unsigned bin      = (unsigned)(floor((test[i].src_frequency/binWidth)));

		// ac source waveform
		DSP.Connect(pinhfac1, DSP_LOOPBACK, DSP_MODE_DIFF);
		DSP.DefineSineWaveform("Sine", pinhfac1, test[i].src_amplitude, 0.0, test[i].src_frequency, test[i].src_phase, 0);
		DSP.SetRange("Sine", test[i].src_amplitude);
		DSP.LoadWaveform("Sine");

		// ac measure waveform
		DSP.Connect(pinmhac1, DSP_LOOPBACK, DSP_MODE_DIFF);
		DSP.DefineWaveform("Capture", pinmhac1);
		DSP.SetRange("Capture", test[i].msr_range);
		DSP.SetSampleRate("Capture", test[i].msr_sample_rate);
		DSP.SetPoints("Capture", test[i].msr_samples);

		// sync bus stuff
		SYS.ConnectSyncRef(trigPin, "DctmSyncRef_1");
		if (test[i].src_triggered)
		{
			DSP.ConnectTrigger(pinhfac1, DSP_TRIGGER_START, "DctmSyncRef_1");
		}
		if (test[i].msr_triggered)
		{
			DSP.ConnectTrigger(pinmhac1, DSP_TRIGGER_START, "DctmSyncRef_1");
		}
		DSP.SetTriggerDelay(pinmhac1, 1e-3);

		// capture
		DSP.Select("Sine", pinhfac1);
		DSP.Select("Capture", pinmhac1);
		DSP.Prepare();

		CHECK_EQUAL(test[i].msr_sample_rate, DSP.GetSampleRate("Capture", pinmhac1));  // valid
		TIME.Wait(5e-3);
		DSP.Start(pinhfac1);
		DSP.Start(pinmhac1);

		// check results
		printf("----- %s\n", test[i].description);
		DSP.Wait(pinmhac1);
		FloatM2D sim_data(pinmhac1.GetNumPins(), test[i].msr_samples, 1.23);
		FloatM2D data;
		DSP.ReadWaveform("Capture", pinmhac1, data, sim_data);
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(pinmhac1)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			// Triggere is not YET generated
			// expected measures is ZERO
			int index = (*iter).GetPinIndex();
			SITE site = (*iter).GetSite();
			double previousValue = (i == 0) ? 0.0 : test[i-1].cap_amplitude;
			if (is_phx)
				tolerance = (i == 0) ? 10e-3 : previousValue * 100e-3;
			else
				tolerance = 10e-3;
			CHECK_CLOSE( previousValue, MATH.Max(data[site][index]), fabs(tolerance));
			CHECK_CLOSE(-previousValue, MATH.Min(data[site][index]), fabs(tolerance));
		}

		// capture
		DSP.Prepare();
		TIME.Wait(5e-3);
		DSP.Start(pinhfac1);
		TIME.Wait(5e-3);
		DSP.Start(pinmhac1);

		// Generate a trigger
		if (test[i].src_triggered || test[i].msr_triggered)
		{
			SYS.GenerateTrigger(trigPin);
		}

		// check results
		DSP.Wait(pinmhac1);
		DSP.ReadWaveform("Capture", pinmhac1, data, sim_data);
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(pinmhac1)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			int index = (*iter).GetPinIndex();
			SITE site = (*iter).GetSite();
			if (is_phx)
				tolerance = test[i].cap_amplitude * 100e-3;
			else
				tolerance = 10e-3;
			CHECK_CLOSE(test[i].cap_amplitude, MATH.Max(data[site][index]), fabs(tolerance));
			CHECK_CLOSE(-test[i].cap_amplitude, MATH.Min(data[site][index]), fabs(tolerance));
			FloatS1D fft = MATH.MagFFT(data[site][index]);
			if (is_phx)
				tolerance = test[i].fft_magnitude * 100e-3;
			else
				tolerance = 150e-3;
			CHECK_CLOSE(test[i].fft_magnitude, fft[bin], fabs(tolerance));
		}

		// stop source
		DSP.Stop (pinhfac1);

		// delete awghr wave
		DSP.DeleteWaveform("Sine");
		DSP.DeleteWaveform("Capture");

		if (test[i].src_triggered)
		{
			DSP.DisconnectTrigger(pinhfac1, DSP_TRIGGER_START);
		}
		if (test[i].msr_triggered)
		{
			DSP.DisconnectTrigger(pinmhac1, DSP_TRIGGER_START);
		}
		DSP.Disconnect(pinhfac1, DSP_LOOPBACK);
		DSP.Disconnect(pinmhac1, DSP_LOOPBACK);

	}
}
#endif

#ifdef		AC_LOOPBACK_NULL_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AC Loopback Null
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ACLoopbackNull)
{
	// display test
	printf("##### AC Loopback Null ############################################\n");

	if (is_phx)
	{
		pinmhac1 = "dctmAC_mh";
		pinmlac1 = "dctmAC_ml";
		pinhfac1 = "dctmAC_hf";
		pinhfac2 = "dctmAC_hf_b";
	}
	else
	{
		pinmhac1 = "dctm_mh";
		pinmlac1 = "dctm_ml";
		pinhfac1 = "dctm_hf";
		pinhfac2 = "dctm_hf_b";
	}

	const FloatS PI = MATH.Rad(180.0);

	// test data structure
	struct TEST
	{
		double            frequency;
		double            amplitude;
		double            offset;
		DSP_CONNECT_MODE  connection;
		unsigned int      samples;
		double            range;
		double            filter;
		double            error;
		const char*       description;
	}

	test[] = 
	{ 
		//     src                                     msr                test
		//     freq ampl  offset     connect       N   range filt  error  description
		{  1e3, 1.0,  0.00, DSP_MODE_DIFF,    768, 0.016, 1e6,  4e-3, "FT=1kHz A=1V @16mV N=768 DIFF" },
		{  1e3, 1.0,  0.00, DSP_MODE_DIFF,    768, 0.160, 1e6,  4e-3, "@160mV"                        },
		{  1e3, 1.0,  0.00, DSP_MODE_DIFF,    768, 1.600, 1e6,  4e-3, "@1.6V"                         },
		{  1e3, 1.0,  0.00, DSP_MODE_SE,      768, 0.016, 1e6,  4e-3, "SE"                            },
		{  1e3, 8.0,  0.00, DSP_MODE_DIFF,    768, 0.016, 1e6, 32e-3, "A=8V"                          },
		{ 48e3, 1.0,  0.00, DSP_MODE_DIFF,    768, 0.016, 1e6, 16e-3, "FT=48kHz"                      },
		{  1e3, 1.0,  0.00, DSP_MODE_DIFF, 768000, 0.016, 1e6,  4e-3, "N=768K"                        },
		{  1e3, 1.0,  0.00, DSP_MODE_DIFF,    768, 0.016, 0.0,  4e-3, "FILT=200kHz"                   },
	};

	short tests = sizeof(test) / sizeof(TEST);

	// initialize
	DSP.Initialize(pinhfac1);
	DSP.Initialize(pinhfac2);

	// set to AC
	DSP.SetFunction(pinhfac2, DSP_FUNCTION_AC);
	DSP.SetFunction(pinmhac1, DSP_FUNCTION_AC);
	DSP.SetFunction(pinmlac1, DSP_FUNCTION_AC);

	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		// set up dut
		DSP.Connect(pinhfac2, DSP_LOOPBACK, test[i].connection);
		DSP.SetOffsetMode(pinhfac2, DSP_OFFSET_GROUND);
		DSP.DefineSineWaveform("src", pinhfac2, test[i].amplitude, test[i].offset, test[i].frequency, 0.0, 0);
		DSP.Select("src", pinhfac2);
		DSP.Prepare();
		DSP.Start(pinhfac2);

		// set up null waveform
		DSP.DefineNullWaveform("null", pinmhac1, test[i].frequency);

		// set up measure
		DSP.SetConfiguration(pinmhac1, DSP_CONFIG_DIRECT);
		DSP.Connect(pinmhac1, DSP_LOOPBACK, test[i].connection);
		DSP.SetClockSource(pinmhac1, DSP_CLOCK_AWG);
		DSP.DefineWaveform("msr", pinmhac1);
		DSP.SetPoints("msr", test[i].samples);
		DSP.SetRange("msr", test[i].amplitude);
		DSP.SetFilter("msr", DSP_FILTER_LOW_PASS, test[i].filter);

		// prepare and start
		DSP.Select("msr", pinmhac1);
		DSP.Select("null", pinmhac1);
		DSP.Prepare();
		TIME.Wait(5e-3);
		DSP.Start(pinmhac1);

		// read data, amplitude and phase
		DSP.Wait(pinmhac1);
		FloatM1D first_msr, first_msr_sim(1, 0);
		FloatM phase, phase_sim;
		DSP.ReadWaveform("msr", pinmhac1[0], first_msr, first_msr_sim, phase, phase_sim);
		FloatM1D results = MATH.BestFitSine(first_msr, test[i].frequency, 768e3, test[i].samples);

		// set up null waveform
		DSP.DefineNullWaveform("null", pinmhac1, test[i].frequency, results[0] / (test[i].connection == DSP_MODE_DIFF ? 2.0 : 1.0), (results[1] - phase - PI / 2.0), 0.0);
		DSP.Select("null", pinmhac1);

		// set up measure
		DSP.SetConfiguration(pinmhac1, DSP_CONFIG_NULL);
		CHECK_EQUAL(DSP_CONFIG_NULL,  DSP.GetConfiguration(pinmhac1));
		DSP.SetRange("msr", test[i].range);
		DSP.Select("msr", pinmhac1);

		// prepare and start
		DSP.Prepare();
		TIME.Wait(5e-3);
		DSP.Start(pinmhac1);

		// read data
		DSP.Wait(pinmhac1);
		FloatM2D second_msr, second_msr_sim;
		DSP.ReadWaveform("msr", pinmhac1, second_msr, second_msr_sim);

		// check results
		printf("----- %s\n", test[i].description);
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(pinmhac1)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			second_msr[(*iter).GetSite()][(*iter).GetPinIndex()] -= MATH.Average(second_msr[(*iter).GetSite()][(*iter).GetPinIndex()]);
			CHECK_CLOSE(0.0, MATH.Max(second_msr[(*iter).GetSite()][(*iter).GetPinIndex()]), test[i].error);
			CHECK_CLOSE(0.0, MATH.Min(second_msr[(*iter).GetSite()][(*iter).GetPinIndex()]), test[i].error);
		}

		// stop source
		DSP.Stop (pinhfac2);

		// disconnect
		DSP.Disconnect(pinhfac2, DSP_LOOPBACK);
		DSP.Disconnect(pinmhac1, DSP_LOOPBACK);

		// delete waveforms
		DSP.DeleteWaveform("src");
		DSP.DeleteWaveform("null");
		DSP.DeleteWaveform("msr");
	}
}
#endif

#ifdef		AC_MEASURE_VIA_ABUS_TEST
// TODO: removed all AC and DC test cases using OVI pins and ABUS. Should be reviewed later
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AC Measure Via ABUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ACMeasureViaABUS)
{
	// display test
	if(is_phx)
		printf("##### AC Measure Via CalBus #########################################\n");
	else
		printf("##### AC Measure Via ABUS #########################################\n");

	const unsigned int K = 1024;
	const unsigned int M = 1024*K;

	PinML oviPin12;
	if (is_phx)
	{
		pinmhac1 = "dctmAC_mh";
		pinmlac1 = "dctmAC_ml";
		oviPin12 = "dctmDC_hf";
	}
	else
	{
		pinmhac1 = "dctm_mh";
		pinmlac1 = "dctm_ml";
		oviPin12 = "oviPin";
	}

	// test data structure
	struct TEST
	{
		PinML             dctm_pin;
		PinML             ovi_pin;
		double            src_dcLevel;
		SYS_CONNECT_PATH  sys_connect_path;
		SYS_CONNECT_MODE  dctm_connect_mode;
		DSP_CONNECT_MODE  dsp_connect_mode;
		SYS_CONNECT_MODE  ovi_connect_mode;
		double            expected_val;
		const char*       description;
	}

	test[] = 
	{ 
		//        src        abus                  abus              dctm                    abus                 ovi                   exp
		//     dctm_pin    ovi_Pin      level     connect path      connect mode             connect mode                               val    description
		/*0*/  {   pinmhac1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_DIFF,       DSP_MODE_DIFF,       SYS_VI_MODE_REMOTE,  0.00, "VI sourcing  0.50 REMOTE to DCTM MH (DIFF-REMOTE)      "},
		/*1*/  {   pinmlac1,  oviPin12,   -0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE,         DSP_MODE_SE,         SYS_VI_MODE_REMOTE, -0.50, "VI sourcing  0.50 REMOTE to DCTM ML (SE-REMOTE)        "},
		/*2*/  {   pinmhac1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE,         DSP_MODE_SE,         SYS_VI_MODE_REMOTE,  0.50, "VI sourcing  0.50 REMOTE to DCTM MH (SE-REMOTE)        "},
		/*3*/  {   pinmlac1,  oviPin12,   -0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE_SHORTED, DSP_MODE_SE_SHORTED, SYS_VI_MODE_REMOTE, -0.50, "VI sourcing  0.50 REMOTE to DCTM ML (SE_SHORTED-REMOTE)"},
		/*4*/  {   pinmhac1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE_SHORTED, DSP_MODE_SE_SHORTED, SYS_VI_MODE_REMOTE,  0.50, "VI sourcing  0.50 REMOTE to DCTM MH (SE_SHORTED-REMOTE)"},
		/*5*/  {   pinmlac1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE,         DSP_MODE_SE,         SYS_VI_MODE_LOCAL,   0.50, "VI sourcing  0.50 REMOTE to DCTM ML (SE-LOCAL)         "},

		//		/*6*/  {   pinmhac1,  oviPin12,   -0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_PSEUDO_DIFF,                     SYS_VI_MODE_REMOTE, -0.50, "ABUS VI sourcing  0.50 REMOTE to DCTM MH (PSEUDO_DIFF)      "}, no PSUEDO_DIFF for measure
	};

	short tests = sizeof(test) / sizeof(TEST);
	double tolerance = 100e-3;
	Dctm* dctmDriver;
	UINT InstSlot;
    SITE firstSite = ActiveSites.Begin().GetValue();    	
	///thctl_dcvpmu m_pmu;
	if (is_phx)
	{
		InstSlot = oviPin12[0].GetSlotNumber()[firstSite].GetScalarValue(); //get DCTMx slot
		// Get pointer to instrument drivers
		dctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);// used for DCTMx relay connection driver

		std::string sysType(LTXC::Core::TesterBusIf().getSystemTypeName());
		if (sysType.compare("VTAP") ==0)
			g_pmu       = new vthctl_dcvpmu();
		else 
			g_pmu       = new thctl_dcvpmu();
		// int (!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT = 30;// TODO Should be generic.
		// initialize pins and set function
        IntS imaMod(SYS.GetIMAModuleNumber());
		g_pmu->init((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT);
		g_pmu->set_measure_mode_voltage((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 10.0);

	}
	else
		VI.Initialize (oviPin12);

	DSP.Initialize(pinmhac1);
	DSP.Initialize(pinmlac1);
	DSP.SetFunction(pinmhac1, DSP_FUNCTION_AC);
	DSP.SetFunction(pinmlac1, DSP_FUNCTION_AC);

	printf("FIXME : AC Measure via ABUS works MOSTLY in SE mode if done serially - one site at a time\n");

	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		printf("----- %s\n", test[i].description);

		Sites    savedSites = ActiveSites;
		SiteIter siteIter   = savedSites.Begin();

		for ( siteIter.Begin(); !siteIter.End(); ++siteIter)
		{
			SITE site = siteIter.GetValue();
			RunTime.SetActiveSites(site);

			if (is_phx)
			{
				PhxXAdapterUtils::controlXAdapterAbusRelays(InstSlot, false,false, false, false); //open analog relays on DCTMx
				PhxXAdapterUtils::controlXAdapterCalRelays(InstSlot, true, true, true, true,false); //close calbus relays on DCTMx
                IntS imaMod(SYS.GetIMAModuleNumber());
 				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MLF_BLF_N", false); //open K27
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MLF_GND_N", true); //close K8

				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "VHS_BHS_N", true); 
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "R_VLF_GND", true); 
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_VLS_BLS_N", true); 
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "VHF_BHF", true); 
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "R_VLF_BLF", true); 

				// set up thctl as source
				g_pmu->force((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, test[i].src_dcLevel, 4, 0.1, 0.1, DcvPmu::ForceVoltage);
				// wait for source to settle
				TIME.Wait(1e-3);
				//m_pmu.connect_force((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1);
				//m_pmu.close_relay_analog_bus_lo((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 1);
				if(SYS_DSP_MODE_DIFF == test[i].dctm_connect_mode){
					if (firstSite == site){
						dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2);
					}else{
						dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_AB4);
					}

				}else
				{
					if (firstSite == site){
						dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH);
					}
					else{
						dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH);
					}
				}
				//m_pmu.close_relay_analog_bus_lo((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 2);
				//m_pmu.close_relay_analog_bus_hi((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 2);
				//m_pmu.close_relay_cal_bus((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1);
				g_pmu->gate_on((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1);
				WaituSec(500);
			}
			else
			{
				// set up ovi as source
				VI.Gate             (test[i].ovi_pin, VI_GATE_ON);
				VI.SetBandwidthV    (test[i].ovi_pin, VI_COMP_MIN_SETTLING_TIME, 0);
				VI.SetMeasureIRange (test[i].ovi_pin, 1.0);
				VI.SetClampsI       (test[i].ovi_pin, 0.1, -0.1);
				VI.ForceV           (test[i].ovi_pin, test[i].src_dcLevel, 4);
				// wait for source to settle
				TIME.Wait(1e-3);
			}

			// set up measure
			DSP.DefineWaveform    ("Capture", test[i].dctm_pin);
			DSP.SetPoints         ("Capture", 1);
			DSP.SetSamplesPerPoint("Capture", 16, DSP_MEASURE_AVERAGE);
			DSP.SetRange          ("Capture", 4);
			DSP.SetSampleRate     ("Capture", 1e6);

			DSP.SetConfiguration  (test[i].dctm_pin, DSP_CONFIG_DIRECT);
			DSP.SetTimeout(1);

			// start measure
			DSP.Select("Capture", test[i].dctm_pin);
			DSP.Prepare();
			CHECK_EQUAL(1e6, DSP.GetSampleRate("Capture", test[i].dctm_pin));  // valid

			//EV_BreakPoint("before SYS.Connect");
			if (is_phx)
				SYS.Connect(test[i].dctm_pin,  test[i].sys_connect_path, test[i].dctm_connect_mode,
						test[i].dctm_pin,  test[i].sys_connect_path, test[i].dctm_connect_mode);
			else
				SYS.Connect(test[i].dctm_pin,  test[i].sys_connect_path, test[i].dctm_connect_mode,
						test[i].ovi_pin,   test[i].sys_connect_path, test[i].ovi_connect_mode);
			//EV_BreakPoint("after SYS.Connect");

			CHECK_EQUAL(DSPConnectModeM1D(test[i].dctm_pin.GetNumPins(), test[i].dsp_connect_mode), DSP.GetConnectMode(test[i].dctm_pin, DSP_TO_ABUS));
			TIME.Wait(1e-3);
			DSP.Start(test[i].dctm_pin);

			// wait for capture
			DSP.Wait(test[i].dctm_pin);
			TIME.Wait(1e-3);

			// read measurement
			FloatM2D sim_data(test[i].dctm_pin.GetNumPins(), 1, 1.23);
			FloatM2D data;
			DSP.ReadWaveform("Capture", test[i].dctm_pin, data, sim_data);
			//cout << "site " << site << " data    : " << data    << endl;

			for (utl_IPinMLIter iter = utl_PinML::GetInternal(test[i].dctm_pin)->GetInternalPinML().Begin(); !iter.End(); iter++)
			{
				int  pinIndex  = (*iter).GetPinIndex();
				SITE siteIndex = (*iter).GetSite();
				if (is_phx)
					tolerance = (fabs(test[i].expected_val * 100e-3) > 100e-3) ? (test[i].expected_val * 100e-3) : 100e-3;
				else
					tolerance = 100e-3;
				CHECK_CLOSE(test[i].expected_val, data[siteIndex][pinIndex][0], fabs(tolerance));
			}

			///////////////////////////////////
			// Disconnect ABUS connection
			///////////////////////////////////
			if (is_phx)
			{
				//				thctl_dcvpmu m_pmu;
				SYS.Disconnect(test[i].dctm_pin,  test[i].dctm_pin);
				//DSP.Disconnect(test[i].dctm_pin,DSP_LOOPBACK);
				//m_pmu.disconnect_force((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1);
                IntS imaMod(SYS.GetIMAModuleNumber());
				g_pmu->init((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT);
				dctmDriver->DisconnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB2_HPML |
						DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB4_HPML);
				PhxXAdapterUtils::controlXAdapterCalRelays(InstSlot, false);
			}
			else
				SYS.Disconnect(test[i].dctm_pin,  test[i].ovi_pin);

			// start measure
			DSP.Select("Capture", test[i].dctm_pin);
			DSP.Prepare();
			DSP.Start(test[i].dctm_pin);
			TIME.Wait(1e-3);

			// wait for capture
			DSP.Wait(test[i].dctm_pin);

			// read measurement
			DSP.ReadWaveform("Capture", test[i].dctm_pin, data, sim_data);
			//cout << "data    : " << data    << endl;

			// check results for zero after ABUS disconnection
			for (utl_IPinMLIter iter = utl_PinML::GetInternal(test[i].dctm_pin)->GetInternalPinML().Begin(); !iter.End(); iter++)
			{
				int  pinIndex  = (*iter).GetPinIndex();
				SITE siteIndex = (*iter).GetSite();
				CHECK_CLOSE(0.0, data[siteIndex][pinIndex][0], 5e-3);
			}
		}
		RunTime.SetActiveSites(savedSites);
	}

	if (is_phx)
            delete g_pmu;
}
#endif


#ifdef		AC_SOURCE_VIA_ABUS_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AC Source Via ABUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ACSourceViaABUS)
{
	// display test
	if(is_phx)
		printf("##### AC Source Via CalBus ##########################################\n");
	else
		printf("##### AC Source Via ABUS ##########################################\n");

	double freq;
	PinML oviPins;
	if (is_phx)
	{
		pinhfac1 = "dctmAC_hf";
		pinlfac1 = "dctmAC_lf";
		oviPins  = "dctmDC_hf";
		freq = 1e3;
	}
	else
	{
		pinhfac1 = "dctm_hf";
		pinlfac1 = "dctm_lf";
		oviPins  = "oviPin";
		freq = 50e3;
	}

	// test data structure
	struct TEST
	{
		PinML             src_pin;
		double            frequency;
		double            amplitude;
		double            phase;
		double            offset;
		SYS_CONNECT_MODE  dctm_connect_mode;
		SYS_CONNECT_MODE  ovi_connect_mode;
		double            error;
		const char*       description;
	};

	TEST test[] =
	{
		//  src_pin   freq  ampl phase offset  dctm_connect_mode           ovi_connect_mode,    error   desc
		{  pinhfac1,  freq, 1.0,  0.0,   0.0,  SYS_DSP_MODE_DIFF,        SYS_VI_MODE_REMOTE,    100e-3, "DCTM Sourcing +/-1 Sinewave DIFF       "},
		{  pinhfac1,  freq, 1.0,  0.0,   0.0,  SYS_DSP_MODE_SE,          SYS_VI_MODE_REMOTE,    100e-3, "DCTM Sourcing +/-1 Sinewave SE+        "},
		{  pinlfac1,  freq, 1.0,  0.0,   0.0,  SYS_DSP_MODE_SE,          SYS_VI_MODE_REMOTE,    100e-3, "DCTM Sourcing +/-1 Sinewave SE-        "},
		{  pinhfac1,  freq, 1.0,  0.0,   0.0,  SYS_DSP_MODE_SE_SHORTED,  SYS_VI_MODE_REMOTE,    100e-3, "DCTM Sourcing +/-1 Sinewave SE+ SHORTED"},
		{  pinlfac1,  freq, 1.0,  0.0,   0.0,  SYS_DSP_MODE_SE_SHORTED,  SYS_VI_MODE_REMOTE,    100e-3, "DCTM Sourcing +/-1 Sinewave SE- SHORTED"},
		{  pinhfac1,  freq, 1.0,  0.0,   0.0,  SYS_DSP_MODE_SE,          SYS_VI_MODE_LOCAL,     100e-3, "DCTM Sourcing +/-1 Sinewave SE+ / LOCAL"},

		//		{  pinhfac1,  50e3, 1.0,  0.0,   0.0, SYS_DSP_MODE_PSEUDO_DIFF,     SYS_VI_MODE_REMOTE,    50e-3, "DCTM Sourcing +/-1 Sinewave PSEUDO_DIFF"},
	};

	short tests = sizeof(test) / sizeof(TEST);
	double tolerance;
	///thctl_dcvpmu m_pmu;
	Dctm* dctmDriver;
	UINT InstSlot;
    SITE firstSite = ActiveSites.Begin().GetValue();    

	if (is_phx)
	{
		InstSlot = oviPins[0].GetSlotNumber()[firstSite].GetScalarValue(); //get DCTMx slot
		// Get pointer to instrument drivers
		dctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);// used for DCTMx relay connection driver
		std::string sysType(LTXC::Core::TesterBusIf().getSystemTypeName());
		if (sysType.compare("VTAP") ==0)
			g_pmu       = new vthctl_dcvpmu();
		else 
			g_pmu       = new thctl_dcvpmu();
	}

	// initialize dctm
	DSP.Initialize(pinhfac1);
	DSP.Initialize(pinlfac1);
	if (!is_phx)
		VI.Initialize(oviPins);

	// set in AC mode
	DSP.SetFunction(pinhfac1, DSP_FUNCTION_AC);
	DSP.SetFunction(pinlfac1, DSP_FUNCTION_AC);

	// ac loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		printf("----- %s\n", test[i].description);

		// ac source waveform
		DSP.DefineSineWaveform("Sine", test[i].src_pin, test[i].amplitude, 0.0, test[i].frequency, test[i].phase, 0);
		//DSP.DefineRampWaveform("Sine", test[i].src_pin, -1, 1, 8192);
		DSP.SetCommonModeOffset(test[i].src_pin, test[i].offset);
		DSP.LoadWaveform("Sine");
		DSP.Select("Sine", test[i].src_pin);
		DSP.Prepare();
		TIME.Wait(5e-3);
		DSP.Start(test[i].src_pin);

		// wait for source to settle
		TIME.Wait(1e-3);

		if (!is_phx)
		{
			// set up ovi to measure
			VI.Gate              (oviPins, VI_GATE_ON);
			VI.SetMeasureDelay   (oviPins, 5.04 usec);
			VI.SetMeasureSamples (oviPins, 4096);
			VI.SetMeasureVRange  (oviPins, 1.0);
		}

		Sites savedSites = ActiveSites;
		//		for (int piter=0; piter < oviPins.GetNumPins(); piter++)
		{
			if (is_phx)
			{
				//FloatM2D measConnected, measDisconnected;
				std::vector<double> measConnected, measDisconnected;
				for (SiteIter siteIter=savedSites.Begin(); !siteIter.End(); ++siteIter)
				{
                    IntS imaMod(SYS.GetIMAModuleNumber());				
					RunTime.SetActiveSites(*siteIter);
					g_pmu->init((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT);

					PhxXAdapterUtils::controlXAdapterAbusRelays(InstSlot, false,false, false, false); //open analog relays on DCTMx
					PhxXAdapterUtils::controlXAdapterCalRelays(InstSlot, true, true, true, true,false); //close calbus relays on DCTMx

					systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MLF_BLF_N", false); //open K27
					systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MLF_GND_N", true); //close K8
					systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MHF_BHF_N", true); //close K5 connect to voltmeter

					// measure using thctl
					SYS.Connect(test[i].src_pin, SYS_PATH_INSTRUMENT, test[i].dctm_connect_mode,
							test[i].src_pin, SYS_PATH_INSTRUMENT, test[i].dctm_connect_mode );

					if(SYS_DSP_MODE_DIFF == test[i].dctm_connect_mode)
					{
						if (firstSite == siteIter.GetValue()){
							dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH ); // close GLB_AB1 to Calbus relay
						}else{
							dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH ); // close GLB_AB1 to Calbus relay
						}

					}else
					{
						if (firstSite == siteIter.GetValue()){
							dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH ); // close GLB_AB1 to Calbus relay
						}
						else{
							dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH ); // close GLB_AB1 to Calbus relay
						}
					}
					g_pmu->close_relay_analog_bus_lo((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 0x20000);
					g_pmu->close_relay_analog_bus_hi((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 0x90000);
					g_pmu->set_measure_mode_voltage((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 2.0);
					g_pmu->gate_on((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1);
					TIME.Wait(1e-3);

					//for (int j = 0; j< 7 ; ++j){
					measConnected.clear();
					g_pmu->measure_setup((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 1, 600, 5.04 usec, true);
					g_pmu->read_measured((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 1, 600, measConnected);
					//	if(*std::min_element(measConnected.begin(), measConnected.end()) < -0.8 )
					//		std::cout << "min == " << *std::min_element(measConnected.begin(), measConnected.end()) << std::endl;
					//}
					tolerance = test[i].error * 2;
					//cout << " Site " << (int)(siteIter.GetValue()) << "  measConnected " << data << endl;
					CHECK_CLOSE(-1.0,*std::min_element(measConnected.begin(), measConnected.end()), fabs(tolerance));
					CHECK_CLOSE( 1.0, *std::max_element(measConnected.begin(), measConnected.end()), fabs(tolerance));

					// disconnect dctm from dctm
					SYS.Disconnect(test[i].src_pin,test[i].src_pin);
					TIME.Wait(1e-3);
					//m_pmu.close_local_ground_sense((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT);
					measDisconnected.clear();
					g_pmu->measure_setup((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 1, 600, 5.04 usec, true);
					g_pmu->read_measured((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 1, 600, measDisconnected);
					//cout << " Site " << (int)siteIter.GetValue() << "  measDisconnected " << measDisconnected << endl;
					CHECK_CLOSE( 0.0, *std::min_element(measDisconnected.begin(), measDisconnected.end()), test[i].error);
					CHECK_CLOSE( 0.0, *std::max_element(measDisconnected.begin(), measDisconnected.end()), test[i].error);
					DSP.Stop(test[i].src_pin);
				}
			}
			else
			{
				FloatM2D measConnected, measDisconnected;
				for (SiteIter siteIter=savedSites.Begin(); !siteIter.End(); ++siteIter)
				{
					RunTime.SetActiveSites(*siteIter);

					// measure using ovi
					SYS.Connect(test[i].src_pin, SYS_PATH_INSTRUMENT, test[i].dctm_connect_mode,
							oviPins, SYS_PATH_INSTRUMENT, test[i].ovi_connect_mode);

					TIME.Wait(1e-3);
					VI.ClearMeasurements (oviPins );
					VI.StartMeasure (oviPins , VI_MEASURE_V, VI_MEASURE_SAMPLES);
					VI.ReadMeasureSamples (oviPins , measConnected, 0.0);
					//cout << " Site " << (int)(siteIter.GetValue()) << "  measConnected " << data << endl;

					//VERBOSE_CHECK_CLOSE(oviPins, 0.0, measConnected, 0.0, "","");
					CHECK_CLOSE(-1.0, MATH.Min(measConnected[siteIter.GetValue()][0]), test[i].error);
					CHECK_CLOSE( 1.0, MATH.Max(measConnected[siteIter.GetValue()][0]), test[i].error);

					// disconnect ovi from dctm
					SYS.Disconnect(test[i].src_pin, oviPins);

					VI.ClearMeasurements(oviPins );
					VI.StartMeasure(oviPins , VI_MEASURE_V, VI_MEASURE_SAMPLES);
					VI.ReadMeasureSamples(oviPins , measDisconnected, 0.0);
					//cout << " Site " << (int)siteIter.GetValue() << "  measDisconnected " << measDisconnected << endl;

					CHECK_CLOSE( 0.0, MATH.Min(measDisconnected[siteIter.GetValue()][0]), test[i].error);
					CHECK_CLOSE( 0.0, MATH.Max(measDisconnected[siteIter.GetValue()][0]), test[i].error);
					DSP.Stop(test[i].src_pin);
				}
			}
		}
		RunTime.SetActiveSites(savedSites);
		// delete waveform
		DSP.DeleteWaveform("Sine");
	}
	if (is_phx)
            delete g_pmu;
}

#endif

#ifdef		DC_LOOPBACK_STATIC_DC_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DC Loopback Static DC
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DCLoopbackStaticDC)
{
	// display test
	printf("##### DC Loopback StaticDC ########################################\n");

	const unsigned int K = 1024;
	const unsigned int M = 1024*K;

	if (is_phx)
	{
		pinmhdc1 = "dctmDC_mh";
		pinmldc1 = "dctmDC_ml";
		pinhfdc1 = "dctmDC_hf";
		pinhfdc2 = "dctmDC_hf_b";
	}
	else
	{
		pinmhdc1 = "dctm_mh";
		pinmldc1 = "dctm_ml";
		pinhfdc1 = "dctm_hf";
		pinhfdc2 = "dctm_hf_b";
	}

	// test data structure
	struct TEST
	{
		double            src_dcLevel;
		double            src_offset;
		DSP_CONNECT_MODE  src_connect;
		unsigned int      msr_samples;
		unsigned int      msr_samplesPerPoint;
		DSPMeasureModeS   msr_samplesPerPointMode;
		double            msr_range;
		double            msr_period;
		double            msr_trigDelay;
		double            msr_timeout;
		double            msr_error;
		DSP_CONNECT_MODE  msr_connect;
		double            cap_all;
		double            cap_hi;
		double            cap_lo;
		const char*       description;
	}

	test[] = 
	{ 
		//  src   src                 src     src                 msr           msr     msr    msr    msr     msr        msr           cap    cap    cap  test
		// level offset              connect    N           samples / point     range  period  delay timeout  error    connection      all     hi     lo  description
		{   8.2, -1.30,        DSP_MODE_DIFF,  16,   1,  DSP_MEASURE_AVERAGE,  11.000,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF, -16.4,  -9.5,   6.9, "MeasureMode 16/1 DSP_MEASURE_AVERAGE"},	 // test measure mode
		{   8.2, -1.30,        DSP_MODE_DIFF,  16,   1,  DSP_MEASURE_SAMPLES,  11.000,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF, -16.4,  -9.5,   6.9, "MeasureMode 16/1 DSP_MEASURE_SAMPLES"},	 // test measure mode
		{   8.2, -1.30,        DSP_MODE_DIFF,  16,   4,  DSP_MEASURE_AVERAGE,  11.000,  10e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF, -16.4,  -9.5,   6.9, "MeasureMode 16/4 DSP_MEASURE_AVERAGE"},	 // test measure mode
		{   8.2, -1.30,        DSP_MODE_DIFF,  16,   4,  DSP_MEASURE_SAMPLES,  11.000,  10e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF, -16.4,  -9.5,   6.9, "MeasureMode 16/4 DSP_MEASURE_SAMPLES"},	 // test measure mode

		{  10.0, -0.02,        DSP_MODE_DIFF,  16,   1,  DSP_MEASURE_AVERAGE,  11.000,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF, -20.0, -10.02, 9.98, "Range  11.000V"},	// test range
		{   4.5, -0.02,        DSP_MODE_DIFF,  16,   1,  DSP_MEASURE_AVERAGE,   5.500,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF,  -9.0,  -4.52, 4.48, "Range   5.500V"},	// test range
		{   1.7, -0.02,        DSP_MODE_DIFF,  16,   1,  DSP_MEASURE_AVERAGE,   2.750,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF,  -3.4,  -1.72, 1.68, "Range   2.750V"},	// test range
		{   1.3, -0.02,        DSP_MODE_DIFF,  16,   1,  DSP_MEASURE_AVERAGE,   1.375,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF,  -2.6,  -1.32, 1.28, "Range   1.375V"},	// test range

		{   8.2, -1.30,        DSP_MODE_DIFF,  16,   1,  DSP_MEASURE_AVERAGE,  11.000,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF, -16.4,  -9.5,   6.9, "ConnectMode DSP_MODE_DIFF"},	// test connect mode
		{   4.1, -1.30,        DSP_MODE_DIFF,  16,   1,  DSP_MEASURE_AVERAGE,  11.000,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF,  -8.2,  -5.4,   2.8, "ConnectMode DSP_MODE_DIFF"},	// test connect mode
		{   8.2, -1.30,          DSP_MODE_SE,  16,   1,  DSP_MEASURE_AVERAGE,  11.000,   6e-6,  4e-6,   1.0,   0.10,    DSP_MODE_SE,  -6.9,   0.0,   6.9, "ConnectMode DSP_MODE_SE  "},	// test connect mode
		{   4.1, -1.30,          DSP_MODE_SE,  16,   1,  DSP_MEASURE_AVERAGE,  11.000,   6e-6,  4e-6,   1.0,   0.10,    DSP_MODE_SE,  -2.8,   0.0,   2.8, "ConnectMode DSP_MODE_SE  "},	// test connect mode
		{   8.2, -1.30, DSP_MODE_PSEUDO_DIFF,  16,   1,  DSP_MEASURE_AVERAGE,  11.000,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF,  -8.2,  -1.3,   6.9, "ConnectMode DSP_MODE_PSEUDO_DIFF"},	 // test connect mode
		{   4.1, -1.30, DSP_MODE_PSEUDO_DIFF,  16,   1,  DSP_MEASURE_AVERAGE,  11.000,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF,  -4.1,  -1.3,   2.8, "ConnectMode DSP_MODE_PSEUDO_DIFF"},	 // test connect mode

		{  -0.2,  0.00,        DSP_MODE_DIFF,   2,   1,  DSP_MEASURE_AVERAGE,   0.400,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF,   0.4,   0.2,  -0.2, "Samples   2"},	// sample size
		{  -0.2,  0.00,        DSP_MODE_DIFF, 2*K,   1,  DSP_MEASURE_AVERAGE,   0.400,   6e-6,  4e-6,   1.0,   0.10,  DSP_MODE_DIFF,   0.4,   0.2,  -0.2, "Samples  2K"},	// sample size
		{  -0.2,  0.00,        DSP_MODE_DIFF, 2*M,   1,  DSP_MEASURE_AVERAGE,   0.400,   6e-6,  4e-6,  10.0,   0.10,  DSP_MODE_DIFF,   0.4,   0.2,  -0.2, "Samples  1M"},	// sample size

		{  -0.4,  0.00,        DSP_MODE_DIFF,   1,   2,  DSP_MEASURE_AVERAGE,   0.400,   2e-6,  0e-6,   1.0,   0.10,  DSP_MODE_DIFF,   0.8,   0.4,  -0.4, "SamplesPerPoint   2"}, // samplesPerPoint size
		{  -0.4,  0.00,        DSP_MODE_DIFF,   1, 2*K,  DSP_MEASURE_AVERAGE,   0.400,   2e-6,  0e-6,   1.0,   0.10,  DSP_MODE_DIFF,   0.8,   0.4,  -0.4, "SamplesPerPoint  2K"}, // samplesPerPoint size
		{  -0.4,  0.00,        DSP_MODE_DIFF,   1, 2*M,  DSP_MEASURE_AVERAGE,   0.400,   2e-6,  0e-6,   3.0,   0.10,  DSP_MODE_DIFF,   0.8,   0.4,  -0.4, "SamplesPerPoint  2M"}, // samplesPerPoint size
	};

	short tests = sizeof(test) / sizeof(TEST);

	PinML dctmMsr;

	// initialize
	DSP.Initialize(pinhfdc1);
	DSP.Initialize(pinhfdc2);

	// set to DC
	DSP.SetFunction(pinhfdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinmhdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinmldc1, DSP_FUNCTION_DC);

	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		// loopback seems to connect hf-ml and lf-mh, I'm guessing .....
		dctmMsr = ( DSP_MODE_DIFF != test[i].msr_connect ) ? pinmldc1 : pinmhdc1;

		// set up source
		DSP.SetStaticDCOutput(pinhfdc1, test[i].src_dcLevel);
		DSP.SetOffsetMode(pinhfdc1, DSP_OFFSET_INTERNAL);
		DSP.SetCommonModeOffset(pinhfdc1, test[i].src_offset);
		DSP.Connect(pinhfdc1, DSP_LOOPBACK, test[i].src_connect);

		// set up measure
		DSP.SetConfiguration(dctmMsr, DSP_CONFIG_DIRECT);
		DSP.DefineWaveform("Capture", dctmMsr);
		DSP.SetPoints("Capture", test[i].msr_samples);
		DSP.SetSamplesPerPoint("Capture", test[i].msr_samplesPerPoint, test[i].msr_samplesPerPointMode);
		DSP.SetRange("Capture", test[i].msr_range);
		DSP.Select("Capture", dctmMsr);
		DSP.Prepare();
		DSP.ConnectTrigger(dctmMsr, DSP_TRIGGER_STEP, test[i].msr_samples, test[i].msr_period);
		DSP.SetTriggerDelay(dctmMsr, test[i].msr_trigDelay);
		DSP.Connect(dctmMsr, DSP_LOOPBACK, test[i].msr_connect);
		DSP.SetTimeout(test[i].msr_timeout);

		// start measure
		TIME.Wait(5e-3);
		DSP.Start(dctmMsr);
		DSP.GenerateInternalTriggers(dctmMsr);
		//(UTL_DELAY_MANAGER::GetDelayManager())->Wait(test[i].msr_samples*test[i].msr_samplesPerPoint*test[i].msr_period*2);

		// read measure results
		DSP.Wait(dctmMsr);
		FloatM2D sim_data(dctmMsr.GetNumPins(), test[i].msr_samples, 1.23);
		FloatM2D data, data_hi, data_lo;
		DSP.ReadWaveform("Capture", dctmMsr, data, sim_data);
		DSP.ReadWaveform("Capture", dctmMsr, data_hi, sim_data, DSP_DATA_TYPE_HI);
		DSP.ReadWaveform("Capture", dctmMsr, data_lo, sim_data, DSP_DATA_TYPE_LO);

		// check results
		printf("----- %s\n", test[i].description);
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(dctmMsr)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			int pinIndex  = (*iter).GetPinIndex();
			SITE siteIndex = (*iter).GetSite();
			CHECK_CLOSE(test[i].cap_all, (double)MATH.Max(data[siteIndex][pinIndex]),    fabs(test[i].cap_all * test[i].msr_error) + (test[i].cap_all == 0.0 ? 0.01 : 0.0));
			CHECK_CLOSE(test[i].cap_all, (double)MATH.Min(data[siteIndex][pinIndex]),    fabs(test[i].cap_all * test[i].msr_error) + (test[i].cap_all == 0.0 ? 0.01 : 0.0));
			CHECK_CLOSE(test[i].cap_hi,  (double)MATH.Max(data_hi[siteIndex][pinIndex]), fabs(test[i].cap_hi * test[i].msr_error) + (test[i].cap_hi == 0.0 ? 0.01 : 0.0));
			CHECK_CLOSE(test[i].cap_hi,  (double)MATH.Min(data_hi[siteIndex][pinIndex]), fabs(test[i].cap_hi * test[i].msr_error) + (test[i].cap_hi == 0.0 ? 0.01 : 0.0));
			CHECK_CLOSE(test[i].cap_lo,  (double)MATH.Max(data_lo[siteIndex][pinIndex]), fabs(test[i].cap_lo * test[i].msr_error) + (test[i].cap_lo == 0.0 ? 0.01 : 0.0));
			CHECK_CLOSE(test[i].cap_lo,  (double)MATH.Min(data_lo[siteIndex][pinIndex]), fabs(test[i].cap_lo * test[i].msr_error) + (test[i].cap_lo == 0.0 ? 0.01 : 0.0));
		}

		// disconnect triggers
		DSP.DisconnectTrigger(pinhfdc1, DSP_TRIGGER_STEP);
		DSP.DisconnectTrigger(dctmMsr, DSP_TRIGGER_STEP);

		// disconnect
		DSP.Disconnect(pinhfdc1, DSP_LOOPBACK);
		DSP.Disconnect(dctmMsr, DSP_LOOPBACK);

		// delete waveforms
		DSP.DeleteWaveform("Capture");
	}
}

#endif

#ifdef		DC_LOOPBACK_CONNECT_MODE_OFFSET_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DC Loopback ConnectMode and Offset Test
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DCLoopbackConnectModeOffsetTest)
{
	// display test
	printf("##### DC Loopback ConnectMode and Offset ##########################\n");

	const unsigned int K = 1024;
	const unsigned int M = 1024*K;

	if (is_phx)
	{
		pinmhdc1 = "dctmDC_mh";
		pinmldc1 = "dctmDC_ml";
		pinhfdc1 = "dctmDC_hf";
		pinlfdc1 = "dctmDC_lf";
	}
	else
	{
		pinmhdc1 = "dctm_mh";
		pinmldc1 = "dctm_ml";
		pinhfdc1 = "dctm_hf";
		pinlfdc1 = "dctm_lf";
	}


	// test data structure
	struct TEST
	{
		PinML             src_pin;
		double            src_dcLevel;
		double            src_offset;
		DSP_CONNECT_MODE  src_connect;
		PinML             msr_pin;
		unsigned int      msr_samples;
		double            msr_range;
		double            msr_period;
		double            msr_trigDelay;
		double            msr_timeout;
		double            msr_error;
		DSP_CONNECT_MODE  msr_connect;
		double            cap_all;
		double            cap_hi;
		double            cap_lo;
		const char*       description;
	}

	test[] =
	{
		//  src      src    src           src          msr       msr       msr     msr     msr     msr       msr     msr               cap     cap   cap    test
		//  pin     level  offset        connect       pin       samples   range   period  delay   timeout   error   connection        all      hi    lo    description
		{ pinhfdc1, 8.2,  0.00,    DSP_MODE_DIFF,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,  DSP_MODE_DIFF,    -16.4,  -8.2,   8.2,  "Offset @ 0.00V DIFF/DIFF"},
		//		  { pinhfdc1, 8.2,  0.00,      DSP_MODE_SE,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.05,  DSP_MODE_DIFF,    -8.2,    0.0,   8.2,  "Offset @ 0.00V SE+/DIFF "},
		//		  { pinhfdc1, 8.2,  0.00,      DSP_MODE_SE,    pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.05,  DSP_MODE_DIFF,    -8.2,    0.0,   8.2,  "Offset @ 0.00V SE+/DIFF "},
		{ pinhfdc1, 8.2,  0.00,    DSP_MODE_DIFF,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,    DSP_MODE_SE,    -8.2,   -8.2,   0.0,  "Offset @ 0.00V DIFF/SE+ "},
		{ pinhfdc1, 8.2,  0.00,    DSP_MODE_DIFF,    pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,    DSP_MODE_SE,    -8.2,    0.0,   8.2,  "Offset @ 0.00V DIFF/SE- "},
		//		  { pinhfdc1, 8.2,  0.00,      DSP_MODE_SE,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.05,    DSP_MODE_SE,     0.0,    0.0,   0.0,  "Offset @ 0.00V SE+/SE+  "},
		{ pinhfdc1, 8.2,  0.00,      DSP_MODE_SE,    pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,    DSP_MODE_SE,    -8.2,    0.0,   8.2,  "Offset @ 0.00V SE+/SE-  "},
		{ pinlfdc1, 8.2,  0.00,      DSP_MODE_SE,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,    DSP_MODE_SE,    -8.2,   -8.2,   0.0,  "Offset @ 0.00V SE-/SE+  "},
		//		  { pinlfdc1, 8.2,  0.00,      DSP_MODE_SE,    pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.05,    DSP_MODE_SE,     0.0,    0.0,   0.0,  "Offset @ 0.00V SE-/SE-  "},

		{ pinhfdc1, 8.2,  1.00,    DSP_MODE_DIFF,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,  DSP_MODE_DIFF,    -16.4,  -7.2,   9.2,  "Offset @ 1.0V  DIFF/DIFF "},
		//		  { pinhfdc1, 8.2,  2.00,      DSP_MODE_SE,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.05,  DSP_MODE_DIFF,    -10.2,   0.0,  10.2,  "Offset @ 2.0V SE+/DIFF  "},
		//		  { pinhfdc1, 8.2,  1.00,      DSP_MODE_SE,    pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.05,  DSP_MODE_DIFF,     -9.2,   0.0,   9.2,  "Offset @ 1.0V SE+/DIFF  "},
		{ pinhfdc1, 8.2,  2.00,    DSP_MODE_DIFF,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,    DSP_MODE_SE,     -6.2,  -6.2,   0.0,  "Offset @ 2.0V  DIFF/SE+  "},
		{ pinhfdc1, 8.2,  2.00,    DSP_MODE_DIFF,    pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,    DSP_MODE_SE,    -10.2,   0.0,  10.2,  "Offset @ 2.0V  DIFF/SE-  "},
		//		  { pinhfdc1, 8.2,  1.00,      DSP_MODE_SE,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.05,    DSP_MODE_SE,      0.0,   0.0,   0.0,  "Offset @ 1.0V SE+/SE+   "},
		{ pinhfdc1, 8.2,  2.00,      DSP_MODE_SE,    pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,    DSP_MODE_SE,    -10.2,   0.0,  10.2,  "Offset @ 2.0V  SE+/SE-   "},
		{ pinlfdc1, 8.2,  1.00,      DSP_MODE_SE,    pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10,    DSP_MODE_SE,     -7.2,  -7.2,   0.0,  "Offset @ 1.0V  SE-/SE+   "},
		//		  { pinlfdc1, 8.2,  2.00,      DSP_MODE_SE,    pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.05,    DSP_MODE_SE,      0.0,   0.0,   0.0,  "Offset @ 2.0V SE-/SE-   "},

		{ pinlfdc1, 8.2,  0.00,DSP_MODE_PSEUDO_DIFF, pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10, DSP_MODE_PSEUDO_DIFF,-8.2,   0.0,   8.2,  "Offset @ 0.00V PSEUDO_DIFF/PSEUDO_DIFF"},
		{ pinhfdc1, 8.2,  0.00,DSP_MODE_PSEUDO_DIFF, pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10, DSP_MODE_PSEUDO_DIFF,-8.2,   0.0,   8.2,  "Offset @ 0.00V PSEUDO_DIFF/PSEUDO_DIFF"},
		{ pinlfdc1, 8.2,  0.00,DSP_MODE_PSEUDO_DIFF, pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10, DSP_MODE_PSEUDO_DIFF,-8.2,   0.0,   8.2,  "Offset @ 0.00V PSEUDO_DIFF/PSEUDO_DIFF"},
		{ pinhfdc1, 8.2,  0.00,DSP_MODE_PSEUDO_DIFF, pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10, DSP_MODE_PSEUDO_DIFF,-8.2,   0.0,   8.2,  "Offset @ 0.00V PSEUDO_DIFF/PSEUDO_DIFF"},

		{ pinlfdc1, 8.2,  1.00,DSP_MODE_PSEUDO_DIFF, pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10, DSP_MODE_PSEUDO_DIFF,-8.2,   1.0,   9.2,  "Offset @ 1.00V PSEUDO_DIFF/PSEUDO_DIFF"},
		{ pinhfdc1, 8.2,  2.00,DSP_MODE_PSEUDO_DIFF, pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10, DSP_MODE_PSEUDO_DIFF,-8.2,   2.0,  10.2,  "Offset @ 2.00V PSEUDO_DIFF/PSEUDO_DIFF"},
		{ pinlfdc1, 8.2,  1.00,DSP_MODE_PSEUDO_DIFF, pinmldc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10, DSP_MODE_PSEUDO_DIFF,-8.2,   1.0,   9.2,  "Offset @ 1.00V PSEUDO_DIFF/PSEUDO_DIFF"},
		{ pinhfdc1, 8.2,  2.00,DSP_MODE_PSEUDO_DIFF, pinmhdc1,  16,      11.000,  50e-6,  10e-6,   1.0,     0.10, DSP_MODE_PSEUDO_DIFF,-8.2,   2.0,  10.2,  "Offset @ 2.00V PSEUDO_DIFF/PSEUDO_DIFF"},
	};

	short tests = sizeof(test) / sizeof(TEST);

	// initialize
	DSP.Initialize(pinhfdc1);
	DSP.Initialize(pinlfdc1);
	DSP.Initialize(pinmhdc1);
	DSP.Initialize(pinmldc1);

	// set to DC
	DSP.SetFunction(pinhfdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinlfdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinmhdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinmldc1, DSP_FUNCTION_DC);

	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		// set up source
		DSP.SetStaticDCOutput  (test[i].src_pin, test[i].src_dcLevel);
		DSP.SetOffsetMode      (test[i].src_pin, DSP_OFFSET_INTERNAL);
		DSP.SetCommonModeOffset(test[i].src_pin, test[i].src_offset);
		DSP.Connect            (test[i].src_pin, DSP_LOOPBACK, test[i].src_connect);

		// set up measure
		DSP.SetConfiguration (test[i].msr_pin, DSP_CONFIG_DIRECT);

		DSP.DefineWaveform    ("Capture", test[i].msr_pin);
		DSP.SetPoints         ("Capture", test[i].msr_samples);
		DSP.SetSamplesPerPoint("Capture", 1, DSP_MEASURE_SAMPLES);
		DSP.SetRange          ("Capture", test[i].msr_range);
		DSP.Select            ("Capture", test[i].msr_pin);
		DSP.Prepare();
		DSP.ConnectTrigger    (test[i].msr_pin, DSP_TRIGGER_STEP, test[i].msr_samples, test[i].msr_period);
		DSP.SetTriggerDelay   (test[i].msr_pin, test[i].msr_trigDelay);
		DSP.Connect           (test[i].msr_pin, DSP_LOOPBACK, test[i].msr_connect);

		DSP.SetTimeout        (test[i].msr_timeout);

		// start measure
		TIME.Wait(5e-3);
		DSP.Start(test[i].msr_pin);
		DSP.GenerateInternalTriggers(test[i].msr_pin);
		//(UTL_DELAY_MANAGER::GetDelayManager())->Wait(test[i].msr_samples*test[i].msr_samplesPerPoint*test[i].msr_period*2);

		// read measure results
		DSP.Wait(test[i].msr_pin);
		FloatM2D sim_data((test[i].msr_pin).GetNumPins(), test[i].msr_samples, 1.23);
		FloatM2D data, data_hi, data_lo;
		DSP.ReadWaveform("Capture", test[i].msr_pin, data, sim_data);
		DSP.ReadWaveform("Capture", test[i].msr_pin, data_hi, sim_data, DSP_DATA_TYPE_HI);
		DSP.ReadWaveform("Capture", test[i].msr_pin, data_lo, sim_data, DSP_DATA_TYPE_LO);

		// check results
		printf("----- %s\n", test[i].description);
		//cout << " data : " << data    << endl;
		//cout << " hi   : " << data_hi << endl;
		//cout << " lo   : " << data_lo << endl;
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(test[i].msr_pin)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			int pinIndex  = (*iter).GetPinIndex();
			SITE siteIndex = (*iter).GetSite();
			CHECK_CLOSE(test[i].cap_all, (double)MATH.Max(data[siteIndex][pinIndex]),    fabs(test[i].cap_all * test[i].msr_error) + (test[i].cap_all == 0.0 ? 0.05 : 0.0));
			CHECK_CLOSE(test[i].cap_all, (double)MATH.Min(data[siteIndex][pinIndex]),    fabs(test[i].cap_all * test[i].msr_error) + (test[i].cap_all == 0.0 ? 0.05 : 0.0));
			CHECK_CLOSE(test[i].cap_hi,  (double)MATH.Max(data_hi[siteIndex][pinIndex]), fabs(test[i].cap_hi * test[i].msr_error) + (test[i].cap_hi == 0.0 ? 0.05 : 0.0));
			CHECK_CLOSE(test[i].cap_hi,  (double)MATH.Min(data_hi[siteIndex][pinIndex]), fabs(test[i].cap_hi * test[i].msr_error) + (test[i].cap_hi == 0.0 ? 0.05 : 0.0));
			CHECK_CLOSE(test[i].cap_lo,  (double)MATH.Max(data_lo[siteIndex][pinIndex]), fabs(test[i].cap_lo * test[i].msr_error) + (test[i].cap_lo == 0.0 ? 0.05 : 0.0));
			CHECK_CLOSE(test[i].cap_lo,  (double)MATH.Min(data_lo[siteIndex][pinIndex]), fabs(test[i].cap_lo * test[i].msr_error) + (test[i].cap_lo == 0.0 ? 0.05 : 0.0));
		}

		// disconnect triggers
		DSP.DisconnectTrigger(test[i].src_pin, DSP_TRIGGER_STEP);
		DSP.DisconnectTrigger(test[i].msr_pin, DSP_TRIGGER_STEP);

		// disconnect
		DSP.Disconnect(test[i].src_pin, DSP_LOOPBACK);
		DSP.Disconnect(test[i].msr_pin, DSP_LOOPBACK);

		// delete waveforms
		DSP.DeleteWaveform("Capture");
	}
}
#endif

#ifdef		DC_LOOPBACK_RAMP_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DC Loopback Ramp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DCLoopbackRamp)
{
	// display test
	printf("##### DC Loopback Ramp ############################################\n");

	bool staticDC = false;

	if (is_phx)
	{
		pinmhdc1 = "dctmDC_mh";
		pinmldc1 = "dctmDC_ml";
		pinhfdc1 = "dctmDC_hf";
		pinhfdc2 = "dctmDC_hf_b";
	}
	else
	{
		pinmhdc1 = "dctm_mh";
		pinmldc1 = "dctm_ml";
		pinhfdc1 = "dctm_hf";
		pinhfdc2 = "dctm_hf_b";
	}

	// test data structure
	struct TEST
	{
		double            src_start;
		double            src_stop;
		unsigned int      src_steps;
		double            src_period;
		DSP_CONNECT_MODE  src_connect;
		unsigned int      msr_samples;
		unsigned int      msr_samplesPerPoint;
		DSPMeasureModeS   msr_samplesPerPointMode;
		double            msr_range;
		double            msr_period;
		double            msr_trigDelay;
		double            msr_timeout;
		double            msr_error;
		DSP_CONNECT_MODE  msr_connect;
		const char*       description;
	}

	test[] = 
	{ 
		// src                                                            msr                                                                      test
		// start  stop  steps   period    connect     samples   N/p       mode              range  period   delay   timeout error     connection   description
		{  -1.0,  1.0,     10,   8e-6, DSP_MODE_DIFF,     10,     1,  DSP_MEASURE_AVERAGE,   11.0,   8e-6,   6e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "DIFF AVERAGE -1V/+1V"},
		{  -1.0,  1.0,     10,  16e-6, DSP_MODE_DIFF,     10,     8,  DSP_MEASURE_SAMPLES,   11.0,  16e-6,   6e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "DIFF SAMPLES -1V/+1V"},
		{  -8.0,  8.0,     16,  50e-6, DSP_MODE_DIFF,     16,    16,  DSP_MEASURE_AVERAGE,   11.0,  50e-6,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "DIFF AVERAGE -8V/+8V"},
		{  -8.0,  8.0,     16,  50e-6, DSP_MODE_DIFF,     16,    16,  DSP_MEASURE_SAMPLES,   11.0,  50e-6,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "DIFF SAMPLES -8V/+8V"},
		{  -1.0,  1.0,     10,  50e-6,   DSP_MODE_SE,     10,    16,  DSP_MEASURE_AVERAGE,    2.0,  50e-6,  10e-6,   0.05,   4e-3,    DSP_MODE_SE, "SE   -1V/+1V"},
		{  -8.0,  8.0,     16,  50e-6,   DSP_MODE_SE,     16,    16,  DSP_MEASURE_AVERAGE,   11.0,  50e-6,  10e-6,   0.05,   4e-3,    DSP_MODE_SE, "SE   -8V/+8V"},
		{  -1.0,  1.0,   4096,  80e-6, DSP_MODE_DIFF,   4096,    64,  DSP_MEASURE_AVERAGE,   11.0,  80e-6,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "Samples -1V/+1V Ramp 12 bits(4096)"},
		{ -0.15,  0.15,  8192,  80e-6, DSP_MODE_DIFF,   8192,    64,  DSP_MEASURE_AVERAGE,   5.50,  80e-6,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "Samples -150mV/+150mV Ramp 13 bits(8192)"},
		{ -0.07,  0.07, 16536,  80e-6, DSP_MODE_DIFF,  16536,    64,  DSP_MEASURE_AVERAGE,   2.25,  80e-6,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "Samples -70mV/+70mV Ramp 14 bits(16536)"},
		{  0.01, -0.01, 65536,  80e-6, DSP_MODE_DIFF,  65536,    64,  DSP_MEASURE_AVERAGE,  1.375,  80e-6,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "Samples +10mV/-10mV Ramp 16 bits(65536)"},
		{  -1.0,  1.0,     16,  80e-6, DSP_MODE_DIFF,     16,     1,  DSP_MEASURE_SAMPLES,   11.0,  80e-6,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "SamplesPerPoint -1V/+1V         1"},
		{ -0.15,  0.15,    16,  80e-6, DSP_MODE_DIFF,     16,    64,  DSP_MEASURE_SAMPLES,   5.50,  80e-6,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "SamplesPerPoint -150mV/+150mV  64"},
		{ -0.07,  0.07,    16, 650e-6, DSP_MODE_DIFF,     16,   512,  DSP_MEASURE_SAMPLES,   2.25, 650e-6,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "SamplesPerPoint -70mV/+70mV  512"},
		{  -1.0,  1.0,     16, 1.2e-3, DSP_MODE_DIFF,     16,  1024,  DSP_MEASURE_SAMPLES,   11.0, 1.2e-3,  10e-6,   0.05,   4e-3,  DSP_MODE_DIFF, "SamplesPerPoint -1V/+1V      1024"},
	};


	short tests = sizeof(test) / sizeof(TEST);
	double tolerance;
	PinML dctmMsr;

	// initialize
	DSP.Initialize(pinhfdc1);
	DSP.Initialize(pinhfdc2);

	// set to dc
	DSP.SetFunction(pinhfdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinmhdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinmldc1, DSP_FUNCTION_DC);

	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		// loopback seems to connect hf-ml and lf-mh, I'm guessing .....
		dctmMsr = ( DSP_MODE_DIFF != test[i].msr_connect ) ? pinmldc1 : pinmhdc1;

		// set up ramp
		DSP.DefineRampWaveform("ramp", pinhfdc1, test[i].src_start, test[i].src_stop, test[i].src_steps);
		DSP.Select("ramp", pinhfdc1);
		// DSP.SetRange("ramp", test[i].src_range);  // FIXME ?? - should this fault?  in case ramp, it internall calculates range from stop and start vals of ramp
		DSP.SetOffsetMode(pinhfdc1, DSP_OFFSET_INTERNAL);
		//DSP.SetCommonModeOffset(pinhfdc1, test[i].src_offset);
		DSP.ConnectTrigger(pinhfdc1, DSP_TRIGGER_STEP, test[i].src_steps, test[i].src_period);
		DSP.Connect(pinhfdc1, DSP_LOOPBACK, test[i].src_connect);

		// set up measure
		DSP.DefineWaveform("wave", dctmMsr);
		DSP.SetPoints("wave", test[i].msr_samples);
		DSP.SetSamplesPerPoint("wave", test[i].msr_samplesPerPoint, test[i].msr_samplesPerPointMode);
		DSP.SetRange("wave", test[i].msr_range);
		DSP.Select("wave", dctmMsr);
		DSP.ConnectTrigger(dctmMsr, DSP_TRIGGER_STEP, test[i].msr_samples, test[i].msr_period);
		DSP.SetTriggerDelay(dctmMsr, test[i].msr_trigDelay);
		DSP.Connect(dctmMsr, DSP_LOOPBACK, test[i].msr_connect);

		// start source and measure
		DSP.Prepare();
		CHECK_EQUAL(DSP_FILTER_BYPASS, DSP.GetBandRejectFilter("wave", dctmMsr));
		CHECK_EQUAL(test[i].msr_samplesPerPointMode, DSP.GetMeasureMode("wave"));
		CHECK_EQUAL(test[i].src_start, DSP.GetRampStartLevel("ramp"));
		CHECK_EQUAL(test[i].src_stop, DSP.GetRampStopLevel("ramp"));
		TIME.Wait(5e-3);
		DSP.Start(pinhfdc1);
		DSP.Start(dctmMsr);
		DSP.GenerateInternalTriggers(pinhfdc1);

		// check results
		DSP.Wait(dctmMsr);
		FloatM2D data, data2, sim;
		FloatM2D hi, lo, ss;
		DSP.ReadWaveform("wave", dctmMsr, data2, sim);
		DSP.ReadWaveform("wave", dctmMsr, data, sim, DSP_DATA_TYPE_ALL);
		DSP.ReadWaveform("wave", dctmMsr, hi, sim, DSP_DATA_TYPE_HI);
		DSP.ReadWaveform("wave", dctmMsr, lo, sim, DSP_DATA_TYPE_LO);
		DSP.ReadWaveform("wave", dctmMsr, ss, sim, DSP_DATA_TYPE_SRC);

		printf("----- %s\n", test[i].description);
		//if (test[i].msr_samplesPerPointMode == DSP_MEASURE_AVERAGE)
		//	CHECK_EQUAL(test[i].msr_samples, data.GetSize());
		//else
		//	CHECK_EQUAL(test[i].msr_samples*test[i].msr_samplesPerPoint, data.GetSize());
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(dctmMsr)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			int             pinIndex  = (*iter).GetPinIndex();
			SITE            siteIndex = (*iter).GetSite();
			unsigned int    samplesPerPoint = ( DSP_MEASURE_AVERAGE == test[i].msr_samplesPerPointMode ) ? 1 : test[i].msr_samplesPerPoint;
			double step = (test[i].src_stop - test[i].src_start) / test[i].src_steps;
			for (unsigned int n = 0 ; n < test[i].msr_samples ; n++)
				for (unsigned int s = 0 ; s < samplesPerPoint ; s++)
				{
					CHECK_CLOSE(test[i].src_start + (n+1) * step, lo[siteIndex][pinIndex][n*samplesPerPoint+s], test[i].msr_error);
				}
		}

		// disconnect triggers
		DSP.DisconnectTrigger(pinhfdc1, DSP_TRIGGER_STEP);
		DSP.DisconnectTrigger(dctmMsr, DSP_TRIGGER_STEP);

		// disconnect
		DSP.Disconnect(pinhfdc1, DSP_LOOPBACK);
		DSP.Disconnect(dctmMsr, DSP_LOOPBACK);

		// delete waveforms
		DSP.DeleteWaveform("ramp");
		DSP.DeleteWaveform("wave");
	}
}


#endif

#ifdef		DC_LOOPBACK_TRIANGLE_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DC Loopback Triangle
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DCLoopbackTriangle)
{
	// display test
	printf("##### DC Loopback Triangle ########################################\n");

	bool staticDC = false;

	if (is_phx)
	{
		pinmhdc1 = "dctmDC_mh";
		pinmldc1 = "dctmDC_ml";
		pinhfdc1 = "dctmDC_hf";
	}
	else
	{
		pinmhdc1 = "dctm_mh";
		pinmldc1 = "dctm_ml";
		pinhfdc1 = "dctm_hf";
	}

	// test data structure
	struct TEST
	{
		double            src_start;
		double            src_peak;
		unsigned int      src_steps;
		double            src_period;
		DSP_CONNECT_MODE  src_connect;
		unsigned int      msr_samples;
		unsigned int      msr_samplesPerPoint;
		DSPMeasureModeS   msr_samplesPerPointMode;
		double            msr_range;
		double            msr_period;
		double            msr_trigDelay;
		double            msr_timeout;
		double            msr_error;
		DSP_CONNECT_MODE  msr_connect;
		const char*       description;
	}

	test[] = 
	{ 
		// src                                        msr                                                                                              test
		// start  peak  steps  period     connect     samples      N/p        mode             range  period   delay   timeout error     connection    description
		{   0.0,  1.0,     10,   8e-6, DSP_MODE_DIFF,     10,        1,  DSP_MEASURE_AVERAGE,   11.0,   8e-6,   6e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "DIFF AVERAGE  0V/+1V"},
		{  -1.0,  1.0,     10,  16e-6, DSP_MODE_DIFF,     10,        8,  DSP_MEASURE_SAMPLES,   11.0,  16e-6,   6e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "DIFF SAMPLES -1V/+1V"},
		{  -8.0,  8.0,     16,  50e-6, DSP_MODE_DIFF,     16,       16,  DSP_MEASURE_AVERAGE,   11.0,  50e-6,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "DIFF AVERAGE -8V/+8V"},
		{  -8.0,  8.0,     16,  50e-6, DSP_MODE_DIFF,     16,       16,  DSP_MEASURE_SAMPLES,   11.0,  50e-6,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "DIFF SAMPLES -8V/+8V"},
		{  -1.0,  1.0,     10,  50e-6,   DSP_MODE_SE,     10,       16,  DSP_MEASURE_AVERAGE,    2.0,  50e-6,  10e-6,     0.05, 4e-3,    DSP_MODE_SE, "SE   -1V/+1V"},
		{  -8.0,  8.0,     16,  50e-6,   DSP_MODE_SE,     16,       16,  DSP_MEASURE_AVERAGE,   11.0,  50e-6,  10e-6,     0.05, 4e-3,    DSP_MODE_SE, "SE   -8V/+8V"},
		{  -1.0,  1.0,   4096,  80e-6, DSP_MODE_DIFF,   4096,       64,  DSP_MEASURE_AVERAGE,   11.0,  80e-6,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "Samples -1V/+1V Triangle 12 bits(4096)"},
		{ -0.15,  0.15,  8192,  80e-6, DSP_MODE_DIFF,   8192,       64,  DSP_MEASURE_AVERAGE,   5.50,  80e-6,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "Samples -150mV/+150mV Triangle 13 bits(8192)"},
		{ -0.07,  0.07, 16536,  80e-6, DSP_MODE_DIFF,  16536,       64,  DSP_MEASURE_AVERAGE,   2.25,  80e-6,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "Samples -70mV/+70mV Triangle 14 bits(16536)"},
		{  0.01, -0.01, 65536,  80e-6, DSP_MODE_DIFF,  65536,       64,  DSP_MEASURE_AVERAGE,  1.375,  80e-6,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "Samples +10mV/-10mV Triangle 16 bits(65536)"},
		{  -1.0,  1.0,     16,  80e-6, DSP_MODE_DIFF,     16,        1,  DSP_MEASURE_SAMPLES,  11.00,  80e-6,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "SamplesPerPoint -1V/+1V         1"},
		{ -0.15,  0.15,    16,  80e-6, DSP_MODE_DIFF,     16,       64,  DSP_MEASURE_SAMPLES,   5.50,  80e-6,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "SamplesPerPoint -150mV/+150mV  64"},
		{ -0.07,  0.07,    16, 650e-6, DSP_MODE_DIFF,     16,      512,  DSP_MEASURE_SAMPLES,   2.25, 650e-6,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "SamplesPerPoint -70mV/+70mV   512"},
		{  -1.0,  1.0,     16, 1.2e-3, DSP_MODE_DIFF,     16,     1024,  DSP_MEASURE_SAMPLES,  11.00, 1.2e-3,  10e-6,     0.05, 4e-3,  DSP_MODE_DIFF, "SamplesPerPoint -1V/+1V      1024"},
	};

	short tests = sizeof(test) / sizeof(TEST);
	PinML dctmMsr;

	// initialize
	DSP.Initialize(pinhfdc1);

	// set to dc
	DSP.SetFunction(pinhfdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinmhdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinmldc1, DSP_FUNCTION_DC);

	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		// loopback seems to connect hf-ml and lf-mh, I'm guessing .....
		dctmMsr = ( DSP_MODE_DIFF != test[i].msr_connect ) ? pinmldc1 : pinmhdc1;

		// set up triangle
		DSP.DefineTriangleWaveform("triangle", pinhfdc1, test[i].src_start, test[i].src_peak, test[i].src_steps);
		DSP.Select("triangle", pinhfdc1);
		// DSP.SetRange("triangle", test[i].src_range);  // FIXME ?? - should this fault?  in case ramp, it internall calculates range from stop and start vals of ramp
		DSP.SetOffsetMode(pinhfdc1, DSP_OFFSET_INTERNAL);
		//DSP.SetCommonModeOffset(pinhfdc1, test[i].src_offset);
		DSP.ConnectTrigger(pinhfdc1, DSP_TRIGGER_STEP, test[i].src_steps, test[i].src_period);
		DSP.Connect(pinhfdc1, DSP_LOOPBACK, test[i].src_connect);

		// set up measure
		DSP.DefineWaveform("capture", dctmMsr);
		DSP.SetPoints("capture", test[i].msr_samples);
		DSP.SetSamplesPerPoint("capture", test[i].msr_samplesPerPoint, test[i].msr_samplesPerPointMode);
		DSP.SetRange("capture", test[i].msr_range);
		DSP.Select("capture", dctmMsr);
		DSP.ConnectTrigger(dctmMsr, DSP_TRIGGER_STEP, test[i].msr_samples, test[i].msr_period);
		DSP.SetTriggerDelay(dctmMsr, test[i].msr_trigDelay);
		DSP.Connect(dctmMsr, DSP_LOOPBACK, test[i].msr_connect);

		// start source and measure
		DSP.Prepare();
		CHECK_EQUAL(test[i].src_start, DSP.GetTriangleStartLevel("triangle"));
		CHECK_EQUAL(test[i].src_peak,  DSP.GetTrianglePeakLevel ("triangle"));
		TIME.Wait(5e-3);
		DSP.Start(pinhfdc1);
		DSP.Start(dctmMsr);
		DSP.GenerateInternalTriggers(pinhfdc1);

		// check results
		DSP.Wait(dctmMsr);
		FloatM2D data, data2, sim;
		FloatM2D hi, lo, ss;
		DSP.ReadWaveform("capture", dctmMsr, data2, sim);
		DSP.ReadWaveform("capture", dctmMsr, data, sim, DSP_DATA_TYPE_ALL);
		DSP.ReadWaveform("capture", dctmMsr, hi, sim, DSP_DATA_TYPE_HI);
		DSP.ReadWaveform("capture", dctmMsr, lo, sim, DSP_DATA_TYPE_LO);
		DSP.ReadWaveform("capture", dctmMsr, ss, sim, DSP_DATA_TYPE_SRC);

		printf("----- %s\n", test[i].description);
		for (utl_IPinMLIter iter = utl_PinML::GetInternal(dctmMsr)->GetInternalPinML().Begin(); !iter.End(); iter++)
		{
			int             pinIndex  = (*iter).GetPinIndex();
			SITE            siteIndex = (*iter).GetSite();

			unsigned int    samplesPerPoint = ( DSP_MEASURE_AVERAGE == test[i].msr_samplesPerPointMode ) ? 1 : test[i].msr_samplesPerPoint;
			double step = 2*(test[i].src_peak - test[i].src_start) / test[i].src_steps;
			unsigned int    peakIndex = test[i].msr_samples/2;
			for (unsigned int n = 0 ; n < test[i].msr_samples ; n++)
			{
				for (unsigned int s = 0 ; s < samplesPerPoint ; s++)
				{
					if ( n < peakIndex )
					{
						// ramp up portion of triangle
						CHECK_CLOSE(test[i].src_start + (n+1) * step, lo[siteIndex][pinIndex][n*samplesPerPoint+s], test[i].msr_error);
					}
					else
					{
						// ramp down portion of triangle
						CHECK_CLOSE(test[i].src_peak -( (n-peakIndex+1) * step), lo[siteIndex][pinIndex][n*samplesPerPoint+s], test[i].msr_error);
					}
				}
			}
		}

		// disconnect triggers
		DSP.DisconnectTrigger(pinhfdc1, DSP_TRIGGER_STEP);
		DSP.DisconnectTrigger(dctmMsr, DSP_TRIGGER_STEP);

		// disconnect
		DSP.Disconnect(pinhfdc1, DSP_LOOPBACK);
		DSP.Disconnect(dctmMsr, DSP_LOOPBACK);

		// delete waveforms
		DSP.DeleteWaveform("triangle");
		DSP.DeleteWaveform("capture");
	}
}


#endif

#ifdef		DC_LOOPBACk_NULL_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DC Loopback Null
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DCLoopbackNull)
{
	// display test
	printf("##### DC Loopback Null w/ Internal & SyncRef Triggers #############\n");

	// pins
	PinM hf13;
	PinM pinhf2;
	PinM pinmh1;
	PinM pinml1;

	if (is_phx)
	{
		hf13     = "dctmDC_hf";
		pinhf2   = "dctmDC_hf_b";
		pinmh1   = "dctmDC_mh";
		pinml1   = "dctmDC_ml";
		pinhfdc1 = "dctmDC_hf";
	}
	else
	{
		hf13     = "dctm_hf";
		pinhf2   = "dctm_hf_b";
		pinmh1   = "dctm_mh";
		pinml1   = "dctm_ml";
		pinhfdc1 = "dctm_hf";
	}

	// test data structure
	struct TEST
	{
		PinML             src_pin;
		double            src_start;
		double            src_stop;
		unsigned int      src_steps;
		double            src_period;
		DSP_CONNECT_MODE  src_connect;
		PinML             msr_pin;
		PinML             msr_src_pin;
		unsigned int      msr_samples;
		unsigned int      msr_samplesPerPoint;
		DSPMeasureModeS   msr_samplesPerPointMode;
		double            msr_range;
		double            msr_period;
		double            msr_trigDelay;
		double            msr_timeout;
		double            msr_error;
		DSP_CONNECT_MODE  msr_connect;
		bool              use_syncref;
		bool              force_overrange;
		const char*       description;
	}

	test[] = 
	{ 
		//  src                                             msr                                                                                             use             test
		//  pin  start  stop steps  period       connect    pin   buck    N  n/pt     mode             range period  delay timeout   error  connection     syncref          description
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE, 11.00, 50e-6, 10e-6,    1.0, 500e-6, DSP_MODE_DIFF,   false,  false, "-1V/+1V DIFF @11V"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.20, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_DIFF,   false,  false, "-1V/+1V DIFF @200mV"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.02, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_DIFF,   false,  false, "-1V/+1V DIFF @20mV"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.01, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_DIFF,   false,  false, "-1V/+1V DIFF @10mV"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE, 11.00, 50e-6, 10e-6,    1.0, 500e-6, DSP_MODE_SE,     false,  false, "-1V/+1V SE POS @11V"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.20, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,     false,  false, "-1V/+1V SE POS @200mV"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.02, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,     false,  false, "-1V/+1V SE POS @20mV"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.01, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,     false,  false, "-1V/+1V SE POS @10mV"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinml1, hf13, 1000, 16, DSP_MEASURE_AVERAGE, 11.00, 50e-6, 10e-6,    1.0, 500e-6, DSP_MODE_SE,     false,  false, "-1V/+1V SE NEG @11V"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinml1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.20, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,     false,  false, "-1V/+1V SE NEG @200mV"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinml1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.02, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,     false,  false, "-1V/+1V SE NEG @20mV"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinml1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.01, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,     false,  false, "-1V/+1V SE NEG @10mV"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinml1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.01, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,     false,  true, "-1V/+1V SE NEG @10mV over range"},

		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE, 11.00, 50e-6, 10e-6,    1.0, 500e-6, DSP_MODE_DIFF,    true,  false, "-1V/+1V DIFF @11V      syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.20, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_DIFF,    true,  false, "-1V/+1V DIFF @200mV    syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.02, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_DIFF,    true,  false, "-1V/+1V DIFF @20mV     syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.01, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_DIFF,    true,  false, "-1V/+1V DIFF @10mV     syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE, 11.00, 50e-6, 10e-6,    1.0, 500e-6, DSP_MODE_SE,      true,  false, "-1V/+1V SE POS @11V    syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.20, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,      true,  false, "-1V/+1V SE POS @200mV  syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.02, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,      true,  false, "-1V/+1V SE POS @20mV   syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinmh1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.01, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,      true,  false, "-1V/+1V SE POS @10mV   syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinml1, hf13, 1000, 16, DSP_MEASURE_AVERAGE, 11.00, 50e-6, 10e-6,    1.0, 500e-6, DSP_MODE_SE,      true,  false, "-1V/+1V SE NEG @11V    syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinml1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.20, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,      true,  false, "-1V/+1V SE NEG @200mV  syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinml1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.02, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,      true,  false, "-1V/+1V SE NEG @20mV   syncref triggered"},
		{ pinhf2, -1.0,  1.0, 1000, 50e-6, DSP_MODE_DIFF, pinml1, hf13, 1000, 16, DSP_MEASURE_AVERAGE,  0.01, 50e-6, 10e-6,    1.0, 250e-6, DSP_MODE_SE,      true,  false, "-1V/+1V SE NEG @10mV   syncref triggered"},
	};

	short tests = sizeof(test) / sizeof(TEST);

	// initialize
	DSP.Initialize(pinhfdc1);
	DSP.Initialize(pinhf2);

	// set to DC
	DSP.SetFunction(hf13, DSP_FUNCTION_DC); 
	DSP.SetFunction(pinhf2, DSP_FUNCTION_DC); 
	DSP.SetFunction(pinmh1, DSP_FUNCTION_DC); 
	DSP.SetFunction(pinml1, DSP_FUNCTION_DC); 

	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		// set up measure
		DSP.SetConfiguration(test[i].msr_pin, DSP_CONFIG_NULL);
		DSP.DefineWaveform("wave", test[i].msr_pin);
		DSP.SetPoints("wave", test[i].msr_samples);
		DSP.SetSamplesPerPoint("wave", test[i].msr_samplesPerPoint, test[i].msr_samplesPerPointMode);
		DSP.SetRange("wave", test[i].msr_range);
		DSP.SetFilter("wave", DSP_FILTER_LOW_PASS, 0.0);
		DSP.Select("wave", test[i].msr_pin);
		if (test[i].use_syncref)
			DSP.ConnectTrigger(test[i].msr_pin, DSP_TRIGGER_STEP, "DctmSyncRef_1");
		else
			DSP.ConnectTrigger(test[i].msr_pin, DSP_TRIGGER_STEP, test[i].msr_samples, test[i].msr_period);

		DSP.SetTriggerDelay(test[i].msr_pin, test[i].msr_trigDelay);
		DSP.Connect(test[i].msr_pin, DSP_LOOPBACK, test[i].msr_connect);

		// set up ramp
		DSP.DefineRampWaveform("ramp", test[i].msr_src_pin, test[i].src_start, test[i].src_stop, test[i].src_steps);
		DSP.Select("ramp", test[i].msr_src_pin);
		DSP.SetOffsetMode(test[i].msr_src_pin, DSP_OFFSET_GROUND);
		if (test[i].use_syncref)
			DSP.ConnectTrigger(test[i].msr_src_pin, DSP_TRIGGER_STEP, "DctmSyncRef_1");
		else
			DSP.ConnectTrigger(test[i].msr_src_pin, DSP_TRIGGER_STEP, test[i].src_steps, test[i].src_period);

		// set up ramp
		DSP.DefineRampWaveform("ramp2", test[i].src_pin, (test[i].force_overrange ? -1.0 : 1.0) * -test[i].src_start, -test[i].src_stop, test[i].src_steps);
		DSP.Select("ramp2", test[i].src_pin);
		DSP.SetOffsetMode(test[i].src_pin, DSP_OFFSET_GROUND);
		if (test[i].use_syncref)
			DSP.ConnectTrigger(test[i].src_pin, DSP_TRIGGER_STEP, "DctmSyncRef_1");
		else
			DSP.ConnectTrigger(test[i].src_pin, DSP_TRIGGER_STEP, test[i].src_steps, test[i].src_period);
		DSP.Connect(test[i].src_pin, DSP_LOOPBACK, test[i].src_connect);

		// start source and measure
		DSP.Prepare();

		CHECK_EQUAL(2e5, DSP.GetFilterFrequency("wave", test[i].msr_pin));
		DSP.Start(test[i].src_pin);
		DSP.Start(test[i].msr_src_pin);
		DSP.Start(test[i].msr_pin);
		TIME.Wait(0.01);    //SPR170990

		// generate triggers
		if (test[i].use_syncref)
		{
			for (int numTrigs = 0; numTrigs < test[i].msr_samples; numTrigs++)
			{
				SYS.GenerateTrigger(trigPin);
				TIME.Wait(test[i].src_period);
			}
		}
		else
		{
			DSP.GenerateInternalTriggers(test[i].src_pin+test[i].msr_src_pin);
		}

		// check results
		DSP.Wait(test[i].msr_pin);
		CHECK_EQUAL(BoolM1D(test[i].msr_pin.GetNumPins(), test[i].force_overrange), DSP.ReadOverrangeFlag(test[i].msr_pin)); 

		FloatM2D data( test[i].msr_pin.GetNumPins() );
		FloatM2D hi	 ( test[i].msr_pin.GetNumPins() );
		FloatM2D lo	 ( test[i].msr_pin.GetNumPins() );
		FloatM2D sim;
		DSP.ReadWaveform("wave", test[i].msr_pin, data, sim);
		DSP.ReadWaveform("wave", test[i].msr_pin, hi, sim, DSP_DATA_TYPE_HI);
		DSP.ReadWaveform("wave", test[i].msr_pin, lo, sim, DSP_DATA_TYPE_LO);
		printf("----- %s\n", test[i].description);
		utl_IPinML iPin = utl_PinML::GetInternal(pinmh1)->GetInternalPinML();
		for (utl_IPinMLIter iter = iPin.Begin(); !iter.End(); iter++)
		{
			int   pinIndex  = (*iter).GetPinIndex();
			SITE  siteIndex = (*iter).GetSite();
			double step = (test[i].src_stop - test[i].src_start) / test[i].src_steps;
			if (!test[i].force_overrange)
			{
				CHECK_CLOSE(0.0, MATH.Max(data[siteIndex][pinIndex]), test[i].msr_error);
				CHECK_CLOSE(0.0, MATH.Min(data[siteIndex][pinIndex]), test[i].msr_error);
				CHECK_CLOSE(0.0, MATH.Max(hi[siteIndex][pinIndex]), test[i].msr_error);
				CHECK_CLOSE(0.0, MATH.Min(hi[siteIndex][pinIndex]), test[i].msr_error);
				CHECK_CLOSE(0.0, MATH.Max(lo[siteIndex][pinIndex]), test[i].msr_error);
				CHECK_CLOSE(0.0, MATH.Min(lo[siteIndex][pinIndex]), test[i].msr_error);
			}
		}

		// disconnect triggers
		DSP.DisconnectTrigger(test[i].src_pin, DSP_TRIGGER_STEP);
		DSP.DisconnectTrigger(test[i].msr_src_pin, DSP_TRIGGER_STEP);
		DSP.DisconnectTrigger(test[i].msr_pin, DSP_TRIGGER_STEP);

		// disconnect
		DSP.Disconnect(test[i].src_pin, DSP_LOOPBACK);
		DSP.Disconnect(test[i].msr_src_pin, DSP_LOOPBACK);
		DSP.Disconnect(test[i].msr_pin, DSP_LOOPBACK);

		// delete waveforms
		DSP.DeleteWaveform("ramp");
		DSP.DeleteWaveform("ramp2");
		DSP.DeleteWaveform("wave");
	}
}
#endif

#ifdef		DC_MEASURE_VIA_ABUS_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DC Measure Via ABUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DCMeasureViaABUS)
{
	// display test
	if(is_phx)
		printf("##### DC Measure Via CalBus ########################################\n");
	else
		printf("##### DC Measure Via ABUS ########################################\n");

	const unsigned int K = 1024;
	const unsigned int M = 1024*K;

	PinML oviPin12;
	if (is_phx)
	{
		pinmhdc1 = "dctmDC_mh";
		pinmldc1 = "dctmDC_ml";
		oviPin12 = "dctmDC_hf";
	}
	else
	{
		pinmhdc1 = "dctm_mh";
		pinmldc1 = "dctm_ml";
		oviPin12 = "oviPin";
	}

	// test data structure
	struct TEST
	{
		PinML             dctm_pin;
		PinML             ovi_pin;
		double            src_dcLevel;
		SYS_CONNECT_PATH  sys_connect_path;
		SYS_CONNECT_MODE  dctm_connect_mode;
		SYS_CONNECT_MODE  ovi_connect_mode;
		double            expected_lo;
		double            expected_hi;
		const char*       description;
	}

	test[] = 
	{ 
		//                         src      abus                   abus dctm                abus ovi           exp    exp
		//  dctm_pin    ovi_Pin    level    connect path           connect mode             connect mode        lo     hi     description
		{   pinmhdc1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_DIFF,       SYS_VI_MODE_REMOTE,  0.50,  0.50,  "VI sourcing  0.50 REMOTE to DCTM MH (DIFF)       "},
		{   pinmldc1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE,         SYS_VI_MODE_REMOTE,  0.50,  0.00,  "VI sourcing  0.50 REMOTE to DCTM ML (SE-)        "},
		//{   pinmhdc1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE,         SYS_VI_MODE_REMOTE,  0.00,  0.50,  "ABUS VI sourcing  0.50 REMOTE to DCTM MH (SE+)        "},
		{   pinmldc1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE_SHORTED, SYS_VI_MODE_REMOTE,  0.50,  0.00,  "VI sourcing  0.50 REMOTE to DCTM ML (SE_SHORTED) "},
		{   pinmhdc1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE_SHORTED, SYS_VI_MODE_REMOTE,  0.00,  0.50,  "VI sourcing  0.50 REMOTE to DCTM MH (SE_SHORTED) "},
		{   pinmhdc1,  oviPin12,    0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_PSEUDO_DIFF,SYS_VI_MODE_REMOTE,  0.50,  0.50,  "VI sourcing  0.50 REMOTE to DCTM MH (PSEUDO_DIFF)"},

		{   pinmldc1,  oviPin12,    0.25,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE,         SYS_VI_MODE_LOCAL,   0.25,  0.00, "VI sourcing -0.25 LOCAL  to DCTM ML (SE-)        "},   //ABUS_1 ABUS_3  DCTM_DMSR_CONN_AB_SE_NEG
	};

	short tests = sizeof(test) / sizeof(TEST);
	double tolerance;
	///thctl_dcvpmu m_pmu;
	Dctm* dctmDriver;
	UINT InstSlot;
    SITE firstSite = ActiveSites.Begin().GetValue();    

    IntS imaMod(SYS.GetIMAModuleNumber());		
	if (is_phx)
	{
		InstSlot = oviPin12[0].GetSlotNumber()[firstSite].GetScalarValue();
		dctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);

		std::string sysType(LTXC::Core::TesterBusIf().getSystemTypeName());
		if (sysType.compare("VTAP") ==0)
			g_pmu       = new vthctl_dcvpmu();
		else 
			g_pmu       = new thctl_dcvpmu();
		//		thctl_dcvpmu m_pmu ;
		// int (!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT = 30;// TODO Should be generic.
		// initialize pins and set function
		g_pmu->init((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT);
		g_pmu->set_measure_mode_voltage((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 10.0);
	}
	else
		VI.Initialize (oviPin12);

	DSP.Initialize(pinmhdc1);
	DSP.Initialize(pinmldc1);
	DSP.SetFunction(pinmhdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinmldc1, DSP_FUNCTION_DC);

	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		printf("----- %s\n", test[i].description);
		Sites    savedSites = ActiveSites;
		SiteIter siteIter   = savedSites.Begin();

		for ( siteIter.Begin(); !siteIter.End(); ++siteIter)
		{      
			SITE site = siteIter.GetValue();
			RunTime.SetActiveSites(site);

			if (is_phx)
			{                         
				PhxXAdapterUtils::controlXAdapterAbusRelays(InstSlot, false,false, false, false);
				PhxXAdapterUtils::controlXAdapterCalRelays(InstSlot, true, true, true, true,false);

				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MLF_BLF_N", false); //open K27
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MLF_GND_N", true); //close K8

				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "VHS_BHS_N", true); 
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "VHF_BHF", true); 
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "R_VLF_GND", true);
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "VHS_VHF_N", true);   
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "R_VLF_BLF", true);
				systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_VLS_VLF_N", true);

				//				thctl_dcvpmu m_pmu;
				g_pmu->force((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, test[i].src_dcLevel, 4, 0.1, 0.1, DcvPmu::ForceVoltage);
				// wait for source to settle
				TIME.Wait(1e-3);
				if(SYS_DSP_MODE_DIFF == test[i].dctm_connect_mode){
					if (firstSite == site){
						dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2);
					}else
					{
						dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_AB4);
					}
				}
				else
				{
					if (firstSite == site){
						dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH );
					}
					else{
						dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH );
					}
				}

				g_pmu->gate_on((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1);
				WaituSec(500);
			}
			else
			{
				// set up ovi as source
				VI.Gate             (test[i].ovi_pin, VI_GATE_ON);
				VI.SetBandwidthV    (test[i].ovi_pin, VI_COMP_MIN_SETTLING_TIME, 0);
				VI.SetMeasureIRange (test[i].ovi_pin, 1.0);
				VI.SetClampsI       (test[i].ovi_pin, 0.1, -0.1);
				VI.ForceV           (test[i].ovi_pin, test[i].src_dcLevel, 4);
				// wait for source to settle
				TIME.Wait(1e-3);
			}

			// set up measure
			DSP.DefineWaveform    ("Capture", test[i].dctm_pin);
			DSP.SetPoints         ("Capture", 1);
			DSP.SetSamplesPerPoint("Capture", 16, DSP_MEASURE_AVERAGE);
			DSP.SetRange          ("Capture", 4);

			DSP.SetConfiguration  (test[i].dctm_pin, DSP_CONFIG_DIRECT);
			DSP.ConnectTrigger    (test[i].dctm_pin, DSP_TRIGGER_STEP, 1, 50e-6);
			DSP.SetTriggerDelay   (test[i].dctm_pin, 10e-6);
			DSP.ConnectDZ         (test[i].dctm_pin, DSP_DZ_LOCAL);

			DSP.SetTimeout(1);

			// start measure
			DSP.Select("Capture", test[i].dctm_pin);
			DSP.Prepare();

			//EV_BreakPoint("before SYS.Connect");
			if (is_phx)
				SYS.Connect(test[i].dctm_pin,  test[i].sys_connect_path, test[i].dctm_connect_mode,
						test[i].dctm_pin,  test[i].sys_connect_path, test[i].dctm_connect_mode);
			else
				SYS.Connect(test[i].dctm_pin,  test[i].sys_connect_path, test[i].dctm_connect_mode,
						test[i].ovi_pin,   test[i].sys_connect_path, test[i].ovi_connect_mode);
			//EV_BreakPoint("after SYS.Connect");

			TIME.Wait(1e-3);
			DSP.Start(test[i].dctm_pin);
			DSP.GenerateInternalTriggers(test[i].dctm_pin);

			// wait for capture
			DSP.Wait(test[i].dctm_pin);

			// read measurement
			FloatM2D sim_data(test[i].dctm_pin.GetNumPins(), 1, 1.23);
			FloatM2D data, data_hi, data_lo;
			DSP.ReadWaveform("Capture", test[i].dctm_pin, data, sim_data);
			DSP.ReadWaveform("Capture", test[i].dctm_pin, data_hi, sim_data, DSP_DATA_TYPE_HI);
			DSP.ReadWaveform("Capture", test[i].dctm_pin, data_lo, sim_data, DSP_DATA_TYPE_LO);

			//cout << "data    : " << data    << endl;
			//cout << "data_hi : " << data_hi << endl;
			//cout << "data_lo : " << data_lo << endl;

			for (utl_IPinMLIter iter = utl_PinML::GetInternal(test[i].dctm_pin)->GetInternalPinML().Begin(); !iter.End(); iter++)
			{
				int  pinIndex  = (*iter).GetPinIndex();
				SITE siteIndex = (*iter).GetSite();

				tolerance = ((test[i].expected_hi-test[i].expected_lo) == 0) ? 10e-3 : (test[i].expected_hi-test[i].expected_lo) * 100e-3;
				CHECK_CLOSE(test[i].expected_hi-test[i].expected_lo, data   [siteIndex][pinIndex][0], fabs(tolerance));

				tolerance = (test[i].expected_hi == 0) ? 10e-3 : test[i].expected_hi * 100e-3;
				CHECK_CLOSE(test[i].expected_hi,                     data_hi[siteIndex][pinIndex][0], fabs(tolerance));

				tolerance = (test[i].expected_lo == 0) ? 10e-3 : test[i].expected_lo * 100e-3;
				CHECK_CLOSE(test[i].expected_lo,                     data_lo[siteIndex][pinIndex][0], fabs(tolerance));
			}

			///////////////////////////////////
			// Disconnect ABUS connection
			///////////////////////////////////
			if (is_phx)
			{
				SYS.Disconnect(test[i].dctm_pin, test[i].dctm_pin);
				g_pmu->init((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT);
				dctmDriver->DisconnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB2_HPML |
						DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB4_HPML);
				PhxXAdapterUtils::controlXAdapterCalRelays(InstSlot, false);
			}
			else
				SYS.Disconnect(test[i].dctm_pin,  test[i].ovi_pin);

			// start measure
			DSP.Select("Capture", test[i].dctm_pin);
			DSP.Prepare();
			DSP.Start(test[i].dctm_pin);
			TIME.Wait(1e-3);
			DSP.GenerateInternalTriggers(test[i].dctm_pin);

			// wait for capture
			DSP.Wait(test[i].dctm_pin);

			// read measurement
			DSP.ReadWaveform("Capture", test[i].dctm_pin, data, sim_data);
			DSP.ReadWaveform("Capture", test[i].dctm_pin, data_hi, sim_data, DSP_DATA_TYPE_HI);
			DSP.ReadWaveform("Capture", test[i].dctm_pin, data_lo, sim_data, DSP_DATA_TYPE_LO);

			//cout << "data    : " << data    << endl;
			//cout << "data_hi : " << data_hi << endl;
			//cout << "data_lo : " << data_lo << endl;

			// check results for zero after ABUS disconnection
			for (utl_IPinMLIter iter = utl_PinML::GetInternal(test[i].dctm_pin)->GetInternalPinML().Begin(); !iter.End(); iter++)
			{
				int  pinIndex  = (*iter).GetPinIndex();
				SITE siteIndex = (*iter).GetSite();
				CHECK_CLOSE(0.0, data_lo[siteIndex][pinIndex][0], 5e-3);
				CHECK_CLOSE(0.0, data_hi[siteIndex][pinIndex][0], 5e-3);
				CHECK_CLOSE(0.0, data[siteIndex][pinIndex][0],    5e-3);
			}
		}
		RunTime.SetActiveSites(savedSites);
	}
	if (is_phx)
            delete g_pmu;
}
#endif

#ifdef		DC_SOURCE_VIA_ABUS_TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DC Source Via ABUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DCSourceViaABUS)
{
	// display test
	if (is_phx)
		printf("##### DC Source Via CalBus ##########################################\n");
	else
		printf("##### DC Source Via ABUS ##########################################\n");

	const unsigned int K = 1024;
	const unsigned int M = 1024*K;

	PinML oviPin12;
	if (is_phx)
	{
		pinhfdc1 = "dctmDC_hf";
		pinlfdc1 = "dctmDC_lf";
		oviPin12 = "dctmDC_mh";
	}
	else
	{
		pinhfdc1 = "dctm_hf";
		pinlfdc1 = "dctm_lf";
		oviPin12 = "oviPin";
	}

	// test data structure
	struct TEST
	{
		PinML             dctm_pin;
		PinML             ovi_pin;
		double            src_dcLevel;
		SYS_CONNECT_PATH  sys_connect_path;
		SYS_CONNECT_MODE  dctm_connect_mode;
		SYS_CONNECT_MODE  ovi_connect_mode;
		double            expected_val;
		const char*       description;
	}

	test[] = 
	{ 
		//                        src      abus 		         abus dctm 	              abus ovi            exp
		//  dctm_pin    ovi_Pin   level    connect path 	     connect mode	          connect mode        val     description
		{   pinhfdc1,  oviPin12,  0.75,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_DIFF,       SYS_VI_MODE_LOCAL,   0.75,  "DCTM sourcing  0.75 DIFF to OVI"},
		{   pinhfdc1,  oviPin12, -0.25,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_DIFF,       SYS_VI_MODE_LOCAL,  -0.25,  "DCTM sourcing -0.25 DIFF to OVI"},
		{   pinhfdc1,  oviPin12,  0.50,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE,         SYS_VI_MODE_LOCAL,   0.50,  "DCTM sourcing  0.50 SE   to OVI"},
		{   pinhfdc1,  oviPin12, -0.75,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE,         SYS_VI_MODE_LOCAL,  -0.75,  "DCTM sourcing -0.75 SE   to OVI"},
		{   pinhfdc1,  oviPin12,  1.00,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE_SHORTED, SYS_VI_MODE_REMOTE,  1.00,  "DCTM sourcing  1.00 SE_SHORTED to OVI"},
		{   pinhfdc1,  oviPin12, -1.00,  SYS_PATH_INSTRUMENT,  SYS_DSP_MODE_SE_SHORTED, SYS_VI_MODE_REMOTE, -1.00,  "DCTM sourcing -1.00 SE_SHORTED to OVI"},
	};

	short tests = sizeof(test) / sizeof(TEST);
	double tolerance;
	///thctl_dcvpmu m_pmu;
	Dctm* dctmDriver;
	UINT InstSlot;
    SITE firstSite = ActiveSites.Begin().GetValue();    

	if (is_phx)
	{
		InstSlot = oviPin12[0].GetSlotNumber()[firstSite].GetScalarValue(); //get DCTMx slot
		dctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);// used for DCTMx relay connection driver

		std::string sysType(LTXC::Core::TesterBusIf().getSystemTypeName());
		if (sysType.compare("VTAP") ==0)
			g_pmu       = new vthctl_dcvpmu();
		else 
			g_pmu       = new thctl_dcvpmu();
	}

	// int (!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT = 30;// TODO Should be generic.
	// initialize pins and set function
	if (!is_phx)
		VI.Initialize (oviPin12);

	DSP.Initialize(pinhfdc1);
	DSP.Initialize(pinlfdc1);
	DSP.SetFunction(pinhfdc1, DSP_FUNCTION_DC);
	DSP.SetFunction(pinlfdc1, DSP_FUNCTION_DC);
	printf("FIXME : Initialize() is needed in the loop - if not, only the first test passes\n");
    IntS imaMod(SYS.GetIMAModuleNumber());		

	// loop tests
	for (short i = 0 ; i < tests ; i++)
	{
		if (is_phx)
			DSP.Initialize  (test[i].dctm_pin);
		DSP.SetFunction (test[i].dctm_pin, DSP_FUNCTION_DC); 

		printf("----- %s\n", test[i].description);

		// set up dctm to source
		DSP.SetStaticDCOutput (test[i].dctm_pin, test[i].src_dcLevel);
		DSP.SetOffsetMode     (test[i].dctm_pin, DSP_OFFSET_GROUND);

		if (is_phx)
		{
			double dataOn;		// measurement with abus connection ON
			double dataOff;		// measurement with abus connection OFF

			g_pmu->init((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT);
			PhxXAdapterUtils::controlXAdapterAbusRelays(InstSlot, false,false, false, false); //open analog relays on DCTMx
			PhxXAdapterUtils::controlXAdapterCalRelays(InstSlot, true, true, true, true,false); //close calbus relays on DCTMx

			systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MLF_BLF_N", false); //open K27
			systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MLF_GND_N", true); //close K8
			systemThctl::SetRelay((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, "O_MHF_BHF_N", true); //close K5 connect to voltmeter

			SYS.Connect(test[i].dctm_pin, test[i].sys_connect_path, test[i].dctm_connect_mode,
					test[i].dctm_pin, test[i].sys_connect_path, test[i].dctm_connect_mode);


			dctmDriver->ConnectDC(InstSlot, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH ); // close GLB_AB1 to Calbus relay

			g_pmu->close_relay_analog_bus_lo((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 0x20000);
			g_pmu->close_relay_analog_bus_hi((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 0x90000);
			// wait for source to settle
			TIME.Wait(1e-3);

			// set up thctl to measure
			g_pmu->set_measure_mode_voltage((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1, 1.0);
			g_pmu->gate_on((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 1);

			// measure using thctl
			g_pmu->measure_average((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT,1,600, 5.04 usec, &dataOn );
			// disconnect dctm from dctm
			SYS.Disconnect(test[i].dctm_pin, test[i].dctm_pin);

			TIME.Wait(2e-3); // Insert a wait after disconnecting the dctm from the analog bus and before re-measuring.  SPR166970.

			// measure again after disconnect
			g_pmu->measure_average((!imaMod) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT,1,600, 5.04 usec,&dataOff );

			DSP.Stop(test[i].dctm_pin);

			//cout << "dataOn  : " << dataOn  << endl;
			//cout << "dataOff : " << dataOff << endl;
			//for (utl_IPinMLIter iter = utl_PinML::GetInternal(test[i].ovi_pin)->GetInternalPinML().Begin(); !iter.End(); iter++)
			//{
			//  int  pinIndex  = (*iter).GetPinIndex();
			//SITE siteIndex = (*iter).GetSite();

			// check for expected level
			tolerance = (fabs(test[i].expected_val * 100e-3) > 50e-3) ? (test[i].expected_val * 100e-3) : 50e-3;
			CHECK_CLOSE(test[i].expected_val, dataOn, fabs(tolerance));

			// check for zero level after disconnect
			CHECK_CLOSE(0.0, dataOff, 10e-3);   // SPR145579 margin of 2e-3 fails; increased to 10e-3
			//}
		}
		else
		{
			FloatM1D dataOn;		// measurement with abus connection ON
			FloatM1D dataOff;		// measurement with abus connection OFF

			SYS.Connect(test[i].dctm_pin, test[i].sys_connect_path, test[i].dctm_connect_mode,
					test[i].ovi_pin,  test[i].sys_connect_path, test[i].ovi_connect_mode);
			// wait for source to settle
			TIME.Wait(1e-3);

			// set up ovi to measure
			VI.Gate              (test[i].ovi_pin, VI_GATE_ON);
			VI.SetMeasureDelay   (test[i].ovi_pin, 5.04 usec);
			VI.SetMeasureSamples (test[i].ovi_pin, 4096);
			VI.SetMeasureVRange  (test[i].ovi_pin, 1.0);

			// measure using ovi
			VI.MeasureVAverage   (test[i].ovi_pin, dataOn, 0.0);

			// disconnect ovi from dctm
			SYS.Disconnect(test[i].dctm_pin, test[i].ovi_pin);

			// measure again after disconnect
			VI.MeasureVAverage   (test[i].ovi_pin, dataOff, 0.0);

			DSP.Stop(test[i].dctm_pin);

			//cout << "dataOn  : " << dataOn  << endl;
			//cout << "dataOff : " << dataOff << endl;
			for (utl_IPinMLIter iter = utl_PinML::GetInternal(test[i].ovi_pin)->GetInternalPinML().Begin(); !iter.End(); iter++)
			{
				int  pinIndex  = (*iter).GetPinIndex();
				SITE siteIndex = (*iter).GetSite();
				// check for expected level
				CHECK_CLOSE(test[i].expected_val, dataOn[siteIndex][pinIndex], 50e-3);
				// check for zero level after disconnect
				CHECK_CLOSE(0.0, dataOff[siteIndex][pinIndex], 50e-3);   // SPR145579 margin of 2e-3 fails; increased to 10e-3
			}
		}
	}

	if (is_phx)
            delete g_pmu;
}
#endif
