// *****************************************************************************
// helios_timing.cpp ::  This is the Helios timing area physical driver.
//  This is driven from time SERDES Timing interpreter and MCL 
// *****************************************************************************
#include "helios_timing.h" // First include to assure can compile standalone
#include "manageHwRuntime.h"
#include "cosmlib/numeric/EngValue.h"
#include "dev/UTLPatSetupSupport.h"
#include "dev/UTLDigitalSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC::Helios;
using namespace LTXC;
using namespace UTL;
using Helios::SV3DResourceConverter;

UTL_PROPERTY_MANAGER* propMgr;

// ---------------------------------------------------------------------------
// HeliosTiming::SSContents::SSContents
// ---------------------------------------------------------------------------
HeliosTiming::SSContents::SSContents (int param, const Core::Resource &res, const UTL::FloatM &value) : 
    Param(param), 
    Res(res),
    Value(value)
{
}


// ---------------------------------------------------------------------------
// Initialization of static members of HeliosTiming class
// ---------------------------------------------------------------------------
HeliosTiming *HeliosTiming::InstancePtr = NULL;


// ---------------------------------------------------------------------------
// Static method to return singleton instance of HeliosTiming object
// ---------------------------------------------------------------------------
HeliosTiming *HeliosTiming::GetInstance ()
{
    if (HeliosTiming::InstancePtr == NULL) {
        HeliosTiming::InstancePtr = new HeliosTiming ();
    }
    return (HeliosTiming::InstancePtr);
}

// ---------------------------------------------------------------------------
// HeliosTiming Constructor
// ---------------------------------------------------------------------------
HeliosTiming::HeliosTiming() :
    PatSetupMclHandles(),
    CurrentSSId (-1),
    SSId2Index (),
    SSIdStack (),
    SSContent ()
{
}


// ---------------------------------------------------------------------------
// HeliosTiming::SetMclHandle - Method to set the MCL handle used for given 
// pattern setup id (setup_id)
// ---------------------------------------------------------------------------
void HeliosTiming::SetMclHandle (HeliosDriverType drv_type, int setup_id, int mcl_handle)
{
    if (PatSetupMclHandles.size() <= drv_type)
        PatSetupMclHandles.resize (drv_type + 1, std::map<int, int> ());
    PatSetupMclHandles[drv_type].insert (make_pair (setup_id, mcl_handle));
}


// ---------------------------------------------------------------------------
// HeliosTiming::GetMclHandle
// ---------------------------------------------------------------------------
int HeliosTiming::GetMclHandle (HeliosDriverType drv_type, int setup_id) const
{
    if (PatSetupMclHandles.size() > drv_type) {
        typedef map<int, int>::const_iterator iter;
        iter it = PatSetupMclHandles[drv_type].find (setup_id);
        if (it != PatSetupMclHandles[drv_type].end()) {
            return (it->second);
        }
    }
    return (-1);
}


// ---------------------------------------------------------------------------
// HeliosTiming::SetDataRate
// ---------------------------------------------------------------------------
bool HeliosTiming::SetDataRate (const utl_IPinML &ipins, const FloatM1D &data_rate_values)
{
    bool status = true;
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter diter (data_rate_values, piter);
    Core::HWContext& hwc (Core::HWContext::getCurrentThreadHWContext());

    for (piter = ipins.Begin(); !piter.End(); ++piter) {
        const Core::Resource lanes(SV3DResourceConverter(piter->GetTesterBusResourceItem()));
        Core::HWContext::ResourcePusher pushit (hwc, lanes);
        StageDataRate (lanes, *diter);
    }
    ExecDataRate();
    return status;
}


// ---------------------------------------------------------------------------
// HeliosTiming::GetDataRate
// ---------------------------------------------------------------------------
bool HeliosTiming::GetDataRate (const utl_IPinML &ipins, FloatM1D &data_rate_values) const
{
    bool status = true;
    data_rate_values.Resize(ipins.GetNumPins());
    RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();
    std::map<int, Cosmos::ulong64> slot_to_value;
    Cosmos::ulong64 tmp_value = 0;
    bool same_value = true;
    for (Core::SlotRsrcIter siter(ipins.GetFilteredTesterBusResource()); !siter.atEnd(); ++siter) {
        Cosmos::ulong64 ivalue = rt_manager.getDataRate (siter.getFirstResourceItem());
        slot_to_value[siter.getSlotId()] = ivalue; // Save in slot table.
        if (tmp_value == 0) 
            tmp_value = ivalue;
        if (ivalue != tmp_value)
            same_value = false;
    }
    if (same_value) {
        double fvalue = (double) tmp_value / 10;
        data_rate_values = fvalue;
    }
    else {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter(data_rate_values, piter);
        for (piter = ipins.Begin(); !piter.End(); ++piter)
            *viter = slot_to_value[piter->GetBoardSlot()];
    }
    return status;
}


