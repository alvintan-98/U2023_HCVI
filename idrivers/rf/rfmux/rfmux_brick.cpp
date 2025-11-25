/*************************************************************************\
* (c) Copyright 2023, Cohu Inc. , Cohu Inc.                                *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
#include "rfmux_brick.h" // First include to assure can compile standalone
#include "rfmux_module.h"

#include "rfmux_driver.h"
#include "XDB/Xseries/derived/registers/REDDRAGON_BRICK.h" //FIXME

#include "instrument_generic/generic/Instrument.h"

using namespace RFMUX;
using namespace LTXC;
using namespace UTL;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::RFMUX_BRICK()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_BRICK::RFMUX_BRICK(Xseries::RF_ModuleSupportBoard &cfg, int id):
    RFSystem::MsbBrick(cfg, id)
{

  if (RFMUX_DRIVER::IsDebugPrintActive())
    RFMUX_DRIVER::GetDebugLog() << "RFMUX_BRICK::RFMUX_BRICK() = " << cfg << std::endl;
    
   // ProbeModules(); //now done in finalizeConfig
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::~RFMUX_BRICK()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_BRICK::~RFMUX_BRICK()
{
  if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_BRICK::~RFMUX_BRICK()" << std::endl;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::ProbeModules()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//TODO: Detecting modules and creating module objs is now done with ::finalizeConfig - do we need this method?
bool RFMUX_BRICK::ProbeModules()
{
  if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_BRICK::ProbeModules()" << std::endl;
        
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    enableDataBusClock(hwc, true);
    
    bool reinit(!getModuleMap().empty());
    

    Xseries::RF_ModuleSupportBoard &msbCfg(getConfigMod());
    // loop all module slots
    for(int hwId = 0; hwId < RFMUX_PORT_MODULES; hwId++ ) // Look for modules 1-7 (idx 0-6) (FIXME add constant)
    {
        Xseries::RF_BrickModule &cfgMod(msbCfg.getMsbModule(hwId));
        RF_MODULE baseId(static_cast<RF_MODULE>(hwId+1)); // Convert to 1's based RF_MODULE_#
        if (reinit && !using_sim) { // TestBrick to get here, re-read module setup.
            cfgMod.setState(Xseries::RF_BrickModule::NameSimId::Reconfigurable); // Set to reconfigure rev/id info.
            cfgMod.hwProbe(hwc); // Probe the module.  This powers it up.
            cfgMod.configFinalize(hwc, Core::InstrumentConfig::Update); // Update ID and Fpga rev.
        }
        
         //_modules[hwId] = baseId;
         if (!getModule(baseId))
         {  
         
           if (RFMUX_DRIVER::IsDebugPrintActive())
                RFMUX_DRIVER::GetDebugLog() << "RFMUX_BRICK::ProbeModules(brick=" << getBrickId() << ") - Creating Module Object #" << (hwId+1) << std::endl;
            
            setMsbModule(new RFMUX_MODULE(cfgMod));
         }
        
    }
   return false; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::finalizeConfig()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_BRICK::finalizeConfig()
{
	const Core::Instrument::InstrModList &modList(getInstrInfo().getInstr().getModules());
	_numModules = 0;
	std::vector<bool> installedModules (9, false); //8 modules slots + msb
	bool moduleInInvalidSlot = false;

	for(unsigned int i(0); i < modList.size(); ++i) {
		Core::InstrumentModule *mod(modList[i]);
		if (mod == &getConfigMod()) continue; // MSB Brick module.

    
		LTXC::Xseries::RF_BrickModule *bMod(dynamic_cast<LTXC::Xseries::RF_BrickModule*>(mod));
		if (bMod && bMod->isConfigured()) {
			setMsbModule(new RFMUX_MODULE(*bMod));
			//TODO: RD8 ProbeModule calls bMod->SetState, ->hwProbe, ->configFinalize, do we need them?

			int modSlot = bMod->getModNum() + 1;
			//only recognize modules in slot 1-4 as real modules, since driver looks for those
			if (modSlot <= 4)
                _numModules++;
			
			if (modSlot >= 0 && modSlot < installedModules.size())
                installedModules[modSlot] = true;
		
            if (modSlot >= 5 && modSlot <= 8)
                moduleInInvalidSlot = true;
		}
	}
	
    std::stringstream configStr;
    configStr << "[";
    //slot 0 is MSB
    for (int i = 1; i < installedModules.size(); i++)
    {
       if (installedModules[i])
        configStr << " " << i;
       else
        configStr << " x";
    }
    configStr << " ]"; //result [ 1 2 3 4 x x x x ]
    
    
    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_BRICK::Brick Configuration Detected: " << configStr.str().c_str() << std::endl;
	
	if (_numModules == 0 || _numModules % 2) //if none or odd number of modules, invalid configuration, warn the user
	{
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid number of modules installed in PORTEXP brick- some PORTEXP pins will not work. System requires two modules for single brick base RF system (must be in slots 1 and 3), or four modules for dual brick base RF system (must be in slots 1 to 4).", 
                                                UTL_VOID, NO_SITES, "Valid Modules Detected", IntS(_numModules), "Brick Configuration Found (x = no module)", StringS(configStr.str().c_str()), __FILE__, __LINE__);
	}
	
	if (using_sim && _numModules < 4 && moduleInInvalidSlot) //REMOVE using_sim when real HW arrives
	{
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Module(s) detected in invalid slot of PORTEXP brick. System requires two modules for single brick base RF system in slots 1 and 3, or four modules for dual brick base RF system in slots 1 to 4.", 
                                                UTL_VOID, NO_SITES, "Brick Configuration Found (x = no module)", StringS(configStr.str().c_str()), __FILE__, __LINE__);
	}

	
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::GetModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFMUX_MODULE* RFMUX_BRICK::GetModule(RF_MODULE module)
{
    if (module >= RF_MODULE_1 && module <= RFMUX_PORT_MODULES)
    {
        RFMUX_MODULE* curMuxMod = dynamic_cast<RFMUX_MODULE*>(getMsbModule(module));
        return curMuxMod;
    } 
    else
        return 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_BRICK::reset(LTXC::Core::HWContext& hwc, bool full)
{
  if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_BRICK::reset(full = " << full << ")" << std::endl;
        
    enableDataBusClock(hwc, true);

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());

    // reset modules
    //TODO: Is there a better way to loop all modules?
    for (RF_MODULE module(RF_MODULE_1); module <= RFMUX_PORT_MODULES; ++module)
    {
        RFMUX_MODULE* curMuxMod = dynamic_cast<RFMUX_MODULE*>(getMsbModule(module));
        if (curMuxMod)
            curMuxMod->reset(hwc, false);
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::initialize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_BRICK::initialize(LTXC::Core::HWContext &hwc)
{
    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_BRICK::initialize()" << std::endl;

    reset(hwc, true);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::shutdown()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_BRICK::shutdown(LTXC::Core::HWContext &hwc)
{
    reset(hwc, true);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::readRevision()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int RFMUX_BRICK::readRevision(Core::HWContext& hwc)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegBus());

    //FPGA_REV register returns 1byte minor revision, 1 byte major revision
    int result = reg.read(/*FPGA_REV*/0x8);

    //return just major for now
    result &= 0x00FF;

    return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFMUX_BRICK::dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUX_BRICK::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUX_BRICK::dump()" << std::endl;

    // dump modules
    //TODO: Is there a better way to loop all modules?
    for (RF_MODULE module(RF_MODULE_1); module <= RFMUX_PORT_MODULES; ++module)
    {
        RFMUX_MODULE* curMuxMod = dynamic_cast<RFMUX_MODULE*>(getMsbModule(module));
        if (curMuxMod)
            curMuxMod->dump(hwc, ostr, offs);
    }

}