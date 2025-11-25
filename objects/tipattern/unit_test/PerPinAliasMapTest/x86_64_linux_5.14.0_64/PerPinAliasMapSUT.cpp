////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Mosley
// Module:      PerPinAliasMapSUT.cpp
//
// Description:
//	Software Unit test for Unison Digital PerPinAliasMap object
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxSutMacros.h>
#include <stdio.h>
#include "TestProg.hxx"
#include "PerPinAliasMap.h"
#include <BaseObjSupport.h>

using namespace std;

const char* ALIAS_MAP_01LHX = "AliasMap_01LHX";
const char* ALIAS_MAP_CDR = "AliasMap_CDR";
const char* ALIAS_MAP_iIoO_ = "AliasMap_iIoO_";
bool running_gcov = false;


bool createAliasMaps(void)
{
    // Alias Map 01LHX

    UNO_AliasMap* aliasMap = new(BASE_SHARED_SHMINFO) UNO_AliasMap(ALIAS_MAP_01LHX);
    int groupIdx = aliasMap->AddGroup();

    bool status = aliasMap->SetGroupNumData(groupIdx, 1);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '0', 0, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '1', 1, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'L', 0, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'H', 1, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'X', -1, UNAM_DIR_MASK, UNAM_SOURCE_PAT);
    if (status == false) return false;

    groupIdx = aliasMap->AddGroup();

    status = aliasMap->SetGroupNumData(groupIdx, 2);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '2', 0, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '3', 1, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '4', 2, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '5', 3, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    groupIdx = aliasMap->AddGroup();

    status = aliasMap->SetGroupNumData(groupIdx, 2);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '6', 0, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '7', 1, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '8', 2, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '9', 3, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    // ALIAS MAP iIoO_

    aliasMap = new(BASE_SHARED_SHMINFO) UNO_AliasMap(ALIAS_MAP_iIoO_);
    groupIdx = aliasMap->AddGroup();

    status = aliasMap->SetGroupNumData(groupIdx, 1);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'i', 0, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'I', 1, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'o', 0, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'O', 1, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '_', -1, UNAM_DIR_MASK, UNAM_SOURCE_PAT);
    if (status == false) return false;

    groupIdx = aliasMap->AddGroup();

    status = aliasMap->SetGroupNumData(groupIdx, 2);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '2', 0, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '3', 1, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '4', 2, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '5', 3, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '6', 0, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '7', 1, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '8', 2, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, '9', 3, UNAM_DIR_OUTPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    // ALIAS MAP CDR

    aliasMap = new(BASE_SHARED_SHMINFO) UNO_AliasMap(ALIAS_MAP_CDR);
    groupIdx = aliasMap->AddGroup();

    status = aliasMap->SetGroupNumData(groupIdx, 1);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'C', -1, UNAM_DIR_INPUT, UNAM_SOURCE_PAT);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'D', 0, UNAM_DIR_INPUT, UNAM_SOURCE_DSPSEND);
    if (status == false) return false;

    status = aliasMap->AddAlias(groupIdx, 'R', 0, UNAM_DIR_OUTPUT, UNAM_SOURCE_DSPSEND);
    if (status == false) return false;

    return true;
}

bool PreSetup(void)
{

    const char *do_gcov(getenv("DO_GCOV"));
    if(do_gcov != NULL) {
	running_gcov = true;
    }

    return true;
}
bool PostSetup(void)
{
{ // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("Normal_2_Sites", EV_LOADBOARD));
    bool status = createAliasMaps();
    return status;
} // release semaphore

    return true;
}

const int INVALID_ID = -1;
const int PIN_NOT_USED = -2;
const char INVALID_ALIAS = static_cast<char>(0);
const UNO_AliasMap* NULL_ALIAS_MAP = NULL;

const int pgids_for_01LHX_size = 8;
const int pgids_for_iIoO__size = 4;
const int pgids_for_CDR_size = 4;
const int pgids_for_01LHX[pgids_for_01LHX_size] = {0, 1, 2, 3, 6, 7, 12, 13};
const int pgids_for_iIoO_[pgids_for_iIoO__size] = {4, 5, 8, 9};
const int pgids_for_CDR[pgids_for_CDR_size] =  {10, 11, 14, 15};

// TESTINT IMPLEMENTATION ******************************************************

char GetMaxAliasChar(const UNO_AliasMap* aliasMap)
{
    char maxAliasChar = 0;

    if (aliasMap != NULL)
    {
        for (int groupIdx = 0; groupIdx < aliasMap->GetNumberOfGroups(); groupIdx++)
        {
            const char* aliases = aliasMap->GetGroupAliases(groupIdx);

            for (int idx = 0; idx < aliasMap->GetNumAliases(groupIdx); idx++) {
                maxAliasChar = static_cast<int>(std::max(maxAliasChar, aliases[idx]));
            }
        }
    }

    return maxAliasChar;
}

