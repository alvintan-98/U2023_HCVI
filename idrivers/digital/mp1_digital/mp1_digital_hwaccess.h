#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include <vector>
#include "testerbus/hwaccess/Register.h"
#include "digital/apps/DIGITAL_SUPPORT.h"

// ---------------------------------------------------------------------------------------------
//                                  Tornado PE Hardware Access Functions
// ---------------------------------------------------------------------------------------------

class MP_DigitalHwAccess {
  public:
    void setDriveMode(LTXC::Core::Register &reg, UTL::DIGITAL_DRV_MODE drvMode) const;
    void getDriveMode(unsigned int regEnPath, unsigned int regDaPath, UTL::DIGITAL_DRV_MODE& drvMode);
    void setLoadMode(LTXC::Core::Register &reg, UTL::DIGITAL_LOAD_MODE loadMode) const;
    void getLoadMode(unsigned int regData, UTL::DIGITAL_LOAD_MODE & loadMode);
    void setDCLConnect(LTXC::Core::Register &reg, UTL::CONNECT_STATE connectState) const;
    void setDiffMode(LTXC::Core::Register &reg, UTL::DIGITAL_DIFF_MODE drvMode) const;
    void getDiffMode(
      unsigned int regDaPath,
      unsigned int regPwrDn3,
      unsigned int regCmpPath,
      UTL::DIGITAL_DIFF_MODE & diffMode);
    void setDriveState(LTXC::Core::Register &reg, UTL::DIGITAL_DRV_STATE drvState) const;
    void getDriveState(unsigned int regData, UTL::DIGITAL_DRV_STATE& drvState);
};


