#include "unit_test/LtxSutMacros.h"
#include "UNO_DeviceSetup.h"
#include "UNO_DeviceSetupResolve.h"
#include "PinVars.h"
#include "TestProg.hxx"
#include "UTL_UTest.h"
#include "UTLDeviceSetupSupport.h"
#include "UNO_TestGroup.hxx"
#include <cstdlib>
#include <queue>
#include "/vobs/src/include/object_load.hxx"
#include <boost/filesystem.hpp>
#include "cosmlib/file/FileUtil.h"


void *dlOpenPtr1 = NULL;

// From https://stackoverflow.com/questions/1666802/is-there-a-class-macro-in-c
inline std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos)
        return "::";
    size_t begin = prettyFunction.substr(0,colons).rfind(" ") + 1;
    size_t end = colons - begin;

    return prettyFunction.substr(begin,end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

#define errmsg std::cerr << __CLASS_NAME__ << "." << __LINE__ << ":"

bool               unitTestDeviceSetupPinLevels(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct);
UTL::PinML         getLastPinLevelsPinML();
UTL_DeviceSetupStruct getLastPinLevelsSetupStruct();
size_t             getNumPinLevelsEntries();
bool               unitTestDeviceSetupPinModes(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct);
UTL::PinML         getLastPinModesPinML();
UTL_DeviceSetupStruct getLastPinModesSetupStruct();
size_t             getNumPinModesEntries();
bool               unitTestDeviceSetupPattern(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct);
UTL::PinML         getLastPatternPinML();
UTL_DeviceSetupStruct getLastPatternSetupStruct();
size_t             getNumPatternEntries();
bool               unitTestDeviceSetupForceV(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct);
UTL::PinML         getLastForceVPinML();
UTL_DeviceSetupStruct getLastForceVSetupStruct();
size_t             getNumForceVEntries();
bool               unitTestDeviceSetupForceI(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct);
UTL::PinML         getLastForceIPinML();
UTL_DeviceSetupStruct getLastForceISetupStruct();
size_t             getNumForceIEntries();
bool               unitTestDeviceSetupCBit(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct);
UTL::PinML         getLastCBitPinML();
UTL_DeviceSetupStruct getLastCBitSetupStruct();
size_t             getNumCBitEntries();
bool               unitTestDeviceSetupDelay(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct);
UTL::PinML         getLastDelayPinML();
UTL_DeviceSetupStruct getLastDelaySetupStruct();
size_t             getNumDelayEntries();
bool               unitTestDeviceSetupFunctionCall(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct);
UTL::PinML         getLastFunctionCallPinML();
UTL_DeviceSetupStruct getLastFunctionCallSetupStruct();
size_t             getNumFunctionCallEntries();
bool               unitTestDeviceSetupConnect(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct);
UTL::PinML         getLastConnectPinML();
UTL_DeviceSetupStruct getLastConnectSetupStruct();
size_t             getNumConnectEntries();
size_t             getNumDriverEntries();
void               clearDriverCache();

namespace {
    UNO_DeviceSetup* setup = nullptr;

    struct Task
    {
        std::string tag;
        bool        enable;
        std::string task;
        std::string pins;
        std::string value;
        std::string comment;
    };

#ifdef UNUSED_CODE
    UTL_UTest* getUTest(const char* testGrp)
    {
        auto node = static_cast<EVO_FlowNode*>(TR_FindDisplaySymbol(testGrp, EV_UTEST));
        if (!node)
            return nullptr;
        return node->GetTestGroupExecObj();
    }

    std::vector<std::string> getFlowNodeNames(std::map<int, DeviceSetupResolve::PerFlowNodeCachePtr>& cacheMap)
    {
        std::vector<std::string> names;
        for (auto& node : cacheMap)
        {
            auto flownode = EV_CURTP->GetFlowNode(node.first);
            if (flownode)
                names.push_back(flownode->GetDisplayName());
        }
        return names;
    }
#endif
}

TEST(Set)
{
    CHECK(setup->rowsAreNonNull());

    CHECK_EQUAL(5, setup->getNumRows());

    int row = 0;
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Tag, "Row_1"));
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Task, "Voh"));
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Pins, "P002"));
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Value, "3V"));
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Comment, "Comment string"));

    CHECK_EQUAL("Row_1", setup->getCell(row, UNO_DeviceSetupRowField::Tag));
    CHECK_EQUAL("Voh", setup->getCell(row, UNO_DeviceSetupRowField::Task));
    CHECK_EQUAL("P002", setup->getCell(row, UNO_DeviceSetupRowField::Pins));
    CHECK_EQUAL("3V", setup->getCell(row, UNO_DeviceSetupRowField::Value));
    CHECK_EQUAL("Comment string", setup->getCell(row, UNO_DeviceSetupRowField::Comment));

    CHECK(setup->deleteRow(1));
    CHECK_EQUAL(4, setup->getNumRows());
    CHECK_EQUAL("Row_1", setup->getCell(0, UNO_DeviceSetupRowField::Tag));
    CHECK_EQUAL("SR3", setup->getCell(1, UNO_DeviceSetupRowField::Tag));

    CHECK(setup->insertRow(0));
    CHECK_EQUAL(5, setup->getNumRows());
    CHECK_EQUAL("DS0", setup->getCell(0, UNO_DeviceSetupRowField::Tag)); // auto generated name
    CHECK_EQUAL("Row_1", setup->getCell(1, UNO_DeviceSetupRowField::Tag));
    CHECK_EQUAL("SR3", setup->getCell(2, UNO_DeviceSetupRowField::Tag));

    CHECK(setup->insertRow(-1));
    CHECK_EQUAL(6, setup->getNumRows());
    CHECK_EQUAL("DS1", setup->getCell(5, UNO_DeviceSetupRowField::Tag)); // auto generated name

    row        = 1;
    Expr* expr = setup->getCellExpr(row, UNO_DeviceSetupRowField::Value);
    CHECK(expr);
    CHECK_EQUAL("DeviceSetup_1.Row_1.Value", expr->GetName());
    CHECK_EQUAL(true, expr->IsStatusFlagSet(FIXED_TYPE));
    CHECK_EQUAL(1, expr->GetNumFixedTypes());
    CHECK_EQUAL("V", expr->GetArrayType(0)->PrintType());  // first fixed type

    // change to same finder type
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Task, "Vref"));
    CHECK_EQUAL("3V", setup->getCell(row, UNO_DeviceSetupRowField::Value)); // value not cleared

    // change to enum finder and check expr type is fixed and value is cleared
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Task, "DriveMode"));
    CHECK_EQUAL(true, expr->IsStatusFlagSet(FIXED_TYPE));
    CHECK_EQUAL(1, expr->GetNumFixedTypes());
    CHECK_EQUAL("DS_DriveMode:", expr->GetArrayType(0)->PrintType());  // first fixed type
    CHECK_EQUAL("", setup->getCell(row, UNO_DeviceSetupRowField::Value)); // cleared

    // change to spec finder type and check type is changed
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Task, "MinAllowedCurrent"));
    CHECK_EQUAL(true, expr->IsStatusFlagSet(FIXED_TYPE));
    CHECK_EQUAL(1, expr->GetNumFixedTypes());
    CHECK_EQUAL("A", expr->GetArrayType(0)->PrintType());  // first fixed type

    row = 3;
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Task, "ExecutePattern"));
    CHECK(setup->setCell(row, UNO_DeviceSetupRowField::Value, "VBurstA"));
    expr = setup->getCellExpr(row, UNO_DeviceSetupRowField::Value);
    CHECK_EQUAL(true, expr->IsStatusFlagSet(FIXED_TYPE));
    CHECK_EQUAL(1, expr->GetNumFixedTypes());
    CHECK_EQUAL("STRING", expr->GetArrayType(0)->PrintType());                  // first fixed type
    CHECK_EQUAL("'VBurstA'", setup->getCell(row, UNO_DeviceSetupRowField::Value)); // verify single quotes are added

    auto setup7 = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_7", EV_DEVICE_SETUP));
    CHECK_EQUAL(14, setup7->getRowIndexByTag("DS3"));
    CHECK_EQUAL(0, setup7->getRowIndexByTag("DS1"));
    CHECK_EQUAL(1, setup7->getRowIndexByTag("DS1.SR1"));
    CHECK_EQUAL(24, setup7->getRowIndexByTag("DS3.SR12"));
}

TEST(Negative)
{
    auto setup2 = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_2", EV_DEVICE_SETUP));
    CHECK(setup2);

    // duplicate tag name
    CHECK(!setup2->setCell(1, UNO_DeviceSetupRowField::Tag, "Tag_1"));
    // invalid tag name
    CHECK(!setup2->setCell(1, UNO_DeviceSetupRowField::Tag, "Tag1.2"));
    // invalid object
    CHECK(!setup2->setCell(0, UNO_DeviceSetupRowField::Value, "BadName"));
    // circular dependency error
    CHECK(!setup2->setCell(0, UNO_DeviceSetupRowField::Value, "&DeviceSetup_4"));
    // unknown task
    CHECK(!setup2->setCell(0, UNO_DeviceSetupRowField::Task, "TaskA"));

    // verify '&' is prepended
    CHECK(setup2->setCell(0, UNO_DeviceSetupRowField::Value, "DeviceSetup_1"));
    CHECK_EQUAL("&DeviceSetup_1", setup2->getCell(0, UNO_DeviceSetupRowField::Value));
}


TEST(Execute)
{
    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("FlowMain", EV_NEW_FLOW));
    CHECK(flow);
    auto setupA = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_A", EV_DEVICE_SETUP));
    auto setupB = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_B", EV_DEVICE_SETUP));
    CHECK(setupA);
    CHECK(setupB);
    CHECK_EQUAL(0, setupA->getNumBlocks());
    CHECK_EQUAL(0, setupB->getNumBlocks());

    flow->Execute();
    // Change due to DeviceSetup currently unsupported as Entry/Exit Object 
    CHECK_EQUAL(0, setupA->getNumBlocks());              // was 1
    CHECK_EQUAL(0, setupB->getNumBlocks());              // was 2
    CHECK_EQUAL(0, setupA->allBlockRows(0).size());      // was 3
    CHECK_EQUAL(0, setupB->allBlockRows(0).size());      // was 3
    CHECK_EQUAL(0, setupB->allBlockRows(1).size());      // was 2
    CHECK_EQUAL(1, setupA->GetUniqueAncestors().size()); // was 3 (DeviceSetup_B, TestGrp_2 and TestGrp_3 UTests) - now DeviceSetup_B
    CHECK_EQUAL(2, setupB->GetUniqueAncestors().size()); // was 3 (TestGrp_0 and TestGrp_1 UTests) - now DeviceSetup_C and TestGrp_1 inline Setup

    // change parameter value for one row(AR1) change in SetExprChange__vtl
    auto vil = static_cast<EVO_Parameter*>(TR_FindSymbol("vil", EV_PARAM));
    CHECK(vil);
    vil->ChangeExpr(1, "0.1V");
    CHECK_EQUAL("100mV", setupA->getCell(0, UNO_DeviceSetupRowField::Value, ev_ShowValue));
    CHECK_EQUAL("AR1", setupA->getCell(0, UNO_DeviceSetupRowField::Tag, ev_ShowValue));

    // THIS CODE WAS FOR ENTRY OBJECTS DISABLED FOR NOW
    // (Also commented out Entry objects in DeviceSetup.uno)
    ///////////////////////////////////////////////////////////////////////////////////////
    //// check only per node cache row with tag AR1 is updated
    // auto&                    nodeCacheA = setupA->deviceSetupResolver->perFlowNodeCache;
    // auto&                    nodeCacheB = setupB->deviceSetupResolver->perFlowNodeCache;
    // std::vector<std::string> nodeNamesA = {"TestGrp_2", "TestGrp_3"};
    // std::vector<std::string> nodeNamesB = {"TestGrp_0"};
    // for (int cnt = 0; cnt < 2; ++cnt)
    // {
    //    auto& cache = (cnt == 0 ? nodeCacheA : nodeCacheB);
    //    auto& names = (cnt == 0 ? nodeNamesA : nodeNamesB);
    //    CHECK_EQUAL(names.size(), cache.size());
    //    
    //    auto nodeNames = getFlowNodeNames(cache);
    //    CHECK_EQUAL(names.size(), nodeNames.size());
    //    CHECK_EQUAL(names[0], nodeNames[0]);
    //    if (names.size() > 1)
    //    {
    //        CHECK_EQUAL(names[1], nodeNames[1]);
    //    }
    //
    //    for (auto& node : cache)
    //    {
    //        int numBlocks = node.second->getNumPerFlowNodeBlocks();
    //        for (int idx = 0; idx < numBlocks; ++idx)
    //        {
    //            auto& block = node.second->getPerFlowNodeBlock(idx);
    //            if (block.getBlockIndex() == 0) // has AR1
    //                CHECK_EQUAL(false, block.getTransactionTracker().IsCurrent());
    //            else
    //                CHECK_EQUAL(true, block.getTransactionTracker().IsCurrent());
    //            auto& rows = block.getPerFlowNodeRows();
    //
    //                for (auto& row : rows)
    //            {
    //                std::string tag = row->getTag();
    //                if (tag == "AR1" || tag == "BR1.AR1")
    //                    CHECK_EQUAL(false, row->getTransactionTracker().IsCurrent());
    //                else
    //                    CHECK_EQUAL(true, row->getTransactionTracker().IsCurrent());
    //            }
    //        }
    //    }
    // }
    // flow->Execute();
    // 
    //// remove setupA from test block then setupA becomes non top level object
    // UTL_UTest* utest = getUTest("TestGrp_2");
    // UUT_Block* blk   = (utest ? utest->GetBlock(0) : nullptr);
    // CHECK(blk);
    ////  TODO: Move the setup_A from the exit setup to an entry object
    // utest->DelSetupObject (EVT_ON_ENTRY, 1);
    //// blk->SetExit(nullptr, true);                                // remove setupA
    // CHECK_EQUAL(1, setupA->GetUniqueAncestors().size());        // DeviceSetup_B
    // CHECK_EQUAL(false, setupA->needCacheRebuildTracker.IsCurrent()); // check setupA is dirty
    // CHECK_EQUAL(true, setupB->needCacheRebuildTracker.IsCurrent());  // check setupB is not dirty
    // flow->Execute();
    ////  check setupA is still dirty because excluded from the ExecPrep list
    // CHECK(!setupA->needCacheRebuildTracker.IsCurrent());
}