TEST(DEFAULTS_TEST)
{
    cout << "DEFAULTS_TEST" << endl;

    PerPinAliasMap* perPinAliasMap = new(BASE_SHARED_SHMINFO) PerPinAliasMap();
    int aliasMapId = INVALID_ID;
    int aliasGroupId = INVALID_ID;
    int groupId = INVALID_ID;
    int aliasId = INVALID_ID;
    char aliasChar = INVALID_ALIAS;
    int numPins    = -1;
    int numDataBits = -1;

    const UNO_AliasMap* aliasMap = NULL;

    aliasMapId = perPinAliasMap->GetDefaultAliasMapId();
    CHECK_EQUAL(INVALID_ID, aliasMapId);
    aliasMap = perPinAliasMap->GetDefaultAliasMap();
    CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);
    numPins = perPinAliasMap->GetNumPins();
    CHECK_EQUAL(0, numPins);

    EV_Pgid pins = EV_Pgid::NameToPin("Lbus");
    perPinAliasMap->DefinePins(pins);
    int num_pins = 0;
    int* pinlist = pins.GetPinList(num_pins);

    int pin_index = 0;
    for (pin_index = 0; pin_index < num_pins; pin_index++)
    {
	int pgid = pinlist[pin_index];
        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(INVALID_ID, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);
        groupId = perPinAliasMap->GetAliasGroupId(pgid, 'x');
        CHECK_EQUAL(INVALID_ID, groupId);
        aliasId = perPinAliasMap->GetAliasId(pgid, 'x');
        CHECK_EQUAL(INVALID_ID, aliasId);
        aliasChar = perPinAliasMap->GetAlias(pgid, 'L');
        CHECK_EQUAL(INVALID_ALIAS, aliasChar);
        numDataBits = perPinAliasMap->GetNumDataBits(pgid, 'L');
        CHECK_EQUAL(-1, numDataBits);

        aliasId = perPinAliasMap->GetPartnerAliasId(pgid, 0, 0);
        CHECK_EQUAL(INVALID_ID, aliasId);
        aliasId = perPinAliasMap->GetPartnerAliasId(pgid, 0, 1);
        CHECK_EQUAL(INVALID_ID, aliasId);
    }

    // Test of PerPinAliasMap::GetNumAliasMaps

    int numAliasMaps = perPinAliasMap->GetNumAliasMaps();
    CHECK_EQUAL(0, numAliasMaps);    // 1 for the default AliasMap

    // Test of PerPinAliasMap::AliasMapIdByIndex

    int aliasMapIdx = 0;

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(aliasMapIdx);
    CHECK_EQUAL(INVALID_ID, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(static_cast<const UNO_AliasMap*>(NULL), aliasMap);

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(++aliasMapIdx);
    CHECK_EQUAL(INVALID_ID, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);

    delete perPinAliasMap;

    const UNO_AliasMap* defaultAliasMap = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_01LHX, EV_ALIAS_MAP));

    CHECK(defaultAliasMap != NULL);

    if (defaultAliasMap == NULL)
        return;

    int defaultAliasMapId = defaultAliasMap->GetId();

    
    perPinAliasMap = new(BASE_SHARED_SHMINFO) PerPinAliasMap();
    CHECK(perPinAliasMap != NULL);

    perPinAliasMap->SetDefaultAliasMap(defaultAliasMapId);
    perPinAliasMap->DefinePins(pins);

    aliasMapId = perPinAliasMap->GetDefaultAliasMapId();
    CHECK_EQUAL(defaultAliasMapId, aliasMapId);
    aliasMap = perPinAliasMap->GetDefaultAliasMap();
    CHECK_EQUAL(defaultAliasMap, aliasMap);
    numPins = perPinAliasMap->GetNumPins();
    CHECK_EQUAL(num_pins, numPins);

    for (pin_index = 0; pin_index < num_pins; pin_index++)
    {
	int pgid = pinlist[pin_index];
        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(defaultAliasMapId, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(defaultAliasMap, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap);

        for (aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            int expectedGroupId = aliasMap->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            int expectedAliasId = aliasMap->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);

            char expectedAliasChar = aliasMap->AliasIdToAlias(aliasId);
            char rtnAliasChar = perPinAliasMap->GetAlias(pgid, aliasId);
            CHECK_EQUAL(expectedAliasChar, rtnAliasChar);

            int expectedNumDataBits = aliasMap->GetNumDataBits(aliasChar);
            numDataBits = perPinAliasMap->GetNumDataBits(pgid, aliasChar);
            CHECK_EQUAL(expectedNumDataBits, numDataBits);

            int expectedAliasData = aliasMap->GetAliasData(aliasChar);
            int aliasData = perPinAliasMap->GetAliasData(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasData, aliasData);

            int numData = -1;

            if (expectedNumDataBits > 0)
                numData = static_cast<int>(pow(2.0, expectedNumDataBits));

            for (int data = -1; data < numData; data++)
            {
                int expectedPartnerAliasId = aliasMap->GetPartnerAliasId(aliasId, data);
                int partnerAliasId = perPinAliasMap->GetPartnerAliasId(pgid, aliasId,  data);
                CHECK_EQUAL(expectedPartnerAliasId, partnerAliasId);
            }
        }
    }

    // Test of PerPinAliasMap::GetNumAliasMaps

    numAliasMaps = perPinAliasMap->GetNumAliasMaps();
    CHECK_EQUAL(1, numAliasMaps);    // 1 for the DefaultAliasMap

    // Test of PerPinAliasMap::AliasMapIdByIndex

    aliasMapIdx = 0;
    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(aliasMapIdx);
    CHECK_EQUAL(defaultAliasMapId, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(defaultAliasMap, aliasMap);

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(++aliasMapIdx);
    CHECK_EQUAL(INVALID_ID, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);

    delete perPinAliasMap;
}

TEST(NOOPS_TEST)
{
    bool status;
    int pgid = -1;
    int expectedGroupId;
    int groupId;
    int expectedAliasId;
    int aliasId;

    cout << "NOOP_TEST" << endl;

    const UNO_AliasMap* aliasMap_01LHX = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_01LHX, EV_ALIAS_MAP));

    CHECK(aliasMap_01LHX != NULL);

    if (aliasMap_01LHX == NULL)
        return;

    EV_Pgid pins = EV_Pgid::NameToPin("Lbus");
    int num_pins = 0;
    int* pinlist = pins.GetPinList(num_pins);
    int largest = (int)pins.Largest() +1;


    int aliasMapId_01LHX = aliasMap_01LHX->GetId();
    PerPinAliasMap* perPinAliasMap = new(BASE_SHARED_SHMINFO) PerPinAliasMap();

    perPinAliasMap->DefinePins(pins);
    perPinAliasMap->SetDefaultAliasMap(aliasMapId_01LHX);
    int aliasMapId = perPinAliasMap->GetDefaultAliasMapId();
    CHECK_EQUAL(aliasMapId_01LHX, aliasMapId);
    const UNO_AliasMap* aliasMap = perPinAliasMap->GetDefaultAliasMap();
    CHECK_EQUAL(aliasMap_01LHX, aliasMap);
    int numPins = num_pins;
    CHECK_EQUAL(largest, perPinAliasMap->GetNumPins());


    const UNO_AliasMap* aliasMap_iIoO_ = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_iIoO_, EV_ALIAS_MAP));

    // Set all per-pin AliasMaps to aliasMapId_iIO_

    CHECK(aliasMap_iIoO_ != NULL);

    if (aliasMap_iIoO_ == NULL)
        return;

    int aliasMapId_iIoO_ = aliasMap_iIoO_->GetId();

    for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
	int pgid = pinlist[pin_index];
        status = perPinAliasMap->SetPinAliasMap(pgid, aliasMapId_iIoO_);
        CHECK_EQUAL(true, status);
    }

    // Try to overwrite all per-pin AliasMaps with aliasMap_CDR

    const UNO_AliasMap* aliasMap_CDR = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_CDR, EV_ALIAS_MAP));

    CHECK(aliasMap_CDR != NULL);

    if (aliasMap_CDR == NULL)
        return;

    int aliasMapId_CDR = aliasMap_CDR->GetId();

    for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
	int pgid = pinlist[pin_index];
        // Check for SetPinAliasMap failure (return false)

        status = perPinAliasMap->SetPinAliasMap(pgid, aliasMapId_CDR);
        CHECK_EQUAL(false, status);

        // Ensure that AliasMap and AliasMapId are still set for aliasMapId_iIoO_

        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_iIoO_, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_iIoO_, aliasMap);
    }
}


