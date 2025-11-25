/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////////////////
//
//	DATABUFF APPS GENERIC DRIVER 
//
/////////////////////////////////////////////////////////////////////////////////////////////////
#include "DATABUFF.h"
#include "UnisonDriver.h"
#include "UTLDatabuffSupport.h"
#include "UTLWaitTimeCollector.h"

namespace UTL {
  //-------------------------------------------------------------------------------------------------
  // DATABUFF Class Singleton - It is through this singleton instance that user accesses all driver methods.
  //-------------------------------------------------------------------------------------------------
  UTL_DATABUFF DATABUFF; // useless since all methods are static be still define for completeness
}

//-------------------------------------------------------------------------------------------------
// Static pointers to manager instances
//-------------------------------------------------------------------------------------------------
extern UTL_PROPERTY_MANAGER *databuffPM;

//-----------------------------------------------------------------------------------------------//
//------------------------ Start of DATABUFF Application Programming Interface ------------------//
//-----------------------------------------------------------------------------------------------//

//-------------------------------------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------------------------------------
UTL_DATABUFF::UTL_DATABUFF(void) 
{
}

//-------------------------------------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------------------------------------
UTL_DATABUFF::~UTL_DATABUFF() 
{
}

//-------------------------------------------------------------------------------------------------
// Global Control Databuff APIs
//-------------------------------------------------------------------------------------------------
void UTL_DATABUFF::Create(const StringS &BufName, const DatabuffDataTypeS &DataType)
{
  // const_cast ok because DataType is not used as a return here. DataType is used as a return in GetDataType only
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_CREATE_COMMAND_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, const_cast<DatabuffDataTypeS &>(DataType), UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

void UTL_DATABUFF::Delete(const StringS &BufName)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_DELETE_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

void UTL_DATABUFF::ReleaseStorage(const StringS &BufName)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_RELEASE_STORAGE_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

void UTL_DATABUFF::ReenableExecution(const StringS &BufName)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_REENABLE_EXECUTION_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

BoolS UTL_DATABUFF::IsInContext(const StringS &BufName)
{
  BoolS isInContext;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_IS_IN_CONTEXT_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, isInContext, UTL_VOID, UTL_VOID));
  return isInContext;
}

StringS1D UTL_DATABUFF::GetNames(const BoolS &All)
{
  StringS1D returnList;
  // All: const_cast ok because it is not used as a return here.
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_GET_NAMES_TASK, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, returnList, const_cast<BoolS &>(All), UTL_VOID, UTL_VOID));
  return returnList;
}

void UTL_DATABUFF::SetAttribute(const StringS &BufName, const StringS &AttributeName, const StringS &AttributeValue)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_SET_ATTRIBUTE_TASK, BufName, AttributeName, AttributeValue, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

StringS UTL_DATABUFF::GetAttribute(const StringS &BufName, const StringS &AttributeName)
{
  StringS returnVal("");
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_GET_ATTRIBUTE_TASK, BufName, AttributeName, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, returnVal, UTL_VOID));
  return returnVal;
}

void UTL_DATABUFF::AssignExecObject(const StringS &BufName, const StringS &ExecObjName, const DatabuffExecModeS &ExecMode)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_ASSIGN_EXEC_OBJECT_TASK, BufName, ExecObjName, UTL_VOID, UTL_VOID, UTL_VOID, ExecMode, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

StringS UTL_DATABUFF::GetAssignedExecObject(const StringS &BufName)
{
  StringS returnVal;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_GET_ASSIGNED_EXEC_OBJECT_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, returnVal, UTL_VOID));
  return returnVal;
}

//-------------------------------------------------------------------------------------------------
// Global Control APIs
//-------------------------------------------------------------------------------------------------

// IsDataComplete
BoolS UTL_DATABUFF::IsDataComplete(const StringS &BufName)
{
  BoolS isDataComplete;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_IS_DATA_COMPLETE_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, isDataComplete, UTL_VOID, UTL_VOID));
  return isDataComplete; 
}

BoolM UTL_DATABUFF::IsDataComplete(const StringS &BufName, const PinM &Pin)
{
  BoolM isDataComplete;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_COMMAND, Pin, UTL_DATABUFF_PINM_COMMAND_STRUCT(UTL_DATABUFF_IS_DATA_COMPLETE_TASK, BufName, UTL_VOID, UTL_VOID, isDataComplete, UTL_VOID));
  return isDataComplete; 
}

