//////////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Xcerra Corporation  2016
//               ALL RIGHTS RESERVED
//
//////////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mkhitar Mkhitaryan
// Module:  DeviceSafeStateCheckSUT.cpp
//
// Description:
// This negative test is intended to check the devices "safe states" at the EOT,
// when the Extended Validation mode is enabled. As a result, the warnings
// will be reported in the ErrorTool for all pins/sites that are still
// connected(for digital, vi, dsp, tmu, and serdes instruments) or closed(for cbits)
//
// History: Date             Comments
//          12/05/2016       Created
//
//////////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include <unit_test/LtxSutMacros.h>
#include <UTL_ModelInterface.h>

TEST(NegativeTest)
{
	//enable extended validation mode
	UTL_DRIVER_MANAGER::SetExtendedValidation(true);

	Sites saved_sites = ActiveSites;

	//Close bit pins
	PinML cbitPin1("cbit1");
	CBIT.Close(cbitPin1);

	//Connect digital pins
	PinML digitalPin1("digital1");
	DIGITAL.Connect(digitalPin1, DIGITAL_DCL_TO_DUT);

	//Connect vi pins
	PinML viPin1("vi1");
	VI.Connect(viPin1, VI_TO_DUT, VI_MODE_REMOTE);

	//Connect dsp pins
	PinML dspPin1("dsp1");
	DSP.Connect(dspPin1, DSP_TO_DUT, DSP_MODE_SE);

	//Connect tmu pins
	PinML tmuPin1("tmu1");
	TMU.SetRange(tmuPin1, 2.0, -2.0, TMU_MEASURE_VOLTAGE);
	TMU.Connect(tmuPin1, TMU_DIRECT_TO_DUT);

	//Currently the HSIO(the only serdes instrument) disconnects
	//all the pins at EOT in its ProcessEvent routine, hence
	//no warning will be reported for serdes pins.
	//Connect serdes pins
	PinML serdesPin1("serdes1");
	SERDES.Connect(serdesPin1, SERDES_DCL_TO_DUT);

	//Close bit pin only in site 1
	RunTime.SetActiveSites (SITE_1);
	PinML cbitPin2("cbit2");
	CBIT.Close(cbitPin2);

	//Connect digital pin only in site 1
	PinML digitalPin2("digital2");
	DIGITAL.Connect(digitalPin2, DIGITAL_DCL_TO_DUT);

	//Connect vi pin only in site 1
	PinML viPin2("vi2");
	VI.Connect(viPin2, VI_TO_DUT, VI_MODE_REMOTE);

	//Connect dsp pin only in site 1
	PinML dspPin2("dsp2");
	DSP.Connect(dspPin2, DSP_TO_DUT, DSP_MODE_SE);

	//Connect tmu pin only in site 1
	PinML tmuPin2("tmu2");
	TMU.SetRange(tmuPin2, 2.0, -2.0, TMU_MEASURE_VOLTAGE);
	TMU.Connect(tmuPin2, TMU_DIRECT_TO_DUT);

	//Connect serdes pin only in site 1
	PinML serdesPin2("serdes2");
	SERDES.Connect(serdesPin2, SERDES_DCL_TO_DUT);

	//Close bit pin only in site 2
	RunTime.SetActiveSites (SITE_2);
	PinML cbitPin3("cbit3");
	CBIT.Close(cbitPin3);

	//Connect digital pin only in site 2
	PinML digitalPin3("digital3");
	DIGITAL.Connect(digitalPin3, DIGITAL_DCL_TO_DUT);

	//Connect vi pin only in site 2
	PinML viPin3("vi3");
	VI.Connect(viPin3, VI_TO_DUT, VI_MODE_REMOTE);

	//Connect dsp pin only in site 2
	PinML dspPin3("dsp3");
	DSP.Connect(dspPin3, DSP_TO_DUT, DSP_MODE_SE);

	//Connect tmu pin only in site 2
	PinML tmuPin3("tmu3");
	TMU.SetRange(tmuPin3, 2.0, -2.0, TMU_MEASURE_VOLTAGE);
	TMU.Connect(tmuPin3, TMU_DIRECT_TO_DUT);

	//Connect serdes pin only in site 2
	PinML serdesPin3("serdes3");
	SERDES.Connect(serdesPin3, SERDES_DCL_TO_DUT);

	//Restore active sites
	RunTime.SetActiveSites(saved_sites);

	//report warnings at EOT
	UTL_ProcessEvent(UTL_END_TEST_EVENT);

	//disable extended validation mode
	UTL_DRIVER_MANAGER::SetExtendedValidation(false);
}

bool PreSetup(void)
{
    return true;
}


bool PostSetup(void)
{
    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("DeviceSafeStateCheckSUT.una", PreSetup, PostSetup);