TEST (MERGE_ALIAS_MAPS_TEST)
{
    const UNO_AliasMap* aliasMapA = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_01LHX, EV_ALIAS_MAP));
    CHECK(aliasMapA != NULL);
    int aliasMapA_ID = aliasMapA->GetId();
    const UNO_AliasMap* aliasMapB = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_iIoO_, EV_ALIAS_MAP));
    CHECK(aliasMapB != NULL);
    int aliasMapB_ID = aliasMapA->GetId();
    const UNO_AliasMap* aliasMapC = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_CDR, EV_ALIAS_MAP));
    CHECK(aliasMapC != NULL);
    int aliasMapC_ID = aliasMapA->GetId();

    EV_Pgid pinGroupA = EV_Pgid::NameToPin("PinGroupA");
    int numAPins = 0;
    int largestAPin = (int)pinGroupA.Largest() +1;
    int* APinsList = pinGroupA.GetPinList(numAPins);


    EV_Pgid pinGroupB = EV_Pgid::NameToPin("PinGroupB");
    int numBPins = 0;
    int largestBPin = (int)pinGroupB.Largest() +1;
    int* BPinsList = pinGroupB.GetPinList(numBPins);

    EV_Pgid pinGroupC = EV_Pgid::NameToPin("PinGroupC");
    int numCPins = 0;
    int largestCPin = (int)pinGroupC.Largest() +1;
    int* CPinsList = pinGroupC.GetPinList(numCPins);


    PerPinAliasMap mergedAliasMap;

    PerPinAliasMap* perPinAliasMapA = new(BASE_SHARED_SHMINFO) PerPinAliasMap();
    CHECK(perPinAliasMapA != NULL);
    perPinAliasMapA->DefinePins(pinGroupA);
    perPinAliasMapA->SetDefaultAliasMap(aliasMapA_ID);
    int* Arawids = perPinAliasMapA->GetPerPinRawIds();

    for (int pgid = 0; pgid < largestAPin; pgid++) {
	if (pinGroupA.ElementOf(pgid)) {
	    CHECK(Arawids[pgid] == -1);
	    int defAliasMapId = perPinAliasMapA->GetAliasMapId(pgid);
	    CHECK(defAliasMapId == aliasMapA_ID);
	}
	else
	    CHECK(Arawids[pgid] == -2);
    }


    PerPinAliasMap* perPinAliasMapB = new(BASE_SHARED_SHMINFO) PerPinAliasMap();
    CHECK(perPinAliasMapB != NULL);
    perPinAliasMapB->DefinePins(pinGroupB);
    perPinAliasMapB->SetDefaultAliasMap(aliasMapB_ID);
    int* Brawids = perPinAliasMapB->GetPerPinRawIds();

    for (int pgid = 0; pgid < largestBPin; pgid++) {
	if (pinGroupB.ElementOf(pgid)) {
	    CHECK(Brawids[pgid] == -1);
	    int defAliasMapId = perPinAliasMapB->GetAliasMapId(pgid);
	    CHECK(defAliasMapId == aliasMapB_ID);
	}
	else
	    CHECK(Brawids[pgid] == -2);
    }


    PerPinAliasMap* perPinAliasMapC = new(BASE_SHARED_SHMINFO) PerPinAliasMap();
    CHECK(perPinAliasMapC != NULL);
    perPinAliasMapC->DefinePins(pinGroupC);
    perPinAliasMapC->SetDefaultAliasMap(aliasMapC_ID);
    int* Crawids = perPinAliasMapC->GetPerPinRawIds();

    for (int pgid = 0; pgid < largestBPin; pgid++) {
	if (pinGroupC.ElementOf(pgid)) {
	    CHECK(Crawids[pgid] == -1);
	    int defAliasMapId = perPinAliasMapC->GetAliasMapId(pgid);
	    CHECK(defAliasMapId == aliasMapC_ID);
	}
	else
	    CHECK(Crawids[pgid] == -2);
    }


    // merge A to the the mergeAliasMap 

    bool merge_status = mergedAliasMap.MergeAliasMaps(*perPinAliasMapA, 0, "namespace");
    CHECK(merge_status == true);
    int merged_num_pins = mergedAliasMap.GetNumPins();
    CHECK(merged_num_pins == largestAPin);
    
    int* merged_rawids = mergedAliasMap.GetPerPinRawIds();
    for (int pgid = 0; pgid < largestAPin; pgid++) {
	if (pinGroupA.ElementOf(pgid)) {
	    CHECK(merged_rawids[pgid] == -1);
	    int defAliasMapId = mergedAliasMap.GetAliasMapId(pgid, 0);
	    CHECK(defAliasMapId == aliasMapA_ID);
	}
	else
	    CHECK(merged_rawids[pgid] == -2);
    }

    // merge the the PerPinAliasMap perPinAliasMapB into the merged PerPinAliasMap

    mergedAliasMap.MergeAliasMaps(*perPinAliasMapB, 1, "namespace");
    CHECK(merge_status == true);
    merged_num_pins = mergedAliasMap.GetNumPins();
    merged_rawids = mergedAliasMap.GetPerPinRawIds();

    // number of pins did not change perPinAliasMapB had smaller pgids than mergedAliasMapA
    CHECK(merged_num_pins == largestAPin);

    // validate all the pins from the A alias map have the correct ids.
    for (int pin_index = 0; pin_index < numAPins; pin_index++) {
	int pgid = APinsList[pin_index];
	CHECK(merged_rawids[pgid] == -1);
	int defAliasMapId = mergedAliasMap.GetAliasMapId(pgid, 0);
	CHECK(defAliasMapId == aliasMapA_ID);
	
    }

    // validate all the pins from the B alias map have the correct ids.
    for (int pin_index = 0; pin_index < numBPins; pin_index++) {
	int pgid = BPinsList[pin_index];
	CHECK(merged_rawids[pgid] == -1);
	int defAliasMapId = mergedAliasMap.GetAliasMapId(pgid, 1);
	CHECK(defAliasMapId == aliasMapB_ID);
	
    }


    // merge the the PerPinAliasMap perPinAliasMapC into the merged PerPinAliasMap

    mergedAliasMap.MergeAliasMaps(*perPinAliasMapC, 2, "namespace");
    CHECK(merge_status == true);
    merged_num_pins = mergedAliasMap.GetNumPins();
    merged_rawids = mergedAliasMap.GetPerPinRawIds();

    // number of pins is based on the perPinAliasMapC it has the largest pgid.
    CHECK(merged_num_pins == largestCPin);

    // validate all the pins from the A alias map have the correct ids.
    for (int pin_index = 0; pin_index < numAPins; pin_index++) {
	int pgid = APinsList[pin_index];
	CHECK(merged_rawids[pgid] == -1);
	int defAliasMapId = mergedAliasMap.GetAliasMapId(pgid, 0);
	CHECK(defAliasMapId == aliasMapA_ID);
	
    }

    // validate all the pins from the B alias map have the correct ids.
    for (int pin_index = 0; pin_index < numBPins; pin_index++) {
	int pgid = BPinsList[pin_index];
	CHECK(merged_rawids[pgid] == -1);
	int defAliasMapId = mergedAliasMap.GetAliasMapId(pgid ,1);
	CHECK(defAliasMapId == aliasMapB_ID);
	
    }

    // validate all the pins from the B alias map have the correct ids.
    for (int pin_index = 0; pin_index < numCPins; pin_index++) {
	int pgid = CPinsList[pin_index];
	CHECK(merged_rawids[pgid] == -1);
	int defAliasMapId = mergedAliasMap.GetAliasMapId(pgid, 2);
	CHECK(defAliasMapId == aliasMapC_ID);
	
    }
    
    // for this case all the pins raw ids should be -1
    merged_rawids = mergedAliasMap.GetPerPinRawIds();
    for (int pgid = 0; pgid < largestCPin; pgid++) {
	CHECK(merged_rawids[pgid] == -1);
    }

    if (running_gcov) {
	mergedAliasMap.DebugDump();
    }    

}


