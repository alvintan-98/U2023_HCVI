////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Mosley
// Module:      BusDefinitionSUT.cpp
//
// Description:
//	Software Unit test for Unison Digital Default SignalHeader, SubsetPins SignalHeader, and Bus Definitions
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxSutMacros.h>
#include <stdio.h>
#include <TIPattern.hxx>
#include <BaseObjSupport.h>
#include "PatSetup.hxx"

using namespace std;


bool PreSetup(void)
{
  // Do nothing for now
    return true;
}

bool PostSetup(void)
{
    // load adapter board
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_CURTP->SetActiveLoadboard(TR_FindSymbol("Normal_2_Sites", EV_LOADBOARD));
    return true;
}


// TESTINT IMPLEMENTATION ******************************************************


TEST(DEFAULTS_TEST)
{
    cout << "DEFAULTS_TEST" << endl;
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_Cpgid cpgid;

    cpgid.Allocate("pg_defaults_test", BASE_SHMINFO);

    EVO_TIPattern* tiPattern = new(BASE_SHMINFO) EVO_TIPattern("Pattern_Defaults_Test");
    bool newDomain = false;
    tiPattern->AddDomain(EV_DEFAULT_SEGMENT, 1, newDomain);

    EVP_DigitalId digid("D96");
    EV_PatternType patType(UTL_LOGIC_PAT, digid, 0);
    PatternLV* patLV = tiPattern->AddLoadVariationI(EVf_Create, 0, patType, cpgid);

    EVP_PinSupportData* pinSupDataPtr = patLV->AllocatePinSupportData();
    CHECK(pinSupDataPtr != NULL);

    // Default PinList accessors
    const char* name = pinSupDataPtr->GetFileName();
    CHECK(name == NULL);
    const char* pinList = pinSupDataPtr->GetDefaultPinList();
    CHECK(pinList == NULL);
    bool isPinListDirty = pinSupDataPtr->GetDefaultPinListDirty();
    CHECK_EQUAL(false, isPinListDirty);
    EV_HeaderId pinListHeaderId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
    CHECK_EQUAL(-1, static_cast<int>(pinListHeaderId));

    // Methods to support SubsetPins accessors
    int numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);
    const char* subsetPinName = pinSupDataPtr->GetSubsetPinName(0);
    CHECK(subsetPinName == NULL);
    const char* subsetPinPinList = pinSupDataPtr->GetSubsetPinPins(0);
    CHECK(subsetPinPinList == NULL);
    EV_HeaderId subsetPinHeaderId = pinSupDataPtr->GetSubsetPinSignalHeaderId(0);
    CHECK_EQUAL(-1, static_cast<int>(subsetPinHeaderId));
    bool isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);

    // Methods to support Bus data
    int  numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busName = pinSupDataPtr->GetBusName(0);
    CHECK(busName == NULL);
    const char* busPinList = pinSupDataPtr->GetBusPins(0);
    CHECK(busPinList == NULL);
    int busRadix = pinSupDataPtr->GetBusRadix(0);
    CHECK_EQUAL(0, busRadix);

    CHECK_EQUAL(0, patLV->GetNumSignalHeadersDefined());
}

TEST(NOOPS_TEST)
{
    cout << "NOOPS_TEST" << endl;
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_Cpgid cpgid;

    cpgid.Allocate("pg_defaults_test", BASE_SHMINFO);

    EVO_TIPattern* tiPattern = new(BASE_SHMINFO) EVO_TIPattern("Pattern_Noops_Test");
    bool newDomain = false;
    tiPattern->AddDomain(EV_DEFAULT_SEGMENT, 1, newDomain);

    EVP_DigitalId digid("D96");
    EV_PatternType patType(UTL_LOGIC_PAT, digid, 0);
    PatternLV* patLV = tiPattern->AddLoadVariationI(EVf_Create, 0, patType, cpgid);

    EVP_PinSupportData* pinSupDataPtr = patLV->AllocatePinSupportData();
    CHECK(pinSupDataPtr != NULL);

    // Default PinList accessors

    pinSupDataPtr->SetFileName(NULL);
    const char* name1 = pinSupDataPtr->GetFileName();
    CHECK(name1 == NULL);

    pinSupDataPtr->SetFileName("");
    const char* name2 = pinSupDataPtr->GetFileName();
    CHECK(name2 == NULL);

    pinSupDataPtr->SetDefaultPinList(NULL);
    const char* pinList1 = pinSupDataPtr->GetDefaultPinList();
    CHECK(pinList1 == NULL);

    pinSupDataPtr->SetDefaultPinList("");
    const char* pinList2 = pinSupDataPtr->GetDefaultPinList();
    CHECK(pinList2 == NULL);
    bool isPinListDirty = pinSupDataPtr->GetDefaultPinListDirty();
    CHECK_EQUAL(false, isPinListDirty);

    pinSupDataPtr->ResyncPinListData(0);
    EV_HeaderId pinListHeaderId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
    CHECK_EQUAL(-1, static_cast<int>(pinListHeaderId));
    isPinListDirty = pinSupDataPtr->GetDefaultPinListDirty();
    CHECK_EQUAL(false, isPinListDirty);

    // Methods to support SubsetPins accessors

    bool status = pinSupDataPtr->SetSubsetPinName(0, "");
    CHECK_EQUAL(false, status);
    const char* subsetPinName1 = pinSupDataPtr->GetSubsetPinName(0);
    CHECK(subsetPinName1 == NULL);
    int numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);

    status = pinSupDataPtr->SetSubsetPinName(-1, "dummy_name");
    CHECK_EQUAL(false, status);
    const char* subsetPinName2 = pinSupDataPtr->GetSubsetPinName(0);
    CHECK(subsetPinName2 == NULL);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);

    status = pinSupDataPtr->SetSubsetPinPins(0, NULL);
    CHECK_EQUAL(false, status);
    const char* subsetPinPinList1 = pinSupDataPtr->GetSubsetPinPins(0);
    CHECK(subsetPinPinList1 == NULL);
    bool isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);

    status = pinSupDataPtr->SetSubsetPinPins(0, "");
    CHECK_EQUAL(false, status);
    const char* subsetPinPinList2 = pinSupDataPtr->GetSubsetPinPins(0);
    CHECK(subsetPinPinList2 == NULL);
    isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);

    status = pinSupDataPtr->SetSubsetPinPins(-1, "Lbus+Hbus");
    CHECK_EQUAL(false, status);

    const char* subsetPinPinList3 = pinSupDataPtr->GetSubsetPinPins(0);
    CHECK(subsetPinPinList3 == NULL);
    isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);

    status = pinSupDataPtr->SetSubsetPinSignalHeaderId(0, -2);
    CHECK_EQUAL(false, status);
    EV_HeaderId subsetPinHeaderId = pinSupDataPtr->GetSubsetPinSignalHeaderId(0);
    CHECK_EQUAL(-1, static_cast<int>(subsetPinHeaderId));
    isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);

    status = pinSupDataPtr->SetSubsetPinSignalHeaderId(-1, 1);
    CHECK_EQUAL(false, status);
    subsetPinHeaderId = pinSupDataPtr->GetSubsetPinSignalHeaderId(0);
    CHECK_EQUAL(-1, static_cast<int>(subsetPinHeaderId));
    isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);

    status = pinSupDataPtr->SetSubsetPinDirty(-1, true);
    CHECK_EQUAL(false, status);
    isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);

    status = pinSupDataPtr->InsertSubsetPin(-1);
    CHECK_EQUAL(false, status);
    isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);
    const char* subsetPinName4 = pinSupDataPtr->GetSubsetPinName(0);
    CHECK(subsetPinName4 == NULL);
    const char* subsetPinPinList4 = pinSupDataPtr->GetSubsetPinPins(0);
    CHECK(subsetPinPinList4 == NULL);
    subsetPinHeaderId = pinSupDataPtr->GetSubsetPinSignalHeaderId(0);
    CHECK_EQUAL(-1, static_cast<int>(subsetPinHeaderId));

    status = pinSupDataPtr->DeleteSubsetPin(-1);
    CHECK_EQUAL(false, status);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);
    const char* subsetPinName5 = pinSupDataPtr->GetSubsetPinName(0);
    CHECK(subsetPinName5 == NULL);
    const char* subsetPinPinList5 = pinSupDataPtr->GetSubsetPinPins(0);
    CHECK(subsetPinPinList5 == NULL);
    isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);
    subsetPinHeaderId = pinSupDataPtr->GetSubsetPinSignalHeaderId(0);
    CHECK_EQUAL(-1, static_cast<int>(subsetPinHeaderId));

    status = pinSupDataPtr->DeleteSubsetPin(0);
    CHECK_EQUAL(false, status);
    numSubsetPins = pinSupDataPtr->GetNumSubsetPins();
    CHECK_EQUAL(0, numSubsetPins);
    const char* subsetPinName6 = pinSupDataPtr->GetSubsetPinName(0);
    CHECK(subsetPinName6 == NULL);
    const char* subsetPinPinList6 = pinSupDataPtr->GetSubsetPinPins(0);
    CHECK(subsetPinPinList6 == NULL);
    isSubsetPinDirty = pinSupDataPtr->GetSubsetPinDirty(0);
    CHECK_EQUAL(false, isSubsetPinDirty);
    subsetPinHeaderId = pinSupDataPtr->GetSubsetPinSignalHeaderId(0);
    CHECK_EQUAL(-1, static_cast<int>(subsetPinHeaderId));

    // Methods to support Bus data

    status = pinSupDataPtr->SetBusName(0, NULL);
    CHECK_EQUAL(false, status);
    bool isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    int  numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busName1 = pinSupDataPtr->GetBusName(0);
    CHECK(busName1 == NULL);

    status = pinSupDataPtr->SetBusName(0, "");
    CHECK_EQUAL(false, status);
    isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busName2 = pinSupDataPtr->GetBusName(0);
    CHECK(busName2 == NULL);

    status = pinSupDataPtr->SetBusName(-1, "dummy_bus_name");
    CHECK_EQUAL(false, status);
    isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busName3 = pinSupDataPtr->GetBusName(0);
    CHECK(busName3 == NULL);

    status = pinSupDataPtr->SetBusPins(0, NULL);
    CHECK_EQUAL(false, status);
    isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busPinList1 = pinSupDataPtr->GetBusPins(0);
    CHECK(busPinList1 == NULL);

    status = pinSupDataPtr->SetBusPins(0, "");
    CHECK_EQUAL(false, status);
    isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busPinList2 = pinSupDataPtr->GetBusPins(0);
    CHECK(busPinList2 == NULL);

    status = pinSupDataPtr->SetBusPins(-1, "Lbus");
    CHECK_EQUAL(false, status);
    isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busPinList3 = pinSupDataPtr->GetBusPins(0);
    CHECK(busPinList3 == NULL);

    status = pinSupDataPtr->SetBusRadix(-1, 1);
    CHECK_EQUAL(false, status);
    isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    int busRadix = pinSupDataPtr->GetBusRadix(0);
    CHECK_EQUAL(0, busRadix);

    status = pinSupDataPtr->InsertBus(-1);
    CHECK_EQUAL(false, status);
    isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busName4 = pinSupDataPtr->GetBusName(0);
    CHECK(busName4 == NULL);
    const char* busPinList4 = pinSupDataPtr->GetBusPins(0);
    CHECK(busPinList4 == NULL);

    status = pinSupDataPtr->DeleteBus(-1);
    CHECK_EQUAL(false, status);
    isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busName5 = pinSupDataPtr->GetBusName(0);
    CHECK(busName5 == NULL);
    const char* busPinList5 = pinSupDataPtr->GetBusPins(0);
    CHECK(busPinList5 == NULL);

    status = pinSupDataPtr->DeleteBus(0);
    CHECK_EQUAL(false, status);
    isBusDirty = pinSupDataPtr->GetBusDirty(0);
    CHECK_EQUAL(false, isBusDirty);
    numBuses = pinSupDataPtr->GetNumBuses();
    CHECK_EQUAL(0, numBuses);
    const char* busName6 = pinSupDataPtr->GetBusName(0);
    CHECK(busName6 == NULL);
    const char* busPinList6 = pinSupDataPtr->GetBusPins(0);
    CHECK(busPinList6 == NULL);

    EV_HeaderId retHeaderId = patLV->GetSignalHeaderId(0);
    CHECK(!retHeaderId.Valid());
}


