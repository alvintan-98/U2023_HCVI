/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/


// ***************************************************************************** 

// File:        UTLModelInterface.cpp
// Author:      Mark Deome
// Description: Definition of functions that are called from enVision to support the UTLDriver
//              based Model interfaces.
#include <TestProg_Stage3.hxx>
#include "Levels.hxx"
#include <dev/UTLDigitalSupport.h>
#include <dev/UTLSysSupport.h>
#include <UTL_ModelInterface.h>
#include <utl_PinML.h>
#include <dev/UTLSystem.h>
#include <dev/UTL_LevelsSupport.h>
#include <dev/UTLDCTestSetupManager.h>
#include <dev/UTLProgramSectionSupport.h>
#include <dev/UTLDspSupport.h>
#include "UTL_GenBurstExec.h"
#include "dev/PluginManager.h"
#include "Profiler/Region_Timer.hxx"
#include <stdio.h>
#include <algorithm> 
#include <stack>
#include "testerbus/manager/BusManager.h"
#include "UnisonDriver.h"
#include "dev/UTLDeviceSetupSupport.h" // For UTL_DeviceSetupStruct
#include <corelib/caldata/CalFile.h>
#include <UTL_FixtureCalSupport.h>
#include <UTLSerdesSupport.h>
#include "rt/SubflowSyncPublisherImpl.h"
#include "testerbus/manager/TesterBusIf.h"
#include "cosmlib/autolog/AutoLog.h"

static bool DisableModelDriverCalls = false;

using namespace UTL;
using namespace std;

namespace { // File private namespace.
    // Based on const UTL_PIN2DRIVER_LIST& UTL_PROPERTY_MANAGER::GetDriverList (const PinML& pins, Core::HWContext &hwc) const without the UTL_CheckDriverPinCache().
    void GetDriverList_WO_CheckDriverPinCache (const UTL_PROPERTY_MANAGER *PMan, int property_id, const PinML& pins, UTL_PIN2DRIVER_LIST& drivers)
    {
        drivers.clear();
        if ((PMan != NULL) && (property_id >= 0) && (pins.ValidGroup())) {
            std::vector <UTL_DRIVER*> prop_drivers;
            PMan->GetDrivers(property_id, prop_drivers);
            int prop_drivers_size = prop_drivers.size();
            if (prop_drivers_size > 0) {
                drivers.reserve(prop_drivers_size);
                utl_IPinML ipins = UTL_GetInternalPinML(pins);
                for (std::vector <UTL_DRIVER*>::const_iterator itr(prop_drivers.begin()), etr(prop_drivers.end()); itr != etr ; ++itr) {
                    UTL_DRIVER *currDriver(*itr);
                    UTL_PIN2DRIVER_INFO drvInfo;
                    drvInfo.Pins = ipins;
                    drvInfo.Driver = currDriver;
                    drivers.push_back(drvInfo);
                }
            }
        }
    }
}

// This routine will find the specified PropertyManager and then check if it has SelfSufficient
// physical drivers connected to it. If not, the routine will return a NULL pointer.
UTL_PROPERTY_MANAGER *UTL_GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model)
{
    if (generic_driver_name != NULL) {
        static UTL_DRIVER_MANAGER *DM = NULL;
        if (DM == NULL)
            DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM != NULL) {
            UTL_PROPERTY_MANAGER *PM = DM -> GetPropertyManager(generic_driver_name);
            if (PM != NULL) {                                   // check that there are valid self sufficient physical drivers
                int ndrivers = DM -> GetDriversNum();
                for (int ii = 0; ii < ndrivers; ii++) {
                    UTL_DRIVER *drv = DM -> GetDriver(ii);
                    if ((drv != NULL) && ((drv -> GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) || 
                                                (drv -> GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL))) {
                        const char *drv_gen = drv -> GetGenericName();
                        if ((drv_gen != NULL) && (strcmp(drv_gen, generic_driver_name) == 0)) {
                            if (drv -> ModelSupported(model))
                                return PM;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

//This routine is called by UTL_ProcessEvent at EOT event. It reports a warning in extended validation mode for each
// pin/site that is still connected (for digital, vi, dsp, tmu, and serdes instruments) or closed (for bit pins).
static void ReportWarningAtEndOfTest()
{
	if (UTL_DRIVER_MANAGER::IsExtendedValidation())
	{
		PinML pins = TestProg.GetActiveAdapterboard().GetPinList();
		if (pins.Valid())
		{
			UTL_PROPERTY_MANAGER* propMan;
			utl_IPinML ipins = UTL_GetInternalPinML(pins);
			for (utl_IPinMLIter piter = ipins.Begin(); !piter.End(); ++piter)
			{
				PinM current_pin = UTL_GetPinMFromPgid((*piter).GetPgid());
				PinType current_pin_type(current_pin.GetPinType());
				PinML current_pinml(current_pin);
				SITE site = (*piter).GetSite();
				switch(current_pin_type.GetBasicType())
				{
					case PINTYPE_CBIT_PIN:
					{
						propMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(CBIT_NAME);
						BoolM1D boolStatus(current_pinml.GetNumPins());
						propMan->GetProperty(CBIT_PR_OPEN_CLOSE, current_pinml, boolStatus);
						if (boolStatus[site] != false)
						{
							ostringstream warningMessage;
							warningMessage << "The cbit pin " << (*piter).GetPinName() << " in site " << site << " remains closed at the end of test";
							UTL_ReportError(UTL_ERR_GENERIC_WARNING, warningMessage.str().c_str());
						}
						break;
					}
					case PINTYPE_DIGITAL_PIN:
					{
						propMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
						ConnectStateM1D connectState(current_pinml.GetNumPins());
						propMan->GetProperty(DIGITAL_PR_DCL_PATH, current_pinml, connectState);
						if (connectState[site] != CONNECT_OFF)
						{
							ostringstream warningMessage;
							warningMessage << "The digital pin " << (*piter).GetPinName() << " in site " << site << " remains connected at the end of test";
							UTL_ReportError(UTL_ERR_GENERIC_WARNING, warningMessage.str().c_str());
						}
						break;
					}
					case PINTYPE_VI_PIN:
					{
						propMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
						VIConnectPathM1D connectPath(current_pinml.GetNumPins());
						propMan->GetProperty(VI_PR_CONNECT_PATH,  current_pinml,  connectPath);
						if (connectPath[site].AnyEqual(VI_TO_DUT))
						{
							ostringstream warningMessage;
							warningMessage << "The vi pin " << (*piter).GetPinName() << " in site " << site << " remains connected at the end of test";
							UTL_ReportError(UTL_ERR_GENERIC_WARNING, warningMessage.str().c_str());
						}
						break;
					}
					case PINTYPE_DSP_PIN:
					{
						propMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DSP_NAME);
						ConnectStateM1D connectState(current_pinml.GetNumPins());
						propMan->GetProperty(UTL_DSP_PR_CONNECT_STATE_DUT, current_pinml, connectState);
						if (connectState[site] != CONNECT_OFF)
						{
							ostringstream warningMessage;
							warningMessage << "The dsp pin " << (*piter).GetPinName() << " in site " << site << " remains connected at the end of test";
							UTL_ReportError(UTL_ERR_GENERIC_WARNING, warningMessage.str().c_str());
						}
						break;
					}
					case PINTYPE_TMU_PIN:
					{
						propMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(TMU_NAME);
						TMUConnectPathM1D connectPath(current_pinml.GetNumPins());
						propMan->GetProperty(TMU_PR_CONNECT_PATH,  current_pinml,  connectPath);
						if (connectPath[site] != TMU_DISCONNECTED)
						{
							ostringstream warningMessage;
							warningMessage << "The tmu pin " << (*piter).GetPinName() << " in site " << site << " remains connected at the end of test";
							UTL_ReportError(UTL_ERR_GENERIC_WARNING, warningMessage.str().c_str());
						}
						break;
					}
					case PINTYPE_SERDES_PIN:
					{
						propMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(SERDES_NAME);
						SerdesConnectPathM1D connectPath(current_pinml.GetNumPins());
						propMan->GetProperty(UTL_SERDES_PR_CONNECT_PATH, current_pinml, connectPath);
						if (connectPath[site] != SERDES_DISCONNECTED)
						{
							ostringstream warningMessage;
							warningMessage << "The serdes pin " << (*piter).GetPinName() << " in site " << site << " remains connected at the end of test";
							UTL_ReportError(UTL_ERR_GENERIC_WARNING, warningMessage.str().c_str());
						}
						break;
					}
					default:
						break;
				}
			}
		}
	}
}

// Call to DriverManager to distribute the ProcessEvent entry into the Physical Drivers
void UTL_ProcessEvent(UTL_DRIVER_INTF_EVENTS event)
{
    UTL_DRIVER_EVENT evt = (UTL_DRIVER_EVENT) -1;
    LTXC::RunTime::PluginEvent pevt = (LTXC::RunTime::PluginEvent) -1;
    switch(event) {
        case UTL_PRE_LOAD_EVENT: 
            evt = UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD;
            pevt = LTXC::RunTime::PLUGIN_EVENT_PROGRAM_PRE_LOAD;
            break;
        case UTL_POST_PINMAP_EVENT: 
            evt = UTL_DRIVER_EVENT_PROGRAM_PINMAP;
            pevt = LTXC::RunTime::PLUGIN_EVENT_PROGRAM_PINMAP_UPDATED;
            break;
        case UTL_POST_LOAD_EVENT: 
            evt = UTL_DRIVER_EVENT_PROGRAM_POST_LOAD;
            pevt = LTXC::RunTime::PLUGIN_EVENT_PROGRAM_POST_LOAD;
            break;
        case UTL_START_TEST_EVENT: 
            evt = UTL_DRIVER_EVENT_PROGRAM_START;
            pevt = LTXC::RunTime::PLUGIN_EVENT_PROGRAM_START;
	    utl_BasicVar::InitGlobalsOnStart();
	    UTL_BurstManager::ResetOnProgramStart();
            break;
        case UTL_END_TEST_EVENT: 
            evt = UTL_DRIVER_EVENT_END_OF_TEST;
            pevt = LTXC::RunTime::PLUGIN_EVENT_PROGRAM_END_OF_TEST;
            break;
        case UTL_RESET_TEST_EVENT: 
            evt = UTL_DRIVER_EVENT_RESET_TEST;
            break;
        case UTL_PRE_UNLOAD_EVENT: 
            evt = UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD;
            pevt = LTXC::RunTime::PLUGIN_EVENT_PROGRAM_PRE_UNLOAD;
            break;
        case UTL_POST_UNLOAD_EVENT: 
            evt = UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD;
            pevt = LTXC::RunTime::PLUGIN_EVENT_PROGRAM_POST_UNLOAD;
            LTXC::Core::TesterBus::BusManager::getInstance().setTBusState(LTXC::Core::TesterBus::TestProgUnload);
            break;
        // sbadalya 151182 12-16-2013
        case UTL_TRANSIENT_DETECT_EVENT: 
            evt = UTL_DRIVER_EVENT_TRANSIENT_DETECT;
            break;
        case UTL_START_FOCUS_CAL_EVENT:  // SPR161095
            evt = UTL_DRIVER_EVENT_FOCUS_CAL_START;
            pevt = LTXC::RunTime::PLUGIN_EVENT_FOCUS_CAL_START;
            break;
        case UTL_END_FOCUS_CAL_EVENT:   // SPR161095
            evt = UTL_DRIVER_EVENT_FOCUS_CAL_STOP;
            pevt = LTXC::RunTime::PLUGIN_EVENT_FOCUS_CAL_STOP;
            break;
        case UTL_START_LOT_EVENT:
            evt = UTL_DRIVER_EVENT_START_LOT;
            pevt = LTXC::RunTime::PLUGIN_EVENT_START_LOT;
            break;
        case UTL_SUSPEND_VIRTUAL_TEST: 
            evt = UTL_DRIVER_EVENT_VT_SUSPEND;
            break;
        case UTL_RESUME_VIRTUAL_TEST: 
            evt = UTL_DRIVER_EVENT_VT_RESUME;
            break;

        default:
            break;
    }
    if (evt >= 0) {
        UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM != NULL)
            DM -> ProcessEvent(evt);
    }
    if (pevt >= 0 )
        LTXC::RunTime::PluginManager::GetInstance()->ProcessEvent(pevt);

    if (evt == UTL_DRIVER_EVENT_END_OF_TEST)
    	ReportWarningAtEndOfTest();
}

const char *UTL_GetTestHeadType()
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return "";

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PINGROUP);
        if (PMan == NULL) {
            DoNotExecute = true;
            return "";
        }
    }
    if (DisableModelDriverCalls)
	return "";
    static char thbuff[512];
    thbuff[0] = '\0';
    StringS thname = "";
    //StringS sim = "";
    //PMan -> ReadProperty(UTL::SYSTEM_PR_HEAD_TYPE, thname, sim);
    PMan -> GetProperty(UTL::SYSTEM_PR_HEAD_TYPE, thname);
    int len = thname.Length();
    if ((len > 0) && (len < sizeof(thbuff)))
	strcpy(thbuff, (const char *)thname);
    return thbuff;
}

// Call to System driver to indicate that sites have changed
void UTL_ChangeSites(UTL_SITE_CHANGE_EVENTS event)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PINGROUP);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }
    if (DisableModelDriverCalls)
        return;
    IntS value = event;
    PMan->WriteProperty(SYSTEM_PR_SITE_CHANGE, value);
}


#define NUM_UNISON_32BIT_WORDS  ((MAX_SUPPORTED_SITES-SITE_1)/32)

//
// Propagate the envision site lists into their Unison equivalents
void UTL_UpdateUnisonSites()
{
    int nwords = 0;
    const unsigned int *bits = EV_CURTP->GetSelectedSites().GetAllSiteBits(nwords);
    UTL_UpdateUnisonSites(UTL_SELECTED_SITE_CHANGE, bits, nwords);
    nwords = 0;
    bits = EV_CURTP->GetEnabledSites().GetAllSiteBits(nwords);
    UTL_UpdateUnisonSites(UTL_ENABLED_SITE_CHANGE, bits, nwords);
    nwords = 0;
    bits = EV_CURTP->GetActiveSites().GetAllSiteBits(nwords);
    UTL_UpdateUnisonSites(UTL_ACTIVE_SITE_CHANGE, bits, nwords);
}

void UTL_UpdateUnisonSites(UTL_SITE_CHANGE_EVENTS which, const unsigned int *bits, int nbit_words, bool forceActive)
{
    if (bits != NULL) {
        SITE sites[MAX_SUPPORTED_SITES-SITE_1];
        int nsites = 0;
        int rnb = (nbit_words <= NUM_UNISON_32BIT_WORDS) ? nbit_words : NUM_UNISON_32BIT_WORDS;
		LTXC::Cosmos::BitMask siteMask;
        for (int ii = 0; ii < rnb; ++ii) {
            if (bits[ii] != 0) {
                for(unsigned int bit(0), bm(1); bit < 32; ++bit, bm <<= 1)
                    if (bits[ii] & bm) {
						SITE site((SITE)((ii * 32) + bit + 1));
                        sites[nsites++] = site;
						siteMask += site;
					}
            }
        }
        bool good = false;
        switch(which) {
            case UTL_LOADED_SITE_CHANGE:
                utl_Sites::SetLoadedSites(sites, nsites);
                good = true;
                break;
            case UTL_SELECTED_SITE_CHANGE: {                    // check for change
                    int onsites = 0;
                    const SITE *osites = utl_Sites::GetSelectedSites(onsites);
                    if ((onsites != nsites) || (memcmp(osites, sites, nsites * sizeof(SITE)) != 0)) {
                        utl_Sites::SetSelectedSites(sites, nsites);
                        good = true;
                    }
                }
                break;
            case UTL_ENABLED_SITE_CHANGE:
                utl_Sites::SetEnabledSites(sites, nsites);
                good = true;
                break;
            case UTL_ACTIVE_SITE_CHANGE:
                utl_Sites::SetActiveSites(sites, nsites, forceActive);
                good = true;
				LTXC::Core::ResourceManager::Reference().setCurrThreadSiteMask(siteMask);
                break;
            case UTL_SUSPEND_SITE_CHANGE:
                utl_Sites::SetSuspendedSites(sites, nsites);
                good = true;
                break;
            default:
                break;
        }
        if (good)
            UTL_ChangeSites(which);

    }
}

void UTL_ResyncUnisonSites()
{
    int nwords = 0;
    const unsigned int *bits = EV_CURTP -> GetSelectedSites().GetAllSiteBits(nwords);
    UTL_UpdateUnisonSites(UTL_SELECTED_SITE_CHANGE, bits, nwords);
    nwords = 0;
    bits = EV_CURTP -> GetEnabledSites().GetAllSiteBits(nwords);
    UTL_UpdateUnisonSites(UTL_ENABLED_SITE_CHANGE, bits, nwords);
    nwords = 0;
    bits = EV_CURTP -> GetActiveSites().GetAllSiteBits(nwords);
    UTL_UpdateUnisonSites(UTL_ACTIVE_SITE_CHANGE, bits, nwords);
}

                // Reset Unison pinmap before programming a new pinmap
void UTL_ResetPinMap()
{
    UTL_ResetDUTPins();
}

                // Add a DUT pin to the pinmap
void UTL_AddPinToPinMap(const char *name, int pgid, int *resources, int num_resources, int *validation_hwtypes, int num_hwtypes)
{
    UTL_AddDUTPin(name, pgid, resources, num_resources, validation_hwtypes, num_hwtypes);
}

                // end or finish pinmap, passing in pointer to Loadboard object
void UTL_FinishPinMap(const BaseSymbol *lb, bool ifchanged)
{
    utl_SetUpdateMode(ifchanged ? false : true);	// reset update flag
    if (ifchanged && (utl_WasPinMapUpdated() == false))
	return;						// do not need to recreate the pin map
	utl_HWAttr::initTesterBusLookupTable();
    UTL_CreateChannelBasedPins();
    UTL_CreateSignalResMap(lb);
}

// ***************************************************************************** 

bool UTL_PatternBurstEvent(int event, unsigned int burstId, FILE *file, int indent)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;
    UTL_PAT_BURST_STRUCT st(event, burstId, file, indent);
    PMan->WriteProperty(DIGITAL_PR_BURST_TASK, st);
    return st.Result;
}

// ***************************************************************************** 

bool UTL_PatternTask(int task, unsigned int id, int data)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;
    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PATTERN);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    bool doCheckDisableModelDriverCalls =
        (task == UTL_LoadPattern) ||
        (task == UTL_DebugDumpPattern) ||
        (task == UTL_VerifyPattern) ||
        (task == UTL_DebugDumpTimesetLookup);

    if (doCheckDisableModelDriverCalls && DisableModelDriverCalls)
        return 0;

    UTL_PATTERN_TASK_STRUCT st(task, id, data);
    PMan->WriteProperty(UTL::DIGITAL_PR_PATTERN_TASK, st);
    return st.Result;
}


void UTL_GetSelfSufficency(bool has_self_sufficient_drivers, bool &has_non_self_sufficient_drivers)
{
    has_self_sufficient_drivers = false;
    has_non_self_sufficient_drivers = false;
    UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
    int ndrivers = DM -> GetDriversNum();
    for (int ii = 0; ii < ndrivers; ii++) {
        UTL_DRIVER *drv = DM -> GetDriver(ii);
        if ((drv != NULL) && ((drv -> GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) || (drv -> GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL))) {
            if (drv -> DriverSelfSufficient() == UTL_DRIVER::UTL_DRIVER_SELF_SUFFICIENT)
                has_self_sufficient_drivers = true;
            else
                has_non_self_sufficient_drivers = true;
        }
    }
}

