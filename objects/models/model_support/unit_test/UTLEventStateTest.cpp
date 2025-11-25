////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "UTLWaveformSupport.h"

//-----------------------------------------------------------------------------
TEST(GetEntryStates)
{
  UTLEventState::NameList names;
  UTLEventState::GetEntryStates(names);        // full names
  CHECK_EQUAL(3,                 names.size());
  CHECK_EQUAL("DriveOff",        names[0]);
  CHECK_EQUAL("DriveOn",         names[1]);
  CHECK_EQUAL("UnknownPrevious", names[2]);

  UTLEventState::GetEntryStates(names, false); // short names
  CHECK_EQUAL(3,                 names.size());
  CHECK_EQUAL("Off",             names[0]);
  CHECK_EQUAL("On",              names[1]);
  CHECK_EQUAL("UnknownPrevious", names[2]);

  // numData = 0: all entry state data number is 0 
  UTLEventState::NameList names2;
  UTLEventState::GetEntryStates(names2, false, 0);
  CHECK_EQUAL(names.size(),      names2.size());
  CHECK_EQUAL(names[0],          names2[0]);
  CHECK_EQUAL(names[1],          names2[1]);
  CHECK_EQUAL(names[2],          names2[2]);
}

//-----------------------------------------------------------------------------
TEST(GetDriveStates)
{
  UTLEventState::NameList names;
  UTLEventState::GetDriveStates(names);           // full names
  CHECK_EQUAL(10,              names.size());
  CHECK_EQUAL("DriveData",     names[0]);
  CHECK_EQUAL("DriveData2",    names[1]);
  CHECK_EQUAL("DriveData2Not", names[2]);
  CHECK_EQUAL("DriveData3",    names[3]);
  CHECK_EQUAL("DriveData3Not", names[4]);
  CHECK_EQUAL("DriveDataNot",  names[5]);
  CHECK_EQUAL("DriveHigh",     names[6]);
  CHECK_EQUAL("DriveLow",      names[7]);
  CHECK_EQUAL("DriveOff",      names[8]);
  CHECK_EQUAL("DriveOn",       names[9]);

  UTLEventState::GetDriveStates(names, false);    // short names
  CHECK_EQUAL(10,              names.size());
  CHECK_EQUAL("Data",          names[0]);
  CHECK_EQUAL("Data2",         names[1]);
  CHECK_EQUAL("Data2Not",      names[2]);
  CHECK_EQUAL("Data3",         names[3]);
  CHECK_EQUAL("Data3Not",      names[4]);
  CHECK_EQUAL("DataNot",       names[5]);
  CHECK_EQUAL("High",          names[6]);
  CHECK_EQUAL("Low",           names[7]);
  CHECK_EQUAL("Off",           names[8]);
  CHECK_EQUAL("On",            names[9]);

  UTLEventState::GetDriveStates(names, false, 2); // numData = 2
  CHECK_EQUAL(8,               names.size());
  CHECK_EQUAL("Data",          names[0]);
  CHECK_EQUAL("Data2",         names[1]);
  CHECK_EQUAL("Data2Not",      names[2]);
  CHECK_EQUAL("DataNot",       names[3]);
  CHECK_EQUAL("High",          names[4]);
  CHECK_EQUAL("Low",           names[5]);
  CHECK_EQUAL("Off",           names[6]);
  CHECK_EQUAL("On",            names[7]);
}

