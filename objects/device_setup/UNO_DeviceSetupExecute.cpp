#include "UNO_DeviceSetup.h"
#include "UNO_DeviceSetupResolve.h"
#include "UTL_UTest.h"
#include "WriteDebugLog.h"
#include "UNO_Shmoo.h"

UNO_DeviceSetup::~UNO_DeviceSetup()
{
    inDestruct = true;
    int numRows = getNumRows();
    for (int idx = 0; idx < numRows; ++idx)
        deleteRow(idx);
    rows.Zap();

    int numBlocks = getNumBlocks();
    for (int idx = 0; idx < numBlocks; ++idx)
        delete setupCache[idx].dref();
    setupCache.Zap();

    displayNameString.free();
#ifdef PHASE_EXEC_LIB
    delete deviceSetupResolver; // in virtual memory
#endif
}


#ifdef PHASE_EXEC_LIB
#include "TestProg.hxx"

using namespace stgcore;
namespace {
    void WriteDeviceSetupDebugLog(UNO_DeviceSetup* deviceSetup)
    {
        std::stringstream strm;
        if (UUT_Block::BreakpointContext::section == UUT_Block::Section::Setup)
            strm << "Setup: ";
        else if (UUT_Block::BreakpointContext::section == UUT_Block::Section::ExitSetup)
            strm << "Exit: ";
        else
            return;

        std::string dSetupName = (deviceSetup && deviceSetup->GetDisplayName() ? "\"" + std::string(deviceSetup->GetDisplayName()) + "\"" : "");
        strm << dSetupName;
        if (DebugLog::WriteDebugLog(strm.str(), DebugLog::IndentionLevel::Indent1) == false)
            UTL_ReportWarning("Failed to write to Debug IO Stream");
    }
}

boolean UNO_DeviceSetup::ExecPrep__vtl()
{
    // Internal-only timer
    Region_Timer rt("UNO_DeviceSetup::ExecPrep__vtl", __FILE__, __LINE__, this);

    boolean rval = TRUE;
    //
    // if we need to rebuild the cache, and there was no previous error
    if (!needCacheRebuildTracker.IsCurrent() && !needCacheRebuildTracker.HasError())
    {
        // rebuild the cache
        rval = resolve() ? TRUE : FALSE;

        if (rval)
        {
            needCacheRebuildTracker.MakeCurrent();
            guiResolveTracker.MakeCurrent();
        }
        else
        {
            needCacheRebuildTracker.FlagError();
            needDriverPrepTracker.FlagError();
            return rval;
        }
    }
    //
    // If we need to update the block caches and there was no previous error
    if ((!needDriverPrepTracker.IsCurrent() || UNO_Shmoo::IsExecutingShmoo())
        && !needDriverPrepTracker.HasError())
    {
        // rebuild the block caches
        rval = resolver()->prepDrivers() ? TRUE : FALSE;

        if (rval)
            needDriverPrepTracker.MakeCurrent();
        else
            needDriverPrepTracker.FlagError();
    }
    return rval;
}

boolean UNO_DeviceSetup::Execute__vtl()
{
    // User-level timer
    ProfilerTimer pt("DeviceSetup execution", __FILE__, __LINE__, this);

    boolean successful = TRUE;

    if (needCacheRebuildTracker.HasError() || needDriverPrepTracker.HasError())
    {
        UTL_UTest* utest = GetUTest();
        std::string errorMessage;
        if (utest)
        {
            errorMessage = std::string("Failed to execute TestGroup \"")
                + utest->GetDisplayName() +"\" with DeviceSetup \""
                + GetDisplayName() + "\".  One or more resolve errors were "
                + "detected within the DeviceSetup object.  Refer to prior "
                + "advisory messages for details.";
        }
        else
        {
            errorMessage = std::string("Failed to execute DeviceSetup \"")
                + GetDisplayName() + "\".  One or more resolve errors were "
                + "detected within the DeviceSetup object.  Refer to prior "
                + "advisory messages for details.";
        }
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorMessage.c_str());
        successful = FALSE;
        return successful;
    }

    if ((getNumBlocks() == 0 && getNumRows() > 0) || !needDriverPrepTracker.IsCurrent()
        || UNO_Shmoo::IsExecutingShmoo())
    {
        if (!ExecPrep__vtl())
        {
            UTL_UTest* utest = GetUTest();
            std::string errorMessage;
            if (utest)
            {
                errorMessage = std::string("Failed to execute TestGroup \"")
                    + utest->GetDisplayName() +"\" with DeviceSetup \""
                    + GetDisplayName() + "\".  One or more resolve errors were "
                    + "detected within the DeviceSetup object.  Refer to prior "
                    + "advisory messages for details.";
            }
            else
            {
                errorMessage = std::string("Failed to execute DeviceSetup \"")
                    + GetDisplayName() + "\".  One or more resolve errors were "
                    + "detected within the DeviceSetup object.  Refer to prior "
                    + "advisory messages for details.";
            }
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorMessage.c_str());
            successful = FALSE;
            return successful;
        }
    }

    if (EV_CURTP->GetDebugLogEnable() && getNumBlocks() > 0)
        WriteDeviceSetupDebugLog(this);

    successful = resolver()->execDrivers();

    if (!successful)
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Driver execution failed.");

    return successful;
}

/// @brief Get an indexed row of the DeviceSetup Object
///
/// @return Returns a const pointer to the indexed row member value.
const UNO_DeviceSetupRow* UNO_DeviceSetup::getRowConst(int row) const
{
    if (row >= 0 && row < getNumRows())
        return rows[row].dref();
    return nullptr;
}

/// @brief Ensure that the resolver of a UNO_DeviceSetup object is properly
/// allocated or throw a runtime error.
///
/// @return Returns a pointer to the allocated object.
DeviceSetupResolve::DeviceSetupResolver* UNO_DeviceSetup::resolver()
{
    if (deviceSetupResolver == nullptr)
    {
        deviceSetupResolver = new DeviceSetupResolve::DeviceSetupResolver(*this);
        if (deviceSetupResolver == nullptr)
        {
            throw std::runtime_error("Could not allocate DeviceSetupResolver.");
        }
    }

    return deviceSetupResolver;
}


#endif