void UTL_GetDigitalSelfSufficiency(bool &has_self_sufficient_drivers, bool &has_non_self_sufficient_drivers)
{
    has_self_sufficient_drivers = false;
    has_non_self_sufficient_drivers = false;
    UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
    int ndrivers = DM -> GetDriversNum();
    for (int ii = 0; ii < ndrivers; ii++) {
        UTL_DRIVER *drv = DM -> GetDriver(ii);
        if ((drv != NULL) && ((drv -> GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) || (drv -> GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL))) {
            const char *drv_gen = drv -> GetGenericName();
            if ((drv_gen != NULL) && (strcmp(drv_gen, DIGITAL_NAME) == 0)) {
                if (drv -> DriverSelfSufficient() == UTL_DRIVER::UTL_DRIVER_SELF_SUFFICIENT)
                    has_self_sufficient_drivers = true;
                else
                    has_non_self_sufficient_drivers = true;
            }
        }
    }
}

void UTL_WaveformCompileEvent(int event, unsigned int id, int data1, int data2)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if ( !PMan ) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PATSETUP);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }
    if (DisableModelDriverCalls)
        return;

    UTLWaveformCompileEventStruct event_struct(event, id, data1, data2);
    PMan->WriteProperty(DIGITAL_PR_WFCOMPILER_TASK, event_struct);
}

// Report InstrumentRows processing event to the physical drivers
bool UTL_ProcessInstrumentRows (int wrapper_type, int id)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *SerdesPMan = NULL;
    if (DoNotExecute)
        return true;                         // previously did not find drivers installed as needed
    if (SerdesPMan == NULL) {
        UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager ();
        if (DM == NULL) {
            DoNotExecute = true;
            return true;
        }
        SerdesPMan = DM -> GetPropertyManager (SERDES_NAME);
        if (SerdesPMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }
    if (DisableModelDriverCalls)
        return true;

    UTL_PROCESS_INSTRUMENT_ROW_STRUCT process_instrument_row_struct (wrapper_type, id);
    SerdesPMan -> WriteProperty (UTL_SERDES_PR_TIMING_INTR, process_instrument_row_struct);
    return (process_instrument_row_struct.Result);
} // UTL_ProcessInstrumentRows ()

bool UTL_BurstLoaderEvent(int event, int id, unsigned int burst_loader)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return false;                         // previously did not find drivers installed as needed
    if ( !PMan ) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return false;
        }
    }
    if (DisableModelDriverCalls)
        return false;
    UTLBurstLoadEventStruct evt(event, id, burst_loader);
    PMan->WriteProperty(DIGITAL_PR_BL_TASK, evt);
    return (evt.Result);
}

void UTL_GateModelDriverCalls(bool disable)
{
    DisableModelDriverCalls = disable;
}

bool UTL_GetGateModelDriverCalls()
{
    return DisableModelDriverCalls;
}

void UTL_UpdateDigitalCalMCL(int pgid, const UTLLevels &levels_object, int col_index)
{
    UTLDigitalCalColumn colobj = levels_object.GetDigitalCalColumn (col_index);
    UTL::Expression pin_expr = colobj.GetPins();

    UTL::Expression vrefvih = colobj.GetVref2Vih();
    if (vrefvih.Valid())
    	colobj.AddHardwareCell(0, -1, 0, UTL_DigitalCalID_VrefVih, pin_expr, vrefvih, 0);
    UTL::Expression vrefvil = colobj.GetVref2Vil();
    if (vrefvil.Valid())
    	colobj.AddHardwareCell(0, -1, 0, UTL_DigitalCalID_VrefVil, pin_expr, vrefvil, 0);
    UTL::Expression vihvref = colobj.GetVih2Vref();
    if (vihvref.Valid())
    	colobj.AddHardwareCell(0, -1, 0, UTL_DigitalCalID_VihVref, pin_expr, vihvref, 0);
    UTL::Expression vilvref = colobj.GetVil2Vref();
    if (vilvref.Valid())
    	colobj.AddHardwareCell(0, -1, 0, UTL_DigitalCalID_VilVref, pin_expr, vilvref, 0);
    UTL::Expression vihvil = colobj.GetVih2Vil();
    if (vihvil.Valid())
    	colobj.AddHardwareCell(0, -1, 0, UTL_DigitalCalID_VihVil, pin_expr, vihvil, 0);
    UTL::Expression vilvih = colobj.GetVil2Vih();
    if (vilvih.Valid())
    	colobj.AddHardwareCell(0, -1, 0, UTL_DigitalCalID_VilVih, pin_expr, vilvih, 0);
}

static std::map<int, int> UTL_DigitalCalResourceLU;
static std::vector< std::vector<double> > UTL_DigitalCalValues;
static std::vector<unsigned int> UTL_DigitalValidRes;

#define UNS_WORD_SIZE	(sizeof(unsigned int) * 8)		/* 8 is the size of a byte */
#define UNS_WORD_MASK	(sizeof(unsigned int) * 8 - 1)		/* 8 is the size of a byte */

void UTL_UpdateDigitalCalLevels(int pgid, int id, const FloatM &value, int modifier)
{
    int offs = id - UTL_DigitalCalID_VrefVih;

    if (UTL_DigitalValidRes.size() == 0) {
								// walk the UTL_RESOURCE_MANAGER and find all the EVc_LogicPins	
	UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
	int num_desc = RM -> GetDescriptorNum();
	int max_res = 32, rnum = 0;				// make sure max_res can't be zero
	for (rnum = 0; rnum < num_desc; rnum++) {
	    UTL_RESOURCE_DESCRIPTOR *desc = RM -> GetDescriptorByIndex(rnum);
	    if ((desc != NULL) && (desc -> GetInitialLegacyResourceType() == EVc_LogicPin)) {
		int end_resource = desc -> GetFirstResource() + desc -> GetResourceNum();	// figure out the size
		if (end_resource > max_res)
		    max_res = end_resource;
	    }
	}
	UTL_DigitalValidRes.resize((max_res + (UNS_WORD_SIZE - 1)) / UNS_WORD_SIZE, 0);
	for (rnum = 0; rnum < num_desc; rnum++) {
	    UTL_RESOURCE_DESCRIPTOR *desc = RM -> GetDescriptorByIndex(rnum);
	    if ((desc != NULL) && (desc -> GetInitialLegacyResourceType() == EVc_LogicPin)) {
		int num_res = desc -> GetResourceNum();
		int first_res = desc -> GetFirstResource();
		for (int ii = 0; ii < num_res; ii++)
		    if (desc -> GetLegacyResourceTypeFromInstance(ii) == EVc_LogicPin)
			UTL_DigitalValidRes[(first_res + ii) / UNS_WORD_SIZE] |= (1 << ((first_res + ii) & UNS_WORD_MASK));
	    }
	}
	UTL_DigitalCalValues.resize(UTL_DigitalCalID_End - UTL_DigitalCalID_Start);
    }

    UTL::PinML pins = UTL_GetPinMLFromPgid(pgid);
    if (pins.Valid()) {
	utl_IPinML ipins = UTL_GetInternalPinML(pins);
	ipins.DisableInvalidPins();				// remove NULL pins
	for (utl_IPinMLIter it1= ipins.Begin(); !it1.End(); ++it1) {
	    int res = (*it1).GetResource();
	    int group = res / UNS_WORD_SIZE;
	    if ((res >= 0) && (group < UTL_DigitalValidRes.size()) && (UTL_DigitalValidRes[group] & (1 << (res & UNS_WORD_MASK)))) {
		std::map<int, int>::iterator it2 = UTL_DigitalCalResourceLU.find(res);
		if (it2 == UTL_DigitalCalResourceLU.end()) {
		   int loc = UTL_DigitalCalValues[0].size();
		   UTL_DigitalCalResourceLU[res] = loc;
		   for (int zz = 0; zz < (UTL_DigitalCalID_End - UTL_DigitalCalID_Start); zz++)
			UTL_DigitalCalValues[zz].resize(loc + 1, -100.0);
		   UTL_DigitalCalValues[offs][loc] = value[(*it1).GetSite()];
		}
		else
		    UTL_DigitalCalValues[offs][it2 -> second] = value[(*it1).GetSite()];
	    }
	}
    }
}

double UTL_GetDigitalCalLevel(UTL_DigitalCalLevelID which, int res)
{
    int offs = which - UTL_DigitalCalID_Start;
    if ((offs >= 0) && (offs < (UTL_DigitalCalID_End - UTL_DigitalCalID_Start))) {
    	std::map<int, int>::iterator it2 = UTL_DigitalCalResourceLU.find(res);
    	if (it2 != UTL_DigitalCalResourceLU.end())
	    return UTL_DigitalCalValues[offs][it2 -> second];
    }
    return -100.0;
}

// This routine interprets the DCTEST Levels column. There is no instrument-
// specific stuff in it.
void UTL_UpdateDCTESTLevelsMCL	(const  PinML& pins, 
								 const	UTLLevels& levels_object,
                                 int 	column_index)
{
	// Add the MCLs for the DCTEST. The upper layer faults if the units are
    // incorrect or the expression is missing so no need to check that
    // here. The force range, clamp, and limit expressions can be missing though.
	UTLDCTestColumn column_object = levels_object.GetDCTestColumn (column_index);
	UTL::Expression pin_expr = column_object.GetPins();
    
    // Other expressions for clamps, pin type constraints, and limits:    
	UTL::Expression clamp_expr, ptc_expr, limit_expr;

	// Get an IPinML for the constraints interface:
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    
	// Handle the limits:
	limit_expr = column_object.GetLimitHi();
    if (limit_expr != UTL_VOID)
    	column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_LIMIT_HI, 
    							   	   pin_expr, limit_expr, 0);
	limit_expr = column_object.GetLimitLo();
    if (limit_expr != UTL_VOID)
    	column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_LIMIT_LO, 
    							   	   pin_expr, limit_expr, 0);

	// Handle the measure range:
	UTL::Expression measure_range_expr = column_object.GetMeasureRange();
    if (!strcmp (measure_range_expr.GetUnits(), "V"))
    	column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_MEASURE_RANGE_V, 
    								   pin_expr, 
            						   measure_range_expr, 0);
    else 
    	column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_MEASURE_RANGE_I, 
    								   pin_expr, 
            						   measure_range_expr, 0);

    // Handle the force and clamp cells. These should be last, 
    // because we execute on the VI_DCTEST_FORCE_V/I events.
	UTL::Expression force_expr = column_object.GetForceValue();
	UTL::Expression range_expr = column_object.GetForceRange();
    if (!strcmp (force_expr.GetUnits(), "V"))
    {
    	// Force voltage, clamp current mode:
        
        clamp_expr = column_object.GetClampHi();
        if (clamp_expr != UTL_VOID)
    		column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_CLAMP_HI, 
    							   	   	   pin_expr, clamp_expr, 0);

        clamp_expr = column_object.GetClampLo();
        if (clamp_expr != UTL_VOID)
        	column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_CLAMP_LO, 
    							   	   	   pin_expr, clamp_expr, 0);

    	if (range_expr != UTL_VOID)
    		column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_FORCE_RANGE, 
    								   	   pin_expr, range_expr, 0);

    	column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_FORCE_V, 
    							   	   pin_expr, force_expr, 0);
    }                               
    else 
    {
    	// Force current, clamp voltage mode:
        
        clamp_expr = column_object.GetClampHi();
        if (clamp_expr != UTL_VOID)
    		column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_CLAMP_HI, 
    							   	   	   pin_expr, clamp_expr, 0);

        clamp_expr = column_object.GetClampLo();
        if (clamp_expr != UTL_VOID)
    		column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_CLAMP_LO, 
    							   	   	   pin_expr, clamp_expr, 0);

    	if (range_expr != UTL_VOID)
    		column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_FORCE_RANGE, 
    								   	   pin_expr, range_expr, 0);

    	column_object.AddHardwareCell (0, -1, 0, VI_DCTEST_FORCE_I, 
    							   	   pin_expr, force_expr, 0);
    }                              
}

void UTL_UpdatePowerSeqLevelsMCL	(const	UTLLevels& levels_object,
                                 	 int 	column_index)
// This routine interprets the Power Sequence Levels column. The execution is
// done in the physical system drivers because it requires interaction with
// multiple drivers. The interpretation is not done in the physical system drivers
// because it's generic and because otherwise they would need to register all VI 
// HW types in order to be called to interprete these cells.
{
	// Add the MCLs for the Power Sequence. 
    // The VCC and step cells are not optional
	UTLPowerSeqColumn column_object = levels_object.GetPowerSeqColumn (column_index);
	UTL::Expression pin_expr = column_object.GetPins();
    
    // Other expressions for clamps, pin type constraints, and limits:    
	UTL::Expression expr;

	// Get physical system driver ID:
    intptr_t driver_id = UTL_DRIVER_MANAGER::GetDriverManager()->GetPhysicalSystemDriver()->GetDriverID();
    
	expr = column_object.GetStepDelay();
    if (expr != UTL_VOID)
    	column_object.AddHardwareCell (UTL_MCL_NO_PIN_FILTER_BIT+UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT, 
        	UTL::SYSTEM_PR_MCL_EXEC, driver_id, VI_POWER_SEQ_STEP_DELAY, pin_expr, expr, 0);

	expr = column_object.GetStepValue();
    column_object.AddHardwareCell (UTL_MCL_NO_PIN_FILTER_BIT+UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT, 
    	UTL::SYSTEM_PR_MCL_EXEC, driver_id, VI_POWER_SEQ_STEP_VALUE, pin_expr, expr, 0);

	expr = column_object.GetVcc();
    column_object.AddHardwareCell (UTL_MCL_NO_PIN_FILTER_BIT+UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT, 
    	UTL::SYSTEM_PR_MCL_EXEC, driver_id, VI_POWER_SEQ_VCC, pin_expr, expr, 0);

	// The following MCL will be replaced with VI_POWER_SEQ_TRIGGER upstairs 
    // after sorting. That will be done only for the last power sequence column
    // so that we get a single trigger event to execute all sequences of the 
    // levels object. The value expression must be valid for this MCL to not
    // be thrown away. The Vcc expression would do.
    column_object.AddHardwareCell (UTL_MCL_NO_PIN_FILTER_BIT+UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT, 
    	UTL::SYSTEM_PR_MCL_EXEC, driver_id, VI_POWER_SEQ_DUMMY_TRIGGER, pin_expr, expr, 0);

	// The column delay is handled upstairs as for the DCRef and Power Columns
}

// This routine executes a DCTEST MCL. It basically passes the info to the
// DCTEST setup manager class.
void UTL_ExecDCTESTCell (const PinML& pins, int id, const FloatM& value, 
						 int modifier)
{

	// In these variables we will store the values as they come. 
	static FloatM clamp_hi		= UTL_VOID, 
    			  clamp_lo		= UTL_VOID, 
    			  limit_hi		= UTL_VOID, 
    			  limit_lo		= UTL_VOID, 
    			  force_range	= UTL_VOID, 
    			  measure_range	= UTL_VOID;

	static VI_MEASURE_TYPE measure_type;                 

    switch (id)
    {
    	case VI_DCTEST_CLEAR_CACHE:
            UTL_DCTEST_SETUP_MANAGER::GetInstance()->ClearSetups(); 
        	break;
    	case VI_DCTEST_CLAMP_HI:
        	clamp_hi = value;
        	break;
    	case VI_DCTEST_CLAMP_LO:
        	clamp_lo = value;
        	break;
    	case VI_DCTEST_LIMIT_HI:
        	limit_hi = value;
        	break;
    	case VI_DCTEST_LIMIT_LO:
        	limit_lo = value;
        	break;
    	case VI_DCTEST_FORCE_RANGE:
        	force_range = value;
        	break;
    	case VI_DCTEST_MEASURE_RANGE_V:
        	measure_range = value;
            measure_type = VI_MEASURE_V;
        	break;
    	case VI_DCTEST_MEASURE_RANGE_I:
        	measure_range = value;
            measure_type = VI_MEASURE_I;
        	break;

    	case VI_DCTEST_FORCE_V:
        	UTL_DCTEST_SETUP_MANAGER::GetInstance()->AddSetup (
            	pins, VI_FORCE_V, value, force_range, 
                measure_type, measure_range, 
                clamp_hi, clamp_lo, limit_hi, limit_lo);
			
            // Clear the cache of optional parameters for the next column:
            clamp_hi		= UTL_VOID; 
    		clamp_lo		= UTL_VOID; 
    		limit_hi		= UTL_VOID; 
    		limit_lo		= UTL_VOID; 
    		force_range		= UTL_VOID;
            break;

    	case VI_DCTEST_FORCE_I:
        	UTL_DCTEST_SETUP_MANAGER::GetInstance()->AddSetup (
            	pins, VI_FORCE_I, value, force_range, 
                measure_type, measure_range, 
                clamp_hi, clamp_lo, limit_hi, limit_lo);

            // Clear the cache of optional parameters for the next column:
            clamp_hi		= UTL_VOID; 
    		clamp_lo		= UTL_VOID; 
    		limit_hi		= UTL_VOID; 
    		limit_lo		= UTL_VOID; 
    		force_range		= UTL_VOID; 
        	break;
    }        
}

