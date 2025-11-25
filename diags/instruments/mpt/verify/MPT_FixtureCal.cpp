//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017-2018 by LTX-Credence, Milpitas, California.                    //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_FixtureCal.cpp
// Description:
//             Implementation of MPT fixture cal
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "MPT_FixtureCal.h"  //class definition.
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs

// These header files include various API's useful for diagnostics.
#include "dev/PinGroupFilter.h"

#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "dcvFindLib.h"   // getPatternFilePath

#include "genericDlog.h"              // for GenericDlog::
#include "MPT_Verify_TestID_Registry.h"  // for MPT_cal_Registry


#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"

#include "support_lib/port_support/PortRsrcIter.h"


using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;  //for DLOG
using namespace PHX_MP1;  //for MP1_TcalFB

using namespace LTXC::PHX_MP1::SEG1::PAT;

//#define SHOW_DEBUG
#ifdef SHOW_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

namespace
{

    const signed int PIN_FAIL_MAX = 1024; //(PE_CAL_FAIL_CNT_FAIL_CNT >> PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET) + 1;  //1024

    enum { compFD = 0, compFEA = 1 };

    //test IDs
    const int COMP_ALL_FAILS_TID = 1000;
    const int COMP_INIT_FAILS_TID = 2000;
    const int COMP_PORT_DLY_CM_TID = 3000;
    const int COMP_PORT_DLY_FINAL_TID = 4000;
    const int COMP_PIN_FD_DLY_FINAL_TID = 5000;
    const int COMP_PIN_FEA_DLY_FINAL_TID = 6000;
    const int COMP_CAL_RX_BIT_CEL_CALC_TID = 7000;

    const int COMP_DEBUG_TID = 100;

    //char param vars
    unsigned int COMP_ALIGN_RTD = 39;    //39 is for MPAT 123

    //DEBUG_BIT char param settings
    const unsigned int COMP_DEBUG_DUMP_PINS = 0x1;
    const unsigned int COMP_DEBUG_DUMP_PORT_INIT   = 0x2;
    const unsigned int COMP_DEBUG_DUMP_PORT_SEARCH = 0x4;
    const unsigned int COMP_DEBUG_DUMP_PORT_INTER  = 0x8;
    const unsigned int COMP_DEBUG_DUMP_PORT_FINAL = 0x10;  //16
    const unsigned int COMP_DEBUG_DUMP_PIN_INIT   = 0x20;  //32
    const unsigned int COMP_DEBUG_DUMP_PIN_FAIL1  = 0x40;  //64
    const unsigned int COMP_DEBUG_DUMP_PIN_FAIL2  = 0x80;  //128
    const unsigned int COMP_DEBUG_DUMP_PIN_FINAL  = 0x100;  //256
    const unsigned int COMP_DEBUG_INT_CHECK = 0x200;  //512
    const unsigned int COMP_DEBUG_CHAR_BP         = 0x400;  //1024
    const unsigned int COMP_DEBUG_DUMP_PORT_OFFSET = 0x800;  //2048
    const unsigned int COMP_DEBUG_VRF_INFO        = 0x1000;  //4096
    const unsigned int COMP_DEBUG_RX_BITCELL      = 0x2000;  //8192
    const unsigned int COMP_DEBUG_DUMP_FD_FEA = 0x8000;  //32768

   char dlogMsg[128];

    enum
    {
       COARSE_STEP = 0,
       MED_STEP,
       FINE_STEP,
       MAX_STEP
    };

    const unsigned EXPECT_FAILS = 30;



    const unsigned int RX_PORT2PORT_DEFAULT = 0x333;  //approx 1nS
    const unsigned int RX_PORT2PORT_START = 0x0;
    const unsigned int RX_PORT2PORT_MAX = 0x1000;  //approx 5nS
    const unsigned int RX_T0_OFFSET_CM_MAX = 0xFFFF;  //approx 80nS

    const double COMP_ALIGN_COMP_LEVEL = 2.25;    // compare at 75% of Vswing for TDR
    const double COMP_ALIGN_VIH_PULSE = 3.00;
    const double COMP_ALIGN_VIL_LEVEL = 0.00;
    const double COMP_ALIGN_VTT_LEVEL = COMP_ALIGN_COMP_LEVEL;

    MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());
    MP1SetPeriod *mp1SetPer(MP1SetPeriod::instance());

    double timeSysLSB = 1.220703125e-12;   // in seconds

    // Key is slot, channel, and VOH flag.  Second is the TDR measurement at
    // that VOH level.  VOH is stored as an int (enum, 0 == incident, 1 ==
    // reflected), to avoid rounding error.
    typedef enum {
        incidentEdge = 0,
        reflectedEdge = 1
    } edgeType;
    typedef std::tuple<int,int,edgeType> mapkey;
    typedef std::map<mapkey, double> tdrPerPinMap;
    typedef tdrPerPinMap::iterator tdrMapItr;
    tdrPerPinMap tdrPerPin;

    unsigned int capMemAddr=0;
    unsigned int capMemDepth=0;

    // global (all pins timing knob) search result for RX timing
    double cmpLevel = -9.999;

    // wait for a hardware-synchronized delay.
    // Args:
    //   rsrc - resources (channels or slots) that need the delay
    //   dly  - delay in microseconds
    void hdwDelay(Core::Resource rsrc, unsigned dly)
    {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            const Core::ResourceItem &rItem((*sItr).getFirstResourceItem());
            // need to get the regBus for the current slot & segment
            Core::RegisterBus &regBus(rItem.getRegisterBus());
            Core::Register &reg(hwc.getRegister());
            reg.setRegisterBus( regBus );
            hwc.usDelay() |= reg.getTag(dly).get();
        }
        hwc.usDelay().wait();  // wait for queued delays on all segments
    }

    // Channels to skip for fixture cal.  The negative side of each
    // differential pair is skipped, and there are also some pins that are
    // disabled for user patterns.
    std::set<int> skipList = {9, 11, 21, 23, 33, 35, 45, 47,
        57, 59, 68, 69, 71, 80, 81, 83};

};



MPT_FixtureCal::MPT_FixtureCal()
{
    debugEnable = false;
}

