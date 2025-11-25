/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef _UTL_DRIVER_COMMON_H_
#define _UTL_DRIVER_COMMON_H_

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Common driver definitions
    @ingroup Drivers */

// class forward declaration
class EVD_GDTInstrument;
class UTL_RESOURCE_MANAGER;
class UTL_RESOURCE_DESCRIPTOR;
class UTL_DELAY_MANAGER;
class UTL_DRIVER_MANAGER;
class UTL_DRIVER;
class UTL_DRIVER_MESSAGE;
class UTL_PROPERTY_MANAGER;
class UTL_PROPERTY;
class UTL_GENERIC_STRUCT;
class UTL_PROPERTY_INT_S;
class UTL_PROPERTY_INT_S1D;
class UTL_PROPERTY_INT_S2D;
class UTL_PROPERTY_INT_M;
class UTL_PROPERTY_INT_M1D;
class UTL_PROPERTY_INT_M2D;
class UTL_PROPERTY_INT_PM1D;
class UTL_PROPERTY_INT_PM2D;
class UTL_PROPERTY_UNSIGNED_S;
class UTL_PROPERTY_UNSIGNED_S1D;
class UTL_PROPERTY_UNSIGNED_S2D;
class UTL_PROPERTY_UNSIGNED_M;
class UTL_PROPERTY_UNSIGNED_M1D;
class UTL_PROPERTY_UNSIGNED_M2D;
class UTL_PROPERTY_UNSIGNED_PM1D;
class UTL_PROPERTY_UNSIGNED_PM2D;
class UTL_PROPERTY_FLOAT_S;
class UTL_PROPERTY_FLOAT_S1D;
class UTL_PROPERTY_FLOAT_S2D;
class UTL_PROPERTY_FLOAT_M;
class UTL_PROPERTY_FLOAT_M1D;
class UTL_PROPERTY_FLOAT_M2D;
class UTL_PROPERTY_FLOAT_PM1D;
class UTL_PROPERTY_FLOAT_PM2D;
class UTL_PROPERTY_BOOL_S;
class UTL_PROPERTY_BOOL_S1D;
class UTL_PROPERTY_BOOL_S2D;
class UTL_PROPERTY_BOOL_M;
class UTL_PROPERTY_BOOL_M1D;
class UTL_PROPERTY_BOOL_M2D;
class UTL_PROPERTY_BOOL_PM1D;
class UTL_PROPERTY_BOOL_PM2D;
class UTL_PROPERTY_STRING_S;
class UTL_PROPERTY_STRING_S1D;
class UTL_PROPERTY_STRING_S2D;
class UTL_PROPERTY_STRING_M;
class UTL_PROPERTY_STRING_M1D;
class UTL_PROPERTY_STRING_M2D;
class UTL_PROPERTY_STRING_PM1D;
class UTL_PROPERTY_STRING_PM2D;
class UTL_PROPERTY_PIN_M;
class UTL_PROPERTY_PIN_ML;
class UTL_PROPERTY_BASICVAR_S;
class UTL_PROPERTY_STRUCT;
class UTL_PROPERTY_STRUCT_PINML;
class UTL_PROPERTY_INT;
class UTL_PROPERTY_INT_PINML;
template <typename Tenum> class UTL_PROPERTY_ENUM_S;
template <typename Tenum> class UTL_PROPERTY_ENUM_M;
template <typename Tenum> class UTL_PROPERTY_ENUM_S1D;
template <typename Tenum> class UTL_PROPERTY_ENUM_PM1D;

/// Driver message IDs for use with UTL_DRIVER_MESSAGE
enum UTL_DRIVER_MESSAGE_ID
{
    /// Virtual driver time wait message ID
    UTL_DRIVER_MESSAGE_VT_WAIT_ID,
    UTL_DRIVER_MESSAGE_DIGITAL_SYNCREF_STATUS_ID,
    
    /// Minimum private message ID for driver-to-driver messaging
    UTL_DRIVER_MESSAGE_MIN_PRIVATE_ID = 10000
};

/// A property type. It's specified upon the property name registration in generic drivers. 
enum UTL_PROPERTY_TYPE
{
  /// Internal property
  /** The property manager will silently ignore any access to such a property 
      for drivers that don't have it. This feature is used to add new property IDs
      as needed to cope with new instruments without affecting existing drivers. */
  UTL_PROPERTY_TYPE_INTERNAL,
  
  /// External property
  /** The property manager will report an error upon attempt to access such a property 
      for drivers that don't have it. This feature is used to ensure new parameters
      and APIs are automatically reported as not supported with older drivers/instruments.
      Note that for structure-based properties the physical driver will need also 
      to check if the passed task is valid since this is beyond the knowledge of the
      property manager. 
      For global drivers (VI and DIGITAL in existence) that have no such
      properties, no error will be reported. See the UTL_DRIVER construction for
      more details on these drivers. They implement a subset of properties and 
      translate the calls to other properties of regular physical drivers or handle
      the properties themselves.*/
  UTL_PROPERTY_TYPE_EXTERNAL,
  
  /// External property for global drivers
  /** The property manager will report an error upon attempt to access such a property 
      only for global drivers that don't have it. This feature is used to ensure new parameters
      and APIs are automatically reported as not supported with older drivers/instruments.
      See the UTL_DRIVER construction for more details on these drivers. They 
      implement a subset of properties and translate the calls to other 
      properties of regular physical drivers or handle the properties themselves.*/
  UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL,

// @cond INTERNAL
  UTL_PROPERTY_TYPE_NUM,
// @endcond

