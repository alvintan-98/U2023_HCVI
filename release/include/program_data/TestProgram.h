#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "Expression.h"
#include "References.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class TestProgram_ResolveAndLoad
    {
        ResolveOnLoad,   // Timing, pin groups, and focus calibration are unconditionally resolved when the program is loaded
        ResolveOnDemand, // Timing, pin groups, and focus calibration are not resolved until used
    };
    template <>
    TestProgram_ResolveAndLoad from_string<TestProgram_ResolveAndLoad>(const std::string& label);
    std::string                to_string(TestProgram_ResolveAndLoad);
    std::ostream&              operator<<(std::ostream&, TestProgram_ResolveAndLoad);
    template <>
    std::map<std::string, TestProgram_ResolveAndLoad> getMap<TestProgram_ResolveAndLoad>();

    enum class TestProgram_DiagnosticMode
    {
        DeviceProgram,
        CheckerProgram,
        Verification,
        SupportDiagnostic,
        Diagnostic,
        DualDiagnostic,
        UDSBoardUser,
        UDSEngDev,
    };
    template <>
    TestProgram_DiagnosticMode from_string<TestProgram_DiagnosticMode>(const std::string& label);
    std::string                to_string(TestProgram_DiagnosticMode);
    std::ostream&              operator<<(std::ostream&, TestProgram_DiagnosticMode);
    template <>
    std::map<std::string, TestProgram_DiagnosticMode> getMap<TestProgram_DiagnosticMode>();

    enum class TestProgram_DatalogMode
    {
        Immediate, // Test data is output immediately upon performing test
        Buffered,  // Test data is buffered in memory until the program finishes then data for all tests is output
    };
    template <>
    TestProgram_DatalogMode from_string<TestProgram_DatalogMode>(const std::string& label);
    std::string             to_string(TestProgram_DatalogMode);
    std::ostream&           operator<<(std::ostream&, TestProgram_DatalogMode);
    template <>
    std::map<std::string, TestProgram_DatalogMode> getMap<TestProgram_DatalogMode>();

    enum class TestProgram_DatalogType
    {
        Production, // Normal production datalog
        InlineQA,   // Datalog produced during the execution of Inline QA, as set up in the LimitTable Editor
    };
    template <>
    TestProgram_DatalogType from_string<TestProgram_DatalogType>(const std::string& label);
    std::string             to_string(TestProgram_DatalogType);
    std::ostream&           operator<<(std::ostream&, TestProgram_DatalogType);
    template <>
    std::map<std::string, TestProgram_DatalogType> getMap<TestProgram_DatalogType>();

    enum class TestProgram_LotSummary
    {
        Sublot, // SubLot summary
        Lot,    // Full SubLot and Lot summary
    };
    template <>
    TestProgram_LotSummary from_string<TestProgram_LotSummary>(const std::string& label);
    std::string            to_string(TestProgram_LotSummary);
    std::ostream&          operator<<(std::ostream&, TestProgram_LotSummary);
    template <>
    std::map<std::string, TestProgram_LotSummary> getMap<TestProgram_LotSummary>();

    enum class TestProgram_ReportSummary
    {
        Final,   // Upon report, summary is generated and all counters are cleared
        Partial, // Upon report, summary is generated but no counters are cleared
    };
    template <>
    TestProgram_ReportSummary from_string<TestProgram_ReportSummary>(const std::string& label);
    std::string               to_string(TestProgram_ReportSummary);
    std::ostream&             operator<<(std::ostream&, TestProgram_ReportSummary);
    template <>
    std::map<std::string, TestProgram_ReportSummary> getMap<TestProgram_ReportSummary>();

    enum class IOStreamType
    {
        XtermIO,
        EmacsIO,
        PrinterIO,
        FileIO,
        DataViewIO,
        TliIO,
        UtliIO,
        SocketIO,
        UsocketIO,
        StreamIO,
    };
    template <>
    IOStreamType  from_string<IOStreamType>(const std::string& label);
    std::string   to_string(IOStreamType);
    std::ostream& operator<<(std::ostream&, IOStreamType);
    template <>
    std::map<std::string, IOStreamType> getMap<IOStreamType>();

    enum class IOStreamStream
    {
        Stdout             = static_cast<int>(0x1),      // Stdout stream
        BootupMessage      = static_cast<int>(0x2),      // Unison bootup messages
        Stderr             = static_cast<int>(0x8),      // Stderr stream
        Summary            = static_cast<int>(0x10),     // Datalog summary messages
        WaferMap           = static_cast<int>(0x20),     // WaferMap messages
        Characterization   = static_cast<int>(0x40),     // Characterization messages
        ExtendedValidation = static_cast<int>(0x80),     // ExtendedValidation messages
        Stdin              = static_cast<int>(0x800),    // Stdin stream
        DefaultDatalog     = static_cast<int>(0x1000),   // Default datalog messages
        ClientDefault      = static_cast<int>(0x2000),   // Client default
        UserDatalog9       = static_cast<int>(0x4000),   // User set Datalog Stream
        UserDatalog8       = static_cast<int>(0x8000),   // User set Datalog Stream
        UserDatalog7       = static_cast<int>(0x10000),  // User set Datalog Stream
        UserDatalog6       = static_cast<int>(0x20000),  // User set Datalog Stream
        UserDatalog5       = static_cast<int>(0x40000),  // User set Datalog Stream
        UserDatalog4       = static_cast<int>(0x80000),  // User set Datalog Stream
        UserDatalog3       = static_cast<int>(0x100000), // User set Datalog Stream
        UserDatalog2       = static_cast<int>(0x200000), // User set Datalog Stream
        UserDatalog1       = static_cast<int>(0x400000), // User set Datalog Stream
        UserDatalog0       = static_cast<int>(0x800000), // User set Datalog Stream
    };
    template <>
    IOStreamStream from_string<IOStreamStream>(const std::string& label);
    std::string    to_string(IOStreamStream);
    std::ostream&  operator<<(std::ostream&, IOStreamStream);
    template <>
    std::map<std::string, IOStreamStream> getMap<IOStreamStream>();

    enum class TestIdMode
    {
        Concatenate, // Concatenate string
        Add,         // Increment Test id
    };
    template <>
    TestIdMode    from_string<TestIdMode>(const std::string& label);
    std::string   to_string(TestIdMode);
    std::ostream& operator<<(std::ostream&, TestIdMode);
    template <>
    std::map<std::string, TestIdMode> getMap<TestIdMode>();

    class TestProgram_DatalogAttribute
    {
    public:
        Field<std::string> name;  // Name of attribute
        Field<bool>        value; // Value to assign to named attribute

        TestProgram_DatalogAttribute();
        TestProgram_DatalogAttribute(TestProgram_DatalogAttribute const& other) = default;
        TestProgram_DatalogAttribute& operator=(TestProgram_DatalogAttribute const& other) = default;
        virtual ~TestProgram_DatalogAttribute();

        virtual bool operator==(TestProgram_DatalogAttribute const& rhs) const;
        virtual bool operator!=(TestProgram_DatalogAttribute const& rhs) const;
        virtual bool operator<(TestProgram_DatalogAttribute const& rhs) const;

        virtual void         initialize();                                                   // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestProgram_DatalogAttribute const&); // ostream operator
    };

    class TestProgram_DatalogObject
    {
    public:
        Field<std::string>                               method;        // Name of the datalog method
        Field<std::string>                               format;        // Format for the output stream as one defined in the method(eg, ASCII, STDF, STDFV4, File, Stream)
        Field<TestProgram_DatalogMode>                   mode;          // Datalog mode
        Field<Expression>                                datalogFilter; // Controls datalogging. Must be empty or evaluate to one of: Dlog:FilterOn, Dlog:FailOnly, or Dlog:FilterOff
        Field<int>                                       samplingSize;  // Datalog sample frequency - only datalog every 'samplingSize' program executions
        Field<Expression>                                testIdFilter;  // Single-quoted string expression with comma separated Test IDs or range of IDs to datalog
        Field<Expression>                                fileFrequency; // How often datalog files get created. Must resolve to one of: Session, Lot, SubLot, or Wafer
        Field<std::string>                               destination;   // File or printer name
        std::vector<Field<TestProgram_DatalogAttribute>> attributes;    // List of datalog attributes dictated by method
        Field<TestProgram_DatalogType>                   type;          // Datalog type

        TestProgram_DatalogObject();
        TestProgram_DatalogObject(TestProgram_DatalogObject const& other) = default;
        TestProgram_DatalogObject& operator=(TestProgram_DatalogObject const& other) = default;
        virtual ~TestProgram_DatalogObject();

        virtual bool operator==(TestProgram_DatalogObject const& rhs) const;
        virtual bool operator!=(TestProgram_DatalogObject const& rhs) const;
        virtual bool operator<(TestProgram_DatalogObject const& rhs) const;

        virtual void         initialize();                                                // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestProgram_DatalogObject const&); // ostream operator
    };

    class TestProgram_IOStream
    {
    public:
        Field<std::string>  name;       // The printer, socket or DataViewer name
        Field<IOStreamType> type;       // Designating one of the destination types: DataViewIO, PrinterIO, SocketIO
        Field<unsigned int> streamMask; // Bitwise OR of IOStreamStream
        Field<std::string>  file;       // The client name of a socket
        Field<std::string>  path;       // The directory path of the socket

        TestProgram_IOStream();
        TestProgram_IOStream(TestProgram_IOStream const& other) = default;
        TestProgram_IOStream& operator=(TestProgram_IOStream const& other) = default;
        virtual ~TestProgram_IOStream();

        virtual bool operator==(TestProgram_IOStream const& rhs) const;
        virtual bool operator!=(TestProgram_IOStream const& rhs) const;
        virtual bool operator<(TestProgram_IOStream const& rhs) const;

        virtual void         initialize();                                           // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestProgram_IOStream const&); // ostream operator
    };

    class TestProgram_Mode
    {
    public:
        Field<unsigned int> defs;  // Bitwise OR of values set - suggest copying from saved Unison program first Mode field
        Field<unsigned int> force; // Bitwise OR of values set - suggest copying from saved Unison program second Mode field
        Field<unsigned int> mask;  // Bitwise OR of values set - suggest copying from saved Unison program third Mode field

        TestProgram_Mode();
        TestProgram_Mode(TestProgram_Mode const& other) = default;
        TestProgram_Mode& operator=(TestProgram_Mode const& other) = default;
        virtual ~TestProgram_Mode();

        virtual bool operator==(TestProgram_Mode const& rhs) const;
        virtual bool operator!=(TestProgram_Mode const& rhs) const;
        virtual bool operator<(TestProgram_Mode const& rhs) const;

        virtual void         initialize();                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestProgram_Mode const&); // ostream operator
    };

    class TestProgram_TPInfo
    {
    public:
        Field<std::string> header;  // Header Display
        Field<std::string> comment; // Comment Display

        TestProgram_TPInfo();
        TestProgram_TPInfo(TestProgram_TPInfo const& other) = default;
        TestProgram_TPInfo& operator=(TestProgram_TPInfo const& other) = default;
        virtual ~TestProgram_TPInfo();

        virtual bool operator==(TestProgram_TPInfo const& rhs) const;
        virtual bool operator!=(TestProgram_TPInfo const& rhs) const;
        virtual bool operator<(TestProgram_TPInfo const& rhs) const;

        virtual void         initialize();                                         // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestProgram_TPInfo const&); // ostream operator
    };

    class TestProgram_TestId
    {
    public:
        Field<std::string> defaultGenerator; // Default TestId generator
        Field<int>         defaultInt;       // The number of the last used Test Id
        Field<std::string> concatString;     // Describes the Test Id Increment style, or the concatenate string
        Field<TestIdMode>  mode;             // The Test Id generation Mode. The only valid mode is: Concatenate

        TestProgram_TestId();
        TestProgram_TestId(TestProgram_TestId const& other) = default;
        TestProgram_TestId& operator=(TestProgram_TestId const& other) = default;
        virtual ~TestProgram_TestId();

        virtual bool operator==(TestProgram_TestId const& rhs) const;
        virtual bool operator!=(TestProgram_TestId const& rhs) const;
        virtual bool operator<(TestProgram_TestId const& rhs) const;

        virtual void         initialize();                                         // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestProgram_TestId const&); // ostream operator
    };

    class TestProgram : public BaseObject
    {
    public:
        Field<std::string>                             device;                  // Customer defined device name
        Field<int>                                     paramCheck;              // 1 to enable parameter checks by TestMethods; 0 to disable
        Field<AdapterBoard_Reference>                  activeAdapterBoard;      // AdapterBoard object selected by default
        Field<Flow_Reference>                          activeFlow;              // Flow object selected by default
        std::vector<Field<OperatorVariable_Reference>> operatorVariables;       // List of defined OperatorVariables
        Field<BinMap_Reference>                        activeBinMap;            // BinMap object selected by default
        Field<int>                                     functionalFails;         // Maximum number of functional failing vectors to datalog
        Field<int>                                     scanFails;               // Maximum number of scan failing vectors to datalog
        Field<TestProgram_TestId>                      testId;                  // The Test Id auto-generation mechanism
        Field<ExternalInterface_Reference>             activeExternalInterface; // Selected active External Interface Object
        Field<std::string>                             header;                  // String which is output to the datalog and summary data, as an introductory header
        Field<TestProgram_TPInfo>                      datalog;                 // String which is output to the datalog, as an introductory comment
        Field<TestProgram_TPInfo>                      summary;                 // String which is output to the summary data, as an introductory comment
        Field<TestProgram_TPInfo>                      init;                    // String which is output to the selected output window, as an introductory comment, when the program is first initialized
        Field<Expression>                              calibrationMethod;       // TestProgData.CalMethod expression
        Field<WaferDescriptor_Reference>               activeWaferDescriptor;   // WaferDescriptor object selected by default
        Field<LimitTable_Reference>                    activeLimitTable;        // LimitTable object selected by default
        std::vector<Field<TestProgram_IOStream>>       iostreamClients;         // List of IO streams
        Field<TestProgram_ResolveAndLoad>              resolveAndLoad;          // When to resolve timing, PinGroups, focus calibration, etc
        Field<TestProgram_DiagnosticMode>              diagnosticMode;          // Cohu internal use only
        std::vector<Field<TestProgram_DatalogObject>>  datalogObjects;          // List of specified datalog output destinations
        Field<bool>                                    collectTestSummaryInfo;  // True to datalog test summary info
        Field<TestProgram_Mode>                        mode;                    // Mode values - bitwise OR of values set
        Field<bool>                                    summaryBySite;           // Boolean dictating to datalog per-site summaries along with full summary
        Field<bool>                                    fastBinning;             // True to use Fast Binning Flow Policy - disabling sites as soon as a fail bin is executed
        Field<bool>                                    showAllExecTime;         // Should BinTool shows all execution times including processing during robot stepping (OnAfterBin, Buffered datalogging, etc)
        Field<bool>                                    dlogAllTestDescInfo;     // True to append all object info to datalog text
        Field<TestProgram_LotSummary>                  lotTypeSummary;          // Specifies the lot type of the Summary
        Field<TestProgram_ReportSummary>               reportSummary;           // Specifies the type of Summary report
        Field<std::string>                             siteConfigurationName;   // Optionally sets a .cfg file which will add search paths
        std::vector<Field<std::string>>                searchPaths;             // Search paths for ApplicationLibraries
        Field<BaseObject_Privacy>                      privacyDefault;          // Default privacy setting used to hide content in protected programs through inheritance

        TestProgram();
        TestProgram(TestProgram const& other) = default;
        TestProgram& operator=(TestProgram const& other) = default;
        virtual ~TestProgram();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                    // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, TestProgram const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
