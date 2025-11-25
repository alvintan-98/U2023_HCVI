/*************************************************************************\
* (c) Copyright 2023, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "rfmux_hardware.h" // First include to assure can compile standalone.

#include "rfmux_driver.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RFMUX;
using namespace LTXC;
using namespace UTL;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::RFMUX_HARDWARE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_HARDWARE::RFMUX_HARDWARE() : 
    RFSystem::AreaHardware("RFMUXArea"),
    _rfmuxBrick(0), _variationId(-1), _rfMUXCalObj(0), _baseInstrumentCalObj(0)
{
    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_HARDWARE::RFMUX_HARDWARE()"  << std::endl;

	RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
	if (!rfConfig.isConfigValid())
    return;  // No config info.
	
	Cosmos::BitMask detectedSlots;
	Core::Resource rdRsrcs(UTL_HWTYPE_RFMUX);
	std::cout<<" RFMUX Hardware::rfmuxRsrcs="<<rdRsrcs<<std::endl;
 
	for(Core::SlotRsrcIter slotItr(rdRsrcs); !slotItr.atEnd(); ++slotItr) {
		const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem()); 
		const RFSystem::HwConfigTable::InstrHelper *bHelper(rfConfig.getHelper(slotRItem));
		if (!bHelper) {
			std::cout<<" Invalid RFMUX config. RFMUX detected but not part of RF Config: "<<*slotItr<<std::endl;
			continue;
		}
		int brickId(bHelper->getConfigTypeId());
		detectedSlots += slotItr.getSlotId();
		const Core::Instrument::InstrModList &modList(bHelper->getInstrInfo().getInstr().getModules());
		LTXC::Xseries::RF_ModuleSupportBoard *msb(0);		
		for(unsigned int i(0); (!msb && i < modList.size()); ++i)
			msb = dynamic_cast<LTXC::Xseries::RF_ModuleSupportBoard*>(modList[i]);

		if (!msb) {
			std::cout<<" *** RFMUXHW: Brick"<<brickId<<" Not configured: "<<bHelper->getInstrInfo()<<std::endl;
			continue; // Nothing to add if brick is not valid.
		}

		_rfmuxBrick = new RFMUX_BRICK(*msb, brickId);
		_rfmuxBrick->finalizeConfig();
		setBrick(_rfmuxBrick);
	}
	
	if (_rfmuxBrick)
        _variationId = stoi(_rfmuxBrick->getInstrInfo().getId().variationId());
	
	//build Port to Ref Port Map
	for (int i = 0; i < 4; i++)
	{
        _portToRefPortMap[33 + (i * 8)] = 25;
        _portToRefPortMap[34 + (i * 8)] = 26;
        _portToRefPortMap[35 + (i * 8)] = 27;
        _portToRefPortMap[36 + (i * 8)] = 28;
        _portToRefPortMap[37 + (i * 8)] = 29;
        _portToRefPortMap[38 + (i * 8)] = 30;
        _portToRefPortMap[39 + (i * 8)] = 31;
        _portToRefPortMap[40 + (i * 8)] = 32;
	}

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::~RFMUX_HARDWARE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_HARDWARE::~RFMUX_HARDWARE()
{
   // UTL_CAL_OBJECTS_LIST::DeRegisterCalObject(CalObjectHelper::getName());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::get()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_HARDWARE &RFMUX_HARDWARE::get()
{
	static RFMUX_HARDWARE *self(new RFMUX_HARDWARE()); // Compiler assures one time thread safe instantiation.
	return *self;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::GetBrick()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_BRICK *RFMUX_HARDWARE::GetBrick() const
{
    return _rfmuxBrick;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::GetModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_MODULE *RFMUX_HARDWARE::GetModule(UTL::RF_MODULE mod) const
{
    return _rfmuxBrick? _rfmuxBrick->GetModule(mod) : NULL;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::isSourceRFDualBrick()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RFMUX_HARDWARE::isSourceRFDualBrick()
{
    return _rfmuxBrick? _rfmuxBrick->numMsbModules() > 2 : false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::GetReferencePort
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int RFMUX_HARDWARE::GetReferencePort(int portmuxPort)
{
    //return base RF reference pin for that PortMux port, or return pin itself if 1..32
    if (_portToRefPortMap.find(portmuxPort) != _portToRefPortMap.end())
        return _portToRefPortMap[portmuxPort];
    else
        return portmuxPort;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_HARDWARE::initialize(Core::HWContext &hwc)
{
    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_HARDWARE::initialize()" << std::endl;

    // get cal object pointer (or create new one)
    _rfMUXCalObj = (RFMUX_CAL_OBJECT*)UTL_CAL_OBJECTS_LIST::GetCalObject("PORTEXP");
    if (!_rfMUXCalObj) {
        _rfMUXCalObj = new RFMUX_CAL_OBJECT(isSourceRFDualBrick());
        UTL_CAL_OBJECTS_LIST::RegisterCalObject("PORTEXP", _rfMUXCalObj);
    }

    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "   BRICKS=" << getNumBricks() << std::endl;

	setSbcClock(hwc, 1);

    //initialize brick
    if (_rfmuxBrick)
        _rfmuxBrick->initialize(hwc);

	setSbcClock(hwc, 0);

    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_HARDWARE Initialized" << std::endl;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::shutdown()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_HARDWARE::shutdown(Core::HWContext &hwc)
{
    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_HARDWARE::shutdown()" << std::endl;

	setSbcClock(hwc, 1);
	for(RFSystem::BrickMap::const_iterator itr(getBrickMap().begin()), etr(getBrickMap().end()); itr != etr; ++itr)
		itr->second->shutdown(hwc);

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_HARDWARE::dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_HARDWARE::dump()
{
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    GetBrick()->dump(hwc, std::cout);
}
