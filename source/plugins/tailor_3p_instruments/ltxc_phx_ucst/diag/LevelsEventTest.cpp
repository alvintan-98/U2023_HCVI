
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     LevelsEventTest.cpp
/// \brief    Test to see if ST / HV switches can be activated by an event 
///           generated on the Clipon board; i.e. in the same way they would
///           be controlled in a customer device program.
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <cstdlib>
#include "dev/PinSupport.h"
#include "LevelsEventTest.h"
#include "UcstDiagUtil.h"
#include "UnisonDriver.h"
#include "PHX_UCST.h"                  // XDB bit charts

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"

// These header files include various API's useful for diagnostics.
#include "dev/DcvApiGenericDlog.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace std;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
	// static causes local variable to be "set on first call".
	// After first call, change this variable in the debugger
#if DEBUG_HV_SWITCHES_TEST
	static bool debug_enable = true;
#else
	static bool debug_enable = false;
#endif
	return debug_enable;
}

namespace {
	// Maximum on/off dleay for ST and HV switches.  The UCST base FS says the
	// delays range from 180 nanosec to 0.5 msec.  I'm allowing 1 msec here to
	// be on the safe side
	unsigned const SWITCH_DELAY = 1000;

    constexpr int STATUS_EVNT_DET_MASK( PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_0 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_1
                                        | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_2 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_3
                                        | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_4 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_5
                                        | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_6 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_7
                                        | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_8 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_9 );

	// return true if running in simulation
	bool isSim() {
		static bool isSim = Core::TesterBusIf::isSimMode();
		return isSim;
	}

}