TEST(DEFAULT_SIGNAL_HEADER_NEGATIVE_TEST)
{
    cout << "DEFAULT_SIGNAL_HEADER_NEGATIVE_TEST" << endl;
    SharedMemory::lock shmLock; // get semaphore to access shared memory
    EV_Cpgid cpgid;

    cpgid.Allocate("pg_defaults_test", BASE_SHMINFO);

    EVO_TIPattern* tiPattern = new(BASE_SHMINFO) EVO_TIPattern("Default_Sig_Header_Neg_Test_Pat");
    bool newDomain = false;
    tiPattern->AddDomain(EV_DEFAULT_SEGMENT, 1, newDomain);

    EVP_DigitalId digid("D96");
    EV_PatternType patType(UTL_LOGIC_PAT, digid, 0);
    PatternLV* patLV = tiPattern->AddLoadVariationI(EVf_Create, 0, patType, cpgid);

    EVP_PinSupportData* pinSupDataPtr = patLV->AllocatePinSupportData();

    CHECK(tiPattern != NULL);
    CHECK(patLV != NULL);
    CHECK(pinSupDataPtr != NULL);

    // Try to set SubsetPins before default PinList

    const char* subset_pin_name = "SubsetPins1";
    CHECK(pinSupDataPtr->SetSubsetPinName(0, subset_pin_name));
    CHECK_EQUAL(subset_pin_name, pinSupDataPtr->GetSubsetPinName(0));
    const char* subset_pin_list = "ChanC";
    CHECK(pinSupDataPtr->SetSubsetPinPins(0, subset_pin_list));
    CHECK_EQUAL(subset_pin_list, pinSupDataPtr->GetSubsetPinPins(0));

    CHECK(pinSupDataPtr->ResyncPinListData(0) == false);

    EV_HeaderId subset_pin_header_id = pinSupDataPtr->GetSubsetPinSignalHeaderId(0);
    CHECK(subset_pin_header_id.Valid() == false);

    // Setup Default Signal Header

    const char* pin_list_name = "Default_Sig_Header_Neg_Test";
    const char* bad_pin_list = "P40+P41+P42+P43";  // Non-existent pins
    pinSupDataPtr->SetFileName(pin_list_name);
    CHECK_EQUAL(pin_list_name, pinSupDataPtr->GetFileName());
    pinSupDataPtr->SetDefaultPinList(bad_pin_list);
    CHECK_EQUAL(bad_pin_list, pinSupDataPtr->GetDefaultPinList());

    CHECK(pinSupDataPtr->ResyncPinListData(0) == false);

    EV_HeaderId headerId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
    CHECK(headerId.Valid() == false);

    CHECK(pinSupDataPtr->DeleteSubsetPin(0));

    headerId = pinSupDataPtr->GetSubsetPinSignalHeaderId(0);
    CHECK(headerId.Valid() == false);

    CHECK_EQUAL(0, patLV->GetNumSignalHeadersDefined());
}


const char* alias_map_default_name = "LTXC_DigMap";

const int num_pin_alias_maps = 2;

const char* pin_alias_map_names[] = {
    "WFCompilerAliasMap",
    "WFCompilerAliasMap"
};

const char* pin_alias_map_pin_lists[] = {
    "P03+P07+P11+P15",
    "P17+P21+P25+P29"
};

const char* pin_list_name = "Pattern_Signal_Headers_Test";

struct SignalTestData {
  const char* name;
  ev_signal_header_type type;
  int radix;
};

const int UNDEFINED_RADIX_ID = -1;
const int ALIAS_RADIX_ID =  1;
const int BINARY_RADIX_ID = 2;