//--------------------------------------------------------
// HeliosTiming::ValidDataRate
//--------------------------------------------------------
bool HeliosTiming::ValidDataRate(const Core::Resource &res, const UTL::FloatM &data_rate)
{
    bool ret = true;
    double fvalue = 0.0;
    if (data_rate.GetDataConfig() == SV_SCALAR_S) {
        double fvalue_tmp = data_rate.GetScalarValue();
        if ((fvalue_tmp < HELIOS_MIN_DATA_RATE) || (fvalue_tmp > HELIOS_MAX_DATA_RATE))
            fvalue = fvalue_tmp;
    }
    else {
        int num_sites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(num_sites);
        for (int ii = 0; ii < num_sites; ii++) {
            if ((data_rate[sites[ii]] < HELIOS_MIN_DATA_RATE) || (data_rate[sites[ii]] > HELIOS_MAX_DATA_RATE)) {
                fvalue = data_rate[sites[ii]];
                break;
            }
        }
    }
    if (fvalue != 0.0) {
        HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(res));
        EV_String error_string;
        error_string.sprintf ("A data rate of %sb is detected which is beyond the minimum / maximum data rate specification of the %s instrument. Mininum allowed data rate is %sb, maximum allowed data rate is %sb.", 
                              feng(fvalue),
                              heliosDriver != NULL ? heliosDriver->GetDriverName() : "unknown driver",
                              feng(HELIOS_MIN_DATA_RATE),
                              feng(HELIOS_MAX_DATA_RATE));
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, error_string);
        ret = false;
    }
    return ret;
}


// ---------------------------------------------------------------------------
// HeliosTiming::ExecDataRate - Download the cached data rates into hardware
// ---------------------------------------------------------------------------
void HeliosTiming::ExecDataRate ()
{
    RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();
    rt_manager.commitDataRate ();
}


// ---------------------------------------------------------------------------
// HeliosTiming::StageDataRate
// ---------------------------------------------------------------------------
void HeliosTiming::StageDataRate (const Core::SitelessHwResource &lanes, const UTL::FloatM &value)
{
    RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        Cosmos::ulong64 ivalue = (Cosmos::ulong64)(fvalue * 10);      // convert double float to 64bit unsigned integer, 0.1Hz lsb
        rt_manager.setDataRate (lanes, ivalue);
    }
    else {
        int num_sites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(num_sites);
        for (int ii = 0; ii < num_sites; ii++) {
            double fvalue = value[sites[ii]];
            Cosmos::ulong64 ivalue = (Cosmos::ulong64)(fvalue * 10);  // convert double float to 64bit unsigned integer, 0.1Hz lsb
            rt_manager.setDataRate (lanes, ivalue);
        }
    }
}

void HeliosTiming::SetUsageModel(const Core::SitelessHwResource &lanes, int usage) 
{
    RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();
    rt_manager.setUsageModel(lanes, (UsageModel)usage);
}

// ---------------------------------------------------------------------------
// HeliosTiming::ExecTiming
// ---------------------------------------------------------------------------
void HeliosTiming::ExecTiming (int param, const utl_IPinML &ipins, const UTL::FloatM &value)
{
    // Currently we are using a slower version of StoredStates which is implemented
    // in the ProcessSSEvent method below. If you add a register entry here you need
    // to add it into the dispatch in ProcessSSEvent as well.

    const Core::Resource res(ipins.GetFilteredTesterBusResource());

    bool record_valid = false;
    switch(param) {
        case HELIOS::SV3D::SYS_DATA_RATE: {
            SitesContext site_cxt(LOADED_SITES_TYPE);
            if (ValidDataRate (res, value)) {
                StageDataRate(SV3DResourceConverter(res), value);
                record_valid = true;
            }
            break;
        }
        case HELIOS::SV3D::CLK_CMT_CHG: {
            SitesContext site_cxt(LOADED_SITES_TYPE);
            ExecDataRate();
            record_valid = true;
            break;
        }

        case HELIOS::SV3D::REG_USE_MODEL_SERDES: {
            SitesContext site_cxt(LOADED_SITES_TYPE);
            SetUsageModel(SV3DResourceConverter(res), SerdesUsage);
            record_valid = true;
            break;
        }

        default: {
            break;
        }
    }
    if ((CurrentSSId >= 0) && (record_valid == true)) {
        SitesContext site_cxt(LOADED_SITES_TYPE);
        SSContent[CurrentSSId].push_back(SSContents(param, res, value));
    }
}