BoolM1D UTL_DATABUFF::IsDataComplete(const StringS &BufName, const PinML &Pins)
{
  BoolM1D isDataComplete;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_COMMAND, Pins, UTL_DATABUFF_PINML_COMMAND_STRUCT(UTL_DATABUFF_IS_DATA_COMPLETE_TASK, BufName, UTL_VOID, UTL_VOID, isDataComplete, UTL_VOID));
  return isDataComplete; 
}

// WaitForData
UnsignedS UTL_DATABUFF::WaitForData(StringS const &BufName, FloatS const &Timeout, UnsignedS const &Size)
{
  UnsignedS availableDataSize(Size);
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_WAIT_FOR_DATA_TASK, BufName, UTL_VOID, UTL_VOID, Timeout, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, availableDataSize));
  return availableDataSize;
}

UnsignedM UTL_DATABUFF::WaitForData(StringS const &BufName, PinM const &Pin, FloatS const &Timeout, UnsignedS const &Size)
{
  UnsignedM availableDataSize(Size);
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_COMMAND, Pin, UTL_DATABUFF_PINM_COMMAND_STRUCT(UTL_DATABUFF_WAIT_FOR_DATA_TASK, BufName, Timeout, UTL_VOID, UTL_VOID, availableDataSize));
  return availableDataSize;
}

UnsignedM1D UTL_DATABUFF::WaitForData(StringS const &BufName, PinML const &Pins, FloatS const &Timeout, UnsignedS1D const &Size)
{
  if (Size != UTL_VOID && Size.GetSize() != Pins.GetNumPins()) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DATABUFF.WaitForData(): Size is invalid. Size.GetSize() must be equal to Pins.GetNumPins()", Pins, UTL::NO_SITES, "BufName", BufName, "Size", Size, __FILE__, __LINE__);
    return UnsignedM1D(Pins.GetNumPins(), 0);
  }

  UnsignedM1D availableDataSize(Size);
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_COMMAND, Pins, UTL_DATABUFF_PINML_COMMAND_STRUCT(UTL_DATABUFF_WAIT_FOR_DATA_TASK, BufName, Timeout, UTL_VOID, UTL_VOID, availableDataSize));
  return availableDataSize;
}

// GetDataType
DatabuffDataTypeS UTL_DATABUFF::GetDataType(const StringS &BufName)
{
  DatabuffDataTypeS dataType;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_GET_DATA_TYPE_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, dataType, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
  return dataType;
}

DatabuffDataTypeM UTL_DATABUFF::GetDataType(const StringS &BufName, const PinM &Pin)
{
  DatabuffDataTypeM dataType;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_COMMAND, Pin, UTL_DATABUFF_PINM_COMMAND_STRUCT(UTL_DATABUFF_GET_DATA_TYPE_TASK, BufName, UTL_VOID, dataType, UTL_VOID, UTL_VOID));
  return dataType;
}

DatabuffDataTypeM1D UTL_DATABUFF::GetDataType(const StringS &BufName, const PinML &Pins)
{
  DatabuffDataTypeM1D dataType;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_COMMAND, Pins, UTL_DATABUFF_PINML_COMMAND_STRUCT(UTL_DATABUFF_GET_DATA_TYPE_TASK, BufName, UTL_VOID, dataType, UTL_VOID, UTL_VOID));
  return dataType;
}

// GetDataSize
UnsignedS UTL_DATABUFF::GetDataSize(const StringS &BufName)
{
  UnsignedS dataSize;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_GET_DATA_SIZE_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, dataSize));
  return dataSize;
}

UnsignedM UTL_DATABUFF::GetDataSize(const StringS &BufName, const PinM &Pin)
{
  UnsignedM dataSize;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_COMMAND, Pin, UTL_DATABUFF_PINM_COMMAND_STRUCT(UTL_DATABUFF_GET_DATA_SIZE_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, dataSize));
  return dataSize;
}