//-----------------------------------------------------------------------------
TEST(GetCompareStates)
{
  UTLEventState::NameList names;
  UTLEventState::GetCompareStates(names);           // full names
  CHECK_EQUAL(19,                 names.size());
  CHECK_EQUAL("CompareClose",     names[0]);
  CHECK_EQUAL("CompareData",      names[1]);
  CHECK_EQUAL("CompareData2",     names[2]);
  CHECK_EQUAL("CompareData2Not",  names[3]);
  CHECK_EQUAL("CompareData3",     names[4]);
  CHECK_EQUAL("CompareData3Not",  names[5]);
  CHECK_EQUAL("CompareDataNot",   names[6]);
  CHECK_EQUAL("CompareFloat",     names[7]);
  CHECK_EQUAL("CompareHigh",      names[8]);
  CHECK_EQUAL("CompareLow",       names[9]);
  CHECK_EQUAL("CompareOpenData",  names[10]);
  CHECK_EQUAL("CompareOpenData2", names[11]);
  CHECK_EQUAL("CompareOpenFloat", names[12]);
  CHECK_EQUAL("CompareOpenHigh",  names[13]);
  CHECK_EQUAL("CompareOpenLow",   names[14]);
  CHECK_EQUAL("CompareOpenValid", names[15]);
  CHECK_EQUAL("CompareValid",     names[16]);
  CHECK_EQUAL("DriveOff",         names[17]);
  CHECK_EQUAL("DriveOn",          names[18]);

  UTLEventState::GetCompareStates(names, false);    // short names
  CHECK_EQUAL(19,                 names.size());
  CHECK_EQUAL("Close",            names[0]);
  CHECK_EQUAL("Data",             names[1]);
  CHECK_EQUAL("Data2",            names[2]);
  CHECK_EQUAL("Data2Not",         names[3]);
  CHECK_EQUAL("Data3",            names[4]);
  CHECK_EQUAL("Data3Not",         names[5]);
  CHECK_EQUAL("DataNot",          names[6]);
  CHECK_EQUAL("Float",            names[7]);
  CHECK_EQUAL("High",             names[8]);
  CHECK_EQUAL("Low",              names[9]);
  CHECK_EQUAL("Off",              names[10]);
  CHECK_EQUAL("On",               names[11]);
  CHECK_EQUAL("OpenData",         names[12]);
  CHECK_EQUAL("OpenData2",        names[13]);
  CHECK_EQUAL("OpenFloat",        names[14]);
  CHECK_EQUAL("OpenHigh",         names[15]);
  CHECK_EQUAL("OpenLow",          names[16]);
  CHECK_EQUAL("OpenValid",        names[17]);
  CHECK_EQUAL("Valid",            names[18]);

  UTLEventState::GetCompareStates(names, false, 1); // numData = 1
  CHECK_EQUAL(14,                 names.size());
  CHECK_EQUAL("Close",            names[0]);
  CHECK_EQUAL("Data",             names[1]);
  CHECK_EQUAL("DataNot",          names[2]);
  CHECK_EQUAL("Float",            names[3]);
  CHECK_EQUAL("High",             names[4]);
  CHECK_EQUAL("Low",              names[5]);
  CHECK_EQUAL("Off",              names[6]);
  CHECK_EQUAL("On",               names[7]);
  CHECK_EQUAL("OpenData",         names[8]);
  CHECK_EQUAL("OpenFloat",        names[9]);
  CHECK_EQUAL("OpenHigh",         names[10]);
  CHECK_EQUAL("OpenLow",          names[11]);
  CHECK_EQUAL("OpenValid",        names[12]);
  CHECK_EQUAL("Valid",            names[13]);
}

