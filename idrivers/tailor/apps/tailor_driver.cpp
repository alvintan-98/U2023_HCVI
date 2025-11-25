/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//----------------------------------------------------------------------------
// tailor_driver.cpp
//----------------------------------------------------------------------------
#include "UnisonDriver.h"
#include "target_name.h"
#include "tailor_driver.h"

//----------------------------------------------------------------------------
// EXTERNAL REFERENCES
//----------------------------------------------------------------------------
// driver pointer
extern TAILOR_DRIVER *TAILORDriver;

//----------------------------------------------------------------------------
// Static pointers to manager instances
//----------------------------------------------------------------------------
UTL_PROPERTY_MANAGER *tailorPM = NULL;

//----------------------------------------------------------------------------
// Constructor
//----------------------------------------------------------------------------
TAILOR_DRIVER::TAILOR_DRIVER(UTL_DRIVER_TYPE driverType) : UTL_DRIVER("tailor", BUILD_ID, driverType)
{
}

//----------------------------------------------------------------------------
// Initializes the driver
//----------------------------------------------------------------------------
void TAILOR_DRIVER::Initialize(UTL_DRIVER_MODE driverMode)
{
  // register property names
  // parameters are:   id(enum)                      name                 units  type(internal/external)     value type
  RegisterPropertyName(TAILOR_PR_ABUS_CONNECT_QUERY, "Calbus Connect Query", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
  RegisterPropertyName(TAILOR_PR_ABUS_CONNECT_SETUP, "Calbus Connect Setup", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

  // Initialize static pointer to property manager for TAILOR instrument
  tailorPM = GetPropertyManager();

  // TODO:  Register TAILOR GDT panel.
  // Or, is this part of the SYSTEM GDT panel?
  //RegisterGDTInstrument(new UTL_TAILOR_GDT_Instrument(HWTypeTAILOR));
}