const SignalTestData default_sig_header_data[] = {
    { "P00", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P04", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P08", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P12", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P16", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P20", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P24", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P28", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P01", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P05", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P09", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P13", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P17", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P21", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P25", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P29", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P02", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P06", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P10", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P14", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P18", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P22", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P26", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P30", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P03", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P07", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P11", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P15", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P19", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P23", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P27", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P31", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID }
};

struct ParseTestCellData {
  const char* cell_name;
  ev_signal_header_type signal_type;
};

struct ParseTestRecData {
  const char* vector;
  int num_cells;
  ParseTestCellData cell_data[40];
};

const struct ParseTestRecData default_sig_hdr_parse_test[] = {
    {  " HHLL LLHH 1010 zZzZ HHHH LLLL zzzz 1111", 32,
        {
            { "H", EV_SIGNAL_HEADER_PIN_REC },
            { "H", EV_SIGNAL_HEADER_PIN_REC },
            { "L", EV_SIGNAL_HEADER_PIN_REC },
            { "L", EV_SIGNAL_HEADER_PIN_REC },

            { "L", EV_SIGNAL_HEADER_PIN_REC },
            { "L", EV_SIGNAL_HEADER_PIN_REC },
            { "H", EV_SIGNAL_HEADER_PIN_REC },
            { "H", EV_SIGNAL_HEADER_PIN_REC },

            { "1", EV_SIGNAL_HEADER_PIN_REC },
            { "0", EV_SIGNAL_HEADER_PIN_REC },
            { "1", EV_SIGNAL_HEADER_PIN_REC },
            { "0", EV_SIGNAL_HEADER_PIN_REC },

            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "Z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "Z", EV_SIGNAL_HEADER_PIN_REC },

            { "H", EV_SIGNAL_HEADER_PIN_REC },
            { "H", EV_SIGNAL_HEADER_PIN_REC },
            { "H", EV_SIGNAL_HEADER_PIN_REC },
            { "H", EV_SIGNAL_HEADER_PIN_REC },

            { "L", EV_SIGNAL_HEADER_PIN_REC },
            { "L", EV_SIGNAL_HEADER_PIN_REC },
            { "L", EV_SIGNAL_HEADER_PIN_REC },
            { "L", EV_SIGNAL_HEADER_PIN_REC },

            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },

            { "1", EV_SIGNAL_HEADER_PIN_REC },
            { "1", EV_SIGNAL_HEADER_PIN_REC },
            { "1", EV_SIGNAL_HEADER_PIN_REC },
            { "1", EV_SIGNAL_HEADER_PIN_REC }
        }
    },
    {  " 01D0 HL0X X001 zZXZ 0H10 X1LH ZXzZ HX01", 32,
        {
            { "0", EV_SIGNAL_HEADER_PIN_REC },
            { "1", EV_SIGNAL_HEADER_PIN_REC },
            { "D", EV_SIGNAL_HEADER_PIN_REC },
            { "0", EV_SIGNAL_HEADER_PIN_REC },

            { "H", EV_SIGNAL_HEADER_PIN_REC },
            { "L", EV_SIGNAL_HEADER_PIN_REC },
            { "0", EV_SIGNAL_HEADER_PIN_REC },
            { "X", EV_SIGNAL_HEADER_PIN_REC },

            { "X", EV_SIGNAL_HEADER_PIN_REC },
            { "0", EV_SIGNAL_HEADER_PIN_REC },
            { "0", EV_SIGNAL_HEADER_PIN_REC },
            { "1", EV_SIGNAL_HEADER_PIN_REC },

            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "Z", EV_SIGNAL_HEADER_PIN_REC },
            { "X", EV_SIGNAL_HEADER_PIN_REC },
            { "Z", EV_SIGNAL_HEADER_PIN_REC },

            { "0", EV_SIGNAL_HEADER_PIN_REC },
            { "H", EV_SIGNAL_HEADER_PIN_REC },
            { "1", EV_SIGNAL_HEADER_PIN_REC },
            { "0", EV_SIGNAL_HEADER_PIN_REC },

            { "X", EV_SIGNAL_HEADER_PIN_REC },
            { "1", EV_SIGNAL_HEADER_PIN_REC },
            { "L", EV_SIGNAL_HEADER_PIN_REC },
            { "H", EV_SIGNAL_HEADER_PIN_REC },

            { "Z", EV_SIGNAL_HEADER_PIN_REC },
            { "x", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "Z", EV_SIGNAL_HEADER_PIN_REC },

            { "H", EV_SIGNAL_HEADER_PIN_REC },
            { "X", EV_SIGNAL_HEADER_PIN_REC },
            { "0", EV_SIGNAL_HEADER_PIN_REC },
            { "1", EV_SIGNAL_HEADER_PIN_REC }
        }
    }
};



//
//  Test to prove that PinList will generate proper DefaultSignalHeader
//
TEST(DEFAULT_SIGNAL_HEADER_POSITIVE_TEST)
{
    cout << "DEFAULT_SIGNAL_HEADER_POSITIVE_TEST" << endl;
    SharedMemory::lock shmLock; // get semaphore to access shared memory

    EV_Cpgid cpgid;
    cpgid.Allocate("pg_defaults_test", BASE_SHMINFO);

    EVO_TIPattern* tiPattern = new(BASE_SHMINFO) EVO_TIPattern(pin_list_name);
    bool newDomain = false;
    tiPattern->AddDomain(EV_DEFAULT_SEGMENT, 1, newDomain);

    EVP_DigitalId digid("D96");
    EV_PatternType patType(UTL_LOGIC_PAT, digid, 0);
    PatternLV* patLV = tiPattern->AddLoadVariationI(EVf_Create, 0, patType, cpgid);
    EVP_PinAliasMapSupportData* pinAliasMapSupData = patLV->AllocatePinAliasMapSupportData();
    EVP_PinSupportData* pinSupDataPtr = patLV->AllocatePinSupportData();

    CHECK(tiPattern != NULL);
    CHECK(patLV != NULL);
    CHECK(pinAliasMapSupData != NULL);
    CHECK(pinSupDataPtr != NULL);

    // Setup Default Signal Header
    const char* pin_list = "ChanA+ChanB+ChanC+ChanD";

    // Setup the Default AliasMap

    pinAliasMapSupData->SetDefaultAliasMapName(alias_map_default_name);

    // Setup the PerPin AliasMaps

    for (int alias_map_idx = 0; alias_map_idx < num_pin_alias_maps; alias_map_idx++)
    {
        const char* alias_map_name = pin_alias_map_names[alias_map_idx];
        const char* alias_map_pin_list = pin_alias_map_pin_lists[alias_map_idx];
        CHECK(pinAliasMapSupData->SetPinAliasMapName(alias_map_idx, alias_map_name) == true);
        CHECK(pinAliasMapSupData->SetPinAliasMapPins(alias_map_idx, alias_map_pin_list) == true);
    }


    // Setup Default PinList

    pinSupDataPtr->SetFileName(pin_list_name);
    CHECK_EQUAL(pin_list_name, pinSupDataPtr->GetFileName());
    pinSupDataPtr->SetDefaultPinList(pin_list);
    CHECK_EQUAL(pin_list, pinSupDataPtr->GetDefaultPinList());
    CHECK(pinSupDataPtr->ResyncPinListData(0) == true);
    EV_HeaderId headerId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
    CHECK(headerId.Valid());
    EVO_SignalHeader* defaultSigHdr = headerId.GetHeader();
    CHECK(defaultSigHdr != NULL);

    // Define the pins for the PatternLV with the default SignalHeader

    patLV->DefinePins(0, &headerId, 1);

    // Resync to realize AliasMap settings

    CHECK(pinAliasMapSupData->ResyncPerPinAliasMaps() == true);

    int header_name_len = strlen(pin_list_name) + 23;
    char exp_sig_header_name[header_name_len + 1];
    sprintf (exp_sig_header_name, "__DFSEG____%s_PinList__sh", pin_list_name);
    CHECK_EQUAL(exp_sig_header_name, defaultSigHdr->GetName());
    CHECK_EQUAL("PinList", defaultSigHdr->GetUserName());
    CHECK_EQUAL(static_cast<int>(headerId), static_cast<int>(defaultSigHdr->GetHeaderId()));

    int exp_sig_hdr_num_signals = sizeof(default_sig_header_data)/sizeof(SignalTestData);
    CHECK_EQUAL(exp_sig_hdr_num_signals, defaultSigHdr->GetNumSignals());

    for (int rec_idx = 0; rec_idx < defaultSigHdr->GetNumSignals(); rec_idx++)
    {
        const SignalTestData* signal_data = &default_sig_header_data[rec_idx];
        CHECK_EQUAL(signal_data->name, defaultSigHdr->GetSignalNameI(rec_idx));
        CHECK_EQUAL(signal_data->type, defaultSigHdr->GetSignalTypeI(rec_idx));
        CHECK_EQUAL(signal_data->radix, defaultSigHdr->GetDisplayRadixI(rec_idx));
    }

    int num_vectors = sizeof(default_sig_hdr_parse_test) / sizeof(ParseTestRecData);
    int cell_name_size = 40;
    char cell_name[cell_name_size];
    int bus_start_index = -1;
    int rec_index = -1;
    int ws_index = -1;
    int more_scan_elements = TRUE;
    ev_signal_header_type signal_type = EV_SIGNAL_HEADER_NOTHING;

    for (int vec_idx = 0; vec_idx < num_vectors; vec_idx++)
    {
        const ParseTestRecData* rec_data = &default_sig_hdr_parse_test[vec_idx];
        int ret_num_cells;
        SignalHeaderParseError parse_status = defaultSigHdr->InitializeParsing(rec_data->vector, ret_num_cells);
        CHECK_EQUAL(SH_NO_PARSE_ERROR, parse_status);
        CHECK_EQUAL(rec_data->num_cells, ret_num_cells);

        for (int cell_idx = 0; more_scan_elements == TRUE; cell_idx++)
        {
            const ParseTestCellData* cell_data = &(rec_data->cell_data[cell_idx]);
            parse_status = defaultSigHdr->GetCellName(cell_name, cell_name_size,
                                               bus_start_index, rec_index, ws_index, signal_type, more_scan_elements, TRUE);
            CHECK_EQUAL(cell_data->cell_name, cell_name);
            CHECK_EQUAL(cell_data->signal_type, signal_type);
        }
	defaultSigHdr->DisableCache();
    }

    CHECK_EQUAL(1, patLV->GetNumSignalHeadersDefined());
    EV_HeaderId retHeaderId = patLV->GetSignalHeadersId(0);
    CHECK(retHeaderId.Valid());
}

const char* bad_subset_pin_names[] = {
    "BadSubsetPins1",
    "BadSubsetPins2",
    "BadSubsetPins3"
};

const char* non_existent_subset_pin_list = "P32+P04+P08+P12+P16+P20+P24+P28";