TEST(Incremental)
{
    // DeviceSetupA (top-level and referenced)
    // DeviceSetupB references DeviceSetupA (referenced only)
    // DeviceSetupC referenced DeviceSetupB
    auto setupA = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_A", EV_DEVICE_SETUP));
    auto setupB = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_B", EV_DEVICE_SETUP));
    auto setupC = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_B", EV_DEVICE_SETUP));
    CHECK_ABORT_FAIL(setupA && setupB && setupC);

    // wipe out the previous caches and flag setups A and C dirty
    // then run ExecPrep on setups A and C
    setupA->setupCache.Zap();
    setupB->setupCache.Zap();
    setupC->setupCache.Zap();
    setupA->structureTC++;
    setupC->structureTC++;
    setupA->ExecPrep__vtl(); // SetupA is now a top level object with a cache
    setupC->ExecPrep__vtl(); // SetupC is now a top level object with a cache
    
    // Now check that the objects are up to date
    CHECK(setupA->needCacheRebuildTracker.IsCurrent());
    CHECK(setupA->needDriverPrepTracker.IsCurrent());
    CHECK(setupA->guiResolveTracker.IsCurrent());
    CHECK(setupC->needCacheRebuildTracker.IsCurrent());
    CHECK(setupC->needDriverPrepTracker.IsCurrent());
    CHECK(setupC->guiResolveTracker.IsCurrent());

    // Execute Resolve
    // Value change DeviceSetupA -> check transaction counts on A dirty, B no TC, C dirty
    setupA->setCell(1, UNO_DeviceSetupRowField::Value, "2.3V");
    CHECK(setupA->needCacheRebuildTracker.IsCurrent());
    CHECK(setupA->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupA->guiResolveTracker.IsCurrent());
    CHECK(setupC->needCacheRebuildTracker.IsCurrent());
    CHECK(setupC->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupC->guiResolveTracker.IsCurrent());

    // GUI resolve A -> check transaction counts (shouldn't do anything)
    setupA->miniExecPrepForBreakpoints();
    CHECK(setupA->needCacheRebuildTracker.IsCurrent());
    CHECK(setupA->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupA->guiResolveTracker.IsCurrent());
    CHECK(setupC->needCacheRebuildTracker.IsCurrent());
    CHECK(setupC->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupC->guiResolveTracker.IsCurrent());

    // Resolve A   -> check transaction counts on A clean, B no TC, C dirty (note: resolver should not go off)
    setupA->ExecPrep__vtl(); 
    CHECK(setupA->needCacheRebuildTracker.IsCurrent());
    CHECK(setupA->needDriverPrepTracker.IsCurrent());
    CHECK(setupA->guiResolveTracker.IsCurrent());
    CHECK(setupC->needCacheRebuildTracker.IsCurrent());
    CHECK(setupC->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupC->guiResolveTracker.IsCurrent());
    // Resolve C   -> check transaction counts on A clean, B no TC, C clean (note: resolver should not go off)
    setupC->ExecPrep__vtl(); 
    CHECK(setupA->needCacheRebuildTracker.IsCurrent());
    CHECK(setupA->needDriverPrepTracker.IsCurrent());
    CHECK(setupA->guiResolveTracker.IsCurrent());
    CHECK(setupC->needCacheRebuildTracker.IsCurrent());
    CHECK(setupC->needDriverPrepTracker.IsCurrent());
    CHECK(setupC->guiResolveTracker.IsCurrent());
 
    // Structure change DeviceSetupA -> check transaction counts on A dirty, B no TC, C dirty
    CHECK(setupA->setCell(1, UNO_DeviceSetupRowField::Task, "Voh"));
    CHECK(setupA->needCacheRebuildTracker.IsCurrent() == false);
    CHECK(setupA->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupA->guiResolveTracker.IsCurrent() == false);
    CHECK(setupC->needCacheRebuildTracker.IsCurrent() == false);
    CHECK(setupC->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupC->guiResolveTracker.IsCurrent() == false);
    // GUI resolve A -> check transaction counts
    setupA->miniExecPrepForBreakpoints();
    CHECK(setupA->needCacheRebuildTracker.IsCurrent() == false);
    CHECK(setupA->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupA->guiResolveTracker.IsCurrent());
    CHECK(setupC->needCacheRebuildTracker.IsCurrent() == false);
    CHECK(setupC->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupC->guiResolveTracker.IsCurrent() == false);

    // Resolve A   -> check transaction counts on A clean, B no TC, C dirty (note: resolver should go off)
    setupA->ExecPrep__vtl(); 
    CHECK(setupA->needCacheRebuildTracker.IsCurrent());
    CHECK(setupA->needDriverPrepTracker.IsCurrent());
    CHECK(setupA->guiResolveTracker.IsCurrent());
    CHECK(setupC->needCacheRebuildTracker.IsCurrent() == false);
    CHECK(setupC->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupC->guiResolveTracker.IsCurrent() == false);
    // Resolve C   -> check transaction counts on A clean, B no TC, C clean (note: resolver should go off)
    setupC->ExecPrep__vtl(); 
    CHECK(setupA->needCacheRebuildTracker.IsCurrent());
    CHECK(setupA->needDriverPrepTracker.IsCurrent());
    CHECK(setupA->guiResolveTracker.IsCurrent());
    CHECK(setupC->needCacheRebuildTracker.IsCurrent());
    CHECK(setupC->needDriverPrepTracker.IsCurrent());
    CHECK(setupC->guiResolveTracker.IsCurrent());

    // Pins change DeviceSetupA -> check transaction counts on A dirty, B no TC, C dirty
    CHECK(setupA->setCell(1, UNO_DeviceSetupRowField::Pins, "P000"));
    CHECK(setupA->needCacheRebuildTracker.IsCurrent());
    CHECK(setupA->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupA->guiResolveTracker.IsCurrent());
    CHECK(setupC->needCacheRebuildTracker.IsCurrent());
    CHECK(setupC->needDriverPrepTracker.IsCurrent() == false);
    CHECK(setupC->guiResolveTracker.IsCurrent());

}



/// @brief The rows member of a UNO_DeviceSetup object may contain tasks or other
/// DeviceSetup objects.  When we flatten the rows, we get an vector that only
/// contains the tags of the tasks.  This method verifies a flattend vector
/// against expected contents.
///
/// @param dutRows A reference to a std:vector of std::strings with the tags of
///   the flattened tasks.
/// @param expectedTasks A reference to a std::vector containing descriptions of
///   the expected contents of the dutRows vector.
///
/// @return Returns true if the contents of the UNO_DeviceSetupRowArray match the
/// expected values in the vector, false otherwise.
bool verifyTaskRows(const std::vector<std::string>& dutTags,
                    const std::vector<Task>&        expectedTasks)
{
    bool match = true;
    if (dutTags.size() != expectedTasks.size())
    {
        std::cout << "Expected " << expectedTasks.size()
                  << " expectedTasks, found " << dutTags.size() << std::endl;
        match = false;
    }

    int numRows  = (dutTags.size() < expectedTasks.size()) ? dutTags.size() : expectedTasks.size();
    int rowIndex = 0;
    for (; rowIndex < numRows; ++rowIndex)
    {
        const Task& task = expectedTasks[rowIndex];

        if (dutTags[rowIndex] != task.tag)
        {
            std::cout << "Row " << rowIndex << ":  Expected tag to be \""
                      << task.tag << "\", found \"" << dutTags[rowIndex]
                      << "\"." << std::endl;
            match = false;
        }
    }

    if (rowIndex < expectedTasks.size())
    {
        // match was already set to false above by the first if statement
        numRows = expectedTasks.size();
        for (; rowIndex < numRows; ++rowIndex)
        {
            std::cout << "Did not find expected expectedTasks[" << rowIndex
                      << "] \"" << expectedTasks[rowIndex].tag << "\"" << std::endl;
        }
    }
    else if (rowIndex < dutTags.size())
    {
        // match was already set to false above by the first if statement
        numRows = dutTags.size();
        for (; rowIndex < numRows; ++rowIndex)
        {
            std::cout << "Found unexpected dutTags[" << rowIndex
                      << "] \"" << dutTags[rowIndex] << "\"" << std::endl;
        }
    }

    return match;
}

TEST(Flatten)
{
    std::vector<Task> flattenedRows = {
        // tag,        enable, task,                pins,        value,                           comment
        {"DS1.SR1", true, "SetVoltage",   "PwrPins", "2.2V", ""},       // pwr_up_levels.SR1
        {"DS1.SR2", true, "MaxExpectedVoltage", "PwrPins", "2.5V", ""}, // pwr_up_levels.SR2
        {"DS1.SR3", true, "MinAllowedCurrent", "PwrPins", "0mA", ""},   // pwr_up_levels.SR3
        {"DS1.SR4", true, "MaxAllowedCurrent", "PwrPins", "300mA", ""}, // pwr_up_levels.SR4
        {"DS1.SR5", true, "Vil", "LogicPins", "100mV", ""},             // pwr_up_levels.SR5
        {"DS1.SR6", true, "Vih", "LogicPins", "2V", ""},                // pwr_up_levels.SR6
        {"DS1.SR7", true, "Vol", "LogicPins", "500mV", ""},             // pwr_up_levels.SR7
        {"DS1.SR8", true, "Voh", "LogicPins", "1500mV", ""},            // pwr_up_levels.SR8
        {"DS1.SR11", true, "Vref", "LogicPins", "1V", ""},              // pwr_up_levels.SR11
        {"DS1.SR12", true, "Delay", "", "100uS", ""},                   // pwr_up_levels.SR12
        /* Commenting out until register writes are defined.
         *
         * {  "DS2.SR1",  true,   "RegWrite",          "port_1",    "'0x44, 0x12, 0x11, 0x10, 0x9'", ""      }, // wake_up_routine.SR1
         * {  "DS2.SR2",  true,   "RegWrite",          "port_1",    "'0x11, 0x13'",                  ""      }, // wake_up_routine.SR2
         * {  "DS2.SR3",  true,   "RegWrite",          "port_1",    "'0x11, 0x10'",                  ""      }, // wake_up_routine.SR3
         * {  "DS2.SR4",  true,   "RegWrite",          "port_2",    "'0x08, 0x13'",                  ""      }, // wake_up_routine.SR4
         * {  "DS2.SR5",  true,   "RegWrite",          "port_2",    "'0x07, 0x13'",                  ""      }, // wake_up_routine.SR5
         */
    };

    UNO_DeviceSetup* deviceSetup5 = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_5", EV_DEVICE_SETUP));
    CHECK(deviceSetup5 != nullptr);
    CHECK(deviceSetup5->rowsAreNonNull());
    std::cout << "Verifying flatRows in TEST(Flatten)." << std::endl;
    CHECK(verifyTaskRows(deviceSetup5->flattenDeviceSetup(), flattenedRows));
    std::cout << "Verifying flatRows in TEST(Flatten)." << std::endl;
    CHECK(verifyTaskRows(deviceSetup5->flattenDeviceSetup(), flattenedRows));
}