// TODO:  needs to be cleaned up.
void MPT_FixtureCal::initPinGroups(const utl_IPinML& iPins)
{
    int chNum, slotNum, grpNum = 0;

    //look for loadboard(s) and finger card(s)
    Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());

    for(Core::SlotRsrcIter slotItr(slotRsrc); !slotItr.atEnd(); ++slotItr)
    {
    slotNum = slotItr.getSlotId();
    int modNum = (slotNum < 32) ? 0 : 1;

    if (debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_PINS))
        printf("slot = %d, modNum = %d\n", slotNum, modNum);

    }

    std::set<int> chSlotSet;
    //Populate rsrc from iPins
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    //Iterate over the IPinML to build a sub-groups
    for (utl_IPinMLIter tempIter (iPins.Begin()); !tempIter.End(); ++tempIter)
    {
    slotNum = rsrc.getSlotId();
    chNum = rsrc.getInstrRelativeId();

    //Shift slot to upper 16 bits so our set contains slot | channel in UPPER | LOWER 16 bits
    int slotGrpNum = (slotNum << 16) | (chNum);

    if (chSlotSet.find(slotGrpNum) == chSlotSet.end())
    {
        // we don't want to add the channel if it has been added before
        PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
        if (tempPinM.ValidPin())
        {
            // Add the pin to the 2 pin groups.
            grpNum = (chNum % MAX_CHANNELS_PER_BOARD_MP1) / MAX_CHANNELS_PER_PORT_MP1;
            pinDelayGroups_PinMl[grpNum] += tempPinM;
            slotGroups_PinMl[grpNum] += tempPinM;
        }
    }
    chSlotSet.insert(slotGrpNum);
    }  //end pin group setup loop


    //   //Copy pin groups into structures
    for (int grpCnt = 0; grpCnt < MAX_PORT_PER_BOARD_MP1; grpCnt++)
    {
    slotGroups[grpCnt].pinSet = UTL_GetInternalPinML(slotGroups_PinMl[grpCnt]);
    pinDelayData[grpCnt].pinSet = UTL_GetInternalPinML(pinDelayGroups_PinMl[grpCnt]);
    }

    // ========== End of pin group creation ==========
}  //MPT_FixtureCal::initPinGroups


static bool SeqSetup(Core::Resource &rsrc)
{
  bool status=true;

  //----------------------------------------------------
  // Sequencer setup
  //----------------------------------------------------
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    reg.setResource(*rItr);

    reg.write(CGEN_CSR, CGEN_CSR_HARD_RST);

    //Disable force mode if in effect
    reg.write(PE_TX_FRC_MODE, 0);
    reg.write(PE_TX_FRC, 0);

    // Halt the CPU and turn off AUX_MEM, clear the error bits
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
                        VGEN_CSR_AUX_MEM_LB_WE |
                        VGEN_CSR_AUX_MEM_LEN_WE);

    //Set up data capture
    reg.write(CGEN_INPUT_FILT_CSR,
          CGEN_INPUT_FILT_CSR_QUAL_WE                |
          0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // disable FC
          2 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC range set by SEQ
          CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
          2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
          1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

    reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
    reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);

    reg.write(CSC_DATA_PTR, 0);
    reg.write(CGEN_DATA_LEN, 2720);  // limit how many vectors to capture -- data capture
  }

  return status;
}

void MPT_FixtureCal::loadPat(const utl_IPinML& iPins)
{
    Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());

    std::string fileName;
    fileName = GetPatternFilePath("mpt","fixtureCal.pat");

    Core::Resource rsrcs;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, slotRsrc);

    SeqSetup(slotRsrc);
    loader->load(fileName.c_str(), hwc, true);
}

void MPT_FixtureCal::startPat(LTXC::Core::HWContext &hwc, char const *seqName)
{
    Core::Resource rsrc(hwc.getResource());
    Core::Register  &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
    reg.setResource(*rItr);

    reg.write(CGEN_CSR, CGEN_CSR_HARD_RST);

    // Halt the CPU and turn off AUX_MEM, clear the error bits
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
          VGEN_CSR_AUX_MEM_LB_WE |
          VGEN_CSR_AUX_MEM_LEN_WE);

    //Set up FAIL capture
    reg.write(CGEN_INPUT_FILT_CSR,

          CGEN_INPUT_FILT_CSR_QUAL_WE                |
          0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // FC disabled
          1 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC mode always
          CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
          2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
          1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

    reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
    reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);

    reg.write(CSC_DATA_PTR, capMemAddr);
    reg.write(CGEN_DATA_LEN, capMemDepth);  // limit how many vectors to capture
    }

    Core::SegmentRsrcIter rItr(rsrc);
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    //                          timeout, doStartBurst
    loader->start(seqName, hwc, 0,     true);
}

void MPT_FixtureCal::stopPat(LTXC::Core::HWContext &hwc)
{
    loader->abort(hwc);
}