bool 
UTL_UpdateLevelsMCL(int pgid , unsigned int objectId, int columnIndex, int itype)
{
    static UTL_PROPERTY_MANAGER *PManDigital = NULL;
    static UTL_PROPERTY_MANAGER *PManSerdes = NULL;
    static UTL_PROPERTY_MANAGER *PManVi = NULL;
    LEVELS_COL_TYPE type = static_cast<LEVELS_COL_TYPE>(itype);

    UTL_BYPASS_DYNAMIC_PIN_VALIDATOR ByPassDynamicValidation;
    if ( type == DIGITAL_COLUMN ) {
        static bool DoNotExecuteDigital = false;
        if (DoNotExecuteDigital)            // this is not dumb code, the value get set below so don't delete it.
             return false;       
        // Digital.
        if ( !PManDigital ) {
            PManDigital = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if ( PManDigital == NULL) {
                DoNotExecuteDigital = true;
                return false;
            }
        }
        const PinML pins = UTL_GetPinMLFromPgid(pgid);
        UTLLevelsStruct levelsStruct(objectId, columnIndex, type);
        PManDigital->WriteProperty(DIGITAL_PR_LVL_INTR, pins, levelsStruct);
    }
    else if ( type == DIGITAL_CAL_COLUMN ) {
	UTL_UpdateDigitalCalMCL(pgid, UTLLevels(objectId), columnIndex);
    }
    else if ( type == DCTEST_COLUMN ) {
		UTL_UpdateDCTESTLevelsMCL (UTL_GetPinMLFromPgid(pgid),
        						   UTLLevels(objectId), columnIndex);
    }
    else if ( type == SEQ_POWER_COLUMN ) {
		UTL_UpdatePowerSeqLevelsMCL (UTLLevels(objectId), columnIndex);
    }
    else if ( type == SERDES_COLUMN ) {
        static bool DoNotExecuteSerdes = false;
        if (DoNotExecuteSerdes)            // this is not dumb code, the value get set below so don't delete it.
             return false;       
        // Serdes.
        if ( !PManSerdes ) {
            PManSerdes = UTL_GetSelfSufficientPropertyManager(SERDES_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if ( PManSerdes == NULL) {
                DoNotExecuteSerdes = true;
                return false;
            }
        }
        const PinML pins = UTL_GetPinMLFromPgid(pgid);
        UTLLevelsStruct levelsStruct(objectId, columnIndex, type);
        PManSerdes->WriteProperty(UTL_SERDES_PR_LVL_INTR, pins, levelsStruct);
    }
    else { // ( type == VI_COLUMN )
        static bool DoNotExecuteVi = false;
        if (DoNotExecuteVi)            // this is not dumb code, the value get set below so don't delete it.
             return false;       
        // VI
        if ( !PManVi ) {
            PManVi = UTL_GetSelfSufficientPropertyManager(VI_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if ( PManVi == NULL) {
                DoNotExecuteVi = true;
                return false;
            }
        }
        const PinML pins = UTL_GetPinMLFromPgid(pgid);
        UTLLevelsStruct levelsStruct(objectId, columnIndex, type);
        PManVi->WriteProperty(VI_PR_LVL_INTR, pins, levelsStruct);
    }
    return true;
} 

static int utl_FindPhyDrivers(int hw_type, std::vector<UTL_DRIVER *> &drivers)
{
    drivers.clear();
    static std::vector<std::vector<UTL_DRIVER *> > PhyDriversByHWType;

    if (PhyDriversByHWType.size() < 1) {
	UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
	int num_drivers = DM -> GetHardwareTypeNum();
	for (int ii = 0; ii < num_drivers; ii++) {
	    UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *utl_hw_type = DM -> GetHardwareType(ii);
	    if ((utl_hw_type != NULL) && (utl_hw_type -> driver != NULL)) {
		int hwt = utl_hw_type -> hardware_type_id;
		UTL_DRIVER_TYPE dr_type = utl_hw_type -> driver -> GetDriverType();
		if ((hwt >= 0) && ((dr_type == UTL_DRIVER_TYPE_PHYSICAL) || (dr_type == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL))) {
		    if (hwt >= PhyDriversByHWType.size())
			PhyDriversByHWType.resize(hwt + 1);
		    PhyDriversByHWType[hwt].push_back(utl_hw_type -> driver);
		}
	    }
	}
    }
    if ((hw_type >= 0) && (hw_type < PhyDriversByHWType.size()) && (PhyDriversByHWType[hw_type].size() > 0))
    	drivers = PhyDriversByHWType[hw_type];
    return drivers.size();
}

static HwCellCallback hwCellCallback = NULL;

void
UTL_SetHwCellCallback(HwCellCallback callback)
{
    hwCellCallback = callback;
}

static const char* GetProfilerTimerComment(int id)
{
  // Note id is a PARAMS_ENUM value -- its definition is in
  //      /vobs/idrivers/include/user/UnisonDriversCommon.h 
  // This function is called by UTL_ExecHwCell for the comment field of one of the
  // ProfilerTimer arguments so that the output identifies which driver will be
  // involved in the HwCell execution.
  switch (id) 
  {
    case DIG_VIL: return "Driver ID: DIG_VIL";
    case DIG_VIH: return "Driver ID: DIG_VIH";
    case DIG_VOL: return "Driver ID: DIG_VOL";
    case DIG_VOH: return "Driver ID: DIG_VOH";
    case DIG_IOL: return "Driver ID: DIG_IOL";
    case DIG_IOH: return "Driver ID: DIG_IOH";
    case DIG_VREF: return "Driver ID: DIG_VREF";
    case DIG_RLV: return "Driver ID: DIG_RLV";
    case DIG_CLAMP_HI: return "Driver ID: DIG_CLAMP_HI";
    case DIG_CLAMP_LO: return "Driver ID: DIG_CLAMP_LO";
    case DIG_DELAY: return "Driver ID: DIG_DELAY";
    case VI_POWER_SEQ_VCC: return "Driver ID: VI_POWER_SEQ_VCC";
    case VI_POWER_SEQ_STEP_VALUE: return "Driver ID: VI_POWER_SEQ_STEP_VALUE";
    case VI_POWER_SEQ_STEP_DELAY: return "Driver ID: VI_POWER_SEQ_STEP_DELAY";
    case VI_POWER_SEQ_TRIGGER: return "Driver ID: VI_POWER_SEQ_TRIGGER";
    case VI_POWER_SEQ_DUMMY_TRIGGER: return "Driver ID: VI_POWER_SEQ_DUMMY_TRIGGER";
    case VI_POWER_VCC: return "Driver ID: VI_POWER_VCC";
    case VI_DCREF_FORCE_V: return "Driver ID: VI_DCREF_FORCE_V";
    case VI_DCREF_FORCE_I: return "Driver ID: VI_DCREF_FORCE_I";
    case VI_DCREF_FORCE_RANGE: return "Driver ID: VI_DCREF_FORCE_RANGE";
    case VI_DCREF_MEAS_RANGE: return "Driver ID: VI_DCREF_MEAS_RANGE";
    case VI_DCREF_CLAMP_HI: return "Driver ID: VI_DCREF_CLAMP_HI";
    case VI_DCREF_CLAMP_LO: return "Driver ID: VI_DCREF_CLAMP_LO";
    case VI_PT_COMP: return "Driver ID: VI_PT_COMP";
    case VI_PT_TIME_CONST: return "Driver ID: VI_PT_TIME_CONST";
    case VI_PT_GAIN: return "Driver ID: VI_PT_GAIN";
    case VI_PT_RESERVED: return "Driver ID: VI_PT_RESERVED";
    case VI_DCTEST_CLEAR_CACHE: return "Driver ID: VI_DCTEST_CLEAR_CACHE";
    case VI_DCTEST_FORCE_V: return "Driver ID: VI_DCTEST_FORCE_V";
    case VI_DCTEST_FORCE_I: return "Driver ID: VI_DCTEST_FORCE_I";
    case VI_DCTEST_FORCE_RANGE: return "Driver ID: VI_DCTEST_FORCE_RANGE";
    case VI_DCTEST_MEASURE_RANGE_V: return "Driver ID: VI_DCTEST_MEASURE_RANGE_V";
    case VI_DCTEST_MEASURE_RANGE_I: return "Driver ID: VI_DCTEST_MEASURE_RANGE_I";
    case VI_DCTEST_CLAMP_HI: return "Driver ID: VI_DCTEST_CLAMP_HI";
    case VI_DCTEST_CLAMP_LO: return "Driver ID: VI_DCTEST_CLAMP_LO";
    case VI_DCTEST_LIMIT_HI: return "Driver ID: VI_DCTEST_LIMIT_HI";
    case VI_DCTEST_LIMIT_LO: return "Driver ID: VI_DCTEST_LIMIT_LO";
    case DIG_TG1: return "Driver ID: DIG_TG1";
    case DIG_TG2: return "Driver ID: DIG_TG2";
    case DIG_TG3: return "Driver ID: DIG_TG3";
    case DIG_TG4: return "Driver ID: DIG_TG4";
    case DIG_PERIOD: return "Driver ID: DIG_PERIOD";
    case SERDES_VSWING: return "Driver ID: SERDES_VSWING";
    case SERDES_VIL: return "Driver ID: SERDES_VIL";
    case SERDES_VIH: return "Driver ID: SERDES_VIH";
    case SERDES_VOB: return "Driver ID: SERDES_VOB";
    case SERDES_VCOM: return "Driver ID: SERDES_VCOM";
    case SERDES_EMPHASIS: return "Driver ID: SERDES_EMPHASIS";
    case SERDES_VOD: return "Driver ID: SERDES_VOD";
    case SERDES_VREF: return "Driver ID: SERDES_VREF";
    case SERDES_EQUALIZATION: return "Driver ID: SERDES_EQUALIZATION";
    default: return "Invalid Driver ID";
  }  
}


bool
UTL_ExecHwCell(int pgid, int id, const FloatM &value, int modifier, int hwType, 
			   int property_id, intptr_t driver_id, unsigned int flags)
{
    ProfilerTimer pt(__PRETTY_FUNCTION__,__FILE__,__LINE__, GetProfilerTimerComment(id), 0xFFFFFFFF, ProfilerTimer::enableProfileMCL());

    // Record for stored state playback
    if (UTL_HWCellStoredStateRegistry::Instance()->StoredStateIsOpen())
        UTL_HWCellStoredStateRegistry::Instance()->Add(pgid, id, value, 
        	modifier, hwType, property_id, driver_id, flags);

    // Special cases
    if (hwType == -1)
    {
        switch (id)
        {
        case EVp_DELAY:
            {
                Region_Timer rt("UTL_ExecHwCell::ExecuteUnison DELAY", __FILE__, __LINE__, 0);
                // We need to wait for the delays at the end of each column once for
                // all mixed pins. The Unison interpreter generates this event for
                // the VIs. 
                
                double delay = 0;
                if (value.GetDataConfig() == SV_SCALAR_S)
					delay = value.GetScalarValue();
                else
			  		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        				if (value[*siter] > delay)
                        	delay = value[*siter];
                    
                // This needs to use the delay manager to ensure all queued delays
                // by drivers are waited for before this delay.
                if (delay != 0)
                    UTL_DELAY_MANAGER::GetDelayManager()->Wait(delay);
            	break;
            }
        case EVp_PIN_FILT:
            if (EV_Pgid(pgid).Valid())
                UTL_ExecPinFilter((int)pgid);
            break;
        case EVp_PIN_UNFILT:
            UTL_ExecPinFilter(-1, true);
            break;
        case EVp_MASTER_CLOCK:
            // test for scalar
            if (value.GetDataConfig() == SV_SCALAR_S)
                UTL_ExecMasterClock(value.GetScalarValue());
            break;
            default:
            	return false;
        }
    }
    else
    {
	// if callback is registered, call hook to record cell entries
	if (hwCellCallback)
        	hwCellCallback(pgid, id, value, modifier, hwType, 
            	property_id, driver_id, flags);

		// More special cases that don't make it to the drivers:
    	if (id >= VI_DCTEST_BEGIN && id <= VI_DCTEST_END) 
                UTL_ExecDCTESTCell (UTL_GetPinMLFromPgid(pgid), id, value, modifier);
    	else if (id >= UTL_DigitalCalID_Start && id < UTL_DigitalCalID_End)
	    UTL_UpdateDigitalCalLevels(pgid, id, value, modifier);
        else
        {    
			// Get driver, property manager, and property:
            UTL_DRIVER* driver = UTL_DRIVER_MANAGER::GetDriverManager()->
            	GetDriverByID(driver_id);
			UTL_PROPERTY_MANAGER* propman = driver->GetPropertyManager();
            UTL_PROPERTY* property = driver->GetProperty(property_id);           
        
            if (property)
            {
				// Define context to bypass validation in drivers for pins 
                // crossing CCTEST sections:
			    UTL_BYPASS_DYNAMIC_PIN_VALIDATOR ByPassDynamicValidation (
                	hwType & UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT);
                    
				// Determine if the pins need to be filtered by HW type or not.
                // The power sequence levels cells are handled in the system
                // driver and they need to have this bit set to allow all
                // HW types to be handled.
                bool bypass_pin_filter = hwType & UTL_MCL_NO_PIN_FILTER_BIT;

				// Determine if the HW cell is threadable:
                bool thread_safe_mcl = hwType & UTL_MCL_THREAD_SAFE_BIT;

                PinML pins = UTL_GetPinMLFromPgid(pgid);
                
	            // Depending on the property value type pass a structure with 
                // all parameters or just the cell value:
            	if (property->GetValueType() == UTL_PROPERTY_VALUE_FLOAT_PM1D)
                {
	                Region_Timer rt ("UTL_ExecHwCell Property::Write()", __FILE__, __LINE__, 0);
                	FloatM1D valueM1D (pins.GetNumPins(), value);
                	propman->WriteMCLProperty (driver, property_id, pins, 
                    	valueM1D, !bypass_pin_filter, thread_safe_mcl);
	            }
	            else 
                {
	                Region_Timer rt ("UTL_ExecHwCell Property::Write()", __FILE__, __LINE__, 0);
			UTLMCLCallbackDataStruct dataExecStruct(id, value, modifier, flags);
	                propman->WriteMCLProperty (driver, property_id, pins, 
                    	dataExecStruct, !bypass_pin_filter, thread_safe_mcl);
	            }
        	}
            else
            {
  				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Non-existent MCL property.", hwType, "Cell ID", IntS(id), "Property ID", IntS(property_id), __FILE__, __LINE__);
            	return false;
            }
    	}
    }
    return true;
}

void UTL_ExecPinFilter(int pgid, bool Undo, bool UndoAll)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    static bool propValidateStatus = true;
    static int pinFilterCount = 0;
    if (DoNotExecute)
        return;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PINGROUP);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }
    if (Undo) {
	utl_IPinML::UnsetFilter(true); // since setPinFilter and UnsetFilter are not always in pair. so we need unset all everytime.
    	IntS value = -2;
    	PMan->WriteProperty(UTL::SYSTEM_PR_PIN_FILTER, value);

        if (pinFilterCount > 0) {
        pinFilterCount--;
        if ( !pinFilterCount ) {
            PMan->SetPropertyValidation(propValidateStatus);
        }
    }
    }
    else {
    	utl_IPinML pins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid(pgid));
    	IntS value = pgid;
    	PMan->WriteProperty(UTL::SYSTEM_PR_PIN_FILTER, value);
	utl_IPinML::SetPinFilter(pins);
        if ( pinFilterCount == 0 ) {
            propValidateStatus = PMan->GetPropertyValidation();
        }
        PMan->SetPropertyValidation(false);
        pinFilterCount++;
    }
}

void UTL_ExecMasterClock(const UTL::FloatS &value)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *SystemPMan = NULL;
    static UTL_PROPERTY_MANAGER *DigitalPMan = NULL;
    static bool dispMasterClockValue = false;

    if (DoNotExecute)
        return;

    LTXC::Cosmos::AutoLog::setGlobalTag(LTXC::Cosmos::PooledString("UTL_ExecMasterClock begin"));

    if (getenv("EV_SKIP_ME") != NULL) {
        std::cout << "skipping UTL_ExecMasterClock, value: " << (double)value << std::endl;
        return;
    }

    if (SystemPMan == NULL) {
        SystemPMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PINGROUP);
        DigitalPMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PATSETUP);
        dispMasterClockValue = (getenv("DISPLAY_MASTER_CLOCK_VALUE") != NULL);
        if (SystemPMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }
    if (dispMasterClockValue) {
        std::cout << "UTL_ExecMasterClock, value requested: 0x" << std::hex << static_cast<int64_t>(value) << std::endl;
    }
        
    if (EV_CURTP -> SetActiveMasterClock((double)value)) {
        if (dispMasterClockValue) {
            std::cout << "UTL_ExecMasterClock, value requested: 0x" << std::hex << static_cast<int64_t>(value) << ", Changing ClkRef " << std::endl;
        }
        // Execute change of the master clock only on one instance
        const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
        if (INSTANCE.BeginSingleExecution("UTL_UpdateMasterClock")) {
            if (dispMasterClockValue) {
                long double clock_freq = UTLTestProgSupport::GetActiveMasterClock();
                std::cout << "UTL_ExecMasterClock(value = 0x" << std::hex << static_cast<int64_t>(value) << "), clock_freq = " << clock_freq << " (" << (clock_freq / 1.0e6) << " MHz), Instance = " << tr_sp->getInstanceIndex() << std::endl;
                LTXC::Cosmos::AutoLog::setGlobalTag(LTXC::Cosmos::PooledString("UTL_ExecMasterClock I'm the one"));
            }
            SystemPMan->WriteProperty(UTL::SYSTEM_PR_MASTER_CLOCK, value);
            FloatS Ratio = MC.GetActiveClockPeriodRatio();
            DigitalPMan->WriteProperty(UTL::DIGITAL_PR_MASTER_CLOCK, Ratio);
        }
        INSTANCE.EndSingleExecution("UTL_UpdateMasterClock");              

        // update BaseTicks for TicksToTime/TimeToTicks
        int64 ticks = int64(MC.ActiveMasterClock + 0.1);
        double base_per = 1.0 / MC.GetMasterClock(ticks);
        EV_CURTP->Stage3()->SetBasePeriod (base_per);
    }
    LTXC::Cosmos::AutoLog::setGlobalTag(LTXC::Cosmos::PooledString("UTL_ExecMasterClock end"));
}

void UTL_SyncMasterClockCache()
{
    if (tr_sp->isInstancedExecution() == false)
        return;
    
    LTXC::Cosmos::AutoLog::setGlobalTag(LTXC::Cosmos::PooledString("UTL_SyncMasterClockCache begin"));
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *SystemPMan = NULL;
    static UTL_PROPERTY_MANAGER *DigitalPMan = NULL;
    static bool dispMasterClockValue = false;
    
    if (DoNotExecute)
        return;

    if (SystemPMan == NULL) {
        SystemPMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PINGROUP);
        DigitalPMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PATSETUP);
        dispMasterClockValue = (getenv("DISPLAY_MASTER_CLOCK_VALUE") != NULL);
        if (SystemPMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }
    
    FloatS ticksFloat;
    SystemPMan->ReadProperty(UTL::SYSTEM_PR_MASTER_TICKS, ticksFloat, UTL_VOID);  // read the tick value from the THCTL
    int64_t ticks = static_cast<int64_t>(ticksFloat);

    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    if (ticks != MC.ActiveMasterClock) {
        // if out of sync, update the cache
        if (dispMasterClockValue) {
            long double clock_freq = UTLTestProgSupport::GetActiveMasterClock();
            std::cout << "UTL_SyncMasterClockCache BEFORE (UTL-cached-tick-value: = 0x" << std::hex << static_cast<int64_t>(MC.ActiveMasterClock)
                      << ", HW-cached-tick-value: 0x" << std::hex << ticks
                      << ", Instance = " << std::dec << tr_sp->getInstanceIndex() << std::endl;
        }
        EV_CURTP -> SetActiveMasterClock((double)ticksFloat);
        FloatS Ratio = MC.GetActiveClockPeriodRatio();
        DigitalPMan->WriteProperty(UTL::DIGITAL_PR_MASTER_CLOCK, Ratio);

        // update BaseTicks for TicksToTime/TimeToTicks
        double base_per = 1.0 / MC.GetMasterClock(ticks);
        EV_CURTP->Stage3()->SetBasePeriod (base_per);
        if (dispMasterClockValue) {
            long double clock_freq = UTLTestProgSupport::GetActiveMasterClock();
            std::cout << "UTL_SyncMasterClockCache AFTER (UTL-cached-tick-value: = 0x" << std::hex << static_cast<int64_t>(MC.ActiveMasterClock)
                      << ", HW-cached-tick-value: 0x" << std::hex << ticks
                      << ", Instance = " << std::dec << tr_sp->getInstanceIndex() << std::endl;
        }
    }
    LTXC::Cosmos::AutoLog::setGlobalTag(LTXC::Cosmos::PooledString("UTL_SyncMasterClockCache end"));
}


extern bool LtxUnitTestProgram;

static std::string utl_GetSiteDisplay(const UTL::Sites &sites)
{
    ostringstream str;
    int last_site = -2, start_site = -1;
    for (SiteIter siter = sites.Begin(); !siter.End(); ++siter) {
        int site = *siter;
        if (last_site == (site - 1))
            last_site = site;
        else {
            if ((last_site > 0) && (last_site != start_site))
                str << "-" << last_site;
            if (str.str().size() > 0)
                str << ",";
            str << site;
            last_site = site;
            start_site = site;
        }
    }
    if (start_site < last_site)
        str << "-" << last_site;
    std::string ret(str.str());
    return ret;
}