TEST(IdentifyBlocks)
{
    std::vector<std::vector<Task>> expectedBlocks = {
        {
            // Block 0
            // tag,        enable, task,                pins,        value,                           comment
            {"DS1.SR1", true, "SetVoltage",   "PwrPins", "2.2V", ""},       // pwr_up_levels.SR1
            {"DS1.SR2", true, "MaxExpectedVoltage", "PwrPins", "2.5V", ""}, // pwr_up_levels.SR2
            {"DS1.SR3", true, "MinAllowedCurrent", "PwrPins", "0mA", ""},   // pwr_up_levels.SR3
            {"DS1.SR4", true, "MaxAllowedCurrent", "PwrPins", "300mA", ""}, // pwr_up_levels.SR4
            {"DS1.SR5", true, "Vil", "LogicPins", "100mV", ""},             // pwr_up_levels.SR5
            {"DS1.SR6", true, "Vih", "LogicPins", "2V", ""},                // pwr_up_levels.SR6
            {"DS1.SR7", true, "Vol", "LogicPins", "500mV", ""},             // pwr_up_levels.SR7
            {"DS1.SR8", true, "Voh", "LogicPins", "1500mV", ""},            // pwr_up_levels.SR8
            {"DS1.SR11", true, "Vref", "LogicPins", "1V", ""},              // pwr_up_levels.SR11
        },
        {
            // Block 1
            {"DS1.SR12", true, "Delay", "", "100uS", ""}, // pwr_up_levels.SR12
        },
        /* Commenting out until register writes are defined.
         *
         * { // Block 2
         *     {  "DS2.SR1",  true,   "RegWrite",          "port_1",    "'0x44, 0x12, 0x11, 0x10, 0x9'", ""      }, // wake_up_routine.SR1
         *     {  "DS2.SR2",  true,   "RegWrite",          "port_1",    "'0x11, 0x13'",                  ""      }, // wake_up_routine.SR2
         *     {  "DS2.SR3",  true,   "RegWrite",          "port_1",    "'0x11, 0x10'",                  ""      }, // wake_up_routine.SR3
         *     {  "DS2.SR4",  true,   "RegWrite",          "port_2",    "'0x08, 0x13'",                  ""      }, // wake_up_routine.SR4
         *     {  "DS2.SR5",  true,   "RegWrite",          "port_2",    "'0x07, 0x13'",                  ""      }, // wake_up_routine.SR5
         * },
         */
    };

    UNO_DeviceSetup* deviceSetup5 = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_5", EV_DEVICE_SETUP));
    CHECK(deviceSetup5 != nullptr);
    CHECK(deviceSetup5->rowsAreNonNull());
    std::vector<std::string>              flatRows        = deviceSetup5->flattenDeviceSetup();
    std::vector<std::vector<std::string>> firstPassBlocks = deviceSetup5->identifySyncPointBlocks(flatRows);
    int                                   numBlocks       = firstPassBlocks.size();
    CHECK_EQUAL(expectedBlocks.size(), numBlocks);

    for (int blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
    {
        std::cout << "Verifying firstPassBlocks[" << blockIndex
                  << "] in TEST(IdentifyBlocks)." << std::endl;
        std::vector<std::string>& dutBlockRows = firstPassBlocks[blockIndex];
        CHECK(verifyTaskRows(dutBlockRows, expectedBlocks[blockIndex]));
    }
}

TEST(TrimDuplicates)
{
    std::vector<std::vector<Task>> expectedBlocks = {
        {
            // Block 0
            // tag,        enable, task,                pins,        value,                           comment
            {"DS1.SR2", true, "MaxExpectedVoltage", "PwrPins", "2.5V", ""},  // pwr_up_levels_with_redundancy.SR2
            {"DS1.SR3", true, "MinAllowedCurrent", "PwrPins", "0mA", ""},    // pwr_up_levels_with_redundancy.SR3
            {"DS1.SR5", true, "Vil", "LogicPins", "100mV", ""},              // pwr_up_levels_with_redundancy.SR5
            {"DS1.SR6", true, "Vih", "LogicPins", "2V", ""},                 // pwr_up_levels_with_redundancy.SR6
            {"DS1.SR8", true, "Voh", "LogicPins", "1500mV", ""},             // pwr_up_levels_with_redundancy.SR8
            {"DS1.SR11", true, "Vref", "LogicPins", "1V", ""},               // pwr_up_levels_with_redundancy.SR11
            {"DS1.SR12", true, "SetVoltage",   "PwrPins", "2.4V", ""},       // pwr_up_levels_with_redundancy.SR12, overrides pwr_up_levels_with_redundancy.SR1
            {"DS1.SR13", true, "MaxAllowedCurrent", "PwrPins", "150mA", ""}, // pwr_up_levels_with_redundancy.SR13, overrides pwr_up_levels_with_redundancy.SR4
            {"DS1.SR14", true, "Vol", "LogicPins", "250mV", ""},             // pwr_up_levels_with_redundancy.SR14, overrides pwr_up_levels_with_redundancy.SR7
        },
        {
            // Block 1
            {"DS1.SRX", true, "Delay", "", "100uS", ""}, // pwr_up_levels.SRX
        },
        /* Commenting out until register writes are defined.
         *
         * { // Block 2
         *     {  "DS2.SR3",  true,   "RegWrite",          "port_1",    "'0x11, 0x10'",                  ""      }, // wake_up_routine_with_redundancy.SR3, overrides wake_up_routine_with_redundancy.SR1 and wake_up_routine_with_redundancy.SR2
         *     {  "DS2.SR5",  true,   "RegWrite",          "port_2",    "'0x07, 0x13'",                  ""      }, // wake_up_routine_with_redundancy.SR5, overrides wake_up_routine_with_redundancy.SR4
         * },
         */
        {
            // Future Block 3
            // tag,        enable, task,                pins,        value,                           comment
            {"DS3.SR1", true, "SetVoltage",   "PwrPins", "2.2V", ""},       // pwr_up_levels.SR1
            {"DS3.SR2", true, "MaxExpectedVoltage", "PwrPins", "2.5V", ""}, // pwr_up_levels.SR2
            {"DS3.SR3", true, "MinAllowedCurrent", "PwrPins", "0mA", ""},   // pwr_up_levels.SR3
            {"DS3.SR4", true, "MaxAllowedCurrent", "PwrPins", "300mA", ""}, // pwr_up_levels.SR4
            {"DS3.SR5", true, "Vil", "LogicPins", "100mV", ""},             // pwr_up_levels.SR5
            {"DS3.SR6", true, "Vih", "LogicPins", "2V", ""},                // pwr_up_levels.SR6
            {"DS3.SR7", true, "Vol", "LogicPins", "500mV", ""},             // pwr_up_levels.SR7
            {"DS3.SR8", true, "Voh", "LogicPins", "1500mV", ""},            // pwr_up_levels.SR8
            {"DS3.SR11", true, "Vref", "LogicPins", "1V", ""},              // pwr_up_levels.SR11
        },
        {
            // Future Block 4
            {"DS3.SR12", true, "Delay", "", "100uS", ""}, // pwr_up_levels.SR12
        },
    };

    UNO_DeviceSetup* deviceSetup6 = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_6", EV_DEVICE_SETUP));
    CHECK(deviceSetup6 != nullptr);
    CHECK(deviceSetup6->rowsAreNonNull());
    std::vector<std::string>              flatRows        = deviceSetup6->flattenDeviceSetup();
    std::vector<std::vector<std::string>> firstPassBlocks = deviceSetup6->identifySyncPointBlocks(flatRows);
    int                                   numBlocks       = firstPassBlocks.size();
    CHECK_EQUAL(expectedBlocks.size(), numBlocks);
    CHECK(deviceSetup6->trimDuplicates(firstPassBlocks));

    for (int blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
    {
        std::cout << "Verifying firstPassBlocks[" << blockIndex
                  << "] in TEST(TrimDuplicates)." << std::endl;
        std::vector<std::string>& dutBlockRows = firstPassBlocks[blockIndex];
        CHECK(verifyTaskRows(dutBlockRows, expectedBlocks[blockIndex]));
    }
}

TEST(PropertyBlocks)
{
    // use the comment field to check the units
    std::vector<std::vector<Task>> expectedBlocks = {
        {
            // tag,        enable, task,                pins,        value,                           comment
            {"DS1.SR2", true, "MaxExpectedVoltage", "PwrPins", "2.5, 2.5, 2.5", "V"},    // pwr_up_levels_with_redundancy.SR2
            {"DS1.SR3", true, "MinAllowedCurrent", "PwrPins", "0, 0, 0", "A"},           // pwr_up_levels_with_redundancy.SR3
            {"DS1.SR12", true, "SetVoltage",   "PwrPins", "2.4, 2.4, 2.4", "V"},         // pwr_up_levels_with_redundancy.SR12, overrides pwr_up_levels_with_redundancy.SR1
            {"DS1.SR13", true, "MaxAllowedCurrent", "PwrPins", "0.15, 0.15, 0.15", "A"}, // pwr_up_levels_with_redundancy.SR13, overrides pwr_up_levels_with_redundancy.SR4
        },
        {
            {"DS1.SR5", true, "Vil", "LogicPins", "0.1, 0.1, 0.1", "V"},     // pwr_up_levels_with_redundancy.SR5
            {"DS1.SR6", true, "Vih", "LogicPins", "2, 2, 2", "V"},           // pwr_up_levels_with_redundancy.SR6
            {"DS1.SR8", true, "Voh", "LogicPins", "1.5, 1.5, 1.5", "V"},     // pwr_up_levels_with_redundancy.SR8
            {"DS1.SR11", true, "Vref", "LogicPins", "1, 1, 1", "V"},         // pwr_up_levels_with_redundancy.SR11
            {"DS1.SR14", true, "Vol", "LogicPins", "0.25, 0.25, 0.25", "V"}, // pwr_up_levels_with_redundancy.SR14, overrides pwr_up_levels_with_redundancy.SR7
        },
        {
            {"DS1.SRX", true, "Delay", "", "100us", ""}, // pwr_up_levels.SRX
            // For DeviceSetup_7: {"DS1.SRX",  true,   "FunctionCall",       "",          "FunctionCall(MyFunctionCall), FunctionCall(MyFunctionCall), FunctionCall(MyFunctionCall)", ""}, // pwr_up_levels.SRX
        },
        {
            // tag,        enable, task,                pins,        value,                           comment
            {"DS3.SR1", true, "SetVoltage",   "PwrPins", "2.2, 2.2, 2.2", "V"},       // pwr_up_levels.SR1
            {"DS3.SR2", true, "MaxExpectedVoltage", "PwrPins", "2.5, 2.5, 2.5", "V"}, // pwr_up_levels.SR2
            {"DS3.SR3", true, "MinAllowedCurrent", "PwrPins", "0, 0, 0", "A"},        // pwr_up_levels.SR3
            {"DS3.SR4", true, "MaxAllowedCurrent", "PwrPins", "0.3, 0.3, 0.3", "A"},  // pwr_up_levels.SR4
        },
        {
            {"DS3.SR5", true, "Vil", "LogicPins", "0.1, 0.1, 0.1", "V"}, // pwr_up_levels.SR5
            {"DS3.SR6", true, "Vih", "LogicPins", "2, 2, 2", "V"},       // pwr_up_levels.SR6
            {"DS3.SR7", true, "Vol", "LogicPins", "0.5, 0.5, 0.5", "V"}, // pwr_up_levels.SR7
            {"DS3.SR8", true, "Voh", "LogicPins", "1.5, 1.5, 1.5", "V"}, // pwr_up_levels.SR8
            {"DS3.SR11", true, "Vref", "LogicPins", "1, 1, 1", "V"},     // pwr_up_levels.SR11
        },
        {
            {"DS3.SR12", true, "Delay", "", "100us", ""}, // pwr_up_levels.SR12
        },
    };

    UNO_DeviceSetup* deviceSetup6 = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_6", EV_DEVICE_SETUP));

    std::vector<std::string>              flatRows        = deviceSetup6->flattenDeviceSetup();
    std::vector<std::vector<std::string>> firstPassBlocks = deviceSetup6->identifySyncPointBlocks(flatRows);
    CHECK(deviceSetup6->trimDuplicates(firstPassBlocks));
    PropertyBlocks propertyBlocks = deviceSetup6->identifyPropertyBlocks(firstPassBlocks);
    int            numBlocks      = propertyBlocks.size();
    CHECK_EQUAL(expectedBlocks.size(), numBlocks);
    CHECK(deviceSetup6->populateSetupCache(propertyBlocks));

    for (int blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
    {
        std::cout << "Verifying propertyBlocks[" << blockIndex
                  << "] in TEST(PropertyBlocks)." << std::endl;
        std::vector<std::string>& dutBlockRows = propertyBlocks[blockIndex].second;
        CHECK(verifyTaskRows(dutBlockRows, expectedBlocks[blockIndex]));

        std::cout << "Verifying deviceSetup6->allBlockRows(" << blockIndex
                  << ") in TEST(PropertyBlocks)." << std::endl;
        std::vector<std::string> blockRows = deviceSetup6->allBlockRows(blockIndex);
        CHECK(verifyTaskRows(blockRows, expectedBlocks[blockIndex]));

        std::cout << "Verifying deviceSetup6->getBlock(" << blockIndex
                  << ")->pgid in TEST(PropertyBlocks)." << std::endl;
        std::set<std::string> pinExpressions = std::set<std::string>();
        for (const auto& row : expectedBlocks[blockIndex])
        {
            pinExpressions.insert(row.pins);
        }
        std::string allPins = "";
        for (const auto& pin : pinExpressions)
        {
            if (allPins != "")
            {
                allPins += "+";
            }
            allPins += pin;
        }

        Expr* expr = new (BASE_SHMINFO) Expr();
        expr->Change(allPins.c_str());
        const EV_Pgid blockPins = expr->GetPgid();

        const SetupCacheBlock* block = deviceSetup6->getBlock(blockIndex);

        if (allPins != "")
        {
            // This is the expected case.
            CHECK(block->pgid == blockPins);
            if (block->pgid != blockPins)
            {
                std::string expectedPgid = (blockPins.GetExprString()) ?: "";
                std::string actualPgid   = (block->pgid.GetExprString()) ?: "";
                errmsg << "Expected \"" << expectedPgid << "\", found \""
                          << actualPgid << "\"" << " at blockIndex " << blockIndex << "" << std::endl;
            }
        }
        else
        {
            // The expectation is that there are no pins for this row.  We can't
            // directly compare to an empty pin expression because the
            // expression we would create would result in an invlaid pin group
            // while the pins on the row are a unique Pgid that contains no
            // pins.  For this case, just compare the strings.
            std::string expectedPgid = (blockPins.GetExprString()) ?: "";
            std::string actualPgid   = (block->pgid.GetExprString()) ?: "";
            CHECK_EQUAL(expectedPgid, actualPgid);
            if (actualPgid != expectedPgid)
            {
                errmsg << "Expected \"" << expectedPgid << "\", found \""
                          << actualPgid << "\"" << " at blockIndex " << blockIndex << "" << std::endl;
            }
        }

        delete expr;
    }

    DeviceSetupResolve::PerFlowNodeCachePtr node
        = DeviceSetupResolve::PerFlowNodeCachePtr(
            new DeviceSetupResolve::PerFlowNodeCache(*deviceSetup6, deviceSetup6->structureTC));
    node->rebuild();
    // Verify the same set of information in the flow node cache.
    numBlocks = node->getNumPerFlowNodeBlocks();
    CHECK_EQUAL(expectedBlocks.size(), numBlocks);
    if (expectedBlocks.size() != numBlocks)
    {
        errmsg << "Expected " << expectedBlocks.size() << " blocks, "
                  << "found " << numBlocks << "." << std::endl;
    }

    for (int blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
    {
        std::cout << "Verifying PerFlowNodeBlock[" << blockIndex
                  << "] in TEST(PropertyBlocks)." << std::endl;

        std::vector<Task>                                      expectedBlock     = expectedBlocks[blockIndex];
        const DeviceSetupResolve::PerFlowNodeBlock&               perNodeCacheBlock = node->getPerFlowNodeBlock(blockIndex);
        const std::vector<DeviceSetupResolve::PerFlowNodeRowPtr>& perNodeCacheRows  = perNodeCacheBlock.getPerFlowNodeRows();

        int numRows = perNodeCacheRows.size();
        CHECK_EQUAL(expectedBlock.size(), numRows);
        int perNodeCacheRowIndex = 0;
        for (int expectedRowIndex = 0; expectedRowIndex < numRows; ++expectedRowIndex)
        {
            const Task& expectedRow = expectedBlock[expectedRowIndex];
            if (expectedRow.enable == false)
            {
                continue;
            }
            std::cout << "Verifying PerFlowNodeBlock[" << blockIndex
                      << "]PerFlowNodeRow[" << perNodeCacheRowIndex
                      << "] in TEST(PropertyBlocks)." << std::endl;
            DeviceSetupResolve::PerFlowNodeRowPtr perNodeCacheRow = perNodeCacheRows[perNodeCacheRowIndex++];

            // Task: tag, enable, task, pins, value, comment
            // PerFlowNodeRow: getTag(), getCategory(), getPins(), getValue()
            CHECK_EQUAL(expectedRow.tag, perNodeCacheRow->getTag());
            if (expectedRow.tag != perNodeCacheRow->getTag())
            {
                errmsg << "Expected tag \"" << expectedRow.tag
                          << "\", found \"" << perNodeCacheRow->getTag()
                          << "\"." << std::endl;
            }

            DeviceSetupLookup::TaskCategory expectedTaskCategory
                = DeviceSetupLookup::getTaskInfo(expectedRow.task).taskCategory;
            CHECK(expectedTaskCategory == perNodeCacheRow->getCategory());
            if (expectedTaskCategory != perNodeCacheRow->getCategory())
            {
                errmsg << "Expected task category for \"" << expectedRow.task
                          << "\" in row " << perNodeCacheRowIndex << " not found." << std::endl;
            }

            UTL::PinML expectedPins = expectedRow.pins.c_str();
            CHECK_EQUAL(expectedPins, perNodeCacheRow->getPins());
            if (expectedPins != perNodeCacheRow->getPins())
            {
                errmsg << "Expected pins \"" << expectedRow.pins
                          << "\", found \"" << perNodeCacheRow->getPins().GetName()
                          << "\"." << std::endl;
            }

            CHECK_EQUAL(expectedRow.value.c_str(), perNodeCacheRow->getValue().GetText());
            if (expectedRow.value.c_str() != perNodeCacheRow->getValue().GetText())
            {
                errmsg << "Expected value \"" << expectedRow.value
                          << "\", found \"" << perNodeCacheRow->getValue().GetText()
                          << "\"." << std::endl;
            }

            auto& val = perNodeCacheRow->getValue();
            if (expectedRow.task == "Delay")
            {
                CHECK_EQUAL(UTL::SV_SCALAR_S, val.GetConfig());
            }
            else if (expectedRow.task == "FunctionCall")
            {
                CHECK_EQUAL(UTL::SV_SCALAR_M, val.GetConfig());
            }
            else
            {
                CHECK_EQUAL(UTL::SV_SCALAR_M, val.GetConfig());
                CHECK_EQUAL(expectedRow.comment.c_str(), val.GetFloatM().GetUnits());
            }
        }
    }
}

bool verifyDriverCalls(UTL_DeviceSetupTaskAction action, const std::vector<std::vector<Task>>& expectedBlocks, bool transactionCountUpdateExpected = false)
{
    bool returnValue = true;
    static std::map<DeviceSetupLookup::TaskCategory, uint64_t> lastTransactionCounts;

    std::map<DeviceSetupLookup::TaskCategory, std::pair<UTL::PinML (*)(), UTL_DeviceSetupStruct (*)()>> getterLookup = {
        {DeviceSetupLookup::TaskCategory::PINLEVELS, {getLastPinLevelsPinML, getLastPinLevelsSetupStruct}},
        {DeviceSetupLookup::TaskCategory::PINMODES, {getLastPinModesPinML, getLastPinModesSetupStruct}},
        {DeviceSetupLookup::TaskCategory::PATTERN, {getLastPatternPinML, getLastPatternSetupStruct}},
        {DeviceSetupLookup::TaskCategory::FORCEV, {getLastForceVPinML, getLastForceVSetupStruct}},
        {DeviceSetupLookup::TaskCategory::CBIT, {getLastCBitPinML, getLastCBitSetupStruct}},
        {DeviceSetupLookup::TaskCategory::DELAY, {getLastDelayPinML, getLastDelaySetupStruct}},
        {DeviceSetupLookup::TaskCategory::FUNCTION_CALL, {getLastFunctionCallPinML, getLastFunctionCallSetupStruct}},
    };

    bool transactionCountUpdated = false;
    for (const auto& block : expectedBlocks)
    {
        const Task&                                              firstTask = block[0];
        DeviceSetupLookup::TaskInfo                              taskInfo  = DeviceSetupLookup::getTaskInfo(firstTask.task);
        std::pair<UTL::PinML (*)(), UTL_DeviceSetupStruct (*)()> getters   = getterLookup[taskInfo.taskCategory];
        UTL::PinML (*pinMLGetter)()                                        = getters.first;
        UTL_DeviceSetupStruct (*setupStructGetter)()                       = getters.second;

        // Validate the pins.
        std::string pinsString = "";
        for (const auto& row : block)
        {
            if (row.pins == "") {
                continue;
            }

            if (pinsString != "")
            {
                pinsString += "+";
            }
            pinsString += row.pins;
        }
        UTL::PinML expectedPinML = UTL::UTL_VOID;
        if (pinsString != "")
        {
            expectedPinML = UTL::PinML(pinsString.c_str());
        }
        UTL::PinML actualPinML = pinMLGetter();
        if (actualPinML != expectedPinML)
        {
            errmsg << "Expected pins '" << expectedPinML << "' for "
                      << firstTask.task << ", got '" << actualPinML << "'."
                      << std::endl;
            returnValue = false;
        }

        // Validate the DeviceSetupStruct.
        UTL_DeviceSetupStruct setupStruct = setupStructGetter();
        if (setupStruct.Action != action)
        {
            errmsg << "Expected action not received for "
                      << firstTask.task << "." << std::endl;
            returnValue = false;
        }

        if (action != UTL_DeviceSetupTaskAction::CLEAR)
        {
            // We have valid values to validate.
            // Validate the values.
            size_t                                  rowIndex = 0;
            const std::vector<UTL_DeviceSetupTask>& tasks    = setupStruct.Tasks;
            if (tasks.size() == block.size())
            {
                for (; rowIndex < block.size(); ++rowIndex)
                {
                    UTL::BasicVar expectedValue;
                    bool          ret = true;
                    if (block[rowIndex].task == "Delay")
                    {
                        UTL::FloatS var;
                        ret = ExprToBasicVar(Expr(block[rowIndex].value.c_str()), var);
                        if (ret)
                        {
                            expectedValue = var;
                        }
                    }
                    else if (block[rowIndex].task == "FunctionCall")
                    {
                        UTL::ObjectS var;
                        ret = ExprToBasicVar(Expr(block[rowIndex].value.c_str()), var);
                        if (ret)
                        {
                            expectedValue = var;
                        }
                    }
                    else if (block[rowIndex].task == "RemoveSupply")
                    {
                        // Do nothing.  ret is already true, which is what we want.
                        // RemoveSupply tasks have no value, which is what expectedValue
                        // already is, so no need to evaluate anything.
                    }
                    else
                    {
                        ret = ExprToBasicVar(Expr(block[rowIndex].value.c_str()), expectedValue, NULL, false, true, true);
                    }
                    if (!ret)
                    {
                        errmsg << "Could not convert '" << block[rowIndex].value
                                  << "' to BasicVar for " << firstTask.task << "."
                                  << std::endl;
                        returnValue = false;
                        continue;
                    }

                    if (tasks[rowIndex].Value != expectedValue)
                    {
                        errmsg << std::fixed << std::setprecision(36)
                                  << "Expected value '" << expectedValue
                                  << "' for " << block[rowIndex].tag << " in "
                                  << firstTask.task << ", got '"
                                  << tasks[rowIndex].Value << "'." << std::endl;
                        returnValue = false;
                    }

                    UTL::PinML expectedPinML = UTL::PinML(block[rowIndex].pins.c_str());
                    if (tasks[rowIndex].Pins != expectedPinML)
                    {
                        errmsg << "Expected pins '" << expectedPinML
                                  << "' for " << block[rowIndex].tag << " in "
                                  << firstTask.task << ", got '"
                                  << tasks[rowIndex].Pins << "'." << std::endl;
                        returnValue = false;
                    }

                    UTL_DeviceSetupTaskEnum expectedEnum = DeviceSetupResolve::taskNameToTaskEnum[block[rowIndex].task];
                    if (tasks[rowIndex].TaskEnum != expectedEnum)
                    {
                        errmsg << "Expected enum for " << block[rowIndex].tag
                                  << " in " << firstTask.task
                                  << " not found." << std::endl;
                        returnValue = false;
                    }

                    if (tasks[rowIndex].RtvFlag != false)
                    {
                        errmsg << "RtvFlag is true for " << block[rowIndex].tag
                                  << " in " << firstTask.task << "." << std::endl;
                        returnValue = false;
                    }
                }
            }
            else
            {
                errmsg << "Expected " << block.size() << " tasks.  Got "
                          << tasks.size() << "." << std::endl;
                returnValue = false;
            }
        }

        if (lastTransactionCounts[taskInfo.taskCategory] != setupStruct.GlobalTransactionCount) {
            transactionCountUpdated = true;
        }
        lastTransactionCounts[taskInfo.taskCategory] = setupStruct.GlobalTransactionCount;
    }

    if (transactionCountUpdateExpected)
    {
        if (transactionCountUpdated)
        {
            std::cout << "Expected transaction count update was seen." << std::endl;
        }
        else
        {
            errmsg << "Expected transaction count update but none was seen." << std::endl;
            returnValue = false;
        }
    }

    return returnValue;
}

TEST(Resolve)
{
    std::vector<std::vector<Task>> expectedBlocks = {
        {
            // tag,      enable, task,                 pins,        value,   comment
            {"DS1.SR2",  true,   "MaxExpectedVoltage", "PwrPins",   "2.5V",  ""}, // pwr_up_levels_with_redundancy.SR2
            {"DS1.SR3",  true,   "MinAllowedCurrent",  "PwrPins",   "0A",    ""}, // pwr_up_levels_with_redundancy.SR3
            {"DS1.SR12", true,   "SetVoltage",         "PwrPins",   "2.4V",  ""}, // pwr_up_levels_with_redundancy.SR12, overrides pwr_up_levels_with_redundancy.SR1
            {"DS1.SR13", true,   "MaxAllowedCurrent",  "PwrPins",   "0.15A", ""}, // pwr_up_levels_with_redundancy.SR13, overrides pwr_up_levels_with_redundancy.SR4
        },
        {
            {"DS1.SR5",  true,   "Vil",                "LogicPins", "0.1V",  ""}, // pwr_up_levels_with_redundancy.SR5
            {"DS1.SR6",  true,   "Vih",                "LogicPins", "2V",    ""}, // pwr_up_levels_with_redundancy.SR6
            {"DS1.SR8",  true,   "Voh",                "LogicPins", "1.5V",  ""}, // pwr_up_levels_with_redundancy.SR8
            {"DS1.SR11", true,   "Vref",               "LogicPins", "1V",    ""}, // pwr_up_levels_with_redundancy.SR11
            {"DS1.SR14", true,   "Vol",                "LogicPins", "0.25V", ""}, // pwr_up_levels_with_redundancy.SR14, overrides pwr_up_levels_with_redundancy.SR7
        },
        {
            {"DS1.SRX",  true,   "Delay",              "",          "100uS", ""}, // pwr_up_levels.SRX
        },
        {
            // tag,      enable, task,                 pins,        value,   comment
            {"DS3.SR1",  true,   "SetVoltage",         "PwrPins",   "2.2V",  ""}, // pwr_up_levels.SR1
            {"DS3.SR2",  true,   "MaxExpectedVoltage", "PwrPins",   "2.5V",  ""}, // pwr_up_levels.SR2
            {"DS3.SR3",  true,   "MinAllowedCurrent",  "PwrPins",   "0A",    ""}, // pwr_up_levels.SR3
            {"DS3.SR4",  true,   "MaxAllowedCurrent",  "PwrPins",   "0.3A",  ""}, // pwr_up_levels.SR4
        },
        {
            {"DS3.SR5",  true,   "Vil",                "LogicPins", "0.1V",  ""}, // pwr_up_levels.SR5
            {"DS3.SR6",  true,   "Vih",                "LogicPins", "2V",    ""}, // pwr_up_levels.SR6
            {"DS3.SR7",  true,   "Vol",                "LogicPins", "0.5V",  ""}, // pwr_up_levels.SR7
            {"DS3.SR8",  true,   "Voh",                "LogicPins", "1.5V",  ""}, // pwr_up_levels.SR8
            {"DS3.SR11", true,   "Vref",               "LogicPins", "1V",    ""}, // pwr_up_levels.SR11
        },
        {
            {"DS3.SR12", true,   "Delay",              "",          "100uS", ""}, // pwr_up_levels.SR12
        },
    };

    // Override the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, unitTestDeviceSetupPinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, unitTestDeviceSetupPinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, unitTestDeviceSetupPattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, unitTestDeviceSetupForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, unitTestDeviceSetupCBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, unitTestDeviceSetupDelay));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FUNCTION_CALL, unitTestDeviceSetupFunctionCall));
    clearDriverCache();

    UNO_DeviceSetup* deviceSetup6        = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_6", EV_DEVICE_SETUP));
    size_t        numDriverEntries = 0;

    std::cout << "Verifying resolve for deviceSetup6." << std::endl;
    bool successful = deviceSetup6->resolve();
    CHECK(successful);
    if (!successful)
    {
        errmsg << "resolve() failed for deviceSetup6." << std::endl;
    }

    std::cout << "Verifying prepDrivers for deviceSetup6." << std::endl;
    successful       = deviceSetup6->resolver()->prepDrivers();
    numDriverEntries = getNumDriverEntries();
    CHECK(successful);
    CHECK(numDriverEntries != 0);
    if (!successful)
    {
        errmsg << "prepDrivers() failed for deviceSetup6." << std::endl;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::PREP, expectedBlocks);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for prepDrivers() failed for deviceSetup6." << std::endl;
    }

    std::cout << "Verifying execDrivers for deviceSetup6." << std::endl;
    successful = deviceSetup6->resolver()->execDrivers();
    CHECK(successful);
    CHECK_EQUAL(numDriverEntries, getNumDriverEntries());
    if (!successful)
    {
        errmsg << "execDrivers() failed for deviceSetup6." << std::endl;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::EXECUTE, expectedBlocks);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for execDrivers() failed for deviceSetup6." << std::endl;
    }
    // Verify that if we do it again, we get the same number of calls.
    deviceSetup6->resolver()->execDrivers();
    CHECK_EQUAL(numDriverEntries, getNumDriverEntries());
    clearDriverCache();

    // Verify the cache blocks.
    for (const auto& perFlowNodeCache : deviceSetup6->resolver()->perFlowNodeCache)
    {
        DeviceSetupResolve::PerFlowNodeCachePtr perFlowNodeCachePtr = perFlowNodeCache.second;
        for (const auto& perFlowNodeBlockPtr : perFlowNodeCachePtr->perFlowNodeBlocks)
        {
            int              blockIndex         = perFlowNodeBlockPtr->getBlockIndex();
            SetupCacheBlock* setupCacheBlockPtr = deviceSetup6->getBlock(blockIndex);
            CHECK(setupCacheBlockPtr);
            CHECK_EQUAL(setupCacheBlockPtr->blockId, perFlowNodeBlockPtr->getBlockId());
            CHECK_EQUAL(setupCacheBlockPtr->property, perFlowNodeBlockPtr->getProperty());
        }
    }

    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("SecondFlow", EV_NEW_FLOW));
    CHECK(flow);
    if (flow)
    {
        EV_CURTP->SetActiveNewFlow(flow);
        flow->Execute();
    }
    CHECK((getNumDriverEntries() > 0) && (getNumDriverEntries() % numDriverEntries == 0));

    // Reset the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, UTL_DeviceSetup_PinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, UTL_DeviceSetup_PinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, UTL_DeviceSetup_Pattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, UTL_DeviceSetup_ForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, UTL_DeviceSetup_CBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, UTL_DeviceSetup_Delay));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FUNCTION_CALL, UTL_DeviceSetup_FunctionCall));
    clearDriverCache();
}

TEST(Overlap)
{
    UNO_DeviceSetup* pwrUpLevelsWithOverlap = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("pwr_up_levels_with_overlap", EV_DEVICE_SETUP));
    std::cout << "Verifying resolve for pwrUpLevelsWithOverlap." << std::endl;
    bool successful = pwrUpLevelsWithOverlap->resolve();
    CHECK(!successful);
    if (!successful)
    {
        std::cout << "resolve() failed for pwrUpLevelsWithOverlap as expected." << std::endl;
    }
    else
    {
        errmsg << "resolve() succeeded for pwrUpLevelsWithOverlap and should not have." << std::endl;
    }

}

