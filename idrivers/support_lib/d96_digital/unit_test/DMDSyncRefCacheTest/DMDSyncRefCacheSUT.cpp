#include <unit_test/LtxSutMacros.h>
#include <DMD_SyncRefCache.h>
using namespace UTL;

namespace {

    //----------------------------------------------------------------------------
    class TestMsg 
    {
    public:
        TestMsg(const char* msg) : _msg(msg) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _msg << ")" << std::endl;
        }
        
        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
        }
    private:
        const char* _msg;
    };

}; // end namespace

//------------------------------------------------------------------------------
TEST(DMD_SyncRefCache_Defaults)
{
    TestMsg msg("DMD_SyncRefCache_Defaults");

    DMD_SyncRefCache syncRefCache(DMD_SyncRefCache::Instance());

    std::cout << "---- Check defaults" << std::endl;
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    syncRefCache.DebugDump();
}

//------------------------------------------------------------------------------
TEST(DMD_SyncRefCache_ConSyncRefs)
{
    TestMsg msg("DMD_SyncRefCache_ConSyncRefs");

    DMD_SyncRefCache syncRefCache(DMD_SyncRefCache::Instance());
    UTL_DigitalSyncRefStruct syncRefStructPat(SBTask_ConSyncRefs, 333);

    std::cout << "---- Check defaults" << std::endl;
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    syncRefCache.DebugDump();

    std::cout << "---- SetSyncBurstLoaderID" << std::endl;
    syncRefCache.SetSyncBurstLoaderID(syncRefStructPat.BurstLoaderID);
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == syncRefStructPat.BurstLoaderID);
    CHECK(syncRefCache.HasPatBasedConnection() == true);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    syncRefCache.DebugDump();

    std::cout << "---- Init" << std::endl;
    syncRefCache.Init();
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    syncRefCache.DebugDump();
}

//------------------------------------------------------------------------------
TEST(DMD_SyncRefCache_ConPinRefTrg)
{
    TestMsg msg("DMD_SyncRefCache_ConPinRefTrg");

    PinM P0("P0");
    StringS GoodSyncRef("GoodSyncRef");
    StringS BadSyncRef ("BadSyncRef");
    SyncSrcEvent* syncSrcEvent(NULL);

    DMD_SyncRefCache syncRefCache(DMD_SyncRefCache::Instance());
    UTL_DigitalSyncRefStruct syncRefStructPin(SBTask_ConPinRefTrg, GoodSyncRef, P0, DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);

    std::cout << "---- Check defaults" << std::endl;
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    syncRefCache.DebugDump();

    std::cout << "---- SaveConnectionParameters" << std::endl;
    syncRefCache.SaveConnectionParameters(&syncRefStructPin);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == true);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == true);
    syncRefCache.DebugDump();

    std::cout << "---- GetConnectionParameters(BadSyncRef)" << std::endl;
    syncSrcEvent = syncRefCache.GetConnectionParameters(BadSyncRef);
    CHECK(syncSrcEvent == NULL);
    syncRefCache.DebugDump();

    std::cout << "---- GetConnectionParameters(GoodSyncRef)" << std::endl;
    syncSrcEvent = syncRefCache.GetConnectionParameters(GoodSyncRef);
    CHECK(syncSrcEvent != NULL);
    if(syncSrcEvent != NULL) {
        CHECK(syncSrcEvent->getPin()         == P0);
        CHECK(syncSrcEvent->getCmpPath()     == DIGITAL_CMP_VOH);
        CHECK(syncSrcEvent->getEdgeType()    == EDGE_FALLING);
        CHECK(syncSrcEvent->getTriggerMode() == DIGITAL_TRIGGER_PULSE);
    }
    syncRefCache.DebugDump();

    std::cout << "---- DeleteConnectionParameters(BadSyncRef)" << std::endl;
    syncRefCache.DeleteConnectionParameters(BadSyncRef);
    CHECK(syncRefCache.HasPinBasedConnection() == true);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == true);
    syncRefCache.DebugDump();

    std::cout << "---- DeleteConnectionParameters(GoodSyncRef)" << std::endl;
    syncRefCache.DeleteConnectionParameters(GoodSyncRef);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    syncRefCache.DebugDump();

    std::cout << "---- SaveConnectionParameters" << std::endl;
    syncRefCache.SaveConnectionParameters(&syncRefStructPin);
    CHECK(syncRefCache.HasPinBasedConnection() == true);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == true);
    syncRefCache.DebugDump();

    std::cout << "---- Init" << std::endl;
    syncRefCache.Init();
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    syncRefCache.DebugDump();
}

