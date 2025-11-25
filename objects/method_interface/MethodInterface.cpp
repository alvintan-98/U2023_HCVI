//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: MethodInterface.cpp
// Created: Aug 15, 2007
// Description:
//   Static instances of these classes are generated my the Unison compiler
//   when it finds Unison compatible test method, functiona and procedures
//   in the user's source code.  They are simple wrappers that create our actual
//   internal mid/method classes.  We did this extra layer to help insulate our
//   implementation details from the user's visibility.
//

#include <sstream>
#include <Shmptr.hxx>
#include <MethodInterface.h>
#include <typeinfo>
#include <UTL_MidData.h>
#include <ExternalVarSupport.h>
#include <SaveException.h>
#include <string>

using namespace UTL;

TMFamilyData::TMFamilyData(const char *nm, Instantiator instantiator, 
                           const char *dateTime, const char *fname)
: TMFamilyData(nm, nullptr, instantiator, false, dateTime, fname)
{
}

TMFamilyData::TMFamilyData(const char *classname, const char *methodname, 
                           Instantiator instantiator, const char *dateTime,
                           const char *fname)
: TMFamilyData(classname, methodname, instantiator, false, dateTime, fname)
{
}


TMFamilyData::TMFamilyData(const char *nm, Instantiator instantiator, bool sureTest, 
                           const char *dateTime, const char *fname)
: TMFamilyData(nm, nullptr, instantiator, sureTest, dateTime, fname)
{
}

TMFamilyData::TMFamilyData(const char *classname, const char *methodname, 
                           Instantiator instantiator, bool sureTest, const char *dateTime,
                           const char *fname)
{
  try {
    UTL_TMMidData *midData = nullptr;
    if (methodname)
        midData = new UTL_TMMidData(classname ,methodname, instantiator, 
                                               dateTime, fname);
    else
        midData = new UTL_TMMidData(classname, instantiator, dateTime, fname);

    handle = midData->GetTableIndex();
    midData->SetIsSureTest(sureTest);
  }
  catch (std::exception &e) {
    SaveException::store(e);
  }
  catch (...) {
    std::ostringstream strm;
    strm << "while constructing '" << classname << "'";
    SaveException::store(strm.str());
  }
}


TMFamilyData::~TMFamilyData()
{
  // this destruction does not need shared memory, but this is how we can determine
  // if we are destructing 1) in a running session via a library unload/reload --
  // shared memory will be mapped in that case and we want to do the deletion)
  // or 2) when the process is exiting -- shared memory will have already been
  // unmapped and we do not want to delete the mid data because the static table that 
  // contains the mids could be gone already.
  if (EV_SharedMemory::IsMapped())
    delete UTL_MidData::GetMid(handle);
}


FunctionData::FunctionData(const char *nm, const char *rType, int nParams,
                           ParamData *params, ExecFunction fptr, const char *dateTime,
                           const char *fname, int line)
{
  UTL_FDMidData *midData =
    new UTL_FDMidData(nm, rType, NULL, nParams, params, fptr, dateTime, fname, line);
  handle = midData->GetTableIndex();
}


FunctionData::FunctionData(const char *nm, const char *rType, const char *attributes,
                           int nParams, ParamData *params, ExecFunction fptr, 
                           const char *dateTime, const char *fname, int line)
{
  UTL_FDMidData *midData =
    new UTL_FDMidData(nm, rType, attributes, nParams, params, fptr, dateTime, fname, line);
  handle = midData->GetTableIndex();
}


FunctionData::~FunctionData()
{
  // this destruction does not need shared memory, but this is how we can determine
  // if we are destructing 1) in a running session via a library unload/reload --
  // shared memory will be mapped in that case and we want to do the deletion)
  // or 2) when the process is exiting -- shared memory will have already been
  // unmapped and we do not want to delete the mid data because the static table that 
  // contains the mids could be gone already.
  if (EV_SharedMemory::IsMapped())
    delete UTL_MidData::GetMid(handle);
}


EnumData::EnumData(const char *enumName, const type_info *tInfo,
                   int numValues, const EnumData::EnumValue *values,
                   const char *filename, int line, bool forExpr)
    : handle(-1)
{
    if (forExpr)
    {
        UTL_EnumMidData *midData = 
            new UTL_EnumMidData(enumName, tInfo, numValues, values, filename, line);
        handle = midData->GetTableIndex();
    }

    // Enum SV support:
    std::vector<EnumData::EnumValue> valuesVector;
    valuesVector.assign(values, values + numValues);
    UTL_SV_Helpers::AddEnum(enumName, tInfo, valuesVector);
}


EnumData::~EnumData()
{
  // this destruction does not need shared memory, but this is how we can determine
  // if we are destructing 1) in a running session via a library unload/reload --
  // shared memory will be mapped in that case and we want to do the deletion)
  // or 2) when the process is exiting -- shared memory will have already been
  // unmapped and we do not want to delete the mid data because the static table that 
  // contains the mids could be gone already.
  if (EV_SharedMemory::IsMapped() && handle >= 0)
    delete UTL_MidData::GetMid(handle);
}


DatalogMethodData::DatalogMethodData(const char *methodname, 
				     Instantiator instantiator,
				     const char *dateTime, const char *filename)
{
    UTL_DatalogMethodMidData *midData = new UTL_DatalogMethodMidData(methodname, instantiator, dateTime, filename);
    handle = midData->GetTableIndex();
}


DatalogMethodData::~DatalogMethodData()
{
  if (EV_SharedMemory::IsMapped())
    delete UTL_MidData::GetMid(handle);
}