TEST(UpdateValue)
{
    std::vector<std::vector<Task>> expectedBlocks = {
        {
            // tag,      enable, task,                 pins,        value,   comment
            {"DS1.SR2",  true,   "MaxExpectedVoltage", "PwrPins",   "2.5V",  ""}, // pwr_up_levels_with_redundancy.SR2
            {"DS1.SR3",  true,   "MinAllowedCurrent",  "PwrPins",   "0A",    ""}, // pwr_up_levels_with_redundancy.SR3
            {"DS1.SR12", true,   "SetVoltage",         "PwrPins",   "2.4V",  ""}, // pwr_up_levels_with_redundancy.SR12, overrides pwr_up_levels_with_redundancy.SR1
            {"DS1.SR13", true,   "MaxAllowedCurrent",  "PwrPins",   "0.15A", ""}, // pwr_up_levels_with_redundancy.SR13, overrides pwr_up_levels_with_redundancy.SR4
        },
        {
            {"DS1.SR5",  true,   "Vil",                "LogicPins", "0.1V",  ""}, // pwr_up_levels_with_redundancy.SR5
            {"DS1.SR6",  true,   "Vih",                "LogicPins", "2V",    ""}, // pwr_up_levels_with_redundancy.SR6
            {"DS1.SR8",  true,   "Voh",                "LogicPins", "1.5V",  ""}, // pwr_up_levels_with_redundancy.SR8
            {"DS1.SR11", true,   "Vref",               "LogicPins", "1V",    ""}, // pwr_up_levels_with_redundancy.SR11
            {"DS1.SR14", true,   "Vol",                "LogicPins", "0.25V", ""}, // pwr_up_levels_with_redundancy.SR14, overrides pwr_up_levels_with_redundancy.SR7
        },
        {
            {"DS1.SRX",  true,   "Delay",              "",          "100uS", ""}, // pwr_up_levels.SRX
        },
        {
            // tag,      enable, task,                 pins,        value,   comment
            {"DS3.SR1",  true,   "SetVoltage",         "PwrPins",   "2.2V",  ""}, // pwr_up_levels.SR1
            {"DS3.SR2",  true,   "MaxExpectedVoltage", "PwrPins",   "2.5V",  ""}, // pwr_up_levels.SR2
            {"DS3.SR3",  true,   "MinAllowedCurrent",  "PwrPins",   "0A",    ""}, // pwr_up_levels.SR3
            {"DS3.SR4",  true,   "MaxAllowedCurrent",  "PwrPins",   "0.3A",  ""}, // pwr_up_levels.SR4
        },
        {
            {"DS3.SR5",  true,   "Vil",                "LogicPins", "0.1V",  ""}, // pwr_up_levels.SR5
            {"DS3.SR6",  true,   "Vih",                "LogicPins", "2V",    ""}, // pwr_up_levels.SR6
            {"DS3.SR7",  true,   "Vol",                "LogicPins", "0.5V",  ""}, // pwr_up_levels.SR7
            {"DS3.SR8",  true,   "Voh",                "LogicPins", "1.5V",  ""}, // pwr_up_levels.SR8
            {"DS3.SR11", true,   "Vref",               "LogicPins", "1V",    ""}, // pwr_up_levels.SR11
        },
        {
            {"DS3.SR12", true,   "Delay",              "",          "100uS", ""}, // pwr_up_levels.SR12
        },
    };

    // Override the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, unitTestDeviceSetupPinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, unitTestDeviceSetupPinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, unitTestDeviceSetupPattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, unitTestDeviceSetupForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, unitTestDeviceSetupCBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, unitTestDeviceSetupDelay));
    clearDriverCache();

    UNO_DeviceSetup* deviceSetup6        = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_6", EV_DEVICE_SETUP));
    size_t        numDriverEntries = 0;

    // Resolve, prep, and execute once and verify.
    std::cout << "Verifying resolve, prep, and execute for deviceSetup6." << std::endl;
    bool successful = deviceSetup6->resolve();
    CHECK(successful);
    if (!successful)
    {
        errmsg << "resolve() failed for deviceSetup6." << std::endl;
        return;
    }
    successful       = deviceSetup6->resolver()->prepDrivers();
    CHECK(successful);
    numDriverEntries = getNumDriverEntries();
    CHECK(numDriverEntries != 0);
    if (!successful)
    {
        errmsg << "prepDrivers() failed for deviceSetup6." << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::PREP, expectedBlocks);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for prepDrivers() failed for deviceSetup6." << std::endl;
        return;
    }
    successful = deviceSetup6->resolver()->execDrivers();
    CHECK(successful);
    CHECK_EQUAL(numDriverEntries, getNumDriverEntries());
    if (!successful)
    {
        errmsg << "execDrivers() failed for deviceSetup6." << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::EXECUTE, expectedBlocks);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for execDrivers() failed for deviceSetup6." << std::endl;
        return;
    }

    ////////////////////////////////////////////////////////////////////////////
    std::cout << "Modifying expressions and re-validating." << std::endl;
    UNO_DeviceSetup* pwrUpLevelsWithRedundancy = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("pwr_up_levels_with_redundancy", EV_DEVICE_SETUP));
    CHECK(pwrUpLevelsWithRedundancy);
    if (!pwrUpLevelsWithRedundancy)
    {
        errmsg << "Could not get DeviceSetup pwr_up_levels_with_redundancy." << std::endl;
        return;
    }
    pwrUpLevelsWithRedundancy->setCell(1, UNO_DeviceSetupRowField::Value, "2.3V"); // Correpsonds to expectedBlocks[0][0].value
    expectedBlocks[0][0].value = "2.3V";

    successful = deviceSetup6->resolver()->prepDrivers();
    CHECK(successful);
    CHECK_EQUAL(numDriverEntries, getNumDriverEntries());
    if (!successful)
    {
        errmsg << "prepDrivers() failed for deviceSetup6." << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::PREP, expectedBlocks, true);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for prepDrivers() failed for deviceSetup6." << std::endl;
        return;
    }

    successful = deviceSetup6->resolver()->execDrivers();
    CHECK(successful);
    CHECK_EQUAL(numDriverEntries, getNumDriverEntries());
    if (!successful)
    {
        errmsg << "execDrivers() failed for deviceSetup6." << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::EXECUTE, expectedBlocks);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for execDrivers() failed for deviceSetup6." << std::endl;
        return;
    }

    CHECK_EQUAL("DeviceSetup_6", deviceSetup6->GetDisplayName());
    if (deviceSetup6->GetDisplayName() != std::string("DeviceSetup_6")) {
        errmsg
            << "Expected display name of deviceSetup6 to be \"DeviceSetup_6\" but found \""
            << deviceSetup6->GetDisplayName() << "\"" << std::endl;
        return;
    }

    // Reset the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, UTL_DeviceSetup_PinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, UTL_DeviceSetup_PinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, UTL_DeviceSetup_Pattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, UTL_DeviceSetup_ForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, UTL_DeviceSetup_CBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, UTL_DeviceSetup_Delay));
    clearDriverCache();
}