bool UTL_OptimizeLevels(int levels_id, bool exec_always)
{
    static int LastLevelsID = -1;
    static ev_SiteInfo *LastActiveSites = NULL;
    static int LastExprContext = -1;
    if (LastActiveSites == NULL)
        LastActiveSites = new ev_SiteInfo(false);
    if ((levels_id >= -1) && (LtxUnitTestProgram == false)) {
        if (levels_id >= 0) {
            ::Levels *level = (::Levels *)EV_CURTP->GetLevels(levels_id);
            if (level != NULL) {
                bool do_opt = true;
                bool do_exec = level -> GetAlwaysExec();
                bool ext_val = EV_CURTP -> GetExtendedValidationMode();
                int context_id = level -> GetContextID();
                if (exec_always) {
                    do_opt = false;
                    if (ext_val) {
                        ostringstream str;
                        str << "Levels object " << level -> GetNameSafe() << " was executed through the Levels object API.";
                        str << " site/s " << utl_GetSiteDisplay(ActiveSites).c_str();
                        UTL_ReportExtValidationWarning(str.str().c_str());
                    }
                }
                else if (do_exec) {
                    do_opt = false;
                    if (ext_val) {
                        ostringstream str;
                        str << "Levels object " << level -> GetNameSafe() << " was executed due to user decision to always execute.";
                        str << " site/s " << utl_GetSiteDisplay(ActiveSites).c_str() ;
                        UTL_ReportExtValidationWarning(str.str().c_str());
                    }
                }
                else if (levels_id != LastLevelsID) {
                    do_opt = false;
                    if (ext_val) {
                        ostringstream str;
                        str << "Levels object " << level -> GetNameSafe() << " was executed due to change from last Levels object.";
                        str << " site/s " << utl_GetSiteDisplay(ActiveSites).c_str() ;
                        UTL_ReportExtValidationWarning(str.str().c_str());
                    }
                }
                else if (context_id != LastExprContext) {
                    do_opt = false;
                    if (ext_val) {
                        ostringstream str;
                        str << "Levels object " << level -> GetNameSafe() << " was executed due to change in dependent Spec Category or Mask.";
                        str << " site/s " << utl_GetSiteDisplay(ActiveSites).c_str() ;
                        UTL_ReportExtValidationWarning(str.str().c_str());
                    }
                }
                else if (EV_CURTP -> GetActiveSites() > (*LastActiveSites))  {
                    do_opt = false;
                    if (ext_val) {
                        ostringstream str;
                        str << "Levels object " << level -> GetNameSafe() << " was executed due to increase in Sites.";
                        str << " site/s " << utl_GetSiteDisplay(ActiveSites).c_str() ;
                        UTL_ReportExtValidationWarning(str.str().c_str());
                    }
                }
                if (do_opt == false) {
                    LastLevelsID = levels_id;
                    (*LastActiveSites) = EV_CURTP -> GetActiveSites();
                    LastExprContext = context_id;
                }
                else if (ext_val) {
                    ostringstream str;
                    str << "Levels object " << level -> GetNameSafe() << " was not executed due to optimization.";
                    str << " site/s " << utl_GetSiteDisplay(ActiveSites).c_str() ;
                    UTL_ReportExtValidationWarning(str.str().c_str());
                }
                return do_opt;
            }
        }
        else
            LastLevelsID = -1;
    }
    return false;
}

void UTL_PostMCLExec(int exec_type)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if ( PMan == NULL ) {
        PMan = UTL_GetSelfSufficientPropertyManager (DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        } // if (PMan == NULL)
    } // if ( PMan == NULL )
    if (DisableModelDriverCalls)
        return;
    IntS etype(exec_type);
    PMan -> WriteProperty (DIGITAL_PR_POST_MCL_EXEC, etype);
}

// ***************************************************************************** 

void UTL_ExecuteHardwareTool(const char *name)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if ( PMan == NULL ) {
        PMan = UTL_GetSelfSufficientPropertyManager (DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        } // if (PMan == NULL)
    } // if ( PMan == NULL )
    if (name != NULL) {
        StringS str(name);
        PMan -> WriteProperty(DIGITAL_PR_HWTOOL_EVENT, str);
    }
}

// ***************************************************************************** 

void UTL_CalibrationEvent(int event, int id)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if ( PMan == NULL ) {
        PMan = UTL_GetSelfSufficientPropertyManager (DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        } // if (PMan == NULL)
    } // if ( PMan == NULL )
    if (DisableModelDriverCalls)
        return;
    UTL_CalEventStruct cal_struct(UTL_CAL_EVENT_TYPE(event), id);
    PMan -> WriteProperty (DIGITAL_PR_CAL_EVENT, cal_struct);
}

void UTL_CalibrationEvent(int event, int id, const std::vector<int> &comp_ids)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if ( PMan == NULL ) {
        PMan = UTL_GetSelfSufficientPropertyManager (DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        } // if (PMan == NULL)
    } // if ( PMan == NULL )
    if (DisableModelDriverCalls)
        return;
    UTL_CalEventStruct cal_struct(UTL_CAL_EVENT_TYPE(event), id, comp_ids);
    PMan -> WriteProperty (DIGITAL_PR_CAL_EVENT, cal_struct);
}

// ***************************************************************************** 

// The following function is defined in /vobs/objects/models/model_support/UTLModelSupport.cpp
double utl_ExecDriverBasedExpr(int hwtype, int func_handle, int site, const std::vector<double> &values);	// External reference

double UTL_ExecDriverExpr(int hwtype, int driver_function, int site, const std::vector<double> &values)
{
    if ((site == ev_AllSites) || ActiveSites.IsSiteEnabled(UTL::SITE(site)))
        return utl_ExecDriverBasedExpr(hwtype, driver_function, site, values);
    return BAD_FLOAT_NUMBER;
}

// The following function is defined in /vobs/objects/models/model_support/UTLPatSetupSupport.cpp
double utl_ExecWFCDriverBasedExpr(int hwtype, int func_handle, int lookup_id, int site, const std::vector<double> &values);     // External reference

double UTL_ExecWFCDriverExpr(int hwtype, int driver_function, int lookup_id, int site, const std::vector<double> &values)
{
    if ((site == ev_AllSites) || ActiveSites.IsSiteEnabled(UTL::SITE(site)))
        return utl_ExecWFCDriverBasedExpr(hwtype, driver_function, lookup_id, site, values);
    return BAD_FLOAT_NUMBER;
}

// ***************************************************************************** 

enum utl_BurstModes {
    UTL_BURST_OBJ,
    UTL_PAT_OBJ,
    UTL_PAT_LABEL,
    UTL_BURST_ERR,
    UTL_BURST_INVALID
};


// ***************************************************************************** 

bool UTL_GetDigitalBurstSelfSufficiency()
{
    static bool AnswerFound = false;
    static bool Answer = false;
    if (AnswerFound)
        return Answer;
    AnswerFound = true;
    if (UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST) != NULL)
        Answer = true;
    return Answer;
}

// ***************************************************************************** 

bool UTL_GetPinModes(int pgid, int site_arg, UTL_DRV_MODE &drv_mode, UTL_CMP_MODE &cmp_mode, UTL_DIFF_MODE &diff_mode, UTL_MUX_MODE &mux_mode)
{
    SITE site = (SITE)site_arg;
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return false;                         // previously did not find drivers installed as needed
    if ( !PMan ) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return false;
        }
    }
    if (DisableModelDriverCalls)
        return false; 

    PinML Pins = UTL_GetPinMLFromPgid(pgid);
    DigitalDrvModeM1D DriveMode(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_DRVMODE, Pins, DriveMode); 
    switch (DriveMode[0][site])
    {
    case DIGITAL_DRV_MODE_PATTERN: drv_mode = UTL_DRV_MODE_PATTERN; break;
    case DIGITAL_DRV_MODE_HIGH: drv_mode = UTL_DRV_MODE_HIGH; break;
    case DIGITAL_DRV_MODE_LOW: drv_mode = UTL_DRV_MODE_LOW; break;
    case DIGITAL_DRV_MODE_OFF: drv_mode = UTL_DRV_MODE_OFF; break;
    case DIGITAL_DRV_MODE_ON:      drv_mode = UTL_DRV_MODE_ON;      break;
    default:                       drv_mode = UTL_DRV_MODE_PATTERN; break;
    }
    DigitalCmpModeM1D CompareMode(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_CMPMODE, Pins, CompareMode); 
    switch (CompareMode[0][site])
    {
    case DIGITAL_CMP_MODE_PATTERN: cmp_mode = UTL_CMP_MODE_PATTERN; break;
    case DIGITAL_CMP_MODE_MASK: cmp_mode = UTL_CMP_MODE_MASK; break;
    case DIGITAL_CMP_MODE_ACTIVE: cmp_mode = UTL_CMP_MODE_ACTIVE; break;
    case DIGITAL_CMP_MODE_FLOAT: cmp_mode = UTL_CMP_MODE_FLOAT; break;
    default: cmp_mode = UTL_CMP_MODE_PATTERN;
    }
    diff_mode = UTL_DIFF_NONE;
    mux_mode = UTL_MUX_NONE;
    //
    // calculate MuxMode, DiffMode and Pin Association per pin
    // NOTE: THIS WILL BE DIFFERENT FOR VLSI
    PatternSetup patternSetup = RunTime.GetActivePatternSetup();
    if (patternSetup.Valid())
    {
	UTL::SITE site = (UTL::SITE)site_arg;
        PinModeInfo pmInfo =  patternSetup.GetPinmodeInfo(Pins);
	switch (pmInfo.Mux[site])
	{
	case PMMUX_NONE: mux_mode = UTL_MUX_NONE; break;
	case PMMUX_DUAL: mux_mode = UTL_MUX_BIDIRECT; break;
	case PMMUX_QUAD: mux_mode = UTL_MUX_QUAD; break;
	default: mux_mode = UTL_MUX_NONE;
	}
	switch (pmInfo.Diff[site])
	{
	case PMDIF_NONE: diff_mode = UTL_DIFF_NONE; break;
	case PMDIF_BIDIRECT: diff_mode = UTL_DIFF_BIDIRECT; break;
	case PMDIF_IN: diff_mode = UTL_DIFF_INPUT; break;
	case PMDIF_OUT: diff_mode = UTL_DIFF_OUTPUT; break;
	default: diff_mode = UTL_DIFF_NONE; 
	}
    }
    return true;
}

static unsigned int CalculateBurst(const StringS &Name, const UTL::StringS &MethodName, int task, bool enable_dlog, unsigned int ignore_count)
{
    IntS name_length = Name.Length ();
    DIGITAL_COLLECT_MODE dlog_mode = DIGITAL_COLLECT_PATTERN;
    int dlog_size = 0;

    unsigned int burstId = (name_length > 0) ? (task >= 0) ? UTLBurstExecSupport::ActivateBurst(Name, MethodName, task, enable_dlog, ignore_count, dlog_mode, dlog_size) : UTLBurstExecSupport::ValidateBurst(Name, MethodName) : UTLBaseWrapper::InvalidID;
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->ClearStartedDSPSends();
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->ClearStartedRegSend();
    return burstId;
} // CalculateBurst ()

// ***************************************************************************** 

bool UTL_PatDebugFails(int pgid, int site, const char *name, int max_execs, bool pin_pack, unsigned start_cycle, unsigned nfails, UTL_PDFailsStruct &info, unsigned int ignore_count)
{
    // started sends are cleared after execution, they'll have to be put back so that user can see
    // their effect in CaptureTool and PatternDebugTool.
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->PutBackStartedDigitalSends();

    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return false;                         // previously did not find drivers installed as needed
    if ( !PMan ) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return false;
        }
    }
    if (DisableModelDriverCalls)
        return false; 

    DigitalPackModeS Pack = pin_pack ? DIGITAL_PACK_BY_PINS : DIGITAL_PACK_BY_CYCLE;
    PinML Pins = UTL_GetPinMLFromPgid(pgid);
    UnsignedS MaxExecs = max_execs;
    UnsignedS MaxFails = nfails;
    UnsignedS StartCycle = start_cycle;

    PatternBurst Burst;
    Pattern Pat;
    StringS Label;

    static DigitalPackedFailsStructArray PackedFails;
    // Initialize the PackedFails before filling using it
    PackedFails.Data = UTL_VOID;
    PackedFails.DataWordSize = UTL_VOID;
    PackedFails.CycleCount = UTL_VOID;
    PackedFails.FailCycles = UTL_VOID;
    PackedFails.DomainNames = UTL_VOID;
    PackedFails.DataRatio = UTL_VOID;
    // Initialize return data
    info.clear();

    SITE usite = (SITE)site;
    int task;

    StringS Name(name);
    unsigned int burstId = CalculateBurst(Name, "UTL_PatDebugFails()", UTL_BURST_CAP_FAIL, false, ignore_count);
    if (burstId != UTLBaseWrapper::InvalidID) {

	task = UTLDigitalFailsCache::FailCycles;
	UTL_CaptureFailsStruct value0(task, Pins, burstId, PackedFails, MaxExecs, MaxFails, StartCycle, Pack);
	PMan->ReadProperty(DIGITAL_PR_CF_EXEC, value0);
    }

    unsigned *end = NULL;
    int num_slice = PackedFails.DomainNames.GetSize();
    info.resize((num_slice < 1) ? 1 : num_slice);		// initialize single record to make it easier on caller
    bool ret = false;
    EV_DigitalBase* dig = EV_CURTP->GetActiveDigital();
    if (!dig) return false;
    EV_Cpgid cpgid = static_cast<EVO_PatSetup*>(dig)->GetCpgid();
	
    for (int si = 0; si < num_slice; si++) {
        StringS domainName = (si < PackedFails.DomainNames.GetSize()) ? PackedFails.DomainNames[si] : "";
        int domainId = EV_CURTP->Stage2()->GetDomainId((const char *)domainName, (int)cpgid);
        if (domainId == -1) return false;
        int dataRatio = (si < PackedFails.DataRatio.GetSize()) ? (int)PackedFails.DataRatio[si] : 1;
        info.FailSlice[si] = UTLDigitalSlice(domainId, dataRatio);
    	if ((PackedFails.Data[si] != UTL_VOID) && PackedFails.Data[si][usite].Valid()) {
	    info.DataLen[si] = PackedFails.Data[si][usite].GetSize();
	    UnsignedS1DRef tmpRef = PackedFails.Data[si][usite];
	    tmpRef.GetPointers(info.Data[si],end);
	    if ((ret == false) && (info.Data[si] != NULL))
		ret = true;
    	}
    	else {
	    info.DataLen[si] = 0;
	    info.Data[si] = NULL;
        }
        info.WordSize[si] = PackedFails.DataWordSize[si][usite];
        info.CycleCount[si] = PackedFails.CycleCount[si][usite];
        if ((PackedFails.FailCycles[si].GetSize() > 0) && PackedFails.FailCycles[si][usite].Valid()) {
	    info.FailLen[si] = PackedFails.FailCycles[si][usite].GetSize();
	    UnsignedS1DRef tmpRef = PackedFails.FailCycles[si][usite];
	    tmpRef.GetPointers(info.FailCycles[si],end);
	    ret = true;
    	}
    	else {
	    info.FailLen[si] = 0;
	    info.FailCycles[si] = NULL;
	}
    }
    return ret;
}

// ---------------------------------------------------------------------------

void UTL_PatDebugDigitalSetFlag(const DigitalFlagS& Flag, const BoolM& Value)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if ( !PMan ) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }
    if (DisableModelDriverCalls)
        return; 
    // Call the DIGITAL.SetFlag() equivalent
    UTL_DigitalFlagStruct digitalFlagStruct(Flag, Value);
    PMan->WriteProperty(DIGITAL_PR_FL_FVAL, digitalFlagStruct);
}

// ---------------------------------------------------------------------------

void UTL_PatDebugDigitalReadFlag(const DigitalFlagS& Flag, BoolM &Value, const BoolM& SimulatedValue)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if ( !PMan ) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }
    if (DisableModelDriverCalls)
        return; 
    // Call the DIGITAL.ReadFlag() equivalent
    if((UTL_DRIVER_MANAGER::isSimulator() == true) && !(SimulatedValue == UTL_VOID)) { //  in simulate mode
        Value = SimulatedValue;
        return;
    }
    UTL_DigitalFlagStruct digitalFlagStruct(Flag, Value);
    PMan->GetProperty(DIGITAL_PR_FL_FVAL, digitalFlagStruct);
}

// ***************************************************************************** 