//
// Test the PerPinPatterMap when it is NOT using the cache.
//
TEST(NON_CACHE_TEST)
{
    bool status;
    int pgid = -1;
    int expectedGroupId;
    int groupId;
    int expectedAliasId;
    int aliasId;

    cout << "NON_CACHE_TEST" << endl;

    const UNO_AliasMap* aliasMap_01LHX = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_01LHX, EV_ALIAS_MAP));

    if (aliasMap_01LHX == NULL)
    {
        cout << "Could not find AliasMap" << ALIAS_MAP_01LHX << endl;
        return;
    }

    int aliasMapId_01LHX = aliasMap_01LHX->GetId();
    PerPinAliasMap* perPinAliasMap = new(BASE_SHARED_SHMINFO) PerPinAliasMap();
    perPinAliasMap->SetDefaultAliasMap(aliasMapId_01LHX);
    int aliasMapId = perPinAliasMap->GetDefaultAliasMapId();
    CHECK_EQUAL(aliasMapId_01LHX, aliasMapId);
    const UNO_AliasMap* aliasMap = perPinAliasMap->GetDefaultAliasMap();
    CHECK_EQUAL(aliasMap_01LHX, aliasMap);
    int numPins = perPinAliasMap->GetNumPins();
    CHECK_EQUAL(0, numPins);

    EV_Pgid pins = EV_Pgid::NameToPin("Lbus");
    int num_pins = 0;
    int* pinlist = pins.GetPinList(num_pins);
    perPinAliasMap->DefinePins(pins);
    const UNO_AliasMap* aliasMap_iIoO_ = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_iIoO_, EV_ALIAS_MAP));

    CHECK(aliasMap_iIoO_ != NULL);

    if (aliasMap_iIoO_ == NULL)
        return;

    int aliasMapId_iIoO_ = aliasMap_iIoO_->GetId();
    CHECK(aliasMapId_iIoO_ != aliasMapId_01LHX);      // Prove that the AliasMapId is unique.

    EV_Pgid pins_iIoO = EV_Pgid::NameToPin("PinGroup__iIoO");
    int num_pins_iIoO = 0;
    int* pin_list_iIoO = pins_iIoO.GetPinList(num_pins_iIoO);


    for (int pin_index = 0; pin_index < num_pins_iIoO; pin_index++)
    {
        pgid = pin_list_iIoO[pin_index];
        status = perPinAliasMap->SetPinAliasMap(pgid, aliasMapId_iIoO_);
        CHECK_EQUAL(true, status);
    }

    const UNO_AliasMap* aliasMap_CDR = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_CDR, EV_ALIAS_MAP));

    CHECK(aliasMap_CDR != NULL);

    if (aliasMap_CDR == NULL)
        return;

    int aliasMapId_CDR = aliasMap_CDR->GetId();
    CHECK(aliasMapId_CDR != aliasMapId_01LHX);      // Prove that the AliasMapId is unique.
    CHECK(aliasMapId_CDR != aliasMapId_iIoO_);      // Prove that the AliasMapId is unique.


    EV_Pgid pins_CDR = EV_Pgid::NameToPin("PinGroup__CDR");
    int num_pins_CDR = 0;
    int* pin_list_CDR = pins_CDR.GetPinList(num_pins_CDR);


    for (int pin_index = 0; pin_index < num_pins_CDR; pin_index++)
    {
        pgid = pin_list_CDR[pin_index];
        status = perPinAliasMap->SetPinAliasMap(pgid, aliasMapId_CDR);
        CHECK_EQUAL(true, status);
    }

    // Check PerPinAliasMap locations that should be set for AliasMap 01LHX

    EV_Pgid pins_01LHX = EV_Pgid::NameToPin("PinGroup__01LHX");
    int num_pins_01LHX = 0;
    int* pin_list_01LHX = pins_01LHX.GetPinList(num_pins_01LHX);

    for (int pin_index = 0; pin_index < num_pins_01LHX; pin_index++)
    {
       pgid = pin_list_01LHX[pin_index];

        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_01LHX, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_01LHX, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap_01LHX);

        for (char aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            expectedGroupId = aliasMap_01LHX->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            expectedAliasId = aliasMap_01LHX->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);

            char expectedAliasChar = aliasMap_01LHX->AliasIdToAlias(aliasId);
            char rtnAliasChar = perPinAliasMap->GetAlias(pgid, aliasId);
            CHECK_EQUAL(expectedAliasChar, rtnAliasChar);

            int expectedNumDataBits = aliasMap_01LHX->GetNumDataBits(aliasChar);
            int numDataBits = perPinAliasMap->GetNumDataBits(pgid, aliasChar);
            CHECK_EQUAL(expectedNumDataBits, numDataBits);

            int expectedAliasData = aliasMap_01LHX->GetAliasData(aliasChar);
            int aliasData = perPinAliasMap->GetAliasData(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasData, aliasData);

            int numData = -1;

            if (expectedNumDataBits > 0)
                numData = static_cast<int>(pow(2.0, expectedNumDataBits));

            for (int data = -1; data < numData; data++)
            {
                int expectedPartnerAliasId = aliasMap_01LHX->GetPartnerAliasId(aliasId, data);
                int partnerAliasId = perPinAliasMap->GetPartnerAliasId(pgid, aliasId,  data);
                CHECK_EQUAL(expectedPartnerAliasId, partnerAliasId);
            }
        }
    }

    // Check PerPinAliasMap locations that should be set for AliasMap iIoO_

    for (int pin_index = 0; pin_index < num_pins_iIoO; pin_index++)
    {
        pgid = pin_list_iIoO[pin_index];
        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_iIoO_, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_iIoO_, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap_iIoO_);

        for (char aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            expectedGroupId = aliasMap_iIoO_->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            expectedAliasId = aliasMap_iIoO_->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);

            char expectedAliasChar = aliasMap_iIoO_->AliasIdToAlias(aliasId);
            char rtnAliasChar = perPinAliasMap->GetAlias(pgid, aliasId);
            CHECK_EQUAL(expectedAliasChar, rtnAliasChar);

            int expectedNumDataBits = aliasMap_iIoO_->GetNumDataBits(aliasChar);
            int numDataBits = perPinAliasMap->GetNumDataBits(pgid, aliasChar);
            CHECK_EQUAL(expectedNumDataBits, numDataBits);

            int expectedAliasData = aliasMap_iIoO_->GetAliasData(aliasChar);
            int aliasData = perPinAliasMap->GetAliasData(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasData, aliasData);

            int numData = -1;

            if (expectedNumDataBits > 0)
                numData = static_cast<int>(pow(2.0, expectedNumDataBits));

            for (int data = -1; data < numData; data++)
            {
                int expectedPartnerAliasId = aliasMap_iIoO_->GetPartnerAliasId(aliasId, data);
                int partnerAliasId = perPinAliasMap->GetPartnerAliasId(pgid, aliasId,  data);
                CHECK_EQUAL(expectedPartnerAliasId, partnerAliasId);
            }
        }
    }

    // Check PerPinAliasMap locations that should be set for AliasMap CDR

    for (int pin_index = 0; pin_index < num_pins_CDR; pin_index++)
    {
        pgid = pin_list_CDR[pin_index];

        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_CDR, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_CDR, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap_CDR);

        for (char aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            expectedGroupId = aliasMap_CDR->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            expectedAliasId = aliasMap_CDR->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);

            char expectedAliasChar = aliasMap_CDR->AliasIdToAlias(aliasId);
            char rtnAliasChar = perPinAliasMap->GetAlias(pgid, aliasId);
            CHECK_EQUAL(expectedAliasChar, rtnAliasChar);

            int expectedNumDataBits = aliasMap_CDR->GetNumDataBits(aliasChar);
            int numDataBits = perPinAliasMap->GetNumDataBits(pgid, aliasChar);
            CHECK_EQUAL(expectedNumDataBits, numDataBits);

            int expectedAliasData = aliasMap_CDR->GetAliasData(aliasChar);
            int aliasData = perPinAliasMap->GetAliasData(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasData, aliasData);

            int numData = -1;

            if (expectedNumDataBits > 0)
                numData = static_cast<int>(pow(2.0, expectedNumDataBits));

            for (int data = -1; data < numData; data++)
            {
                int expectedPartnerAliasId = aliasMap_CDR->GetPartnerAliasId(aliasId, data);
                int partnerAliasId = perPinAliasMap->GetPartnerAliasId(pgid, aliasId,  data);
                CHECK_EQUAL(expectedPartnerAliasId, partnerAliasId);
            }
        }
    }

    // Test of PerPinAliasMap::GetNumAliasMaps

    int numAliasMaps = perPinAliasMap->GetNumAliasMaps();
    CHECK_EQUAL(3, numAliasMaps);

    // Test of PerPinAliasMap::AliasMapIdByIndex

    int aliasMapIdx = 0;

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(aliasMapIdx);
    CHECK_EQUAL(aliasMapId_01LHX, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(aliasMap_01LHX, aliasMap);

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(++aliasMapIdx);
    CHECK_EQUAL(aliasMapId_iIoO_, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(aliasMap_iIoO_, aliasMap);

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(++aliasMapIdx);
    CHECK_EQUAL(aliasMapId_CDR, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(aliasMapId_CDR, aliasMapId);

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(++aliasMapIdx);
    CHECK_EQUAL(INVALID_ID, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);


    //
    // Change the DefaultAliasMap after previously Set.
    // Note that new AliasMap has already been set as Per-Pin AliasMap.
    //

    perPinAliasMap->SetDefaultAliasMap(aliasMapId_iIoO_);

    // Check PerPinAliasMap locations that should be set for AliasMap iIoO_

    for (int pin_index = 0; pin_index < num_pins_01LHX; pin_index++)
    {
        pgid = pin_list_01LHX[pin_index];

        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_iIoO_, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_iIoO_, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap_iIoO_);

        for (char aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            expectedGroupId = aliasMap_iIoO_->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            expectedAliasId = aliasMap_iIoO_->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);

            char expectedAliasChar = aliasMap_iIoO_->AliasIdToAlias(aliasId);
            char rtnAliasChar = perPinAliasMap->GetAlias(pgid, aliasId);
            CHECK_EQUAL(expectedAliasChar, rtnAliasChar);

            int expectedNumDataBits = aliasMap_iIoO_->GetNumDataBits(aliasChar);
            int numDataBits = perPinAliasMap->GetNumDataBits(pgid, aliasChar);
            CHECK_EQUAL(expectedNumDataBits, numDataBits);

            int expectedAliasData = aliasMap_iIoO_->GetAliasData(aliasChar);
            int aliasData = perPinAliasMap->GetAliasData(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasData, aliasData);

            int numData = -1;

            if (expectedNumDataBits > 0)
                numData = static_cast<int>(pow(2.0, expectedNumDataBits));

            for (int data = -1; data < numData; data++)
            {
                int expectedPartnerAliasId = aliasMap_iIoO_->GetPartnerAliasId(aliasId, data);
                int partnerAliasId = perPinAliasMap->GetPartnerAliasId(pgid, aliasId,  data);
                            CHECK_EQUAL(expectedPartnerAliasId, partnerAliasId);
            }
        }
    }

    // Check PerPinAliasMap locations that should be set for AliasMap iIoO_

    for (int pin_index = 0; pin_index < num_pins_iIoO; pin_index++)
    {
        pgid = pin_list_iIoO[pin_index];
        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_iIoO_, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_iIoO_, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap_iIoO_);

        for (char aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            expectedGroupId = aliasMap_iIoO_->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            expectedAliasId = aliasMap_iIoO_->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);

            char expectedAliasChar = aliasMap_iIoO_->AliasIdToAlias(aliasId);
            char rtnAliasChar = perPinAliasMap->GetAlias(pgid, aliasId);
            CHECK_EQUAL(expectedAliasChar, rtnAliasChar);

            int expectedNumDataBits = aliasMap_iIoO_->GetNumDataBits(aliasChar);
            int numDataBits = perPinAliasMap->GetNumDataBits(pgid, aliasChar);
            CHECK_EQUAL(expectedNumDataBits, numDataBits);

            int expectedAliasData = aliasMap_iIoO_->GetAliasData(aliasChar);
            int aliasData = perPinAliasMap->GetAliasData(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasData, aliasData);

            int numData = -1;

            if (expectedNumDataBits > 0)
                numData = static_cast<int>(pow(2.0, expectedNumDataBits));

            for (int data = -1; data < numData; data++)
            {
                int expectedPartnerAliasId = aliasMap_iIoO_->GetPartnerAliasId(aliasId, data);
                int partnerAliasId = perPinAliasMap->GetPartnerAliasId(pgid, aliasId,  data);
                CHECK_EQUAL(expectedPartnerAliasId, partnerAliasId);
            }
        }
    }

    // Check PerPinAliasMap locations that should be set for AliasMap CDR

    for (int pin_index = 0; pin_index < num_pins_CDR; pin_index++)
    {
        pgid = pin_list_CDR[pin_index];

        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_CDR, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_CDR, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap_CDR);

        for (char aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            expectedGroupId = aliasMap_CDR->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            expectedAliasId = aliasMap_CDR->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);

            char expectedAliasChar = aliasMap_CDR->AliasIdToAlias(aliasId);
            char rtnAliasChar = perPinAliasMap->GetAlias(pgid, aliasId);
            CHECK_EQUAL(expectedAliasChar, rtnAliasChar);

            int expectedNumDataBits = aliasMap_CDR->GetNumDataBits(aliasChar);
            int numDataBits = perPinAliasMap->GetNumDataBits(pgid, aliasChar);
            CHECK_EQUAL(expectedNumDataBits, numDataBits);

            int expectedAliasData = aliasMap_CDR->GetAliasData(aliasChar);
            int aliasData = perPinAliasMap->GetAliasData(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasData, aliasData);

            int numData = -1;

            if (expectedNumDataBits > 0)
                numData = static_cast<int>(pow(2.0, expectedNumDataBits));

            for (int data = -1; data < numData; data++)
            {
                int expectedPartnerAliasId = aliasMap_CDR->GetPartnerAliasId(aliasId, data);
                int partnerAliasId = perPinAliasMap->GetPartnerAliasId(pgid, aliasId,  data);
                CHECK_EQUAL(expectedPartnerAliasId, partnerAliasId);
            }
        }
    }

    aliasMapIdx = 0;

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(aliasMapIdx);
    CHECK_EQUAL(aliasMapId_iIoO_, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(aliasMap_iIoO_, aliasMap);

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(++aliasMapIdx);
    CHECK_EQUAL(aliasMapId_CDR, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(aliasMapId_CDR, aliasMapId);

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(++aliasMapIdx);
    CHECK_EQUAL(INVALID_ID, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);

    //
    // Check that the object behaves as expected after Zapping object to remove all
    // Default and Per-Pin settings. Only NumPins remains the same.
    //

    perPinAliasMap->Zap();

    aliasMapId = perPinAliasMap->GetDefaultAliasMapId();
    CHECK_EQUAL(INVALID_ID, aliasMapId);
    aliasMap = perPinAliasMap->GetDefaultAliasMap();
    CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);
    numPins = perPinAliasMap->GetNumPins();

    for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
	int pgid = pinlist[pin_index];
        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(PIN_NOT_USED, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);
        groupId = perPinAliasMap->GetAliasGroupId(pgid, 'x');
        CHECK_EQUAL(INVALID_ID, groupId);
        aliasId = perPinAliasMap->GetAliasId(pgid, 'x');
        CHECK_EQUAL(INVALID_ID, aliasId);
    }

    aliasMapIdx = 0;

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(aliasMapIdx);
    CHECK_EQUAL(INVALID_ID, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);

    aliasMapId = perPinAliasMap->GetAliasMapIdByIndex(++aliasMapIdx);
    CHECK_EQUAL(INVALID_ID, aliasMapId);
    aliasMap = perPinAliasMap->GetAliasMapByIndex(aliasMapIdx);
    CHECK_EQUAL(NULL_ALIAS_MAP, aliasMap);

    delete perPinAliasMap;
}


