/**************************************************************************
 * (c) Copyright 2021-2025, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: VI100_DiagUtil.cpp
//
// Purpose: Utility functions for use by VI100 diags.
//
// History:
//          04/20/2021 Wayne Wang  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_DiagUtil.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "core/testerbus/manager/TesterBusIf.h"
#include "config/phx_vi100/VI100Globals.h"
#include "dev/PinGroupFilter.h"
#include "dev/PinSupport.h"                         // for utl_IPinML, etc
#include "DCVDatalog/genericDlog.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "UDSDiagSupport.h"                         // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
#include "XDB/Phoenix/derived/registers/PHX_VI100.h" // VI100 registers
#include "/vobs/lc-comp/core/instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "iomanip"
#include "fstream"
#include "GNUplotSV.h"
#include "DCVBase.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "cosmlib/numeric/EngValue.h"

//#define VI100_DEBUG
#ifdef VI100_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG0::CPIN;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace UTL;
using namespace std;

// ---------------------------------------------------------------------------

// Globally visible string names for various enums in the header file.
double VI100_DcvUtil::FVRanges[] = { r2p5V, r5V, r10V, r25V, r50V, r100V };
double VI100_DcvUtil::MVRanges[] = { r1p25V, r2p5V, r5V, r10V, r25V, r50V, r100V };
double VI100_DcvUtil::FIRanges[] = { r500nA, r5uA, r50uA, r500uA, r5mA, r50mA, r500mA };
double VI100_DcvUtil::MIRanges[] = { r500nA, r5uA, r50uA, r500uA, r5mA, r50mA, r500mA };
double VI100_DcvUtil::MVDRanges[] = { r3VUni, r3V, r6V };
double VI100_DcvUtil::CALResistor[] = { r1Mohm, r100Kohm, r10Kohm, r1Kohm, r100ohm, r10ohm, r1ohm};
double VI100_DcvUtil::BWRanges[] = { BW5k, BW10k, BW20k, BW40k, BW80k, BW160k, BW320k, BW640k };

double const MEM_SWITCH_OPEN_DELAY(500.0e-6);
double const MEM_SWITCH_CLOSE_DELAY(500.0e-6);
// ---------------------------------------------------------------------------
// This version of DLog() takes a utl_IPinML plus an array of values as input, instead of a single value.
// Cpk analysis requires that all measurements were made under the same test conditions,
// because the same same limits and the same testID will be applied to all pins.
// Converts utl_IPinML to slot, channel and calls GenericDlog::DLog().
//
// See the header file for detailed comments.
bool VI100_DcvUtil::DLog(
                        int                   testINumber,
                        const utl_IPinML      &pins,
                        UTL::FloatS1D         value,
                        double                expected,
                        double                loLimit,
                        double                hiLimit,
                        DCV::DLOG_SCALE_ENUM  displayScaling,
                        DCV::DLOG_UNIT_ENUM   baseUnit,
                        const char*           comment,
                        int                   numDigits,
                        DCV::STDF_RATIO_ENUM  stdfRatio
                        )
{
    bool retval = true;
    unsigned numValues = value.GetSize();
    int chan;

    // Iterates through the pin list and the value array in parallel.
    // Stops at end of pin list.
    // If the value array is too short, the remaining pins fail. (No error message).
    // Note from Ben:
    // utl_IRFloatS1DIter does not work when the sizes of the two lists are not equal.
    //
    utl_IPinMLIter pinItr = pins.Begin();
    for (unsigned n = 0; !pinItr.End(); ++n, ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        LTXC::Core::Resource rsrc(pinItr->GetTesterBusResourceItem());        
        chan = (*pinItr).GetBoardChannel() + 1;
        
        double dlogValue;
        if ((n >= numValues) || (value == UTL::UTL_VOID) || (value[n] == UTL::UTL_VOID_VALUE)) {
            // NAN (not a number) forces a dlog failure
            dlogValue = std::numeric_limits<double>::quiet_NaN();
        } else {
            dlogValue = value[n];
        }

        retval &= DCV::GenericDlog::DLog(
                                         testINumber,
                                         slot,
                                         chan,
                                         dlogValue,
                                         expected,
                                         loLimit,
                                         hiLimit,
                                         displayScaling,
                                         baseUnit,
                                         comment,
                                         numDigits,
                                         stdfRatio );

        // Disable auto-increment for subsequent pins.
        // The increment (if any) has already occurred, on the first loop iteration.
        testINumber = TR_NO_INT;
    }  // for n

    return retval;
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::getAPins(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins)
{
    std::vector<int> pinVector;
    int pinArray[32] = {0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,36,38,40,42,44,46,48,50,52,54,56,58,60,62};
    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++)
    {
        pinVector.push_back(pinArray[i]);
    }
    PinGroupFilter filtGrpVi(iPins, pinVector);

    viAiPins = filtGrpVi.PinMLGroup();

    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug)  
        std::cout << "viAPins: " << viAPins << std::endl;
}
// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetAPinsSegment(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins, int chan)
{
    std::vector<int> pinVector;
    int pinArray[16];

    if (chan <= MAX_CHANNELS_PER_SEGMENT) { // Segment1
        for(int i = 0; i < 16; ++i)
            pinArray[i] = i*2;
    }
    else {                                  // Segment2
        for(int i = 0; i < 16; ++i)
            pinArray[i] = i*2 + NUM_RESOURCE_17A;
    }

    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++)
    {
        pinVector.push_back(pinArray[i]);
    }
    PinGroupFilter filtGrpVi(iPins, pinVector);

    viAiPins = filtGrpVi.PinMLGroup();

    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug)  
        std::cout << "viAPins: " << viAPins << std::endl;
}
// ---------------------------------------------------------------------------

void VI100_DcvUtil::getOnePinPerSegment(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins)
{
    std::vector<int> pinVector;
    bool getOneChSeg1(false); // Once get one channel in segment1. Set getOneChSeg1=true
    bool getOneChSeg2(false);
    int  chan(0);

    PinGroupFilter filtPinsPerSlot(iPins,1);
    SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());

    for (SlotIPinMLMap::iterator slotIter = slotPinsGrpBySlotMap.begin(); slotIter != slotPinsGrpBySlotMap.end(); ++slotIter) {

        utl_IPinML iPinsPerSlot = (*slotIter).second;
        getOneChSeg1 = false; // Reset
        getOneChSeg2 = false;

        for (utl_IPinMLIter rIter = iPinsPerSlot.Begin(); !rIter.End(); ++rIter) {

            if (getOneChSeg1 && getOneChSeg2)
                break;

            chan = (*rIter).GetBoardChannel() + 1; // VI100 start from 1

            if (chan <= MAX_CHANNELS_PER_SEGMENT && !getOneChSeg1) { // Get one channel for segment1
                viAPins += UTL_GetPinMLFromPgid((*rIter).GetPgid());
                getOneChSeg1 = true;
            }
            if (chan > MAX_CHANNELS_PER_SEGMENT && !getOneChSeg2) {  // Get one channel for segment2
                viAPins += UTL_GetPinMLFromPgid((*rIter).GetPgid());
                getOneChSeg2 = true;
            }
        } // utl_IPinMLIter
    } // SlotIPinMLMap
    viAiPins = UTL_GetInternalPinML(viAPins);
}
// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetOneSpecificPinPerSegment(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins, int viChan)
{    
    std::vector<int> pinVector;
    int pinArray[2] = {viChan*2,viChan*2+32};
    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++)
    {
        pinVector.push_back(pinArray[i]);
    }
    PinGroupFilter filtGrpVi(iPins, pinVector);

    viAiPins = filtGrpVi.PinMLGroup();

    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug)  
        std::cout << "OneOptionPinPerSegment Pins: " << viAPins << std::endl;    
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetOneEvenPinPerSegment(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins)
{
    std::vector<int> pinsVector;
    int pinArray[2] = {2,34};
    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++)
    {
        pinsVector.push_back(pinArray[i]);
    }
    PinGroupFilter filtGrpVi(iPins, pinsVector);

    viAiPins = filtGrpVi.PinMLGroup();

    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug)  
        std::cout << "OneEvenPinPerSegment Pins: " << viAPins << std::endl;
}
// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetOddAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins)
{
    std::vector<int> pinVector;
    int pinArray[16] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60};
    
    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++)
        pinVector.push_back(pinArray[i]);
    
    PinGroupFilter filtGrpVi(iPins, pinVector);
    
    viAiPins = filtGrpVi.PinMLGroup();
    
    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug)
        std::cout << "viOddAPins: " << viAPins << std::endl;
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetEvenAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins)
{
    std::vector<int> pinVector;
    int pinArray[16] = {2,6,10,14,18,22,26,30,34,38,42,46,50,54,58,62};

    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++)
        pinVector.push_back(pinArray[i]);
    
    PinGroupFilter filtGrpVi(iPins, pinVector);
    
    viAiPins = filtGrpVi.PinMLGroup();
    
    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug)
        std::cout << "viEvenAPins: " << viAPins << std::endl;
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetPairPins(const utl_IPinML &iPins, UTL::PinML &viOddPins, UTL::PinML &viEvenPins, utl_IPinML &viOddiPins, utl_IPinML &viEveniPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    getAPins(iPins, viAPins, viAiPins);

    int pinIdx(0);
    int slotBackUp(0);
    int chanBackUp(0);
    PinML oddPins;
    PinML evenPins;
    for(utl_IPinMLIter chanItr = viAiPins.Begin(); !chanItr.End(); ++chanItr, ++pinIdx) {
        int slot = (*chanItr).GetBoardSlot();
        int chan = (*chanItr).GetBoardChannel() + 1;
        if(pinIdx != 0) {
            if(slotBackUp == slot) {
                if(chanBackUp == (chan - 1)) {
                    stringstream pinName;
                    pinName << "Slot" << slot << "_VI_" << chanBackUp << "_A";
                    PinML addPins(pinName.str().c_str());
                    if((chan - 1)%2 == 1) {
                        oddPins += addPins;
                        evenPins += UTL_GetPinMLFromPgid((*chanItr).GetPgid());
                    }
                }
            }
        }
        slotBackUp = slot;
        chanBackUp = chan;
    }
    
    viOddPins = oddPins;
    viEvenPins = evenPins;

    viOddiPins = UTL_GetInternalPinML(viOddPins);
    viEveniPins = UTL_GetInternalPinML(viEvenPins);
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetEveryFourAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins)
{ 
    std::vector<int> pinVector;
    int pinArray[8] = {0,8,16,24,32,40,48,56};
    
    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++)
    {
        pinVector.push_back(pinArray[i]);
    }
    PinGroupFilter filtGrpVi(iPins, pinVector);
    
    viAiPins = filtGrpVi.PinMLGroup();
    
    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug)
        std::cout << "viFourAPins: " << viAPins << std::endl;
}

// ----------------------------------------------------------------------------

void VI100_DcvUtil::GetEveryEightAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins)
{ 
    std::vector<int> pinVector;
    int pinArray[4] = {0,16,32,48};
    
    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++)
    {
        pinVector.push_back(pinArray[i]);
    }
    PinGroupFilter filtGrpVi(iPins, pinVector);
    
    viAiPins = filtGrpVi.PinMLGroup();
    
    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug)
        std::cout << "viEightAPins: " << viAPins << std::endl;
}

// ----------------------------------------------------------------------------

void VI100_DcvUtil::GetOnePinPerSlot(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins, int viChan)
{
    std::vector<int> pinVector;
    //std::cout << viChan << std::endl;
    if (viChan == -1) {
        int aPinArr[32] = {0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,36,38,40,42,44,46,48,50,52,54,56,58,60,62};
        int size = sizeof(aPinArr)/sizeof(aPinArr[0]);
        for(int i = 0; i <= size-1; i++)
        {
            pinVector.push_back(aPinArr[i]);
        }
        PinGroupFilter filtGrpAPin(iPins, pinVector);
        PinGroupFilter filtGrpPin(filtGrpAPin.PinMLGroup(), 0);
        viAiPins = filtGrpPin.PinMLGroup();
        viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    }
    else {
        int selectChan = (viChan - 1) * 2;
        int aPinArr[1] = {selectChan};
        int size = sizeof(aPinArr)/sizeof(aPinArr[0]);
        for(int i = 0; i <= size-1; i++)
        {
            pinVector.push_back(aPinArr[i]);
        }
        PinGroupFilter filtGrpPin(iPins, pinVector);
        viAiPins = filtGrpPin.PinMLGroup();
        viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    }
    if (showDebug)  
        std::cout << "OnePinPerSlot Pins: " << viAPins << std::endl;
}

// ---------------------------------------------------------------------------

bool VI100_DcvUtil::isSim()
{
    bool isSim = Core::TesterBusIf::isSimMode();
    return isSim;
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::EnableHvAuthorized(const utl_IPinML& iPins, HvAuthzdOvrState state, double HVSupplyDelay)
{
    int selHvAuthzd = 0;
    int seg0 = 0;

    switch(state) {
        case Bypass:
            selHvAuthzd = SEG0_CTL_HVAUTHZD_OVR_WE;
            break;
        case OvrDrive0:
            selHvAuthzd = SEG0_CTL_HVAUTHZD_OVR_WE | (0x2 << SEG0_CTL_HVAUTHZD_OVR_OFFSET);
            break;
        case OvrDrive1:
            selHvAuthzd = LTXC::PHX_VI100::SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR_WE | LTXC::PHX_VI100::SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR;
            break;
    }
    
    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

    // Define HWContext once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    // Loop through all selected boards.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource());

        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (! instr) {
            std::stringstream detail;
            detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
            COSMOS_THROW(Cosmos::RuntimeError,
                "Core::Instrument object not found", detail.str());
        }  // if instr

        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
        reg.setRegisterBus(regBus);
        reg.write(LTXC::PHX_VI100::SEG0::CPIN::SEG0_CTL, selHvAuthzd);
    }  // for sItr

    //Delay only when turning on HVAUTHZD
    if (OvrDrive1) {
        Core::Register &reg(hwc.getRegister());
        hwc.usDelay().wait(reg.getTag((int)(HVSupplyDelay * 1e6)).get()); // wait 100.0 msec
    }
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    getAPins(iPins, viAPins, viAiPins);
    int diffArr[32] = {0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,36,38,40,42,44,46,48,50,52,54,56,58,60,62};
    //int refArr[30] = {2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,50,52,54,56,58,60,62,64,66,68,70,72,74,76,78};
    
    std::vector<int> pinsDiff;
    std::vector<int> pinsRef;
    int size = viAiPins.GetNumPins() - 1;
    for(int i = 0; i < size; i++)
    {
        pinsDiff.push_back(diffArr[i + 1]);
        pinsRef.push_back(diffArr[i]);
    }

    PinGroupFilter filtGrpDiff(iPins, pinsDiff);
    PinGroupFilter filtGrpRef(iPins, pinsRef);

    viDiffiPins = filtGrpDiff.PinMLGroup();
    viRefiPins = filtGrpRef.PinMLGroup();

    viDiffPins = UTL_GetPinMLFromPgid(viDiffiPins.GetPgid());
    viRefPins = UTL_GetPinMLFromPgid(viRefiPins.GetPgid());
    
    //std::cout << "viDiffPins Pins: " << viDiffPins << std::endl;
    //std::cout << "viRefPins Pins: " << viRefPins << std::endl;
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetOddToEvenDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    getAPins(iPins, viAPins, viAiPins);
    int diffArr[32] = {0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,36,38,40,42,44,46,48,50,52,54,56,58,60,62};
    
    std::vector<int> pinsDiff;
    std::vector<int> pinsRef;
    int size = viAiPins.GetNumPins() / 2;
    //std::cout << "size:" << size << std::endl;
    for(int i = 0; i < size; i++)//TO DO It needs to set 4 now, if not setting 4 can be failure. 
    {
        pinsDiff.push_back(diffArr[i * 2]);
        pinsRef.push_back(diffArr[i * 2 + 1]);
    }

    PinGroupFilter filtGrpDiff(iPins, pinsDiff);
    PinGroupFilter filtGrpRef(iPins, pinsRef);

    viDiffiPins = filtGrpDiff.PinMLGroup();
    viRefiPins = filtGrpRef.PinMLGroup();

    viDiffPins = UTL_GetPinMLFromPgid(viDiffiPins.GetPgid());
    viRefPins = UTL_GetPinMLFromPgid(viRefiPins.GetPgid());
    
    //std::cout << "viDiffPins Pins: " << viDiffPins << std::endl;
    //std::cout << "viRefPins Pins: " << viRefPins << std::endl;
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetEvenToOddDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    getAPins(iPins, viAPins, viAiPins);
    int diffArr[28] = {2,4,6,8,10,12,14,16,18,20,22,24,26,28,34,36,38,40,42,44,46,48,50,52,54,56,58,60};
    
    std::vector<int> pinsDiff;
    std::vector<int> pinsRef;
    int size = (viAiPins.GetNumPins() - 2) / 2;
    if(size > 14)
        size -= 1;
    //std::cout << "size:" << size << std::endl;
    for(int i = 0; i < size; i++)//TO DO It needs to set 3 now, if not setting 3 can be failure.
    {
        pinsDiff.push_back(diffArr[i * 2]);
        pinsRef.push_back(diffArr[i * 2 + 1]);
    }

    PinGroupFilter filtGrpDiff(iPins, pinsDiff);
    PinGroupFilter filtGrpRef(iPins, pinsRef);

    viDiffiPins = filtGrpDiff.PinMLGroup();
    viRefiPins = filtGrpRef.PinMLGroup();

    viDiffPins = UTL_GetPinMLFromPgid(viDiffiPins.GetPgid());
    viRefPins = UTL_GetPinMLFromPgid(viRefiPins.GetPgid());
  
    //std::cout << "viDiffPins Pins: " << viDiffPins << std::endl;
    //std::cout << "viRefPins Pins: " << viRefPins << std::endl;
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetNewOddToEvenDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    getAPins(iPins, viAPins, viAiPins);

    int pinIdx(0);
    int slotBackUp(0);
    int chanBackUp(0);
    PinML diffPins;
    PinML refPins;
    for(utl_IPinMLIter chanItr = viAiPins.Begin(); !chanItr.End(); ++chanItr, ++pinIdx) {
        int slot = (*chanItr).GetBoardSlot();
        int chan = (*chanItr).GetBoardChannel() + 1;
        if(pinIdx != 0) {
            if(slotBackUp == slot) {
                if(chanBackUp == (chan - 1)) {
                    stringstream pinName;
                    pinName << "Slot" << slot << "_VI_" << chanBackUp << "_A";
                    PinML addPins(pinName.str().c_str());
                    if((chan - 1)%2 == 1) {
                        diffPins += addPins;
                        refPins += UTL_GetPinMLFromPgid((*chanItr).GetPgid());
                    }
                }
            }
        }
        slotBackUp = slot;
        chanBackUp = chan;
    }
    
    viDiffPins = diffPins;
    viRefPins = refPins;

    viDiffiPins = UTL_GetInternalPinML(viDiffPins);
    viRefiPins = UTL_GetInternalPinML(viRefPins);
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetNewEvenToOddDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins)
{
    UTL::PinML viAPins;
    utl_IPinML viAiPins;
    getAPins(iPins, viAPins, viAiPins);

    int pinIdx(0);
    int slotBackUp(0);
    int chanBackUp(0);
    PinML diffPins;
    PinML refPins;
    for(utl_IPinMLIter chanItr = viAiPins.Begin(); !chanItr.End(); ++chanItr, ++pinIdx) {
        int slot = (*chanItr).GetBoardSlot();
        int chan = (*chanItr).GetBoardChannel() + 1;
        if(pinIdx != 0) {
            if(slotBackUp == slot) {
                if(chanBackUp == (chan - 1)) {
                    stringstream pinName;
                    pinName << "Slot" << slot << "_VI_" << chanBackUp << "_A";
                    PinML addPins(pinName.str().c_str());
                    if((chan - 1)%2 == 0) {
                        diffPins += addPins;
                        refPins += UTL_GetPinMLFromPgid((*chanItr).GetPgid());
                    }
                }
            }
        }
        slotBackUp = slot;
        chanBackUp = chan;
    }
    
    viDiffPins = diffPins;
    viRefPins = refPins;

    viDiffiPins = UTL_GetInternalPinML(viDiffPins);
    viRefiPins = UTL_GetInternalPinML(viRefPins);
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetOnePinPerBank(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins)
{
    std::vector<int> pinVector;
    UTL::PinML bankPins;
    utl_IPinML bankiPins;
    for(int bank = 0; bank < 8; ++bank) {
        int selectChan = bank * 8;
        int aPinArr[4] = {selectChan, selectChan + 2, selectChan + 4, selectChan + 6};
        int size = sizeof(aPinArr)/sizeof(aPinArr[0]);
        for(int i = 0; i <= size-1; i++)
        {
            pinVector.push_back(aPinArr[i]);
        }
        PinGroupFilter filtGrpAPin(iPins, pinVector);
        PinGroupFilter filtGrpPin(filtGrpAPin.PinMLGroup(), 0);
        bankiPins = filtGrpPin.PinMLGroup();
        bankPins = UTL_GetPinMLFromPgid(bankiPins.GetPgid());
        viAPins += UTL_GetPinMLFromPgid(bankiPins.GetPgid());
        viAiPins = UTL_GetInternalPinML(viAPins);
//        std::cout << "bank: " << bank << std::endl;
//        std::cout << "bankPins: " << bankPins << std::endl;
//        std::cout << "OnePinPerBank Pins: " << viAPins << std::endl;
        pinVector.clear();
    }
    if (showDebug)  
        std::cout << "OnePinPerBank Pins: " << viAPins << std::endl;
}

// ---------------------------------------------------------------------------

void VI100_DcvUtil::GetAPinsOfAllBanks(const utl_IPinML &iPins, UTL::PinML &msrPins, utl_IPinML &msrIPins)
{
    Core::Resource groupAPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, groupAPinsRsrc);

    // Examine all channels of bank are selected. If not, show msg and skip the bank test.
    // i.e. If selecte pin resource: 1/2/4/5/6/7/8. Qualified channel:5/6/7/8. Skippable channel:1/2/4
    for (SlotRsrcIter slotItr(groupAPinsRsrc); !slotItr.atEnd(); ++slotItr) {
        int targetSlotIdx = (*slotItr).getSlotId();
        for (int bankCnt = 0; bankCnt < 8; ++bankCnt) { //BankCnt
            PinML bankPins; // Slelcted channels of the bank
            std::vector <int> bankRsrcIdxVec; // Combine all channels's resource ID of the bank.
            for (int i = 0; i < VI100_DcvUtil::channelPerBank; ++i)
                bankRsrcIdxVec.push_back((bankCnt * VI100_DcvUtil::channelPerBank + i) * NUM_RESOURCES_PER_CHANNEL);

            // Filter qualified pin:
            // Input resource(iPins) might include differrent slot and segment. Therefore, it need specify slot ID.
            PinGroupFilter filtGrpGanging(iPins, bankRsrcIdxVec);
            utl_IPinML     iPinsGrpAllSlot = filtGrpGanging.PinMLGroup();

            for (utl_IPinMLIter iPinItr = iPinsGrpAllSlot.Begin(); !iPinItr.End(); ++iPinItr) {
                int slotIdx = (*iPinItr).GetBoardSlot();
                if (slotIdx == targetSlotIdx)
                    bankPins += UTL_GetPinMLFromPgid((*iPinItr).GetPgid());
            }

            if (bankPins.GetNumPins() == VI100_DcvUtil::channelPerBank) // Four channels of bank are all selected.
                msrPins += bankPins;
            else {                                                      // Some channels of bank are not selected. Skip the bank test
                utl_IPinML bankIPins = UTL_GetInternalPinML(bankPins);
                for (utl_IPinMLIter iPinItr = bankIPins.Begin(); !iPinItr.End(); ++iPinItr)
                    std::cout << "All channels of a bank must be selected to run this test. Skipping tests for: Slot=" << targetSlotIdx
                    << ",Chan=" << ((*iPinItr).GetBoardChannel() + 1) << std::endl;
            }
        } // BankCnt
    } // SlotRsrcIter
    msrIPins = UTL_GetInternalPinML(msrPins);
}

// ---------------------------------------------------------------------------

// For InterconnectionTest, open all resistors switches, segment switches, and channel switches before running any of the tests.
bool VI100_DcvUtil::DisconnectAllTestSwitches(const utl_IPinML& iPins, int thctlSlotNum)
{
    // Open THCTL MeasureConnection(MHF_BHF, MLF_GND)
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
    // Open THCTL PathConnect(IHF_BHF, BHS_BHF, BHF_BLF, BLS_BLF)
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", false);   // K22
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", false); // K23
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BLS_BLF", false);   // K26

    // Open CalBus to backplane relay
    ConnectCalBusToBackplane(iPins,CALBUS_ALL_WITH_GUARD, DISCONNECT);

    // Open segment Cal switches
    ConnectSegmentCalSwitches(iPins, SW_CAL_ALL, DISCONNECT);

    // Open Cal resistor relay
    ConnectVI100CalResistor(iPins, -1, DISCONNECT);

    // Open channel relay
    ConnectChannelSwitches(iPins, IO_RLY_ALL, DISCONNECT);

    // Open Kelvin relay
    ConnectKelvinSwitches(iPins, KELVIN_RLY_ALL, DISCONNECT);

    return true;
}

// ---------------------------------------------------------------------------
void VI100_DcvUtil::ResetAllSwitches(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter sItr(allPinsRsrc);
    
    unsigned int number = sItr.numItems() - 1;
    int maxSlotNum = (sItr += number).getSlotId();
    int thctlSlotNum = maxSlotNum > FIRST_THCTL_SLOT ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT;
    // Open THCTL MeasureConnection(MHF_BHF, MLF_GND)
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
    // Open THCTL PathConnect(IHF_BHF, BHS_BHF, BHF_BLF, BLS_BLF)
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", false);   // K22
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", false);   // K23
    UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BLS_BLF", false);   // K26
    // Check if there is cage2
    if(sItr.getSlotId() < SECOND_THCTL_SLOT && maxSlotNum > FIRST_THCTL_SLOT){
        // Open THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MHF_BHF_N", false); // K5
        UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "O_MLF_GND_N", false); // K8
        // Open THCTL PathConnect(IHF_BHF, BHS_BHF, BHF_BLF, BLS_BLF)
        UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "IHF_BHF", false);     // K17
        UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_BHS_BHF", false);   // K22
        UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_BHF_BLF", false);   // K23
        UTL_SYSTEMDIAG::SetRelay(FIRST_THCTL_SLOT, "R_BLS_BLF", false);   // K26
    }
    
    // Open CalBus to backplane relay
    ConnectCalBusToBackplane(iPins,CALBUS_ALL_WITH_GUARD, DISCONNECT);
    // Open segment Cal switches
    ConnectSegmentCalSwitches(iPins, SW_CAL_ALL, DISCONNECT);
    // Open Cal resistor relay
    ConnectVI100CalResistor(iPins, -1, DISCONNECT);
    // Open Kelvin relay
    ConnectKelvinSwitches(iPins, HS_LS, DISCONNECT);
    // Recover reset state
    ConnectKelvinSwitches(iPins, LS_GND | HS_LCL, CONNECT);
    // Open channel relay
    ConnectChannelSwitches(iPins, IO_RLY_ALL, DISCONNECT);
    
    // do a polling before connect in case the runtime is in the middle of the sequence
    hwc.usDelay().wait();

    // Write UPD_INV, DUT relay status will update. But need to make sure
    // CON_BSY is not 1 before writing this register
    int retryCount(6000);    
    for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        // Check VIC_STAT.CON_BSY busy bit
        bool retry(!isSim());
        unsigned int rdata = 0;
        for (int count = 0; count < retryCount; ++count) {
          rdata = reg.read(VIC_STAT);
          if ((rdata & VIC_STAT_CON_BSY) != 0x0) {
            //std::cout << "In VIC_STAT.CON_BSY Polling\n";
            Cosmos::MicroSecDelay::wait(100); // Wait 100 uS
          }
          else {
            retry = false;
            break;
          }
        }
        if (retry) {
          std::ostringstream msg;
          msg << "**VIC_STAT.CON_BSY Busy error in : VI100_DcvUtil::ResetAllSwitches, VIC_STAT=0x"<<std::hex<<rdata<<std::dec<<" (BUSY)";
          COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
        }
        
        reg.write(DUT_CONNECT, DUT_CONNECT_UPD_INV);

        // Poll the CON_BSY again after write to Connect block to avoid
        // potential DEADBAD scenarios
        retry = !isSim();
        for (int count = 0; count < retryCount; ++count) {
          rdata = reg.read(VIC_STAT);
          if ((rdata & VIC_STAT_CON_BSY) != 0x0) {
            //std::cout << "In VIC_STAT.CON_BSY Polling\n";
            Cosmos::MicroSecDelay::wait(100); // Wait 100 uS
          }
          else {
            retry = false;
            break;
          }
        }
        if (retry) {
          std::ostringstream msg;
          msg << "**VIC_STAT.CON_BSY Busy error in : VI100_DcvUtil::ResetAllSwitches, VIC_STAT=0x"<<std::hex<<rdata<<std::dec<<" ( BUSY )";
          COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
        }
    }
}
// ---------------------------------------------------------------------------

//See comments in VI100_DiagUtil.h
void VI100_DcvUtil::WriteSVArray(UTL::FloatS2D xyArray, UTL::StringS1D headers,
        std::string outFileName, UTL::StringS delimiter)
{
    //using namespace std;
    int const  precision=6;
    IntS1D     ColSizes(headers.GetSize());
    int        debug=0;
    ofstream   o_file;
    ostream*   fp = &cout;

    // Arrays are normally set up for minor axis = points, major axis = tests, etc.
    // However, for file writing we iterate over rows first then cols.

    if (headers.GetSize() == xyArray.GetSize(2))
    {
        if (debug)
            cout << "transposed Array" << endl;
    }
    else
    {
        cout << "Error Writing File" << endl;
        cout << "# headers       = " << headers.GetSize() << endl;
        cout << "Major Dimension = " << xyArray.GetSize(2) << endl;
        cout << "Minor Dimension = " << xyArray.GetSize(1) << endl;
    }

    outFileName += ".plt";
    if (debug)
        cout << "Writing File: " << outFileName << endl ;

    {
        o_file.open(outFileName);
        fp = &o_file;
        for (int Index_2 = 0; Index_2 < xyArray.GetSize(2); ++Index_2)
        {
            StringS Header = headers[Index_2];
            ColSizes[Index_2] = MATH.Max(precision+8,1 + Header.Length());
            *fp << std::setw(ColSizes[Index_2]) << Header;
            if (Index_2<xyArray.GetSize(2)-1)
                *fp << delimiter;
        }
        *fp << endl;

        *fp << scientific << std::setprecision(precision) << std::setfill(' ') << right;
        // Index_1 is the data series Index.  Index_2 is the data (points)
        // index.
        for (int Index_1 = 0; Index_1 < xyArray.GetSize(1); ++Index_1)
        {
            for (int Index_2 = 0; Index_2 < xyArray.GetSize(2); ++Index_2)
            {
                *fp << std::setw(ColSizes[Index_2]) << xyArray[Index_2][Index_1];
                if (Index_2<xyArray.GetSize(2)-1)
                    *fp << delimiter;
            }
            *fp << endl;
        }
    }

    o_file.close();
    if (debug)
        cout << "File Written: " << outFileName << endl << endl;
}

// ---------------------------------------------------------------------------

 //See comments in VI100_DiagUtil.h
std::string VI100_DcvUtil::composePlotCmd(UTL::FloatS2D xyArray,
    std::string outFileName, int style,
    UTL::StringS1D headers, bool useY2Axis, int numOfY2Axis)
{
    // int numX = 1;   // X-axis data must always be present
    int numY = xyArray.GetSize(2) - 1;
    const char *lineStyles[] = { "lines", "points", "linespoints", "wrong_style" };

    ostringstream cmd;
    if (!useY2Axis) {
      cmd << "plot " ;
      // specify explicit axes values [xrange][yrange]
      for (int y=0; y<numY; ++y) {
        cmd << " \"" << outFileName << ".plt"<< "\"" ;
        cmd << " using 1:" << y+2 << " title \"" << headers[y+1] << "\"";
        cmd << " with " << lineStyles[style];
        if (y < (numY-1))
          cmd << ", ";
      }
    }
    else { // use 2 Y-labels
      cmd << "plot " ;
      // specify explicit axes values [xrange][yrange]
      for (int y=0; y<numY; ++y) {
        int yAxis(1);
        if (y >= (numY-numOfY2Axis)) // last n data sets will go on second axis
          yAxis = 2;
        cmd << " \"" << outFileName << ".plt"<< "\"" ;
        cmd << " using 1:" << y+2 << " title \"" << headers[y+1] << "\"";
        cmd << " axis x1y" << yAxis;
        cmd << " with " << lineStyles[style];
        if (y < (numY-1))
          cmd << ", ";
          //std::cout << "y[" << y << "] = " << yAxis << std::endl;
      }

    }

    cmd << endl;
    // std::string will put a copy of the string on the stack.  Okay for cmd
    // to be a temporary object.
    return cmd.str();
}

//---------------------------------------------------------------------------

 //See comments in VI100_DiagUtil.h
void VI100_DcvUtil::xyPlot(const char * cmd,
            const char * fileName,
            const char * xLabel, const char * yLabel, 
            const char * title, bool logX, bool logY,
            double xMin, double xMax,
            double y1Min, double y1Max,
            const char * y2Label,
            bool nopersist,
            double y2Min, double y2Max,
            bool autoScaleX, bool autoScaleY1, bool autoScaleY2,
            bool logY2)
{
    bool useY2Label(false);
    if (strcmp(y2Label,"")!= 0)
      useY2Label = true;
    FILE *pipe = popen("/usr/bin/gnuplot", "w" );
    if (pipe == nullptr) {
        COSMOS_THROW(Cosmos::RuntimeError,
            "Error:  Failed to open gnuplot pipe", "");
    }
    else {
        if (!nopersist)
          fprintf(pipe, "set terminal X11 persist\n");
        fprintf(pipe, "set xlabel \"%s\" \n", xLabel);
        fprintf(pipe, "set ylabel \"%s\" \n", yLabel);
        if (autoScaleX)
          fprintf(pipe, "set autoscale x\n");
        else 
          fprintf(pipe, "set xrange ['%f':'%f']\n", xMin, xMax );	
        if (autoScaleY1)
          fprintf(pipe, "set autoscale y\n");
        else
          fprintf(pipe, "set yrange ['%f':'%f']\n", y1Min, y1Max );	
        

        if (useY2Label) {
          fprintf(pipe, "set y2label '%s' \n", y2Label );	// gnuplot: Add label on right y axis
          fprintf(pipe, "set ytics nomirror\n" );	
          fprintf(pipe, "set y2tics nomirror\n" );	
          if (autoScaleY2)
            fprintf(pipe, "set autoscale y2\n");
          else
            fprintf(pipe, "set y2range ['%f':'%f']\n", y2Min, y2Max );	
        }

        if (logX)
            fprintf(pipe, "set logscale x \n");
        if (logY)
            fprintf(pipe, "set logscale y \n");
        if(logY2)
            fprintf(pipe, "set logscale y2 \n");
        fprintf(pipe, "set grid \n");
        fprintf(pipe, "set title '%s' \n", title);
#if 0
        printf("plot cmd: %s$$$\n", cmd);
#endif
        fprintf(pipe, "%s", cmd);
        //fprintf( pipe, "set terminal png size 1920,1080\n" );	// gnuplot: set terminal type to gif with canvas size of 1024x768 pixels
        fprintf( pipe, "set terminal png size 1024,768\n" );	// gnuplot: set terminal type to gif with canvas size of 1024x768 pixels
        fprintf( pipe, "set output '%s.png' ; ", fileName );		// gnuplot: open output file    
        fprintf( pipe, "replot\n "); 
        fflush(pipe);
        pclose(pipe);
    }
}

// ---------------------------------------------------------------------------
bool  VI100_DcvUtil::CheckFingerBoard(utl_IPinML const & iPins)
{

    if (Core::TesterBusIf::isSimMode()) {
        return true;
    }

    std::string fingerBoardName = "LTXC_FB_VI100";
    std::string partNum = "974-1869";

   // Get Slot of the board being tested
    std::vector<int> vSlot;
    std::map<int, std::string> fbsInstalled;
    DiagSupportLib::GetTargetLocation(vSlot); // Selected slot in SMC+
    if (vSlot.size() < 1) {
        DCV::GenericDlog::DLogFailMessage(TR_NO_INT,0,0,"No slot found","");
        return false;
    }

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    // Loop on all slots of the board being tested
    for (unsigned int i=0; i <vSlot.size(); ++i) {
        int iSlot = vSlot[i];
        int module;
        translator.systemSlot2physicalCageSlot(iSlot, module);

        if (DCVAPI::DiagSupportAPI::rightFingerBoard(Phx_digitalUtils::
                                                     getMainStreet(module), iSlot, fingerBoardName) == false)
        {
            std::ostringstream buff;
            buff << " " << fingerBoardName.c_str() << " PN " << partNum;
            DCV::GenericDlog::DLogFailMessage(iSlot, 0, 0, "Finger board does not "
                                              "match what the test expects", buff.str().c_str());
            return false;
        }
    }
    //Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); //TODO: Need to confirm the necessity of delay
    //Core::Register &reg(hwc.getRegister());
    //hwc.usDelay().wait(reg.getTag(100000).get()); //100mS delay

    return true;
}

// --------------------------------------------------------------------------
bool VI100_DcvUtil::IsZeroVolts(UTL::PinML &pins){
  FloatM1D measureV1M1D(pins.GetNumPins());
  FloatM simM = 0;
  double threshold(500e-3);

  UnsignedM1D sampleCount = VI.GetMeasureSamples(pins);
  VI.SetMeasureSamples(pins, 2048);                    
  VI.MeasureVAverage(pins, measureV1M1D, simM);
  for (int pinIdx(0); pinIdx < pins.GetNumPins()-1; ++pinIdx){
    if ((measureV1M1D[SITE_1][pinIdx] >= threshold) || (measureV1M1D[SITE_1][pinIdx] <= -threshold)) {
      // Voltage did not reach 0V (+/- threshold)
      // Throw an exception
      std::ostringstream msg;
      msg << "ERROR: Voltage for Chan " <<  pins[pinIdx] << " did not reach 0V (" << measureV1M1D[SITE_1][pinIdx] << "V). Aborting Test";
      COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
    }
  }
  VI.SetMeasureSamples(pins, sampleCount);
  return true;
}

// --------------------------------------------------------------------------
bool VI100_DcvUtil::IsZeroVolts(const utl_IPinML& iPins){
  UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  return IsZeroVolts(pins);
}

// --------------------------------------------------------------------------
bool VI100_DcvUtil::SafeMode(UTL::PinML& pins, bool openSwitches){
  VI.Force(pins, VI_FORCE_V, 0.0, r2p5V, r5mA, -r5mA);
#ifdef DEBUG_DELAY
    Cosmos::MicroSecDelay::wait(VI100_DcvUtil::measDelay*5);//3ms * 5 = 15mS delay
#endif
#if 0
    IsZeroVolts(pins);
#endif
    if(openSwitches)
      ResetAllSwitches(UTL_GetInternalPinML(pins));
    return true;
}

// --------------------------------------------------------------------------
bool VI100_DcvUtil::SafeMode(const utl_IPinML& iPins, bool openSwitches){
  UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  return SafeMode(pins, openSwitches);
 }

// --------------------------------------------------------------------------
bool VI100_DcvUtil::ResetRails(const utl_IPinML& iPins){
  // Move the rails to the SW reset 1 bank at a time to avoid board shutdown
  int slotStore(0);
  int bankStore(0);
  for(utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    int slot = (*pinItr).GetBoardSlot();
    int bank = (*pinItr).GetBoardChannel()/4;
    PinML onePinPerBank = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
    if(bank != bankStore || slot != slotStore) {
      slotStore = slot;
      bankStore = bank;
      VI.SetRailsV(onePinPerBank, 1.5, -1.5);
    }
  }
  
  PinML allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());  
  VI.EnableAutomaticRails(allPins);
  return true;
}

// --------------------------------------------------------------------------
void VI100_DcvUtil::DumpCapture(const FloatS1D &dataS1D, const char* fileName)
{
  ofstream myFile;
  myFile.open(fileName);

  std::cout << "Dumping data to " << fileName << std::endl;

  // Add values
  for (int idx(0); idx < dataS1D.GetSize(1); ++idx)
    myFile << dataS1D[idx] << std::endl;
  myFile.close();
}

// --------------------------------------------------------------------------
void VI100_DcvUtil::DumpCapture(FloatS2D &dataS2D, const char* fileName)
{
  int numPins(dataS2D.GetSize(2));
  int numData(dataS2D.GetSize(1));

  std::ofstream myFile;
  myFile.open(fileName);
  //dataS2D.SetPrecision(10);

  double *dataPtr, *dataPtrEnd;
  dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]

  for (int pdx(0); pdx < numPins; ++pdx) {
    myFile << "P"<<pdx << std::endl;
    for (int idx(0); idx < numData; ++idx) {
      myFile << *dataPtr++ << std::endl;
    }
    myFile << std::endl;
  }
  myFile << std::endl;
  myFile.close();
}

bool VI100_DcvUtil::MeterCheck(utl_IPinML &iPins, double meterType, double &calFileMeterType)
{
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    double meter(0.0);
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        int const slot = sItr.getSlotId();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
            VI100CalData &calData(VI100CalData::reference(instr->getInstrInfo()));
            Core::HWContext::ResourcePusher push(hwc, (*sItr));
            meter = calData.meter.getElement()[0].getD(0);
        }
    }
    calFileMeterType = meter;
    if(meterType == meter)
        return true;
    else
        return false;
}

void VI100_DcvUtil::ProcessData(FloatM1D inputData, double &riseTime, double startV,double stopV, double &slewRate, double &overshootPct, 
    double &settleTime, double settlePct, int &secondOrder, double interSampleDelay, int verbose){
  double startPer = 0.1;
  double stopPer  = 0.9;
  int itrCount = 1;
  double p10Percent = 0.0;
  double p90Percent = 0.0;
  int p10Flag = 0;
  int p90Flag = 0;
  int t10Point = 0;
  int t90Point = 0;    
  bool isSecondOrder(false);

  RWFloatS1DIter meaItr = inputData[SITE_1].Begin();
  double prevVal(*meaItr);
  ++meaItr;
  p10Percent = stopV + (startV - stopV) * startPer;
  p90Percent = stopV + (startV - stopV) * stopPer;
  //std::cout << "p10Percent: " << p10Percent << std::endl;
  //std::cout << "p90Percent: " << p90Percent << std::endl;
  if(p90Percent > p10Percent) { // Rise
    for (; !meaItr.End(); ++meaItr, ++itrCount) {
      if((*meaItr > p10Percent) && (prevVal < p10Percent) && p10Flag == 0) {
        t10Point = itrCount;
        p10Flag = 1;
        if (0) std::cout << "Start (" << startPer*100 << "%) at sample: " << t10Point << " t10Point:" << inputData[SITE_1][t10Point] << std::endl;
      }
      if((*meaItr > p90Percent) && (prevVal < p90Percent) && p90Flag == 0) {
        t90Point = itrCount;
        p90Flag = 1;
        if (0) std::cout << "Stop  (" << stopPer*100 << "%) at sample: " << t90Point << " t90Point:" << inputData[SITE_1][t90Point] << std::endl;
      }       
    }
  }
  else { // Fall
    for (; !meaItr.End(); ++meaItr, ++itrCount) {
      if((*meaItr < p10Percent) && (prevVal > p10Percent) && p10Flag == 0) {
        t10Point = itrCount;
        p10Flag = 1;
        if (0) std::cout << "Start (" << startPer*100 << "%) at sample: " << t10Point << " t10Point:" << inputData[SITE_1][t10Point] << std::endl;
      }
      if((*meaItr < p90Percent) && (prevVal > p90Percent) && p90Flag == 0) {
        t90Point = itrCount;
        p90Flag = 1;
        if (0) std::cout << "Stop  (" << stopPer*100 << "%) at sample: " << t90Point << " t90Point:" << inputData[SITE_1][t90Point] << std::endl;
      }       
    }
  }

  if (t90Point == t10Point)
    ++t90Point;

  // Get voltage at the 10% and 90% points
  FloatM vt10pct = inputData[SITE_1][t10Point];
  FloatM vt90pct = inputData[SITE_1][t90Point];

  // Calculate the voltage and current of Slew Rate
  double samplingRate = 1.0 / interSampleDelay; // VI100 ADC samples at 2MHz
  double timeToCaptOneSample = 1 / samplingRate;             

  // y=mx+b linear interpolation
  double interpolated_10pct_Slope = (inputData[SITE_1][t10Point+1] - inputData[SITE_1][t10Point]);
  if (interpolated_10pct_Slope == 0)
    interpolated_10pct_Slope = inputData[SITE_1][t10Point];
  double interpolated_10pct_Intercept = inputData[SITE_1][t10Point+1] - interpolated_10pct_Slope * t10Point;
  double interpolated_10pct_Time = (p10Percent - interpolated_10pct_Intercept) / interpolated_10pct_Slope;
  double interpolated_Start_Time = (stopV - interpolated_10pct_Intercept) / interpolated_10pct_Slope;

  double interpolated_90pct_Slope = (inputData[SITE_1][t90Point+1] - inputData[SITE_1][t90Point]);
  if (interpolated_90pct_Slope == 0)
    interpolated_90pct_Slope = inputData[SITE_1][t90Point];

  double interpolated_90pct_Intercept = inputData[SITE_1][t90Point+1] - interpolated_90pct_Slope * t90Point;
  double interpolated_90pct_Time = (p90Percent - interpolated_90pct_Intercept) / interpolated_90pct_Slope;

  double tDelta = timeToCaptOneSample*(interpolated_90pct_Time-interpolated_10pct_Time);
  //double tDelta = timeToCaptOneSample*(t90Point-t10Point);
  riseTime = tDelta;
  slewRate = (p90Percent-p10Percent)/tDelta/1e6;//V/uS   

  FloatS1D maxMin = MATH.Xtrm(inputData[SITE_1]);
  double max = maxMin[0];
  int maxIdx = maxMin[1];
  double min = maxMin[2];
  int minIdx = maxMin[3];

  // startV and stopV are reversed
  if(p90Percent > p10Percent)
    overshootPct = ((max - startV) / (startV - stopV)) * 100;
  else
    overshootPct = ((min - startV) / (stopV - startV)) * 100;
  if (overshootPct > 5.0) {
    isSecondOrder = true;
    secondOrder = 1;
  }

  if (verbose > 1) {
    std::cout << "Start (" << startPer*100 << "%) at sample: " << t10Point << " t10Point:" << inputData[SITE_1][t10Point] << std::endl;
    std::cout << "Stop  (" << stopPer*100 << "%) at sample: " << t90Point << " t90Point:" << inputData[SITE_1][t90Point] << std::endl;
    std::cout << "interpolated_10pct_Time: " << interpolated_10pct_Time << "\n";
    std::cout << "interpolated_90pct_Time: " << interpolated_90pct_Time << "\n";
    std::cout << "isSecondOrder: " << isSecondOrder << "\n";
    std::cout << "RiseTime: " << riseTime << "s" << std::endl;
    std::cout << "Slew Rate: " << slewRate << std::endl;
    std::cout << "max: " << max << "V\n";
    std::cout << "overshootPct: " << overshootPct << "%\n";
  }

  if (isSecondOrder) {
    // Settle Time
    double timeToPeak = (maxIdx - interpolated_Start_Time) * timeToCaptOneSample;
    if(p90Percent < p10Percent)
      timeToPeak = (minIdx - interpolated_Start_Time) * timeToCaptOneSample;
    double a = -1 * MATH.Ln(overshootPct/100);
    double dampingFactor = sqrt(a/(M_PI*M_PI + a));
    double naturalFreq = M_PI / (timeToPeak *  sqrt(1-(dampingFactor*dampingFactor)));
    double tau = -MATH.Ln(settlePct);
    settleTime = tau/(dampingFactor*naturalFreq);

    if (verbose > 1) {
      std::cout << "Second Order\n";
      std::cout << "timeToPeak: " << timeToPeak << "s\n";
      std::cout << "a: " << a << "\n";
      std::cout << "dampingFactor: " << dampingFactor << "\n";
      std::cout << "naturalFreq: " << naturalFreq << "\n";
      std::cout << "tau: " << tau << "\n";
      std::cout << "settleTime: " << settleTime << "s\n";
    }
  }
  else {
    settleTime = -MATH.Ln(settlePct) * riseTime / MATH.Ln(stopPer/startPer);
    if (verbose > 1) {
      std::cout << "First Order\n";
      std::cout << "settleTime: " << settleTime << "s\n";
    }
  }
}

void VI100_DcvUtil::GetFwHotSwitchEventsCount(utl_IPinML &iPins, std::string test) {
  using namespace LTXC::PHX_VI100::SEG1::VIC;  
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    int slot = (*segItr).getSlotId();
    int segNum = (*segItr).getFirstResourceItem().getInstrRelativeId() / PHX_VI100::MAX_RESOURCES_PER_SEGMENT + 1;
    unsigned count(0);
    count = reg.read(DBG_CON) & 0xffff;
    std::cout << "Testt: " << test << " Slot: " << slot << " Seg: " << segNum << " Count: " << count << std::endl;
  }
}

// --------------------------------------------------------------------------
void VI100_DcvUtil::getSafeAPins(const utl_IPinML &iPins, UTL::PinML &viSafeAPins, utl_IPinML &viSafeAiPins, bool skipSafetyCheck)
{
  UTL::PinML viAPins;
  utl_IPinML viAiPins;
  getAPins(iPins, viAPins, viAiPins);
  if(skipSafetyCheck) {
    viSafeAPins = viAPins;
    viSafeAiPins = viAiPins;
    std::cout << "+/-5V Rail safety check skipped" << std::endl;
  }
  else {
    FloatM simM = 0;
    double loLim(0.0);
    double hiLim(0.0);
    double forceV(0.250);
    double iRange(5e-6);
    double samples(2048);
  
    PinGroupFilter filtPinsPerSlot(viAiPins,1);
    SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    for (SlotIPinMLMap::iterator slotIter = slotPinsGrpBySlotMap.begin(); slotIter != slotPinsGrpBySlotMap.end(); ++slotIter) {
      int slot = (*slotIter).first;
      utl_IPinML iPinsPerSlot = (*slotIter).second;
      UTL::PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      VI100_DcvUtil::ConnectKelvinSwitches(iPinsPerSlot, VI100_DcvUtil::HS_LS, VI100_DcvUtil::CONNECT);
      UnsignedM1D sampleCount = VI.GetMeasureSamples(pinsPerSlot);
      FloatM1D measureIM1D(pinsPerSlot.GetNumPins());
      bool testPassed(true);
      VI.SetMeasureVRange(pinsPerSlot, VI100_DcvUtil::r1p25V);
      VI.SetClampsI(pinsPerSlot, iRange, -iRange);
      VI.SetMeasureIRange(pinsPerSlot, iRange);
      VI.SetMeasureSamples(pinsPerSlot, samples);
      
      VI.ForceV(pinsPerSlot, forceV);
      VI.Gate(pinsPerSlot, VI_GATE_ON);
      Cosmos::MicroSecDelay::wait(3000);//3ms delay
      VI.MeasureIAverage(pinsPerSlot, measureIM1D, simM);

      FloatM1D myIrange = VI.GetMeasureIRange(pinsPerSlot);    
      loLim = 3e-6;
      hiLim = 5.5e-6;
      if(VI100_DcvUtil::isSim())
        measureIM1D[SITE_1] = 4.25e-6;
      std::stringstream measureCurrentDlogMsg;    
      measureCurrentDlogMsg << "ADC MI / Range " << std::setprecision(1) << Cosmos::AmperageValue(myIrange[SITE_1][0]);
      testPassed &= VI100_DcvUtil::DLog(
        /* testID    */ 999,
        /* utl_IPinML*/ iPinsPerSlot,
        /* FloatS1D  */ measureIM1D[SITE_1],
        /* expected  */ 4.25e-6,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_AMP,
        /* comment   */ measureCurrentDlogMsg.str().c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR);
      
      if(testPassed)
        viSafeAPins += pinsPerSlot;
      else {
        std::ostringstream msg;
        msg << "Slot" << slot << " skipped due to a possible fault in the Floating +/- 5V rail";
        std::cout << msg.str() << std::endl;
      }
      VI.SetMeasureSamples(pinsPerSlot, sampleCount);
      VI.ForceV(pinsPerSlot, 0);
      VI.Gate(pinsPerSlot, VI_GATE_OFF_LOZ);
      Cosmos::MicroSecDelay::wait(3000);//3ms delay
      VI100_DcvUtil::ConnectKelvinSwitches(iPinsPerSlot, VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);
    }
    viSafeAiPins = UTL_GetInternalPinML(viSafeAPins);
  }
}