bool UTL_CreateStoredState(UTL_StoredStateType type, unsigned int storedStateId)
{
    bool status = true;
    static bool DoNotExecuteDigital = false;
    static bool DoNotExecuteSerdes = false;
    static UTL_PROPERTY_MANAGER *DPMan = NULL;
    static UTL_PROPERTY_MANAGER *SPMan = NULL;
    if (DoNotExecuteDigital && DoNotExecuteSerdes)
        return false;

    if (DPMan == NULL) {
        DPMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (DPMan == NULL) {
            DoNotExecuteDigital = true;
            status = false;
        }
    }

    if (SPMan == NULL) {
        SPMan = UTL_GetSelfSufficientPropertyManager(SERDES_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SERDES_TASK);
        if (SPMan == NULL) {
            DoNotExecuteSerdes = true;
            status = false;
        }
    }

    if (DisableModelDriverCalls)
        return false;

    if (DoNotExecuteDigital == false) {
        // Digital call
        UTL_SS_TASK_STRUCT st(UTL_SS_CREATE, type, storedStateId);
        DPMan->WriteProperty(DIGITAL_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }

    if (DoNotExecuteSerdes == false) {
        // Serdes call
        UTL_SS_TASK_STRUCT st(UTL_SS_CREATE, type, storedStateId);
        SPMan->WriteProperty(UTL_SERDES_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }

    return status;
}

bool UTL_DeleteStoredState(unsigned int storedStateId)
{
    bool status = true;
    static bool DoNotExecuteDigital = false;
    static bool DoNotExecuteSerdes = false;
    static UTL_PROPERTY_MANAGER *DPMan = NULL;
    static UTL_PROPERTY_MANAGER *SPMan = NULL;
    if (DoNotExecuteDigital && DoNotExecuteSerdes)
        return true;

    if (DPMan == NULL) {
        DPMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (DPMan == NULL) {
            DoNotExecuteDigital = true;
        }
    }

    if (SPMan == NULL) {
        SPMan = UTL_GetSelfSufficientPropertyManager(SERDES_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SERDES_TASK);
        if (SPMan == NULL) {
            DoNotExecuteSerdes = true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    if (DoNotExecuteDigital == false) {
        // Digital call
        UTL_SS_TASK_STRUCT st(UTL_SS_DELETE, storedStateId);
        DPMan->WriteProperty(DIGITAL_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }

    if (DoNotExecuteSerdes == false) {
        // Serdes call
        UTL_SS_TASK_STRUCT st(UTL_SS_DELETE, storedStateId);
        SPMan->WriteProperty(UTL_SERDES_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }

    return status;
}

bool UTL_OpenStoredState(unsigned int storedStateId)
{
    bool status = true;
    static bool DoNotExecuteDigital = false;
    static bool DoNotExecuteSerdes = false;
    static UTL_PROPERTY_MANAGER *DPMan = NULL;
    static UTL_PROPERTY_MANAGER *SPMan = NULL;
    if (DoNotExecuteDigital && DoNotExecuteSerdes)
        return true;

    if (DPMan == NULL) {
        DPMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (DPMan == NULL) {
            DoNotExecuteDigital = true;
        }
    }

    if (SPMan == NULL) {
        SPMan = UTL_GetSelfSufficientPropertyManager(SERDES_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SERDES_TASK);
        if (SPMan == NULL) {
            DoNotExecuteSerdes = true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    if (DoNotExecuteDigital == false) {
        // Digital call
        UTL_SS_TASK_STRUCT st(UTL_SS_OPEN, storedStateId);
        DPMan->WriteProperty(DIGITAL_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }

    if (DoNotExecuteSerdes == false) {
        // Serdes call
        UTL_SS_TASK_STRUCT st(UTL_SS_OPEN, storedStateId);
        SPMan->WriteProperty(UTL_SERDES_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }
    return status;
}

bool UTL_CloseStoredState()
{
    bool status = true;
    static bool DoNotExecuteDigital = false;
    static bool DoNotExecuteSerdes = false;
    static UTL_PROPERTY_MANAGER *DPMan = NULL;
    static UTL_PROPERTY_MANAGER *SPMan = NULL;
    if (DoNotExecuteDigital && DoNotExecuteSerdes)
        return true;

    if (DPMan == NULL) {
        DPMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (DPMan == NULL) {
            DoNotExecuteDigital = true;
        }
    }

    if (SPMan == NULL) {
        SPMan = UTL_GetSelfSufficientPropertyManager(SERDES_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SERDES_TASK);
        if (SPMan == NULL) {
            DoNotExecuteSerdes = true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    if (DoNotExecuteDigital == false) {
        // Digital call
        UTL_SS_TASK_STRUCT st(UTL_SS_CLOSE, 0);
        DPMan->WriteProperty(DIGITAL_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }

    if (DoNotExecuteSerdes == false) {
        // Serdes call
        UTL_SS_TASK_STRUCT st(UTL_SS_CLOSE, 0);
        SPMan->WriteProperty(UTL_SERDES_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }

    return status;
}

bool UTL_ExecuteStoredState(unsigned int storedStateId)
{
    bool status = true;
    static bool DoNotExecuteDigital = false;
    static bool DoNotExecuteSerdes = false;
    static UTL_PROPERTY_MANAGER *DPMan = NULL;
    static UTL_PROPERTY_MANAGER *SPMan = NULL;
    if (DoNotExecuteDigital && DoNotExecuteSerdes)
        return true;

    if (DPMan == NULL) {
        DPMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (DPMan == NULL) {
            DoNotExecuteDigital = true;
        }
    }

    if (SPMan == NULL) {
        SPMan = UTL_GetSelfSufficientPropertyManager(SERDES_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SERDES_TASK);
        if (SPMan == NULL) {
            DoNotExecuteSerdes = true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    if (DoNotExecuteDigital == false) {
        // Digital call
        UTL_SS_TASK_STRUCT st(UTL_SS_EXECUTE, storedStateId);
        DPMan->WriteProperty(DIGITAL_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }

    if (DoNotExecuteSerdes == false) {
        // Serdes call
        UTL_SS_TASK_STRUCT st(UTL_SS_EXECUTE, storedStateId);
        SPMan->WriteProperty(UTL_SERDES_PR_SS_TASK, st);
        status &= (bool)st.GetResult();
    }

    return status;
}

// ***************************************************************************** 

bool UTL_SyncReference_ExecPrep(unsigned int syncRefId, int contextId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    UTL_SR_TASK_STRUCT st(UTL_SR_SYNCREF_EXECPREP, syncRefId, contextId);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
    return (bool) st.Result;
}

bool UTL_SyncReference_Execute(unsigned int syncRefId, int contextId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    UTL_SR_TASK_STRUCT st(UTL_SR_SYNCREF_EXECUTE, syncRefId, contextId);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
    return (bool) st.Result;
}

bool UTL_SyncReference_SubmitThread(int threadId, int syncRefId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    UTL_SR_TASK_STRUCT st(UTL_SR_SUBMIT_THREAD, syncRefId, threadId);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
    return (bool) st.Result;
}

bool UTL_SyncReference_UnsubmitThread(int threadId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    UTL_SR_TASK_STRUCT st(UTL_SR_UNSUBMIT_THREAD, -1, threadId);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
    return (bool) st.Result;
}

void UTL_SyncReference_ChangeNotifyResolver(int threadId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }

    if (DisableModelDriverCalls)
        return;

    UTL_SR_TASK_STRUCT st(UTL_SR_CHANGE_THREAD, -1, threadId, 0);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
}

bool UTL_SyncReference_ConnectPattern(int loaderId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    UTL_SR_TASK_STRUCT st(UTL_SR_CONNECT_PAT, -2, loaderId);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
    return (bool) st.Result;
}

void UTL_SyncReference_DisconnectPattern()
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }

    if (DisableModelDriverCalls)
        return;

    UTL_SR_TASK_STRUCT st(UTL_SR_DISCONNECT_PAT);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
}

void UTL_SyncReference_GlobalResolve()
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        }
    }

    if (DisableModelDriverCalls)
        return;

    UTL_SR_TASK_STRUCT st(UTL_SR_GLOBAL_RESOLVE);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
}

bool UTL_SyncReference_LineAllocationReport(unsigned int syncRefId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    UTL_SR_TASK_STRUCT st(UTL_SR_LINE_ALLOC_REPORT, syncRefId, -1);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
    return (bool) st.Result;
}

bool UTL_SyncReference_PatternTriggerReport(const StringS& onStartSubFlowName)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SYNCTABLE);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    UTL_SR_TASK_STRUCT st(UTL_SR_PAT_TRIG_REPORT, onStartSubFlowName);
    PMan->WriteProperty(UTL::SYSTEM_PR_SYNC_MODEL_TASK, st);
    return (bool) st.Result;
}

// ***************************************************************************** 

static bool CachedProgramRunning = false;

void UTL_SetDriversToValidate()
{
    CachedProgramRunning = UTL_PROPERTY_MANAGER::GetProgramRunning();
    UTL_PROPERTY_MANAGER::SetProgramRunning(false);
}

void UTL_SetDriversToExecute()
{
    UTL_PROPERTY_MANAGER::SetProgramRunning(CachedProgramRunning);
}

bool UTL_WFCaptureSave(int pgid, unsigned int objectId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SCOPETOOL);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }
    if (DisableModelDriverCalls)
        return true;

    //utl_IPinML pins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid(pgid));
    PinML pins = UTL_GetPinMLFromPgid(pgid);
    PMan->WriteProperty(DIGITAL_PR_WFCP_SAVE, pins, objectId);
    return true;
}

bool UTL_WFCaptureRestore(unsigned int objectId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SCOPETOOL);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }
    if (DisableModelDriverCalls)
        return true;

    PMan->WriteProperty(DIGITAL_PR_WFCP_RESTORE, objectId);
    return true;
}

bool UTL_WFCaptureExecResponse(int pgid, unsigned int objectId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SCOPETOOL);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }
    if (DisableModelDriverCalls)
        return true;

    //utl_IPinML pins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid(pgid));
    PinML pins = UTL_GetPinMLFromPgid(pgid);
    PMan->WriteProperty(DIGITAL_PR_WFCP_TRI_LEVEL_EXEC, pins, objectId);
    return true;
}

bool UTL_WFCaptureExecScope(int pgid, unsigned int objectId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SCOPETOOL);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }
    if (DisableModelDriverCalls)
        return true;

    //utl_IPinML pins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid(pgid));
    PinML pins = UTL_GetPinMLFromPgid(pgid);
    PMan->WriteProperty(DIGITAL_PR_WFCP_SCOPE_EXEC, pins, objectId);
    return true;
}


bool UTL_WFCalcProgress(int pgid, unsigned int objectId)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SCOPETOOL);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }
    if (DisableModelDriverCalls)
        return true;

    PinML pins = UTL_GetPinMLFromPgid(pgid);
    PMan->WriteProperty(DIGITAL_PR_WFCP_PROGRESS_CALC, pins, objectId);
    return true;
}


// ***************************************************************************** 

void UTL_NotifySyncRefMapping(int patid, int syncrefid, const std::vector<UTL_PatternTrigger>& triggers)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;

    if (PMan == NULL) 
    {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_TRANSLATE);
        if (PMan == NULL) 
        {
            DoNotExecute = true;
            return;
        }
    }
    UTL_PAT_SYNCREF_MAP_TASK_STRUCT st(patid, syncrefid, triggers);
    PMan->WriteProperty(UTL::DIGITAL_PR_MAP_SYNCREFS_TASK, st);
}

// ---------------------------------------------------------------------------

void UTL_SpeedLicenseEvent (int param)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if ( PMan == NULL ) {
        PMan = UTL_GetSelfSufficientPropertyManager (DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        } // if (PMan == NULL)
    } // if ( PMan == NULL )
    if (DisableModelDriverCalls)
        return;
    PMan -> WriteProperty (DIGITAL_PR_DT_SPEED_LIC_CHK, IntS(param));
} // UTL_SpeedLicenseEvent ()

// ---------------------------------------------------------------------------

void UTL_SegmentContextEvent (int event, unsigned int param)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return;                         // previously did not find drivers installed as needed
    if ( PMan == NULL ) {
        PMan = UTL_GetSelfSufficientPropertyManager (DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return;
        } // if (PMan == NULL)
    } // if ( PMan == NULL )
    if (DisableModelDriverCalls)
        return;
    UTLSegmentContextEventStruct evt (event, param);
    PMan -> WriteProperty (DIGITAL_PR_SEGMENT_CONTEXT, evt);
} // UTL_SegmentContextEvent ()

/*
// *****************************************************************************
// Stand Alone call to EPC for translation - get pattern directly and translate

bool UTL_PatternTranslateSA(EVP_ExecutionMode despat_execmode, boolean validate_labels)
{

    EVO_TIPattern *tipat = GetParentObj();
    if (tipat == NULL) return -1;

    TranslationObj* trans = tipat->GetTranslationObj(destpat_execmode, 0);
    if (trans == NULL) return -1;

    PatternLV* destlv = trans->GetDestLV();
    if (destlv == NULL) return -1;
    destlv->SetTranslationStatus(-1);

    if (TranslationType == LV_CompleteTranslation) {
      if ((Pattern_type.GetPatternContent() == EV_CPM_PAT && (ValidateTranslation(destpat_execmode) == FALSE)))
        {
          destlv->SetTranslationState(LV_TranslationDone);                        // unblock calling program
          return -1;
        }
      TranslationStatus = trans->TranslateAll(validate_labels);         // execute the complete translation
    }

    return TranslationStatus;
}

*/

// ---------------------------------------------------------------------------

struct GenericNameToPropertyStruct {
    const char *Name;
    int         PropId;
};

static GenericNameToPropertyStruct GenNameToProperty[] = {
    { DIGITAL_NAME,     DIGITAL_PR_PROGRAM_SECTION }
//     { VI_NAME,          1 },            // need to substitute real property here
//     { TMU_NAME,         2 },            // need to substitute real property here
//     { RF_NAME,          3 },            // need to substitute real property here
//     { CBIT_NAME,        4 },            // need to substitute real property here
//     { CPMU_NAME,        5 },            // need to substitute real property here
//     { DCTEST_NAME,      6 },            // need to substitute real property here
//     { DSP_NAME,         7 },            // need to substitute real property here
//     { SYSTEM_NAME,      8 },            // need to substitute real property here
};

// Array to store unique ProgramManager and their corresponding properties to call
static std::vector<UTL_PROPERTY_MANAGER *> PSPropertyManagers;
static std::vector<int> PSPropertyManagerProperty;

static void InitializePSProperty()
{
    static bool ByHwTypeInitialized = false;
    if (ByHwTypeInitialized == false) {
        // Populate the LookUp table for fast search
        map<std::string,int> PropertyLU;
        for (int ii = 0; ii < (sizeof(GenNameToProperty)/sizeof(GenNameToProperty[0])); ii++) {
            PropertyLU[GenNameToProperty[ii].Name] = GenNameToProperty[ii].PropId;
        }
        // Fill the PSPropertyManagers and PSPropertyManagerProperty vectors
        UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
        int numHWType = drvMgr->GetHardwareTypeNum();
        for (int ii = 0; ii < numHWType; ii++) {
            UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *utl_hw_type = drvMgr->GetHardwareType(ii);
            if ((utl_hw_type != NULL) && (utl_hw_type->driver != NULL)) {
                int hw_type = utl_hw_type->hardware_type_id;
                UTL_PROPERTY_MANAGER *PMan = drvMgr->GetPropertyManager(utl_hw_type->driver->GetGenericName());
                if (PMan != NULL) {
                    map<std::string,int>::const_iterator PLUIter = PropertyLU.find(utl_hw_type->driver->GetGenericName());
                    if (PLUIter != PropertyLU.end()) {
                        std::vector<UTL_PROPERTY_MANAGER *>::const_iterator PSPMIter (std::find(PSPropertyManagers.begin(), PSPropertyManagers.end(), PMan));
                        if (PSPMIter == PSPropertyManagers.end()) {
                            PSPropertyManagers.push_back(PMan);
                            PSPropertyManagerProperty.push_back(PLUIter->second);
                        }
                    }
                }
            }
        }
        ByHwTypeInitialized = true;
    } // if (ByHwTypeInitialized == false)
} // InitializePSProperty()

// ---------------------------------------------------------------------------

static bool UTL_ProgramSectionPropertyEventInternal(int event, int newContext, int runtimeExecute)
{
    // Make sure the PSPropertyManagers is filled and ready to use
    InitializePSProperty();

    // Send event to all the physical drivers which are installed
    int maxPM = PSPropertyManagers.size();
    UTLProgramSectionEventStruct evt(event, newContext, runtimeExecute);
    for (int ii = 0; ii < maxPM; ii++) {
        UTL_PROPERTY_MANAGER *PMan = PSPropertyManagers[ii];
        if (PMan != NULL) {
            PMan -> WriteProperty(PSPropertyManagerProperty[ii], evt);
        }
    }
    return evt.Status;
} // UTL_ProgramSectionPropertyEventInternal()

bool UTL_ProgramSectionPropertyEvent(int event, int newContext, int runtimeExecute)
{
    // stack to keep track of the current context
    static std::map<int, std::stack<int> > perSectionContextStack;

    bool rval = true;

    if (DisableModelDriverCalls)
        return false;

    std::stack<int> &contextStack = perSectionContextStack[UTLRuntimeSupport::GetActiveSection()];
    //
    // Set context event, release any previous context and save this new context on the stack
    if (event == UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT)
    {
        // if we have a currently active context, release it.
        if (!contextStack.empty())
            UTL_ProgramSectionPropertyEventInternal(UTL_PROGRAM_SECTION_RELEASE_CONTEXT_EVENT, contextStack.top(), false);

        // save the new context on the stack
        contextStack.push(newContext);
    }
    //
    // Make the requested model interface call
    rval = UTL_ProgramSectionPropertyEventInternal(event, newContext, runtimeExecute);
    //
    // Release event, pop current context off the stack and if there is another context on the stack then
    // set it as the current context.
    if (event == UTL_PROGRAM_SECTION_RELEASE_CONTEXT_EVENT)
    {
        contextStack.pop();
        if (!contextStack.empty())
            UTL_ProgramSectionPropertyEventInternal(UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT, contextStack.top(), false);
    }
    return rval;
} // UTL_ProgramSectionPropertyEvent()

// ***************************************************************************** 

#include "map"
#include "UDSDiagSupportConstants.h"
#include "UTLDCVDispatch.h"   //for UTL_DCV_DISPATCH::GetInstance()

namespace {

struct UTL_GenDriverPropIds {
    const char *GenericName;
    int PropertyID;
};

UTL_GenDriverPropIds utl_3rdPartyDiagPropIDs[] = {		
// As new PropertyIDs are added, they need to added to this table
    { CBIT_NAME		, CBIT_PR_DCV_DISPATCH },
    { DIGITAL_NAME	, DIGITAL_PR_DCV_DISPATCH },
    { DSP_NAME		, UTL_DSP_PR_DCV_DISPATCH },
    { RF_NAME		, UTL_RF_PR_DCV_DISPATCH },
    { SERDES_NAME	, UTL_SERDES_PR_DCV_DISPATCH },
    { TMU_NAME		, TMU_PR_DCV_DISPATCH },
    { VI_NAME		, VI_PR_DCV_DISPATCH },
    { DMM_NAME		, DMM_PR_DCV_DISPATCH },
};

}  // namespace