//
// Test the PerPinPatterMap when it is using the cache.
//

TEST(CACHE_TEST)
{
    bool status;
    int pgid = -1;
    int expectedGroupId;
    int groupId;
    int expectedAliasId;
    int aliasId;

    cout << "CACHE_TEST" << endl;

    const UNO_AliasMap* aliasMap_01LHX = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_01LHX, EV_ALIAS_MAP));

    CHECK(aliasMap_01LHX != NULL);

    if (aliasMap_01LHX == NULL)
        return;

    int aliasMapId_01LHX = aliasMap_01LHX->GetId();
    PerPinAliasMap* perPinAliasMap = new(BASE_SHARED_SHMINFO) PerPinAliasMap();


    EV_Pgid pins = EV_Pgid::NameToPin("Lbus");
    int num_pins = 0;
    int* pinlist = pins.GetPinList(num_pins);

    perPinAliasMap->DefinePins(pins);
    perPinAliasMap->SetDefaultAliasMap(aliasMapId_01LHX);

    int aliasMapId = perPinAliasMap->GetDefaultAliasMapId();
    CHECK_EQUAL(aliasMapId_01LHX, aliasMapId);
    const UNO_AliasMap* aliasMap = perPinAliasMap->GetDefaultAliasMap();
    CHECK_EQUAL(aliasMap_01LHX, aliasMap);

    const UNO_AliasMap* aliasMap_iIoO_ = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_iIoO_, EV_ALIAS_MAP));

    CHECK(aliasMap_iIoO_ != NULL);

    if (aliasMap_iIoO_ == NULL)
        return;

    int aliasMapId_iIoO_ = aliasMap_iIoO_->GetId();
    CHECK(aliasMapId_iIoO_ != aliasMapId_01LHX);      // Prove that the AliasMapId is unique.
    perPinAliasMap->DefinePins(pins);

    EV_Pgid pins_iIoO = EV_Pgid::NameToPin("PinGroup__iIoO");
    int num_pins_iIoO = 0;
    int* pin_list_iIoO = pins_iIoO.GetPinList(num_pins_iIoO);

    for (int pin_index = 0; pin_index < num_pins_iIoO; pin_index++)
    {
        pgid = pin_list_iIoO[pin_index];
        status = perPinAliasMap->SetPinAliasMap(pgid, aliasMapId_iIoO_);
        CHECK_EQUAL(true, status);
    }

    const UNO_AliasMap* aliasMap_CDR = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_CDR, EV_ALIAS_MAP));

    CHECK(aliasMap_CDR != NULL);

    if (aliasMap_CDR == NULL)
        return;

    int aliasMapId_CDR = aliasMap_CDR->GetId();
    CHECK(aliasMapId_CDR != aliasMapId_01LHX);      // Prove that the AliasMapId is unique.
    CHECK(aliasMapId_CDR != aliasMapId_iIoO_);      // Prove that the AliasMapId is unique.

    EV_Pgid pins_CDR = EV_Pgid::NameToPin("PinGroup__CDR");
    int num_pins_CDR = 0;
    int* pin_list_CDR = pins_CDR.GetPinList(num_pins_CDR);


    for (int pin_index = 0; pin_index < num_pins_CDR; pin_index++)
    {
        pgid = pin_list_CDR[pin_index];
        status = perPinAliasMap->SetPinAliasMap(pgid, aliasMapId_CDR);
        CHECK_EQUAL(true, status);
    }

    // Initialize the cache
    perPinAliasMap->CreateCache();

    // Check PerPinAliasMap locations that should be set for AliasMap 01LHX

    EV_Pgid pins_01LHX = EV_Pgid::NameToPin("PinGroup__01LHX");
    int num_pins_01LHX = 0;
    int* pin_list_01LHX = pins_01LHX.GetPinList(num_pins_01LHX);

    for (int pin_index = 0; pin_index < num_pins_01LHX; pin_index++)
    {
        pgid = pin_list_01LHX[pin_index];
        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_01LHX, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_01LHX, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap_01LHX);

        for (char aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            expectedGroupId = aliasMap_01LHX->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            expectedAliasId = aliasMap_01LHX->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);
        }
    }

    // Check PerPinAliasMap locations that should be set for AliasMap iIoO_

    for (int pin_index = 0; pin_index < num_pins_iIoO; pin_index++)
    {
        pgid = pin_list_iIoO[pin_index];
        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_iIoO_, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_iIoO_, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap_iIoO_);

        for (char aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            expectedGroupId = aliasMap_iIoO_->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            expectedAliasId = aliasMap_iIoO_->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);
        }
    }

    // Check PerPinAliasMap locations that should be set for AliasMap iIoO_

    for (int pin_index = 0; pin_index < num_pins_CDR; pin_index++)
    {
        pgid = pin_list_CDR[pin_index];
        aliasMapId = perPinAliasMap->GetAliasMapId(pgid);
        CHECK_EQUAL(aliasMapId_CDR, aliasMapId);
        aliasMap = perPinAliasMap->GetAliasMap(pgid);
        CHECK_EQUAL(aliasMap_CDR, aliasMap);

        char maxAliasChar = GetMaxAliasChar(aliasMap_CDR);

        for (char aliasChar = 0; aliasChar <= maxAliasChar; aliasChar++)
        {
            expectedGroupId = aliasMap_CDR->AliasToAliasGroupId(aliasChar);
            groupId = perPinAliasMap->GetAliasGroupId(pgid, aliasChar);
            CHECK_EQUAL(expectedGroupId, groupId);

            expectedAliasId = aliasMap_CDR->AliasToAliasId(aliasChar);
            aliasId = perPinAliasMap->GetAliasId(pgid, aliasChar);
            CHECK_EQUAL(expectedAliasId, aliasId);
        }
    }

    delete perPinAliasMap;
}