const char* bad_subset_pin_lists[] = {
    "P32+P04+P08+P12+P16+P20+P24+P28",          // Contains P32 not in default PinList
    "P01+P05+P09+P13+P33+P21+P25+P29",          // Contains P33 not in default PinList
    "P03+P07+P11+P15+P19+P23+P27+P35"           // Contains P35 not in default PinList

};

const int num_bad_subset_pins = 3;
//
//  Negative test for SubsetPins
//
TEST(SUBSET_PINS_SIGNAL_HEADER_NEGATIVE_TEST)
{
    cout << "SUBSET_PINS_SIGNAL_HEADER_NEGATIVE_TEST" << endl;
    SharedMemory::lock shmLock; // get semaphore to access shared memory

    EVO_TIPattern* tiPattern = static_cast<EVO_TIPattern*>(TR_FindSymbol(pin_list_name, EV_TI_PATTERN));
    EVP_DigitalId digid("D96");
    EV_PatternType patType(UTL_LOGIC_PAT, digid, 0);
    int instance_loc = -1;
    PatternLV* patLV = tiPattern->FindLoadVariationI (0, patType, instance_loc);
    EVP_PinSupportData* pinSupDataPtr = patLV->GetPinSupportData();

    CHECK(tiPattern != NULL);
    CHECK(patLV != NULL);
    CHECK(pinSupDataPtr != NULL);

    CHECK(pinSupDataPtr->SetSubsetPinName(0, bad_subset_pin_names[0]) == true);
    CHECK(pinSupDataPtr->SetSubsetPinPins(0, non_existent_subset_pin_list) == true);

    CHECK_EQUAL(1, pinSupDataPtr->GetNumSubsetPins());
    CHECK(pinSupDataPtr->ResyncPinListData(0) == false);
    EV_HeaderId headerId = pinSupDataPtr->GetSubsetPinSignalHeaderId(0);
    CHECK(headerId.Valid() == false);


    for (int subset_pin_idx = 0; subset_pin_idx < num_bad_subset_pins; subset_pin_idx++)
    {
        CHECK(pinSupDataPtr->SetSubsetPinName(subset_pin_idx, bad_subset_pin_names[subset_pin_idx]) == true);
        CHECK(pinSupDataPtr->SetSubsetPinPins(subset_pin_idx, bad_subset_pin_lists[subset_pin_idx]) == true);
    }

    CHECK_EQUAL(num_bad_subset_pins, pinSupDataPtr->GetNumSubsetPins());
    CHECK(pinSupDataPtr->ResyncPinListData(0) == false);

    for (int subset_pin_idx = num_bad_subset_pins-1; subset_pin_idx >= 0 ; subset_pin_idx--)
    {
        headerId = pinSupDataPtr->GetSubsetPinSignalHeaderId(subset_pin_idx);
        CHECK(headerId.Valid() == false);
        CHECK(pinSupDataPtr->DeleteSubsetPin(subset_pin_idx) == true); // Clean up SubsetPins for next test.
    }

    CHECK_EQUAL(0, pinSupDataPtr->GetNumSubsetPins());
}

const char* subset_pin_names[] = {
    "SubsetPins1",
    "SubsetPins2"
};

const char* subset_pin_lists[] = {
    "ChanB",
    "ChanD"
};

const int num_subset_pins = 2;
const int num_vectors = 2;
const int subset_pin_num_cells = 8;