int UTL_Execute3rdPartyDiag(int action, const char *lib_name, const char *task_name, const char *hw_type_name, const utl_IPinML& ipins)
{
	if (!hw_type_name || !task_name) {
		UTL_ReportError(UTL_ERR_INTERNAL,
			"UTL_Execute3rdPartyDiag:  task name and hardware type name cannot be null",
			NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return UDS::DIAGSTATUS_NO_STATUS;
	}

	static std::map<std::string, int> PropIdLookup;
	if (PropIdLookup.size() == 0)					// turn utl_3rdPartyDiagPropIDs array into a std::map
		for (int zz = 0; zz < sizeof(utl_3rdPartyDiagPropIDs)/sizeof(utl_3rdPartyDiagPropIDs[0]); zz++)
		PropIdLookup[utl_3rdPartyDiagPropIDs[zz].GenericName] = utl_3rdPartyDiagPropIDs[zz].PropertyID;

	UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
	UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();

	// Find an installed HwType, which matches one of the comma-separated hw_type_name's,
	// by looping through the hw type names to find one with a registered physical driver.
	// Assumes the same drivers are used for all hw types in the comma-separated list

		std::vector<UTL_DRIVER *> drivers;
	int numDrivers(0);
	char type_names[256];
	strncpy(type_names, hw_type_name, sizeof(type_names));
	type_names[255] = '\0'; // truncates list if it is too long
	char *savePtr;
	char *this_type_name;
	char *matching_hwtype_name = 0;
	for (this_type_name = strtok_r(type_names, ", ", &savePtr);
		this_type_name && !numDrivers;
		this_type_name = strtok_r(NULL, ", ", &savePtr))
	{
		// first lookup the hw_type ID from the ResouceManager
		int hw_type = RM->GetHardwareType(this_type_name);
		if (hw_type == UTL_INVALID_HARDWARE_TYPE) {
			continue;
		}
		// Get a list of physical drivers associated to this hw_type ID
		numDrivers = utl_FindPhyDrivers(hw_type, drivers);
		matching_hwtype_name = this_type_name;
	}

	if (!numDrivers) {
		std::string buff = "UTL_Execute3rdPartyDiag:  no physical driver found for hardware type "
			+ std::string(hw_type_name);
		UTL_ReportError(UTL_ERR_INTERNAL, buff.c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return UDS::DIAGSTATUS_NO_STATUS;
	}

	UTLDCVDispatchStruct dcv_struct(UTL_DISPATCH_ACTION(action), lib_name, task_name, matching_hwtype_name);
	dcv_struct.Result = UDS::DIAGSTATUS_NO_STATUS;      // always initialize the status

	for (int ii = 0; ii < numDrivers; ii++)
	{
		const char *generic_name = drivers[ii] -> GetGenericName();
		if (!generic_name || !*generic_name) {
			continue;
		}

			UTL_PROPERTY_MANAGER *PM = drivers[ii] -> GetPropertyManager();
		if (!PM) {
			continue;
		}

			std::map<std::string, int>::iterator it1 = PropIdLookup.find(generic_name);
		if (it1 == PropIdLookup.end()) {
			continue; // PropertyID has not been registered
		}

		// Since the pin list is unfiltered here, the following tells the
		// property manager which physical driver is the "current" driver
		// for subsequent read/write property calls.
        UTL_PROPERTY_MANAGER::StuffContext stuffer(PM, drivers[ii]);
		// PM is a property manager (there exists one per generic driver)
		// identified from the hw_type_string received.  If a property with
		// corresponding dispatcher property id (from
		// utl_3rdPartyDiagPropIDs[] above)) is registered, then we have a
		// custom dispatcher defined in this physical driver, and must use
		// it.
				if(PM->GetPropertyInstance(it1 -> second)) {
					PM -> ReadProperty(it1 -> second, ipins, dcv_struct); // Call custom dispatcher
			if (dcv_struct.Result != UDS::DIAGSTATUS_NO_STATUS) {
				return dcv_struct.Result;			// take the first valid status
			}
		}
	}  // for ii

	if(numDrivers > 0) {
			// 3rd party physical drivers have no customized dispatcher registered or none of them processed
		// the task (returned UDS::DIAGSTATUS_NO_STATUS). Call internal standard dispatcher.
		dcv_struct.Result = UTL_DCV_DISPATCH::GetInstance()->Dispatch(ipins, UTL_DISPATCH_ACTION(action), lib_name, task_name, matching_hwtype_name );
		return dcv_struct.Result;
	}

	std::string buff = "UTL_Execute3rdPartyDiag:  no dispatcher found for hardware type: "
		+ std::string(hw_type_name);
	UTL_ReportError(UTL_ERR_INTERNAL, buff.c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);

	return UDS::DIAGSTATUS_NO_STATUS;
}

// ---------------------------------------------------------------------------
// Concurrent Test methods
// ---------------------------------------------------------------------------

void UTL_CTestValidationContext(const bool isValidationContext, const int CTestId, const char *cTestName, const int sectionCount, const std::vector<const char *> &sectionNames)
{
    if (isValidationContext == true) {
        // Call to update the cache for properties with UTL_PROPERTY_WITH_CONCURRENT_CACHE
        UTL_PROPERTY::InitConcurrentCache ();
    }
    else {
        // Reset the ActiveSection in UTL_PROPERTY
        UTL_PROPERTY::SetSectionNum (-1);
    }
    // Call the UTL PinSupport for doing DynamicPin validation
    UTL_CTestDynamicPinValidationContext(isValidationContext, CTestId, cTestName, sectionCount, sectionNames);
}

bool UTL_CTestStartOfTestGroup(const char *testGroupName, int pgid)
{
    return (UTL_CTestDynamicPinStartOfTestGroup(testGroupName, pgid));
}

void UTL_CTestEndOfTestGroup()
{
    UTL_CTestDynamicPinEndOfTestGroup();
}

void UTL_CTestSetActiveSection(int activeSectionIndex)
{
    // Set the ActiveSection in UTL_PROPERTY
    UTL_PROPERTY::SetSectionNum (activeSectionIndex);
    // Set the ActiveSection in the UTL PinSupport for doing DynamicPin validation
    UTL_CTestDynamicPinSetActiveSection(activeSectionIndex);
}

bool UTL_CTestValidatePins(int pgid, std::string debugInfo, bool suppress_error)
{
    return UTL_CTestDynamicPinValidatePins(pgid, debugInfo, suppress_error);
}
bool UTL_CTestValidatePins(UTL::PinML Pins, std::string debugInfo, bool suppress_error)
{
    return UTL_CTestDynamicPinValidatePins(Pins, debugInfo, suppress_error);
}

bool UTL_CTestIsPinInContext(int pgid)
{
    return UTL_CTestDynamicPinIsPinInContext(pgid);
}

// ---------------------------------------------------------------------------

const char *UTL_GetSerdesPinSyncWord(int pgid) {
    EV_Pgid Pgid(pgid);
    if(!Pgid.Valid()) {
	return NULL;
    }
    EVO_PinType *PT = Pgid.GetEVO_PinType();
    if(!PT) {
	return NULL;
    }
    const char*sword = PT->GetSyncWordString();
    if (sword && strcmp(sword, EXPR_K285_ID_STRING) == 0) {
	return EXPR_K285_STRING;
    }
    return sword;
}
// AliasMap driver events
bool UTL_AliasGroupAvailabilityCheck(int amId, int grpIdx, std::string &grpAvailStr)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    UTL_ALIAS_MAP_STRUCT st(amId, grpIdx, grpAvailStr);
    PMan->WriteProperty(DIGITAL_PR_AM_AVAIL_CHK, st);
    return (st.Result);
}

// ---------------------------------------------------------------------------

// Enable/Disable Capture First Fail Cycle at runtime.  Currently called by PlotTool runtime support.
void UTL_SetCaptFirstFailCycle(bool flag)
{
    UTLBurstExecSupport::SetCaptFirstFailCycle(flag);
}

// ---------------------------------------------------------------------------

UTL_LoadBoardStruct UTL_ReadLoadBoardInfo()
{
    UTL_LoadBoardStruct boardInfo;

    static UTL_PROPERTY_MANAGER *SystemPMan = UTL_GetSelfSufficientPropertyManager(SYSTEM_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_PINGROUP);
    if (SystemPMan == NULL)
        return boardInfo;

	BoolS dutBoardPresent(false);
	SystemPMan->GetProperty(UTL::SYSTEM_PR_DB_PRESENT, dutBoardPresent);
    if(dutBoardPresent) {
        const UTL::DUTBoardIDPromS IDProm(UTL::DUT_BOARD_IDPROM::DUT_BOARD_MAIN);
        SystemPMan->WriteProperty(UTL::SYSTEM_PR_DB_IDPROM, IDProm);

        UnsignedS Prefix;     // 3-digit part number prefix
        UnsignedS PartNumber; // 4-digit part number
        UnsignedS Variation;  // the board variation
        StringS Revision;     // the board revision
        StringS SerialNumber; // the board serial number
        StringS Date;         // the date the board EEPROM was last programmed

        SystemPMan->GetProperty(UTL::SYSTEM_PR_DB_PREFIX, Prefix);
        SystemPMan->GetProperty(UTL::SYSTEM_PR_DB_PART_NUMBER, PartNumber);
        SystemPMan->GetProperty(UTL::SYSTEM_PR_DB_VARIATION, Variation);
        SystemPMan->GetProperty(UTL::SYSTEM_PR_DB_REVISION, Revision);
        SystemPMan->GetProperty(UTL::SYSTEM_PR_DB_SERIAL_NUMBER, SerialNumber);
        SystemPMan->GetProperty(UTL::SYSTEM_PR_DB_DATE, Date);

        boardInfo.Prefix       = Prefix;
        boardInfo.PartNumber   = PartNumber;
        boardInfo.Variation    = Variation;
        boardInfo.Revision     = Revision;
        boardInfo.SerialNumber = SerialNumber;
        boardInfo.Date         = Date;
    }
    return boardInfo;
}

// ---------------------------------------------------------------------------

// Support function for obtaining partner pins supplied by the physical driver
bool UTL_GetMuxPartnerPins(PinM pin, UTL::SITE site, std::vector<PinM>& partnerPinsVector, PinM& masterPin)
{
    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SCOPETOOL);
        if (PMan == NULL) {
	    DoNotExecute= true;
            return true;
        }
    }
    
    UTL_MUX_PIN_GROUP_STRUCT MuxPinGroupStruct;
    MuxPinGroupStruct.site = site;
    PMan->GetProperty(DIGITAL_PR_MUX_PIN_GROUP, pin, MuxPinGroupStruct);
    masterPin = MuxPinGroupStruct.masterPin;
    partnerPinsVector = MuxPinGroupStruct.partnerPinsVector;
    return true;    
}

// ---------------------------------------------------------------------------
bool UTL_ValidateTestPins(const UTL::PinML &pins)
{
    int numDigDrivers;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    if (drvMgr != NULL) {
        int numHWType = drvMgr->GetHardwareTypeNum();
        for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
            PinType pt = (UTL_GetPinMFromPgid((*pinItr).GetPgid())).GetPinType();
            if (pt.GetBasicType() == PINTYPE_NULL_PIN)
                continue;
            numDigDrivers = 0;
            int hw_type = pinItr->GetHardwareType();
            if (hw_type == UTL_INVALID_HARDWARE_TYPE)
                continue;
            for ( int ii = 0; ii < numHWType; ii++) {
                UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *utl_hw_type = drvMgr->GetHardwareType(ii);
                UTL_DRIVER *drv = utl_hw_type->driver;
                if ((utl_hw_type != NULL) && (drv != NULL) && (utl_hw_type -> hardware_type_id == hw_type)) {
                    UTL_DRIVER_TYPE dr_type = drv -> GetDriverType();
                    if ((dr_type == UTL_DRIVER_TYPE_PHYSICAL) || (dr_type == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)) {
                        const char *drv_gen = drv -> GetGenericName();
                        if ((drv_gen != NULL) && (strcmp(drv_gen, DIGITAL_NAME) == 0))
                            numDigDrivers++;
                    }
                }
            }
            if (!numDigDrivers) {
                ostringstream warningMessage;
                warningMessage << "Pin " << (*pinItr).GetPinName() << " is not a valid TestPin. This pin doesn't support pattern functionality.";
                UTL_ReportError(UTL_ERR_INVALID_PIN, warningMessage.str().c_str());
                return false;
            }
        }
        return true;
    }
    return false;
}
// ---------------------------------------------------------------------------

// Return the virtual test flag from the driver manager
bool UTL_IsVirtualTestActive()
{
    return UTL_DRIVER_MANAGER::isVirtualTestActive();
}

// ---------------------------------------------------------------------------

void DisplayDeviceSetup (const char* func, const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData)
{
    std::cout << "DisplayDeviceSetup( called from " << func << " )" << std::endl;
    std::cout << "    UniqueID: " << setupData.UniqueID
              << ", Action: " << (int)(setupData.Action)
              << ", GlobalTransactionCount: " << setupData.GlobalTransactionCount
              << ", setupData.Tasks.size(): " << setupData.Tasks.size()
              << ", ActiveSites: " << ActiveSites
              << std::endl;
    int numTasks = setupData.Tasks.size();
    for (int taskIndex = 0; taskIndex < numTasks; ++taskIndex) {
        const UTL_DeviceSetupTask& task(setupData.Tasks[taskIndex]);
        std::cout << "    [" << taskIndex << "]: "
                  << "TaskEnum: " << (int)(task.TaskEnum)
                  << ", Pins: " << task.Pins
                  << ", Value: " << task.Value
                  << ", RtvFlag: " << task.RtvFlag
                  << ", TransactionCount: " << task.TransactionCount
                  << ", CxtInfo: " << task.CxtInfo
                  << std::endl;
        std::cout << "         Value attributes - GetType(): " << task.Value.GetType()
                  << ", GetConfig(): " << task.Value.GetConfig()
                  << ", GetDataConfig(): " << task.Value.GetDataConfig()
                  << std::endl;
    }
}

// ---------------------------------------------------------------------------

// DeviceSetup pin levels driver function for resolver/executive.
bool UTL_DeviceSetup_PinLevels(const UTL::PinML& pins,
                               const UTL_DeviceSetupStruct& setupData)
{
    Profiler pf("DeviceSetup_PinLevels_Task");

    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    static bool disableDigitalLevelsDeviceSetup = (getenv("DISABLE_DIGITAL_LEVELS_DEVICESETUP") != NULL);
    static bool enableDeviceSetupDisplay = (getenv("ENABLE_DEVICESETUP_DISPLAY") != NULL);
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    if (enableDeviceSetupDisplay) {
        DisplayDeviceSetup(__FUNCTION__, pins, setupData);
    }

    if (!disableDigitalLevelsDeviceSetup) {
        if (setupData.Action == UTL_DeviceSetupTaskAction::CLEAR) { // Call only to drivers which support the pins/property
            UTL_PIN2DRIVER_LIST drivers;
            GetDriverList_WO_CheckDriverPinCache(PMan, DIGITAL_PR_DEVICE_SETUP, pins, drivers);
            PMan->WritePropertyPerDriverList(DIGITAL_PR_DEVICE_SETUP, pins, setupData, drivers);
        }
        else {
            PMan->WriteProperty(DIGITAL_PR_DEVICE_SETUP, pins, setupData);
        }
    }
    else {
        std::cout << "UTL_DeviceSetup_PinLevels() - Disabled call to physical driver." << std::endl;
    }
    return true;
}

// ---------------------------------------------------------------------------

// DeviceSetup pin modes driver function for resolver/executive.
bool UTL_DeviceSetup_PinModes(const UTL::PinML& pins,
                              const UTL_DeviceSetupStruct& setupData)
{
    Profiler pf("DeviceSetup_PinModes_Task");

    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    static bool disableDigitalPinModesDeviceSetup = (getenv("DISABLE_DIGITAL_PINMODES_DEVICESETUP") != NULL);
    static bool enableDeviceSetupDisplay = (getenv("ENABLE_DEVICESETUP_DISPLAY") != NULL);
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    if (enableDeviceSetupDisplay) {
        DisplayDeviceSetup(__FUNCTION__, pins, setupData);
    }

    if (!disableDigitalPinModesDeviceSetup) {
        if (setupData.Action == UTL_DeviceSetupTaskAction::CLEAR) { // Call only to drivers which support the pins/property
            UTL_PIN2DRIVER_LIST drivers;
            GetDriverList_WO_CheckDriverPinCache(PMan, DIGITAL_PR_DEVICE_SETUP, pins, drivers);
            PMan->WritePropertyPerDriverList(DIGITAL_PR_DEVICE_SETUP, pins, setupData, drivers);
        }
        else {
            PMan->WriteProperty(DIGITAL_PR_DEVICE_SETUP, pins, setupData);
        }
    }
    else {
        std::cout << "UTL_DeviceSetup_PinModes() - Disabled call to physical driver." << std::endl;
    }
    return true;
}

// ---------------------------------------------------------------------------

static bool DeviceSetup_Pattern_Exec(const UTL_DeviceSetupStruct& setupData, UTL_PROPERTY_MANAGER* PMan)
{
    for (auto it = setupData.Tasks.begin(); it != setupData.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& setupTask = *it;
        const BasicVar& bVar = setupTask.Value;
        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            SV_TYPE the_type = bVar.GetType();
            SV_CONFIG the_config = bVar.GetConfig();

            if ((the_type != SV_STRING) || (the_config != SV_SCALAR_S)) {
                std::ostringstream stm;
                stm << "DeviceSetup: Invalid unison variable type detected. Expected Type: SV_STRING, Config: SC_SCALAR_S for Task:" << setupTask.CxtInfo << "\n"
                    << "Value Type: " <<  the_type << "\n"
                    << "Value Config: " <<  the_config << "\n";
                UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
                                stm.str().c_str(),
                                UTL_VOID,
                                NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }

        const StringS& PatternSValue(static_cast<const StringS &>(bVar));

        switch (setupTask.TaskEnum) {
            case UTL_DeviceSetupTaskEnum::ExecutePattern:
            {
                unsigned int burstId = UTLBurstExecSupport::CalculateBurst(PatternSValue, "DeviceSetup::ExecutePattern()", UTL_BURST_EXEC, false);
                if (burstId != UTLBaseWrapper::InvalidID) {
                    PMan->WriteProperty(DIGITAL_PR_PB_PAT_START, IntS(burstId));
                }
                break;
            }
            case UTL_DeviceSetupTaskEnum::KeepAlivePattern:
            {
                if (PatternSValue.Length() != 0) {
                    UTLBurstExecSupport::SetActiveKAP(Pattern(PatternSValue));
                }
                else {
                    UTLBurstExecSupport::SetActiveKAP(Pattern());
                }
                break;
            }
            case UTL_DeviceSetupTaskEnum::HaltPattern:
            {
                PMan->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_ABORT));
            }
            break;

            default:
                std::ostringstream stm;
                stm << "UTL_DeviceSetup_Pattern: Invalid DeviceSetup task detected in \'" << setupTask.CxtInfo << "\'." << std::endl;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), UTL_VOID, NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskEnum>>(setupTask.TaskEnum), __FILE__, __LINE__);
                return false;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------
// DeviceSetup pattern driver function for resolver/executive.
bool UTL_DeviceSetup_Pattern(const UTL::PinML& pins,
                             const UTL_DeviceSetupStruct& setupData)
{
    Profiler pf("DeviceSetup_Pattern_Task");

    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    static bool disableDigitalPatternDeviceSetup = (getenv("DISABLE_DIGITAL_PATTERN_DEVICESETUP") != NULL);
    static bool enableDeviceSetupDisplay = (getenv("ENABLE_DEVICESETUP_DISPLAY") != NULL);
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (enableDeviceSetupDisplay) {
        DisplayDeviceSetup(__FUNCTION__, pins, setupData);
    }

    if (!disableDigitalPatternDeviceSetup) {
        switch (setupData.Action) {
            case UTL_DeviceSetupTaskAction::PREP:
                break;
            case UTL_DeviceSetupTaskAction::EXECUTE:
                DeviceSetup_Pattern_Exec(setupData, PMan);
                break;
            case UTL_DeviceSetupTaskAction::CLEAR:
                break;
            default:
                std::ostringstream stm;
                stm << "UTL_DeviceSetup_Pattern: Invalid DeviceSetup task action detected." << std::endl
                    << "Supported Action are: Prep, Exec, Clear and Dump.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskAction>>(setupData.Action), __FILE__, __LINE__);
                return false;
                break;
        }
    }
    else {
        std::cout << "UTL_DeviceSetup_Pattern() - Disabled call to physical driver." << std::endl;
    }

    return true;
}

// ---------------------------------------------------------------------------

