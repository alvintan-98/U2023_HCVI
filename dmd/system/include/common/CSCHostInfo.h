//*****************************************************************************
//
//  $Workfile: CSCHostInfo.h $
//
//-----------------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
// All rights reserved
//
// @Version:
//*****************************************************************************
#ifndef INCLUDE_HostInfo_H
#define INCLUDE_HostInfo_H

#include <string>

//##----------------------------------------------------------------------------
//## CLASS
//##
//##     CSCHostInfo
//##
//## DESCRIPTIONS
//##
//##     This class is to get host information
//##
//##----------------------------------------------------------------------------
class CSCHostInfo {
  public:

   ~CSCHostInfo();

   static std::string getHostName();

   static std::string getCpuSpeed();


   static std::string getRFDNSName() { return "RFSubsystem"; }

};

#endif // INCLUDE_HostInfo_H
