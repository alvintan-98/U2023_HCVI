/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// MP1_TcalFB.cpp
//
// Implements the MP1 Timing Cal FingerBoard
//

#include "MP1_TcalFB.h"

#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"  //for TesterBusIf.h
#include "core/testerbus/resource/SlotRsrcIter.h"


#include <vector>                                               // for std::vector
#include <algorithm>                                            // for std::min

using namespace LTXC;
using namespace Core;
using namespace LTXC::Phoenix;

// Unnamed namespaces do not work as documented.  Use a unique name in each file.
namespace MP1_TCALFB_CPP {
	// TODO:  The string name below is probably not the correct part name for
	// the Tcal fingercard, but it does match what is currently found in EEPROM.
	CommonSys::FingerChickletFactory<LTXC::PHX_MP1::MP1_TcalFB> MP1_TcalFBFac("LTXC_FB_MP1");
}

namespace LTXC {
namespace PHX_MP1 {

//-----------------------------------------------------------------------------

MP1_TcalFB::MP1_TcalFB(CommonSys::LoadBoard &par, const std::string& name, Core::I2C_Bus& i2c, int devId)
	: CommonSys::FingerChickletModule(par, name, i2c, devId)
	, _i2c(i2c)
	, _tcal_fpga(_i2c, /*devId*/120, Core::I2C_Bus::S400k) // 120 is the Fpga on the TCal finger board
{
}

void MP1_TcalFB::resetSerial(HWContext& hwc)
{
	// Stop the counters to reduce noise, but does not clear them. Opens the relay
	_tcal_fpga.writeReg(hwc, COUNTER_CSR, ST_CTRS_WE | SLOT_CAL_RLY_WE );
}

//-----------------------------------------------------------------------------
// Reads single finger-group counter
bool MP1_TcalFB::readSingleCounter(
	Core::HWContext &hwc,
	unsigned short &counterValue,
	size_t counterNum)
{
    Tcal_FB_FPGA::REG_ADDR_TYPE regSel = COUNTER_COUNT0;
    regSel += counterNum * 4;

    unsigned short cycleCount;
    int CYCLE_COUNT=0x8;
    _tcal_fpga.readReg(hwc, CYCLE_COUNT, cycleCount);
    if (cycleCount !=256)
    std::cout <<"********************************************cycleCount did not finish should be 256************** ="<<cycleCount<<std::endl;

    if (counterNum > 11)
		return false;

    _tcal_fpga.readReg(hwc, regSel, counterValue);
    return true;
}

//-----------------------------------------------------------------------------
// Reads up to 12 finger-group counters
bool MP1_TcalFB::readCounters(
	Core::HWContext              &hwc,
	std::vector<unsigned short > &counterValues,
	size_t                        numCounters)
{
	Tcal_FB_FPGA::REG_ADDR_TYPE regSel = COUNTER_COUNT0;
	Tcal_FB_FPGA::REG_ADDR_TYPE regIncr = (COUNTER_COUNT1 - COUNTER_COUNT0); // 4

	numCounters = std::min(numCounters, (size_t)12);    // 32_to_64_porting
	counterValues.resize(numCounters);
	for (size_t i = 0; i < numCounters; ++i, regSel += regIncr)
	{
		_tcal_fpga.readReg(hwc, regSel, counterValues[i]);
	}
	return true;
}

//-----------------------------------------------------------------------------
// Stops the counters, sets the terminal count, clears the counters, and re-starts
// Does not re-start if the requested terminal count is zero.
// Returns true if started, false if not started.
bool MP1_TcalFB::startCounters(HWContext& hwc, unsigned int terminalCount)
{
	_tcal_fpga.writeReg(hwc, COUNTER_CSR, ST_CTRS_WE);                   // Stop
	_tcal_fpga.writeReg(hwc, TERMINAL_COUNT, terminalCount);
	_tcal_fpga.writeReg(hwc,     COUNTER_CSR, (RST_CTRS_WE | RST_CTRS)); // Clear
	if (terminalCount != 0) {
		_tcal_fpga.writeReg(hwc, COUNTER_CSR,   RST_CTRS_WE);  //  (take the reset off)
 		_tcal_fpga.writeReg(hwc, COUNTER_CSR,  (ST_CTRS_WE | ST_CTRS));  // Start (reset is off)
	}
	return (terminalCount != 0);
}

//-----------------------------------------------------------------------------
// connectPhaseDetector()
// Parameters:
//   closed - true = close, false = open
// Returns the parameter value
bool MP1_TcalFB::connectPhaseDetector(HWContext& hwc, bool closed)
{
	Tcal_FB_FPGA::REG_VALUE_TYPE regVal = SLOT_CAL_RLY_WE;
	if (closed) {
		regVal |= SLOT_CAL_RLY;
	}
	_tcal_fpga.writeReg(hwc, COUNTER_CSR, regVal);
	return closed;
}

//-----------------------------------------------------------------------------
// instance()
// Paremeters:
//    slotNum - which slot do we want
// Returns: Pointer to pre-existing instance of MP1_TcalFB if finger card is installed,
//          otherwise returns NULL
MP1_TcalFB *MP1_TcalFB::instance(int slotNum)
{
    Core::Instrument *curLB(NULL);
    Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int modNum;
    int fingerSlotNum(translator.systemSlot2physicalCageSlot(slotNum, modNum));

    Core::Resource handlerRsrc("LoadBoardHandler");

    Core::Instrument *lbrd(NULL);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    //Iterate over all LBs to find the one on the same IMA
    for(Core::SlotRsrcIter sltItr(handlerRsrc); !sltItr.atEnd(); ++sltItr)
    {
        CommonSys::LoadBoard *tryLb(dynamic_cast<CommonSys::LoadBoard*> (&sltItr.getInstrument()));
        CommonSys::LoadBoard::HwInterface &lbrdIf (tryLb->getHwInterface());
        int mod;
        translator.systemSlot2physicalCageSlot(lbrdIf.getProvider().getSlotId(), mod);

        if (mod == modNum) {
            lbrd = tryLb;
            break;
        }

    }  //slot iter

    if (!lbrd) {
        std::cout << "MP1_TcalFB::instance : No loadboard detected for module " << modNum << std::endl;
        return NULL;
    }

    std::stringstream fingerName;
    fingerName << "FingerSlot" << fingerSlotNum;
    Core::InstrumentModule *curMod = lbrd->findModule(fingerName.str());
    if (curMod == NULL)
    {
        std::cout << "MP1_TcalFB::instance : No fingerboard detected for slot " << slotNum << std::endl;
        return NULL;
    }

    if (curMod->getId().getFullName() != "LTXC_FB_MP1")
    {
        std::cout

            << "Incorrect fingerboard (" << curMod->getId().getFullName()
            << ") detected for slot " << slotNum
            << " expected LTXC_FB_MP1" << std::endl;
        return NULL;
    }

    return static_cast<MP1_TcalFB *>(curMod);
}

//-----------------------------------------------------------------------------

bool MP1_TcalFB::setComparatorLevel(HWContext& /*hwc*/, double /*voltage*/)
{
    return true;
}

//-----------------------------------------------------------------------------
}; // end namespace PHX_MP1
}; // end namespace LTXC

