#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include <vector>
#include "testerbus/hwaccess/Register.h"
#include "digital/apps/DIGITAL_SUPPORT.h"

// ---------------------------------------------------------------------------------------------
//                                  Stinger PE Hardware Access Functions
// ---------------------------------------------------------------------------------------------

class GX_DigitalHwAccess {
  public:
    void getDriveState(unsigned int regData,UTL::DIGITAL_DRV_STATE& drvState);
    void setDriveMode(LTXC::Core::Register &reg,UTL::DIGITAL_DRV_MODE drvMode) const;
    void getDriveMode(unsigned int regData,UTL::DIGITAL_DRV_MODE& drvMode);
    void setLoadMode(LTXC::Core::Register &reg,UTL::DIGITAL_LOAD_MODE loadMode) const;
    void getLoadMode(unsigned int regData,UTL::DIGITAL_LOAD_MODE & loadMode);
    void setDCLConnect(LTXC::Core::Register &reg,UTL::CONNECT_STATE connectState) const;
    unsigned short convertVoltToHex(double voltage);
    double convertHexToVolt(unsigned short hex);
    double getRlvRange(const double rlv) const;
    unsigned int convertRlvToBit(double rlvRange) const;
    unsigned short convertRlvToHex(double rlv) const;
};


