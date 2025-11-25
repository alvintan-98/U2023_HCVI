#pragma once
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      UTLResource.hxx
// Created:     Jan 23, 2007
//
// Description:
//
// History:
//   Date           Comments
// --------  ---  --------------------------------------------------------------
// 01/23/07   jt   Initial implementation by juliet
// 03/21/07   jt   Add HardwareType implementation
// 07/02/07   jt   Add Number of Channels per board for each descriptor and add
//                 another constructor of that.  The default number of channels
//                 per board is 1 when using old constructor.
//
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/object_load/UTLResource.cxx
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#ifndef WIN32 //added for porting to ASLX
#include "EV_String.hxx"
#include "VMemString.hxx"
#endif // WIN32 //added for porting to ASLX
#include "mtplib/evx_typedefs.hxx"

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include "dev/UnisonResourceManager.h"

// Moved this from stage_dependencies.h
enum ev_RTLS_pin_type
{	// pin_type enumeration
   NORMAL_PIN,       // normal tester pin
   ANALOG_PIN,       // measure-source pin
   HIGH_POWER_PIN,   // high power ECPS pin
   RESOURCE_PIN,     // Access to pin measure bus
   POWER_PIN,        // DPS resource
   DC_PIN,           // DPS resource - non power supply mode
   DCREF_PIN,        // New DC Ref PinType
   CBIT_PIN,         // CBIT resource
   NULL_PIN,         // not used by tester
   GROUND_PIN,       // ground pin
   SERDES_PIN,       // SerDes style pin
   RF_PORT_PIN,      // RF pin
   TMU_PIN,          // TMU pin
   PECX2,            // PECX support
   PECX3,            // PECX support
   HIGH_VOLTAGE_PIN, // PECHV High voltage pin
   END_PIN_TYPE,	   //  end pin type - add all types before this one
   PT_NC = TR_NO_INT
};

//------------------------------------------------------------------------------
// Defined in 4gl/class/UTLObjects/VerifyPinGroup.cxx
// Safe wrapper around ev_RunTime.VerifyPinGroup for use in PinML
bool VerifyPinGroup(int32 pgid);
//------------------------------------------------------------------------------