// ---------------------------------------------------------------------------
// HeliosTiming::ProcessSSEvent
// ---------------------------------------------------------------------------
bool HeliosTiming::ProcessSSEvent (int task, unsigned int ssid)
{
    bool do_exec = false;
    switch(task) {
        case UTL_SS_CREATE: {
                if (ssid >= SSId2Index.size())
                    SSId2Index.resize(ssid + 1, -1);
                size_t localid = SSContent.size();
                if (SSIdStack.size() > 0) {
                    localid = SSIdStack.back();
                    SSIdStack.pop_back();
                }
                SSId2Index[ssid] = localid;
                if (localid >= SSContent.size())
                    SSContent.resize(localid + 1);
            }
            break;
        case UTL_SS_DELETE:
            if ((ssid < SSId2Index.size())) {
                size_t localid = SSId2Index[ssid];
                if ((localid >= 0) && (localid < SSContent.size())) {
                    SSContent[localid].clear();
                    SSId2Index[ssid] = -1;
                    SSIdStack.push_back(localid);
                }
            }
            break;
        case UTL_SS_OPEN:
            if ((ssid < SSId2Index.size())) {
                size_t localid = SSId2Index[ssid];
                if ((localid >= 0) && (localid < SSContent.size()))
                    CurrentSSId = localid;
            }
            break;
        case UTL_SS_CLOSE:
            CurrentSSId = -1;
            break;
        case UTL_SS_EXECUTE:
            do_exec = true;
            break;
    }
    if (do_exec) {
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        size_t localid = (ssid < SSId2Index.size()) ? SSId2Index[ssid] : -1;
        if ((localid >= 0) && (localid < SSContent.size()) && (SSContent[localid].size() > 0)) {
            for (size_t ii = 0; ii < SSContent[localid].size(); ii++) {
                switch(SSContent[localid][ii].Param) {
                    case HELIOS::SV3D::SYS_DATA_RATE:
                        StageDataRate(SV3DResourceConverter(SSContent[localid][ii].Res), SSContent[localid][ii].Value);
                        break;
                    case HELIOS::SV3D::CLK_CMT_CHG:
                        ExecDataRate();
                        break;

                    case HELIOS::SV3D::REG_USE_MODEL_SERDES:
                        SetUsageModel(SV3DResourceConverter(SSContent[localid][ii].Res), SerdesUsage);
                        break;

                    default:
                        break;
                }
            }
        }
    }
    return true;
}

// ---------------------------------------------------------------------------
// HeliosTiming::CheckSerdesUsageModel
// ---------------------------------------------------------------------------
bool HeliosTiming::SerdesUsageModelCheck (const utl_IPinML &ipins)
{
    RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();

    utl_IPinMLIter piter;
    for (piter = ipins.Begin(); !piter.End(); ++piter) {
        const Core::Resource lanes(SV3DResourceConverter(piter->GetTesterBusResourceItem()));
        if (rt_manager.getUsageModel(lanes) != LTXC::Helios::UsageModel::SerdesUsage)
            return false;
    }

    return true;
}

//--------------------------------------------------------
// HeliosTimingInterpreter
//--------------------------------------------------------
class HeliosTimingInterpreter : public UTL_PROPERTY_STRUCT
{
    void GetConstraints (double& min, double& max) const {
        min = HELIOS_MIN_DATA_RATE;
        max = HELIOS_MAX_DATA_RATE;
    }

public:
    HeliosTimingInterpreter(HELIOS_DRIVER *heliosDvr) :
        UTL_PROPERTY_STRUCT (UTL::UTL_SERDES_PR_TIMING_INTR,
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                         UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                         UTL_PROPERTY_WITHOUT_LOCAL_SS)),
        heliosDriver(heliosDvr)
    {
    }

    bool Validate (const UTL_GENERIC_STRUCT &value) const;
    void Write (const UTL_GENERIC_STRUCT &value);

private:
    HELIOS_DRIVER *heliosDriver;
};


struct ref_struct {
    int pin;
    int site;
    UTL::Expression expr;
    UsageModel usage;
    ref_struct () { };
    ref_struct (int p, int s, UTL::Expression e, UsageModel u) : pin(p), site(s), expr(e), usage(u) { }
};