TEST(SetupAndExit)
{
    std::vector<std::vector<Task>> expectedBlocks = {
        {
            // tag,      enable, task,                 pins,        value,   comment
            {"DS1.SR2",  true,   "MaxExpectedVoltage", "PwrPins",   "2.5V",  ""}, // pwr_up_levels_with_function_call.SR2
            {"DS1.SR3",  true,   "MinAllowedCurrent",  "PwrPins",   "0A",    ""}, // pwr_up_levels_with_function_call.SR3
            {"DS1.SR12", true,   "SetVoltage",         "PwrPins",   "2.4V",  ""}, // pwr_up_levels_with_function_call.SR12, overrides pwr_up_levels_with_function_call.SR1
            {"DS1.SR13", true,   "MaxAllowedCurrent",  "PwrPins",   "0.15A", ""}, // pwr_up_levels_with_function_call.SR13, overrides pwr_up_levels_with_function_call.SR4
        },
        {
            {"DS1.SR5",  true,   "Vil",                "LogicPins", "0.1V",  ""}, // pwr_up_levels_with_function_call.SR5
            {"DS1.SR6",  true,   "Vih",                "LogicPins", "2V",    ""}, // pwr_up_levels_with_function_call.SR6
            {"DS1.SR8",  true,   "Voh",                "LogicPins", "1.5V",  ""}, // pwr_up_levels_with_function_call.SR8
            {"DS1.SR11", true,   "Vref",               "LogicPins", "1V",    ""}, // pwr_up_levels_with_function_call.SR11
            {"DS1.SR14", true,   "Vol",                "LogicPins", "0.25V", ""}, // pwr_up_levels_with_function_call.SR14, overrides pwr_up_levels_with_function_call.SR7
        },
        {
            {"DS1.SRX",  true,   "FunctionCall",       "",          "&MyFunctionCall", ""}, // pwr_up_levels.SRX
        },
        {
            // tag,      enable, task,                 pins,        value,   comment
            {"DS3.SR1",  true,   "SetVoltage",         "PwrPins",   "2.2V",  ""}, // pwr_up_levels.SR1
            {"DS3.SR2",  true,   "MaxExpectedVoltage", "PwrPins",   "2.5V",  ""}, // pwr_up_levels.SR2
            {"DS3.SR3",  true,   "MinAllowedCurrent",  "PwrPins",   "0A",    ""}, // pwr_up_levels.SR3
            {"DS3.SR4",  true,   "MaxAllowedCurrent",  "PwrPins",   "0.3A",  ""}, // pwr_up_levels.SR4
        },
        {
            {"DS3.SR5",  true,   "Vil",                "LogicPins", "0.1V",  ""}, // pwr_up_levels.SR5
            {"DS3.SR6",  true,   "Vih",                "LogicPins", "2V",    ""}, // pwr_up_levels.SR6
            {"DS3.SR7",  true,   "Vol",                "LogicPins", "0.5V",  ""}, // pwr_up_levels.SR7
            {"DS3.SR8",  true,   "Voh",                "LogicPins", "1.5V",  ""}, // pwr_up_levels.SR8
            {"DS3.SR11", true,   "Vref",               "LogicPins", "1V",    ""}, // pwr_up_levels.SR11
        },
        {
            {"DS3.SR12", true,   "Delay",              "",          "100uS", ""}, // pwr_up_levels.SR12
        },
        {
            {"SRY",      true,   "RemoveSupply",       "P001",      "",      ""}, // SRY
        },
    };

    // Override the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, unitTestDeviceSetupPinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, unitTestDeviceSetupPinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, unitTestDeviceSetupPattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, unitTestDeviceSetupForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, unitTestDeviceSetupCBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, unitTestDeviceSetupDelay));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FUNCTION_CALL, unitTestDeviceSetupFunctionCall));
    clearDriverCache();

    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("ThirdFlow", EV_NEW_FLOW));
    CHECK(flow);
    if (!flow)
    {
        errmsg << "Could not get ThirdFlow from .uno." << std::endl;
        return;
    }

    EV_CURTP->SetActiveNewFlow(flow);
    CHECK_EQUAL(0, getNumDriverEntries());
    flow->Execute();
    CHECK(getNumDriverEntries() == 84); // 3 flow nodes * (entry + exit setup) * (execPrep + execute) * 7 blocks
    if (getNumDriverEntries() != 84)
    {
        errmsg << "Expected 84 driver entries, found " << getNumDriverEntries() << std::endl;
        return;
    }
    for (int i = 0; i < 6; ++i)
    {
        bool successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::PREP, expectedBlocks);
        CHECK(successful);
        if (!successful)
        {
            errmsg << "Validation of expected blocks for UpdatePWT() failed for ThirdFlow." << std::endl;
            return;
        }
        successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::EXECUTE, expectedBlocks);
        CHECK(successful);
        if (!successful)
        {
            errmsg << "Validation of expected blocks for UpdatePWT() failed for ThirdFlow." << std::endl;
            return;
        }
    }
    CHECK_EQUAL(0, getNumDriverEntries());

    std::cout << "Modifying expressions and re-validating." << std::endl;
    UNO_DeviceSetup* pwrUpLevelsWithFunctionCall = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("pwr_up_levels_with_function_call", EV_DEVICE_SETUP));
    CHECK(pwrUpLevelsWithFunctionCall);
    if (!pwrUpLevelsWithFunctionCall)
    {
        errmsg << "Could not get DeviceSetup pwr_up_levels_with_function_call." << std::endl;
        return;
    }
    pwrUpLevelsWithFunctionCall->setCell(2, UNO_DeviceSetupRowField::Value, "1A"); // Correpsonds to expectedBlocks[0][1].value
    expectedBlocks[0][1].value = "1A";
    clearDriverCache();
    flow->Execute();
    CHECK(getNumDriverEntries() == 84);
    for (int i = 0; i < 6; ++i)
    {
        bool successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::PREP, expectedBlocks, true);
        CHECK(successful);
        if (!successful)
        {
            errmsg << "Validation of expected blocks for UpdatePWT() failed for ThirdFlow." << std::endl;
            return;
        }
        successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::EXECUTE, expectedBlocks, true);
        CHECK(successful);
        if (!successful)
        {
            errmsg << "Validation of expected blocks for UpdatePWT() failed for ThirdFlow." << std::endl;
            return;
        }
    }
    CHECK_EQUAL(0, getNumDriverEntries());

    flow->Execute();
    CHECK(getNumDriverEntries() == 42);
    for (int i = 0; i < 6; ++i)
    {
        bool successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::EXECUTE, expectedBlocks);
        CHECK(successful);
        if (!successful)
        {
            errmsg << "Validation of expected blocks for Execute() failed for ThirdFlow." << std::endl;
            return;
        }
    }
    CHECK_EQUAL(0, getNumDriverEntries());

    auto testGroup = static_cast<UNO_TestGroup*>(TR_FindSymbol("TestGrp_0_WithRedundancy2", EV_TESTGROUP));
    CHECK(testGroup);
    if (!testGroup)
    {
        errmsg << "Could not get TestGrp_0_WithRedundancy2 from .uno." << std::endl;
        return;
    }

    UTL_UTest *utest = testGroup->GetTestGroupExecObj();
    CHECK(utest);
    if (!utest)
    {
        errmsg << "Could not get UTest from test group." << std::endl;
    }

    std::set<UNO_DeviceSetup*> deviceSetups = utest->GetDeviceSetups();
    CHECK_EQUAL(2, deviceSetups.size());
    for (const auto &deviceSetup : deviceSetups)
    {
        // utest->GetDeviceSetups() returns a std::set, so order is not
        // guaranteed.  Fortunately, there are only two entries, so we can
        // make sure the name is one of the two.
        std::string displayName = deviceSetup->GetDisplayName();
        if ((displayName != "TestGrp_0_WithRedundancy2.FuncTest_VBurstA.Setup")
            && (displayName != "TestGrp_0_WithRedundancy2.FuncTest_VBurstA.Exit")
        ) {
            errmsg << "ERROR: Display name of DeviceSetup object is not as expected." << std::endl;
            errmsg << "Found \"" << displayName << "\"." << std::endl;
            throw runtime_error("Display name of DeviceSetup object is not as expected.");
        }
    }

    testGroup = static_cast<UNO_TestGroup*>(TR_FindSymbol("TestGrp_1_WithRedundancy2", EV_TESTGROUP));
    CHECK(testGroup);
    if (!testGroup)
    {
        errmsg << "Could not get TestGrp_1_WithRedundancy2 from .uno." << std::endl;
        return;
    }

    utest = testGroup->GetTestGroupExecObj();
    CHECK(utest);
    if (!utest)
    {
        errmsg << "Could not get UTest from test group." << std::endl;
    }

    deviceSetups = utest->GetDeviceSetups();
    CHECK_EQUAL(2, deviceSetups.size());
    for (const auto &deviceSetup : deviceSetups)
    {
        std::string displayName = deviceSetup->GetDisplayName();
        if ((displayName != "TestGrp_1_WithRedundancy2.Block_1.Setup")
            && (displayName != "TestGrp_1_WithRedundancy2.Block_1.Exit")
        ) {
            errmsg << "ERROR: Display name of DeviceSetup object is not as expected." << std::endl;
            errmsg << "Found \"" << displayName << "\"." << std::endl;
            throw runtime_error("Display name of DeviceSetup object is not as expected.");
        }
    }

    testGroup = static_cast<UNO_TestGroup*>(TR_FindSymbol("TestGrp_2_WithRedundancy2", EV_TESTGROUP));
    CHECK(testGroup);
    if (!testGroup)
    {
        errmsg << "Could not get TestGrp_2_WithRedundancy2 from .uno." << std::endl;
        return;
    }

    utest = testGroup->GetTestGroupExecObj();
    CHECK(utest);
    if (!utest)
    {
        errmsg << "Could not get UTest from test group." << std::endl;
    }

    deviceSetups = utest->GetDeviceSetups();
    CHECK_EQUAL(2, deviceSetups.size());
    for (const auto &deviceSetup : deviceSetups)
    {
        std::string displayName = deviceSetup->GetDisplayName();
        if ((displayName != "TestGrp_2_WithRedundancy2.Block_1.Setup")
            && (displayName != "TestGrp_2_WithRedundancy2.Block_1.Exit")
        ) {
            errmsg << "ERROR: Display name of DeviceSetup object is not as expected." << std::endl;
            errmsg << "Found \"" << displayName << "\"." << std::endl;
            throw runtime_error("Display name of DeviceSetup object is not as expected.");
        }
    }

    testGroup = static_cast<UNO_TestGroup*>(TR_FindSymbol("TestGrp_3_WithRedundancy2", EV_TESTGROUP));
    CHECK(testGroup);
    if (!testGroup)
    {
        errmsg << "Could not get TestGrp_3_WithRedundancy2 from .uno." << std::endl;
        return;
    }

    utest = testGroup->GetTestGroupExecObj();
    CHECK(utest);
    if (!utest)
    {
        errmsg << "Could not get UTest from test group." << std::endl;
    }

    // Special case where the TestBlock has setups defined, but the exec is not a SureTest
    testGroup = static_cast<UNO_TestGroup*>(TR_FindSymbol("NonSureTestWithDeviceSetups", EV_TESTGROUP));
    CHECK_ABORT_FAIL(testGroup);
    utest = testGroup->GetTestGroupExecObj();
    CHECK_ABORT_FAIL(utest);
    deviceSetups = utest->GetDeviceSetups();
    CHECK_EQUAL(0, deviceSetups.size());

    auto flow4 = static_cast<EVO_Flow*>(TR_FindSymbol("FourthFlow", EV_NEW_FLOW));
    CHECK_ABORT_FAIL(flow4);

    EV_CURTP->SetActiveNewFlow(flow4);
    CHECK_EQUAL(0, getNumDriverEntries());
    flow4->Execute();
    CHECK_EQUAL(0, getNumDriverEntries());

    // Reset the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, UTL_DeviceSetup_PinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, UTL_DeviceSetup_PinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, UTL_DeviceSetup_Pattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, UTL_DeviceSetup_ForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, UTL_DeviceSetup_CBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, UTL_DeviceSetup_Delay));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FUNCTION_CALL, UTL_DeviceSetup_FunctionCall));
    clearDriverCache();
}