//------------------------------------------------------------------------------
TEST(DMD_SyncRefCache_DiscSyncRef)
{
    TestMsg msg("DMD_SyncRefCache_DiscSyncRef");

    PinM P0("P0");
    StringS MySyncRef("MySyncRef");

    DMD_SyncRefCache syncRefCache(DMD_SyncRefCache::Instance());
    UTL_DigitalSyncRefStruct syncRefStructPat(SBTask_ConSyncRefs, 123);
    UTL_DigitalSyncRefStruct syncRefStructPin(SBTask_ConPinRefTrg, MySyncRef, P0, DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);

    std::cout << "---- Check defaults" << std::endl;
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    syncRefCache.DebugDump();

    std::cout << "---- Disconnect with no prior connections" << std::endl;
    syncRefCache.DeleteConnectionParameters(MySyncRef); // no-op
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    syncRefCache.DebugDump();

    std::cout << "---- Add connections to be disconnected" << std::endl;
    syncRefCache.SetSyncBurstLoaderID(syncRefStructPat.BurstLoaderID);
    syncRefCache.SaveConnectionParameters(&syncRefStructPin);
    syncRefCache.SaveConnectionParameters(&syncRefStructPin);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == true);
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == 123);
    CHECK(syncRefCache.HasPatBasedConnection() == true);
    CHECK(syncRefCache.HasPinBasedConnection() == true);
    syncRefCache.DebugDump();

    std::cout << "---- Disconnect with prior connections" << std::endl;
    syncRefCache.DeleteConnectionParameters(MySyncRef);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == 123);
    CHECK(syncRefCache.HasPatBasedConnection() == true);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    syncRefCache.DebugDump();

    std::cout << "---- Init" << std::endl;
    syncRefCache.Init();
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    syncRefCache.DebugDump();
}

//------------------------------------------------------------------------------
TEST(DMD_SyncRefCache_DisconnectAll)
{
    TestMsg msg("DMD_SyncRefCache_DisconnectAll");

    PinM P0("P0");
    StringS MySyncRef("MySyncRef");

    DMD_SyncRefCache syncRefCache(DMD_SyncRefCache::Instance());
    UTL_DigitalSyncRefStruct syncRefStructPat(SBTask_ConSyncRefs, 123);
    UTL_DigitalSyncRefStruct syncRefStructPin(SBTask_ConPinRefTrg, MySyncRef, P0, DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);

    std::cout << "---- Check defaults" << std::endl;
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    syncRefCache.DebugDump();

    std::cout << "---- Disconnect with no prior connections" << std::endl;
    syncRefCache.DeleteAllConnectionParameters();
    syncRefCache.SetSyncBurstLoaderID(-1);
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    syncRefCache.DebugDump();

    std::cout << "---- Add connections to be disconnected" << std::endl;
    syncRefCache.SetSyncBurstLoaderID(syncRefStructPat.BurstLoaderID);
    syncRefCache.SaveConnectionParameters(&syncRefStructPin);
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == syncRefStructPat.BurstLoaderID);
    CHECK(syncRefCache.HasPatBasedConnection() == true);
    CHECK(syncRefCache.HasPinBasedConnection() == true);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == true);
    syncRefCache.DebugDump();

    std::cout << "---- Disconnect with prior connections" << std::endl;
    syncRefCache.DeleteAllConnectionParameters();
    syncRefCache.SetSyncBurstLoaderID(-1);
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    syncRefCache.DebugDump();

    std::cout << "---- Init" << std::endl;
    syncRefCache.Init();
    CHECK(syncRefCache.GetSyncBurstLoaderID()  == -1);
    CHECK(syncRefCache.HasPatBasedConnection() == false);
    CHECK(syncRefCache.HasPinBasedConnection() == false);
    CHECK(syncRefCache.HasExistingConnection(&syncRefStructPin) == false);
    syncRefCache.DebugDump();
}

//------------------------------------------------------------------------------
SIMPLE_RUN_ALL();