//--------------------------------------------------------
// HeliosTimingInterpreter::Validate
//--------------------------------------------------------
bool HeliosTimingInterpreter::Validate (const UTL_GENERIC_STRUCT &value) const
{
    bool status = true;
    UTL_PROCESS_INSTRUMENT_ROW_STRUCT &instr_row_struct = (UTL_PROCESS_INSTRUMENT_ROW_STRUCT &) value;
    std::map<int, ref_struct> slot_to_expr_context;
    if (heliosDriver) {
        UTLWFCompilerSupport wfc_support (instr_row_struct.Id);
        int num_instr_rows = wfc_support.GetNumInstrumentRows();
        const utl_HWAttr hw_attr = heliosDriver -> getHWAttrAll ();
        for (int row = 0; row < num_instr_rows; ++row) {
            UTL::Expression instr_pin_expr = UTL_VOID;
            wfc_support.GetInstumentRowExpr (row, UTLWFCompilerSupport::IR_PINS, instr_pin_expr);
            if (instr_pin_expr != UTL_VOID) {
                PinML pins = instr_pin_expr.GetPinValue ();
                utl_IPinML ipins = UTL_GetInternalPinML (pins);
                ipins.SetFilter(hw_attr);

                UTL::Expression ee_new = UTL_VOID;
                wfc_support.GetInstumentRowExpr (row, UTLWFCompilerSupport::IR_T0_USER, ee_new);

                for (utl_IPinMLIter piter = ipins.Begin(NO_SITES); !piter.End(); ++piter) {
                    int pin = (*piter).GetPgid();
                    int site = (*piter).GetSite();
                    int slot = (*piter).GetBoardSlot();
                    std::map<int, ref_struct>::iterator it1;
                    it1 = slot_to_expr_context.find(slot);
                    if (it1 != slot_to_expr_context.end()) {
                        // check existing expression against other expression for compatability
                        UTL::Expression ee_existing = slot_to_expr_context[slot].expr;
                        if ((ee_existing.SameComposition (ee_new)) == false) {
                            EV_String error_string;
                            error_string.sprintf("PatternSetup %s: Unable to program the data rate. Only one data rate value is allowed \
per %s instrument. Pin \"%s\" (site %d) uses a data rate expression of \"%s\" while pin \"%s\" (site %d) uses a data rate expression \
of \"%s\". \nBoth pins reside on the same %s board and therefore must use the same data rate expression.",
                                    (const char *)wfc_support.GetParentName(),
                                    heliosDriver->GetDriverName(),
                                    UTL_GetPinName(slot_to_expr_context[slot].pin),
                                    slot_to_expr_context[slot].site,
                                    (const char *)ee_existing.GetInputString(),
                                    UTL_GetPinName(pin),
                                    site,
                                    (const char *)ee_new.GetInputString(),
                                    heliosDriver->GetDriverName());
                            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, error_string);
                        }
                    }
                    else {
                        // add the new pin/expression/usagemodel to slot_to_expr_context for the given slot
                        ref_struct ref1 (pin, site, ee_new, SerdesUsage);
                        slot_to_expr_context[slot] = ref1;
                    }
                }
            }
        }
        PinML wfc_pins = wfc_support.GetPins();
        utl_IPinML i_pins = UTL_GetInternalPinML (wfc_pins);
        i_pins.SetFilter(hw_attr);
        std::stringstream errorDetail;
        errorDetail << "Conflicting programming models found in PatternSetup: \"" << (const char *)wfc_support.GetParentName() << "\" for " << (heliosDriver->GetDriverName()) << " pins ";
        int num_errors = 0;
        for (utl_IPinMLIter p_iter = i_pins.Begin(NO_SITES); !p_iter.End(); ++p_iter) {
            int pin = (*p_iter).GetPgid();
            int site = (*p_iter).GetSite();
            int slot = (*p_iter).GetBoardSlot();
            const UTLPinModeInfoSupport &pm = wfc_support.GetPinModeInfo(pin);
            if (pm.Valid()) {
                std::map<int, ref_struct>::iterator it2;
                it2 = slot_to_expr_context.find(slot);
                if (it2 != slot_to_expr_context.end()) {
                    UsageModel usage_existing = slot_to_expr_context[slot].usage;
                    if (usage_existing == SerdesUsage) {
                        if (num_errors != 0)
                            errorDetail << ", ";
                        errorDetail << UTL_GetPinName(pin) << " ";
                        if (num_errors == 4) {
                            errorDetail << ", ... etc. \n";
                            break;
                        }
                        num_errors++;
                   }   
                }
                else {
                    // add the new pin/expression/usagemodel to slot_to_expr_context for the given slot
                    ref_struct ref2 (pin, site, UTL_VOID, PatternUsage);
                    slot_to_expr_context[slot] = ref2;
                }
            }
        }
        if (num_errors != 0) {
            status = false;
            errorDetail << "For a given PatternSetup, an " << (heliosDriver->GetDriverName()) << " instrument can only be programmed in either Serdes or the Pattern usage model, but not both simultaneously. "; 
            errorDetail << "If you program the " << (heliosDriver->GetDriverName()) << " pins via the PinModes panel of the PatternSetup, it sets the Pattern use model, whereas programming them via the InstrumentRows in the Clocking panel sets the Serdes use model. \n";
            errorDetail << "To resolve this error, use different PatternSetup objects for the Serdes and the Pattern usages.";
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorDetail.str().c_str());
        }
    }
    return status;
}


