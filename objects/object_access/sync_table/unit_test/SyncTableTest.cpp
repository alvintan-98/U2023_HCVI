////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  SyncTableTest.cpp
// Created: Thursday December 10, 2009
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2009/12/10       Initial implementation, shunter_UTL_127475
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <RunTimeData.hxx>

#ifndef EVO_SYNCREFERENCE_HXX
#endif

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

// TESTINT IMPLEMENTATION ******************************************************
TEST(SyncTable)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("MyAdaptor", EV_LOADBOARD);
    CHECK(lb != NULL);
    EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);

    unsigned int i1,i2;
    PinML Ovi("Ovi"), dig1("dig1"),MyPins("MyPins");
    {
        SyncTable t1("MySyncTable1");
        CHECK_EQUAL("MySyncTable1",t1.GetName());
        CHECK_EQUAL(2,t1.GetNumberOfRows());
        SyncTableRowInfo row;
        row = t1.GetRowInfo(0);
        CHECK_EQUAL("MySyncRef1_1", row.SyncRefName);
        CHECK_EQUAL(SYNC_REF_PATTERN, row.Type);
        CHECK_EQUAL(UTL_VOID, row.SourcePin);
        CHECK_EQUAL(Ovi, row.DestinationPins);
        CHECK_EQUAL(false, row.GlobalFlag);
        CHECK_EQUAL(' ', row.GroupId);
        row = t1.GetRowInfo(1);
        CHECK_EQUAL("MySyncRef1_2", row.SyncRefName);
        CHECK_EQUAL(SYNC_REF_NO_CONNECT, row.Type);
        CHECK_EQUAL(UTL_VOID, row.SourcePin);
        CHECK_EQUAL(UTL_VOID, row.DestinationPins);
        CHECK_EQUAL(false, row.GlobalFlag);
        CHECK_EQUAL(' ', row.GroupId);
        i1 = t1.GetIdentifier();
    }
    {
        SyncTable t1("MySyncTable2");
        CHECK_EQUAL("MySyncTable2",t1.GetName());
        CHECK_EQUAL(3,t1.GetNumberOfRows());
        SyncTableRowInfo row;
        row = t1.GetRowInfo(0);
        CHECK_EQUAL("MySyncRef2_1", row.SyncRefName);
        CHECK_EQUAL(SYNC_REF_PIN, row.Type);
        CHECK_EQUAL(Ovi, row.SourcePin);
        CHECK_EQUAL(MyPins, row.DestinationPins);
        CHECK_EQUAL(true, row.GlobalFlag);
        CHECK_EQUAL('A', row.GroupId);

        row = t1.GetRowInfo(1);
        CHECK_EQUAL("MySyncRef2_2", row.SyncRefName);
        CHECK_EQUAL(SYNC_REF_PATTERN, row.Type);
        CHECK_EQUAL(MyPins, row.SourcePin);
        CHECK_EQUAL(PinML(UTL_VOID), row.DestinationPins);
        CHECK_EQUAL(false, row.GlobalFlag);
        CHECK_EQUAL('B', row.GroupId);

        row = t1.GetRowInfo(2);
        CHECK_EQUAL("MySyncRef2_3", row.SyncRefName);
        CHECK_EQUAL(SYNC_REF_NO_CONNECT, row.Type);
        CHECK_EQUAL(MyPins, row.SourcePin);
        CHECK_EQUAL(dig1, row.DestinationPins);
        CHECK_EQUAL(true, row.GlobalFlag);
        CHECK_EQUAL('C', row.GroupId);
        i2 = t1.GetIdentifier();
    }
    CHECK(i1 != i2);
    CHECK_EQUAL(i2,i1+1);
        
}

TEST(GetActiveSyncTable)
{
    SyncTable t1("MySyncTable1");
    CHECK_EQUAL(UTL_VOID,RunTime.GetActiveSyncTable());
    EVO_SyncReference * ref = dynamic_cast<EVO_SyncReference*>(TR_FindSymbol((const char *)"MySyncTable1"));
    if (ref)
    {
        ev_RunTime.RegisterSyncRef(ref);
        CHECK_EQUAL(t1,RunTime.GetActiveSyncTable());
        ev_RunTime.UnregisterSyncRef(ref);
    }
    else
    {
        CHECK(false);
    }
    CHECK_EQUAL(UTL_VOID,RunTime.GetActiveSyncTable());
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL("SyncTable.uno");

