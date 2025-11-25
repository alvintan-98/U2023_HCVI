#pragma once
// system_phx_relays.h
// Created  2010-08-05,  B. White

#include "UTLPropertyS.h"
#include "UTLSysSupport.h"

// This file contains function signatures and external declarations for
// Phoenix THCTL relay-related properites in the physical driver.
// See also system_phx_relays.cpp
// Added support for the Vtap.

#if !defined(_SYSTEM_PHX_RELAYS_H_)
#define _SYSTEM_PHX_RELAYS_H_

// This is a physical driver property class definition.  By convention, the
// trailing "PHX" in the name indicates the Phoenix physical driver.
class SYSTEM_PR_DCV_RELAY_CTRL_PHX : public UTL_PROPERTY_STRUCT
{
    // This property supports individual relay controls for native
    // Phoenix boards (e.g. THCTL, SDU).

public:
	SYSTEM_PR_DCV_RELAY_CTRL_PHX() :  // xtor
		UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_RELAY_CONTROL,  // generic driver property id
            // Relay state is write-only at this time (that's a SW limitation,
            // not a HW limitation).
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS ))

   {
      // initialize member data here.
   }

	virtual ~SYSTEM_PR_DCV_RELAY_CTRL_PHX() {} ;
  virtual	void Write(UTL_GENERIC_STRUCT const &Relay_Struct);
	//void Read(UTL_GENERIC_STRUCT &Relay_Struct);  // No relay readback at this time.
   // Constraints are N/A.

private:
   // Private class member data and internal-use functions.
};


// This is a physical driver property class definition.  By convention, the
// trailing "PHX" in the name indicates the Phoenix physical driver for VTap.
class SYSTEM_PR_DCV_RELAY_CTRL_PHX_VTAP : public SYSTEM_PR_DCV_RELAY_CTRL_PHX
{
    // This property supports individual relay controls for VTAP and SDU 
public:
  virtual	void Write(UTL_GENERIC_STRUCT const &Relay_Struct);

	virtual ~SYSTEM_PR_DCV_RELAY_CTRL_PHX_VTAP() {} ;

};


#endif
