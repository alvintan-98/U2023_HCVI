#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include "UTLProperty.h"

//This is the internal shared file for the NamedBuffer generic API to driver structure and enum definitions
namespace UTL {
  enum UTL_DATABUFF_PR {
    UTL_DATABUFF_PR_INVALID = -1,
    UTL_DATABUFF_PR_COMMAND,
    UTL_DATABUFF_PR_GLOBAL_DATA,
    UTL_DATABUFF_PR_PINM_COMMAND,
    UTL_DATABUFF_PR_PINM_DATA,
    UTL_DATABUFF_PR_PINML_COMMAND,
    UTL_DATABUFF_PR_PINML_DATA,
  };

  enum UTL_DATABUFF_COMMAND_TASK_ENUM {
    UTL_DATABUFF_CREATE_COMMAND_TASK,
    UTL_DATABUFF_DELETE_TASK,
    UTL_DATABUFF_RELEASE_STORAGE_TASK,
    UTL_DATABUFF_REENABLE_EXECUTION_TASK,
    UTL_DATABUFF_IS_IN_CONTEXT_TASK,
    UTL_DATABUFF_GET_NAMES_TASK,
    UTL_DATABUFF_IS_DATA_COMPLETE_TASK,
    UTL_DATABUFF_WAIT_FOR_DATA_TASK,
    UTL_DATABUFF_SET_ATTRIBUTE_TASK,
    UTL_DATABUFF_GET_ATTRIBUTE_TASK,
    UTL_DATABUFF_ASSIGN_EXEC_OBJECT_TASK,
    UTL_DATABUFF_GET_ASSIGNED_EXEC_OBJECT_TASK,
    UTL_DATABUFF_CONTAINS_PIN_TASK,
    UTL_DATABUFF_GET_PINS_TASK,
    UTL_DATABUFF_GET_DATA_TYPE_TASK,
    UTL_DATABUFF_GET_DATA_SIZE_TASK,
  };

  enum UTL_DATABUFF_DATA_TASK_ENUM {
    UTL_DATABUFF_WRITE_FLOAT_TASK,
    UTL_DATABUFF_WRITE_INT_TASK,
    UTL_DATABUFF_WRITE_UNSIGNED_TASK,
    UTL_DATABUFF_READ_FLOAT_TASK,
    UTL_DATABUFF_READ_INT_TASK,
    UTL_DATABUFF_READ_UNSIGNED_TASK,
  };

  struct UTL_DATABUFF_COMMAND_STRUCT : UTL_GENERIC_STRUCT
  {
    UTL_DATABUFF_COMMAND_TASK_ENUM Task;
    const StringS& BufName;
    const StringS& String1;
    const StringS& String2;
    const FloatS& Timeout;
    DatabuffDataTypeS& DataType;
    const DatabuffExecModeS& ExecMode;
    StringS1D& NameList;
    BoolS& BoolVal;
    StringS& StringReturn;
    UnsignedS& UnsignedReturn;

    UTL_DATABUFF_COMMAND_STRUCT(UTL_DATABUFF_COMMAND_TASK_ENUM task, const StringS& bufName,
                                const StringS& string1, const StringS &string2, const FloatS& timeout,
                                DatabuffDataTypeS& dataType, const DatabuffExecModeS& execMode,
                                StringS1D& nameList, BoolS& boolVal, StringS& stringReturn, UnsignedS& unsignedReturn) :
      Task(task), BufName(bufName),
      String1(string1), String2(string2), Timeout(timeout),
      DataType(dataType), ExecMode(execMode),
      NameList(nameList), BoolVal(boolVal), StringReturn(stringReturn), UnsignedReturn(unsignedReturn) {
      // Intentionally left blank
    }
  };

  template<typename EType, typename BType, typename UType>
  struct UTL_DATABUFF_PIN_COMMAND_STRUCT : UTL_GENERIC_STRUCT
  {
    UTL_DATABUFF_COMMAND_TASK_ENUM Task;
    StringS const &BufName;
    FloatS const &Timeout;
    EType &DataType;
    BType &BoolVal;
    UType &UnsignedReturn;

    UTL_DATABUFF_PIN_COMMAND_STRUCT(UTL_DATABUFF_COMMAND_TASK_ENUM task, StringS const &bufName, FloatS const &timeout, EType &dataType, BType &boolVal, UType &unsignedReturn) :
      Task(task), BufName(bufName), Timeout(timeout),
      DataType(dataType), BoolVal(boolVal), UnsignedReturn(unsignedReturn) {
      // Intentionally left blank
    }
  };
  typedef UTL_DATABUFF_PIN_COMMAND_STRUCT<DatabuffDataTypeM  , BoolM  , UnsignedM  > UTL_DATABUFF_PINM_COMMAND_STRUCT;
  typedef UTL_DATABUFF_PIN_COMMAND_STRUCT<DatabuffDataTypeM1D, BoolM1D, UnsignedM1D> UTL_DATABUFF_PINML_COMMAND_STRUCT;

  template<typename FDataType, typename IDataType, typename UDataType>
  struct UTL_DATABUFF_DATA_STRUCT : UTL_GENERIC_STRUCT
  {
    UTL_DATABUFF_DATA_TASK_ENUM Task;
    const StringS &BufName;
    const FDataType &FloatWData;
    const IDataType &IntWData;
    const UDataType &UnsignedWData;
    FDataType &FloatRData;
    IDataType &IntRData;
    UDataType &UnsignedRData;

    UTL_DATABUFF_DATA_STRUCT(UTL_DATABUFF_DATA_TASK_ENUM task, const StringS &bufName, const FDataType &floatData, const IDataType &intData, const UDataType &unsignedData) :
      Task(task), BufName(bufName),
      FloatWData(floatData), IntWData(intData), UnsignedWData(unsignedData),
      FloatRData(UTL_VOID), IntRData(UTL_VOID), UnsignedRData(UTL_VOID) {
      // Intentionally left blank
    }
    UTL_DATABUFF_DATA_STRUCT(UTL_DATABUFF_DATA_TASK_ENUM task, const StringS &bufName, FDataType &floatData, IDataType &intData, UDataType &unsignedData) :
      Task(task), BufName(bufName),
      FloatWData(UTL_VOID), IntWData(UTL_VOID), UnsignedWData(UTL_VOID),
      FloatRData(floatData), IntRData(intData), UnsignedRData(unsignedData) {
      // Intentionally left blank
    }
  };
  typedef UTL_DATABUFF_DATA_STRUCT<FloatS1D, IntS1D, UnsignedS1D> UTL_DATABUFF_GLOBAL_DATA_STRUCT;
  typedef UTL_DATABUFF_DATA_STRUCT<FloatM1D, IntM1D, UnsignedM1D> UTL_DATABUFF_PINM_DATA_STRUCT;
  typedef UTL_DATABUFF_DATA_STRUCT<FloatM2D, IntM2D, UnsignedM2D> UTL_DATABUFF_PINML_DATA_STRUCT;
}
