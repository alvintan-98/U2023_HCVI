//-----------------------------------------------------------------------------
//
// This header file declares all the functions that we can call to publish
// program events.
//
// The Uxi component depends on the Core component, but we cannot have a
// dependency the other way. So nothing in core can #include any header file
// from /vobs/ui/uii.
//
// Instead this file, which lives in the Core component and is included by the
// Uxi runtime code, defines the minimal interface between the components.
//
//-----------------------------------------------------------------------------

#include "evxa/EVX_Types.hxx"

#pragma once

namespace UTL
{
    class DatalogParametric;
    class DatalogParametricArray;
    class DatalogFunctional;
    class DigitalPatternInfoStruct;
}

namespace LTXC
{
namespace Uipc
{
    class Servant;
}

namespace Uxi
{
    // can't use LTXC::Uxi::FileStatus because of circular component dependencyConfiguration
    // Also, ProgramEventsData.idl has to be kept standalone to send Uipc data.
    // Make sure this enum stays in sync with LTXC::Uxi::FileStatus
    enum FileChangeType
    {
        Opened,
        Modified,
        Closed,
        Renamed,
        ClosedAndRenamed
    };

    Uipc::Servant *getProgramEventsPublisher();

    void lotStartProgramEvent();
    void runStartProgramEvent();
    void runSummaryProgramEvent();
    void startOfTestProgramEvent();
    void endOfTestProgramEvent(int array_size, int *sites, int *serial,
                               int *sw_bin, int *hw_bin, int *pass);
    void testerOsProgramEvent();
    void testProgramLoadEvent(bool isLoad, bool isStart);
    void fileChangeEvent(FileChangeType changeType, int dlogSlot, const std::string & filename, const std::string & newFilename);
    void configurationEvent();
    
    // Precondition: Test isDatalogSubscribed and datalogPassesFilter first before calling parametricTest()
    void testData(const UTL::DatalogParametric &);
    void testData(const UTL::DatalogParametricArray &);
    void testData(const UTL::DatalogFunctional &);
    // Returns true if there are any clients for datalog events
    bool isDatalogSubscribed();
}
}

