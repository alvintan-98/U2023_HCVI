
/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_DutIoTest.cpp
//
// Purpose: Contains PD DUT IO Test definition.
//
// History:
//          10/13/2014 Anthony T.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "PD1_DutIoTest.h"                // class definition.
#include "PD1_Check_TestID_Registry.h"    // for PD_ck_Registry
#include "PD1_CheckerSupport.h"
#include "common/PD1_DiagUtil.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/phx_pd1/PD1CalData.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;

namespace {
    // return true is on simulator
    bool isSim() {
        static bool isSim = TesterBusIf::isSimMode();
        return isSim;
    }
}

const int        SAMPLE_COUNT    = 30;
const double     FORCE_VALUE     = 9.0;
const int        TEST_POINTS     = 8;
const double expected_val[TEST_POINTS] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
const double high_limit[TEST_POINTS]   = { 1.25, 2.25, 3.25, 4.25, 5.25, 6.25, 7.25, 8.25};
const double low_limit[TEST_POINTS]    = { 0.75, 1.75, 2.75, 3.75, 4.75, 5.75, 6.75, 7.75};
const int        VCOMP_TEST_POINTS = 4;
const double expectedVcom[VCOMP_TEST_POINTS] = { -1.0, -2.0, -3.0, 1};
const double hiLimitVcom[VCOMP_TEST_POINTS]  = { -0.5, -1.5, -2.5, 1};
const double loLimitVcom[VCOMP_TEST_POINTS]  = { -1.5, -2.5, -3.5, 1};
const char msgVcom[VCOMP_TEST_POINTS][80] = {"Vcom0", "Vcom1", "Vcom2", "Vcom3 logic"};
const int TEST_ID_VCOM_START = 100;

// ChkUtils DutIoTest;

//*************************************************************************
// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
//*************************************************************************
static bool debugPrint() {
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("DIAG_DEBUG") != 0);
  return debug_enable;
}

//*************************************************************************
// InitParams is intended for initializing task data, such as 
// characterization parameters.  It is called once per session.
//*************************************************************************
void PD_DutIoTest::InitParams(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "PD_DutIoTest::InitParams(const utl_IPinML& iPins)" << std::endl;
  DCVAPI::DiagSupportAPI::GetTaskParameter("Verbose", verbose, 0);
}

//*************************************************************************
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
//*************************************************************************
void PD_DutIoTest::GetParams() { 
  if (debugPrint()) std::cout << "PD_DutIoTest::GetParams()" << std::endl;
  DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", verbose);
}