//--------------------------------------------------------
// HeliosTimingInterpreter::Write
//--------------------------------------------------------
void HeliosTimingInterpreter::Write (const UTL_GENERIC_STRUCT &value)
{
    bool status = true;
    UTL_PROCESS_INSTRUMENT_ROW_STRUCT &instr_row_struct = (UTL_PROCESS_INSTRUMENT_ROW_STRUCT &) value;
    if (heliosDriver != NULL) {
        UTLWFCompilerSupport wfc_support (instr_row_struct.Id);
        int num_instr_rows = wfc_support.GetNumInstrumentRows();
        HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
        if (HeliosTimingPtr != NULL) {
            HeliosDriverType drv_type = heliosDriver -> getHeliosDriverType();
            int mcl_handle = HeliosTimingPtr->GetMclHandle (drv_type, instr_row_struct.Id);
            if (mcl_handle != -1)
                wfc_support.ResetMCL (mcl_handle);
 
            const utl_HWAttr hw_attr = heliosDriver -> getHWAttrAll ();
            intptr_t driver_id = heliosDriver -> GetDriverID ();

            UTL::Expression ee = UTL_VOID;
            UTL::Expression instr_pin_expr = UTL_VOID;

            for (int row = 0; row < num_instr_rows; ++row) {
                wfc_support.GetInstumentRowExpr (row, UTLWFCompilerSupport::IR_PINS, instr_pin_expr);
                if (instr_pin_expr != UTL_VOID) {
                    PinML pins = instr_pin_expr.GetPinValue ();
                    utl_IPinML ipins = UTL_GetInternalPinML (pins);
                    ipins.SetFilter(hw_attr);
                    Core::Resource res = ipins.GetFilteredTesterBusResource();
                    if (res.any() == true) {
                        if (mcl_handle == -1) {
                            mcl_handle = wfc_support.AllocateMclHandle();
                            HeliosTimingPtr->SetMclHandle(drv_type, instr_row_struct.Id, mcl_handle);
                        }
                        wfc_support.GetInstumentRowExpr (row, UTLWFCompilerSupport::IR_T0_FREQ, ee);
                        wfc_support.AddMarkerHardwareCell (mcl_handle, heliosDriver->GetTxHWType(), UTL::UTL_SERDES_PR_TIMING_MCL_EXEC, driver_id, (int) HELIOS::SV3D::SYS_DATA_RATE, instr_pin_expr, ee, instr_row_struct.Id);
                    }
                }
            }
            if ((ee != UTL_VOID) && (instr_pin_expr != UTL_VOID)) {
                wfc_support.AddMarkerHardwareCell (mcl_handle, heliosDriver->GetTxHWType(), UTL::UTL_SERDES_PR_TIMING_MCL_EXEC, driver_id, (int)HELIOS::SV3D::REG_USE_MODEL_SERDES, instr_pin_expr, ee, instr_row_struct.Id);
                wfc_support.AddMarkerHardwareCell (mcl_handle, heliosDriver->GetTxHWType(), UTL::UTL_SERDES_PR_TIMING_MCL_EXEC, driver_id, (int) HELIOS::SV3D::CLK_CMT_CHG, instr_pin_expr, ee, instr_row_struct.Id);
            }
        }
        else {
            status = false;
        }
    }
    else {
        status = false;
    }
    instr_row_struct.Result &= status;
}


//--------------------------------------------------------
// HeliosTimingMCLHandler
//--------------------------------------------------------
class HeliosTimingMCLHandler : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HeliosTimingMCLHandler () :
        UTL_PROPERTY_STRUCT_PINML (UTL::UTL_SERDES_PR_TIMING_MCL_EXEC,
                                   UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE))
    {
    }

    virtual ~HeliosTimingMCLHandler ()
    {
    }

    void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
};
    

//--------------------------------------------------------
// HeliosTimingMCLHandler::Write
//--------------------------------------------------------
void HeliosTimingMCLHandler::Write (const utl_IPinML &ipins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mcl_struct = (UTLMCLCallbackDataStruct &)value;
    HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
    if ((mcl_struct.Value.Valid()) && (HeliosTimingPtr != NULL))
        HeliosTimingPtr -> ExecTiming (mcl_struct.Id, ipins, mcl_struct.Value);
}


//-------------------------------------------------------------------------------
// HeliosStoredStateHandler
//-------------------------------------------------------------------------------

class HeliosStoredStateHandler : public UTL_PROPERTY_STRUCT
{
public:
    HeliosStoredStateHandler () : UTL_PROPERTY_STRUCT (UTL_SERDES_PR_SS_TASK,
                                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | 
                                                                                   UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS))
    {
    }

    virtual ~HeliosStoredStateHandler ()
    {
    }

    void Write(const UTL_GENERIC_STRUCT& value);
};


//-------------------------------------------------------------------------------
// HeliosStoredStateHandler::Write
//-------------------------------------------------------------------------------
void HeliosStoredStateHandler::Write (const UTL_GENERIC_STRUCT& value)
{
    UTL_SS_TASK_STRUCT &st = (UTL_SS_TASK_STRUCT &)value;
    int task = st.GetTask();
    unsigned int ssid = st.GetStoredStateId();
    HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
    if (HeliosTimingPtr != NULL) {
        bool result = HeliosTimingPtr -> ProcessSSEvent (task, ssid);
        st.SetResult(result);
    }
}

namespace {
    static Core::SitelessHwResource DriveOffsetLaneUsage; // TxGroup Resources with Drive Offset set; contains both TX_P & TX_N resources


    bool CheckDriveOffsetLicense (const utl_IPinML& ipins)
    {
        bool status = true;
        if (ipins.GetFilteredTesterBusResource().empty())
            return status;

        HELIOS_DRIVER *heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(ipins));

        utl_IPinML txPins(ipins);
        txPins.SetFilter(heliosDriver->GetTxHWType());
        if (txPins.GetFilteredTesterBusResource().empty())
            return status;

        // Step_1: Find number of license needed for LoadedSites
        // assigning to SitelessHwResource as reference removes Site awareness(changes to LOADED_SITES context)
        Core::SitelessHwResource loadedRsrcs(txPins.GetFilteredTesterBusResource()); 
        SV3DResourceConverter lanes(loadedRsrcs);
        Core::SitelessHwResource tempDriveOffsetLaneUsage(DriveOffsetLaneUsage);
        tempDriveOffsetLaneUsage |= lanes;

        // Step_2: Check License
        status = heliosDriver->CheckLicense("HS-TX-OFFSET", (tempDriveOffsetLaneUsage.getArraySize()));

        // Step_3: Update driveOffsetRsrcUsage for future validation
        if (status) {
            DriveOffsetLaneUsage = tempDriveOffsetLaneUsage;
        }