LevelsEventTest::LevelsEventTest()
{
}

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void LevelsEventTest::InitParams(const utl_IPinML&)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void LevelsEventTest::TaskSetup(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus LevelsEventTest::Execute(const utl_IPinML& ucstIpins)
{
	int testID = 10;
	unsigned data;

	using namespace LTXC::PHX_UCST::SEG1;      // UCST-B
	using namespace LTXC::PHX_UCST::SPIBUS;    // UCST-C
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
	Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
	DLOG::DLogTestTitle("Levels Event Chk", 200000, 300000);

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Resource ucstSelectedRsrc(ucstIpins.GetFilteredTesterBusResource());
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter sItr(ucstSelectedRsrc); !sItr.atEnd(); ++sItr)
	{
		int slot = sItr.getSlotId();
		Core::RegisterBus &regBus = UcstDiagUtil::getRegbusForSlot(slot);
		reg.setRegisterBus(regBus);

		int start = 0;
		int stop  = 8;

		for (int gx1_offset = start; gx1_offset < stop; gx1_offset++)
		{
			int target_gx1;
			char	det_string[128];
			char	st_string[128];
			char	hv_string[128];

			{
				unsigned data = (1 << COBT::EVNTO_CSR_DIAG_EN_OFFSET) | COBT::EVNTO_CSR_DIAG_EN_WE;
				reg.write(COBT::EVNTO_CSR, data);   // enable diag mode
				data = ((0 << COBT::EVNTO_CSR_DIAG0_OFFSET) | COBT::EVNTO_CSR_DIAG0_WE |
   	                    (0 << COBT::EVNTO_CSR_DIAG1_OFFSET) | COBT::EVNTO_CSR_DIAG1_WE);
				reg.write(COBT::EVNTO_CSR, data);   // disable event 0 and event 1

				hwc.usDelay() |= reg.getTag(SWITCH_DELAY).get();
			}
			hwc.usDelay().wait();

			if (slot > 20)
			{
				target_gx1 = UcstDiagUtil::convertSlotIdxToSlotOffset(gx1_offset) + 31;
			}
			else
			{
				target_gx1 = UcstDiagUtil::convertSlotIdxToSlotOffset(gx1_offset);
			}

			// Setup event routing on UCST-B
			// Select "sideband" event source, and event signal #1. 
			data = 0 << UCST_B::EVNT_CSR_EVNT_SRC_OFFSET | UCST_B::EVNT_CSR_EVNT_SRC_WE;
			// SEL_EVNT value is irrelevant when EVNT_SRC 0 (not SegBus Event) is used according to Jeff Meader.
			//data |= gx1_offset << UCST_B::EVNT_CSR_SEL_EVNT_OFFSET | UCST_B::EVNT_CSR_SEL_EVNT_WE;
			reg.write(UCST_B::EVNT_CSR, data);

			// Enable event control for the selected GX1 slot
			unsigned force1;
			unsigned force2;
			unsigned statusEvntDetOffset(UCST_B::STATUS_EVNT_DET_0_OFFSET+gx1_offset);
			const unsigned statusEvntDetMask(0x1);
			switch (gx1_offset)
			{
				case 0: data   = 1 << UCST_B::EVNT_CTRL_EN_CH0_OFFSET | UCST_B::EVNT_CTRL_EN_CH0_WE; 
        				force1 = 1 << UCST_B::FRC_ST_CTRL_CH0_OFFSET  | UCST_B::FRC_ST_CTRL_CH0_WE;
        				force2 = 1 << UCST_B::FRC_HV_CTRL_CH0_OFFSET  | UCST_B::FRC_HV_CTRL_CH0_WE; break;
				case 1: data   = 1 << UCST_B::EVNT_CTRL_EN_CH1_OFFSET | UCST_B::EVNT_CTRL_EN_CH1_WE;
        				force1 = 1 << UCST_B::FRC_ST_CTRL_CH1_OFFSET  | UCST_B::FRC_ST_CTRL_CH1_WE;
        				force2 = 1 << UCST_B::FRC_HV_CTRL_CH1_OFFSET  | UCST_B::FRC_HV_CTRL_CH1_WE; break;
				case 2: data   = 1 << UCST_B::EVNT_CTRL_EN_CH2_OFFSET | UCST_B::EVNT_CTRL_EN_CH2_WE;
        				force1 = 1 << UCST_B::FRC_ST_CTRL_CH2_OFFSET  | UCST_B::FRC_ST_CTRL_CH2_WE;
        				force2 = 1 << UCST_B::FRC_HV_CTRL_CH2_OFFSET  | UCST_B::FRC_HV_CTRL_CH2_WE; break;
				case 3: data   = 1 << UCST_B::EVNT_CTRL_EN_CH3_OFFSET | UCST_B::EVNT_CTRL_EN_CH3_WE;
        				force1 = 1 << UCST_B::FRC_ST_CTRL_CH3_OFFSET  | UCST_B::FRC_ST_CTRL_CH3_WE;
        				force2 = 1 << UCST_B::FRC_HV_CTRL_CH3_OFFSET  | UCST_B::FRC_HV_CTRL_CH3_WE; break;
				case 4: data   = 1 << UCST_B::EVNT_CTRL_EN_CH4_OFFSET | UCST_B::EVNT_CTRL_EN_CH4_WE;
        				force1 = 1 << UCST_B::FRC_ST_CTRL_CH4_OFFSET  | UCST_B::FRC_ST_CTRL_CH4_WE;
        				force2 = 1 << UCST_B::FRC_HV_CTRL_CH4_OFFSET  | UCST_B::FRC_HV_CTRL_CH4_WE; break;
				case 5: data   = 1 << UCST_B::EVNT_CTRL_EN_CH5_OFFSET | UCST_B::EVNT_CTRL_EN_CH5_WE;
        				force1 = 1 << UCST_B::FRC_ST_CTRL_CH5_OFFSET  | UCST_B::FRC_ST_CTRL_CH5_WE;
        				force2 = 1 << UCST_B::FRC_HV_CTRL_CH5_OFFSET  | UCST_B::FRC_HV_CTRL_CH5_WE; break;
				case 6: data   = 1 << UCST_B::EVNT_CTRL_EN_CH6_OFFSET | UCST_B::EVNT_CTRL_EN_CH6_WE;
        				force1 = 1 << UCST_B::FRC_ST_CTRL_CH6_OFFSET  | UCST_B::FRC_ST_CTRL_CH6_WE;
        				force2 = 1 << UCST_B::FRC_HV_CTRL_CH6_OFFSET  | UCST_B::FRC_HV_CTRL_CH6_WE; break;
				case 7: data   = 1 << UCST_B::EVNT_CTRL_EN_CH7_OFFSET | UCST_B::EVNT_CTRL_EN_CH7_WE;
        				force1 = 1 << UCST_B::FRC_ST_CTRL_CH7_OFFSET  | UCST_B::FRC_ST_CTRL_CH7_WE;
        				force2 = 1 << UCST_B::FRC_HV_CTRL_CH7_OFFSET  | UCST_B::FRC_HV_CTRL_CH7_WE; break;
			}
			reg.write(UCST_B::EVNT_CTRL_EN, data);
			// The following two lines might be redundant. I keep them here in case the failure on ST and HV switch happen again.
			// If the fail happens, turn on these two lines to see whether the problem disappear.
			// -cwl-
			// reg.write(UCST_B::FRC_ST_CTRL, force1);
			// reg.write(UCST_B::FRC_HV_CTRL, force2);

			// Enable chan 0 on the GX1 slot.
			data = (1 << UCST_C::HV_MODE_0_DATA_OFFSET) | UCST_C::HV_MODE_0_DATA_WE;
			UcstDiagUtil::writeUcstCReg(*sItr, gx1_offset, 0, UCST_C::HV_MODE_0, data);

			// Now that routing / setup is complete, verify that the event is NOT active.
			data = (reg.read(UCST_B::STATUS) >> statusEvntDetOffset) & statusEvntDetMask;

			sprintf(det_string, "EVNT_DET status prior to event(Slot %d GX1)", target_gx1);
			sprintf(hv_string,  "HV switch state prior to event(Slot %d GX1)", target_gx1);
			sprintf(st_string,  "ST switch state prior to event(Slot %d GX1)", target_gx1);
			DLOG::DLog(testID, slot, gx1_offset,
				data,
				0,         // expected value
				0, 0,      // lower & upper limits
				DLOG::DLOG_SCALE_NONE,
				DLOG::DLOG_UNIT_INT,
				det_string);

			data = UcstDiagUtil::readUcstCReg(*sItr, gx1_offset, 0, UCST_C::NODE_0_SW);
			reg.setRegisterBus(regBus);  // restore regbus to Seg1
			unsigned hv_state = ((data & UCST_C::NODE_0_SW_HV) >> UCST_C::NODE_0_SW_HV_OFFSET) & 0x1;
			unsigned st_state = ((data & UCST_C::NODE_0_SW_ST) >> UCST_C::NODE_0_SW_ST_OFFSET) & 0x1;

			// Wait here for switch settling delays.
			hwc.usDelay() |= reg.getTag(SWITCH_DELAY).get();

			DLOG::DLog(testID + 10, slot, gx1_offset,
				hv_state,
				0, 0, 0,           // expect chan 0 = 0 (open)
				DLOG::DLOG_SCALE_NONE,
				DLOG::DLOG_UNIT_INT,
				hv_string);
			DLOG::DLog(testID + 20, slot, gx1_offset,
				st_state,
				0, 0, 0,           // expect chan 0 = 0 (closed)
				DLOG::DLOG_SCALE_NONE,
				DLOG::DLOG_UNIT_INT,
				st_string);

			// Generate (begin) the event, and wait for switch settling delays.
			{
				unsigned data = (1 << COBT::EVNTO_CSR_DIAG0_OFFSET) | COBT::EVNTO_CSR_DIAG0_WE;
				reg.write(COBT::EVNTO_CSR, data);
				hwc.usDelay() |= reg.getTag(SWITCH_DELAY).get();
			}
			hwc.usDelay().wait();

			unsigned node0Data   = 0x0101;      // initialize to sim values
			unsigned ucstBstatus = STATUS_EVNT_DET_MASK;
			if (! isSim()) {
				node0Data   = UcstDiagUtil::readUcstCReg(*sItr, gx1_offset, 0, UCST_C::NODE_0_SW);
				reg.setRegisterBus(regBus);  // restore regbus to Seg1
				ucstBstatus = reg.read(UCST_B::STATUS);
			}
			// Mask off all channels except channel 0 of each bit-field.
			hv_state = (((node0Data & UCST_C::NODE_0_SW_HV) >> UCST_C::NODE_0_SW_HV_OFFSET)) & 0x1;
			st_state = (((node0Data & UCST_C::NODE_0_SW_ST) >> UCST_C::NODE_0_SW_ST_OFFSET)) & 0x1;
			// verify event is active
			unsigned eventDetect = (ucstBstatus >> statusEvntDetOffset) & statusEvntDetMask;

			sprintf(det_string, "EVNT_DET status during event(Slot %d GX1)", target_gx1);
			sprintf(hv_string,  "HV switch state during event(Slot %d GX1)", target_gx1);
			sprintf(st_string,  "ST switch state during event(Slot %d GX1)", target_gx1);

			DLOG::DLog(testID + 30, slot, gx1_offset,
				hv_state,
				1, 1, 1,           // expect chan 0 = 1 (closed)
				DLOG::DLOG_SCALE_NONE,
				DLOG::DLOG_UNIT_INT,
				hv_string);
			DLOG::DLog(testID + 40, slot, gx1_offset,
				st_state,
				1, 1, 1,           // expect chan 0 = 1 (open)
				DLOG::DLOG_SCALE_NONE,
				DLOG::DLOG_UNIT_INT,
				st_string);
			DLOG::DLog(testID + 50, slot, gx1_offset,
				eventDetect,
				1,         // expected value
				1, 1,      // lower & upper limits
				DLOG::DLOG_SCALE_NONE,
				DLOG::DLOG_UNIT_INT,
				det_string);


			// End the event, and wait for switch settling delays.
			{
				unsigned data = (0 << COBT::EVNTO_CSR_DIAG0_OFFSET) | COBT::EVNTO_CSR_DIAG0_WE;
				reg.write(COBT::EVNTO_CSR, data);
				hwc.usDelay() |= reg.getTag(SWITCH_DELAY).get();
				data = (0 << COBT::EVNTO_CSR_DIAG_EN_OFFSET) | COBT::EVNTO_CSR_DIAG_EN_WE;
				reg.write(COBT::EVNTO_CSR, data);   // disable diag mode
			}
			// Wait for all queued delays.
			hwc.usDelay().wait();

			data = UcstDiagUtil::readUcstCReg(*sItr, gx1_offset, 0, UCST_C::NODE_0_SW);
			reg.setRegisterBus(regBus);  // restore regbus to Seg1
			hv_state = ((data & UCST_C::NODE_0_SW_HV) >> UCST_C::NODE_0_SW_HV_OFFSET) & 0x1;
			st_state = ((data & UCST_C::NODE_0_SW_ST) >> UCST_C::NODE_0_SW_ST_OFFSET) & 0x1;

			sprintf(det_string, "EVNT_DET status after event(Slot %d GX1)", target_gx1);
			sprintf(hv_string,  "HV switch state after event(Slot %d GX1)", target_gx1);
			sprintf(st_string,  "ST switch state after event(Slot %d GX1)", target_gx1);

			DLOG::DLog(testID+60, slot, gx1_offset,
				hv_state,
				0, 0, 0,           // expect chan 0 = 0 (open)
				DLOG::DLOG_SCALE_NONE,
				DLOG::DLOG_UNIT_INT,
				hv_string);
			DLOG::DLog(testID+70, slot, gx1_offset,
				st_state,
				0, 0, 0,           // expect chan 0 = 0 (closed)
				DLOG::DLOG_SCALE_NONE,
				DLOG::DLOG_UNIT_INT,
				st_string);

			// verify event is NOT active
			data = (reg.read(UCST_B::STATUS) >> statusEvntDetOffset) & statusEvntDetMask;
			DLOG::DLog(testID+80, slot, gx1_offset,
				data,
				0,         // expected value
				0, 0,      // lower & upper limits
				DLOG::DLOG_SCALE_NONE,
				DLOG::DLOG_UNIT_INT,
				det_string);

			// End the event, and wait for switch settling delays.
			{
				unsigned data = (0 << COBT::EVNTO_CSR_DIAG0_OFFSET) | COBT::EVNTO_CSR_DIAG0_WE;
				reg.write(COBT::EVNTO_CSR, data);
				hwc.usDelay() |= reg.getTag(SWITCH_DELAY).get();
				data = (0 << COBT::EVNTO_CSR_DIAG_EN_OFFSET) | COBT::EVNTO_CSR_DIAG_EN_WE;
				reg.write(COBT::EVNTO_CSR, data);   // disable diag mode
			}

			// Disable event control for the selected GX1 slot
			switch (gx1_offset)
			{
				case 0: data   = UCST_B::EVNT_CTRL_EN_CH0_WE;
        				force1 = UCST_B::FRC_ST_CTRL_CH0_WE;
        				force2 = UCST_B::FRC_HV_CTRL_CH0_WE; break;
				case 1: data   = UCST_B::EVNT_CTRL_EN_CH1_WE;
        				force1 = UCST_B::FRC_ST_CTRL_CH1_WE;
        				force2 = UCST_B::FRC_HV_CTRL_CH1_WE; break;
				case 2: data   = UCST_B::EVNT_CTRL_EN_CH2_WE;
        				force1 = UCST_B::FRC_ST_CTRL_CH1_WE;
        				force2 = UCST_B::FRC_HV_CTRL_CH1_WE; break;
				case 3: data   = UCST_B::EVNT_CTRL_EN_CH3_WE;
        				force1 = UCST_B::FRC_ST_CTRL_CH1_WE;
        				force2 = UCST_B::FRC_HV_CTRL_CH1_WE; break;
				case 4: data   = UCST_B::EVNT_CTRL_EN_CH4_WE;
        				force1 = UCST_B::FRC_ST_CTRL_CH1_WE;
        				force2 = UCST_B::FRC_HV_CTRL_CH1_WE; break;
				case 5: data   = UCST_B::EVNT_CTRL_EN_CH5_WE;
        				force1 = UCST_B::FRC_ST_CTRL_CH1_WE;
        				force2 = UCST_B::FRC_HV_CTRL_CH1_WE; break;
				case 6: data   = UCST_B::EVNT_CTRL_EN_CH6_WE;
        				force1 = UCST_B::FRC_ST_CTRL_CH1_WE;
        				force2 = UCST_B::FRC_HV_CTRL_CH1_WE; break;
				case 7: data   = UCST_B::EVNT_CTRL_EN_CH7_WE;
        				force1 = UCST_B::FRC_ST_CTRL_CH1_WE;
        				force2 = UCST_B::FRC_HV_CTRL_CH1_WE; break;
			}
			reg.write(UCST_B::EVNT_CTRL_EN, data);
			// The following two lines might be redundant. I keep them here in case the failure on ST and HV switch happen again.
			// If the fail happens, turn on these two lines to see whether the problem disappear.
			// -cwl-
			// reg.write(UCST_B::FRC_ST_CTRL, force1);
			// reg.write(UCST_B::FRC_HV_CTRL, force2);
			hwc.usDelay() |= reg.getTag(SWITCH_DELAY).get();

			hwc.usDelay().wait();
		}	// for gx1_offset
	}  		// for sItr
	// Wait for all queued delays.
	hwc.usDelay().wait();

	// Return value does not really matter:  it is not used by the DCV
	// datalogger, nor by SMC+.
	return  DCVAPI::DIAGSTATUS_PASS ;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void LevelsEventTest::TaskCleanup(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;

	try {
		using namespace LTXC::PHX_UCST::SEG1;
		using namespace LTXC::PHX_UCST::SPIBUS;
		
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Resource ucstSelectedRsrc(ucstIpins.GetFilteredTesterBusResource());
		Core::Register &reg(hwc.getRegister());

		for (Core::SlotRsrcIter sItr(ucstSelectedRsrc); !sItr.atEnd(); ++sItr) {
			int slot = sItr.getSlotId();
			Core::RegisterBus &regBus = UcstDiagUtil::getRegbusForSlot(slot);
			reg.setRegisterBus(regBus);

			// Restore event routing on UCST-B.

			// Select "sideband" event source, and event signal #1. Board reset value
			// is 0, Execute() set this to 0, and it's okay to leave it at zero.

			// Disable event control for first GX1 slot (CH0)
			unsigned data = 0 << UCST_B::EVNT_CTRL_EN_CH0_OFFSET | UCST_B::EVNT_CTRL_EN_CH0_WE;
			reg.write(UCST_B::EVNT_CTRL_EN, data);

			// Turn off & disable the diag event.
			// TODO:  It may be possible to enable and generate with a single register
			// write:  check with Jeff Meader.
			{
				// Limit the scope of "using namespace".
				unsigned data  = (0 << COBT::EVNTO_CSR_DIAG_EN_OFFSET) | COBT::EVNTO_CSR_DIAG_EN_WE;
				data |= (0 << COBT::EVNTO_CSR_DIAG0_OFFSET) | COBT::EVNTO_CSR_DIAG0_WE;
				reg.write(COBT::EVNTO_CSR, data);
			}

			int start = 0;
			int stop  = 8;
			for (int gx1_offset = start; gx1_offset < stop; gx1_offset++)
			{
				// Disable chan 0 on the each GX1 slot.
				switch (gx1_offset)
				{
					case 0: data = UCST_B::EVNT_CTRL_EN_CH0_WE; break;
					case 1: data = UCST_B::EVNT_CTRL_EN_CH1_WE; break;
					case 2: data = UCST_B::EVNT_CTRL_EN_CH2_WE; break;
					case 3: data = UCST_B::EVNT_CTRL_EN_CH3_WE; break;
					case 4: data = UCST_B::EVNT_CTRL_EN_CH4_WE; break;
					case 5: data = UCST_B::EVNT_CTRL_EN_CH5_WE; break;
					case 6: data = UCST_B::EVNT_CTRL_EN_CH6_WE; break;
					case 7: data = UCST_B::EVNT_CTRL_EN_CH7_WE; break;
				}
				reg.write(UCST_B::EVNT_CTRL_EN, data);
				hwc.usDelay() |= reg.getTag(SWITCH_DELAY).get();
			}
			hwc.usDelay().wait();

		}  // for sItr
	}
	catch (Cosmos::OutOfBounds &e) {
			// Do not re-throw exceptions during TaskCleanup, and do not datalog a fail.
			// Doing so causes inconsistencies between the dataviewer summary and
			// the SMC+ GUI summary.  Just log the message and return.
			DCVAPI::DLOG::DLogTestMessage(1, "Task Cleanup Error: %s", e.what());
			return;
	}
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void LevelsEventTest::UpdateCharParams(const utl_IPinML& ucstIpins)
{
	if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;
}

