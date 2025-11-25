////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <unistd.h>
#include "unit_test/LtxSutMacros.h"
#include "Device.hxx"
#include "object_load.hxx"
#include "TestProg.hxx"
#include "PinSupport.h"

namespace {
  Loadboard *lbd = 0;
}

TEST(Loadboard1)
{
    CHECK(SetActiveAdapterboard("Loadboard1")); // Resolve and load and validate
}

TEST(MissingSiteLoadboard)
{
    CHECK(SetActiveAdapterboard("LoadboardHasMissingSite")); // Resolve and load and validate
}

TEST(NullPinsLoadboard)
{
    CHECK(SetActiveAdapterboard("LoadboardHasNullPins")); // Resolve and load and validate
}

TEST(AllNullLoadboard)
{
    CHECK(SetActiveAdapterboard("LoadboardHasAllNullPins")); // Resolve and load and validate
}

extern int tr_sw_test_program;
//
// Stress test loadboard changes.
TEST(LoadboardChangesTest)
{
    tr_sw_test_program = 0;
    CHECK(SetActiveAdapterboard("Loadboard1_4Sites_2Load")); // loadboard with 4 sites, but only 2 of them load
    CHECK(SetActiveAdapterboard("Loadboard1_4Sites"));       // loadboard with 4 sites, all load
    CHECK(SetActiveAdapterboard("Loadboard1_2Sites"));              // loadboard with 2 sites
    CHECK(SetActiveAdapterboard("NullLoadboard_4Sites"));    // loadboard with 4 sites of null pins, all load
    CHECK(SetActiveAdapterboard("Loadboard1_P1DPS"));        // Same as loadboard1, but we changed P1 hardware type and pin type
    tr_sw_test_program = 1;

}