TEST(ViFaultChecks)
{
    std::cout << "Validating VI fault error messages." << std::endl;

    // Enable logging of Advisory messages for this test, which is what VI fault
    // messages get logged as.
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UNO_DeviceSetup* deviceSetupViFaults
        = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_ViFaults", EV_DEVICE_SETUP));
    // Attempting to execute the DeviceSetup should both fail and generate all
    // advisory messages about VI faults.
    bool successful = deviceSetupViFaults->ExecPrep();
    CHECK(!successful);
    if (successful)
    {
        errmsg << "deviceSetupViFaults->ExecPrep() succeeded and should not have." << std::endl;
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(false);
}

TEST(InsertDeleteRows)
{
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    std::vector<std::vector<Task>> baseDeviceSetup2Blocks = {
        {
            // tag,       enable, task,    pins,   value, comment
            {"Tag_1.SR1", true,   "Delay", "",     "0s",  "Row comment"}, // DeviceSetup_9.SR1
        },
        {
            {"Tag_1.SR1", true,   "Delay", "",     "3s",  ""},            // DeviceSetup_9.SR2
        },
        {
            {"Tag_1.SR3", true,   "Delay", "",     "0s",  ""},            // DeviceSetup_9.SR3
        },
        {
            {"Tag_2",     true,   "Delay", "",     "2s",  ""},            // DeviceSetup_10.Tag_2
        },
    };

    // Override the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, unitTestDeviceSetupPinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, unitTestDeviceSetupPinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, unitTestDeviceSetupPattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, unitTestDeviceSetupForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, unitTestDeviceSetupCBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, unitTestDeviceSetupDelay));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FUNCTION_CALL, unitTestDeviceSetupFunctionCall));
    clearDriverCache();

    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("FifthFlow", EV_NEW_FLOW));
    CHECK(flow);
    if (!flow)
    {
        errmsg << "Could not get FifthFlow from .uno." << std::endl;
        return;
    }
    EV_CURTP->SetActiveNewFlow(flow);
    CHECK_EQUAL(0, getNumDriverEntries());
    bool successful = true;

    flow->Execute();
    CHECK(getNumDriverEntries() == 8);
    if (getNumDriverEntries() != 8)
    {
        errmsg << "Expected 8 driver entries, found " << getNumDriverEntries() << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::PREP, baseDeviceSetup2Blocks);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for UpdatePWT() failed for FifthFlow." << std::endl;
        return;
    }
    CHECK_EQUAL(4, getNumDriverEntries());

    flow->Execute(); // 4 entries from the execute
    CHECK(getNumDriverEntries() == 8);
    if (getNumDriverEntries() != 8)
    {
        errmsg << "Expected 8 driver entries, found " << getNumDriverEntries() << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::EXECUTE, baseDeviceSetup2Blocks);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for Execute() failed for FifthFlow." << std::endl;
        return;
    }
    CHECK_EQUAL(4, getNumDriverEntries());

    auto setup10 = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_10", EV_DEVICE_SETUP));
    CHECK(setup10);
    if (!setup10)
    {
        errmsg << "Could not find DeviceSetup_10." << std::endl;
        return;
    }

    std::cout << "Insert a row and verify correct behavior." << std::endl;
    CHECK(setup10->insertRow(0, "Delay"));
    CHECK(setup10->setCell(0, UNO_DeviceSetupRowField::Value, "1s"));

    std::vector<std::vector<Task>> deviceSetup2BlocksWithInsert = {
        {
            // tag,       enable, task,    pins, value, comment
            {"Tag_0",     true,   "Delay", "",   "1s",  ""},            // DeviceSetup_10.Tag_0
        },
        {
            {"Tag_1.SR1", true,   "Delay", "",   "0s",  "Row comment"}, // DeviceSetup_9.SR1
        },
        {
            {"Tag_1.SR1", true,   "Delay", "",   "3s",  ""},            // DeviceSetup_9.SR2
        },
        {
            {"Tag_1.SR3", true,   "Delay", "",   "0s",  ""},            // DeviceSetup_9.SR3
        },
        {
            {"Tag_2",     true,   "Delay", "",   "2s",  ""},            // DeviceSetup_10.Tag_2
        },
    };
    clearDriverCache();
    flow->Execute();
    CHECK(getNumDriverEntries() == 14); // CLEAR, PREP, then EXECUTE
    if (getNumDriverEntries() != 14)
    {
        errmsg << "Expected 14 driver entries, found " << getNumDriverEntries() << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::CLEAR, baseDeviceSetup2Blocks);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for UpdatePWT() failed for FifthFlow." << std::endl;
        return;
    }

    CHECK_EQUAL(10, getNumDriverEntries());
    if (getNumDriverEntries() != 10)
    {
        errmsg << "Expected 10 driver entries, found " << getNumDriverEntries() << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::PREP, deviceSetup2BlocksWithInsert);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for UpdatePWT() failed for FifthFlow." << std::endl;
        return;
    }

    CHECK_EQUAL(5, getNumDriverEntries());
    if (getNumDriverEntries() != 5)
    {
        errmsg << "Expected 5 driver entries, found " << getNumDriverEntries() << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::EXECUTE, deviceSetup2BlocksWithInsert);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for Execute() failed for FifthFlow." << std::endl;
        return;
    }
    CHECK_EQUAL(0, getNumDriverEntries());

    std::cout << "Delete a row and verify correct behavior." << std::endl;
    CHECK(setup10->deleteRow(2, false));

    std::vector<std::vector<Task>> deviceSetup2BlocksWithDelete = {
        {
            // tag,       enable, task,    pins, value, comment
            {"Tag_0",     true,   "Delay", "",   "1s",  ""},            // DeviceSetup_10.Tag_0
        },
        {
            {"Tag_1.SR1", true,   "Delay", "",   "0s",  "Row comment"}, // DeviceSetup_9.SR1
        },
        {
            {"Tag_1.SR1", true,   "Delay", "",   "3s",  ""},            // DeviceSetup_9.SR2
        },
        {
            {"Tag_1.SR3", true,   "Delay", "",   "0s",  ""},            // DeviceSetup_9.SR3
        },
    };

    flow->Execute();
    CHECK(getNumDriverEntries() == 13); // CLEAR, PREP, then EXECUTE
    if (getNumDriverEntries() != 13)
    {
        errmsg << "Expected 13 driver entries, found " << getNumDriverEntries() << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::CLEAR, deviceSetup2BlocksWithInsert);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for UpdatePWT() failed for FifthFlow." << std::endl;
        return;
    }

    CHECK_EQUAL(8, getNumDriverEntries());
    if (getNumDriverEntries() != 8)
    {
        errmsg << "Expected 8 driver entries, found " << getNumDriverEntries() << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::PREP, deviceSetup2BlocksWithDelete);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for UpdatePWT() failed for FifthFlow." << std::endl;
        return;
    }

    CHECK_EQUAL(4, getNumDriverEntries());
    if (getNumDriverEntries() != 4)
    {
        errmsg << "Expected 4 driver entries, found " << getNumDriverEntries() << std::endl;
        return;
    }
    successful = verifyDriverCalls(UTL_DeviceSetupTaskAction::EXECUTE, deviceSetup2BlocksWithDelete);
    CHECK(successful);
    if (!successful)
    {
        errmsg << "Validation of expected blocks for Execute() failed for FifthFlow." << std::endl;
        return;
    }
    CHECK_EQUAL(0, getNumDriverEntries());

    // Reset the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, UTL_DeviceSetup_PinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, UTL_DeviceSetup_PinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, UTL_DeviceSetup_Pattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, UTL_DeviceSetup_ForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, UTL_DeviceSetup_CBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, UTL_DeviceSetup_Delay));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FUNCTION_CALL, UTL_DeviceSetup_FunctionCall));
    clearDriverCache();

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(false);
}

