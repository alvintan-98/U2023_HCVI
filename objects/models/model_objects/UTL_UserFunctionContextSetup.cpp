//
// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_UserFunctionContextSetup.cpp
// Created: Apr 14, 2009
// Description:
//

#include <UTL_ModelInterface.h>
#include <dev/UTLPropertyManager.h>
#include "primitives.h"
#include "UTLErrorHandler.hxx"
#include "UnisonVars.h"
#include "utl_ObjHdr.h"
#include "utl_ObjectAccessor.h"
#include "list"
#include "bitset"
#include "VarSites.h"
#include "UnisonVars.h"
#include "stdint.h"
#include <utl_PinML.h>
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"

bool UTL_UserFunctionContextSetup::InUserFunc = false;
int UTL_UserFunctionContextSetup::CurrentSite = -1;

utl_Sites PreviousSites(NO_SITES);

inline utl_Sites & UTL_GetActiveSitesInternal()
{
    utl_StdHdr & hd = reinterpret_cast<utl_StdHdr&>(ActiveSites);
    return *static_cast<utl_Sites*>(hd.LO.Ptr);
}

UTL_UserFunctionContextSetup::UTL_UserFunctionContextSetup(int site_number) : 
    PreviousSite(CurrentSite)// Keep track of the stack for recursive calls
{
  if (!InUserFunc)
  {
    InUserFunc = true;
    // this is so the users cannot interact with the drivers from a user function
    // when this is set the property manager will fault in its driver services
    UTL_PROPERTY_MANAGER::SetUserFunctionRunning(true);
    PreviousSites = UTL_GetActiveSitesInternal();
  }

  CurrentSite = site_number;

  // set active sites to the site passed in
  UTL_GetActiveSitesInternal().SetSite((SITE)site_number);
}


UTL_UserFunctionContextSetup::~UTL_UserFunctionContextSetup()
{
  CurrentSite = PreviousSite;
  // restore active sites 
  if (PreviousSite == -1)
  {
    InUserFunc = false;
    UTL_PROPERTY_MANAGER::SetUserFunctionRunning(false);
    UTL_GetActiveSitesInternal() = PreviousSites;
  }
  else
    UTL_GetActiveSitesInternal().SetSite((SITE)PreviousSite);
}
