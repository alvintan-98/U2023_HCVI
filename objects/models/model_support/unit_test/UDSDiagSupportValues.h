//
// Expected / actual values for the UDSTask unit test
#include "cstdio"
#include "UDSDiagSupportConstants.h"
#include "UTLProperty.h"

struct expectStruct {
    UTL::StringS ExternalName;
    UTL::StringS InternalName;
    UTL::StringS Description;
    UTL::StringS SourceLibrary;
    UTL::StringS ClassName;
    UTL::StringS Parent;
    UTL::BoolS IsGroup;
    int Order;
    UTL::StringS HardwareType;
    UTL::StringS StdfName;
    UTL::IntS IntParam;
    UTL::IntS IntLow;
    UTL::IntS IntHigh;
    UTL::IntS IntCond;
    UTL::UnsignedS UnsignedParam;
    UTL::UnsignedS UnsignedLow;
    UTL::UnsignedS UnsignedHigh;
    UTL::UnsignedS UnsignedCond;
    UTL::FloatS FloatParam;
    UTL::FloatS FloatLow;
    UTL::FloatS FloatHigh;
    UTL::FloatS FloatCond;
    UTL::BoolS BoolParam;
    UTL::StringS StringParam;

    UDS::DiagRoles UserRole;        // user role being used
    UDS::DlogLevel DlogLevel;  // Datalog collection
    bool BinaryDlog;              // Dlog to STDF
    bool FactoryMode;            // factory mode
    double LimitScale;             // Mulitiplier for spec limits
    bool HaltOnFail;              // halt execution on fail
    bool BreakOnFail;             // break on fail enable
    UTL::StringS BreakOnTestID;           // break on TestID enable
    double BreakOnPercentLimits;             // Break on percent limit
    bool BreakEnable;               // Enable break 
    unsigned LoopCount;            // running loop count
};
static expectStruct a = {
    "SimpleDiagTaskExample",
    "DiagSampleTask",
    "This is a sample diag task for unit test",
    "./UDSDiagSupportLib.utso",
    "MyUDSTask",
    "MyUDSParent",
    false,
    5,
    "DD1096_32,DD1096_64",
    "MyStdfFile",
    2,    1,    3,  0,
    5,    4,    6,  0,
    8.0,    7.0,    6.0,  0.0,
    false,
    "StringParam",

    UDS::ENG_DEV,        // user role being used
    UDS::DLOG_ON_FAIL,  // Datalog collection
    true,              // Dlog to STDF
    true,             // factory mode
    1.1,             // Mulitiplier for spec limits
    true,              // halt execution on fail
    true,             // break on fail enable
    "100",           // break on TestID 
    50.0,             // break on percent limit
    true,             // Break on all
    101,            // running loop count
};