UnsignedM1D UTL_DATABUFF::GetDataSize(const StringS &BufName, const PinML &Pins)
{
  UnsignedM1D dataSize;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_COMMAND, Pins, UTL_DATABUFF_PINML_COMMAND_STRUCT(UTL_DATABUFF_GET_DATA_SIZE_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, dataSize));
  return dataSize;
}

BoolM UTL_DATABUFF::ContainsPin(const StringS &BufName, const PinM &Pin)
{
  BoolM containsPin;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_COMMAND, Pin, UTL_DATABUFF_PINM_COMMAND_STRUCT(UTL_DATABUFF_CONTAINS_PIN_TASK, BufName, UTL_VOID, UTL_VOID, containsPin, UTL_VOID));
  return containsPin; 
}

BoolM1D UTL_DATABUFF::ContainsPin(const StringS &BufName, const PinML &Pins)
{
  BoolM1D containsPin;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_COMMAND, Pins, UTL_DATABUFF_PINML_COMMAND_STRUCT(UTL_DATABUFF_CONTAINS_PIN_TASK, BufName, UTL_VOID, UTL_VOID, containsPin, UTL_VOID));
  return containsPin; 
}

StringS1D UTL_DATABUFF::GetPins(const StringS &BufName)
{
  StringS1D pinNames;
  databuffPM->WriteProperty(UTL_DATABUFF_PR_COMMAND, UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_GET_PINS_TASK, BufName, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, pinNames, UTL_VOID, UTL_VOID, UTL_VOID));
  return pinNames;
}
//-------------------------------------------------------------------------------------------------
//Write and Read APIs
//-------------------------------------------------------------------------------------------------

// Write Float*
void UTL_DATABUFF::Write(const StringS &BufName, const FloatS1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_GLOBAL_DATA, UTL_DATABUFF_GLOBAL_DATA_STRUCT(UTL_DATABUFF_WRITE_FLOAT_TASK, BufName, Data, UTL_VOID, UTL_VOID));
}
void UTL_DATABUFF::Write(const StringS &BufName, const PinM &Pin, const FloatM1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_DATA, Pin, UTL_DATABUFF_PINM_DATA_STRUCT(UTL_DATABUFF_WRITE_FLOAT_TASK, BufName, Data, UTL_VOID, UTL_VOID));
}

void UTL_DATABUFF::Write(const StringS &BufName, const PinML &Pins, const FloatM2D &Data)
{
  if (Data.GetSize(2) != Pins.GetNumPins()) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DATABUFF.Write(const StringS &BufName, const PinML &Pins, const FloatM2D &Data): Second dimension of Data must match the number of Pins", UTL_VOID, NO_SITES, "Pins", Pins, "Data", Data, __FILE__, __LINE__);
    return;
  }
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_DATA, Pins, UTL_DATABUFF_PINML_DATA_STRUCT(UTL_DATABUFF_WRITE_FLOAT_TASK, BufName, Data, UTL_VOID, UTL_VOID));
}

// Write Int*
void UTL_DATABUFF::Write(const StringS &BufName, const IntS1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_GLOBAL_DATA, UTL_DATABUFF_GLOBAL_DATA_STRUCT(UTL_DATABUFF_WRITE_INT_TASK, BufName, UTL_VOID, Data, UTL_VOID));
}

void UTL_DATABUFF::Write(const StringS &BufName, const PinM &Pin, const IntM1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_DATA, Pin, UTL_DATABUFF_PINM_DATA_STRUCT(UTL_DATABUFF_WRITE_INT_TASK, BufName, UTL_VOID, Data, UTL_VOID));
}

void UTL_DATABUFF::Write(const StringS &BufName, const PinML &Pins, const IntM2D &Data)
{
  if (Data.GetSize(2) != Pins.GetNumPins()) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DATABUFF.Write(const StringS &BufName, const PinML &Pins, const IntM2D &Data): Second dimension of Data must match the number of Pins", UTL_VOID, NO_SITES, "Pins", Pins, "Data", Data, __FILE__, __LINE__);
    return;
  }
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_DATA, Pins, UTL_DATABUFF_PINML_DATA_STRUCT(UTL_DATABUFF_WRITE_INT_TASK, BufName, UTL_VOID, Data, UTL_VOID));
}