// Use the PE comparator to determine the actual driver levels.  Although
// levels calibration is a pre-requisite to fixture cal, the actual levels
// seen at the PE inputs and outputs when running a 533 MHz pattern are not
// the same as the static DC levels.  This routine varies the comparator
// threshold and runs a pattern to find the actual level(s).
double MPT_FixtureCal::levelSearch(const utl_IPinML& iPins)
{
#if 0
    // TODO:  Level search is under construction.

    // search limits for finding VIL
    double vohInc =  0.0;
    double vohMin = -0.10;
    double vohMax =  0.50;

    //Set once here - used for whole function
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    MP1SetPeriod *mp1per = MP1SetPeriod::instance();

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());  //Used in resource loop
    Core::Resource firstRsrc =rsrc.getFirstResourceItem();

    PinML  tempPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
    DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetLoadMode(tempPinML, DIGITAL_LD_MODE_OFF);

    // Using the calibrated timing of the instrument, sweep the comparator
    // level from min to 0.5V (or TBD), until the 50% fail transition is found.
    // With the fixture cal pattern, a max of 30 fails is possible, so as VOH
    // increases above the dynamic VIL, the fail count should drop toward
    // zero.

    reg.setResource(rsrc);  //Set resource for current slot

    if (!simMode)
    { hdwDelay(rsrc, 2000); } //10mS

    {
        //for (int srchLoop = 0; srchLoop < 3; srchLoop++)  // coarse, med, fine
        // Do just the coarse search using RX_T0_OFFSET_CM.  We'll use
        // RX_PORT2PORT_DESKEW later to do the fine / medium search.
        for (int srchLoop = 0; srchLoop < 1; srchLoop++) {
            // Coarse / medium / fine
            switch(srchLoop) {
            case 0: vohInc = 0.1; break;
            case 1: vohInc = 0.01; break;
            default: vohInc = 0.001;
            }


            {
                if (!simMode)
                {
                    //Wait after setup
                    hdwDelay(rsrc, 2000);  //10mS

                    Core::HWContext::ResourcePusher patPush(hwc, rsrc);
                    if (capMemDepth > 0) {
                        mp1per->setupCaptureMemory(hwc, capMemAddr, capMemDepth);
                    }
                    startPat(hwc, "myCompSeq10");
                    hdwDelay(rsrc, 2000);  //10mS
                    {
                        //__HACK__HACK__  have to re-execute the first time
                        if (capMemDepth > 0) {
                            mp1per->setupCaptureMemory(hwc, capMemAddr, capMemDepth);
                        }
                        startPat(hwc, "myCompSeq10");
                        hdwDelay(rsrc, 2000);  //10mS
                    }
                }

                bool allDone = false;
                unsigned tryNum = 0;
                //Iterate over all pins
                for (Core::RsrcItemIter chItr(rsrc); !chItr.atEnd(); ++chItr) {
                    for (double voh = vohMin; voh < vohMax; ) {
                        // Start with allDone == true, if any pin has not
                        // found a transition, then set it to false.
                        allDone = true;
                        int chan = chItr.getInstrRelativeId();
                        int slot = chItr.getSlotId();
                        if (showDebug)
                            printf("Checking slot %d chan %d for first fail at VOH of %g, increment = %g\n", slot, chan, voh, vohInc);

                        int modChan = chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
                        int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;

                        //For ports 0 - 4 neither pin 9 or 11 have a RX connection from the PEIC to MPAT
                        if (skipList.find(chan) != skipList.end())
                            continue;

                        do {
                            reg.setResource(*chItr);  //Set resource for current pin
                            // TODO:  speed this up; call digital property manager instead of generic driver.
                            utl_PinSRec const & pinRec = utl_PinSRec::Lookup((*chItr).getFirstResourceItem());
                            PinML  tempPinML = UTL_GetPinMLFromPgid(pinRec.GetPgid());
                            DIGITAL.SetVoh(tempPinML, COMP_ALIGN_COMP_LEVEL);
                            startPat(hwc, "myCompSeq10");
                            hdwDelay(*chItr, 2000);  // usec
                            reg.setResource(*chItr);
                            int failCnt = reg.read(PFC_FAIL_CNT);
                            if (failCnt > (30/2))
                            {
                                // If failCnt > 10, VOH for this pin is still
                                // below VIL (recall max fails == 30).
                                // Continue searching.
                                allDone = false;
                                if (showDebug)
                                {
                                    snprintf(dlogMsg, sizeof(dlogMsg), "DEBUG: %d fails found at VOH = %g, increment = %g", failCnt, voh, vohInc);
                                    DCV::GenericDlog::DLog(COMP_ALL_FAILS_TID,        //const int testID
                                                           slot,        //const int slot
                                                           chan,        //const int channel
                                                           failCnt,       //value
                                                           10,        //expected
                                                           0,      //loLimit
                                                           30,      //hiLimit
                                                           DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                                                           DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
                                                           dlogMsg,  //const char *comment
                                                           0);  //const int numDigits=6,
                                }
                                voh += vohInc;
                                DIGITAL.SetVoh(tempPinML, COMP_ALIGN_COMP_LEVEL);
                            }
                            else
                            {
                                if (tryNum == 0)
                                {
                                    snprintf(dlogMsg, sizeof(dlogMsg), "Found less than max fails in first iteration: VOH = %g, increment = %g - removing pin from set!", voh, vohInc);
                                    DCV::GenericDlog::DLog(COMP_ALL_FAILS_TID,        //const int testID
                                                           slot,        //const int slot
                                                           chan,        //const int channel
                                                           failCnt,       //value
                                                           30,        //expected
                                                           30,      //loLimit
                                                           30,      //hiLimit
                                                           DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                                                           DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
                                                           dlogMsg,  //const char *comment                                   
                                                           0);  //const int numDigits=6,
                                    // TODO:  remove pin from OK list.
                                    // pinDelayData[slot].pinOK[chan] = false;
                                }
                                else
                                {
                                    pinDelayData[slot].pinDone[chan] = true;
                                    pinDelayData[slot].rx_t0_offset_cm[chan] = voh;
                                    edgeType cmpFlag = incidentEdge;
                                    tdrPerPin[make_tuple(slot, chan, cmpFlag /*cmpFlag*/)] = voh;
                                    if (showDebug)
                                        cout << "set tdrPerPin = " << voh << endl; 
                                    if (showDebug)
                                        cout << "set tdrPerPin = " << tdrPerPin[make_tuple(slot, chan, cmpFlag)] << endl;
                                    allDone = true;
                                    snprintf(dlogMsg, sizeof(dlogMsg),
                                        "PFC_FAIL_CNT check for NOT max fails, VOH = %g, increment = %g",
                                        voh, vohInc);
                                    DCV::GenericDlog::DLog(COMP_INIT_FAILS_TID,        //const int testID
                                                           slot,        //const int slot
                                                           chan,        //const int channel
                                                           failCnt,       //value
                                                           10,            //expected
                                                           0,             //loLimit
                                                           30,            //hiLimit
                                                           DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                                                           DCV::DLOG_UNIT_INT,    //const DCV::DLOG_UNIT_ENUM   baseUnit
                                                           dlogMsg,  //const char *comment
                                                           0);  //const int numDigits=6,
                                }
                            }
                            ++tryNum;
                        } while ((!allDone) && (voh < 0.51));
                    }  // for voh
                }  //rsrc iter
            }  //pinseed loop
        }  //search loop

// end of RX_T0_OFFSET_CM search

    }
#endif
    return 0.0;
}

