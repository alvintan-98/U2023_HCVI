/*
 * @file rfmux_common_api.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Joao Mendes               06/20/2023           Implementation of SetAttenUser() API Property Class
 *@author Venkat Kandasamy          05/23/2023           Created, Only add common API's into this file.
 *
 */
#include "rfmux_config.h" // first include to assure can build standalone
#include "rfmux_common_api.h" // first include to assure can build standalone
#include "rfmux_global_init.h"
#include "rfmux_hardware.h"
#include "rfmux_module.h"
#include "rfmux_cache_manager.h"

using namespace RFMUX;

namespace
{
    RFMUX_CACHE_MANAGER &cacheMan(RFMUX_CACHE_MANAGER::get());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_SETUP::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_SETUP::Write(const StringS& value)
{
    // trace
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_SETUP::Write()" << std::endl;

    // call Setup Init
    cacheMan.SetupInit->Write(value);

    // Get setup from the system setupManager.
    UTL_RF_SETUP *curSetup(GlobalInit::get().setupMgr->GetSetupToResolve());
    if (!curSetup || (!curSetup->IsHWTypeValid(RFMUX_DRIVER::GetHardwareType())))
        return; // Invalid setup or setup does not have rfmux channels, skip any further processing.

    UTL_RF_SETUP_PIN *setupPin= curSetup->FirstPin();
    if (RFMUX_DRIVER::IsDebugPrintActive()) {
        RFMUX_DRIVER::GetDebugLog() << " RFMUX_DoSetup Got Here: name=" << value
                                  << " curSetupName=" << curSetup->GetSetupName()
                                  << " First OverlayPin=" << setupPin->GetOverlayPins()
                                  << " / BaseRFPin=" << setupPin->GetPins()
                                  << std::endl;
    }

    StringS value_setup(curSetup->GetSerialMapName());
    //int serMapSize = curSetup->GetSerialMapSize();
    bool status(false);

    // Check for a valid Serial Map name
    if (value_setup == UTL_VOID) // Old code without serial map
    { 
        // Setup the correct map sizes.  Size of 1 for no serial map
        do 
        {
            setupPin->AllocMaps(1);
        }
        while ( (setupPin = curSetup->NextPin()) );

        // mark port modules used for measure, rejecting multiple ports used per port module
        status = CheckPortModuleConstraint(curSetup);   

        // save resolved status
        // because this is a pinless property, all active RF drivers get called
        // in this case of base (RD) and overlay (PORTEXP) systems, each driver will resolve and call setupMgr->SetResolved()
        //
        // here we check: if setup already processed by other driver and failed to resolve, then keep setup resolved = false
        // Driver run order is alphabetical, so 'reddragon' always runs before 'rfmux', but 
        // future base instruments might not necessarily be first so will need to use this logic
        bool alreadyProcessed = GlobalInit::get().setupMgr->GetProcessed();
        bool previousResolveStatus = GlobalInit::get().setupMgr->GetResolved();

        if (alreadyProcessed)
            GlobalInit::get().setupMgr->SetResolved(status && previousResolveStatus);
        else
            GlobalInit::get().setupMgr->SetResolved(status);
    }        
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_SETUP::GetRefPortandAllSecPortsStringSFromPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_SETUP::GetRefPortandAllSecPortsStringSFromPort (int port, StringS& refPortStringS, StringS& allSecPortsStringS)
{
    // calculate RD Ref Port and convert to string
    int rdRefPort = port;
    while (rdRefPort > 32) rdRefPort -= 8;
    std::string refPortStr = "RF" + std::to_string(rdRefPort);
    refPortStringS = refPortStr.c_str();
    
    // form string of all ports served by that RD ref port
    std::stringstream portsServedByRef;
    for (int i = 1; i <= RFMUX_MOD_PORTS_PER_SECTION; i++)
    {
        portsServedByRef << "RF" << rdRefPort + 8 * i;
        if (i != RFMUX_MOD_PORTS_PER_SECTION)
            portsServedByRef << ", ";
    }
    allSecPortsStringS = portsServedByRef.str().c_str();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_SETUP::CheckPortModuleConstraint()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFMUX_PR_SETUP::CheckPortModuleConstraint(UTL_RF_SETUP *curSetup)
{
    // trace
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_SETUP::CheckPortModuleConstraint()" << std::endl;

    // mark all modules and its 2 sections as available for source and measure
    // each module has 2 input RD pins, that can be programmed independently for each module section
    bool used_src[RFMUX_PORT_MODULES][RFMUX_MODULE_SECTIONS];
    bool used_msr[RFMUX_PORT_MODULES][RFMUX_MODULE_SECTIONS];
    bool used_ref_port[RFMUX_PORT_MODULES][RFMUX_MODULE_SECTIONS];
    int rfmux_port_used[RFMUX_PORT_MODULES][RFMUX_MODULE_SECTIONS];
    std::vector<int> portsBeingUsed[RFMUX_PORT_MODULES][RFMUX_MODULE_SECTIONS]; // used to print helpful error

    for (unsigned short module = 0; module < RFMUX_PORT_MODULES; module++)
    {
        for (unsigned short sect = 0; sect < RFMUX_MODULE_SECTIONS; sect++)
        {
            used_src[module][sect] = false;
            used_msr[module][sect] = false; 
            used_ref_port[module][sect] = false;
            rfmux_port_used[module][sect] = -1;
        }
    }

    PinML overlayPins;
    UTL_RF_SETUP_PIN* p_pin = curSetup->FirstPin();
    while (p_pin)
    {
        // get pins and make sure the list isn't empty.  Continue if it is.
        overlayPins = p_pin->GetOverlayPins();
        if (overlayPins.GetNumPins())
        {
            // get internal version of the pin (and filter it by hardware type)
            utl_IPinML ipins = UTL_GetInternalPinML(overlayPins);
            ipins.SetFilter(utl_HWAttr(RFMUX_DRIVER::GetHardwareType()));

            //if more than one HW type after filter, trying to use RFMUX + Source RF system pins in same DefineSetup, error
            if (ipins.GetHWTypes() != ipins.GetAllTypes())
            {
                curSetup->SetResolved(false);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cannot mix PORTEXP pins and base RF system pins in the same setup. To set up PORTEXP and base RF system pins together, use the equivalent RF_1 to RF_32 pins of the PORTEXP slot instead", UTL_VOID, NO_SITES, "Setup", curSetup->GetSetupName(), __FILE__, __LINE__);
                return false;
            }

            // check for single port per port module
            utl_IPinMLIter i_pin;
            for (i_pin = ipins.Begin(); !i_pin.End(); i_pin++)
            {
                int modNumIdx, modSectionIdx;

                // get pin info
                int port = (*i_pin).GetBoardChannel();
                //std::cout << "RFMUX Resolve - Checking constraint for pin " << port << "." << std::endl;
                 
                // if port is base RF pin, only care if it's a reference port, if not, let base system resolve
                if (port < RFMUX_FIRST_PORT)
                {
                    //if port is Reference Port
                    if (port >= 25 && port <= 32)
                    {
                        port += 8; //use first pin of that reference, which is refPort + 8 (ex. ref P25 -> P33)
                        modNumIdx = RFMUX_MODULE_NUM_FROM_PIN(port) - 1;
                        modSectionIdx = RFMUX_MODULE_SECTION_FROM_PIN(port) - 1;
                        
                        used_ref_port[modNumIdx][modSectionIdx] = true;
                    }
                    else
                        //do nothing for other base pins, base driver will take care of it
                        continue;
                }
                else //33..64 RFMUX pin
                {
                    //module number
                    modNumIdx = RFMUX_MODULE_NUM_FROM_PIN(port) - 1;
                    //is port in top or bottom section of module?
                    modSectionIdx = RFMUX_MODULE_SECTION_FROM_PIN(port) - 1;
                }

                //check if trying to use reference port and PORTEXP ports served by that port at the same time
                if (used_ref_port[modNumIdx][modSectionIdx] && (used_src[modNumIdx][modSectionIdx] || used_msr[modNumIdx][modSectionIdx]))
                {
                    curSetup->SetResolved(false);

                    StringS refPortStringS, portsServedByRefStringS;
                    GetRefPortandAllSecPortsStringSFromPort(port, refPortStringS, portsServedByRefStringS);

                    //form string of ports found in the setup
                    std::stringstream portsDetectedInSetup;
                    for (int j = 0; j < portsBeingUsed[modNumIdx][modSectionIdx].size(); j++)
                    {
                        portsDetectedInSetup << "RF" << portsBeingUsed[modNumIdx][modSectionIdx][j];
                        portsDetectedInSetup << ", ";
                    }
                    //also add latest pin that generated error
                    portsDetectedInSetup << "RF" << port;
                    StringS portsDetectedInSetupStringS = portsDetectedInSetup.str().c_str();

                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cannot use base RF system pin and PORTEXP pins connected to that base pin in the same setup", UTL_VOID, NO_SITES, 
                            "Setup", curSetup->GetSetupName(), "Base RF Pin Being Used in this Setup", refPortStringS, "PORTEXP Pins in Setup Belonging to This Base RF Pin Section", portsDetectedInSetupStringS, __FILE__, __LINE__);
                    return false;
                }

                // check if source pin
                if (p_pin->IsSource())
                {
                    // check if port module already used for source or measuring, the port can only be used for either source or measure at a time 
                    if ((used_src[modNumIdx][modSectionIdx] && !p_pin->IsPMESplit()) || (used_msr[modNumIdx][modSectionIdx] && (p_pin->IsPMESplit() || port != rfmux_port_used[modNumIdx][modSectionIdx])))
                    {
                        curSetup->SetResolved(false);

                        StringS refPortStringS, portsServedByRefStringS;
                        GetRefPortandAllSecPortsStringSFromPort(port, refPortStringS, portsServedByRefStringS);

                        //form string of ports found in the setup
                        std::stringstream portsDetectedInSetup;
                        for (int j = 0; j < portsBeingUsed[modNumIdx][modSectionIdx].size(); j++)
                        {
                            portsDetectedInSetup << "RF" << portsBeingUsed[modNumIdx][modSectionIdx][j];
                            portsDetectedInSetup << ", ";
                        }
                        //also add latest pin that generated error
                        portsDetectedInSetup << "RF" << port;
                        StringS portsDetectedInSetupStringS = portsDetectedInSetup.str().c_str();

                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only one port per PORTEXP module section can be used for mux-path source or measure. Define the setup with ResourceMode RF_PORTEXP_SPLIT or RF_PORTEXP_GEN_SPLIT to use the source split path instead.", UTL_VOID, NO_SITES, 
                                "Setup", curSetup->GetSetupName(), "Setup Ports Found in Same Section", portsDetectedInSetupStringS, "List of All Ports in This Section", portsServedByRefStringS, "Base RF Pin for This Section", refPortStringS, __FILE__, __LINE__);
                        return false;
                    }

                    // mark port module as used for source
                    used_src[modNumIdx][modSectionIdx] = true;
                    rfmux_port_used[modNumIdx][modSectionIdx] = port;
                    portsBeingUsed[modNumIdx][modSectionIdx].push_back(port);
                }

                // check if Measure pin
                if (p_pin->IsMeasure())
                {
                    // check if port module already used for source or measuring , the port can be used for either source or measure at a time
                    // if mux mode, can a pin can be used as source and measure at the same time (incident measure)
                    if ((used_src[modNumIdx][modSectionIdx] && (p_pin->IsPMESplit() || port != rfmux_port_used[modNumIdx][modSectionIdx])) || used_msr[modNumIdx][modSectionIdx] )
                    {
                        curSetup->SetResolved(false);

                        StringS refPortStringS, portsServedByRefStringS;
                        GetRefPortandAllSecPortsStringSFromPort(port, refPortStringS, portsServedByRefStringS);

                        //form string of ports found in the setup
                        std::stringstream portsDetectedInSetup;
                        for (int j = 0; j < portsBeingUsed[modNumIdx][modSectionIdx].size(); j++)
                        {
                            portsDetectedInSetup << "RF" << portsBeingUsed[modNumIdx][modSectionIdx][j];
                            portsDetectedInSetup << ", ";
                        }
                        //also add latest pin that generated error
                        portsDetectedInSetup << "RF" << port;
                        StringS portsDetectedInSetupStringS = portsDetectedInSetup.str().c_str();

                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only one port per PORTEXP module section can be used for measure or mux-path source", UTL_VOID, NO_SITES, 
                                "Setup", curSetup->GetSetupName(), "Setup Ports Found in Same Section", portsDetectedInSetupStringS, "List of All Ports in This Section", portsServedByRefStringS, "Base RF Pin for This Section", refPortStringS, __FILE__, __LINE__);
                        return false;
                    }

                    // mark port module as used for source
                    used_msr[modNumIdx][modSectionIdx] = true;
                    rfmux_port_used[modNumIdx][modSectionIdx] = port;
                    portsBeingUsed[modNumIdx][modSectionIdx].push_back(port);
                }
            } //end i_pin
        } // end if overlayPins.GetNumPins()
        else if (p_pin->GetPins().GetNumPins() != 0)
        {
            // if p_pin->getOverlayPins().getNumPins() is 0 but p_pin->getPins().getNumPins() is not 0, one of the DefineSetups must have non RFMUX pins, error
            curSetup->SetResolved(false);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cannot mix PORTEXP pins and base RF system pins in the same setup. To set up PORTEXP and base RF system pins together, use the equivalent RF_1 to RF_32 pins of the PORTEXP slot instead", UTL_VOID, NO_SITES, "Setup", curSetup->GetSetupName(), __FILE__, __LINE__);
            return false;
        }
        p_pin = curSetup->NextPin();
    }
    return true;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_SETUP_INIT::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_SETUP_INIT::Write(const StringS& setupName)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
         RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_SETUP_INIT:Write(Setup=" << setupName << ")" << std::endl;