//-----------------------------------------------------------------------------
TEST(Save)
{
    // remove the previous file
    unlink("save.uno");

    // save to a file
    ObjectProcess::StandAloneSaving("save.uno", lbd);

    // compare the saved file ignoring the first line
//    CHECK(system("diff -I Unison: Connection.uno save.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(SlotAndChannel)
{
    lbd = static_cast<Loadboard *>(TR_FindSymbol("Loadboard1", EV_LOADBOARD));
    CHECK_ABORT_FAIL (lbd);

  PackagePin *pkgPin = lbd->GetPin(0); CHECK(pkgPin);

  int slot, channel;
  pkgPin->GetSlotAndChannel(slot, channel, 1);
  CHECK_EQUAL(2,  slot);
  CHECK_EQUAL(0,  channel);

  pkgPin->GetSlotAndChannel(slot, channel, 2);
  CHECK_EQUAL(2,  slot);
  CHECK_EQUAL(32, channel);

  pkgPin->GetSlotAndChannel(slot, channel, 3); // invalid site
  CHECK_EQUAL(UTL_INVALID_BOARD_SLOT, slot);
  CHECK_EQUAL(NO_TESTER_CHANNEL,      channel);
}

//-----------------------------------------------------------------------------
TEST(InstrumentName)
{
    lbd = static_cast<Loadboard *>(TR_FindSymbol("Loadboard1", EV_LOADBOARD));
    CHECK_ABORT_FAIL (lbd);

    PackagePin *pkgPin = lbd->GetPin(0);           CHECK(pkgPin);
    Connection *conn   = pkgPin->GetConnection(0); CHECK(conn);

    CHECK_EQUAL("DPIN96",     conn->GetInstrumentNames());

    CHECK      (conn->SetInstrumentNames("DPIN96, OVI"));
    CHECK_EQUAL("DPIN96,OVI", conn->GetInstrumentNames());
    CHECK_EQUAL("DPIN96",     conn->GetInstrumentNames(true));
    CHECK_EQUAL(2,            conn->GetNumInstruments());
    CHECK_EQUAL("DPIN96",     conn->GetInstrumentName(0));
    CHECK_EQUAL("OVI",        conn->GetInstrumentName(1));
    CHECK      (conn->GetInstrumentType(0) != UTL_INVALID_RESOURCE_TYPE);
    CHECK      (conn->GetInstrumentType(1) == UTL_INVALID_RESOURCE_TYPE);

    // check a new instrument is added
    pkgPin = lbd->GetPin(2);                      CHECK(pkgPin);
    Connection *conn2 = pkgPin->GetConnection(0); CHECK(conn2);
    string originalResource = conn2->GetTCStr(1);
    CHECK      (conn2->PutTC("Slot3.VI_3", 1, lbd));
    CHECK_EQUAL("DPS16,VIS16", conn2->GetInstrumentNames());
    CHECK_EQUAL("Slot3.VI_3",  conn2->GetTCStr());
    CHECK      (conn2->PutTC(originalResource.c_str(), 1, lbd)); // restore original resource
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
    cout << "Negative tests" << endl;
    UTL_RESOURCE_MANAGER *rsrcMgr = UTL_RESOURCE_MANAGER::instance();

    // Loadboard_TRIL.cxx
    // Max instrument site violation -
    lbd = static_cast<Loadboard *>(TR_FindSymbol("LoadboardViolatesMaxSite", EV_LOADBOARD));
    CHECK_ABORT_FAIL (lbd);
    EV_CURTP->SetChangeFlags(EVG_LB_NEEDS_RESOLVE);
    CHECK(lbd->Execute());           // to ResolveAndLoad

    // Missing resources for a site
    lbd = static_cast<Loadboard *>(TR_FindSymbol("LoadboardHasMissingResources", EV_LOADBOARD));
    CHECK_ABORT_FAIL (lbd);
    EV_CURTP->SetChangeFlags(EVG_LB_NEEDS_RESOLVE);
    CHECK(lbd->Execute());           // to ResolveAndLoad

    // No Pin type LoadboardHasMissingPinType
    lbd = static_cast<Loadboard *>(TR_FindSymbol("LoadboardHasMissingPinType", EV_LOADBOARD));
    CHECK_ABORT_FAIL (lbd);
    EV_CURTP->SetChangeFlags(EVG_LB_NEEDS_RESOLVE);
    CHECK(!lbd->Execute());           // to ResolveAndLoad

    // PAR - this error has been temporarily removed, See SPR162359
    // Incorrect resource type
    //    lbd = static_cast<Loadboard *>(TR_FindSymbol("LoadboardHasIncorrectResourceType", EV_LOADBOARD));
    //    CHECK_ABORT_FAIL (lbd);
    //    EV_CURTP->SetChangeFlags(EVG_LB_NEEDS_RESOLVE);
    //    CHECK(!lbd->Execute());           // to ResolveAndLoad

    lbd = static_cast<Loadboard *>(TR_FindSymbol("Loadboard1", EV_LOADBOARD));
    CHECK_ABORT_FAIL (lbd);
    EV_CURTP->SetChangeFlags(EVG_LB_NEEDS_RESOLVE);
    CHECK(lbd->Execute());           // to ResolveAndLoad

    // PutPin assigned twice
    PackagePin *lp = lbd -> AllocPin ();
    lp->PutPin("P0");

    // PutPinType with no pin name assignment
    lp = lbd->AllocPin ();
    // SPR(193225) Not sure why we're stopping here ? they can enter a name later.
    // Pins are ignored if they don't have a name, and we may still be in the
    // process of setting up the pin package. Other cells don't care
    // whether the pin name is set yet.
    // You can get into the same state if you set the pin name, then the type, then set the pin name to "".
    lp->PutPinType ("digPin");

    // Connection::PutTC - @syntax without SyncToConfig set
    Connection* conn = lbd->GetPin(1)->GetConnection();
    conn->PutTC("@Slot0.DP_0", 1, lbd);

    // Connection::PutTC - unknown resource
    conn->PutTC("Slot12.DP_0", 1, lbd);

    // Connection::PutTC - resource already in use
//  conn->PutTC("Slot2.DP_32", 1, lbd); // This produces a yes/no dialog which plays havoc with unit testing

    // Connection::PutTC - resource incompatible with instruments
    conn->PutTC("Slot4.VI_3", 1, lbd);

    // Connection::CompatibleInstruments - empty namelist
    conn->SetInstrumentNames("", true);

    // Connection::CompatibleInstruments - incompatible instruments
    conn->SetInstrumentNames("DPS16, DPIN96", true);

    // Connection::CompatibleInstruments - instrument incompatible with existing resource
    conn->SetInstrumentNames("DPS16", true);

    // Connection::ValidateInstrument - no valid instruments
    int rsrc = rsrcMgr->GetResource("Slot4.VI_3");
    conn->ValidateInstrument (rsrc, "Slot4.VI_3", lbd);

    // TsCh::ValidateTCInput - @syntax without syncToConfig
    TsCh* tsCh = conn->GetTsCh(UTL::SITE_1);
    tsCh->PutTC("@Slot0.DP_0");
    tsCh->ValidateTCInput(conn, lbd, "P1", UTL::SITE_1, true);

    // TsCh::ValidateTCInput - unavailable resource
    tsCh->PutTC("Slot12.DP_0");
    tsCh->ValidateTCInput(conn, lbd, "P1", UTL::SITE_1, true);

    // TsCh::ValidateTCInput - invalid resource
    tsCh->PutTC("Slot2.DP_132");
    tsCh->ValidateTCInput(conn, lbd, "P1", UTL::SITE_1, true);
}


//-----------------------------------------------------------------------------
TEST(DirectionWarning)
{
  // create a file to generate the advisory
  const char *filename = "direction.uno";
  ofstream file(filename, ios::trunc);
  file << "Unison:SyntaxRevision7.000000;" << endl
       << "__PinType digital {" << endl
       << "   __Type = DigitalPin;" << endl
       << "   __Direction = Input; }" << endl;
  file.close();
  
  // Advisory: Direction has been deprecated from the digital PinType
  ObjectProcess::StandAloneLoading(filename, 1);
}

//
// Test that pin types are properly loaded
TEST(pinTypes)
{
    SetActiveAdapterboard("Loadboard3");
}

struct PkgPinExpectData {
    string name;
    string ppid;
    int Xpos;
    int Ypos;
    int shapeNumber;
    string pinType;
    string instruments;
    vector<string> resources;
};

vector<string> p0 = {"Slot2.DP_0", "Slot2.DP_32"};
vector<string> p1 = {"Slot2.DP_1", "Slot2.DP_33"};
vector<string> p2 = {"Slot4.VI_1", "Slot4.VI_2"};
vector<string> systrig = {"SYSTRIGOUT_1"};

PkgPinExpectData pkgPinExpectData[] =
{
    { "P0", "Ppid0", 0, 0, 16, "digPin", "DPIN96", p0 },
    { "P1", "Ppid1", 0, 1, 16, "digPin", "DPIN96", p1 },
    { "P2", "Ppid2", 2, 0, 16, "powerPin", "DPS16", p2 },
    { "SysTrig1", "Ppid3", 3, 3, 16, "resourcePin", "SYSTRIGOUT", systrig }
};

TEST(PackagePinContainerTest)
{
    cout << "PackagePin ContainerTests" << endl;

    CHECK(SetActiveAdapterboard("PackagePinTestLoadboard")); // Resolve and load and validate
    Loadboard *lbd = static_cast<Loadboard *>(TR_FindSymbol("PackagePinTestLoadboard", EV_LOADBOARD));
    CHECK_ABORT_FAIL(lbd);

    //
    // First test the contents of the loadboard as loaded from the uno
    int numPins = lbd->NumOfPins();
    CHECK_EQUAL (4, numPins);
    for (int pkgPinIndex = 0; pkgPinIndex < numPins; pkgPinIndex++)
    {
        PackagePin *pkgPin = lbd->GetPin(pkgPinIndex);
        CHECK_ABORT_FAIL(pkgPin);
        Connection* conn = pkgPin->GetConnection();

        CHECK_EQUAL(lbd, pkgPin->GetParent());
        //EV_Pgid pkgPinPgid = pkgPin->GetPgid();
        const char *pinName = pkgPin->GetPinName();
        EVO_Pin *pin = static_cast<EVO_Pin*>(TR_FindSymbol(pinName, EV_PIN));
        CHECK_ABORT_FAIL(pin);

        CHECK_EQUAL(pkgPinExpectData[pkgPinIndex].name, pkgPin->GetPinName());
        if (pkgPinExpectData[pkgPinIndex].name != pkgPin->GetPinName())
            cout << "Pgid pin name=" << pkgPinExpectData[pkgPinIndex].name << " package pin name=" << pkgPin->GetPinName();
        CHECK_EQUAL(pkgPinExpectData[pkgPinIndex].ppid, pkgPin->GetPPID());
        CHECK_EQUAL(pkgPinExpectData[pkgPinIndex].Xpos, pkgPin->GetXpos());
        CHECK_EQUAL(pkgPinExpectData[pkgPinIndex].Ypos, pkgPin->GetYpos());
        CHECK_EQUAL(pkgPinExpectData[pkgPinIndex].shapeNumber, pkgPin->GetShapeNumber());
        CHECK_EQUAL(pkgPinExpectData[pkgPinIndex].pinType, pkgPin->GetPinType());
        CHECK_EQUAL(pkgPinExpectData[pkgPinIndex].instruments, conn->GetInstrumentNames());
        for (int resourceIdx = 0; resourceIdx < pkgPinExpectData[pkgPinIndex].resources.size(); resourceIdx++)
        {
            CHECK_EQUAL(pkgPinExpectData[pkgPinIndex].resources[resourceIdx], conn->GetTCStr(resourceIdx+1));
            if (pkgPinExpectData[pkgPinIndex].resources[resourceIdx] != conn->GetTCStr(resourceIdx+1))
                cout << "Pgid pin name=" << pkgPinExpectData[pkgPinIndex].name << " pkgPinIndex=" << pkgPinIndex 
                     << " resourceIdx=" << resourceIdx << " resourceString=" << conn->GetTCStr(resourceIdx+1) << endl;
        }
    }
    //
    // Next check interactive changes to the loadboard
    {
        PackagePin *newPin = lbd->AllocPin();
        newPin->PutPin("MyNewPin");
        CHECK_EQUAL ("MyNewPin", newPin->GetPinName());
        newPin->PutXYpos (3, 7);
        CHECK_EQUAL (3, newPin->GetXpos());
        CHECK_EQUAL (7, newPin->GetYpos());
        newPin->PutShapeNumber(13);
        CHECK_EQUAL (13, newPin->GetShapeNumber());
        newPin->PutPinType("powerPin");
        CHECK_EQUAL ("powerPin", newPin->GetPinType());
        newPin->PutPPID("Ppid17");
        CHECK_EQUAL ("Ppid17", newPin->GetPPID());
        Connection* conn = newPin->GetConnection();
        conn->SetInstrumentNames("DPS16");
        CHECK_EQUAL ("DPS16", conn->GetInstrumentNames());
        conn->InsertTsCh(UTL::SITE_1);
        TsCh *tsch = NULL;
        tsch = conn->GetTsCh(UTL::SITE_1);
        tsch->PutTC("Slot4.VI_3");
        CHECK_EQUAL ("Slot4.VI_3", tsch->GetTCStr());
        conn->InsertTsCh(UTL::SITE_2);
        tsch = conn->GetTsCh(UTL::SITE_2);
        tsch->PutTC("Slot4.VI_4");
        CHECK_EQUAL ("Slot4.VI_4", tsch->GetTCStr());
    }

    CHECK(SetActiveAdapterboard("PackagePinTestLoadboard"));

    //
    // Now test the save of the loadboard.
    // remove the previous file
    string filename = "Loadboard2WithNewPin.uno";
    unlink(filename.c_str());

    // save to a file
    ObjectProcess::StandAloneSaving(filename.c_str(), lbd);
}

TEST(EVOPinContainerTests)
{
    cout << "EVO_Pin ContainerTests" << endl;
    Loadboard *lbd = static_cast<Loadboard *>(TR_FindSymbol("PinTestLoadboard", EV_LOADBOARD));
    CHECK_ABORT_FAIL(lbd);
    CHECK(SetActiveAdapterboard("PinTestLoadboard"));
 
    EVO_Pin *P0 = static_cast<EVO_Pin*>(TR_FindSymbol("P0", EV_PIN));
    CHECK_ABORT_FAIL(P0);
    EVO_Pin *P3 = static_cast<EVO_Pin*>(TR_FindSymbol("P3", EV_PIN));
    CHECK_ABORT_FAIL(P3);

    // The pin number is the Pgid. So looking up a pin in EV_CURTP by it's pin number
    // should return the same pin.
    int pin_pgid = P0->GetPinNumber();
    CHECK_EQUAL (P0, EV_CURTP->GetPin(pin_pgid));
}

TEST(LoadboardContainerTests)
{
    UTL_RESOURCE_MANAGER *rsrcMgr = UTL_RESOURCE_MANAGER::instance();
    cout << "LoadboardContainerTests" << endl;
    vector<string> lbPins = { "P0", "P1", "P2", "SysTrig1" };
    Loadboard *lbd = static_cast<Loadboard *>(TR_FindSymbol("LoadboardTestLoadboard", EV_LOADBOARD));
    CHECK_ABORT_FAIL(lbd);
    CHECK(SetActiveAdapterboard("LoadboardTestLoadboard")); // Resolve and load and validate

    int groupId = lbd->GetGroupID(); // pgid for the group of all pins in the loadboard
    UTL::PinML loadboardPins("P0+P1+P2+SysTrig1");
    UTL::PinML groupIdPins = UTL_GetPinMLFromPgid(groupId);
    CHECK_EQUAL (loadboardPins, groupIdPins);

    int numPins = lbd->NumOfPins();
    CHECK_EQUAL (lbPins.size(), numPins);
    for (int pkgPinIdx = 0; pkgPinIdx < numPins; pkgPinIdx++)
    {
        PackagePin* pp = lbd->GetPin(pkgPinIdx);
        CHECK_ABORT_FAIL(pp);
        CHECK_EQUAL (lbPins[pkgPinIdx], pp->GetPinName());
        CHECK_EQUAL (lbd, pp->GetParent());
    }
    // Add a new package pin to the loadboard
    PackagePin* newPin = lbd->AllocPin();
    int newPinIndex = newPin->GetIndex();
    CHECK_EQUAL (numPins+1, lbd->NumOfPins());
    CHECK_EQUAL (numPins, newPinIndex); // the index of the package pin within the loadboard
    CHECK_EQUAL (newPin, lbd->GetPin(newPinIndex)); 

    //
    // background stuff. Back index 0 is a magic entry used by the tools
    for (int index = 1; index < 6; index++)
    {
        char buf[80];
        sprintf (buf, "MyBack%d", index);
        int idx = lbd->AllocBack();
        lbd->ChangeBackInt (idx, 0, idx*3);
        lbd->ChangeBackStr(idx, buf);
        CHECK_EQUAL (buf, lbd->GetBackStr(idx));
        CHECK_EQUAL (idx*3, lbd->GetBackInt(idx, 0));
    }
    CHECK_EQUAL (6, lbd->NumOfBacks());
    for (int index = 0; index < 5; index++)
        lbd->DelBack(1);

    CHECK_EQUAL (6, lbd->NumOfBacks()); // Bug? This doesn't get smaller when you delete backs

    // Cal factors
    // 	__SlotChannelCal Slot0.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }
    //  __SlotChannelCal Slot2.DP_0 = __Expression { __String = "7.88e-10s"; __Type = s; }

    // Check the values loaded from the ascii 
    CHECK_EQUAL (2, lbd->NumTCCalRow());
    CHECK_EQUAL ("Slot0.DP_0", lbd->GetTCCalRowChanName(0));
    CHECK_EQUAL ("Slot2.DP_0", lbd->GetTCCalRowChanName(1));
    int resource = rsrcMgr->GetResource(lbd->GetTCCalRowChanName(0));
    double calfactor = -1;
    CHECK_EQUAL (resource, lbd->GetTCCalRowChan(0));
    CHECK (lbd->GetValidCalFactor(resource, calfactor));
    CHECK_CLOSE (7.88e-10, calfactor, 1e-12);
    resource = rsrcMgr->GetResource(lbd->GetTCCalRowChanName(1));
    CHECK_EQUAL (resource, lbd->GetTCCalRowChan(1));
    CHECK (lbd->GetValidCalFactor(resource, calfactor));
    CHECK_CLOSE (7.88e-10, calfactor, 1e-12);

    const Expr* ee = NULL;
    CHECK_ABORT_FAIL(ee = lbd->GetTCCalRow(0));
    CHECK_EQUAL ("7.88e-10s", ee->GetString());
    CHECK_ABORT_FAIL(ee = lbd->GetTCCalRow(1));
    CHECK_EQUAL ("7.88e-10s", ee->GetString());

    // Add a new row
    int newRow = lbd->AllocTCCalRow();
    CHECK_EQUAL (2, newRow);
    resource = rsrcMgr->GetResource("Slot2.DP_1");
    lbd->SetTCCalRowChan(newRow, resource, "Slot2.DP_1");
    lbd->SetTCCalRow(newRow, "1.2345e-09S");
    CHECK_EQUAL (3, lbd->NumTCCalRow());
    CHECK_EQUAL ("Slot2.DP_1", lbd->GetTCCalRowChanName(newRow));
    CHECK_ABORT_FAIL(ee = lbd->GetTCCalRow(newRow));
    CHECK_EQUAL ("1.2345e-09S", ee->GetString());
    lbd->SetCalFactors ( resource, 2.3456e-9);
    CHECK_EQUAL ("2.3456e-09S", ee->GetString());
    lbd->SetTCCalRow(newRow, "3.4567e-09S");
    CHECK_EQUAL ("3.4567e-09S", ee->GetString());
    lbd->ZapTCCalRow(newRow);
    CHECK_EQUAL ((const Expr *)NULL, lbd->GetTCCalRow(newRow));
    lbd->ZapTCCalRowChan(newRow);
    CHECK (!lbd->GetTCCalRowChanName(newRow));

    ostringstream chanlist;
    CHECK_EQUAL (1, lbd->IsTCUsed("Slot4.VI_2", chanlist));
    CHECK_EQUAL (2, lbd->GetMaxSite());
    lbd->SetMaxSite(10);
    CHECK_EQUAL (10, lbd->GetMaxSite());
    lbd->SetMaxSite(2);
    CHECK_EQUAL (2, lbd->GetMaxSite());

    CHECK_EQUAL (false, lbd->IsSyncToConfig());
    lbd->SetSyncToConfig(true);
    CHECK_EQUAL (true, lbd->IsSyncToConfig());
}

TEST(TsChContainerTests)
{
    UTL_RESOURCE_MANAGER *rsrcMgr = UTL_RESOURCE_MANAGER::instance();
    cout << "TsCh Container Tests" << endl;
    Loadboard *lbd = static_cast<Loadboard *>(TR_FindSymbol("TsChContainerTestsLoadboard", EV_LOADBOARD));
    CHECK_ABORT_FAIL(lbd);
    CHECK(SetActiveAdapterboard("TsChContainerTestsLoadboard")); // Resolve and load and validate

    PackagePin* pin = lbd->GetPin(1);
    Connection *conn = pin->GetConnection();
    TsCh* tsCh = pin->GetConnection()->GetTsCh(UTL::SITE_1);
    CHECK_EQUAL ("@Slot0.DP_1", tsCh->GetAsciiTCStr());
    CHECK_EQUAL ("Slot2.DP_1", tsCh->GetTCStr());
    int resource = rsrcMgr->GetResource("Slot2.DP_1");
    CHECK_EQUAL (resource, tsCh->GetTC());
    int slot = -1, channel = -1;
    tsCh->GetSlotAndChannel(slot, channel);
    CHECK_EQUAL (2, slot);
    CHECK_EQUAL (1, channel);

    tsCh->PutTC ("@Slot0.DP_5");
    resource = rsrcMgr->GetResource("Slot2.DP_5");
    CHECK_EQUAL ("@Slot0.DP_5", tsCh->GetAsciiTCStr());
    CHECK_EQUAL ("@Slot0.DP_5", tsCh->GetTCStr());
    // perform @slot substitution
    tsCh->ValidateTCInput(conn, lbd, pin->GetPinName(), UTL::SITE_1, true);
    CHECK_EQUAL ("Slot2.DP_5", tsCh->GetTCStr());
}

TEST(ConnectionContainerTests)
{
    UTL_RESOURCE_MANAGER *rsrcMgr = UTL_RESOURCE_MANAGER::instance();
    cout << "Connection Container Tests" << endl;
    Loadboard *lbd = static_cast<Loadboard *>(TR_FindSymbol("ConnectionContainerTestsLoadboard", EV_LOADBOARD));
    CHECK_ABORT_FAIL(lbd);
    CHECK(SetActiveAdapterboard("ConnectionContainerTestsLoadboard")); // Resolve and load and validate

    PackagePin* pin = lbd->GetPin(1);
    Connection *conn = pin->GetConnection();

    CHECK_EQUAL (RESOURCE_PER_SITE, conn->GetResource());
    conn->SetResource(RESOURCE_SHARED);
    CHECK_EQUAL (RESOURCE_SHARED, conn->GetResource());
    conn->SetResource(RESOURCE_PER_SITE);

    CHECK_EQUAL ("", conn->GetName());
    conn->PutName("MyConnection");
    CHECK_EQUAL ("MyConnection", conn->GetName());
    CHECK_EQUAL ("MyConnection", conn->GetNameSharedString()->GetString());

    CHECK_EQUAL (1, conn->GetPgid());
    conn->PutPgid (1000);
    CHECK_EQUAL (1000, conn->GetPgid());
    conn->PutPgid (1);

    TsCh* tsCh = conn->GetTsCh (UTL::SITE_2); // Slot2.DP_33
    CHECK_EQUAL ("Slot2.DP_33", tsCh->GetTCStr());
    CHECK (!conn->GetTsCh(UTL::SITE_3));   // There is none for site 3
    conn->InsertTsCh(UTL::SITE_3);         // insert one for site 3
    CHECK (conn->GetTsCh(UTL::SITE_3));    // Now there is one
    CHECK (!conn->GetTsCh(UTL::SITE_4));   // There is none for site 4
    CHECK (conn->ObtainTsCh(UTL::SITE_4)); // Obtain will create one for site 4
    CHECK (conn->DeleteTsCh(UTL::SITE_3)); // Delete SITE 3
    CHECK (conn->DeleteTsCh(UTL::SITE_4)); // Delete SITE 4
    CHECK (!conn->GetTsCh(UTL::SITE_3));   // There is none for site 3
    CHECK (!conn->GetTsCh(UTL::SITE_4));   // There is none for site 4

    CHECK_EQUAL ("DPIN96", conn->GetInstrumentNames());
    CHECK_EQUAL (1, conn->GetNumInstruments());
    CHECK_EQUAL ("DPIN96", conn->GetInstrumentName(0));
    CHECK_EQUAL (21, conn->GetInstrumentType(0));
    CHECK (conn->SetInstrumentNames("DPIN96,GX,MP"));
    CHECK_EQUAL ("DPIN96,GX,MP", conn->GetInstrumentNames());
    CHECK_EQUAL ("DPIN96", conn->GetInstrumentNames(true)); // only installed instruments
    CHECK_EQUAL (3, conn->GetNumInstruments());
    CHECK_EQUAL ("DPIN96", conn->GetInstrumentName(0));
    CHECK_EQUAL ("GX", conn->GetInstrumentName(1));
    CHECK_EQUAL ("MP", conn->GetInstrumentName(2));
    CHECK_EQUAL (21, conn->GetInstrumentType(0));
    CHECK_EQUAL (-1, conn->GetInstrumentType(1)); // GX not installed
    CHECK_EQUAL (-1, conn->GetInstrumentType(2)); // MP not installed
}

//
// Make edits to a loadboard and verify that it still holds water
TEST(LoadboardEditTest)
{
    Loadboard* lbd = static_cast<Loadboard *>(TR_FindSymbol("LoadboardEdit", EV_LOADBOARD));
    CHECK_ABORT_FAIL (lbd);

    CHECK_EQUAL(4, lbd->NumOfPins());
    PackagePin* pp = lbd->GetPin(0);
    int pgid = pp->GetPgid();
    CHECK(lbd->PinIsInLoadboard(pgid));
    CHECK(SetActiveAdapterboard("LoadboardEdit")); // Resolve and load and validate
    lbd->DelPin(0); // delete package pin at index 0 from the loadboard
    CHECK(!lbd->PinIsInLoadboard(pgid));
    CHECK(SetActiveAdapterboard("LoadboardEdit")); // Resolve and load and validate

    // TBD - test save of modified loadboard
}

//-----------------------------------------------------------------------------
bool findLoadboard()
{
  SetUnitTestCheckAdvisory(true); // enable warning messages

  return (true);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("Connection.uno", findLoadboard)