//
//MPT_FixtureCal::measPortSkew
//
// Measure each pin using RX_T0_OFFSET_CM as the coarse knob.
// Measure by pin, not by port.
//
//Extenal loop is across all instrument groups (ports)
//    slotGroups is:
//         group 0 (chan  0..11,  84..95, etc. of each slot) on all installed slots
//         group 1 (chan 12..23,  96..107, etc. of each slot) on all installed slots
//         etc.
//       There will only be one set of pins active per board at any one time.
//
//Intenal loop loops across slots and this is where the actual measurements are made.

//
//Setup:
//
// 1) Set RX_T0_OFFSET_CM to 0xA00
// 2) Set RX_PORT2PORT_DESKEW to 0x333 (approx 1nS)
// 3) Set up all pins in all ports to pulse from 0.25V to 2.75V.  Since
//    we have the TCAL finger card installed this creates a compound
//    pulse on each port.
// 4) Set the first pin in each port to terminate to a VIH value of 1.5V.
//    This is the pin that will be used to examine the compound pulse.
//
//Cal Steps:
//
// 1) Increase RX_T0_OFFSET_CM until any one pin on any port starts to transition
//    from a ALL_FAILS to NOT ALL_FAILS as seen in PFC_FAIL_COUNT for the first pin
//    of each port.   The number of 1s (fails) is determined by how many repeats are
//    in the pattern.
//
// 2) Now move RX_PORT2PORT_DESKEW until the last pin on each port shows 50% fails
//
//
// Args:
//   iPins   - pins to calibrate
//   voh     - comparator threshold (in volts)
//   cmpFlag - 0 == incident edge, 1 == reflected edge
LTXC::DCVAPI::DiagStatus MPT_FixtureCal::measPortSkew(const utl_IPinML& iPins, int intCmpFlag)
{
    int retStatus = DCVAPI::DIAGSTATUS_NO_STATUS;
    edgeType cmpFlag = static_cast<edgeType>(intCmpFlag);

    //Set once here - used for whole function
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    MP1SetPeriod *mp1per = MP1SetPeriod::instance();

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());  //Used in resource loop
    Core::Resource firstRsrc =rsrc.getFirstResourceItem();

    PinML  tempPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
    //set all pins in all groups to pulse
    DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetLoadMode(tempPinML, DIGITAL_LD_MODE_OFF);

    //loop over all ports and init RX_PORT2PORT_DESKEW
    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
        int slot = portItr.getSlotId();
        Core::Resource firstChan((*portItr).getFirstResourceItem());
        int chan = firstChan.getInstrRelativeId();
        int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
        slotGroups[portNum].dlogDone[slot] = false;

        reg.setResource(firstChan);  //Set resource for current port
        // RX_PORT2PORT_DESKEW resources=0,12..83    0 to 5.0nsec in 1.22psec steps
        reg.write(RX_PORT2PORT_DESKEW, RX_PORT2PORT_DEFAULT);  //Approx 1nS

        Core::HWContext::ResourcePusher slipPush1(hwc, *portItr);  //Populate hwc with slotItr contents
        mp1SetPer->check4UiSlip(hwc);

        for(Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
        {
            int slot = chItr.getSlotId();
            int chan = chItr.getInstrRelativeId();

            reg.setResource(*chItr);  //Set resource for current port

            reg.write(PIN_STATE, PIN_STATE_CMP_EN | PIN_STATE_CMP_EN_WE);  //enable fail counting
            // Set pinOK = true only on the first pass (incident edge).  If
            // there's a problem on the 1st pass, we don't want to set it true
            // again on the 2nd pass.
            if (cmpFlag == incidentEdge)
                pinDelayData[slot].pinOK[chan] = true;
            pinDelayData[slot].pinDone[chan] = false;
        }
    }  //Port Itr

    //Increase RX_T0_OFFSET_CM until any pin on any port shows a change in
    //PFC_FAIL_CNT.  This is currenly set up to expect max fails (30) to start
    //with.  If we need to start with 0 fails, change failExp init value.  To
    //reiterate, we are not looking for a specific fail count, just something
    //other than our original failExp value.
    //
    //Because of the nature of the test, i.e. looking for the first transition
    //over multiple ports on a card, we cannot do a binary search.  Instead
    //we do a multi-phase linear search.  There are three step sizes: 256, 64,
    //and 16.

    unsigned cmDly =  0x500;

    reg.setResource(rsrc);  //Set resource for current slot
    reg.write(RX_T0_OFFSET_CM, cmDly);  // 0 to 80 nsec in 1.22psec steps
    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);  //Populate hwc with slotItr contents
    mp1SetPer->check4UiSlip(hwc);

    if (!simMode)
    { hdwDelay(rsrc, 2000); } //10mS


    int cmInc = -1;
    int previousCmInc = -1;
    // Do just the coarse search using RX_T0_OFFSET_CM.  We'll use
    // RX_PORT2PORT_DESKEW later to do the fine / medium search.
    for (int srchLoop = 0; srchLoop < 3; ++srchLoop) {
        // Coarse / medium / fine
        previousCmInc = cmInc;
        switch(srchLoop) {
        case 0: cmInc = 0x100; break;
        case 1: cmInc = 0x40; break;
        default: cmInc = 0x10;
        }

        if (!simMode)
        {
            //Wait after setup
            hdwDelay(rsrc, 2000);  //10mS

            Core::HWContext::ResourcePusher patPush(hwc, rsrc);
            if (capMemDepth > 0) {
                mp1per->setupCaptureMemory(hwc, capMemAddr, capMemDepth);
            }
            startPat(hwc, "myCompSeq10");
            hdwDelay(rsrc, 2000);  //10mS
            {
                //__HACK__HACK__  have to re-execute the first time
                if (capMemDepth > 0) {
                    mp1per->setupCaptureMemory(hwc, capMemAddr, capMemDepth);
                }
                startPat(hwc, "myCompSeq10");
                hdwDelay(rsrc, 2000);  //10mS
            }
        }

        bool allDone = false;
        //Iterate over all pins
        for (Core::RsrcItemIter chItr(rsrc); !chItr.atEnd(); ++chItr)
        {
            // Start with allDone == true, if any pin has not
            // found a transition, then set it to false.
            allDone = true;
            int slot = chItr.getSlotId();
            int chan = chItr.getInstrRelativeId();
            if (srchLoop == 0) {
                // For the first search step, choose search start point based
                // on empirical values for known Voh levels.
                if (cmpFlag == incidentEdge)
                    cmDly = 0x1900;
                        // I saw search result of 0x1680 on systst05
                else if (cmpFlag == reflectedEdge)
                    cmDly = 0x2000;
                else {
                    stringstream buff;
                    buff << "MP1 Fixture Cal:  edge type " << cmpFlag << " unknown, " <<
                        __FILE__ << " line " << __LINE__ ;
                    DCV::GenericDlog::DLogFailMessage(slot, chan, 0, buff.str().c_str(), "");
                }
            }
            else {
                // For 2nd and subsequent search steps, back off slightly from
                // previous search result.  This avoids incorrect search
                // decisions due to jitter.
                cmDly = pinDelayData[slot].rx_t0_offset_cm[chan] - 2*previousCmInc;
                pinDelayData[slot].pinDone[chan] = false;
            }
            if ((chan < 0) || (chan > 83)) {
                stringstream buff;
                buff << "MP1 Fixture Cal:  channel " << chan << " out of range, " <<
                    __FILE__ << " line " << __LINE__ ;
                DCV::GenericDlog::DLogFailMessage(slot, chan, 0, buff.str().c_str(), "");
            }
            if (pinDelayData[slot].pinDone[chan] == true) 
                continue;
            if (pinDelayData[slot].pinOK[chan] == false) 
                continue;

            //For ports 0 - 4 neither pin 9 or 11 have a RX connection from the PEIC to MPAT
            if (skipList.find(chan) != skipList.end())
                continue;

            if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
                printf("Checking slot %d chan %d for first fail at CM delay of 0x%X, increment = %d\n", slot, chan, cmDly, cmInc);

            unsigned tryNum = 0;
            do {
                reg.setResource(*chItr);  //Set resource for current pin
                reg.write(RX_T0_OFFSET_CM, cmDly);
                // Program RX_PORT2PORT_DESKEW to 12 psec, so when
                // the fine search is done later, it will start at
                // zero and be assured to start in the failing region.
                unsigned const rx_port2port_offset = 10;
                reg.write(RX_PORT2PORT_DESKEW, rx_port2port_offset);
                Core::HWContext::ResourcePusher slipPush4(hwc, *chItr);
                mp1SetPer->check4UiSlip(hwc);
                if ((capMemDepth > 0) && (tryNum == 0)) {
                    mp1per->dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
                }
                startPat(hwc, "myCompSeq10");
                hdwDelay(*chItr, 2000);  //10mS
                reg.setResource(*chItr);
                int failCnt = reg.read(PFC_FAIL_CNT);
                if (failCnt == EXPECT_FAILS)
                {
                    // If failCnt == 30, this pin has not found
                    // its transition point.  Continue searching.
                    pinDelayData[slot].pinDone[chan] = false;
                    allDone = false;
                    if (debugPrint() & COMP_DEBUG_DUMP_PORT_SEARCH)
                    {
                        snprintf(dlogMsg, sizeof(dlogMsg), "DEBUG: max fails found at RX_T0_OFFSET_CM = 0x%X, increment = %d", cmDly, cmInc);
                        DCV::GenericDlog::DLog(COMP_ALL_FAILS_TID,        //const int testID
                                               slot,        //const int slot
                                               chan,        //const int channel
                                               failCnt,       //value
                                               10,        //expected
                                               0,      //loLimit
                                               EXPECT_FAILS,      //hiLimit
                                               DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                                               DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
                                               dlogMsg,  //const char *comment
                                               0);  //const int numDigits=6,
                    }
                    cmDly += cmInc;

                    if (cmDly >= RX_T0_OFFSET_CM_MAX) {
                        pinDelayData[slot].pinOK[chan] = false;
                        if (showDebug)
                          cout << "exceeded range of RX_T0_OFFSET_CM, slot " <<
                            slot << " chan " << chan << endl;
                        allDone = true;
                    }

                    reg.write(RX_T0_OFFSET_CM, cmDly);
                    Core::HWContext::ResourcePusher slipPush4(hwc, *chItr);  //Populate hwc with slotItr contents
                    mp1SetPer->check4UiSlip(hwc);
                }
                else
                {
                    if ((tryNum == 0) /*&& (srchLoop == 0)*/ )
                    {
                        snprintf(dlogMsg, sizeof(dlogMsg), "PFC_FAIL_CNT found less than max fails in first iteration: RX_T0_OFFSET_CM = 0x%X, increment = %d - removing pin from set!", cmDly, cmInc);
                        DCV::GenericDlog::DLog(COMP_ALL_FAILS_TID,        //const int testID
                                               slot,        //const int slot
                                               chan,        //const int channel
                                               failCnt,       //value
                                               EXPECT_FAILS,        //expected
                                               EXPECT_FAILS,      //loLimit
                                               EXPECT_FAILS,      //hiLimit
                                               DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                                               DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
                                               dlogMsg,  //const char *comment                                   
                                               0);  //const int numDigits=6,
                        pinDelayData[slot].pinOK[chan] = false;
                    }
                    else
                    {
                        pinDelayData[slot].pinDone[chan] = true;
                        pinDelayData[slot].rx_t0_offset_cm[chan] = cmDly;
                        tdrPerPin[make_tuple(slot, chan, cmpFlag)] = cmDly*timeSysLSB;
                        if (showDebug)
                            cout << "set tdrPerPin = " << cmDly*timeSysLSB << endl; 
                        // Also, account for the 10 LSB (12 psec)
                        // offset in RX_PORT2PORT_DESKEW.
                        tdrPerPin[make_tuple(slot, chan, cmpFlag)] -= rx_port2port_offset*timeSysLSB;
                        if (showDebug)
                            cout << "set tdrPerPin = " << tdrPerPin[make_tuple(slot, chan, cmpFlag)] << endl;
                        allDone = true;
                        snprintf(dlogMsg, sizeof(dlogMsg),
                            "PFC_FAIL_CNT check for NOT max fails, RX_T0_OFFSET_CM = 0x%X, increment = %d",
                            pinDelayData[slot].rx_t0_offset_cm[chan], cmInc);
                        DCV::GenericDlog::DLog(COMP_INIT_FAILS_TID,        //const int testID
                                               slot,        //const int slot
                                               chan,        //const int channel
                                               failCnt,       //value
                                               10,            //expected
                                               0,             //loLimit
                                               EXPECT_FAILS,            //hiLimit
                                               DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                                               DCV::DLOG_UNIT_INT,    //const DCV::DLOG_UNIT_ENUM   baseUnit
                                               dlogMsg,  //const char *comment
                                               0);  //const int numDigits=6,
                    }
                }
                ++tryNum;
            } while ((!allDone) && (cmDly < RX_T0_OFFSET_CM_MAX));
        }  //rsrc iter
    }  //srchLoop

    // end of RX_T0_OFFSET_CM search

    //Now that we have the common delay set, do the following:
    //
    //For cal:
    //1) Program RX_PORT2PORT_DESKEW to zero
    //1a) Set RX_T0_OFFSET_CM to the saved search result.
    //    (backup by cmInc to ensure start in failing region)
    //2) Burst the pattern
    //3) Check for fail values on all pins
    //4) Repeat step 3 for all pins
    //5) If any pin shows more than 50% fails then increment RX_PORT2PORT_DESKEW
    //6) Repeat steps 2 - 5 until all pins show less than 50% fails
    // RX_PORT2PORT_DESKEW is a per-port timing adjustment.  The reason we use
    // this as the search variable, rather than the per-pin delay verniers in
    // the PE, is because it is much more linear / accurate.

    signed int maxClkDly = -1;

    //bool allDone = true;
    //Loop over all ports and write the HW with the current delay setting for those not done

    if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
        printf("RX_PORT2PORT_DESKEW search - Examining all pins for fails\n");

    if (!simMode) {
        Core::HWContext::ResourcePusher patPush(hwc, rsrc);
        startPat(hwc, "myCompSeq10");
        { hdwDelay(rsrc, 2000); }  //10mS
    }

    //Loop over all pins and check the appropriate pin for max fails
    // Start with allDone = true, and if any pin has > 50%
    // fails, set it to false.
    //allDone = true;
    int failCnt = 0;
    int clkDly = 0;
    //Iterate over all pins
    for (Core::RsrcItemIter chItr(rsrc); !chItr.atEnd(); ++chItr) {
        int chan = chItr.getInstrRelativeId();
        int slot = chItr.getSlotId();
        if ((chan < 0) || (chan > 83)) {
            stringstream buff;
            buff << "MP1 Fixture Cal:  channel " << chan << " out of range, " <<
                __FILE__ << " line " << __LINE__ ;
            DCV::GenericDlog::DLogFailMessage(slot, chan, 0, buff.str().c_str(), "");
        }

        // The RX_T0_OFFSET_CM search (the coarse search) finished by
        // marking all pins as done.  Before running the fine search, mark
        // all pins as not done.
        pinDelayData[slot].pinDone[chan] = false;

        //For ports 0 - 4 neither pin 9 or 11 have a RX connection from the PEIC to MPAT
        if (skipList.find(chan) != skipList.end())
            continue;

        if ((pinDelayData[slot].pinOK[chan]) && (!pinDelayData[slot].pinDone[chan]))
        {
            // Back off RX_T0_OFFSET_CM slightly, to ensure we
            // start in a failing region.
            unsigned rx_t0_offset_cm = pinDelayData[slot].rx_t0_offset_cm[chan];
            rx_t0_offset_cm -= cmInc;
            tdrPerPin[make_tuple(slot, chan, cmpFlag)] -= (cmInc * timeSysLSB);
            //if (showDebug)
            if ((chan == 0) && showDebug)
                cout << "set tdrPerPin = " << tdrPerPin[make_tuple(slot, chan, cmpFlag)] << endl;
            reg.setResource(*chItr);  //Set resource for current pin
            reg.write(RX_T0_OFFSET_CM, rx_t0_offset_cm);

            for (clkDly = 0; (clkDly < RX_PORT2PORT_MAX); ) {
                if (showDebug) {
                    printf("Set RX_T0_OFFSET_CM = 0x%x, RX_PORT2PORT_DESKEW = %d\n", rx_t0_offset_cm, clkDly);
                }
                reg.setResource(*chItr);  //Set resource for current pin
                reg.write(RX_PORT2PORT_DESKEW, clkDly);
                Core::HWContext::ResourcePusher slipPush4(hwc, *chItr);
                mp1SetPer->check4UiSlip(hwc);
                if (!simMode)
                    { hdwDelay(*chItr, 100); }  //100uS
                startPat(hwc, "myCompSeq10");
                { hdwDelay(*chItr, 2000); }  //10mS

                reg.setResource(*chItr);  //Set resource for current pin
                int locFailCnt = reg.read(PFC_FAIL_CNT);

                if (debugPrint() & COMP_DEBUG_DUMP_PORT_INTER)
                {
                    printf("slot %d chan %d found pin fail value of %d for a clock delay of %d \n", slot, chan, locFailCnt, clkDly);
                }

                if (locFailCnt > (EXPECT_FAILS/2)) {
                    //If we see > 50% fails, mark port as not done and
                    //update overall done as false
                    //allDone = false;
                    ++failCnt;
                    clkDly += 0x01;
                    if (maxClkDly < clkDly)
                        maxClkDly = clkDly;
                    if (clkDly >= RX_PORT2PORT_MAX) {
                        pinDelayData[slot].pinOK[chan] = false;
                        DCV::GenericDlog::DLog(0,      //const int testID
                                               slot,      //const int slot
                                               chan,      //const int channel
                                               0,   //value
                                               1,        //expected
                                               1,         //loLimit
                                               1,        //hiLimit
                                               DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                                               DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
                                               "exceeded range of RX_PORT2PORT_DESKEW");  //const int numDigits=6,
                    }


                }  // locFailCnt > (EXPECT_FAILS/2)
                else {
                    // locFailCnt < 50% fails, search is done for this pin.
                    if (showDebug)
                        printf("First transition found on slot %d pin %d at a clock delay of 0x%X, fail cnt = %d\n",
                            slot, chan, clkDly, locFailCnt);

                    // Mark pin as done, and store the delay value.
                    pinDelayData[slot].rx_port2port_deskew[chan] = clkDly;
                    pinDelayData[slot].pinDone[chan] = true;
                    tdrPerPin[make_tuple(slot, chan, cmpFlag)] += clkDly*timeSysLSB;
                    if (showDebug)
                        cout << "set tdrPerPin = " << tdrPerPin[make_tuple(slot, chan, cmpFlag)] << endl;
                    //allDone = true;
                    snprintf(dlogMsg, sizeof(dlogMsg), "RX port-to-port search result\n");
                    DCV::GenericDlog::DLog(COMP_PORT_DLY_FINAL_TID,
                               slot,
                               chan,
                               clkDly*timeSysLSB,   //value
                               1.0e-9,        //expected
                               0,             //loLimit
                               5.0e-9,        //hiLimit
                               DCV::DLOG_SCALE_AUTO,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                               DCV::DLOG_UNIT_SEC,     //const DCV::DLOG_UNIT_ENUM   baseUnit
                               dlogMsg,  //const char *comment
                               3);       //const int numDigits=6,
                    break;  // skip to next chan
                }
            } // for clkDly
        }  // if (pinDelayData[slot].pinOK[chan]) ...
    }  // chItr

    // What is the max fixture length we must account for?
    // RX_PORT2PORT_DESKEW has only a 5ns adjustment range.

    if (maxClkDly >= 0x2000)
    {
        // The 'do' loop above exits when maxClkDly is > 0x1000.  We should never
        // get here.
        cout << "Unexpected:  maxClkDly = " << maxClkDly << endl;
        //Loop over all ports and find ports that didn't transition
        for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
        {
            int slot = portItr.getSlotId();
            Core::Resource firstChan((*portItr).getFirstResourceItem());
            int chan = firstChan.getInstrRelativeId();
            int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
            signed int &clkDly = slotGroups[portNum].clkDly[slot];

            if (!slotGroups[portNum].portDone[slot])
            {
                snprintf(dlogMsg, sizeof(dlogMsg), "RX port-to-port de-skew not found\n");
                DCV::GenericDlog::DLog(COMP_PORT_DLY_FINAL_TID,          //const int testID
                                       slot,      //const int slot
                                       chan,      //const int channel
                                       clkDly,    //value
                                       3000,      //expected
                                       768,       //loLimit
                                       0x1000,      //hiLimit
                                       DCV::DLOG_SCALE_NONE,   //const DCV::DLOG_SCALE_ENUM  displayScaling
                                       DCV::DLOG_UNIT_NONE,    //const DCV::DLOG_UNIT_ENUM   baseUnit
                                       dlogMsg,  //const char *comment
                                       0);  //const int numDigits=6,
              //break;  // do 1 port only for TDR
            }
        }  //port loop
    }  //if maxClyDly >= 0x2000

    cout << "Done with MPT_FixtureCal::measPortSkew" << endl;

    if ((retStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
        ((retStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
        ((retStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
        ((retStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
        return (DCVAPI::DIAGSTATUS_FAIL);
    else
        return (DCVAPI::DIAGSTATUS_PASS);

}  //MPT_FixtureCal::measPortSkew


LTXC::DCVAPI::DiagStatus MPT_FixtureCal::Execute(const utl_IPinML& iPins)
{
    using namespace UTL;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    GenericDlog::useRegistry(MPT_vrf_Registry);
    GenericDlog::DLogTestTitle("Fixture Cal");

    DiagSupportLib::GetCharParameter("CaptureMemAddr", capMemAddr);
    DiagSupportLib::GetCharParameter("CaptureMemDepth", capMemDepth);

    unsigned int tempInt;

    bool tempBool;
    if (DiagSupportLib::GetCharParameter("CompareCalDebug", tempBool))
        debugEnable = (tempBool == true);
    else
        debugEnable = false;

    if (DiagSupportLib::GetCharParameter("CalDebugBits", tempInt))
        DEBUG_BITS = tempInt;
    else
        DEBUG_BITS = 0;



    if (debugPrint())
        std::cout << "MPT_FixtureCal::Execute()" << std::endl;


    initPinGroups(iPins);
    initPortPinGroups(iPins, false);

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);


    //Populate allPinRsrc from allMptPins
    Core::Resource allPinRsrc(allMptPins.GetFilteredTesterBusResource());


   //Loop on all slots -
    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
        reg.setResource(*slotItr);  //Set reg to current resource

        //configure the Drive Data Differential N channels to receive the data from the P channels.
        //For example in PE0, pin channel 9 and 11 will get the data from pin channel 8 and 10.
        // This is needed because there is no MemCh for ch9,11,21,.. With the folling setting we will be able to
        // get the pattern out using the patterns from the channels neighbor.(ie: ch9 will get the pattern from ch8)
        Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
        diffNegRsrcs &= hwc.getResource(); // only select this segment.
        reg.setResource(diffNegRsrcs);
        // Data Path Ctl
        reg.write(PE_CH_DA_PATH_CTL,
                  PE_CH_DA_PATH_CTL_1_2_POL_WE          |
                  PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   | (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET)
                  );
    }

    PinML  tempPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());  //creat PinML for driver calls

    DIGITAL.Connect(tempPinML, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetVih(tempPinML, COMP_ALIGN_VIH_PULSE);
    DIGITAL.SetVil(tempPinML, COMP_ALIGN_VIL_LEVEL);
    DIGITAL.SetVref(tempPinML, COMP_ALIGN_VTT_LEVEL);
    DIGITAL.SetVoh(tempPinML, COMP_ALIGN_COMP_LEVEL);     // compare at 75% of Vswing for TDR

    // driver is on, data from pattern mem.
    DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_PATTERN );

    // No load for TDR measurement.
    DIGITAL.SetLoadMode(tempPinML, DIGITAL_LD_MODE_OFF);

    // DIGITAL_DRV_STATE_OFF turns the driver off.
    // DIGITAL_DRV_STATE_LOW sets the driver to the logic low level (Vil).
    // DIGITAL_DRV_STATE_HIGH sets the driver to the logic high level (Vih).
    DIGITAL.SetDriveState(tempPinML, DIGITAL_DRV_STATE_OFF);

    loadPat(iPins);  //NOTE: This calls set period.

    reg.setResource(hwc.getResource());

    // This is a verify program, runs with calibrated values, including pipe
    // alignment.
    MP1SetPeriod::instance()->setCalibrationProgram(false);
//    MP1DiagPatternLoader::instance()->setPeriod(hwc, 1.875e-9);

    Core::HWContext::ResourcePusher pushit2(hwc, rsrc);  //Populate hwc with slotItr contents
    reg.setResource(hwc.getResource());  //Set reg to current resource

    reg.write(STARTUP_DLY, 0);  //Slot-to-slot skew, Make sure this is 0
    reg.write(ST_LAT_DLY, 0);  // Pat start latency relative to other digital boards.  Make sure this is 0

    //Loop on all slots - setup clock delays
    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
        reg.setResource(*slotItr);  //Set reg to current resource

        reg.write(T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset
        reg.write(RX_T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset

        reg.write(RX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
        reg.write(RX_PORT2PORT_DESKEW, 0);  //Zero out per-port fixture cal offset

        reg.write(PE_CH_CMP_DLY, PE_CH_CMP_DLY_CA_FD_WE);  //Set FD to 0

        //is this still needed?
        reg.write(RT_DELAY, COMP_ALIGN_RTD);

        //Disable CMP FEA for now, make sure FD is engaged.
        unsigned int wrDat = PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE;

        wrDat |= (PE_CH_CMP_PATH_CTL_SEL_CA | PE_CH_CMP_PATH_CTL_SEL_CA_WE);
        wrDat |= (PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE);
        wrDat |= (PE_CH_CMP_PATH_CTL_SEL_CA_SRC | PE_CH_CMP_PATH_CTL_SEL_CA_SRC);

        reg.write(PE_CH_CMP_PATH_CTL, wrDat);
    }  //slot loop

    int calStatus = DCVAPI::DIAGSTATUS_NO_STATUS;

    DCV::GenericDlog::DLogSubtitle("RX port fixture cal");

    if (debugPrint() && (DEBUG_BITS & COMP_DEBUG_DUMP_PIN_INIT))
        printf("Checking UI slip state before fixture cal\n");

    Core::HWContext::ResourcePusher pushit4(hwc, rsrc);  //Populate hwc with slotItr contents
    mp1SetPer->check4UiSlip(hwc);

    // Do edge search once with VOH == 0.75V for incident edge, and again at
    // VOH == 2.25V for reflected edge.
    // TODO:  Run a level search for actual 0 and 3V levels, then do the TDR
    // at 25% and 75% of the actual Vil and Vih.
    int cmpFlag = incidentEdge;  // 0 == incident edge, 1 == reflected
    for (/*double*/ cmpLevel = 0.75; cmpLevel <= 2.26; cmpLevel += 1.5)
    {
        DIGITAL.SetVoh(tempPinML, cmpLevel);
        cout << "VOH set to " << cmpLevel << " Volts." << endl;
        //Measure initial port-to-port skew
        PinGroupFilter filtGrp(iPins, 1);
        SlotIPinMLMap slotPinGrpBy1Map(filtGrp.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); ++slotItr)
        {
            utl_IPinML thisSlotIPinMl = ((*slotItr).second);

            calStatus |= measPortSkew(thisSlotIPinMl, cmpFlag);
        }
        ++cmpFlag;
    }   // for cmpLevel=0.25

    // Compute path length from TDR at 2.25V minus TDR at 0.75V.
    //Measure initial port-to-port skew
    PinGroupFilter filtGrp(iPins, 1);
    SlotIPinMLMap slotPinGrpBy1Map(filtGrp.SlotPinMLGroupMap());
    for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); ++slotItr)
    {
        utl_IPinML thisSlotIPinMl = ((*slotItr).second);
        Core::Resource thisSlotRsrc(thisSlotIPinMl.GetFilteredTesterBusResource());
        {
            for (Core::RsrcItemIter chItr(thisSlotRsrc); !chItr.atEnd(); ++chItr)
            {
                int slot = chItr.getSlotId();
                int chan = chItr.getInstrRelativeId();

                if (skipList.find(chan) != skipList.end())
                    continue;

                if (tdrPerPin.find(make_tuple(slot, chan, incidentEdge)) == tdrPerPin.end()) {
                    cout << "Could not find incident edge map entry for slot,chan "
                    << slot << ", " << chan << endl;
                    pinDelayData[slot].pinOK[chan] = false;
                }
                if (tdrPerPin.find(make_tuple(slot, chan, reflectedEdge)) == tdrPerPin.end()) {
                    cout << "Could not find reflected edge map entry for slot,chan "
                    << slot << ", " << chan << endl;
                    pinDelayData[slot].pinOK[chan] = false;
                }
                if (! pinDelayData[slot].pinOK[chan])
                    continue;
                double incident  = tdrPerPin[make_tuple(slot, chan, incidentEdge)];
                double reflected = tdrPerPin[make_tuple(slot, chan, reflectedEdge)];
                double trace_len = (reflected - incident) / 2.0;

                cout << "Trace Length for slot,chan "
                    << slot << ", " << chan
                    << " = " << trace_len << endl;
            }  // rsrcitemiter
        }  // slot
    }

    if ((calStatus == DCVAPI::DIAGSTATUS_NO_STATUS) ||
        ((calStatus &= DCVAPI::DIAGSTATUS_FAIL) != 0) ||
        ((calStatus &= DCVAPI::DIAGSTATUS_DONE) != 0) ||
        ((calStatus &= DCVAPI::DIAGSTATUS_ERROR) != 0))
        return (DCVAPI::DIAGSTATUS_FAIL);
    else
        return (DCVAPI::DIAGSTATUS_PASS);
}  //MPT_FixtureCal::Execute

void MPT_FixtureCal::TaskCleanup(const utl_IPinML& iPins)
{
    if (debugPrint())
        printf("%s\n", __func__);

    //Populate groupRsrc from iPins
    Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);

}
/*
--
vim:expandtab:list:sw=4:ts=4
*/