    RFMUX_DRIVER::get().GetOverlayResourceMap().ClearActiveResources();

    cacheMan.AttenUserDSA->ClearDSACache();

    RFMUX_DRIVER::get().SetNewSelectSetup(true);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_INITIALIZE::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the RFMUX hardware
// 0 = RF_INITIALIZE_FULL
// 1 = RF_INITIALIZE_PARTIAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_INITIALIZE::Write(const int& value)
{
    bool full = (value == 0);

    // trace
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
         RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_INITIALIZE::Write(full=" << full << ")" << std::endl;

    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    RFMUX_HARDWARE::get().initialize(hwc);

    // hardware dump
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_HARDWARE::get().dump();

    // reset cache
    if (full)
    {
        RFMUX_DRIVER::get().InitializeEntirePropertyCache();
        cacheMan.AttenUserDSA->ClearDSACache();
    }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_PREPARE::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_PREPARE::Write(const int& value)
{
    // trace
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_PREPARE::Write()" << std::endl;
   
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_TERMINATION::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_TERMINATION::Write(const utl_IPinML& pins, const int& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_TERMINATION::Write()" << std::endl;

    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

    //Max DSA for all ports passed into RF.Terminate, but leave user DSA cached value alone for next run
    utl_IPinMLIter i_pin;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        int portChan = (*i_pin).GetBoardChannel();
        
        if (portChan < RFMUX_FIRST_PORT) 
            continue;

        RF_MODULE moduleUsed = (RF_MODULE)RFMUX_MODULE_NUM_FROM_PIN(portChan);
        RFMUX_MODULE *mod = RFMUX_HARDWARE::get().GetModule(moduleUsed);

        RF_PORT modOutputLeg = (RF_PORT)RFMUX_MOD_OUTPUT_FROM_PIN(portChan);
        RFMUX_MOD_SECTION modSection = (RFMUX_MOD_SECTION)RFMUX_MODULE_SECTION_FROM_PIN(portChan);

        if (mod)
            mod->setDSA(hwc, modSection, modOutputLeg, RFMUX_MODULE::DSA_ATTEN_MAX);
    }

    Xfer_PROPERTY_INT_PINML::Write(pins, value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_ATTEN_USER_DSA::Validate()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFMUX_PR_ATTEN_USER_DSA::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{
    int curSetupId = UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetSetupID();
    if (curSetupId == -1)
    {
        int firstPort = (*(pins.Begin())).GetBoardChannel();
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "An RF Setup must be selected to use SetAttenUser().", UTL_VOID, NO_SITES, "Port", IntS(firstPort), __FILE__, __LINE__);
        return false;
    }

    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter i_atten(value, i_pin);
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        int portChan =  (*i_pin).GetBoardChannel();
        double userAtten = *i_atten;
        
        if (userAtten < 0.0 || userAtten > 31.5)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid attenuation for user DSA. Value must be between 0.0dB and 31.5dB", UTL_VOID, NO_SITES, "Port", IntS(portChan), "Attenuation", FloatM(userAtten), __FILE__, __LINE__);
            return false;
        }

        if (portChan < RFMUX_FIRST_PORT && userAtten != 0.0)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "User DSA only available for PORTEXP ports RF33 to RF64", UTL_VOID, NO_SITES, "Port", IntS(portChan), __FILE__, __LINE__);
            return false;
        }
    }

    return true;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_ATTEN_USER_DSA::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_ATTEN_USER_DSA::Write (const utl_IPinML& pins, const FloatM1D& value)
{
    int curSetupId = UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetSetupID();
    
    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter i_atten(value, i_pin);
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        int instance = (*i_pin).GetInstance();
        int portNum = (*i_pin).GetBoardChannel();
        
        if (portNum < RFMUX_FIRST_PORT)
            continue;

        SetCache(instance, *i_atten);
        
        //store real dB step of DSA
        _pinToUserAttenMap[portNum] = MATH.Round(*i_atten * 2) / 2;
    }
    
    _lastActiveSetupId = curSetupId;

    return;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_ATTEN_USER_DSA::ClearDSACache()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_ATTEN_USER_DSA::ClearDSACache ()
{
    InitializeAllCache(0.0);
    _lastActiveSetupId = -1;
    _pinToUserAttenMap.clear();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_ATTEN_USER_DSA::GetUserAtten()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RFMUX_PR_ATTEN_USER_DSA::GetUserAtten(int pinNum)
{
    if (_pinToUserAttenMap.find(pinNum) != _pinToUserAttenMap.end())
        return _pinToUserAttenMap[pinNum];
    else
        return 0.0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFMUX_PR_START::Write()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFMUX_PR_START::Write(const utl_IPinML& pins, const int& value)
{
    if (RFMUX_DRIVER::IsDebugPrintActive()) 
        RFMUX_DRIVER::GetDebugLog() << "UTL_RFMUX_PR_START::Write()" << std::endl;

    Xfer_PROPERTY_INT_PINML::Write(pins, value);
}