TEST(ALIAS_MAP_SERIALIZE_DESERIALIZE_TEST)
{
    cout << "ALIAS_MAP_SERIALIZE_DESERIALIZE_TEST" << endl;

    const UNO_AliasMap* aliasMap_01LHX = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_01LHX, EV_ALIAS_MAP));

    CHECK(aliasMap_01LHX != NULL);

    if (aliasMap_01LHX == NULL)
        return;

    ByteVector* aliasMap_01LHX_vector = aliasMap_01LHX->Serialize();

    CHECK(aliasMap_01LHX_vector != NULL);

    if (aliasMap_01LHX_vector == NULL)
        return;

    UNO_AliasMap *aliasMap_01LHX_prime = new(BASE_SHARED_SHMINFO) UNO_AliasMap("AliasMap_01LHX_prime");

    int status = aliasMap_01LHX_prime->Deserialize(aliasMap_01LHX_vector);
    CHECK_EQUAL(true, status);

    ByteVector* aliasMap_01LHX_prime_vector = aliasMap_01LHX_prime->Serialize();

    CHECK(aliasMap_01LHX_prime_vector != NULL);

    if (aliasMap_01LHX_prime_vector == NULL)
        return;

    CHECK(*aliasMap_01LHX_vector == *aliasMap_01LHX_prime_vector);

    const unsigned char* dataPtr = &(*aliasMap_01LHX_vector)[0];
    const unsigned char* dataPrimePtr = &(*aliasMap_01LHX_prime_vector)[0];

    const AliasMapRec::MapRec* mapRec = reinterpret_cast<const AliasMapRec::MapRec*>(dataPtr);
    const AliasMapRec::MapRec* mapPrimeRec = reinterpret_cast<const AliasMapRec::MapRec*>(dataPrimePtr);

    CHECK_EQUAL(AliasMapRec::TYPE_MAP_REC, mapRec->type);
    CHECK_EQUAL(AliasMapRec::TYPE_MAP_REC, mapPrimeRec->type);

    if ((mapRec->type != AliasMapRec::TYPE_MAP_REC) || (mapPrimeRec->type != AliasMapRec::TYPE_MAP_REC))
        return;

    CHECK_EQUAL(mapRec->size, mapPrimeRec->size);
    CHECK_EQUAL(mapRec->numGroups, mapPrimeRec->numGroups);

    dataPtr += mapRec->size;
    dataPrimePtr += mapPrimeRec->size;

    for (int groupIdx = 0; groupIdx < mapRec->numGroups; groupIdx++)
    {
        const AliasMapRec::GroupRec* groupRec = reinterpret_cast<const AliasMapRec::GroupRec*>(dataPtr);
        const AliasMapRec::GroupRec* groupPrimeRec = reinterpret_cast<const AliasMapRec::GroupRec*>(dataPrimePtr);

        CHECK_EQUAL(AliasMapRec::TYPE_GROUP_REC, groupRec->type);
        CHECK_EQUAL(AliasMapRec::TYPE_GROUP_REC, groupPrimeRec->type);

        if ((groupRec->type != AliasMapRec::TYPE_GROUP_REC) || (groupPrimeRec->type != AliasMapRec::TYPE_GROUP_REC))
            return;

        CHECK_EQUAL(groupRec->size, groupPrimeRec->size);
        CHECK_EQUAL(groupRec->numData, groupPrimeRec->numData);
        CHECK_EQUAL(groupRec->numRows, groupPrimeRec->numRows);

        dataPtr += groupRec->size;
        dataPrimePtr += groupPrimeRec->size;

        for (int rowIdx = 0; rowIdx < groupRec->numRows; rowIdx++)
        {
            const AliasMapRec::RowRec* rowRec = reinterpret_cast<const AliasMapRec::RowRec*>(dataPtr);
            const AliasMapRec::RowRec* rowPrimeRec = reinterpret_cast<const AliasMapRec::RowRec*>(dataPrimePtr);

            CHECK_EQUAL(AliasMapRec::TYPE_ROW_REC, rowRec->type);
            CHECK_EQUAL(AliasMapRec::TYPE_ROW_REC, rowPrimeRec->type);

            if ((rowRec->type != AliasMapRec::TYPE_ROW_REC) || (rowPrimeRec->type != AliasMapRec::TYPE_ROW_REC))
                return;

            CHECK_EQUAL(rowRec->alias, rowPrimeRec->alias);
            CHECK_EQUAL(rowRec->refAlias, rowPrimeRec->refAlias);
            CHECK_EQUAL(rowRec->size, rowPrimeRec->size);
            CHECK_EQUAL(rowRec->data, rowPrimeRec->data);
            CHECK_EQUAL(rowRec->source, rowPrimeRec->source);
            CHECK_EQUAL(rowRec->direction, rowPrimeRec->direction);
            CHECK_EQUAL(rowRec->scanDirection, rowPrimeRec->scanDirection);

            dataPtr += rowRec->size;
            dataPrimePtr += rowPrimeRec->size;
        }
    }

    const UNO_AliasMap* aliasMap_iIoO_ = dynamic_cast<const UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_iIoO_, EV_ALIAS_MAP));

    CHECK(aliasMap_iIoO_ != NULL);

    if (aliasMap_iIoO_ == NULL)
        return;

    ByteVector* aliasMap_iIoO__vector = aliasMap_iIoO_->Serialize();

    CHECK(aliasMap_iIoO__vector != NULL);

    if (aliasMap_iIoO__vector == NULL)
        return;

    UNO_AliasMap *aliasMap_iIoO__prime = new(BASE_SHARED_SHMINFO) UNO_AliasMap("AliasMap_iIoO__prime");

    status = aliasMap_iIoO__prime->Deserialize(aliasMap_iIoO__vector);
    CHECK_EQUAL(true, status);

    ByteVector* aliasMap_iIoO__prime_vector = aliasMap_iIoO__prime->Serialize();

    CHECK(aliasMap_iIoO__prime_vector != NULL);

    if (aliasMap_iIoO__prime_vector == NULL)
        return;

    CHECK(*aliasMap_iIoO__vector == *aliasMap_iIoO__prime_vector);

    dataPtr = &(*aliasMap_iIoO__vector)[0];
    dataPrimePtr = &(*aliasMap_iIoO__prime_vector)[0];

    mapRec = reinterpret_cast<const AliasMapRec::MapRec*>(dataPtr);
    mapPrimeRec = reinterpret_cast<const AliasMapRec::MapRec*>(dataPrimePtr);

    CHECK_EQUAL(AliasMapRec::TYPE_MAP_REC, mapRec->type);
    CHECK_EQUAL(AliasMapRec::TYPE_MAP_REC, mapPrimeRec->type);

    if ((mapRec->type != AliasMapRec::TYPE_MAP_REC) || (mapPrimeRec->type != AliasMapRec::TYPE_MAP_REC))
        return;

    CHECK_EQUAL(mapRec->size, mapPrimeRec->size);
    CHECK_EQUAL(mapRec->numGroups, mapPrimeRec->numGroups);

    dataPtr += mapRec->size;
    dataPrimePtr += mapPrimeRec->size;

    for (int groupIdx = 0; groupIdx < mapRec->numGroups; groupIdx++)
    {
        const AliasMapRec::GroupRec* groupRec = reinterpret_cast<const AliasMapRec::GroupRec*>(dataPtr);
        const AliasMapRec::GroupRec* groupPrimeRec = reinterpret_cast<const AliasMapRec::GroupRec*>(dataPrimePtr);

        CHECK_EQUAL(AliasMapRec::TYPE_GROUP_REC, groupRec->type);
        CHECK_EQUAL(AliasMapRec::TYPE_GROUP_REC, groupPrimeRec->type);

        if ((groupRec->type != AliasMapRec::TYPE_GROUP_REC) || (groupPrimeRec->type != AliasMapRec::TYPE_GROUP_REC))
            return;

        CHECK_EQUAL(groupRec->size, groupPrimeRec->size);
        CHECK_EQUAL(groupRec->numData, groupPrimeRec->numData);
        CHECK_EQUAL(groupRec->numRows, groupPrimeRec->numRows);

        dataPtr += groupRec->size;
        dataPrimePtr += groupPrimeRec->size;

        for (int rowIdx = 0; rowIdx < groupRec->numRows; rowIdx++)
        {
            const AliasMapRec::RowRec* rowRec = reinterpret_cast<const AliasMapRec::RowRec*>(dataPtr);
            const AliasMapRec::RowRec* rowPrimeRec = reinterpret_cast<const AliasMapRec::RowRec*>(dataPrimePtr);

            CHECK_EQUAL(AliasMapRec::TYPE_ROW_REC, rowRec->type);
            CHECK_EQUAL(AliasMapRec::TYPE_ROW_REC, rowPrimeRec->type);

            if ((rowRec->type != AliasMapRec::TYPE_ROW_REC) || (rowPrimeRec->type != AliasMapRec::TYPE_ROW_REC))
                return;

            CHECK_EQUAL(rowRec->alias, rowPrimeRec->alias);
            CHECK_EQUAL(rowRec->refAlias, rowPrimeRec->refAlias);
            CHECK_EQUAL(rowRec->size, rowPrimeRec->size);
            CHECK_EQUAL(rowRec->data, rowPrimeRec->data);
            CHECK_EQUAL(rowRec->source, rowPrimeRec->source);
            CHECK_EQUAL(rowRec->direction, rowPrimeRec->direction);
            CHECK_EQUAL(rowRec->scanDirection, rowPrimeRec->scanDirection);

            dataPtr += rowRec->size;
            dataPrimePtr += rowPrimeRec->size;
        }

        // Make sure that serialization of data from AliasMaps with differences does not match.

        CHECK(*aliasMap_01LHX_vector != *aliasMap_iIoO__vector);
        CHECK(*aliasMap_01LHX_prime_vector != *aliasMap_iIoO__prime_vector);
    }

    delete aliasMap_iIoO__prime_vector;
    delete aliasMap_iIoO__vector;
    delete aliasMap_01LHX_prime_vector;
    delete aliasMap_01LHX_vector;
}


