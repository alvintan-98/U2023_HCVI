#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
///////////////////////////////////////////////////////
// Common Helpers to TAILOR physical idrivers for TAILOR family on Diamondx
///////////////////////////////////////////////////////

#include "dev/UnisonDriver.h"

namespace LTXC {
  namespace Tailor {
class UTL_TAILOR_PR_ABUS_CONNECT_QUERY : public UTL_PROPERTY_STRUCT_PINML
{
public:
  UTL_TAILOR_PR_ABUS_CONNECT_QUERY(UTL_PROPERTY_MANAGER *const tailorPM);
  virtual ~UTL_TAILOR_PR_ABUS_CONNECT_QUERY() {}

  void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);

private:
  UTL_PROPERTY_MANAGER *const tailorPM;
};

// Connect/Disconnect board internal CALBUS and to tester calbus
class UTL_TAILOR_PR_ABUS_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
  UTL_TAILOR_PR_ABUS_CONNECT_SETUP(UTL_PROPERTY_MANAGER *const tailorPM);
  virtual ~UTL_TAILOR_PR_ABUS_CONNECT_SETUP() {}

  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

private:
  UTL_PROPERTY_MANAGER *const tailorPM;
};

  }
}