const SignalTestData subset_pin_sig_header_datas[num_subset_pins][subset_pin_num_cells] = {
    {
        { "P01", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P05", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P09", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P13", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P17", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P21", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P25", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P29", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    },
    {
        { "P03", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P07", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P11", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P15", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P19", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P23", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P27", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P31", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID }
    }
};

const ParseTestRecData subset_pin_sig_header_parse_tests[num_subset_pins][num_vectors] = {
    {
        {  " L01D ZxzX", 8,
            {
                { "L", EV_SIGNAL_HEADER_PIN_REC },
                { "0", EV_SIGNAL_HEADER_PIN_REC },
                { "1", EV_SIGNAL_HEADER_PIN_REC },
                { "D", EV_SIGNAL_HEADER_PIN_REC },

                { "Z", EV_SIGNAL_HEADER_PIN_REC },
                { "x", EV_SIGNAL_HEADER_PIN_REC },
                { "z", EV_SIGNAL_HEADER_PIN_REC },
                { "X", EV_SIGNAL_HEADER_PIN_REC },
            }
        },
        {  " H10R XzxZ", 8,
            {
                { "H", EV_SIGNAL_HEADER_PIN_REC },
                { "1", EV_SIGNAL_HEADER_PIN_REC },
                { "0", EV_SIGNAL_HEADER_PIN_REC },
                { "R", EV_SIGNAL_HEADER_PIN_REC },

                { "X", EV_SIGNAL_HEADER_PIN_REC },
                { "z", EV_SIGNAL_HEADER_PIN_REC },
                { "x", EV_SIGNAL_HEADER_PIN_REC },
                { "Z", EV_SIGNAL_HEADER_PIN_REC },
            }
        }
    },
    {
        {  " ZzXx L0H1", 8,
            {
                { "Z", EV_SIGNAL_HEADER_PIN_REC },
                { "z", EV_SIGNAL_HEADER_PIN_REC },
                { "X", EV_SIGNAL_HEADER_PIN_REC },
                { "x", EV_SIGNAL_HEADER_PIN_REC },

                { "L", EV_SIGNAL_HEADER_PIN_REC },
                { "0", EV_SIGNAL_HEADER_PIN_REC },
                { "H", EV_SIGNAL_HEADER_PIN_REC },
                { "1", EV_SIGNAL_HEADER_PIN_REC },
            }
        },
        {  " zZxX HXL0", 8,
            {
                { "z", EV_SIGNAL_HEADER_PIN_REC },
                { "Z", EV_SIGNAL_HEADER_PIN_REC },
                { "x", EV_SIGNAL_HEADER_PIN_REC },
                { "X", EV_SIGNAL_HEADER_PIN_REC },

                { "H", EV_SIGNAL_HEADER_PIN_REC },
                { "X", EV_SIGNAL_HEADER_PIN_REC },
                { "L", EV_SIGNAL_HEADER_PIN_REC },
                { "0", EV_SIGNAL_HEADER_PIN_REC },
            }
        }
    }
};


//
//  Test to prove that the SubsetPins will generate proper SubsetPinsSignalHeader
//
TEST(SUBSET_PINS_SIGNAL_HEADER_POSITIVE_TEST)
{
    cout << "SUBSET_PINS_SIGNAL_HEADER_POSITIVE_TEST" << endl;
    SharedMemory::lock shmLock; // get semaphore to access shared memory

    EVO_TIPattern* tiPattern = static_cast<EVO_TIPattern*>(TR_FindSymbol(pin_list_name, EV_TI_PATTERN));
    EVP_DigitalId digid("D96");
    EV_PatternType patType(UTL_LOGIC_PAT, digid, 0);
    int instance_loc = -1;
    PatternLV* patLV = tiPattern->FindLoadVariationI (0, patType, instance_loc);
    EVP_PinSupportData* pinSupDataPtr = patLV->GetPinSupportData();

    CHECK(tiPattern != NULL);
    CHECK(patLV != NULL);
    CHECK(pinSupDataPtr != NULL);

    for (int subset_pin_idx = 0; subset_pin_idx < num_subset_pins; subset_pin_idx++)
    {
        CHECK(pinSupDataPtr->SetSubsetPinName(subset_pin_idx, subset_pin_names[subset_pin_idx]) == true);
        CHECK(pinSupDataPtr->SetSubsetPinPins(subset_pin_idx, subset_pin_lists[subset_pin_idx]) == true);
    }

    CHECK_EQUAL(num_subset_pins, pinSupDataPtr->GetNumSubsetPins());
    CHECK(pinSupDataPtr->ResyncPinListData(0) == true);


    CHECK_EQUAL(num_subset_pins, pinSupDataPtr->GetNumSubsetPinSignalHeaders());

    for (int subset_pin_idx = 0; subset_pin_idx < num_subset_pins; subset_pin_idx++)
    {
        const char* subset_pin_name = subset_pin_names[subset_pin_idx];
        const char* subset_pin_list = subset_pin_lists[subset_pin_idx];
        CHECK_EQUAL(subset_pin_name, pinSupDataPtr->GetSubsetPinName(subset_pin_idx));
        CHECK_EQUAL(subset_pin_list, pinSupDataPtr->GetSubsetPinPins(subset_pin_idx));
        EV_HeaderId headerId = pinSupDataPtr->GetSubsetPinSignalHeaderId(subset_pin_idx);
        CHECK(headerId.Valid());
        EVO_SignalHeader* subsetPinSigHdr = headerId.GetHeader();
        CHECK(subsetPinSigHdr != NULL);

        int header_name_len = strlen(pin_list_name) + strlen(subset_pin_name) + 16;
        char* exp_sig_header_name = new char[header_name_len + 1];
        sprintf (exp_sig_header_name, "__DFSEG____%s_%s__sh", EV_NS(pin_list_name), EV_NS(subset_pin_name));
        CHECK_EQUAL(exp_sig_header_name, EV_NS(subsetPinSigHdr->GetName()));
        CHECK_EQUAL(subset_pin_name, EV_NS(subsetPinSigHdr->GetUserName()));
        delete [] exp_sig_header_name;
        CHECK_EQUAL(static_cast<int>(headerId), static_cast<int>(subsetPinSigHdr->GetHeaderId()));

        const SignalTestData* subset_pin_sig_header_data = subset_pin_sig_header_datas[subset_pin_idx];

        CHECK_EQUAL(subset_pin_num_cells, subsetPinSigHdr->GetNumSignals());

        for (int rec_idx = 0; rec_idx < subsetPinSigHdr->GetNumSignals(); rec_idx++)
        {
            const SignalTestData* signal_data = &subset_pin_sig_header_data[rec_idx];
            CHECK_EQUAL(signal_data->name, subsetPinSigHdr->GetSignalNameI(rec_idx));
            CHECK_EQUAL(signal_data->type, subsetPinSigHdr->GetSignalTypeI(rec_idx));
            CHECK_EQUAL(signal_data->radix, subsetPinSigHdr->GetDisplayRadixI(rec_idx));
        }

        const ParseTestRecData* subset_pin_sig_header_parse_test = subset_pin_sig_header_parse_tests[subset_pin_idx];
        int cell_name_size = 40;
        char cell_name[cell_name_size];
        int bus_start_index = -1;
        int rec_index = -1;
        int ws_index = -1;
        int more_scan_elements = TRUE;
        ev_signal_header_type signal_type = EV_SIGNAL_HEADER_NOTHING;

        for (int vec_idx = 0; vec_idx < num_vectors; vec_idx++)
        {
            const ParseTestRecData* rec_data = &subset_pin_sig_header_parse_test[vec_idx];
            int ret_num_cells;
            SignalHeaderParseError parse_status = subsetPinSigHdr->InitializeParsing(rec_data->vector, ret_num_cells);
            CHECK_EQUAL(SH_NO_PARSE_ERROR, parse_status);
            CHECK_EQUAL(rec_data->num_cells, ret_num_cells);

            for (int cell_idx = 0; more_scan_elements == TRUE; cell_idx++)
            {
                const ParseTestCellData* cell_data = &(rec_data->cell_data[cell_idx]);
                parse_status = subsetPinSigHdr->GetCellName(cell_name, cell_name_size,
                                               bus_start_index, rec_index, ws_index, signal_type, more_scan_elements, TRUE);
                CHECK_EQUAL(cell_data->cell_name, cell_name);
                CHECK_EQUAL(cell_data->signal_type, signal_type);
            }
	    subsetPinSigHdr->DisableCache();
        }
    }


    int num_signal_headers_defined = patLV->GetNumSignalHeadersDefined();
    CHECK_EQUAL(num_subset_pins + 1, num_signal_headers_defined);

    for (int header_idx = 0; header_idx < num_signal_headers_defined; header_idx++)
    {
        EV_HeaderId retHeaderId = patLV->GetSignalHeadersId(header_idx);
        CHECK(retHeaderId.Valid());
    }
}

const int num_bad_buses = 6;
const int HEX_RADIX_ID = 16;

const char* non_existent_bus_pin_list = "P03+P07+P40+P11";        // Contains non-existent Pin P40

const char* bad_bus_names[] = {
    "Bus1",
    "Bus2",
    "Bus3",
    "Bus4",
    "Bus5",
    "Bus6"
};

const char* bad_bus_pin_lists[] = {
    "P02+P06+P10+P14+P33",    // Not a Subset of Default PinList
    "P01+P05+P09+P13+P12",    // Not a Subset of SubsetPin1
    "P22+P18+P26+P30",        // Not compatible order with Default PinList
    "P17+P21+P29+P25",        // Not compatible order with SubsetPins1
    "P11+P15+P19+P23",        // Pins do not use the same AliasMap
    "P09+P13+P17+P21"         // Bus overlap with Bus2 and Bus4
};

int bad_bus_radixes[] = {
    HEX_RADIX_ID,
    HEX_RADIX_ID,
    HEX_RADIX_ID,
    HEX_RADIX_ID,
    HEX_RADIX_ID,
    HEX_RADIX_ID
};


TEST(BUS_DEFINITION_SIGNAL_HEADER_NEGATIVE_TEST)
{
    cout << "BUS_DEFINITION_SIGNAL_HEADER_NEGATIVE_TEST" << endl;
    SharedMemory::lock shmLock; // get semaphore to access shared memory

    EVO_TIPattern* tiPattern = static_cast<EVO_TIPattern*>(TR_FindSymbol(pin_list_name, EV_TI_PATTERN));
    EVP_DigitalId digid("D96");
    EV_PatternType patType(UTL_LOGIC_PAT, digid, 0);
    int instance_loc = -1;
    PatternLV* patLV = tiPattern->FindLoadVariationI (0, patType, instance_loc);
    EVP_PinSupportData* pinSupDataPtr = patLV->GetPinSupportData();

    CHECK(tiPattern != NULL);
    CHECK(patLV != NULL);
    CHECK(pinSupDataPtr != NULL);

    CHECK(pinSupDataPtr->SetBusName(0, bad_bus_names[0]) == true);
    CHECK(pinSupDataPtr->SetBusPins(0, non_existent_bus_pin_list) == true);
    CHECK(pinSupDataPtr->SetBusRadix(0, bad_bus_radixes[0]) == true);
    CHECK_EQUAL(bad_bus_names[0], pinSupDataPtr->GetBusName(0));
    CHECK_EQUAL(non_existent_bus_pin_list, pinSupDataPtr->GetBusPins(0));
    CHECK_EQUAL(bad_bus_radixes[0], pinSupDataPtr->GetBusRadix(0));

    CHECK_EQUAL(1, pinSupDataPtr->GetNumBuses());
    CHECK(pinSupDataPtr->ResyncPinListData(0) == false);

    EV_HeaderId headerId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
    CHECK(headerId.Valid() == true);

    for (int bus_idx = 0; bus_idx < num_bad_buses; bus_idx++)
    {
        const char* bus_name = bad_bus_names[bus_idx];
        const char* bus_pin_list = bad_bus_pin_lists[bus_idx];
        int bus_radix = bad_bus_radixes[bus_idx];
        CHECK(pinSupDataPtr->SetBusName(bus_idx, bus_name) == true);
        CHECK(pinSupDataPtr->SetBusPins(bus_idx, bus_pin_list) == true);
        CHECK(pinSupDataPtr->SetBusRadix(bus_idx, bus_radix) == true);
        CHECK_EQUAL(bus_name, pinSupDataPtr->GetBusName(bus_idx));
        CHECK_EQUAL(bus_pin_list, pinSupDataPtr->GetBusPins(bus_idx));
        CHECK_EQUAL(bus_radix, pinSupDataPtr->GetBusRadix(bus_idx));
    }

    CHECK_EQUAL(num_bad_buses, pinSupDataPtr->GetNumBuses());
    CHECK(pinSupDataPtr->ResyncPinListData(0) == false);

    headerId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
    CHECK(headerId.Valid());
    EVO_SignalHeader* defaultSigHdr = headerId.GetHeader();
    CHECK(defaultSigHdr != NULL);

    // Prove that there was no change to the default signal header

    for (int rec_idx = 0; rec_idx < defaultSigHdr->GetNumSignals(); rec_idx++)
    {
        const SignalTestData* signal_data = &default_sig_header_data[rec_idx];
        CHECK_EQUAL(signal_data->name, defaultSigHdr->GetSignalNameI(rec_idx));
        CHECK_EQUAL(signal_data->type, defaultSigHdr->GetSignalTypeI(rec_idx));
        CHECK_EQUAL(signal_data->radix, defaultSigHdr->GetDisplayRadixI(rec_idx));
    }

    // Prove that there was no change to the SubsetPins Signal Headers

    for (int subset_pin_idx = 0; subset_pin_idx < num_subset_pins; subset_pin_idx++)
    {
        EV_HeaderId headerId = pinSupDataPtr->GetSubsetPinSignalHeaderId(subset_pin_idx);
        CHECK(headerId.Valid());
        EVO_SignalHeader* subsetPinSigHdr = headerId.GetHeader();
        CHECK(subsetPinSigHdr != NULL);

        const SignalTestData* subset_pin_sig_header_data = subset_pin_sig_header_datas[subset_pin_idx];

        CHECK_EQUAL(subset_pin_num_cells, subsetPinSigHdr->GetNumSignals());

        for (int rec_idx = 0; rec_idx < subsetPinSigHdr->GetNumSignals(); rec_idx++)
        {
            const SignalTestData* signal_data = &subset_pin_sig_header_data[rec_idx];
            CHECK_EQUAL(signal_data->name, subsetPinSigHdr->GetSignalNameI(rec_idx));
            CHECK_EQUAL(signal_data->type, subsetPinSigHdr->GetSignalTypeI(rec_idx));
            CHECK_EQUAL(signal_data->radix, subsetPinSigHdr->GetDisplayRadixI(rec_idx));
        }
    }

    // Clean up bad buses for next test

    for (int bus_idx = num_bad_buses-1; bus_idx >= 0; bus_idx--)
    {
        CHECK(pinSupDataPtr->DeleteBus(bus_idx) == true);
    }

    CHECK_EQUAL(0, pinSupDataPtr->GetNumBuses());
}



const int num_buses = 6;
const int subset_pin_num_cells_after_buses = 5;

const char* bus_names[] = {
    "Bus1",
    "Bus2",
    "Bus3",
    "Bus4",
    "Bus5",
    "Bus6"
};

const char* bus_pin_lists[] = {
    "ChanC",
    "P01+P05+P09+P13",
    "P17+P21+P25+P29",
    "P19+P23+P27+P31",
    "P00+P04+P08+P12",
    "P16+P20+P24+P28"
};

int bus_radixes[] = {
    HEX_RADIX_ID,
    HEX_RADIX_ID,
    HEX_RADIX_ID,
    HEX_RADIX_ID,
    ALIAS_RADIX_ID,
    BINARY_RADIX_ID
};



const SignalTestData default_sig_hdr_data_after_buses[] = {
    { "Bus5", EV_SIGNAL_HEADER_BUS_REC, ALIAS_RADIX_ID },

    { "Bus6", EV_SIGNAL_HEADER_BUS_REC, BINARY_RADIX_ID },

    { "Bus2", EV_SIGNAL_HEADER_BUS_REC, HEX_RADIX_ID },

    { "Bus3", EV_SIGNAL_HEADER_BUS_REC, HEX_RADIX_ID },

    { "Bus1", EV_SIGNAL_HEADER_BUS_REC, HEX_RADIX_ID },

    { "P03",  EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P07",  EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P11",  EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
    { "P15",  EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },

    { "Bus4", EV_SIGNAL_HEADER_BUS_REC, HEX_RADIX_ID }
};

const struct ParseTestRecData default_sig_hdr_parse_test_after_buses[] = {
    {  " HHLL L0011 L3 zD HA7 zzZz HF", 10,
        {
            { "HHLL", EV_SIGNAL_HEADER_BUS_REC },

            { "L0011", EV_SIGNAL_HEADER_BUS_REC },

            { "L3", EV_SIGNAL_HEADER_BUS_REC },

            { "zD", EV_SIGNAL_HEADER_BUS_REC },

            { "HA7", EV_SIGNAL_HEADER_BUS_REC },

            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "Z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },

            { "HF", EV_SIGNAL_HEADER_BUS_REC }
        }
    },
    {  " 01DX H1010 LB z6 H5C ZzZx H8", 10,
        {
            { "01DX", EV_SIGNAL_HEADER_BUS_REC },

            { "H1010", EV_SIGNAL_HEADER_BUS_REC },

            { "LB", EV_SIGNAL_HEADER_BUS_REC },

            { "z6", EV_SIGNAL_HEADER_BUS_REC },

            { "H5C", EV_SIGNAL_HEADER_BUS_REC },

            { "Z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "Z", EV_SIGNAL_HEADER_PIN_REC },
            { "x", EV_SIGNAL_HEADER_PIN_REC },

            { "H8", EV_SIGNAL_HEADER_BUS_REC }
        }
    }
};


const SignalTestData subset_pin_sig_header_datas_after_buses[num_subset_pins][subset_pin_num_cells_after_buses] = {
    {
        { "Bus2", EV_SIGNAL_HEADER_BUS_REC, HEX_RADIX_ID },

        { "Bus3", EV_SIGNAL_HEADER_BUS_REC, HEX_RADIX_ID },

        { NULL, EV_SIGNAL_HEADER_NOTHING, UNDEFINED_RADIX_ID },
        { NULL, EV_SIGNAL_HEADER_NOTHING, UNDEFINED_RADIX_ID },
        { NULL, EV_SIGNAL_HEADER_NOTHING, UNDEFINED_RADIX_ID }

    },
    {
        { "P03", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P07", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P11", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },
        { "P15", EV_SIGNAL_HEADER_PIN_REC, UNDEFINED_RADIX_ID },

        { "Bus4", EV_SIGNAL_HEADER_BUS_REC, HEX_RADIX_ID },
    }
};

const ParseTestRecData subset_pin_sig_header_parse_tests_after_buses[num_subset_pins][num_vectors] = {
    {
        {  " L5 LB", 2,
            {
                { "L5", EV_SIGNAL_HEADER_BUS_REC },

                { "LB", EV_SIGNAL_HEADER_BUS_REC }
            }
        },
        {  " LD L7", 2,
            {
                { "LD", EV_SIGNAL_HEADER_BUS_REC },

                { "L7", EV_SIGNAL_HEADER_BUS_REC }
            }
        }
    },
    {
        {  " H1L0 H3", 5,
            {
                { "H", EV_SIGNAL_HEADER_PIN_REC },
                { "1", EV_SIGNAL_HEADER_PIN_REC },
                { "L", EV_SIGNAL_HEADER_PIN_REC },
                { "0", EV_SIGNAL_HEADER_PIN_REC },

                { "H3", EV_SIGNAL_HEADER_BUS_REC },
            }
        },
        {  " LZH1 HC", 5,
            {
                { "L", EV_SIGNAL_HEADER_PIN_REC },
                { "Z", EV_SIGNAL_HEADER_PIN_REC },
                { "H", EV_SIGNAL_HEADER_PIN_REC },
                { "1", EV_SIGNAL_HEADER_PIN_REC },

                { "HC", EV_SIGNAL_HEADER_BUS_REC },
            }
        }
    }
};


TEST(BUS_DEFINITION_SIGNAL_HEADER_POSITIVE_TEST)
{
    cout << "BUS_DEFINITION_SIGNAL_HEADER_POSITIVE_TEST" << endl;
    SharedMemory::lock shmLock; // get semaphore to access shared memory

    EVO_TIPattern* tiPattern = static_cast<EVO_TIPattern*>(TR_FindSymbol(pin_list_name, EV_TI_PATTERN));
    EVP_DigitalId digid("D96");
    EV_PatternType patType(UTL_LOGIC_PAT, digid, 0);
    int instance_loc = -1;
    PatternLV* patLV = tiPattern->FindLoadVariationI (0, patType, instance_loc);
    EVP_PinSupportData* pinSupDataPtr = patLV->GetPinSupportData();
    PatternErrorObject* error_ptr = patLV->GetErrorPtr();

    CHECK(tiPattern != NULL);
    CHECK(patLV != NULL);
    CHECK(pinSupDataPtr != NULL);

    bool status = true;

    for (int bus_idx = 0; bus_idx < num_buses; bus_idx++)
    {
        const char* bus_name = bus_names[bus_idx];
        const char* bus_pin_list = bus_pin_lists[bus_idx];
        int bus_radix = bus_radixes[bus_idx];
        CHECK(pinSupDataPtr->SetBusName(bus_idx, bus_name) == true);
        CHECK(pinSupDataPtr->SetBusPins(bus_idx, bus_pin_list) == true);
        CHECK(pinSupDataPtr->SetBusRadix(bus_idx, bus_radix) == true);
        CHECK_EQUAL(bus_name, pinSupDataPtr->GetBusName(bus_idx));
        CHECK_EQUAL(bus_pin_list, pinSupDataPtr->GetBusPins(bus_idx));
        CHECK_EQUAL(bus_radix, pinSupDataPtr->GetBusRadix(bus_idx));
    }

    CHECK_EQUAL(num_buses, pinSupDataPtr->GetNumBuses());

    CHECK(pinSupDataPtr->ResyncPinListData(0) == true);

    EV_HeaderId headerId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
    CHECK(headerId.Valid());
    EVO_SignalHeader* defaultSigHdr = headerId.GetHeader();
    CHECK(defaultSigHdr != NULL);

    defaultSigHdr->EnableCache(error_ptr, false);

    int header_name_len = strlen(pin_list_name) + 23;
    char exp_default_header_name[header_name_len + 1];
    sprintf (exp_default_header_name, "__DFSEG____%s_PinList__sh", pin_list_name);
    CHECK_EQUAL(exp_default_header_name, defaultSigHdr->GetName());
    CHECK_EQUAL("PinList", defaultSigHdr->GetUserName());
    CHECK_EQUAL(static_cast<int>(headerId), static_cast<int>(defaultSigHdr->GetHeaderId()));

    int exp_sig_hdr_num_signals = sizeof(default_sig_hdr_data_after_buses)/sizeof(SignalTestData);
    CHECK_EQUAL(exp_sig_hdr_num_signals, defaultSigHdr->GetNumSignals());


    for (int rec_idx = 0; rec_idx < defaultSigHdr->GetNumSignals(); rec_idx++)
    {
        const SignalTestData* signal_data = &default_sig_hdr_data_after_buses[rec_idx];
        CHECK_EQUAL(signal_data->name, defaultSigHdr->GetSignalNameI(rec_idx));
        CHECK_EQUAL(signal_data->type, defaultSigHdr->GetSignalTypeI(rec_idx));
        CHECK_EQUAL(signal_data->radix, defaultSigHdr->GetDisplayRadixI(rec_idx));
    }

    int cell_name_size = 40;
    char cell_name[cell_name_size];
    int bus_start_index = -1;
    int rec_index = -1;
    int ws_index = -1;
    int more_scan_elements = TRUE;
    ev_signal_header_type signal_type = EV_SIGNAL_HEADER_NOTHING;



    for (int vec_idx = 0; vec_idx < num_vectors; vec_idx++)
    {
        const ParseTestRecData* rec_data = &default_sig_hdr_parse_test_after_buses[vec_idx];
        int ret_num_cells;
        SignalHeaderParseError parse_status = defaultSigHdr->InitializeParsing(rec_data->vector, ret_num_cells);
        CHECK_EQUAL(SH_NO_PARSE_ERROR, parse_status);
        CHECK_EQUAL(rec_data->num_cells, ret_num_cells);

        for (int cell_idx = 0; more_scan_elements == TRUE; cell_idx++)
        {
            const ParseTestCellData* cell_data = &(rec_data->cell_data[cell_idx]);
            parse_status = defaultSigHdr->GetCellName(cell_name, cell_name_size,
                                                      bus_start_index, rec_index, ws_index, signal_type, more_scan_elements, TRUE);
            CHECK_EQUAL(cell_data->cell_name, cell_name);
            CHECK_EQUAL(cell_data->signal_type, signal_type);
        }
	defaultSigHdr->DisableCache();
    }

    for (int subset_pin_idx = 0; subset_pin_idx < num_subset_pins; subset_pin_idx++)
    {
        const char* subset_pin_name = subset_pin_names[subset_pin_idx];
        const char* subset_pin_list = subset_pin_lists[subset_pin_idx];
        CHECK_EQUAL(subset_pin_name, pinSupDataPtr->GetSubsetPinName(subset_pin_idx));
        CHECK_EQUAL(subset_pin_list, pinSupDataPtr->GetSubsetPinPins(subset_pin_idx));
        EV_HeaderId headerId = pinSupDataPtr->GetSubsetPinSignalHeaderId(subset_pin_idx);
        CHECK(headerId.Valid());
        EVO_SignalHeader* subsetPinSigHdr = headerId.GetHeader();
        CHECK(subsetPinSigHdr != NULL);
        subsetPinSigHdr->EnableCache(error_ptr, false);

        int header_name_len = strlen(pin_list_name) + strlen(subset_pin_name) + 16;
        char exp_sig_header_name[header_name_len + 1];
        sprintf (exp_sig_header_name, "__DFSEG____%s_%s__sh", pin_list_name, subset_pin_name);
        CHECK_EQUAL(exp_sig_header_name, subsetPinSigHdr->GetName());
        CHECK_EQUAL(subset_pin_name, subsetPinSigHdr->GetUserName());
        CHECK_EQUAL(static_cast<int>(headerId), static_cast<int>(subsetPinSigHdr->GetHeaderId()));

        const SignalTestData* subset_pin_sig_header_data = subset_pin_sig_header_datas_after_buses[subset_pin_idx];

        for (int rec_idx = 0; rec_idx < subsetPinSigHdr->GetNumSignals(); rec_idx++)
        {
            const SignalTestData* signal_data = &subset_pin_sig_header_data[rec_idx];
            CHECK_EQUAL(signal_data->name, subsetPinSigHdr->GetSignalNameI(rec_idx));
            CHECK_EQUAL(signal_data->type, subsetPinSigHdr->GetSignalTypeI(rec_idx));
            CHECK_EQUAL(signal_data->radix, subsetPinSigHdr->GetDisplayRadixI(rec_idx));
        }

        const ParseTestRecData* subset_pin_sig_header_parse_test = subset_pin_sig_header_parse_tests_after_buses[subset_pin_idx];

        for (int vec_idx = 0; vec_idx < num_vectors; vec_idx++)
        {
            const ParseTestRecData* rec_data = &subset_pin_sig_header_parse_test[vec_idx];
            int ret_num_signals;
            SignalHeaderParseError parse_status = subsetPinSigHdr->InitializeParsing(rec_data->vector, ret_num_signals);
            CHECK_EQUAL(SH_NO_PARSE_ERROR, parse_status);

            for (int cell_idx = 0; more_scan_elements == TRUE; cell_idx++)
            {
                const ParseTestCellData* cell_data = &(rec_data->cell_data[cell_idx]);
                parse_status = subsetPinSigHdr->GetCellName(cell_name, cell_name_size,
                                               bus_start_index, rec_index, ws_index, signal_type, more_scan_elements, TRUE);
                CHECK_EQUAL(cell_data->cell_name, cell_name);
                CHECK_EQUAL(cell_data->signal_type, signal_type);
            }
	    subsetPinSigHdr->DisableCache();
        }
    }
}


const struct ParseTestRecData default_sig_hdr_parse_test_after_buses_2bits[] = {
    {  " 6789 200011011 61B zD 92277 zzZz 9E4", 10,
        {
            { "6789", EV_SIGNAL_HEADER_BUS_REC },

            { "200011011", EV_SIGNAL_HEADER_BUS_REC },

            { "61B", EV_SIGNAL_HEADER_BUS_REC },

            { "zD", EV_SIGNAL_HEADER_BUS_REC },

            { "92277", EV_SIGNAL_HEADER_BUS_REC },

            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "Z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },

            { "9E4", EV_SIGNAL_HEADER_BUS_REC }
        }
    },
    {  " 6879 300100111 727 z6 836C9 ZzZx 8B1", 10,
        {
            { "6879", EV_SIGNAL_HEADER_BUS_REC },

            { "300100111", EV_SIGNAL_HEADER_BUS_REC },

            { "727", EV_SIGNAL_HEADER_BUS_REC },

            { "z6", EV_SIGNAL_HEADER_BUS_REC },

            { "836C9", EV_SIGNAL_HEADER_BUS_REC },

            { "Z", EV_SIGNAL_HEADER_PIN_REC },
            { "z", EV_SIGNAL_HEADER_PIN_REC },
            { "Z", EV_SIGNAL_HEADER_PIN_REC },
            { "x", EV_SIGNAL_HEADER_PIN_REC },

            { "8B1", EV_SIGNAL_HEADER_BUS_REC }
        }
    }
};


const ParseTestRecData subset_pin_sig_header_parse_tests_after_buses_2bits[num_subset_pins][num_vectors] = {
    {
        {  " 6C6 LB", 2,
            {
                { "6C6", EV_SIGNAL_HEADER_BUS_REC },

                { "LB", EV_SIGNAL_HEADER_BUS_REC }
            }
        },
        {  " 66C L7", 2,
            {
                { "66C", EV_SIGNAL_HEADER_BUS_REC },

                { "L7", EV_SIGNAL_HEADER_BUS_REC }
            }
        }
    },
    {
        {  " H1L0 6FA", 5,
            {
                { "H", EV_SIGNAL_HEADER_PIN_REC },
                { "1", EV_SIGNAL_HEADER_PIN_REC },
                { "L", EV_SIGNAL_HEADER_PIN_REC },
                { "0", EV_SIGNAL_HEADER_PIN_REC },

                { "6FA", EV_SIGNAL_HEADER_BUS_REC },
            }
        },
        {  " LZH1 605", 5,
            {
                { "L", EV_SIGNAL_HEADER_PIN_REC },
                { "Z", EV_SIGNAL_HEADER_PIN_REC },
                { "H", EV_SIGNAL_HEADER_PIN_REC },
                { "1", EV_SIGNAL_HEADER_PIN_REC },

                { "605", EV_SIGNAL_HEADER_BUS_REC }
            }
        }
    }
};


TEST(BUS_DEFINITION_SIGNAL_HEADER_2BITS_POSITIVE_TEST)
{
    cout << "BUS_DEFINITION_SIGNAL_HEADER_2BITS_POSITIVE_TEST" << endl;
    SharedMemory::lock shmLock; // get semaphore to access shared memory

    EVO_TIPattern* tiPattern = static_cast<EVO_TIPattern*>(TR_FindSymbol(pin_list_name, EV_TI_PATTERN));
    EVP_DigitalId digid("D96");
    EV_PatternType patType(UTL_LOGIC_PAT, digid, 0);
    int instance_loc = -1;
    PatternLV* patLV = tiPattern->FindLoadVariationI (0, patType, instance_loc);
    EVP_PinSupportData* pinSupDataPtr = patLV->GetPinSupportData();
    PatternErrorObject* error_ptr = patLV->GetErrorPtr();

    CHECK(tiPattern != NULL);
    CHECK(patLV != NULL);
    CHECK(pinSupDataPtr != NULL);

    CHECK_EQUAL(num_buses, pinSupDataPtr->GetNumBuses());

    bool status = true;

    EV_HeaderId headerId = pinSupDataPtr->GetDefaultPinListSignalHeaderId();
    CHECK(headerId.Valid());
    EVO_SignalHeader* defaultSigHdr = headerId.GetHeader();
    CHECK(defaultSigHdr != NULL);

    //defaultSigHdr->EnableCache(error_ptr, false);

    int header_name_len = strlen(pin_list_name) + 23;
    char exp_default_header_name[header_name_len + 1];
    sprintf (exp_default_header_name, "__DFSEG____%s_PinList__sh", pin_list_name);
    CHECK_EQUAL(exp_default_header_name, defaultSigHdr->GetName());
    CHECK_EQUAL("PinList", defaultSigHdr->GetUserName());
    CHECK_EQUAL(static_cast<int>(headerId), static_cast<int>(defaultSigHdr->GetHeaderId()));

    int exp_sig_hdr_num_signals = sizeof(default_sig_hdr_data_after_buses)/sizeof(SignalTestData);
    CHECK_EQUAL(exp_sig_hdr_num_signals, defaultSigHdr->GetNumSignals());


    for (int rec_idx = 0; rec_idx < defaultSigHdr->GetNumSignals(); rec_idx++)
    {
        const SignalTestData* signal_data = &default_sig_hdr_data_after_buses[rec_idx];
        CHECK_EQUAL(signal_data->name, defaultSigHdr->GetSignalNameI(rec_idx));
        CHECK_EQUAL(signal_data->type, defaultSigHdr->GetSignalTypeI(rec_idx));
        CHECK_EQUAL(signal_data->radix, defaultSigHdr->GetDisplayRadixI(rec_idx));
    }

    int cell_name_size = 40;
    char cell_name[cell_name_size];
    int bus_start_index = -1;
    int rec_index = -1;
    int ws_index = -1;
    int more_scan_elements = TRUE;
    ev_signal_header_type signal_type = EV_SIGNAL_HEADER_NOTHING;



    for (int vec_idx = 0; vec_idx < num_vectors; vec_idx++)
    {
        const ParseTestRecData* rec_data = &default_sig_hdr_parse_test_after_buses_2bits[vec_idx];
        int ret_num_cells;
        SignalHeaderParseError parse_status = defaultSigHdr->InitializeParsing(rec_data->vector, ret_num_cells);
        CHECK_EQUAL(SH_NO_PARSE_ERROR, parse_status);
        CHECK_EQUAL(rec_data->num_cells, ret_num_cells);

        for (int cell_idx = 0; more_scan_elements == TRUE; cell_idx++)
        {
            const ParseTestCellData* cell_data = &(rec_data->cell_data[cell_idx]);
            parse_status = defaultSigHdr->GetCellName(cell_name, cell_name_size,
                                                      bus_start_index, rec_index, ws_index, signal_type, more_scan_elements, TRUE);
            CHECK_EQUAL(cell_data->cell_name, cell_name);
            CHECK_EQUAL(cell_data->signal_type, signal_type);
        }
	defaultSigHdr->DisableCache();
    }

    for (int subset_pin_idx = 0; subset_pin_idx < num_subset_pins; subset_pin_idx++)
    {
        const char* subset_pin_name = subset_pin_names[subset_pin_idx];
        const char* subset_pin_list = subset_pin_lists[subset_pin_idx];
        CHECK_EQUAL(subset_pin_name, pinSupDataPtr->GetSubsetPinName(subset_pin_idx));
        CHECK_EQUAL(subset_pin_list, pinSupDataPtr->GetSubsetPinPins(subset_pin_idx));
        EV_HeaderId headerId = pinSupDataPtr->GetSubsetPinSignalHeaderId(subset_pin_idx);
        CHECK(headerId.Valid());
        EVO_SignalHeader* subsetPinSigHdr = headerId.GetHeader();
        CHECK(subsetPinSigHdr != NULL);

        int header_name_len = strlen(pin_list_name) + strlen(subset_pin_name) + 16;
        char exp_sig_header_name[header_name_len + 1];
        sprintf (exp_sig_header_name, "__DFSEG____%s_%s__sh", pin_list_name, subset_pin_name);
        CHECK_EQUAL(exp_sig_header_name, subsetPinSigHdr->GetName());
        CHECK_EQUAL(subset_pin_name, subsetPinSigHdr->GetUserName());
        CHECK_EQUAL(static_cast<int>(headerId), static_cast<int>(subsetPinSigHdr->GetHeaderId()));

        const SignalTestData* subset_pin_sig_header_data = subset_pin_sig_header_datas_after_buses[subset_pin_idx];

        for (int rec_idx = 0; rec_idx < subsetPinSigHdr->GetNumSignals(); rec_idx++)
        {
            const SignalTestData* signal_data = &subset_pin_sig_header_data[rec_idx];
            CHECK_EQUAL(signal_data->name, subsetPinSigHdr->GetSignalNameI(rec_idx));
            CHECK_EQUAL(signal_data->type, subsetPinSigHdr->GetSignalTypeI(rec_idx));
            CHECK_EQUAL(signal_data->radix, subsetPinSigHdr->GetDisplayRadixI(rec_idx));
        }

        const ParseTestRecData* subset_pin_sig_header_parse_test = subset_pin_sig_header_parse_tests_after_buses_2bits[subset_pin_idx];

        for (int vec_idx = 0; vec_idx < num_vectors; vec_idx++)
        {
            const ParseTestRecData* rec_data = &subset_pin_sig_header_parse_test[vec_idx];
            int ret_num_signals;
            SignalHeaderParseError parse_status = subsetPinSigHdr->InitializeParsing(rec_data->vector, ret_num_signals);
            CHECK_EQUAL(SH_NO_PARSE_ERROR, parse_status);

            for (int cell_idx = 0; more_scan_elements == TRUE; cell_idx++)
            {
                const ParseTestCellData* cell_data = &(rec_data->cell_data[cell_idx]);
                parse_status = subsetPinSigHdr->GetCellName(cell_name, cell_name_size,
                                               bus_start_index, rec_index, ws_index, signal_type, more_scan_elements, TRUE);
                CHECK_EQUAL(cell_data->cell_name, cell_name);
                CHECK_EQUAL(cell_data->signal_type, signal_type);
            }
	    subsetPinSigHdr->DisableCache();
        }
    }
}


//
// This test will attempt to create some buses that are illegal. It verifies two error checks
// First that you don't try to assigne a radix other than ascii to a bus containing pins with
// data ratio > 1. This is not supported.
// Second, it check to see that pins with different data ratios are not mixed within the same bus.
TEST(SignalHeaderDataRatioNegative)
{
    const char* pin_list = "ChanA+ChanB+ChanC+ChanD";
    //
    // Now lets create a new pattern in a new namespace. The header fields should be
    // editable so we can create busses without error.
    EVO_PatSetup* newPatSetup = new (BASE_SHMINFO) EVO_PatSetup("myNewPatSetup", "myNewNamespace");
    newPatSetup->SetDefaultSourcePath(".");
    newPatSetup->SetDefaultBinaryPath(".");
    newPatSetup->CreatePattern (0, "myNewPattern", "Logic", pin_list, "LTXC_DigMap", "D96");
    EVO_TIPattern *vpat2 = (EVO_TIPattern*) TR_FindSymbol ( "myNewPattern", EV_TI_PATTERN);
    CHECK(vpat2 != NULL); 
    if (!vpat2) return;
    
    PatternLV* generic_patlv2 = vpat2->GetGenericPatternLVI(0);
    CHECK(generic_patlv2 != NULL); 
    if (!generic_patlv2) return;

    //
    // The pin support data is our interface to create new busses
    EVP_PinSupportData* pinSupDataPtr = generic_patlv2->GetPinSupportData();
    CHECK(pinSupDataPtr);
    if (!pinSupDataPtr) return;

    //
    // Add data ratios to the pin support structure
    pinSupDataPtr->InsertDataRatio(0);
    pinSupDataPtr->SetDataRatioValue(0, 2);
    pinSupDataPtr->SetDataRatioPins(0, "P00+P04+P08+P12");
    pinSupDataPtr->ResyncPerPinData();
    
    //
    // Create a radix 16 bus on data ratios 2 pins
    CHECK(pinSupDataPtr->SetBusName(0, "badDataRatioRadixBus") == true);
    CHECK(pinSupDataPtr->SetBusPins(0, "P00+P04+P08+P12") == true);
    CHECK(pinSupDataPtr->SetBusRadix(0, 16) == true);
    CHECK(pinSupDataPtr->ResyncPinListData(0) == false);

    //
    // Create a bus containing data ratio 1 and data ratio 2 pins.
    CHECK(pinSupDataPtr->SetBusName(0, "badDataRatioCompinationBus") == true);
    CHECK(pinSupDataPtr->SetBusPins(0, "P00+P04+P08+P12+P16") == true);
    CHECK(pinSupDataPtr->SetBusRadix(0, 1) == true);
    CHECK(pinSupDataPtr->ResyncPinListData(0) == false);
}


// *****************************************************************************


LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("BusDefinition.uno", PreSetup, PostSetup)