TEST(REMOVE_ALIAS_MAPS_TEST)
{
    bool status;
    int pgid = -1;
    int expectedGroupId;
    int groupId;
    int expectedAliasId;
    int aliasId;

    cout << "REMOVE_ALIAS_MAPS_TEST" << endl;

    // Delete the aliasMap_01LHX object to test destructor and TestProg Deallocate

    UNO_AliasMap* aliasMap_01LHX = dynamic_cast<UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_01LHX, EV_ALIAS_MAP));

    if (aliasMap_01LHX == NULL)
    {
        cout << "Could not find AliasMap" << ALIAS_MAP_01LHX << endl;
        return;
    }

    aliasMap_01LHX->Destruct();

    // Delete the aliasMap_iIoO_ object to test destructor and TestProg Deallocate

    UNO_AliasMap* aliasMap_iIoO_ = dynamic_cast<UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_iIoO_, EV_ALIAS_MAP));

    if (aliasMap_iIoO_ == NULL)
    {
        cout << "Could not find AliasMap" << ALIAS_MAP_iIoO_ << endl;
        return;
    }

    aliasMap_iIoO_->Destruct();

    // Delete the aliasMap_CDR object to test destructor and TestProg Deallocate

    UNO_AliasMap* aliasMap_CDR = dynamic_cast<UNO_AliasMap*>(TR_FindSymbol(ALIAS_MAP_CDR, EV_ALIAS_MAP));

    if (aliasMap_CDR == NULL)
    {
        cout << "Could not find AliasMap" << ALIAS_MAP_CDR << endl;
        return;
    }

    aliasMap_CDR->Destruct();
}

// *****************************************************************************


LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PerPinAliasMap.uno", PreSetup, PostSetup)


