/*************************************************************************\
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// DPS1_TcalFB.cpp
//
// Implements the DPS1 Timing Cal FingerBoard
//
// Generated and maintained by comparing with DPS1_TcalFB.cpp

#include "DPS1_TcalFB.h"

#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"  //for TesterBusIf.h
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"


#include <vector>                                               // for std::vector
#include <algorithm>                                            // for std::min

using namespace LTXC;
using namespace Core;
using namespace LTXC::Phoenix;

// Unnamed namespaces do not work as documented.  Use a unique name in each file
namespace DPS1_TCALFB_CPP {
	// TODO:  The string name below is probably not the correct part name for
	// Tcal fingercard, but it does match what is currently found in EEPROM.
	CommonSys::FingerChickletFactory<LTXC::PHX_DPS1::DPS1_TcalFB> DPS1_TcalFBFac("LTXC_FB_DPS1");
}

namespace LTXC {
namespace PHX_DPS1 {

//-----------------------------------------------------------------------------

DPS1_TcalFB::DPS1_TcalFB(CommonSys::LoadBoard &par, const std::string& name, Core::I2C_Bus& i2c, int devId)
	: CommonSys::FingerChickletModule(par, name, i2c, devId)
	, _i2c(i2c)
	, _tcal_fpga(_i2c, /*devId*/120, Core::I2C_Bus::S400k) // 120 = 0x78 is the address of the Fpga on the TCal finger board
	, _tcal_dac(_i2c,  /*devId*/ 52, Core::I2C_Bus::S400k) //  52 = 0x34 is the address of the DAC on the TCal finger board
{
}

void DPS1_TcalFB::resetSerial(HWContext& hwc)
{
	// Stop the counters to reduce noise, but does not clear them. Opens the relay
	_tcal_fpga.writeReg(hwc, COUNTER_CSR, ST_CTRS_WE | SLOT_CAL_RLY_WE );
}

void DPS1_TcalFB::setTermCount(HWContext& hwc, unsigned int terminalCount)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
  _tcal_fpga.initI2c( hwc);
	_tcal_fpga.writeI2cDirect(hwc, COUNTER_CSR, ST_CTRS_WE);                   // Stop the counters
 _tcal_fpga.writeI2cDirect(hwc, TERMINAL_COUNT, terminalCount); //set the counts

}

void DPS1_TcalFB::stopCounters(HWContext& hwc)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_tcal_fpga.writeI2cDirect(hwc, COUNTER_CSR, ST_CTRS_WE);                   // Stop
	_tcal_fpga.disableI2c( hwc);
}

//-----------------------------------------------------------------------------
// Reads single finger-group counter
bool DPS1_TcalFB::readSingleCounter(
	Core::HWContext &hwc,
	unsigned short &counterValue,
	size_t counterNum)
{
    Tcal_FB_FPGA::REG_ADDR_TYPE regSel = COUNTER_COUNT0;
    regSel += counterNum * 4;

    unsigned short cycleCount;
    int CYCLE_COUNT=0x8;
    _tcal_fpga.readReg(hwc, CYCLE_COUNT, cycleCount);
 
    if (counterNum > 11)
		return false;

    _tcal_fpga.readReg(hwc, regSel, counterValue);
    return true;
}
//-----------------------------------------------------------------------------
// Reads up to 12 finger-group counters
bool DPS1_TcalFB::readCounters(
	Core::HWContext              &hwc,
	std::vector<unsigned short > &counterValues)
{
	bool status = true;
	Tcal_FB_FPGA::REG_ADDR_TYPE regSel = COUNTER_COUNT0;
	Tcal_FB_FPGA::REG_ADDR_TYPE regIncr = (COUNTER_COUNT1 - COUNTER_COUNT0); // 4

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	unsigned short regVal;
	_tcal_fpga.readI2cDirect(hwc, COUNTER_CSR, regVal);
	// If the counters are running, check if the terminal count has been reached before reading.
	if ((regVal & TERM_CNT_R != TERM_CNT_R ) && (regVal & ST_CTRS == ST_CTRS )){ 
		std::cout << "****DPS1_TcalFB::readCounters: Terminal count has not been reached.  COUNTER_CSR= 0x" << std::hex <<  regVal<< std::dec << std::endl;
		status = false;
	}

	counterValues.resize(12); // Always size it to 12 counters.
	// loop on every channel and convert the channels to the node.
	// Then Read the counter corresponding to the node
	for (RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
		int chNum= rItr.getInstrRelativeId();
		int node=chNum/16;
		regSel = COUNTER_COUNT0 +(node*regIncr);
		_tcal_fpga.readI2cDirect(hwc, regSel, counterValues[node]);
	}

	return status;
}