TEST(InvalidRows)
{
    cout << "Validating that execution of DeviceSetups with missing expected pins and values fails." << std::endl;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    // Override the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, unitTestDeviceSetupPinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, unitTestDeviceSetupPinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, unitTestDeviceSetupPattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, unitTestDeviceSetupForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, unitTestDeviceSetupCBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, unitTestDeviceSetupDelay));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FUNCTION_CALL, unitTestDeviceSetupFunctionCall));
    clearDriverCache();

    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("SixthFlow", EV_NEW_FLOW));
    CHECK(flow);
    if (!flow)
    {
        errmsg << "Could not get SixthFlow from .uno." << std::endl;
        return;
    }
    EV_CURTP->SetActiveNewFlow(flow);
    CHECK_EQUAL(0, getNumDriverEntries());

    flow->Execute();
    CHECK_EQUAL(0, getNumDriverEntries());

    // Reset the default callbacks.
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINLEVELS, UTL_DeviceSetup_PinLevels));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PINMODES, UTL_DeviceSetup_PinModes));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::PATTERN, UTL_DeviceSetup_Pattern));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FORCEV, UTL_DeviceSetup_ForceV));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::CBIT, UTL_DeviceSetup_CBit));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::DELAY, UTL_DeviceSetup_Delay));
    CHECK(DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory::FUNCTION_CALL, UTL_DeviceSetup_FunctionCall));
    clearDriverCache();

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(false);
}

TEST(FunctionCallAction)
{
    std::cout << "Validating proper execution of a FunctionCall within a DeviceSetup." << std::endl;
    // Declared in SureTestSource.cpp.
    double (*getLastFunctionCallReturnValue)(void)
        = (double (*)(void)) dlsym(dlOpenPtr1, "_Z30getLastFunctionCallReturnValuev");
    CHECK(getLastFunctionCallReturnValue != NULL);
    if (getLastFunctionCallReturnValue == NULL) {
        errmsg << "Failed to get getLastFunctionCallReturnValue from ./libSureTestSource.un.so." << std::endl;
        return;
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    auto flow = static_cast<EVO_Flow*>(TR_FindSymbol("SeventhFlow", EV_NEW_FLOW));
    CHECK(flow);
    if (!flow)
    {
        errmsg << "Could not get SeventhFlow from .uno." << std::endl;
        return;
    }
    EV_CURTP->SetActiveNewFlow(flow);

    flow->Execute();
    CHECK_EQUAL(32, getLastFunctionCallReturnValue());

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(false);
}

TEST(BadFunctionCall)
{
    auto setup = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("pwr_up_levels_with_bad_function_call", EV_DEVICE_SETUP));
    CHECK(setup);
    CHECK(!setup->Execute());
}

namespace fs = boost::filesystem;
using namespace std;
class Simulator
{
    public:
    Simulator()
    {
        try
        {
            string archName = LTXC::Cosmos::FileUtil::getArchName();

            fs::path mksim_path   = fs::path("/vobs/release") / string(archName) / "/bin/mksim";
            string    mksimCommand = mksim_path.native();

            FILE* pipe = popen(mksimCommand.c_str(), "r");
            if (!pipe)
                throw runtime_error("popen failed");

            // Read all its output
            string result;
            char   buffer[1024];

            while (!feof(pipe))
            {
                if (fgets(buffer, sizeof(buffer), pipe))
                    result += buffer;
            }

            // Note: do not call pclose. That will wait for mksim to exit and it doesn't
            // strip whitespace (result will have a carriage return that we don't want)
            result.erase(remove_if(result.begin(), result.end(),
                                [](unsigned char c) { return std::isspace(c); }),
                        result.end());

            size_t lastSlash = result.rfind("/");
            if (lastSlash == string::npos)
                throw runtime_error("mksim output unexpected: " + result);
            simulatorName = result.substr(lastSlash + 1);
            cout << "Created simulator " << simulatorName << endl;

            // mksim doesn't create link
            string lnCmd = "ln -s /tmp/ltxc_sims/" + simulatorName + " /opt/ltx/testers/" + simulatorName;
            system(lnCmd.c_str());

            // nor does it create dir needed by ExecObjectProcessor overlay to avoid errors...We aren't starting a full
            // tester session so having to hack around stuff
            fs::path newdir("/tmp/ltxc_sims");
            newdir /= simulatorName + "/user_data";
            fs::create_directory(newdir);
        }
        catch (exception& e)
        {
            cerr << __FUNCTION__ << " " << e.what() << endl;
        }
    }
    ~Simulator() 
    {
        // link isn't getting removed by process exit (but sim dir is...)
        string rmlnCmd = "rm -f /opt/ltx/testers/" + simulatorName;
        system(rmlnCmd.c_str());
    }
    
    string simulatorName;

};

TEST(Overlay)
{
    // overlay DeviceSetups with ignoreDupe
    std::string args = "-ignoreDupeError -o DeviceSetupsOnly.uno";
    // This is a global that modifies some error checking during program load
    extern int ev_i_am_object_mgr;
    ev_i_am_object_mgr = 1;
    // need a sim directory for ExecObjectProcessor to write stuff
    {
        Simulator whatever;
        setenv("LTX_TESTER", whatever.simulatorName.c_str(), 1);
        // Invoke object processor to overlay
        CHECK_EQUAL(0, ExecObjectProcessor(args.c_str()));
    }
    unsetenv("LTX_TESTER");
}

static std::queue<UTL::PinML>         lastPinLevelsPinMLs;
static std::queue<UTL_DeviceSetupStruct> lastPinLevelsDeviceSetupStructs;
static bool                           pinLevelsHasBeenCalled = false;
bool                                  unitTestDeviceSetupPinLevels(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    if (pinLevelsHasBeenCalled == false)
    {
        lastPinLevelsPinMLs          = std::queue<UTL::PinML>();
        lastPinLevelsDeviceSetupStructs = std::queue<UTL_DeviceSetupStruct>();
        pinLevelsHasBeenCalled       = true;
    }

    lastPinLevelsPinMLs.push(pinML);
    lastPinLevelsDeviceSetupStructs.push(deviceSetupStruct);

    return true;
}

static std::queue<UTL::PinML>         lastPinModesPinMLs;
static std::queue<UTL_DeviceSetupStruct> lastPinModesDeviceSetupStructs;
static bool                           pinModesHasBeenCalled = false;
bool                                  unitTestDeviceSetupPinModes(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    if (pinModesHasBeenCalled == false)
    {
        lastPinModesPinMLs          = std::queue<UTL::PinML>();
        lastPinModesDeviceSetupStructs = std::queue<UTL_DeviceSetupStruct>();
        pinModesHasBeenCalled       = true;
    }

    lastPinModesPinMLs.push(pinML);
    lastPinModesDeviceSetupStructs.push(deviceSetupStruct);

    return true;
}

static std::queue<UTL::PinML>         lastPatternPinMLs;
static std::queue<UTL_DeviceSetupStruct> lastPatternDeviceSetupStructs;
static bool                           patternHasBeenCalled = false;
bool                                  unitTestDeviceSetupPattern(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    if (patternHasBeenCalled == false)
    {
        lastPatternPinMLs          = std::queue<UTL::PinML>();
        lastPatternDeviceSetupStructs = std::queue<UTL_DeviceSetupStruct>();
        patternHasBeenCalled       = true;
    }

    lastPatternPinMLs.push(pinML);
    lastPatternDeviceSetupStructs.push(deviceSetupStruct);

    return true;
}

static std::queue<UTL::PinML>         lastForceVPinMLs;
static std::queue<UTL_DeviceSetupStruct> lastForceVDeviceSetupStructs;
static bool                           forceVHasBeenCalled = false;
bool                                  unitTestDeviceSetupForceV(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    if (forceVHasBeenCalled == false)
    {
        lastForceVPinMLs          = std::queue<UTL::PinML>();
        lastForceVDeviceSetupStructs = std::queue<UTL_DeviceSetupStruct>();
        forceVHasBeenCalled       = true;
    }

    lastForceVPinMLs.push(pinML);
    lastForceVDeviceSetupStructs.push(deviceSetupStruct);

    return true;
}

static std::queue<UTL::PinML>         lastForceIPinMLs;
static std::queue<UTL_DeviceSetupStruct> lastForceIDeviceSetupStructs;
static bool                           forceIHasBeenCalled = false;
bool                                  unitTestDeviceSetupForceI(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    if (forceIHasBeenCalled == false)
    {
        lastForceIPinMLs          = std::queue<UTL::PinML>();
        lastForceIDeviceSetupStructs = std::queue<UTL_DeviceSetupStruct>();
        forceIHasBeenCalled       = true;
    }

    lastForceIPinMLs.push(pinML);
    lastForceIDeviceSetupStructs.push(deviceSetupStruct);

    return true;
}

static std::queue<UTL::PinML>         lastCBitPinMLs;
static std::queue<UTL_DeviceSetupStruct> lastCBitDeviceSetupStructs;
static bool                           cBitHasBeenCalled = false;
bool                                  unitTestDeviceSetupCBit(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    if (cBitHasBeenCalled == false)
    {
        lastCBitPinMLs          = std::queue<UTL::PinML>();
        lastCBitDeviceSetupStructs = std::queue<UTL_DeviceSetupStruct>();
        cBitHasBeenCalled       = true;
    }

    lastCBitPinMLs.push(pinML);
    lastCBitDeviceSetupStructs.push(deviceSetupStruct);

    return true;
}

static std::queue<UTL::PinML>         lastDelayPinMLs;
static std::queue<UTL_DeviceSetupStruct> lastDelayDeviceSetupStructs;
static bool                           delayHasBeenCalled = false;
bool                                  unitTestDeviceSetupDelay(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    if (delayHasBeenCalled == false)
    {
        lastDelayPinMLs          = std::queue<UTL::PinML>();
        lastDelayDeviceSetupStructs = std::queue<UTL_DeviceSetupStruct>();
        delayHasBeenCalled       = true;
    }

    lastDelayPinMLs.push(pinML);
    lastDelayDeviceSetupStructs.push(deviceSetupStruct);

    return true;
}

UTL::PinML getLastPinLevelsPinML()
{
    UTL::PinML returnValue = UTL::UTL_VOID;

    if ((pinLevelsHasBeenCalled) && (lastPinLevelsPinMLs.size() > 0))
    {
        returnValue = lastPinLevelsPinMLs.front();
        lastPinLevelsPinMLs.pop();
    }

    return returnValue;
}

UTL_DeviceSetupStruct getLastPinLevelsSetupStruct()
{
    UTL_DeviceSetupStruct returnValue = UTL_DeviceSetupStruct();

    if ((pinLevelsHasBeenCalled) && (lastPinLevelsDeviceSetupStructs.size() > 0))
    {
        returnValue = lastPinLevelsDeviceSetupStructs.front();
        lastPinLevelsDeviceSetupStructs.pop();
    }
    else
    {
        // Set to empty.
        returnValue.UniqueID               = 0;
        returnValue.Action                 = UTL_DeviceSetupTaskAction::DUMP;
        returnValue.GlobalTransactionCount = 0;
    }

    return returnValue;
}

size_t getNumPinLevelsEntries()
{
    size_t lastPinLevelsPinMLsSize = lastPinLevelsPinMLs.size();
    if (lastPinLevelsPinMLsSize != lastPinLevelsDeviceSetupStructs.size())
    {
        throw runtime_error(
            "lastPinLevelsPinMLs.size() != lastPinLevelsDeviceSetupStructs.size()");
    }

    return lastPinLevelsPinMLsSize;
}

UTL::PinML getLastPinModesPinML()
{
    UTL::PinML returnValue = UTL::UTL_VOID;

    if ((pinModesHasBeenCalled) && (lastPinModesPinMLs.size() > 0))
    {
        returnValue = lastPinModesPinMLs.front();
        lastPinModesPinMLs.pop();
    }

    return returnValue;
}

UTL_DeviceSetupStruct getLastPinModesSetupStruct()
{
    UTL_DeviceSetupStruct returnValue = UTL_DeviceSetupStruct();

    if ((pinModesHasBeenCalled) && (lastPinModesDeviceSetupStructs.size() > 0))
    {
        returnValue = lastPinModesDeviceSetupStructs.front();
        lastPinModesDeviceSetupStructs.pop();
    }
    else
    {
        // Set to empty.
        returnValue.UniqueID               = 0;
        returnValue.Action                 = UTL_DeviceSetupTaskAction::DUMP;
        returnValue.GlobalTransactionCount = 0;
    }

    return returnValue;
}