        return status;
    }
}

//-------------------------------------------------------------------------------
// HeliosDriveOffset - called by Serdes::SetDriveOffset
//-------------------------------------------------------------------------------
class HeliosDriveOffset : public UTL_PROPERTY_FLOAT_PM1D {
public:
    HeliosDriveOffset(HELIOS_DRIVER *heliosDvr, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
        UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_DRIVE_OFFSET,
                                 UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WRITE_ONLY        |
                                                            UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                            UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                 1 /* instance_num */, HELIOS_DRIVE_OFFSET_DEFAULT, idxr),
        heliosDriver(heliosDvr)
    {
    }

    bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
    void Write (const utl_IPinML& pins, const FloatM1D& value);

private:
    HELIOS_DRIVER *heliosDriver;
};

bool HeliosDriveOffset::Validate (const utl_IPinML& ipins, const FloatM1D& values) const {
    bool ret = true;
    if (values.AnyLess(0.0)) {
        utl_IPinML txPins (ipins);
        txPins.SetFilter (heliosDriver->GetTxHWType());
        utl_IPinMLIter pItr(txPins.Begin()); 
        utl_IRFloatM1DIter viter(values, pItr); 
        for(; !pItr.End(); pItr++) {
            if ((double)(*viter) < 0.0 ) {
                ret = false;
                std::stringstream errorDetail;
                errorDetail << "Unable to program DriveOffset for pins \"" << (UTL_GetPinMLFromPgid(ipins.GetPgid()).GetName());
                errorDetail << "\". The " <<  (heliosDriver->GetDriverName()) << " instrument allows only positive values.  However " << Cosmos::SecondsValue(*viter);
                errorDetail << " was requested for pin \"" << (pItr->GetPinName()) << "\".";
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorDetail.str().c_str());
                break;
            }
        }
    } 

    if (HeliosTiming::SerdesUsageModelCheck(ipins) == false) {
        // SetDriveOffset is being called when the contexts is digital use model
        std::stringstream errorDetail;
        errorDetail << "Error, SERDES.SetDriveOffset API cannot be called when the instrument is being used for the digital use model. The pins \"" << (UTL_GetPinMLFromPgid(ipins.GetPgid()).GetName());
        errorDetail << "\" for the " <<  (heliosDriver->GetDriverName()) << " instrument are currently in digital mode.";
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorDetail.str().c_str());
    }
 

    return ret;
}

void HeliosDriveOffset::Write (const utl_IPinML& pins, const FloatM1D& value) {
    utl_IPinML txPins(pins);
    txPins.SetFilter(heliosDriver->GetTxHWType());
    if (txPins.GetFilteredTesterBusResource().any()) {
        if (!CheckDriveOffsetLicense(txPins))
            return;
        

        RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();
        rt_manager.setDriveOffset (txPins, value);
        SetCache (txPins, value);
    }
}



//-------------------------------------------------------------------------------
// HeliosDigitalDriveOffset - called by HSI_WFCompiler to set pin timing
//-------------------------------------------------------------------------------
class HeliosDigitalDriveOffset : public UTL_PROPERTY_FLOAT_PM1D {
public:
    HeliosDigitalDriveOffset(HELIOS_DRIVER *heliosDvr, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
        UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_DIGITAL_DRIVE_OFFSET,
                                 UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WRITE_ONLY        |
                                                            UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                            UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                 1 /* instance_num */, HELIOS_DRIVE_OFFSET_DEFAULT, idxr),
        heliosDriver(heliosDvr)
    {
    }

    bool Validate (const utl_IPinML& pins, const FloatM1D& value) const;
    void Write (const utl_IPinML& pins, const FloatM1D& value);

private:
    HELIOS_DRIVER *heliosDriver;
};

bool HeliosDigitalDriveOffset::Validate (const utl_IPinML& ipins, const FloatM1D& values) const {
    bool ret = true;
    if (values.AnyLess(0.0)) {
        utl_IPinML txPins (ipins);
        txPins.SetFilter (heliosDriver->GetTxHWType());
        utl_IPinMLIter pItr(txPins.Begin()); 
        utl_IRFloatM1DIter viter(values, pItr); 
        for(; !pItr.End(); pItr++) {
            if ((double)(*viter) < 0.0 ) {
                ret = false;
                std::stringstream errorDetail;
                errorDetail << "Unable to program DriveOffset for pins \"" << (UTL_GetPinMLFromPgid(ipins.GetPgid()).GetName());
                errorDetail << "\". The " <<  (heliosDriver->GetDriverName()) << " instrument allows only positive values.  However " << Cosmos::SecondsValue(*viter);
                errorDetail << " was requested for pin \"" << (pItr->GetPinName()) << "\".";
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorDetail.str().c_str());
                break;
            }
        }
    }

    return ret;
}

void HeliosDigitalDriveOffset::Write (const utl_IPinML& pins, const FloatM1D& value) {
    utl_IPinML txPins(pins);
    txPins.SetFilter(heliosDriver->GetTxHWType());
    if (txPins.GetFilteredTesterBusResource().any()) {
        if (!CheckDriveOffsetLicense(txPins))
            return;

        RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();
        rt_manager.setDriveOffset (txPins, value);
        SetCache (txPins, value);
    }
}