  /// Invalid property type for use as a return value as necessary.
  UTL_PROPERTY_TYPE_INVALID
};

/// Driver load mode. See the UTL_DRIVER::Initialize method.
enum UTL_DRIVER_MODE
{
  /// A driver is loaded for run-time purposes, i.e. will be called to access the hardware.
  UTL_DRIVER_MODE_RUNTIME,
  /// A driver is loaded only for validation purposes.
  /** Only the Validate method of the properties will be called since there is 
      no related hardware installed in the system. Drivers are loaded in this
      mode if explicitly required by the user through adapter board settings.
      That process can also be forced throught the unit test (EUT) infrastructure for
      code verification purposes.*/
  UTL_DRIVER_MODE_VALIDATION
};

/// Driver type. Reported by the driver constructor (UTL_DRIVER class).
enum UTL_DRIVER_TYPE
{
  /// Generic application driver.
  /** These drivers are loaded before the physical drivers as soon as the program
      that's being loaded is recognized as application. They contain the
      symbolic user APIs the application code is linked against. */
  UTL_DRIVER_TYPE_GENERIC_APPS,

  /// Generic diagnostic driver.
  /** These drivers are loaded before the physical drivers as soon as the program
      that's being loaded is recognized as diaggnostic. They contain the
      symbolic user APIs the diagnostic code is linked against. */
  UTL_DRIVER_TYPE_GENERIC_DIAG,

  /// Physical driver.
  /** These drivers are loaded afer the generic drivers and they can serve 
      requests of both application and diagnostic generic drivers. */
  UTL_DRIVER_TYPE_PHYSICAL,

  /// Global physical driver.
  /** These drivers are loaded afer the generic drivers and they can serve 
      requests of both application and diagnostic generic drivers. 
      The purpose of the global drivers is to encapsulate code that is common
      for all physical drivers of a given family (e.g. DIGITAL, VI) in a system,
      but they are specific enough to not be able to cover other tester platforms.
      The global drivers are also intended to help parallel execution where a
      single start event is required to get boards of different types going or
      some specific sequencing of property calls in needed. */
  UTL_DRIVER_TYPE_GLOBAL_PHYSICAL,

  /// Virtual test driver.
  UTL_DRIVER_TYPE_VIRTUAL_TEST,

  /// @cond INTERNAL
UTL_DRIVER_TYPE_OEM
/// @endcond
};

/// Events sent to the ProcessEvent method of the drivers.
enum UTL_DRIVER_EVENT
{
  /// The program load is about to start.
  UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD,

  /// The pin map has been updated.
  /** This event is sent at the end of the adapter board object resolve.
      Drivers caching pin objects (PinM, PinML, utl_IPinML) should be listening to
      this event and need to dispose of their cache since the user may have
      changed the pin map in the meantime. */
  UTL_DRIVER_EVENT_PROGRAM_PINMAP,	

  /// The program load and the execution of the OnLoad flow have finished.
  UTL_DRIVER_EVENT_PROGRAM_POST_LOAD,
  
  /// The program is about to be started.
  UTL_DRIVER_EVENT_PROGRAM_START,

  /// The program execution has ended.
  /** This event is also sent upon critical errors and program reset from the GUI. */
  UTL_DRIVER_EVENT_END_OF_TEST,

  /// The program unload is about to start.
  UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD,

  /// The program unload and the execution of the OnUnload flow have finished.
  UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD,

  /// The DUT site power has been cycled.
  /** If an instrument is monitoring the corresponding hardware event and 
      will shut down upon it for safety reasons, the physival driver needs to
      use this software event to bring its property cache in sync with the 
      hardware. */ 
  UTL_DRIVER_EVENT_POWER_CYCLED,
  
  /// A bus sequence recording has been started.
  UTL_DRIVER_GLOBAL_STORED_STATE_OPENED,

  /// A previously recorded bus sequence has been executed.
  UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED,

  /// A bus sequence recording has finished.
  UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED,

  /// For background checking of Transient Detect alarms in automatic mode.
  UTL_DRIVER_EVENT_TRANSIENT_DETECT,

/// @cond INTERNAL
  UTL_DRIVER_MESSAGE_SYNCBUS_FREE,
/// @endcond
  
  /// All drivers have been initialized, i.e. the Initialize method of each driver has been called.
  /** This event occurs as part of the driver loading process. */
  UTL_DRIVER_EVENT_POST_INITIALIZE,

  /** This event occurs at the start of digital calibration. */
  UTL_DRIVER_EVENT_FOCUS_CAL_START,   // SPR161095
  /** This event occurs at the end of digital calibration. */
  UTL_DRIVER_EVENT_FOCUS_CAL_STOP,

  /** This event occurs at the start of lot. The system will induce this event as needed. */
  UTL_DRIVER_EVENT_START_LOT,

  /// Fixture cal is about to start.
  UTL_DRIVER_EVENT_PRE_FIXTURE_CAL,

  /// Fixture cal just ended.
  UTL_DRIVER_EVENT_POST_FIXTURE_CAL, 

  /// Suspend Virtual Test
  UTL_DRIVER_EVENT_VT_SUSPEND,

  /// Resume Virtual Test
  UTL_DRIVER_EVENT_VT_RESUME,

  /// Turn on modulation
  UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON,

  /// Turn on modulation
  UTL_DRIVER_EVENT_SWG_DCV_MODULATION_OFF,

  /// Program reset
  UTL_DRIVER_EVENT_RESET_TEST
};

#endif
