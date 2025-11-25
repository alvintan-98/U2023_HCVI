#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file
    @brief Resource management services
    @ingroup Drivers */

#include <string>
#include <vector>
#include <PinVars.h>

/// This enumeration is used for resource type identification.
enum evC_PinResourceType
{
   /// Not a valid resource.
   EVc_NoPinResource,

   /// Digital resource
   EVc_LogicPin,

   /// Highs speed digital pin
   EVc_HighSpeedPin,      //FX2 High Speed Digital Pin

   /// Device power supply resource
   EVc_DPSPin,

   /// CBIT resource
   EVc_CBitPin,

   /// Analog pin
   EVc_AnalogPin,

/// @cond INTERNAL
   EVc_HiddenLogicPin,    // Used for GTO-ML for now
/// @endcond

   /// Ground resource
   EVc_GroundPin,

   /// Serdes resource
   EVc_SerDesLoopBack,	   // SerDes Loopback pin with full DC capabilities

/// @cond INTERNAL
   EVc_SerDesLoopBackNDC,	// SerDes Loopback pin with limited DC capabilities
   EVc_SerDesFrontEnd,    // GPCB pin that is frontend of GTOS
/// @endcond

   /// RF resource
   EVc_RFPin,

   /// TMU resource
   EVc_TMUPin,

/// @cond INTERNAL
   EVc_MixedPinType	      // Used to identify a mixture of the resource types on a multisite pin or group
/// @endcond
};

static const int UTL_NULL_RESOURCE					= 0x1FFFF;	//	must be the same value as EV_NULL_RESOURCE (tester_resource.h)
static const int UTL_INVALID_RESOURCE_ID_START		= 0x10000;	//  (256*512)/2 = 65536
static const int UTL_INVALID_RESOURCE_INSTANCE		= -1;
static const int UTL_INVALID_RESOURCE_TYPE    		= -1;
static const int UTL_INVALID_HARDWARE_TYPE    		= -1;
static const int UTL_INVALID_BOARD_SLOT       		= -1;
static const int UTL_INVALID_BOARD_CHANNEL    		= -1;
static const int UTL_UNAVAILABLE_RESOURCE_INSTANCE	= -2;
static const int UTL_UNAVAILABLE_TESTER_SLOT		= -2;

//class UTL_RESOURCE_DESCRIPTOR; // Forward declaration.  Only lives in HW process.
//class UTL_RESOURCE_MANAGER; // Forward declaration.     Only lives in HW process.

class UTL_RESOURCE_MANAGER_PORTAL {

    UTL_RESOURCE_MANAGER_PORTAL();
    ~UTL_RESOURCE_MANAGER_PORTAL();

 public:
    static UTL_RESOURCE_MANAGER_PORTAL *instance();  // Returns singleton object usable from any process.
    bool IsValidHardwareType( int hw_type ) const;
    const char *GetHardwareTypeName( int hwTypeId ) const;
    const char* GetResourceTypeName( int resource_type ) const;
    const char* GetResourceName( int rsrcId ) const;
    evC_PinResourceType GetLegacyResourceType( int resource ) const;

    int GetMaxSite ( int resource ) const;
    int GetResourceType( int resource ) const;
    int GetHardwareType( int resource ) const;
    int GetHardwareType( const char *hwTypeName ) const; 

    UTL_RESOURCE_MANAGER_PORTAL(const UTL_RESOURCE_MANAGER_PORTAL&) = delete; // No copies
    UTL_RESOURCE_MANAGER_PORTAL &operator=(const UTL_RESOURCE_MANAGER_PORTAL&) = delete; // No assignment
};
