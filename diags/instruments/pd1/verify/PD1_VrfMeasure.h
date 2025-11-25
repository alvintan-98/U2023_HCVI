#pragma once

/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_VrfMeasure.h
//
// Purpose: 
//
// History:
//          11/04/2014 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "common/PD1_DacTransfer.h"


class utl_IPinML;
class DcvMeter;

// this class is for the Continuity DAC mesurement for cal 
class PD_ContinuityDacVrf : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_ContinuityDacVrf() {};
    virtual ~PD_ContinuityDacVrf() {};

private:
    bool VrfContinuityDac(const utl_IPinML& iPins);
};

// this class is for the Leakage DAC mesurement for cal 
class PD_LeakageDacVrf : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_LeakageDacVrf() {};
    virtual ~PD_LeakageDacVrf() {};

private:
    bool VrfLeakageDac(const utl_IPinML& iPins);
};

// this class is for the High Voltage DAC mesurement for cal 
class PD_HighVoltageDacVrf : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_HighVoltageDacVrf() {};
    virtual ~PD_HighVoltageDacVrf() {};

private:
    bool VrfHighVoltageDac(const utl_IPinML& iPins);
};

// this class is for the ADC mesurement for cal 
class PD_AdcVrf : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_AdcVrf() {};
    virtual ~PD_AdcVrf() {};

private:
    bool VrfAdc(const utl_IPinML& iPins);
};

// this class is for the ADC mesurement for cal 
class PD_AdcErrorVrf : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_AdcErrorVrf() {};
    virtual ~PD_AdcErrorVrf() {};

private:
    bool VrfAdcError(const utl_IPinML& iPins);
};

// this class is for the Leakage DAC mesurement for cal 
class PD_LeakageContinuityDacVrf : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_LeakageContinuityDacVrf() {};
    virtual ~PD_LeakageContinuityDacVrf() {};

private:
    bool VrfLeakageContinuityDac(const utl_IPinML& iPins, int numTestPoints);
};
