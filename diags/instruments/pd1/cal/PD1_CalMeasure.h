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
// Module: PD1_CalMeasure.h
//
// Purpose: 
//
// History:
//          10/28/2014 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "common/PD1_DiagUtil.h"
#include "common/PD1_DacTransfer.h"


class utl_IPinML;
class DcvMeter;

class PinInfoStatusData{
 public:
    std::vector<double> meas1D;
    std::vector<double> expect1D;
    int slot;
    int chNum;
    bool isPass;
    PinInfoStatusData() : slot(-1), chNum(-1), isPass(true) {}
    PinInfoStatusData(const PinInfoStatusData &from);
    PinInfoStatusData & operator=(const PinInfoStatusData&);
};

// this class is for the Continuity DAC mesurement for cal 
class PD_ContinuityDacCal : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void SaveCalDataToFile(int slot,int channel, double value) {};
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_ContinuityDacCal() {};
    virtual ~PD_ContinuityDacCal() {};

private:
    bool CalContinuityDac(const utl_IPinML& iPins);
};

// this class is for the Leakage DAC mesurement for cal 
class PD_LeakageDacCal : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void SaveCalDataToFile(int slot,int channel, double value) {};
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_LeakageDacCal() {};
    virtual ~PD_LeakageDacCal() {};

private:
    bool CalLeakageDac(const utl_IPinML& iPins);
};

// this class is for the High Voltage DAC mesurement for cal 
class PD_HighVoltageDacCal : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void SaveCalDataToFile(int slot,int channel, double value) {};
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_HighVoltageDacCal() {};
    virtual ~PD_HighVoltageDacCal() {};

private:
    bool CalHighVoltageDac(const utl_IPinML& iPins);
};

// this class is for the ADC mesurement for cal 
class PD_AdcCal : public DacTransferBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void SaveCalDataToFile(int slot,int channel, double value) {};
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool init(const utl_IPinML& iPins) { return true; };
    PD_AdcCal() {};
    virtual ~PD_AdcCal() {};

private:
    bool CalAdc(const utl_IPinML& iPins);
};

