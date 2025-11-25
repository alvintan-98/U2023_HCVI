// ***************************************************************************** 
// phx_digital_flags.cpp
// This is the physical driver for the flags syntax of the Phoenix digital. 
// ***************************************************************************** 

#include "UnisonDriver.h"
#include "phx_digital.h"
#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTLBurstSupport.h"
#include "vector"
#include "stack"
#include "phx_event_folder_manager.h"
#include <ctime>
#include "dev/UTLPatSetupSupport.h" // for UTLDigitalSetupSupport

static UTL_PROPERTY_MANAGER *pMan = NULL;

using namespace LTXC;
namespace {
    const Cosmos::PooledString _psTestResume("TestResume");
    const Cosmos::PooledString _psTestFrame("Frame");
}

// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = 0;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        if ((RD != false) || (WR != false))
        {
            std::cout << "error!! with RD = " << RD << ", WR = " << WR << ", CO = " << CO << std::endl;
        }
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "The Round property method is no longer supported.",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 

class PHX_FL_GEXEC : public UTL_PROPERTY_STRUCT
{
public:
    PHX_FL_GEXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_GEXEC, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Counter, SimulatedValue)
void PHX_FL_GEXEC::Read(UTL_GENERIC_STRUCT & value)
{
    // Step 1: Type cast the input struct to actual type
    UTL_DigitalFlagStruct& st = (UTL_DigitalFlagStruct&) value;
    st.ValueM = 0; // Set the default value for return counter
    // Step 2: Identify the digital type driver which will return the result
    UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    const UTL::PinML burstPins = (setupSupport.GetNumDigitalSlices() > 1) ? setupSupport.GetPins(setupSupport.GetReferenceSlice()) : setupSupport.GetPatternPins();
    if (burstPins.ValidGroup() == false)
        return;
    UTL_PIN2DRIVER_LIST drivers;
    pMan->GetDrivers(DIGITAL_PR_DT_FL_GEXEC, burstPins, drivers);
    if (drivers.size() == 0) {
        // No digital type drivers to call. Simply return.
        return;
    }
    // Step 3: Create simple struct for passing to digital type driver
    UTL_RD_COUNTER_STRUCT dt_st(st.Counter, st.ValueM);
    // Step 4: Call the digital type driver(s) for getting the flag status
    // Only ask first digital type driver to get the flag status result
    pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_FL_GEXEC, dt_st, UTL_PIN2DRIVER_LIST (1, drivers[0]));
}

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 

class PHX_FL_FVAL : public UTL_PROPERTY_STRUCT
{
public:
    PHX_FL_FVAL () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_FVAL, 
                        GetUsageFlags(true, true, true, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

// ReadFlag(Flag)
void PHX_FL_FVAL::Read(UTL_GENERIC_STRUCT& value)
{
    // Step 1: Type cast the input struct to actual type
    UTL_DigitalFlagStruct& st = (UTL_DigitalFlagStruct&) value;
    st.ValueBoolM = false; // Set the default value for return status
    // Step 2: Identify the digital type driver which will return the result
    UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    const UTL::PinML burstPins = ((setupSupport.GetNumDigitalSlices() > 1) && (st.Flag != DIGITAL_FLAG_FAIL)) ? setupSupport.GetPins(setupSupport.GetReferenceSlice()) : setupSupport.GetPatternPins();   
    if (burstPins.ValidGroup() == false)
        return;
    UTL_PIN2DRIVER_LIST drivers;
    pMan->GetDrivers(DIGITAL_PR_DT_FL_FVAL, burstPins, drivers);
    if (drivers.size() == 0) {
        // No digital type drivers to call. Simply return default value.
        return;
    }

    if (st.Flag == DIGITAL_FLAG_FAIL) {
        // Ask all digital type drivers to get the fail flag status result
        // Step 3: Create template based struct for passing to digital type drivers
        UTL_FLAG_STRUCT dt_st(st);
        // Step 4: Call the digital type driver(s) for getting the flag status
        pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_FL_FVAL, dt_st, drivers);
        // Step 5: Merge the per digital type driver result values
        std::map<UTL_DRIVER*, UTL_DT_RD_FLAG_STRUCT>& resmap = dt_st.GetResultStructMap();
        std::map<UTL_DRIVER*, UTL_DT_RD_FLAG_STRUCT>::iterator miter = resmap.begin();
        if (resmap.size() >= 1) {
            st.ValueBoolM = miter->second.Value; // Set the value from first digital type
            ++miter; // Skip the first DT status
            // For DT >=2 merge the status, update return status per site
            for (; miter != resmap.end(); ++miter) {
                // merge the status from each digital type iterator
                BoolM& dt_Value = miter->second.Value;
                st.ValueBoolM |= dt_Value;
            }
        }
    }
    else {
        // Only ask first digital type driver to get the flag status result
        UTL_PIN2DRIVER_LIST firstDriver;
        firstDriver.push_back(drivers[0]);
        // Step 3: Create template based struct for passing to digital type drivers
        UTL_FLAG_STRUCT dt_st(st);
        // Step 4: Call the digital type driver(s) for getting the flag status
        pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_FL_FVAL, dt_st, firstDriver);
        // Step 5: Get the result from the identified digital type driver
        UTL_DRIVER *dtDrv = firstDriver[0].Driver;
        std::map<UTL_DRIVER*, UTL_DT_RD_FLAG_STRUCT> &resmap = dt_st.GetResultStructMap();
        st.ValueBoolM = resmap[dtDrv].Value;
    }
}