size_t getNumPinModesEntries()
{
    size_t lastPinModesPinMLsSize = lastPinModesPinMLs.size();
    if (lastPinModesPinMLsSize != lastPinModesDeviceSetupStructs.size())
    {
        throw runtime_error(
            "lastPinModesPinMLs.size() != lastPinModesDeviceSetupStructs.size()");
    }

    return lastPinModesPinMLsSize;
}

UTL::PinML getLastPatternPinML()
{
    UTL::PinML returnValue = UTL::UTL_VOID;

    if ((patternHasBeenCalled) && (lastPatternPinMLs.size() > 0))
    {
        returnValue = lastPatternPinMLs.front();
        lastPatternPinMLs.pop();
    }

    return returnValue;
}

UTL_DeviceSetupStruct getLastPatternSetupStruct()
{
    UTL_DeviceSetupStruct returnValue = UTL_DeviceSetupStruct();

    if ((patternHasBeenCalled) && (lastPatternDeviceSetupStructs.size() > 0))
    {
        returnValue = lastPatternDeviceSetupStructs.front();
        lastPatternDeviceSetupStructs.pop();
    }
    else
    {
        // Set to empty.
        returnValue.UniqueID               = 0;
        returnValue.Action                 = UTL_DeviceSetupTaskAction::DUMP;
        returnValue.GlobalTransactionCount = 0;
    }

    return returnValue;
}

size_t getNumPatternEntries()
{
    size_t lastPatternPinMLsSize = lastPatternPinMLs.size();
    if (lastPatternPinMLsSize != lastPatternDeviceSetupStructs.size())
    {
        throw runtime_error(
            "lastPatternPinMLs.size() != lastPatternDeviceSetupStructs.size()");
    }

    return lastPatternPinMLsSize;
}

UTL::PinML getLastForceVPinML()
{
    UTL::PinML returnValue = UTL::UTL_VOID;

    if ((forceVHasBeenCalled) && (lastForceVPinMLs.size()))
    {
        returnValue = lastForceVPinMLs.front();
        lastForceVPinMLs.pop();
    }

    return returnValue;
}

UTL_DeviceSetupStruct getLastForceVSetupStruct()
{
    UTL_DeviceSetupStruct returnValue = UTL_DeviceSetupStruct();

    if ((forceVHasBeenCalled) && (lastForceVDeviceSetupStructs.size() > 0))
    {
        returnValue = lastForceVDeviceSetupStructs.front();
        lastForceVDeviceSetupStructs.pop();
    }
    else
    {
        // Set to empty.
        returnValue.UniqueID               = 0;
        returnValue.Action                 = UTL_DeviceSetupTaskAction::DUMP;
        returnValue.GlobalTransactionCount = 0;
    }

    return returnValue;
}

size_t getNumForceVEntries()
{
    size_t lastForceVPinMLsSize = lastForceVPinMLs.size();
    if (lastForceVPinMLsSize != lastForceVDeviceSetupStructs.size())
    {
        throw runtime_error(
            "lastForceVPinMLs.size() != lastForceVDeviceSetupStructs.size()");
    }

    return lastForceVPinMLsSize;
}

UTL::PinML getLastForceIPinML()
{
    UTL::PinML returnValue = UTL::UTL_VOID;

    if ((forceIHasBeenCalled) && (lastForceIPinMLs.size() > 0))
    {
        returnValue = lastForceIPinMLs.front();
        lastForceIPinMLs.pop();
    }

    return returnValue;
}

UTL_DeviceSetupStruct getLastForceISetupStruct()
{
    UTL_DeviceSetupStruct returnValue = UTL_DeviceSetupStruct();

    if ((forceIHasBeenCalled) && (lastForceIDeviceSetupStructs.size() > 0))
    {
        returnValue = lastForceIDeviceSetupStructs.front();
        lastForceIDeviceSetupStructs.pop();
    }
    else
    {
        // Set to empty.
        returnValue.UniqueID               = 0;
        returnValue.Action                 = UTL_DeviceSetupTaskAction::DUMP;
        returnValue.GlobalTransactionCount = 0;
    }

    return returnValue;
}

size_t getNumForceIEntries()
{
    size_t lastForceIPinMLsSize = lastForceIPinMLs.size();
    if (lastForceIPinMLsSize != lastForceIDeviceSetupStructs.size())
    {
        throw runtime_error(
            "lastForceIPinMLs.size() != lastForceIDeviceSetupStructs.size()");
    }

    return lastForceIPinMLsSize;
}

UTL::PinML getLastCBitPinML()
{
    UTL::PinML returnValue = UTL::UTL_VOID;

    if ((cBitHasBeenCalled) && (lastCBitPinMLs.size() > 0))
    {
        returnValue = lastCBitPinMLs.front();
        lastCBitPinMLs.pop();
    }

    return returnValue;
}

UTL_DeviceSetupStruct getLastCBitSetupStruct()
{
    UTL_DeviceSetupStruct returnValue = UTL_DeviceSetupStruct();

    if ((cBitHasBeenCalled) && (lastCBitDeviceSetupStructs.size() > 0))
    {
        returnValue = lastCBitDeviceSetupStructs.front();
        lastCBitDeviceSetupStructs.pop();
    }
    else
    {
        // Set to empty.
        returnValue.UniqueID               = 0;
        returnValue.Action                 = UTL_DeviceSetupTaskAction::DUMP;
        returnValue.GlobalTransactionCount = 0;
    }

    return returnValue;
}

size_t getNumCBitEntries()
{
    size_t lastCBitPinMLsSize = lastCBitPinMLs.size();
    if (lastCBitPinMLsSize != lastCBitDeviceSetupStructs.size())
    {
        throw runtime_error(
            "lastCBitPinMLs.size() != lastCBitDeviceSetupStructs.size()");
    }

    return lastCBitPinMLsSize;
}

UTL::PinML getLastDelayPinML()
{
    UTL::PinML returnValue = UTL::UTL_VOID;

    if ((delayHasBeenCalled) && (lastDelayPinMLs.size() > 0))
    {
        returnValue = lastDelayPinMLs.front();
        lastDelayPinMLs.pop();
    }

    return returnValue;
}

UTL_DeviceSetupStruct getLastDelaySetupStruct()
{
    UTL_DeviceSetupStruct returnValue = UTL_DeviceSetupStruct();

    if ((delayHasBeenCalled) && (lastDelayDeviceSetupStructs.size() > 0))
    {
        returnValue = lastDelayDeviceSetupStructs.front();
        lastDelayDeviceSetupStructs.pop();
    }
    else
    {
        // Set to empty.
        returnValue.UniqueID               = 0;
        returnValue.Action                 = UTL_DeviceSetupTaskAction::DUMP;
        returnValue.GlobalTransactionCount = 0;
    }

    return returnValue;
}

size_t getNumDelayEntries()
{
    size_t lastDelayPinMLsSize = lastDelayPinMLs.size();
    if (lastDelayPinMLsSize != lastDelayDeviceSetupStructs.size())
    {
        throw runtime_error(
            "lastDelayPinMLs.size() != lastDelayDeviceSetupStructs.size()");
    }

    return lastDelayPinMLsSize;
}

static std::queue<UTL::PinML>            lastFunctionCallPinMLs;
static std::queue<UTL_DeviceSetupStruct> lastFunctionCallDeviceSetupStructs;
static bool                              functionCallHasBeenCalled = false;
bool unitTestDeviceSetupFunctionCall(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    if (functionCallHasBeenCalled == false)
    {
        lastFunctionCallPinMLs          = std::queue<UTL::PinML>();
        lastFunctionCallDeviceSetupStructs = std::queue<UTL_DeviceSetupStruct>();
        functionCallHasBeenCalled       = true;
    }

    lastFunctionCallPinMLs.push(pinML);
    lastFunctionCallDeviceSetupStructs.push(deviceSetupStruct);

    return true;
}

UTL::PinML getLastFunctionCallPinML()
{
    UTL::PinML returnValue = UTL::UTL_VOID;

    if ((functionCallHasBeenCalled) && (lastFunctionCallPinMLs.size() > 0))
    {
        returnValue = lastFunctionCallPinMLs.front();
        lastFunctionCallPinMLs.pop();
    }

    return returnValue;
}

UTL_DeviceSetupStruct getLastFunctionCallSetupStruct()
{
    UTL_DeviceSetupStruct returnValue = UTL_DeviceSetupStruct();

    if ((functionCallHasBeenCalled) && (lastFunctionCallDeviceSetupStructs.size() > 0))
    {
        returnValue = lastFunctionCallDeviceSetupStructs.front();
        lastFunctionCallDeviceSetupStructs.pop();
    }
    else
    {
        // Set to empty.
        returnValue.UniqueID               = 0;
        returnValue.Action                 = UTL_DeviceSetupTaskAction::DUMP;
        returnValue.GlobalTransactionCount = 0;
    }

    return returnValue;
}

size_t getNumFunctionCallEntries()
{
    size_t lastFunctionCallPinMLsSize = lastFunctionCallPinMLs.size();
    if (lastFunctionCallPinMLsSize != lastFunctionCallDeviceSetupStructs.size())
    {
        throw runtime_error(
            "lastFunctionCallPinMLs.size() != lastFunctionCallDeviceSetupStructs.size()");
    }

    return lastFunctionCallPinMLsSize;
}

static std::queue<UTL::PinML>            lastConnectPinMLs;
static std::queue<UTL_DeviceSetupStruct> lastConnectDeviceSetupStructs;
static bool                              connectHasBeenCalled = false;
bool unitTestDeviceSetupConnect(const UTL::PinML& pinML, const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    if (connectHasBeenCalled == false)
    {
        lastConnectPinMLs             = std::queue<UTL::PinML>();
        lastConnectDeviceSetupStructs = std::queue<UTL_DeviceSetupStruct>();
        connectHasBeenCalled          = true;
    }

    lastConnectPinMLs.push(pinML);
    lastConnectDeviceSetupStructs.push(deviceSetupStruct);

    return true;
}

UTL::PinML getLastConnectPinML()
{
    UTL::PinML returnValue = UTL::UTL_VOID;

    if ((connectHasBeenCalled) && (lastConnectPinMLs.size() > 0))
    {
        returnValue = lastConnectPinMLs.front();
        lastConnectPinMLs.pop();
    }

    return returnValue;
}

UTL_DeviceSetupStruct getLastConnectSetupStruct()
{
    UTL_DeviceSetupStruct returnValue = UTL_DeviceSetupStruct();

    if ((connectHasBeenCalled) && (lastConnectDeviceSetupStructs.size() > 0))
    {
        returnValue = lastConnectDeviceSetupStructs.front();
        lastConnectDeviceSetupStructs.pop();
    }
    else
    {
        // Set to empty.
        returnValue.UniqueID               = 0;
        returnValue.Action                 = UTL_DeviceSetupTaskAction::DUMP;
        returnValue.GlobalTransactionCount = 0;
    }

    return returnValue;
}

size_t getNumConnectEntries()
{
    size_t lastConnectPinMLsSize = lastConnectPinMLs.size();
    if (lastConnectPinMLsSize != lastConnectDeviceSetupStructs.size())
    {
        throw runtime_error(
            "lastConnectPinMLs.size() != lastConnectDeviceSetupStructs.size()");
    }

    return lastConnectPinMLsSize;
}

template <class T>
void clearQueue(std::queue<T>& q)
{
    std::queue<T> empty;
    std::swap(q, empty);
}

size_t getNumDriverEntries()
{
    return getNumPinLevelsEntries() + getNumPinModesEntries()
           + getNumPatternEntries() + getNumForceVEntries()
           + getNumForceIEntries() + getNumCBitEntries() + getNumDelayEntries()
           + getNumFunctionCallEntries() + getNumConnectEntries();
}

void clearDriverCache()
{
    clearQueue(lastPinLevelsPinMLs);
    clearQueue(lastPinLevelsDeviceSetupStructs);
    pinLevelsHasBeenCalled = false;
    clearQueue(lastPinModesPinMLs);
    clearQueue(lastPinModesDeviceSetupStructs);
    pinModesHasBeenCalled = false;
    clearQueue(lastPatternPinMLs);
    clearQueue(lastPatternDeviceSetupStructs);
    patternHasBeenCalled = false;
    clearQueue(lastForceVPinMLs);
    clearQueue(lastForceVDeviceSetupStructs);
    forceVHasBeenCalled = false;
    clearQueue(lastForceIPinMLs);
    clearQueue(lastForceIDeviceSetupStructs);
    forceIHasBeenCalled = false;
    clearQueue(lastCBitPinMLs);
    clearQueue(lastCBitDeviceSetupStructs);
    cBitHasBeenCalled = false;
    clearQueue(lastDelayPinMLs);
    clearQueue(lastDelayDeviceSetupStructs);
    delayHasBeenCalled = false;
    clearQueue(lastFunctionCallPinMLs);
    clearQueue(lastFunctionCallDeviceSetupStructs);
    functionCallHasBeenCalled = false;
    clearQueue(lastConnectPinMLs);
    clearQueue(lastConnectDeviceSetupStructs);
    connectHasBeenCalled = false;
}

bool preSetup()
{
    // UTOverrideDriverLoad();
    setenv("UT_BYPASS_DESTROY", "1", 1);

    const char *sourceFile = "./libSureTestSource.un.so";

    bool dlstat = true;

    if (access(sourceFile, F_OK) == 0) {
        dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
        if (dlOpenPtr1 == NULL) {
            std::cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
                << dlerror() << std::endl;
            dlstat = false;
        }
    }
    else {
        std::cout << "FAILED: access(sourceFile, F_OK)" << std::endl;
        dlstat = false;
    }

    return dlstat;
}

bool findDeviceSetup()
{
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    setup = static_cast<UNO_DeviceSetup*>(TR_FindSymbol("DeviceSetup_1", EV_DEVICE_SETUP));
    if (!setup)
        std::cout << "Cannot find 'DeviceSetup_1'" << std::endl;
    return (setup != 0);
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("DeviceSetup.uno", preSetup, findDeviceSetup);