//-----------------------------------------------------------------------------
// Stops the counters, clears the counters, and re-starts

bool DPS1_TcalFB::startCounters(HWContext& hwc)
{

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.

	_tcal_fpga.writeI2cDirect(hwc, COUNTER_CSR, ST_CTRS_WE);                   // Stop
	_tcal_fpga.writeI2cDirect(hwc,     COUNTER_CSR, (RST_CTRS_WE | RST_CTRS)); // Clear
  _tcal_fpga.writeI2cDirect(hwc, COUNTER_CSR,   RST_CTRS_WE | (ST_CTRS_WE | ST_CTRS));  //  (take the reset off) and start.

	return (true);
}

//-----------------------------------------------------------------------------
// connectPhaseDetector()
// Parameters:
//   closed - true = close, false = open
// Returns the parameter value
bool DPS1_TcalFB::connectPhaseDetector(HWContext& hwc, bool closed)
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
// Returns: Pointer to pre-existing instance of GX1_TcalFB if finger card is installed,
//          otherwise returns NULL
DPS1_TcalFB *DPS1_TcalFB::instance(int slotNum)
{
    Core::Instrument *curLB(NULL);
    int modNum;
    Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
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
        std::cout << "DPS1_TcalFB::instance : No loadboard detected for module " << modNum << std::endl;
        return NULL;
    }

    std::stringstream fingerName;
    fingerName << "FingerSlot" << fingerSlotNum;
    Core::InstrumentModule *curMod = lbrd->findModule(fingerName.str());
    if (curMod == NULL)
    {
        std::cout << "DPS1_TcalFB::instance : No fingerboard detected for slot " << slotNum << std::endl;
        return NULL;
    }

    if (curMod->getId().getFullName() != "LTXC_FB_DPS1")
    {
        std::cout

            << "Incorrect fingerboard (" << curMod->getId().getFullName()
            << ") detected for slot " << slotNum
            << " expected LTXC_FB_DPS1" << std::endl;
        return NULL;
    }

    return static_cast<DPS1_TcalFB *>(curMod);
}

//-----------------------------------------------------------------------------

bool DPS1_TcalFB::setDAC_ReferenceLevel(Core::HWContext & hwc)
{
	_tcal_dac.writeReg(hwc, ENABLE_REF, 0x0);
	_tcal_fpga.disableI2c( hwc);

    return false;
}

//-----------------------------------------------------------------------------

bool DPS1_TcalFB::setComparatorLevel(Core::HWContext & hwc, double voltage)
{

	float tmp = ( voltage / (2.5 / 4096.0) ) * 16.0 + 0.5  ;  // for 0.75V: 19660.8 before rounding; after: 19661 
	unsigned int dacVal =   static_cast <unsigned int >  ( tmp ) ;
	_tcal_dac.writeI2cDirect(hwc, CODE_LOAD, dacVal);

    return false;
}

//-----------------------------------------------------------------------------
bool DPS1_TcalFB::isDAC_Available(Core::HWContext & hwc)
{
	bool Error(false);
	Error = _tcal_dac.isAvailable(hwc);
	return (Error);
}
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
bool DPS1_TcalFB::isFPGA_Available(Core::HWContext & hwc)
{
	bool Error(false);
	Error = _tcal_fpga.isAvailable(hwc);
	return (Error);
}
//-----------------------------------------------------------------------------

}; // end namespace PHX_DPS1
}; // end namespace LTXC