// SetFlag(Flag, Value)
void PHX_FL_FVAL::Write(const UTL_GENERIC_STRUCT & value)
{
    Core::TesterBus::ThreadInfo &tInfo(Core::TesterBusIf().getThreadInfo());
    Core::HWContext &hwc(tInfo.getHWContext());

    // Step 1: Type cast the input struct to actual type
    UTL_DigitalFlagStruct& st = (UTL_DigitalFlagStruct&) value;
    // Step 2: Identify the digital type driver which will return the result
    UTLDigitalSetupSupport setup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    const UTL::PinML burstPins(setup.GetPatternPins());
    if (burstPins.ValidGroup() == false)
        return;
    UTL_PIN2DRIVER_LIST drivers;
    pMan->GetDrivers(DIGITAL_PR_DT_FL_FVAL, burstPins, drivers);
    if (drivers.size() == 0) {
        // No digital type drivers to call. Simply return.
        return;
    }
    // Step 3: Create template based struct for passing to digital type drivers
    UTL_FLAG_STRUCT dt_st(st);
    // Step 4: Call the digital type driver(s) for setting the flag status
    pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_FL_FVAL, dt_st, drivers);
    // Step 5: Fire the resume() event so all digital type drivers gets updated

    const char * evntName = PhxEventFolderMgr::Instance()->GetSysEvtFolderName();
    const Core::EventFolder *digEvents = tInfo.findEventFolder(evntName);
    if (digEvents) {
        utl_IPinML iPins = UTL_GetInternalPinML(burstPins);
        const Core::Resource &iPinsRsrc(iPins.GetFilteredTesterBusResource());
        Core::HWContext::ResourcePusher pushit(hwc, iPinsRsrc);

        // Generate test Resume event.
        if (setup.GetNumDigitalSlices() > 1)        // In MTD
            digEvents->getMessage(_psTestFrame).generateEvent(hwc);
        else
            digEvents->getMessage(_psTestResume).generateEvent(hwc);

        // The data sequence unconditionally adds Sync at the end of user statements,
        // hence during data sequencer recording, we do not need the following additional wait.
        if (!UTL_DataSeqManager::getInstance().IsSeqRecording())
            hwc.usDelay().wait(); // Wait for bus write.
    }
    else {
        char msgBuf[512];
        sprintf(msgBuf,"PHX_FL_FVAL:Write: Trigger Event Folder: \"%s\"is empty. Internal Logic Error.", evntName);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msgBuf, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

// Validate(Flag, Value)
bool PHX_FL_FVAL::Validate(const UTL_GENERIC_STRUCT & value) const
{
    if (!UTL_DataSeqManager::getInstance().IsSeqRecording()) {
        UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
        bool hasHardwareMultisite = peAccess.HasHardwareMultisite();

        UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
        if (!hasHardwareMultisite) {
            if (pValue->DataBoolM != true && pValue->DataBoolM != false) {  // catches mixed values across sites
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SetFlag(Flag, Value): Illegal to have different values per site.");
                return false;
            }
        }
    }

    return true;
}

// ***************************************************************************** 

class PHX_FL_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    PHX_FL_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_EXEC, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// ReadFlag (Pins, Flag)
void PHX_FL_EXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalFlagS Flag = pValue->Flag;
    pValue->ValueBoolM1D = false;

    switch (Flag) {
        case DIGITAL_FLAG_FAIL:
        case DIGITAL_FLAG_USEQ_F1:
        case DIGITAL_FLAG_USEQ_F2:
        case DIGITAL_FLAG_USEQ_F3:
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadFlag(Pins, Flag): Invalid flag type.");
            return;
    }
    pMan->GetProperty(DIGITAL_PR_DT_FL_EXEC, pValue->Pins, value);
}