//-------------------------------------------------------------------------------
// HeliosCalfileStatus
//-------------------------------------------------------------------------------
class HeliosCalfileStatus : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HeliosCalfileStatus() : UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_CALFILE_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                                                                 UTL_PROPERTY_WITHOUT_WRITE |
                                                                                                                 UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                                                 UTL_PROPERTY_WITHOUT_CACHE)) { }
    virtual ~HeliosCalfileStatus () { }
    void Read (const utl_IPinML &pins, UTL_GENERIC_STRUCT &value);
};

void HeliosCalfileStatus::Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &value)
{
    UTL_CalFileStatusStruct &CS = (UTL_CalFileStatusStruct &)value;

    struct stat stbuf;
    if (stat(CS.FileName, &stbuf) == -1) { // file not found
        CS.Result = false;
        return;
    }
    CS.Result = true;
}



//-------------------------------------------------------------------------------
// HeliosFixtureCalibration
//-------------------------------------------------------------------------------
class BaseHeliosFixtureCalibration : public UTL_PROPERTY_STRUCT_PINML
{
public:
    BaseHeliosFixtureCalibration (UTL_SERDES_PR propertyType, HELIOS_DRIVER *heliosDvr) : 
        UTL_PROPERTY_STRUCT_PINML (propertyType,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_VALIDATE |
                                                               UTL_PROPERTY_WITHOUT_CACHE)),
        heliosDriver(heliosDvr) { }

    virtual ~BaseHeliosFixtureCalibration () { }
    void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) {}
    void Read (const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value) {}
    void LoadToHW(const utl_IPinML &iPins,UTL::FloatM1D& Values, UTL::BoolM1D& PinStats);
    void ExecuteTDR(const utl_IPinML &iPins, UTL::BoolM1D& PinStats);
protected:
    HELIOS_DRIVER *heliosDriver;
};



class HeliosFixtureCalibration : public BaseHeliosFixtureCalibration
{
public:
    HeliosFixtureCalibration (HELIOS_DRIVER *heliosDvr) : BaseHeliosFixtureCalibration(UTL_SERDES_PR_CAL_FIXTURE, heliosDvr)
    {
    }

    virtual ~HeliosFixtureCalibration () { }
    void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
    void Read (const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value);
};

class HeliosPhasedFixtureCalibration : public BaseHeliosFixtureCalibration
{
public:
    HeliosPhasedFixtureCalibration (HELIOS_DRIVER *heliosDvr) : BaseHeliosFixtureCalibration(UTL_SERDES_PR_PHASED_FIXTURE_CAL, heliosDvr)
    {
    }

    virtual ~HeliosPhasedFixtureCalibration () { }
    void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
    void Read (const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value) {}
};


void BaseHeliosFixtureCalibration::LoadToHW(const utl_IPinML &iPins,UTL::FloatM1D& Values, UTL::BoolM1D& PinStats)
{
    utl_IPinML txPins(iPins);
    txPins.SetFilter(heliosDriver->GetTxHWType());  // RX pins are ignored from fixture calibration
    
    std::map <Core::SitelessHwResource, unsigned int> fixtureCalValues; // indexed by lane, contains user trace lengths delays (P and N are averaged)
    utl_IPinMLIter pinIter;
    utl_IRFloatM1DIter dataItr (Values, pinIter);
    for (pinIter = txPins.Begin(); !pinIter.End(); ++pinIter) {
        Core::SitelessHwResource lane(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()));
        std::map <Core::SitelessHwResource, unsigned int>::iterator iter = fixtureCalValues.find (lane);
	if ((*dataItr < -1e-6) || (*dataItr > 1e-6)) {
	    // invalid value set PinStats false
	    PinStats[(*pinIter).GetSite()][(*pinIter).GetPinIndex()] = false;
	}
	else {

	    if (iter == fixtureCalValues.end()) {
		fixtureCalValues.insert (std::pair<Core::SitelessHwResource, unsigned int>(lane, ((*dataItr)*1e15))); // assign the value in femto seconds
	    }
	    else {
		unsigned ave_value = (iter->second + ((*dataItr)*1e15))/2;
		iter->second = ave_value;
	    }
	}
    }
    RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();
    rt_manager.submitFixtureCalibration (fixtureCalValues);
}

void BaseHeliosFixtureCalibration::ExecuteTDR(const utl_IPinML &iPins, UTL::BoolM1D& PinStats)
{
    utl_IPinML pins(iPins);
    const utl_HWAttr hw_attr = heliosDriver -> getHWAttrAll ();
    pins.SetFilter(hw_attr);

    std::stringstream errorDetail;
    errorDetail << "Unable to perform Fixture Calibration for pins: ";
    int num_errors = 0;

    for (utl_IPinMLIter pinIter=pins.Begin(); !pinIter.End(); ++pinIter) {
        if (PinStats[(*pinIter).GetSite()][(*pinIter).GetPinIndex()] == true) {
            if (num_errors != 0)
                errorDetail << ", ";
            errorDetail << pinIter->GetPinName() << " (Site: " << pinIter->GetSite() << ", Slot: " << pinIter->GetBoardSlot() << ") ";
            if (num_errors == 5) {
                errorDetail << ", ... etc. ";
                break;
            }
            num_errors++;
        }
    }
    if (num_errors != 0) {
        errorDetail << "The " << (heliosDriver->GetDriverName()) << " instrument does not support measuring the Adapterboard trace propagation delay values automatically. ";
        errorDetail << "Instead, the user can supply Adapterboard trace propagation delay values via the Calibration interface of the Adapterboard object. ";
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorDetail.str().c_str());
    }
}