// Write Unsigned*
void UTL_DATABUFF::Write(const StringS &BufName, const UnsignedS1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_GLOBAL_DATA, UTL_DATABUFF_GLOBAL_DATA_STRUCT(UTL_DATABUFF_WRITE_UNSIGNED_TASK, BufName, UTL_VOID, UTL_VOID, Data));
}

void UTL_DATABUFF::Write(const StringS &BufName, const PinM &Pin, const UnsignedM1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_DATA, Pin, UTL_DATABUFF_PINM_DATA_STRUCT(UTL_DATABUFF_WRITE_UNSIGNED_TASK, BufName, UTL_VOID, UTL_VOID, Data));
}

void UTL_DATABUFF::Write(const StringS &BufName, const PinML &Pins, const UnsignedM2D &Data)
{
  if (Data.GetSize(2) != Pins.GetNumPins()) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DATABUFF.Write(const StringS &BufName, const PinML &Pins, const UnsignedM2D &Data): Second dimension of Data must match the number of Pins", UTL_VOID, NO_SITES, "Pins", Pins, "Data", Data, __FILE__, __LINE__);
    return;
  }
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_DATA, Pins, UTL_DATABUFF_PINML_DATA_STRUCT(UTL_DATABUFF_WRITE_UNSIGNED_TASK, BufName, UTL_VOID, UTL_VOID, Data));
}

// Read Float*
void UTL_DATABUFF::Read(const StringS &BufName, FloatS1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_GLOBAL_DATA, UTL_DATABUFF_GLOBAL_DATA_STRUCT(UTL_DATABUFF_READ_FLOAT_TASK, BufName, Data, UTL_VOID, UTL_VOID));
}

void UTL_DATABUFF::Read(const StringS &BufName, const PinM &Pin, FloatM1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_DATA, Pin, UTL_DATABUFF_PINM_DATA_STRUCT(UTL_DATABUFF_READ_FLOAT_TASK, BufName, Data, UTL_VOID, UTL_VOID));
}

void UTL_DATABUFF::Read(const StringS &BufName, const PinML &Pins, FloatM2D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_DATA, Pins, UTL_DATABUFF_PINML_DATA_STRUCT(UTL_DATABUFF_READ_FLOAT_TASK, BufName, Data, UTL_VOID, UTL_VOID));
}

// Read Int*
void UTL_DATABUFF::Read(const StringS &BufName, IntS1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_GLOBAL_DATA, UTL_DATABUFF_GLOBAL_DATA_STRUCT(UTL_DATABUFF_READ_INT_TASK, BufName, UTL_VOID, Data, UTL_VOID));
}

void UTL_DATABUFF::Read(const StringS &BufName, const PinM &Pin, IntM1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_DATA, Pin, UTL_DATABUFF_PINM_DATA_STRUCT(UTL_DATABUFF_READ_INT_TASK, BufName, UTL_VOID, Data, UTL_VOID));
}

void UTL_DATABUFF::Read(const StringS &BufName, const PinML &Pins, IntM2D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_DATA, Pins, UTL_DATABUFF_PINML_DATA_STRUCT(UTL_DATABUFF_READ_INT_TASK, BufName, UTL_VOID, Data, UTL_VOID));
}

// Read Unsigned*
void UTL_DATABUFF::Read(const StringS &BufName, UnsignedS1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_GLOBAL_DATA, UTL_DATABUFF_GLOBAL_DATA_STRUCT(UTL_DATABUFF_READ_UNSIGNED_TASK, BufName, UTL_VOID, UTL_VOID, Data));
}

void UTL_DATABUFF::Read(const StringS &BufName, const PinM &Pin, UnsignedM1D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINM_DATA, Pin, UTL_DATABUFF_PINM_DATA_STRUCT(UTL_DATABUFF_READ_UNSIGNED_TASK, BufName, UTL_VOID, UTL_VOID, Data));
}

void UTL_DATABUFF::Read(const StringS &BufName, const PinML &pins, UnsignedM2D &Data)
{
  databuffPM->WriteProperty(UTL_DATABUFF_PR_PINML_DATA, pins, UTL_DATABUFF_PINML_DATA_STRUCT(UTL_DATABUFF_READ_UNSIGNED_TASK, BufName, UTL_VOID, UTL_VOID, Data));
}