// *****************************************************************************

class PHX_FL_WVAL : public UTL_PROPERTY_STRUCT
{
public:
    PHX_FL_WVAL () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_WVAL, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// WaitForFlag(Flag, Value)
void PHX_FL_WVAL::Read(UTL_GENERIC_STRUCT & value)
{
    // Step 1: Type cast the input struct to actual type
    UTL_DigitalFlagStruct& st = (UTL_DigitalFlagStruct&) value;
    st.ValueBoolM = false; // Set the default value for return status
    // Step 2: Identify the digital type driver which will return the result
    UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    const UTL::PinML burstPins = setupSupport.GetPatternPins();
    if (burstPins.ValidGroup() == false)
        return;
    UTL_PIN2DRIVER_LIST drivers;
    pMan->GetDrivers(DIGITAL_PR_DT_FL_WVAL, burstPins, drivers);
    if (drivers.size() == 0) {
        // FIXME: No digital type drivers to call. Simply return.
        return;
    }
    DigitalFlagS Flag = st.Flag;
    switch (Flag) {
        case DIGITAL_FLAG_CPU:
        case DIGITAL_FLAG_F1:
        case DIGITAL_FLAG_F2:
        case DIGITAL_FLAG_F3:
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "WaitForFlag(Flag, Value): Invalid flag type.");
            return;
    }
    // Step 3: Create simple struct for passing to digital type driver
    UTL_WAIT_FLAG_STRUCT g_st(st);
    // Step 4: Call the digital type driver(s) for getting the flag status
    pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_FL_WVAL, g_st, drivers);
    // Step 5: Merge the per digital type driver result values
    std::map<UTL_DRIVER*, UTL_DT_WAIT_FLAG_STRUCT>& resmap = g_st.GetResultStructMap();
    std::map<UTL_DRIVER*, UTL_DT_WAIT_FLAG_STRUCT>::iterator miter = resmap.begin();
    if (resmap.size() >= 1) {
        st.ValueBoolM = miter->second.Result; // Set the value from first digital type
        ++miter; // Skip the first DT status
        // For DT >=2 merge the status, update return status per site
        for (; miter != resmap.end(); ++miter) {
            // merge the status from each digital type iterator
            BoolM& dt_Result = miter->second. Result;
            st.ValueBoolM |= dt_Result;
        }
    }
}

// *****************************************************************************

class PHX_FL_PCNTR : public UTL_PROPERTY_STRUCT
{
public:
    PHX_FL_PCNTR () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_PCNTR, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Pins, Counter, SimulatedValue) 
void PHX_FL_PCNTR::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    pMan->GetProperty(DIGITAL_PR_DT_FL_PCNTR, pValue->Pins, value);
}

// ***************************************************************************** 

void DIGITAL_PHX_DRIVER::InitializeFlags()
{
    pMan = GetPropertyManager();

    RegisterProperty (new PHX_FL_GEXEC ());
    RegisterProperty (new PHX_FL_FVAL ());
    RegisterProperty (new PHX_FL_EXEC ());
    RegisterProperty (new PHX_FL_WVAL ());
    RegisterProperty (new PHX_FL_PCNTR ());
}                               