// DeviceSetup force voltage driver function for resolver/executive.
bool UTL_DeviceSetup_ForceV(const UTL::PinML& pins,
                            const UTL_DeviceSetupStruct& setupData)
{
    Profiler pf("DeviceSetup_VI_Task");

    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    static bool disableVIForceVDeviceSetup = (getenv("DISABLE_VI_FORCEV_DEVICESETUP") != NULL);
    static bool enableDeviceSetupDisplay = (getenv("ENABLE_DEVICESETUP_DISPLAY") != NULL);
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(VI_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    if (enableDeviceSetupDisplay) {
        DisplayDeviceSetup(__FUNCTION__, pins, setupData);
    }

    if (!disableVIForceVDeviceSetup) {
        if (setupData.Action == UTL_DeviceSetupTaskAction::CLEAR) { // Call only to drivers which support the pins/property
            UTL_PIN2DRIVER_LIST drivers;
            GetDriverList_WO_CheckDriverPinCache(PMan, VI_PR_DEVICE_SETUP, pins, drivers);
            PMan->WritePropertyPerDriverList(VI_PR_DEVICE_SETUP, pins, setupData, drivers);
        }
        else {
            PMan->WriteProperty(VI_PR_DEVICE_SETUP, pins, setupData);
        }
    }
    else {
        std::cout << "UTL_DeviceSetup_ForceV() - Disabled call to physical driver." << std::endl;
    }
    return true;
}

// ---------------------------------------------------------------------------

// DeviceSetup control bit driver function for resolver/executive.
bool UTL_DeviceSetup_CBit(const UTL::PinML& pins,
                          const UTL_DeviceSetupStruct& setupData)
{
    Profiler pf("DeviceSetup_CBit_Task");

    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    static bool disableCBitDeviceSetup = (getenv("DISABLE_CBIT_DEVICESETUP") != NULL);
    static bool enableDeviceSetupDisplay = (getenv("ENABLE_DEVICESETUP_DISPLAY") != NULL);
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(CBIT_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    if (enableDeviceSetupDisplay) {
        DisplayDeviceSetup(__FUNCTION__, pins, setupData);
    }

    if (!disableCBitDeviceSetup) {
        if (setupData.Action == UTL_DeviceSetupTaskAction::CLEAR) { // Call only to drivers which support the pins/property
            UTL_PIN2DRIVER_LIST drivers;
            GetDriverList_WO_CheckDriverPinCache(PMan, CBIT_PR_DEVICE_SETUP, pins, drivers);
            PMan->WritePropertyPerDriverList(CBIT_PR_DEVICE_SETUP, pins, setupData, drivers);
        }
        else {
            PMan->WriteProperty(CBIT_PR_DEVICE_SETUP, pins, setupData);
        }
    }
    else {
        std::cout << "UTL_DeviceSetup_CBit() - Disabled call to physical driver." << std::endl;
    }
    return true;
}

// ---------------------------------------------------------------------------

// DeviceSetup delay driver function for resolver/executive.
static bool DeviceSetup_Delay_Exec(const UTL_DeviceSetupStruct& setupData, UTL_DELAY_MANAGER *delayMgr)
{
    for (auto it = setupData.Tasks.begin(); it != setupData.Tasks.end(); ++it) {
        const UTL_DeviceSetupTask& setupTask = *it;
        const BasicVar& bVar = setupTask.Value;
        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            SV_TYPE the_type = bVar.GetType();
            SV_CONFIG the_config = bVar.GetConfig();

            if ((the_type != SV_FLOAT) || (the_config != SV_SCALAR_S)) {
                std::ostringstream stm;
                stm << "UTL_DeviceSetup_Delay: Invalid unison variable type detected. Expected Type: SV_FLOAT, Config: SC_SCALAR_S for Task:" << setupTask.CxtInfo << "\n"
                    << "Value Type: " <<  the_type << "\n"
                    << "Value Config: " <<  the_config << "\n";
                UTL_ReportError(UTL_ERR_TYPE_MISMATCH,
                                stm.str().c_str(),
                                UTL_VOID,
                                NO_SITES, bVar, __FILE__, __LINE__);
                return false;
            }
        }

        switch (setupTask.TaskEnum) {
            case UTL_DeviceSetupTaskEnum::Delay:
            {
                const double delay((static_cast<const FloatS &>(bVar)).GetScalarValue());
                if ((delay >= 0.0) && (delayMgr != NULL)) {
                    delayMgr->Wait(delay);
                }
                else {
                    std::ostringstream stm;
                    stm << "UTL_DeviceSetup_Delay: Negative delay value detected in \'" << setupTask.CxtInfo << "\'." << std::endl;
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str(), UTL_VOID, NO_SITES, "Delay value", bVar,  __FILE__, __LINE__ );
                    return false;
                }
                break;
            }
            default:
                std::ostringstream stm;
                stm << "UTL_DeviceSetup_Delay: Invalid DeviceSetup task detected in \'" << setupTask.CxtInfo << "\'." << std::endl;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), UTL_VOID, NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskEnum>>(setupTask.TaskEnum), __FILE__, __LINE__);
                return false;
        }
    }
    return true;
}

bool UTL_DeviceSetup_Delay(const UTL::PinML& pins,
                           const UTL_DeviceSetupStruct& setupData)
{
    Profiler pf("DeviceSetup_Delay_Task");
    ProfilerDisableContext DisableProfilers;

    static bool disableDelayDeviceSetup = (getenv("DISABLE_DELAY_DEVICESETUP") != NULL);
    static bool enableDeviceSetupDisplay = (getenv("ENABLE_DEVICESETUP_DISPLAY") != NULL);
    static UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

    if (enableDeviceSetupDisplay) {
        DisplayDeviceSetup(__FUNCTION__, pins, setupData);
    }

    if (!disableDelayDeviceSetup) {
        switch (setupData.Action) {
            case UTL_DeviceSetupTaskAction::PREP:
                break;
            case UTL_DeviceSetupTaskAction::EXECUTE:
                DeviceSetup_Delay_Exec(setupData, delayMgr);
                break;
            case UTL_DeviceSetupTaskAction::CLEAR:
                break;
            default:
                std::ostringstream stm;
                stm << "UTL_DeviceSetup_Delay: Invalid DeviceSetup task action detected." << std::endl
                    << "Supported Action are: Prep, Exec, Clear and Dump.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), NO_SITES, static_cast<EnumS<UTL_DeviceSetupTaskAction>>(setupData.Action), __FILE__, __LINE__);
                return false;
                break;
        }
    }
    return true;
}

bool UTL_DeviceSetup_FunctionCall(const UTL::PinML& pins,
                                  const UTL_DeviceSetupStruct& setupData)
{
    Profiler pf("DeviceSetup_FunctionCall_Task");

    static bool disableFunctionCallDeviceSetup = (getenv("DISABLE_FUNCTION_CALL_DEVICESETUP") != NULL);
    static bool enableDeviceSetupDisplay = (getenv("ENABLE_DEVICESETUP_DISPLAY") != NULL);

    if (enableDeviceSetupDisplay) {
        DisplayDeviceSetup(__FUNCTION__, pins, setupData);
    }

    if (!disableFunctionCallDeviceSetup) {
        if (setupData.Action == UTL_DeviceSetupTaskAction::EXECUTE) {
            const std::vector<UTL_DeviceSetupTask> &tasks = setupData.Tasks;
            for (auto &row : tasks) {
                const Object &objectVar = static_cast<const Object&>(row.Value.GetObjectS());
                FunctionCall &functionCall = const_cast<FunctionCall&>(static_cast<const FunctionCall&>(objectVar));
                if (functionCall.Valid()) {
                    functionCall.Execute();
                }
            }
        }
    }

    return true;
}

// ---------------------------------------------------------------------------

// DeviceSetup Connect function for resolver/executive.
bool UTL_DeviceSetup_Connect(const UTL::PinML& pins,
                             const UTL_DeviceSetupStruct& setupData)
{
    Profiler pf("DeviceSetup_Connect_Task");

    static bool DoNotExecute = false;
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    static bool disableConnectDeviceSetup = (getenv("DISABLE_CONNECT_DEVICESETUP") != NULL);
    static bool enableDeviceSetupDisplay = (getenv("ENABLE_DEVICESETUP_DISPLAY") != NULL);
    if (DoNotExecute)
        return true;

    if (PMan == NULL) {
        PMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
        if (PMan == NULL) {
            DoNotExecute = true;
            return true;
        }
    }

    if (DisableModelDriverCalls)
        return true;

    if (enableDeviceSetupDisplay) {
        DisplayDeviceSetup(__FUNCTION__, pins, setupData);
    }

    if (!disableConnectDeviceSetup) {
        if (setupData.Action == UTL_DeviceSetupTaskAction::CLEAR) { // Call only to drivers which support the pins/property
            UTL_PIN2DRIVER_LIST drivers;
            GetDriverList_WO_CheckDriverPinCache(PMan, DIGITAL_PR_DEVICE_SETUP, pins, drivers);
            PMan->WritePropertyPerDriverList(DIGITAL_PR_DEVICE_SETUP, pins, setupData, drivers);
        }
        else {
            PMan->WriteProperty(DIGITAL_PR_DEVICE_SETUP, pins, setupData);
        }
    }
    else {
        std::cout << "UTL_DeviceSetup_Connect() - Disabled call to physical driver." << std::endl;
    }
    return true;
}

// ---------------------------------------------------------------------------

#include "UTL_TracerExtensions.h"

// Used by SureTest to identify scope where IDriver calls should not be allowed
__thread bool UTL_Tracer::ProtectSureTestAPI = false;

// Simple safe context to set/clear the ProtectSureTestAPI variable in case of exceptions.
UTL_ProtectSureTestAPIContext::UTL_ProtectSureTestAPIContext()
{
    UTL_Tracer::ProtectSureTestAPI = true;
}

UTL_ProtectSureTestAPIContext::~UTL_ProtectSureTestAPIContext()
{
    UTL_Tracer::ProtectSureTestAPI = false;
}

void UTL_ProduceProtectSureTestAPIError()
{
    UTL_ReportError( UTL_ERR_INVALID_CONTEXT,
                     "Access to tester hardware not permitted from a SureTest Results function.",
                     NULL, __FILE__, __LINE__ );
}

// ---------------------------------------------------------------------------

// Used by Instance to identify when in Serial execution so IDriver calls should (not) be allowed

static bool isWithinInstanceBlock = false;

void UTL_SetWithinInstanceBlock(const std::string& label, const bool isWithinBlock)
{
    if (isWithinInstanceBlock && isWithinBlock)
    {
        stringstream ss;
        ss << "Instance already in some form of Serialization or SingleExecution at label '";
        ss << label << "'. An EndSerialization or EndSingleExecution function ";
        ss << "is required before reentering Serialization or SingleExecution ";
        UTL_ReportError(UTL_ERR_INTERNAL, ss.str().c_str());
    }
    else {
        isWithinInstanceBlock = isWithinBlock;
    }
}

bool UTL_GetWithinInstanceBlock()
{
    return isWithinInstanceBlock;
}

// Use to track whether the instance has access to the resource type
// enum class OwnershipResource {
//     GPIB,
//     SDUPower,
//     DUTBus
// };

static std::set<OwnershipResource> ownedResources;

void UTL_SetOwnershipContext(std::set<OwnershipResource> const & resources)
{
    ownedResources = resources;
}

void UTL_ResetOwnershipContext(std::set<OwnershipResource> const & resources)
{
    for (auto resource : resources)
        ownedResources.erase(resource);
}

// ---------------------------------------------------------------------------

bool UTL_HaveOwnership(OwnershipResource resource)
{
    return (ownedResources.count(resource) != 0);
}

bool UTL_ValidateInstanceContext(OwnershipResource resource)
{
    return (!tr_sp->isInstancedExecution() || (ownedResources.count(resource) != 0 || isWithinInstanceBlock));
}

static const char *GetOwnershipResourceName(OwnershipResource resource)
{
    switch(resource) {
        case OwnershipResource::GPIB:               return "GPIB";
        case OwnershipResource::SDUPower:           return "SDUPower";
        case OwnershipResource::DUTBus:             return "DUTBus";
        case OwnershipResource::DMM:                return "DMM";
        case OwnershipResource::EEPROM:             return "EEPROM";
        case OwnershipResource::AnalogCalBus:       return "AnalogCalBus";
        case OwnershipResource::_MoonAlignment:     return "Internal-MA";
        case OwnershipResource::_UpdateMasterClock: return "Internal-UC";
        case OwnershipResource::_GxTraining:        return "Internal-GT";
    }
    return "Internal";
}

