//-----------------------------------------------------------------------------
// digital HSI2xEutLIB.cpp
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
  #include <RunTimeData.hxx>
#endif


#include "UnisonDriver.h"
#include "hsi_digital.h"
#include <unit_test/LtxUtso.h>
#include "dev/UTLDigitalSupport.h"
#include <limits>


using namespace std;

TEST(HSICounters)
{
    UnitTestSetupObjects setupObjects("TestGroup_Digital", "ACMask", "DCMask", "BasicLevels", "DIGSetup1", "SyncTable1");    
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
        return;

    PinML AllSerdesPins("AllSerdesPins");
    PinML AllGXPins("AllGXPins");

    SERDES.Connect(AllSerdesPins, SERDES_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.Connect(AllGXPins, DIGITAL_DCL_TO_DUT);

    UnsignedM1D pinFailCounts(AllSerdesPins.GetNumPins(), UnsignedM(1));
    DIGITAL.ReadCounter(AllSerdesPins, DIGITAL_FAIL_COUNTER, pinFailCounts, UTL_VOID);
    CHECK_EQUAL(0, pinFailCounts);

    UnsignedM1D burstCount(AllSerdesPins.GetNumPins(), UnsignedM(1));
    DIGITAL.ReadCounter(AllSerdesPins, DIGITAL_CYCLE_COUNTER, burstCount, UTL_VOID);
    CHECK_EQUAL(0, burstCount); 

    UnsignedM CAStatus;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CAStatus, UTL_VOID);
    CHECK_EQUAL(0, CAStatus);

    DIGITAL.ExecutePattern("Pat1");                    // now execute pattern
    DIGITAL.ReadCounter(AllSerdesPins, DIGITAL_CYCLE_COUNTER, burstCount, UTL_VOID);
    CHECK_EQUAL(2048, burstCount);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CAStatus, UTL_VOID);
    CHECK_EQUAL(2048, CAStatus);

    // Unsupported APIs

    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, CAStatus, UTL_VOID);
    DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, CAStatus, UTL_VOID);
    DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, CAStatus, UTL_VOID);
    DIGITAL.ReadCounter(DIGITAL_COUNTER_CC, CAStatus, UTL_VOID);
    DIGITAL.ReadCounter(DIGITAL_COUNTER_CD, CAStatus, UTL_VOID);

    DIGITAL.ReadCounter(AllSerdesPins, DIGITAL_INHIBIT_CYCLE_COUNTER, burstCount, UTL_VOID);

    SERDES.Disconnect(AllSerdesPins, SERDES_DCL_TO_DUT); 
    DIGITAL.Disconnect(AllGXPins, DIGITAL_DCL_TO_DUT); 
}