//-----------------------------------------------------------------------------
TEST(NameToState)
{
  // full names

  CHECK_EQUAL(UTL_XCARE,        UTLEventState::NameToState("UnknownPrevious"));
  CHECK_EQUAL(UTL_DR_P,         UTLEventState::NameToState("DriveOn"));
  CHECK_EQUAL(UTL_DR_OFF,       UTLEventState::NameToState("DriveOff"));

  CHECK_EQUAL(UTL_DR_D,         UTLEventState::NameToState("DriveData"));
  CHECK_EQUAL(UTL_DR_DNOT,      UTLEventState::NameToState("DriveDataNot"));
  CHECK_EQUAL(UTL_DR_D2,        UTLEventState::NameToState("DriveData2"));
  CHECK_EQUAL(UTL_DR_D2_NOT,    UTLEventState::NameToState("DriveData2Not"));
  CHECK_EQUAL(UTL_DR_D3,        UTLEventState::NameToState("DriveData3"));
  CHECK_EQUAL(UTL_DR_D3_NOT,    UTLEventState::NameToState("DriveData3Not"));
  CHECK_EQUAL(UTL_DR_H,         UTLEventState::NameToState("DriveHigh"));
  CHECK_EQUAL(UTL_DR_L,         UTLEventState::NameToState("DriveLow"));
  CHECK_EQUAL(UTL_DR_P,         UTLEventState::NameToState("DriveOn"));
  CHECK_EQUAL(UTL_DR_OFF,       UTLEventState::NameToState("DriveOff"));

  CHECK_EQUAL(UTL_CP_CLOSE_D,   UTLEventState::NameToState("CompareClose"));
  CHECK_EQUAL(UTL_CP_D,         UTLEventState::NameToState("CompareData"));
  CHECK_EQUAL(UTL_CP_DNOT,      UTLEventState::NameToState("CompareDataNot"));
  CHECK_EQUAL(UTL_CP_D2,        UTLEventState::NameToState("CompareData2"));
  CHECK_EQUAL(UTL_CP_D2_NOT,    UTLEventState::NameToState("CompareData2Not"));
  CHECK_EQUAL(UTL_CP_D3,        UTLEventState::NameToState("CompareData3"));
  CHECK_EQUAL(UTL_CP_D3_NOT,    UTLEventState::NameToState("CompareData3Not"));
  CHECK_EQUAL(UTL_CP_F,         UTLEventState::NameToState("CompareFloat"));
  CHECK_EQUAL(UTL_CP_H,         UTLEventState::NameToState("CompareHigh"));
  CHECK_EQUAL(UTL_CP_L,         UTLEventState::NameToState("CompareLow"));
  CHECK_EQUAL(UTL_CP_OPEN_D,    UTLEventState::NameToState("CompareOpenData"));
  CHECK_EQUAL(UTL_CP_OPEN_D2,   UTLEventState::NameToState("CompareOpenData2"));
  CHECK_EQUAL(UTL_CP_OPEN_F,    UTLEventState::NameToState("CompareOpenFloat"));
  CHECK_EQUAL(UTL_CP_OPEN_H,    UTLEventState::NameToState("CompareOpenHigh"));
  CHECK_EQUAL(UTL_CP_OPEN_L,    UTLEventState::NameToState("CompareOpenLow"));
  CHECK_EQUAL(UTL_CP_OPEN_FNOT, UTLEventState::NameToState("CompareOpenValid"));
  CHECK_EQUAL(UTL_CP_FNOT,      UTLEventState::NameToState("CompareValid"));

  // drive short names
  CHECK_EQUAL(UTL_XCARE,        UTLEventState::NameToState("UnknownPrevious", UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_P,         UTLEventState::NameToState("On",              UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_OFF,       UTLEventState::NameToState("Off",             UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_D,         UTLEventState::NameToState("Data",            UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_DNOT,      UTLEventState::NameToState("DataNot",         UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_D2,        UTLEventState::NameToState("Data2",           UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_D2_NOT,    UTLEventState::NameToState("Data2Not",        UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_D3,        UTLEventState::NameToState("Data3",           UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_D3_NOT,    UTLEventState::NameToState("Data3Not",        UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_H,         UTLEventState::NameToState("High",            UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_L,         UTLEventState::NameToState("Low",             UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_P,         UTLEventState::NameToState("On",              UTL_DriveWFType));
  CHECK_EQUAL(UTL_DR_OFF,       UTLEventState::NameToState("Off",             UTL_DriveWFType));

  // compare short names
  CHECK_EQUAL(UTL_XCARE,        UTLEventState::NameToState("UnknownPrevious", UTL_CompareWFType));
  CHECK_EQUAL(UTL_DR_P,         UTLEventState::NameToState("On",              UTL_CompareWFType));
  CHECK_EQUAL(UTL_DR_OFF,       UTLEventState::NameToState("Off",             UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_CLOSE_D,   UTLEventState::NameToState("Close",           UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_D,         UTLEventState::NameToState("Data",            UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_DNOT,      UTLEventState::NameToState("DataNot",         UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_D2,        UTLEventState::NameToState("Data2",           UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_D2_NOT,    UTLEventState::NameToState("Data2Not",        UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_D3,        UTLEventState::NameToState("Data3",           UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_D3_NOT,    UTLEventState::NameToState("Data3Not",        UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_F,         UTLEventState::NameToState("Float",           UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_H,         UTLEventState::NameToState("High",            UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_L,         UTLEventState::NameToState("Low",             UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_OPEN_D,    UTLEventState::NameToState("OpenData",        UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_OPEN_D2,   UTLEventState::NameToState("OpenData2",       UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_OPEN_F,    UTLEventState::NameToState("OpenFloat",       UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_OPEN_H,    UTLEventState::NameToState("OpenHigh",        UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_OPEN_L,    UTLEventState::NameToState("OpenLow",         UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_OPEN_FNOT, UTLEventState::NameToState("OpenValid",       UTL_CompareWFType));
  CHECK_EQUAL(UTL_CP_FNOT,      UTLEventState::NameToState("Valid",           UTL_CompareWFType));
}

//-----------------------------------------------------------------------------
TEST(DataNum)
{
  CHECK_EQUAL( 0, UTLEventState::DataNum(UTL_DR_P));
  CHECK_EQUAL( 1, UTLEventState::DataNum(UTL_DR_D));
  CHECK_EQUAL( 2, UTLEventState::DataNum(UTL_CP_OPEN_D2));
  CHECK_EQUAL( 3, UTLEventState::DataNum(UTL_CP_D3));
  CHECK_EQUAL(-1, UTLEventState::DataNum(UTL_CP_D_HOLD)); // invalid
}


SIMPLE_RUN_ALL()
