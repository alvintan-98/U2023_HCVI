////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Peter Reiter
// Module:      DiagAdapterBoardGen.cpp
// Created:     Jan 25, 2010
//
// Description:
//
// History:
//   Date           Comments
// --------  ---  --------------------------------------------------------------
// 01/25/10  PAR   Initial implementation
//
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/diag_support/DiagAdapterBoardGen.cpp
//
////////////////////////////////////////////////////////////////////////////////

#include "DiagAdapterBoardGen.h"
#include "UnisonInclude.h"
#include "UTLResource.hxx"
#include "Device.hxx"
#include "dev/UTL_ModelSupport.h"
#include "UnisonDriver.h"
#include "dev/UTLSystem.h"   // for UTL_ReportError
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"      // for Core::Instrument
#include "testerbus/manager/TesterBusIf.h"
#include "cosmlib/thread_support/ThreadTagger.h"                // for ThreadTagger
#include "TestProg.hxx"
#include "PinGroupExpr.hxx"

#include <sstream>
#include <set>

using namespace LTXC;                                           // for Cosmos::

// Find a legal pin type (e.g. DIGITAL_PIN) for the given tester resource
static ev_RTLS_pin_type findPinTypeForResource(int resource)
{
    UTL_RESOURCE_MANAGER *pRM = UTL_RESOURCE_MANAGER::instance();
    // iterate through enum ev_RTLS_pin_type
    for (unsigned int t=0; t<UTL::PINTYPE_MAX_TYPE; t++) {
        if (pRM->SupportPinType(resource, static_cast<UTL::PINTYPE_TYPE>(t))) {
            switch(static_cast<UTL::PINTYPE_TYPE>(t)) {
            case UTL::PINTYPE_DIGITAL_PIN:      return NORMAL_PIN;
            case UTL::PINTYPE_DSP_PIN:          return ANALOG_PIN;
            case UTL::PINTYPE_RF_PIN:           return RF_PORT_PIN;
            case UTL::PINTYPE_VI_PIN:           return POWER_PIN;
            case UTL::PINTYPE_NULL_PIN:         return NULL_PIN;
            case UTL::PINTYPE_GROUND_PIN:       return GROUND_PIN;
            case UTL::PINTYPE_CBIT_PIN:         return CBIT_PIN;
            case UTL::PINTYPE_RESOURCE_PIN:     return RESOURCE_PIN;
            case UTL::PINTYPE_SERDES_PIN:       return SERDES_PIN;
            case UTL::PINTYPE_TMU_PIN:	        return TMU_PIN;
            default:                            return NULL_PIN;
            }
        }
    }

    // Search failed.  Display a message and return an invalid pin type.
    // PAR: This is temporarily commented out until Todor finishes updating the SupportPinType function.
    std::string res_name = pRM->GetResourceName(resource);
    std::string err_msg("UTLDiagAdapterBoardAutogen: No pin type found which supports resource: ");
    err_msg += res_name;
//    UTL_ReportError(UTL_ERR_GENERIC_WARNING, err_msg.c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return(NORMAL_PIN);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////
// This function auto-generates an adapter board for use with diagnostics.
// It will first create pin types, one for each hardware type in the resource manager.
// Then it creates the adapter board, and adds each resource in the resource manager to the adapter board
// While iterating over the resources in the resource manager, it associates the resources with various
// pin groups. 
// Finally, it creates the pin groups.
bool
UTLDiagAdapterBoardAutogen()
{
    bool return_value = true;

    UTL_RESOURCE_MANAGER *pRM = UTL_RESOURCE_MANAGER::instance();
    if (!pRM)
        return false; // Error

    std::map <int, EVO_PinType *> pin_types;   // array of pin types, indexed by hwtype
    std::map <int, std::string> pin_groups;    // expressions we use to generate pin groups for each hwtype, indexed by hwtype
    std::map <int, std::string> slot_groups; // expressions we use to generate pin groups for each hw slot, indexed by slot
    std::map <int, std::string> pin_group_names;
    std::map <std::string, std::string> generic_groups; // expressions for generic groups
    std::string evenPinNames, oddPinNames;

    ///////////////////////////////////////////////////////////////////
    // CREATE PIN TYPES
    // 
    Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile()) << 1
        << " UTLDiagAdapterBoardAutogen() CREATE PIN TYPES" << std::endl;
    int num_hwtype = pRM->GetHardwareTypeNum();
    for (int hwtype_idx = 0; hwtype_idx < num_hwtype; hwtype_idx++)
    {
        if (!pRM->IsValidHardwareType(hwtype_idx))
            continue;

        // Find a resource of this hardware type
        int resource_count = pRM->GetMaxResource();
        for (int resource_idx = 0; resource_idx < resource_count; resource_idx++)
        {
            if (hwtype_idx == pRM->GetHardwareType(resource_idx))
            {
                std::string hwtype_name = pRM->GetHardwareTypeName(hwtype_idx);
                Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile()) << 1
                    << " hwtype_idx=" << hwtype_idx
                    << " hwtype_name=" << '"' << hwtype_name << '"' << std::endl;
                if (hwtype_name.empty())
                    continue;

                std::string pintype_str(hwtype_name);
                pintype_str += "_pin_type";
                const char *pintype_name(pintype_str.c_str());
                if (TR_FindSymbol(pintype_name) != NULL)
                    continue;
                EVO_PinType *pin_type = new(BASE_SHMINFO) EVO_PinType (pintype_name);
                if (pin_type)
                {
                    Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile()) << 1
                        << " pintype_name=" << '"' << pintype_name << '"' << std::endl;
                    pin_type -> Status_Reserved();          // flag this type to not be saved to the EVA file
                    pin_types[hwtype_idx] = pin_type;       // store the pin type

                    //
                    // Diags won't care about most of the pinType fields. The main
                    // reason we need to set them up is to get the Adapterboard to
                    // validate.
                    ev_RTLS_pin_type pinType = findPinTypeForResource(resource_idx);
                    ev_RTLS_pin_direction direction = BIDIRECT_PIN;
                    // we should update the resource manager to tell us what directions
                    // are legal for these pins, so we don't need to hardcode it here
                    if ((!hwtype_name.compare("HSIO_TX"))       ||
                        (!hwtype_name.compare("HSI1x_TX"))      ||
                        (!hwtype_name.compare("HSI2x_TX"))      ||
                        (!hwtype_name.compare("HSI2x_PGEN_TX")) ||
                        (!hwtype_name.compare("HSI2x_PMU_TX"))  ||
                        (!hwtype_name.compare("HSI2x_MBD_TX")))
                        direction = INPUT_PIN;
                    else if ((!hwtype_name.compare("HSIO_RX"))       ||
                             (!hwtype_name.compare("HSI1x_RX"))      ||
                             (!hwtype_name.compare("HSI2x_RX"))      ||
                             (!hwtype_name.compare("HSI2x_PGEN_RX")) ||
                             (!hwtype_name.compare("HSI2x_PMU_RX"))  ||
                             (!hwtype_name.compare("HSI2x_MBD_RX")))
                        direction = OUTPUT_PIN;
                    pin_type -> SetType (pinType);
                    pin_type -> SetDirection (direction);
                    pin_type -> SetMux (false);
                    pin_type -> SetManagedPower (false);
                    // power pins require the loadcomp constraint
                    if (pinType == POWER_PIN)
                    {
                        pin_type-> SetValue (2, 0, "0F"); // LoadComp Min
                        pin_type-> SetValue (2, 1, "1F"); // LoadComp Max
                    }
                } // if (pin_type){
                break; // only need to do this for one resource
            } // if (hwtype_idx == pRM->GetHardwareType(resource_idx)
        } // for (int resource_idx = 0; resource_idx ...
    } // for (int hwtype_idx = 0; ...

    ///////////////////////////////////////////////////////////////////////////////////
    // CREATE ADAPTER BOARD AND ADD PINS
    // 
    if (TR_FindSymbol(diagAdapterBoardName) != NULL)
        return false; // Error

    Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile()) << 1
        << " UTLDiagAdapterBoardAutogen() CREATE ADAPTER BOARD" << std::endl;
    Loadboard *loadboard = new(BASE_SHMINFO) Loadboard (diagAdapterBoardName);
    if (!loadboard)
        return false; // Error

    EV_CURTP -> SetActiveLoadboard (loadboard);    // set as current active loadboard
    loadboard -> Status_Reserved();                // flag this object to not be saved into the eva
    loadboard -> SetMaxSite(1);                    // diagnostic adapterboards are single site

    Core::TesterBusIf testerBusIf;
    Core::TesterBus::UserSystemTranslator const &systemTranslator(testerBusIf.getUserSystemTranslator()); // available only after testerBusIf.initBus()
    Core::TesterBus::UserSystemTranslator const &rackTranslator(testerBusIf.getUserSystemTranslator("RACK"));
    Cosmos::BitMask const &rackSlots = Core::TesterBus::InstrumentTable::getInstrumentTable().getLabeledSlots("RACK"); // available only after testerBusIf.initBus()

    //
    // iterate over the resources in the resource manager, and add them to the new loadboard
    int resource_count = pRM->GetMaxResource();
    for (int resource_idx = 0; resource_idx < resource_count; resource_idx++)
    {
        int pin_restype = pRM->GetResourceType(resource_idx);
        int pin_hwtype = pRM->GetHardwareType(resource_idx);

        if (pin_restype == UTL_INVALID_RESOURCE_TYPE)
            continue;
        if ( !pRM->IsValidHardwareType(pin_hwtype))
            continue;
        if (pRM->IsPinless(pin_hwtype))
            continue;

        std::string res_name = pRM->GetResourceName(resource_idx);
        std::string restype_name = pRM->GetResourceTypeName(pin_restype);

        if (res_name.empty() || restype_name.empty())
            continue;

        // get pin name
        std::string pin_name = res_name;
        size_t      dot      = pin_name.find('.');
        if (dot != string::npos) // replace '.' with '_'
            pin_name.replace(dot, 1, "_");

        if (TR_FindSymbol(pin_name.c_str()) != NULL) // if object by this name exists already, rename it slightly
        {
            pin_name += "_PIN";
        }

        PackagePin *lp = loadboard->AllocPin();   // add new pin to the adapter board
        if (lp)
        {
            lp->PutPin(pin_name.c_str());             // set pin name
            lp->PutPinType(pin_types[pin_hwtype]);    // set hwtype for pin
            Connection *con = lp->GetConnection( 0 ); // set the resource for the pin
            if (con)
            {
                con->InsertTsCh(1);
                TsCh *tsch = con->GetTsCh(1);
                if (tsch)
                    tsch->PutTC(res_name.c_str());

                con->SetInstrumentNames(restype_name.c_str());
            }
        }
        //
        // add pin to its hwtype's pin group expression
        if (pin_groups[pin_hwtype].empty())
            pin_groups[pin_hwtype] = pin_name;
        else
            pin_groups[pin_hwtype] += "+" + pin_name;

        // #HACK
        // GetSlotAndChannel throws a fatal error if you try to call it with
        // this resource, so we have to put in an exception and hope that 
        // no more illegal resources crop up
        if (res_name != "GND")
        {
            //
            // add pin to its slot group expression
            int slot, channel;
            pRM->GetSlotAndChannel(resource_idx, slot, channel);
            if (slot != UTL_INVALID_BOARD_SLOT)
            {
                if (slot_groups[slot].empty())
                    slot_groups[slot] = pin_name;
                else
                    slot_groups[slot] += "+" + pin_name;

		if ((pin_name.find("_DP_") != std::string::npos) || (pin_name.find("_HS_") != std::string::npos))
		{
		    if ((channel & 1) == 0)
		    {
			if (evenPinNames.empty())
			    evenPinNames = pin_name;
			else
			    evenPinNames += "+" + pin_name;
		    }
		    else
		    {
			if (oddPinNames.empty())
			    oddPinNames = pin_name;
			else
			    oddPinNames += "+" + pin_name;
		    }
                }
            }
        }
    }
    ////////////////////////////////////////////////////////////////////////////////
    // CREATE PIN GROUPS
    //
    // Create pin groups for each hardware type
    for (int hwtype_idx = 0; hwtype_idx < num_hwtype; hwtype_idx++)
    {
        if (!pRM->IsValidHardwareType(hwtype_idx))
            continue;

        std::string hwtype_name = pRM->GetHardwareTypeName(hwtype_idx);
        if (hwtype_name.empty())
            continue;

        std::string group_name("ALL_");
        group_name += hwtype_name;
        pin_group_names[hwtype_idx] = group_name;
        if (TR_FindSymbol(group_name.c_str()) != NULL)
            continue;

        EVO_PinGroup *group = new(BASE_SHMINFO) EVO_PinGroup (group_name.c_str());
        if (group)
        {
            group -> Status_Reserved();   // flag this group to not be saved into the eva
            EVO_PinGroupExpr *expr = group->GetExpr();
            if (expr && !pin_groups[hwtype_idx].empty())
                expr->Change (pin_groups[hwtype_idx].c_str());
        }
    }
 
   // 
    // Create slot groups for each board slot
    std::map<int, std::string>::iterator slot_groups_iter;
    for (slot_groups_iter = slot_groups.begin(); slot_groups_iter != slot_groups.end(); slot_groups_iter++)
    {
        std::ostringstream os;
        os << "Slot" << slot_groups_iter->first << "Pins";
        std::string group_name(os.str());
        if (TR_FindSymbol(group_name.c_str()) != NULL)
            continue;
        EVO_PinGroup *group = new(BASE_SHMINFO) EVO_PinGroup (group_name.c_str());
        if (group)
        {
            group -> Status_Reserved();   // flag this group to not be saved into the eva
            EVO_PinGroupExpr *expr = group->GetExpr();
            if (expr && !slot_groups_iter->second.empty())
                expr->Change (slot_groups_iter->second.c_str());
        }
    }

    EVO_PinGroup *allEvenGroup = new(BASE_SHMINFO) EVO_PinGroup ("EvenPins");
    if (allEvenGroup)
    {
	allEvenGroup -> Status_Reserved();   // flag this group to not be saved into the eva
	EVO_PinGroupExpr *expr = allEvenGroup->GetExpr();
	if (expr)
	    expr->Change (evenPinNames.c_str());
    }

    EVO_PinGroup *allOddGroup = new(BASE_SHMINFO) EVO_PinGroup ("OddPins");
    if (allOddGroup)
    {
	allOddGroup -> Status_Reserved();   // flag this group to not be saved into the eva
	EVO_PinGroupExpr *expr = allOddGroup->GetExpr();
	if (expr)
	    expr->Change (oddPinNames.c_str());
    }

    ///////////////////////////////////////////////////////////////////////////////////////////
    // Create groups for each generic type
    //
    // Iterate over the physical hwtypes and assign each to a generic type
    std::map <int, std::string>::iterator pin_group_names_iter;
    for (pin_group_names_iter = pin_group_names.begin(); pin_group_names_iter != pin_group_names.end();pin_group_names_iter++ )
    {
        int hwtype_id = pin_group_names_iter->first;

        std::string pin_group_name = pin_group_names_iter->second;
        std::string generic_name;
        std::set <std::string> found_names; // just in case there are duplicates
        int which = 0;
        while (UTL_GetGenericDriverName (hwtype_id, generic_name, which++))
        {
            if (!generic_name.empty() && found_names.count(generic_name) == 0)
            {
                found_names.insert (generic_name);
                if (generic_groups[generic_name].empty())
                    generic_groups[generic_name] = pin_group_name;
                else
                    generic_groups[generic_name] += "+" + pin_group_name;
            }
        }
    }
    //
    // Now generate the pin groups
    std::string all_pins_group;
    std::map <std::string, std::string>::iterator generic_groups_iter;
    for (generic_groups_iter = generic_groups.begin(); generic_groups_iter != generic_groups.end(); generic_groups_iter++)
    {
        std::string group_name("ALL_");
        group_name += generic_groups_iter->first;
        if (TR_FindSymbol(group_name.c_str()) != NULL)
            continue;
        EVO_PinGroup *group = new(BASE_SHMINFO) EVO_PinGroup (group_name.c_str());
        if (group)
        {
            if (all_pins_group.empty())
                all_pins_group = group_name;
            else
                all_pins_group += "+" + group_name;
            group -> Status_Reserved();   // flag this group to not be saved into the eva
            EVO_PinGroupExpr *expr = group->GetExpr();
            if (expr && !generic_groups_iter->second.empty())
                expr->Change (generic_groups_iter->second.c_str());
        }
    }
    //
    // Create the ALL_PINS group
    std::string all_pins_group_name = "ALL_PINS";
    if (TR_FindSymbol(all_pins_group_name.c_str()) == NULL)
    {
        EVO_PinGroup *group = new(BASE_SHMINFO) EVO_PinGroup (all_pins_group_name.c_str());
        if (group)
        {
            group -> Status_Reserved();   // flag this group to not be saved into the eva
            EVO_PinGroupExpr *expr = group->GetExpr();
            if (expr && !all_pins_group.empty())
                expr->Change (all_pins_group.c_str());
        }
    }
    EV_CURTP -> SetActiveLoadboard (loadboard);    // set as current active loadboard

    return return_value;
}