void UTL_GenInstanceContextError(const std::string& api, OwnershipResource resource)
{
    std::ostringstream ostr;
    ostr << "In test programs using Instancing, the API \"" << api << "\" can only be used within an OwnershipContext of the " << GetOwnershipResourceName(resource) << ", a SingleExecution context, or a Serialization loop." << std::endl;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ostr.str().c_str(),NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

// ---------------------------------------------------------------------------

using namespace LTXC;
using Core::CalData;
namespace {
    // Create a new element, and use recursive XML tree traversal to place it at
    // the bottom of the sub-tree specified by the token-list of names.
    class CreateElement {
    public:
        CreateElement(Core::CalData::Element &node, char const *const nodeName, CalData::Element::ElemType nodeType) :
            nodeType(nodeType), nodeName(nodeName), element(0) {
            Cosmos::Token token(nodeName);
            growNode(node, token);
        }
        virtual ~CreateElement() {}

    private:
        Core::CalData::Element::ElemType nodeType;
        char const *const nodeName;
        Core::CalData::ElementPtr element;

        Core::CalData::Element &growNode(Core::CalData::Element &node, Cosmos::Token &token) {
            bool isSelf(node.keyToken() == token);
            std::string currentToken(token.str(true));
            if (!token.more()) { // leaf node: create with a specified element type.
                if (!isSelf)
                    element = &node.create(currentToken.c_str(), nodeType);
                else if (node.elemType() == nodeType)
                    element = &node; // Compatible re-use.
                else {
                    std::ostringstream detail;
                    detail << "Node="<<nodeName
                           << ", type="<<node.typeName(node.elemType())
                           << ", requested="<<node.typeName(nodeType);
                    COSMOS_THROW(Cosmos::RuntimeError, "CreateElement incompatible element type for re-use.", detail.str());
                }
                return *element.get();
            }
            else {
                // Create a branch in the XML tree, and descend to the next level of the tree.
                token.next();
                return growNode(isSelf?node:node.create(currentToken.c_str()), token);
            }
        }
    };

    bool utlCheckCalDebug() {
        static int debug_flag = -1;
        if (debug_flag < 0) 
            debug_flag = (getenv("CAL_DEBUG") != NULL) ? true : false;
        return bool(debug_flag);
    }
    
    bool utl_BackupCalFile(const StringS &file_path) {
        struct stat stbuf;
        StringS temp = file_path;
        temp += ".bak.1";
        int len = temp.Length();
        for (int rev = 5; rev > 0; rev--) {
            temp[len - 1] =  char('0' + rev);
            if (stat(temp, &stbuf) != -1) {
                if (rev == 5)
                    remove((const char *)temp);
                else {
                    StringS temp2 = temp;
                    temp2[len - 1] = char('0' + (rev + 1));
                    rename((const char *)temp, (const char *)temp2);
                }
            }
        }
        if (stat(file_path, &stbuf) != -1) {
            StringS temp2 = file_path;
            temp2 += ".bak.1";
            rename((const char *)file_path, (const char *)temp2);
            return true;
        }
        return false;
    }

    int UTL_FIXTURE_CAL_DEBUG = 0;


    void readCalfileValues(UTL_RESOURCE_MANAGER *RM,
			   const char* filePath,
			   const utl_IPinML& iPins,
			   UTL::FloatM1D& OffsetValues,
			   double& min,
			   double& max,
			   TMResultM& Stat,
			   bool debug)
    {
	CalData SavedLengths;
	SavedLengths.setContainer(new LTXC::Core::CalFile(filePath));
	SavedLengths.load();                            // load in factors
	const CalData::Element &root(SavedLengths.root());
	const CalData::Element &lengths(root["DIBLengths"]);

	utl_IPinMLIter ipinIter;
	utl_IRWFloatM1DIter valueIter(OffsetValues, ipinIter);
	for (ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter) {
	    if (*valueIter < -1.0) {                           // not defined yet
		const char *res_name = RM -> GetResourceName((*ipinIter).GetResource());
		if (res_name != NULL) {
		    if (lengths.find(res_name) != NULL) {
			*valueIter = lengths[res_name].getD();
			if (*valueIter < min) min = *valueIter;
			if (*valueIter > max) max = *valueIter;
			
			if (debug)
			    printf("Found stored-defined LB length of %e for pin %d of site %d\n", *valueIter, ((*ipinIter).GetPinIndex()), ((*ipinIter).GetSite()));
		    }
		    else {
			cout << "UTL_CalibrateFixture: No factor length found for " << res_name << " in " << filePath << endl;
			Stat[(*ipinIter).GetSite()] = TM_FAIL;
		    }
		}
	    }
	    else {
		if (*valueIter < min) min = *valueIter;
		if (*valueIter > max) max = *valueIter;
		
		if (debug)
		    printf("Found user defined LB length of %e for pin %d of site %d\n", *valueIter, ((*ipinIter).GetPinIndex()), ((*ipinIter).GetSite()));
	    }
	}
	
    }

    
    void addCalFileData(UTL_RESOURCE_MANAGER *RM,
			const utl_IPinML& iPins,
			UTL::FloatM1D& OffsetValues,
			LTXC::Core::CalData::Element & lengths,
			bool debug)

    {
	utl_IPinMLIter ipinIter;
	utl_IRFloatM1DIter valueIter(OffsetValues, ipinIter);
	for (ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter) {  // transfer new measurements
	    //if valueIter value is valid, write it to the file
	    if (debug ||  (*valueIter >= -1.0)) {
		const char *res_name = RM -> GetResourceName((*ipinIter).GetResource());
		if (res_name != NULL) {
		    CreateElement(lengths, res_name, CalData::Element::DValue);
		    lengths[res_name].setDefault(*valueIter);
		    if (debug) {
			printf("Writing LB length of %e for %s to file \n", *valueIter, res_name);
		    }
		}
	    }
	}
    }


    // Returns True if all pins have defined values. Also updates PinStats for the pins the need
    // measured.
    bool allPinsHaveDefinedValues(const utl_IPinML& iPins, UTL::FloatM1D& OffsetValues, UTL::BoolM1D& PinStats)
    {
	bool allPinsDefined = true;

	utl_IPinMLIter ipinIter;
	utl_IRWFloatM1DIter valueIter(OffsetValues, ipinIter);
	    
	//Loop through all pins/sites and see if any pins need to be measured
	for (ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter) {  // transfer new measurements
	    if (*valueIter < -1.0) {
		PinStats[(*ipinIter).GetSite()][(*ipinIter).GetPinIndex()] = true;  // pin needs calibration
		allPinsDefined = false;
	    }
	}
	return allPinsDefined;
    }

    // Returns True if all pins have defined values. Also updates PinStats for the pins the need
    // measured.

    void verifyCalValues(UTL_RESOURCE_MANAGER *RM,
			 const UTL::PinML& pins,
			 UTL::FloatM1D& OffsetValues,
			 UTL::BoolM1D& PinStats,
			 double& min,
			 double& max,
			 TMResultM& Stat,
			 bool debug)
    {
	utl_IPinML iPins = UTL_GetInternalPinML(pins);
	utl_IPinMLIter ipinIter;
	utl_IRWFloatM1DIter valueIter(OffsetValues, ipinIter);
	for (ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter) {
	    if (PinStats[(*ipinIter).GetSite()][(*ipinIter).GetPinIndex()] == false) {   // PinStat == false, the pin was not loaded
		Stat[(*ipinIter).GetSite()] = TM_FAIL;
		StringS res_name = RM -> GetResourceName((*ipinIter).GetResource());
		FloatS ErrVal(*valueIter);
		ErrVal.SetUnits("S");
		ErrVal.SetUnitRange(1e-9);
		cout << "   *** Error loading pin " << pins[(*ipinIter).GetPinIndex()] << ", site " << (*ipinIter).GetSite() << ", channel " << res_name << " with offset of " << ErrVal << "." << endl;
	    }
	    else {
		if (*valueIter < min) min = *valueIter;
		if (*valueIter > max) max = *valueIter;
		
		if (debug)
		    printf("verifyValues: found LB length of %e for pin %d of site %d\n",
			   *valueIter, ((*ipinIter).GetPinIndex()), ((*ipinIter).GetSite()));
	    }
	}
    }
}


// Fixture calibraation 
UTL::TMResultM UTL_CalibrateFixture(const UTL::PinML& pins, const UTL::StringS& FileName, const UTL::BoolS& LoadFromFile)
{
    bool instancing = tr_sp->isInstanced();
    bool MIUinstancing = false;   // temporary until miuserver communication is enabled, then the instancing variable will be used for everything
    UTL::TMResultM result = TM_PASS;
    UTL::BoolM Stat(true);
    static bool DoNotExecuteDigital = false;
    static bool DoNotExecuteSerdes = false;
    static UTL_PROPERTY_MANAGER *DPMan = NULL;
    static UTL_PROPERTY_MANAGER *SPMan = NULL;
    if (DoNotExecuteDigital && DoNotExecuteSerdes)
        return TM_FAIL;

    // Get the property managers for digital and serdes, the pins passed in can be DIGITAL or SERDES pins
    if (DPMan == NULL) {
        DPMan = UTL_GetSelfSufficientPropertyManager(DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_BURST);
        if (DPMan == NULL) {
            DoNotExecuteDigital = true;
        }
    }

    if (SPMan == NULL) {
        SPMan = UTL_GetSelfSufficientPropertyManager(SERDES_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_SERDES_TASK);
        if (SPMan == NULL) {
            DoNotExecuteSerdes = true;
        }
    }
    if (DisableModelDriverCalls)
        return TM_FAIL;

    if ((LoadFromFile == true) && ((FileName.Valid() == false) || (FileName.Length() < 1))) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "UTL_CalibrateFixture - Empty FileName parameter specified when LoadFromFile was set to true.");
        result = TM_FAIL;
        return result;
    }

    double min = 100.0, max = -100.0;
    StringS FilePath = UTLCalibration::GetCalFilePath();
    FilePath += FileName;
    FilePath += ".xml";
    bool FixtureFileOK = true;
    if (FileName.Length() > 0) {
	// check to see if the file exists;
	struct stat stbuf;
        if (stat(FilePath, &stbuf) == -1) { // file not found
            FixtureFileOK = false;
	}
    }

    

    //If user did not input a valid pin group, loop through the active
    //Adapterboard object and stuff 'temp' with the pins.
    PinML temp = pins;
    if (pins.ValidGroup() == false) {
        Adapterboard AD = TestProg.GetActiveAdapterboard();
        if (AD.Valid()) {
            vector<PinType> DigPinTypes;
            PinML ADpins = AD.GetPinList();
            int npins = ADpins.GetNumPins();
            int ii = 0;
	    
            //Loop through all adapter board pins and get pin type for each
            for (ii = 0; ii < npins; ii++) {
                PinType pt = ADpins[ii].GetPinType();
                if (pt.Valid() && ((pt.GetBasicType() == PINTYPE_DIGITAL_PIN) || (pt.GetBasicType() == PINTYPE_SERDES_PIN))) {
		    bool found = false;
		    for (int zz = 0; zz < DigPinTypes.size(); zz++) {
			if (DigPinTypes[zz] == pt) {
                            //Found this pin already - don't need to add it again
                            found = true;
                            break;
                        }
                    }
                    if (found == false)
                        DigPinTypes.push_back(pt);
                }
            }
	    
            //Add all pins found to 'temp'
            for (ii = 0; ii < DigPinTypes.size(); ii++)
                temp += DigPinTypes[ii].GetPins();
        }
    }

    
    UTL::FloatM1D OffsetValues(temp.GetNumPins(), -100.0);;    // combined calibration offseet values
    UTL::BoolM1D PinStats(temp.GetNumPins(), false);           // combined Fixture calibration PinsStats == false -> does not need calibration;

    UTL::FloatM1D digOffsetValues;                             // calibration offseet values for digital pins
    UTL::BoolM1D  digPinStats;                                  // Fixture calibration PinsStats for digital pins
    UTL::FloatM1D serdesOffsetValues;                          // calibration offseet values for serdes pins
    UTL::BoolM1D  serdesPinStats;                               // Fixture calibration PinsStats for serdes pins
    LTXC::UTLFixtureCalSupport calSupport;
    PinML digPins;
    PinML serdesPins;

    utl_IPinMLIter ipinIter;
    utl_IPinML iPins = UTL_GetInternalPinML(temp);
    iPins.DisableInvalidPins(); 

    // split the pins into digital pins and serdes pins
    if (temp.VerifyBasicTypes(PINTYPE_DIGITAL_PIN))
	digPins = temp;
    else {
	if (temp.VerifyBasicTypes(PINTYPE_SERDES_PIN))
	    serdesPins = temp;
	else {
	    // split the pins into digital and serdes pins
	    for (ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter) {  // transfer new measurements
		const utl_PinSRec pinRec = *ipinIter;
		UTLPinType pinType(pinRec.GetPinTypeID());
		int pinIndex = (*ipinIter).GetPinIndex();
		if (pinType.GetBasicType()  == UTL::PINTYPE_DIGITAL_PIN) {
		    digPins += temp[pinIndex];
		}
		if (pinType.GetBasicType()  == UTL::PINTYPE_SERDES_PIN) {
		    serdesPins += temp[pinIndex];
		}
	    }
	}
    }

    utl_IPinML digIPins;
    utl_IPinML serdesIPins;
    if (digPins.GetNumPins() > 0) {
	digOffsetValues.Resize(digPins.GetNumPins(), -100);
	digPinStats.Resize(digPins.GetNumPins(), false);
	digIPins = UTL_GetInternalPinML(digPins);
	if (DoNotExecuteDigital == true) {
	    return TM_FAIL;
	}
    }
    if (serdesPins.GetNumPins() > 0) {
	serdesOffsetValues.Resize(serdesPins.GetNumPins(), -100);
	serdesPinStats.Resize(serdesPins.GetNumPins(), false);
	serdesIPins = UTL_GetInternalPinML(serdesPins);
	if (DoNotExecuteSerdes == true) {
	    return TM_FAIL;
	}
    }
	
    
    if (temp.ValidGroup() && (temp.GetNumPins() > 0)) {

	std::vector<fixutureCalRequirements> mergedCalRequirements;
	
	// if the program is running (ie., not doing Validation stage) 
        if ((result == TM_PASS) && (DPMan -> GetProgramRunning()) && ((UTL_DRIVER_MANAGER::isSimulator() == false) || utlCheckCalDebug())) {

            UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
		
	    // Get the calibaration values defined in the Adapterboard
            Adapterboard AD = TestProg.GetActiveAdapterboard();
            if (AD.Valid()) {
		// get the values defined in the adapterboard for the digital pins
		if (digPins.GetNumPins() > 0) {
		    FloatML ADoffs = AD.GetCalibrationRTD(digPins);
		    if (ADoffs.Valid() && (ADoffs.GetSize() == digPins.GetNumPins()))
			digOffsetValues = CONV.ListToArray(ADoffs);
		}
		// get the values defined in the adapterboard for the serdes pins
		if (serdesPins.GetNumPins() > 0) {
		    FloatML ADoffs = AD.GetCalibrationRTD(serdesPins);
		    if (ADoffs.Valid() && (ADoffs.GetSize() == serdesPins.GetNumPins()))
			serdesOffsetValues = CONV.ListToArray(ADoffs);
		}
	    }


	    // digOffsetValues and serdesOffsetValues contain the cal values defined in the Adapterboard 

            if ((LoadFromFile == true) && (FixtureFileOK == true)) {
                // go get the values out of the file and distribute them into the OffsetValues array

                cout << "Start of UTL_CalibrateFixture ... Loading from file" << endl;

		// read digital pin cal values from the user cal file
		if (digPins.GetNumPins() > 0)
		    readCalfileValues(RM, ((const char*)FilePath), digIPins, digOffsetValues, min, max, result, calSupport.debugEnabled());

		// read serdes pin cal values from the user cal file
		if (serdesPins.GetNumPins() > 0)
		    readCalfileValues(RM, ((const char*)FilePath), serdesIPins, serdesOffsetValues, min, max, result, calSupport.debugEnabled());
            }

	    // check to see if all pins are defined, if so just do the execute the FixtureCalLoadToHW and FixtureCalCheckErrors tasks
	    bool allPinsDefined = true;
	    if (digPins.GetNumPins() > 0) {
		allPinsDefined = allPinsHaveDefinedValues(digIPins, digOffsetValues, digPinStats);
	    }
	    if (serdesPins.GetNumPins() > 0) {
		allPinsDefined &= allPinsHaveDefinedValues(serdesIPins, serdesOffsetValues, serdesPinStats);
	    }

            if (((LoadFromFile == true) && (FixtureFileOK == true)) || allPinsDefined) {
		// setup the sequence data to load the calibration values from the file.
		mergedCalRequirements.push_back(FixtureCalLoadToHW);
		mergedCalRequirements.push_back(FixtureCalCheckErrors);
	    }
            else {

                cout << "Start of UTL_CalibrateFixture ... ";
                if ((LoadFromFile == true) && (FixtureFileOK == false))
                    cout << "Re-executing calibration due to missing/invalid cal file";
                else
                    cout << "Executing calibration";
                cout << endl;

		// we need to call the drivers to do the calibibration. First query the drivers to get the
		// calilabration steps that are required for each of the drivers.

		UTL_PhasedFixtureCalStruct calReq(FIXTURE_CAL_REQUIREMENTS);
		if (digPins.GetNumPins() > 0)
		    DPMan->WriteProperty(DIGITAL_PR_PHASED_FIXTURE_CAL, digPins, calReq);
		if (serdesPins.GetNumPins() > 0)
		    SPMan->WriteProperty(UTL_SERDES_PR_PHASED_FIXTURE_CAL, serdesPins, calReq);
		
		// merge the requirement list from the drivers
		bool mergeStatus = calSupport.createMergedOrderedTasks(calReq.RequiredPhases, mergedCalRequirements);
		if (mergeStatus == false) {
		    result = TM_FAIL;
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "UTL_CalibrateFixture - Unable to merge requirements for all the instruments");
		    return result;
		}
	    }

	    // get the sequenceOrder to execute
	    std::vector<std::pair<fixutureCalRequirements, bool>> sequenceOrder;
	    if (MIUinstancing) {
		// temporary code to simulate instancing code, this will report the requirements to the server
		// and get back the sequenceOrder from the server

		// send merged requirements for this instance to the server

		// recieve the sequenceOrder for this instances from the server
		int instance = 0;
		std::map <int, std::vector<std::pair<fixutureCalRequirements, bool>>> sequenceData;
		std::map <int, std::vector<std::pair<fixutureCalRequirements, bool>>>::iterator seqDataIter;
		seqDataIter = sequenceData.find(instance);
		if (seqDataIter != sequenceData.end()) {
		    sequenceOrder = sequenceData[instance];
		}
	    }
	    else {
		calSupport.createSequenceOrder(mergedCalRequirements, sequenceOrder);
	    }

	    UTL_PhasedFixtureCalStruct digCalStruct(FIXTURE_CAL_PRE_TDR, digOffsetValues, digPinStats);
	    UTL_PhasedFixtureCalStruct serdesCalStruct(FIXTURE_CAL_PRE_TDR, serdesOffsetValues, serdesPinStats);
	    PHASED_FIXTURE_CAL_TASKS properyTask;
	    bool executeTDR = false;

	    for (std::vector<std::pair<fixutureCalRequirements, bool>>::iterator seqStepIter = sequenceOrder.begin(); seqStepIter != sequenceOrder.end(); seqStepIter++) {
		std::pair<fixutureCalRequirements, bool>& stepData = *seqStepIter;
		fixutureCalRequirements task = stepData.first;
		bool execute = stepData.second;
		bool sendCommand = false;

		if (MIUinstancing) {
		    // this will wait for the next step command from the server to continue to the next step
		}
		    
		if (execute == false) continue;
		switch (task) {
		    
		case FixtureCalRemoveDUT:        // Prompt the user to remove the DUT
		    {
			if (INSTANCE.BeginSingleExecution("promptForDutRemoval")) {
			    if (!getenv("ev_TcalNoPrompt")) {
				UTL_ERR_DIALOG_ANSWER ans = UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, "Please remove DUT (device under test) from the socket for calibration");
				if (ans != UTL_ERR_DIALOG_ANSWER_YES) {
				    cout << " Skipping UTL_CalibrateFixture at user request " << endl;
				    return TM_FAIL;
				}
			    }
			    INSTANCE.EndSingleExecution("promptForDutRemoval");
			}
			sendCommand = false;
		    }
		    break;
		    
		case FixtureCalPreTDR:           // Execute code before doing the TDR measurement
		    properyTask = FIXTURE_CAL_PRE_TDR;
		    sendCommand = true;
		    break;
		    
		case FixtureCalExecuteTDR:       // Execute the TDR measurement
		    properyTask = FIXTURE_CAL_TDR;
		    executeTDR = true;
		    sendCommand = true;
		    break;
		    
		case FixtureCalPostTDR:          // Execute code after the TDR measurement is complete
		    properyTask = FIXTURE_CAL_POST_TDR;
		    sendCommand = true;
		    break;
		    
		case FixtureCalLoadToHW:         // Load the calibration values to the hardware

		    // first save the calibration values if the LoadFile is defined
		    if (FileName.Valid() && (FileName.Length() > 0) && executeTDR) {
			
			if (INSTANCE.BeginSingleExecution("backupCalFile")) {
			    if (instancing == true) {
				utl_BackupCalFile(FilePath);
			    }
			    INSTANCE.EndSingleExecution("backupCalFile");
			}
			
			
			// To perform a completely single site-loop even across instances
			INSTANCE.BeginSerialization("saveCalData");
			{

			    bool readCalData = false;
			    if (instancing == true) {
				// does the file exist already, if so read the contents of the file, this could be
				// data from the previous instance which needs to be saved along with the data from this instance
				struct stat stbuf;
				if (stat(FilePath, &stbuf) != -1)
				    readCalData =true;
			    }
			    
			    // perform normal site-related functions
			    
			    LTXC::Core::CalData calData;
			    calData.setContainer(new LTXC::Core::CalFile((const char*)FilePath));
			    
			    if (readCalData) {
				// load data from existing file
				calData.load();

				remove((const char *)FilePath);

				const CalData::Element &root(calData.root());
				const CalData::Element &lengths(root["DIBLengths"]);
				
				// add values for values for the current instance
				if (digPins.GetNumPins() > 0)
				    addCalFileData(RM, digIPins, digOffsetValues, (CalData::Element &)lengths, calSupport.debugEnabled());
				if (serdesPins.GetNumPins() > 0)
				    addCalFileData(RM, serdesIPins, serdesOffsetValues, (CalData::Element &)lengths, calSupport.debugEnabled());
			    }
			    else {
				// create structres for file
				LTXC::Core::CalData::Element &root(calData.writeAccess("FixtureCalibration"));
				CalData::Element &lengths = root.create("DIBLengths", CalData::Element::Branch);
				
				// add values for values for the current instance
				if (digPins.GetNumPins() > 0)
				    addCalFileData(RM, digIPins, digOffsetValues, lengths, calSupport.debugEnabled());
				if (serdesPins.GetNumPins() > 0)
				    addCalFileData(RM, serdesIPins, serdesOffsetValues, lengths, calSupport.debugEnabled());
				
			    }
			    
			    // save the calFile
			    calData.save();
			    
			}
			INSTANCE.EndSerialization("saveCalData");
			
		    }
		    
		    // send command to load to HW
		    if (digPins.GetNumPins() > 0)
			digPinStats = true;  // load all pins to HW if the values are valid
		    if (serdesPins.GetNumPins() > 0)
			serdesPinStats = true;  // load all pins to HW if the values are valid
		    properyTask = FIXTURE_CAL_LOAD_HW;
		    sendCommand = true;
		    break;
			
		case FixtureCalCheckErrors:      // Check for calibration errors (pins which have not be calibrated)
		    {
			// verify values have been created for all pins
			bool checkStatus = true;
			if (digPins.GetNumPins() > 0)
			    verifyCalValues(RM, digPins, digOffsetValues, digPinStats, min, max, result, calSupport.debugEnabled());
			if (serdesPins.GetNumPins() > 0)
			    verifyCalValues(RM, serdesPins, serdesOffsetValues, serdesPinStats, min, max, result, calSupport.debugEnabled());
			
			FloatS minS(min);
			minS.SetUnits("S");
			minS.SetUnitRange(2e-9);
			FloatS maxS(max);
			maxS.SetUnits("S");
			maxS.SetUnitRange(2e-9);
			cout << "Completed UTL_CalibrateFixture - Min loaded length = " << minS << " - Max loaded length = " << maxS << "." << endl;
			
			sendCommand = false;
		    }
		    break;
		    
		case FixtureCalReplaceDUT:       // Prompt the user to relplace the DUT
		    if (INSTANCE.BeginSingleExecution("promptForDutReplacement")) {
			if (!getenv("ev_TcalNoPrompt")) {
			    UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG, "You may now put the DUT (device under test) back into the socket");
			}
			INSTANCE.EndSingleExecution("promptForDutReplacement");			
		    }
		    sendCommand = false;
		    break;
		    
		case FixtureCalPreTDRNoLB:       // Execute code before doing the TDR without the loadboard
		    properyTask = FIXTURE_CAL_PRE_TDR_NOLB;
		    sendCommand = true;
		    break;
		    
		case FixtureCalRemoveLB:         // Prompt the user to remove the loadboard
		    {
			if (INSTANCE.BeginSingleExecution("removeLoadBoard")) {
			    if (!getenv("ev_TcalNoPrompt")) {
				UTL_ERR_DIALOG_ANSWER ans = UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, "Please remove Loadboard (if any) from the testhead, then click 'Yes'.");
				if (ans != UTL_ERR_DIALOG_ANSWER_YES) {
				    cout << "Skipping UTL_CalibrateFixture at user request " << endl;
				    return TM_FAIL;
				}
			    }
			    INSTANCE.EndSingleExecution("removeLoadBoard");			
			}
			sendCommand = false;
		    }
		    break;
		    
		case FixtureCalExecuteTDRNoLB:   // Execute TDR measurements without the loadboard
		    properyTask = FIXTURE_CAL_TDR_NOLB;
		    executeTDR = true;
		    sendCommand = true;
		    break;
		    
		case FixtureCalReplaceLB:        // Prompt the user to put the loadboard back on
		    {
			if (INSTANCE.BeginSingleExecution("replaceLoadBoard")) {
			    if (!getenv("ev_TcalNoPrompt")) {
				UTL_ERR_DIALOG_ANSWER ans = UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, "Please re-install Loadboard , then click 'Yes'.");
				if (ans != UTL_ERR_DIALOG_ANSWER_YES) {
				    cout << "Skipping UTL_CalibrateFixture at user request " << endl;
				    return TM_FAIL;
				}
			    }
			    INSTANCE.EndSingleExecution("replaceLoadBoard");			
			}
			sendCommand = false;
		    }
		    break;
		    
		case FixtureCalPostTDRNoLB:      // Execute code after the loadboard is replaced
		    properyTask = FIXTURE_CAL_POST_TDR_NOLB;
		    sendCommand = true;
		    break;

		default:
		    break;
		}

		// execute the task for the current step
		if (sendCommand) {
		    if (digPins.GetNumPins() > 0) {
			digCalStruct.Task = properyTask;
			DPMan->WriteProperty(DIGITAL_PR_PHASED_FIXTURE_CAL, digPins, digCalStruct);
		    }
		    if (serdesPins.GetNumPins() > 0) {
			serdesCalStruct.Task = properyTask;
			SPMan->WriteProperty(UTL_SERDES_PR_PHASED_FIXTURE_CAL, serdesPins, serdesCalStruct);
		    }
		}
	    }
        }
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "UTL_CalibrateFixture - No valid digital pins found in Adapterboard.");
        result = TM_FAIL;
    }

    return result;
}
