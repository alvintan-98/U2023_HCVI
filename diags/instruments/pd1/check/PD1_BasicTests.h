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
// Module: PD1_BasicTests.h
//
// Purpose: Contains PD Basic Test definition.
//
// History:
//          10/13/2014 Anthony T..  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "common/PD1_DacTransfer.h"

class utl_IPinML;

// Chip ID Test
class PD_ChipIdTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

class PD_HardwarePresentTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

//=======================================================================
// Generic BIST Test, for any resource-controlled BIST engine where
// the CSR register contains the pattern select, start, and BUSY bits.
//=======================================================================

class DcvDdrBist
{
public:
    const char *fpgaName;            // fpga name (also the subtitle)
    int csrAddr;                     // BIST Control and Status (CSR register)
    int dpthAddr;                    // BIST Depth register
    int eadrAddr;                    // BIST Error Address register
    int edatAddr;                    // BIST Error Bits register
    unsigned int depthVal;           // size (e.g. number of bytes) to be tested
    unsigned int patSelWe;           // pattern select enable in CSR register
    unsigned int patSelOffset;       // pattern select shift offset in CSR register
    unsigned int bistStartVal;       // writing this to CSR starts the BIST test
    unsigned int bistErrFlag;        // BIST error flag in CSR register
    unsigned int edatAddr_Ptr;       // The hydrant pointer for edatAddr.
    unsigned int edatAddr_Ptr_WE;    // The hydrant pointer write-enable for edatAddr.
    unsigned int edatAddr_PtrOffset; // The hydrant pointer for edatAddr. To determine the depth.
    unsigned int statusDdrInit;      // memory controller init error. This belongs in the STATUS Register

    bool runTest(const utl_IPinML iPins);
};

class PD_DdrBistTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

class PD_DdrMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// Power Monitor Test
class PD_PowerMonitorTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// Temperature Test
class PD_TemperatureTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// Trigger Test
class PD_TriggerTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// BusAccess Test
class PD_BusAccessTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
};

// ContinuityDac Test
class PD_ContinuityDacTest : public DacTransferBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool TestContinuityDac(const utl_IPinML& iPins);
};

// LeakageDac Test
class PD_LeakageDacTest : public DacTransferBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool TestLeakageDac(const utl_IPinML& iPins);
};

// HighVoltageDac Test
class PD_HighVoltageDacTest : public DacTransferBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool TestHighVoltageDac(const utl_IPinML& iPins);
};

// AdcTimeout Test
class PD_AdcTimeoutTest : public DacTransferBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
    bool isAdcTimeout(const utl_IPinML& iPins);
    void clearAdcTimeout(const utl_IPinML& iPins);
    bool TestAdcTimeout(const utl_IPinML& iPins);
};

// AdcPath Test
class PD_AdcPathTest : public DacTransferBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool TestAdcPath(const utl_IPinML& iPins);
};

// HighSampleRate Test
class PD_HighSampleRateTest : public DacTransferBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool TestHighSampleRate(const utl_IPinML& iPins);
};

// AdcNoise Test
class PD_AdcNoiseTest : public DacTransferBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool TestAdcNoise(const utl_IPinML& iPins);
};

// Basic Test Startup
class PD_BasicTestStartup : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// Basic Test Cleanup
class PD_BasicTestCleanup : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};

