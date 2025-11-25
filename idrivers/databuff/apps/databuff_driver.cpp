/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// 2021-04-09 jyoung

// unison
#include "databuff_driver.h" //include first to compile standalone
#include "UnisonDriver.h"
#include "UTLDatabuffSupport.h"
#include "target_name.h"

namespace {
  DATABUFF_DRIVER *DatabuffDriver = NULL;
}

//-------------------------------------------------------------------------------------------------
// Static pointers to manager instances
//-------------------------------------------------------------------------------------------------
UTL_PROPERTY_MANAGER *databuffPM = NULL;

DATABUFF_DRIVER::DATABUFF_DRIVER() :
  UTL_DRIVER("databuff", BUILD_ID, UTL_DRIVER_TYPE_GENERIC_APPS)
{
}

void DATABUFF_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
  // register global properties
  RegisterPropertyName(UTL_DATABUFF_PR_COMMAND    , "Command Interface" , "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  RegisterPropertyName(UTL_DATABUFF_PR_GLOBAL_DATA, "Global Data Access", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  // register per PinM properties
  RegisterPropertyName(UTL_DATABUFF_PR_PINM_COMMAND, "PinM Command Interface", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName(UTL_DATABUFF_PR_PINM_DATA   , "PinM Data Access"      , "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  // register per PinML properties
  RegisterPropertyName(UTL_DATABUFF_PR_PINML_COMMAND, "PinML Command Interface", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName(UTL_DATABUFF_PR_PINML_DATA   , "PinML Data Access"      , "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

  databuffPM = GetPropertyManager(); //ready to be used by the databuff API
  //databuffPM->DumpProperty(std::cout, UTL_PROPERTY_DUMP_ALL, UTL_VOID);
}

extern "C" UTL_DRIVER *get_databuff_driver_instance()
{
  if (DatabuffDriver == NULL)
    DatabuffDriver = new DATABUFF_DRIVER();
  return DatabuffDriver;
}