void HeliosFixtureCalibration::Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
{
    UTL_CalibrateFixtureStruct &calStruct = (UTL_CalibrateFixtureStruct &)value;
    LoadToHW(iPins, calStruct.Values, calStruct.PinStats);
} 

void HeliosFixtureCalibration::Read (const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value)
{
    UTL_CalibrateFixtureStruct &CalStruct = (UTL_CalibrateFixtureStruct &)value;
    ExecuteTDR(iPins, CalStruct.PinStats);
}

void HeliosPhasedFixtureCalibration::Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
{
    UTL_PhasedFixtureCalStruct &calStruct = (UTL_PhasedFixtureCalStruct &)value;
    switch (calStruct.Task) {
    case FIXTURE_CAL_REQUIREMENTS: {
	std::vector taskList = {FixtureCalExecuteTDR, FixtureCalLoadToHW, FixtureCalCheckErrors};
	calStruct.RequiredPhases[std::string(LTXC::UTL_PHX_DIGITAL_TYPE_HSI)] = taskList;
    }
	break;
    case FIXTURE_CAL_TDR:
	ExecuteTDR(iPins, calStruct.PinStats);
	break;
    case FIXTURE_CAL_LOAD_HW:
	LoadToHW(iPins, calStruct.Values, calStruct.PinStats);
	break;
    default:
	break;

    }
} 

//-------------------------------------------------------------------------------
// HeliosDataRate
//-------------------------------------------------------------------------------
class HeliosDataRate : public UTL_PROPERTY_STRUCT {
public:
    HeliosDataRate (HELIOS_DRIVER * heliosDrv) :
        UTL_PROPERTY_STRUCT (UTL_SERDES_PR_DATA_RATE,
                            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                        UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                        UTL_PROPERTY_WITHOUT_LOCAL_SS)),
        heliosDriver(heliosDrv)
    {
    }
    bool Validate (const UTL_GENERIC_STRUCT&) const;
    void Write(const UTL_GENERIC_STRUCT&);
private:
    HELIOS_DRIVER *heliosDriver;
};

bool HeliosDataRate::Validate (const UTL_GENERIC_STRUCT &value) const
{
    const UTL_SERDES_DATA_RATE_STRUCT& st = (const UTL_SERDES_DATA_RATE_STRUCT &)value;
    utl_IPinML ipins = UTL_GetInternalPinML(st.Pins);
    ipins.SetFilter(heliosDriver->GetTxHWType());
    const Core::Resource res(ipins.GetFilteredTesterBusResource());
    HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
    if ((st.Value.Valid())  && (HeliosTimingPtr != NULL)) {
        if (HeliosTimingPtr -> ValidDataRate (res, st.Value))
            return true;
    }
    return false;
}
//---------------------------------------------------------------------------
void HeliosDataRate::Write(const UTL_GENERIC_STRUCT &value)
{
    const UTL_SERDES_DATA_RATE_STRUCT& st = (const UTL_SERDES_DATA_RATE_STRUCT &)value;
    utl_IPinML ipins = UTL_GetInternalPinML(st.Pins);
    ipins.SetFilter(heliosDriver->GetTxHWType());
    const Core::Resource res(ipins.GetFilteredTesterBusResource());
    HeliosTiming *HeliosTimingPtr = HeliosTiming::GetInstance();
    if ((st.Value.Valid())  && (HeliosTimingPtr != NULL)) {
        HeliosTimingPtr -> StageDataRate(SV3DResourceConverter(res), st.Value);
        HeliosTimingPtr -> ExecDataRate();
    }
}


void HELIOS_DRIVER::ClearDriveOffsetUsage ()
{
    DriveOffsetLaneUsage.clear();
}

//-------------------------------------------------------------------------------

void HELIOS_DRIVER::InitializeTiming()
{
    propMgr = GetPropertyManager();
    RegisterProperty (new HeliosTimingInterpreter (this));
    RegisterProperty (new HeliosTimingMCLHandler ());
    RegisterProperty (new HeliosStoredStateHandler ());
    RegisterProperty (new HeliosDriveOffset (this, GetLaneIndexer()));
    RegisterProperty (new HeliosDigitalDriveOffset (this, GetLaneIndexer()));
    RegisterProperty (new HeliosCalfileStatus ());
    RegisterProperty (new HeliosFixtureCalibration (this));
    RegisterProperty (new HeliosPhasedFixtureCalibration(this));
    RegisterProperty (new HeliosDataRate(this));    
    ClearDriveOffsetUsage();
}

//-------------------------------------------------------------------------------