//*************************************************************************
// Setup is intended for initializing hardware.
// It is called once per task execution.
//*************************************************************************
void PD_DutIoTest::TaskSetup(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "PD_DutIoTest::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

//*************************************************************************
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
//*************************************************************************
void PD_DutIoTest::TaskCleanup(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "PD_DutIoTest::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

//*************************************************************************
// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
//*************************************************************************
void PD_DutIoTest::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "PD_DutIoTest::UpdateCharParams(const utl_IPinML& iPins)" << 
                     std::endl;
}

//*************************************************************************
// DUT IO Test
//*************************************************************************

//*************************************************************************
// Check Finger board
//*************************************************************************
bool CheckFingerBoard(const utl_IPinML& iPins)
{
  bool status=true;
  string fbName      = "LTXC_PD1_Finger_Board";
  string alt_fbName  = "LTXC_FB_PD1x";

  if (isSim()) {
    return status;
  }

  // Get Slot of the board being tested
  std::vector<int> vSlot;
  std::map<int, std::string> fbsInstalled;
  DiagSupportLib::GetTargetLocation(vSlot);
  if (vSlot.size() < 1) {
    GenericDlog::DLogFailMessage(-1,0,0,"No slot found","");
    return false;
  }

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  // Loop on all slots of the board being tested
  for (int i=0; i<vSlot.size(); ++i) {
    int iSlot = vSlot[i];
    int module;
    translator.systemSlot2physicalCageSlot(iSlot, module);
    //DIAG_DEBUG("Slot", iSlot);

    vector<std::string> fbNameList = { fbName, alt_fbName };
    if (DCVAPI::DiagSupportAPI::rightFingerBoard(Phx_digitalUtils::
        getMainStreet(module), iSlot, fbNameList) == false) 
    {
      std::ostringstream buff;
      buff << " " << fbName.c_str() << " or " << alt_fbName.c_str() << " PN 974-1635.";
      GenericDlog::DLogFailMessage(iSlot, 0, 0, "Finger board does not "
            "match what the test expects", buff.str().c_str());
      return false;
    }
  }

  return status;
}

//*************************************************************************
// PD_DutIoTest::Execute()
//*************************************************************************
LTXC::DCVAPI::DiagStatus PD_DutIoTest::Execute(const utl_IPinML& iPins)
{
    int		test_id	= 0;
    bool	status	= true;

    GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    //=====================================================
    // Init and Setup
    //=====================================================
    GetParams();

    // Check Finger board
    status &= CheckFingerBoard(iPins);
    if (!status) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    int	     index;
    int      measIdx;
    int	     pin_count = iPins.GetNumPins();
    PinML    AllPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
    PinGroupFilter filterByPinForce(iPins, 8, 7); // select one out of 8 pins starting on pin 7
    utl_IPinML ForceIPinML(filterByPinForce.PinMLGroup());
    PinML    ForcePinML = UTL_GetPinMLFromPgid(ForceIPinML.GetPgid());

    FloatM1D forceVal(pin_count, FORCE_VALUE);
    FloatM1D zeroVal(pin_count, 0.0);
    FloatM1D simVal(pin_count);
    FloatM1D meas(pin_count, 0.0);

    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;
    std::map<int, Cosmos::BitMask> useDefaultsSave;
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        useDefaultsSave[slot] = calData.useDefaults; // save the previous default value
        calData.useDefaults = 
            (1 << PD::PDCalData::PPMU_FV) |
            (1 << PD::PDCalData::PPMU_MV);
    }
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());

    // Setup expected value array
    utl_IPinMLIter pinIter(iPins.Begin());
    for (index = 0; !pinIter.End(); ++index, ++pinIter)
    {
        int limit_idx;
        int chanId(pinIter->GetTesterBusResourceItem().getInstrRelativeId());
        limit_idx = chanId % TEST_POINTS;
        simVal[SITE_1][index] = expected_val[limit_idx];
    }

    // initialing all pins
    VI.ForceV(AllPins, zeroVal);    // force 0V on all pins
    VI.Disconnect(AllPins);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.ClearMeasurements(AllPins);

    PDDcvUtil::ConnectToDut(iPins, true);

    VI.SetSource(ForcePinML, VI_SOURCE_LOAD_CONTINUITY);
    VI.Connect(ForcePinML, VI_TO_DUT, VI_MODE_LOCAL);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.ForceV(ForcePinML, forceVal); // force 9V on pins: 7, 15, 23, ...

    FloatS timeout(0.1);
    VI.SetTimeout(timeout);
    VI.SetMeasureSamples(AllPins, SAMPLE_COUNT);
    VI.SetMeasureDelay(AllPins, 10e-6);
    VI.MeasureVAverage(AllPins, meas, simVal);

    index = 0;
    for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
    {
        int  limit_idx;
        int  slot_id = pinIter->GetBoardSlot();
        int chanId(pinIter->GetTesterBusResourceItem().getInstrRelativeId());
        bool check;

        limit_idx = chanId % TEST_POINTS;
        check = GenericDlog::DLog(
            test_id + 10 * limit_idx,
            slot_id,
            chanId, 
            meas[SITE_1][index],
            expected_val[limit_idx],
            low_limit[limit_idx],
            high_limit[limit_idx],
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_VOLT, "" );

        status &= check;
        index++;
    }

    VI.ForceV(ForcePinML, zeroVal);
    VI.Disconnect(AllPins);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.ClearMeasurements(AllPins);

    PinGroupFilter filterByPinVcom(iPins, 80, 0); // select one out of 80 pins starting on pin 0
    utl_IPinML VcomIPinML(filterByPinVcom.PinMLGroup());
    PinML    VcomPinML = UTL_GetPinMLFromPgid(VcomIPinML.GetPgid());

    PinGroupFilter filterByPinLeak(iPins, 80, 1); // select one out of 80 pins starting on pin 1
    utl_IPinML LeakIPinML(filterByPinLeak.PinMLGroup());
    PinML    LeakPinML = UTL_GetPinMLFromPgid(LeakIPinML.GetPgid());

    PDDcvUtil *dcvUtil(PDDcvUtil::getInstance());
    status &= dcvUtil->connectVcomtoCalBus(iPins, PDDcvUtil::VCOM_DISCONNECT);
    status &= dcvUtil->connectVcomtoCalBus(LeakIPinML, PDDcvUtil::VCOM_CONNECT);

    // Program DAC A  to 0.0V
    VI.SetSource(VcomPinML, VI_SOURCE_LOAD_CONTINUITY);
    VI.Connect(VcomPinML, VI_TO_DUT, VI_MODE_LOCAL);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.ForceV(VcomPinML, zeroVal); // force 0V on pins: 0, 80, 160, and 240

    // Program DAC B to 4.0V
    VI.SetSource(LeakPinML, VI_SOURCE_LOAD_LEAKAGE);
    VI.Connect(LeakPinML, VI_TO_DUT, VI_MODE_LOCAL);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY
    VI.ForceV(LeakPinML, 4.0); // force 4V on pins: 1, 81, 161, and 241

    VI.SetMeasureSamples(VcomPinML, SAMPLE_COUNT);
    VI.SetMeasureDelay(VcomPinML, 10e-6);
    VI.MeasureVAverage(VcomPinML, meas, simVal);

    Core::Resource rsrc(VcomIPinML.GetFilteredTesterBusResource());
    measIdx = 0;
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        bool vcom4Status(false);
        index = 0;
        for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++index, ++measIdx, ++rItr) {
	    int  slot_id = (*rItr).getSlotId();
	    int  chanId = (*rItr).getInstrRelativeId();
            bool check;

            if ((index + 1) < VCOMP_TEST_POINTS) {
                check = GenericDlog::DLog(
                    test_id + TEST_ID_VCOM_START + 10 * index,
                    slot_id,
                    chanId, 
                    meas[SITE_1][measIdx],
                    expectedVcom[index],
                    loLimitVcom[index],
                    hiLimitVcom[index],
                    DCV::DLOG_SCALE_AUTO,
                    DCV::DLOG_UNIT_VOLT,
                    msgVcom[index]);
                vcom4Status |= check;
                status &= check;
            } else {
                check = GenericDlog::DLog(
                    test_id + TEST_ID_VCOM_START + 10 * index,
                    slot_id,
                    chanId, 
                    (vcom4Status ? 1 : 0),
                    expectedVcom[index],
                    loLimitVcom[index],
                    hiLimitVcom[index],
                    DCV::DLOG_SCALE_AUTO,
                    DCV::DLOG_UNIT_NONE, 
                    msgVcom[index]);
                status &= check;
            }
        }
    }
    status &= dcvUtil->connectVcomtoCalBus(iPins, PDDcvUtil::VCOM_DISCONNECT);
    
    VI.ForceV(LeakPinML, zeroVal); // force 0V on pins: 1, 81, 161, and 241
    VI.Disconnect(AllPins);
    hwc.usDelay().wait(); // status poller SWITCH_BUSY

    PDDcvUtil::ConnectToDut(iPins, false);

    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        calData.useDefaults = useDefaultsSave[slot];
    }

    if (!status) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

