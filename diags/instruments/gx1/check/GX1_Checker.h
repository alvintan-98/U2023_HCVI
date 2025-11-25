#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_Checker.h
//
// Purpose: Class declarations for all checker tasks.
//
// History:
//   20130506 - Lew Mullen
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "dev/DcvReg.h"
#include "GX1_DcvRegSmasher.h"

class PowerMonitorTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

//=======================================================================
// Generic BIST Test, for any resource-controlled BIST engine where
// the CSR register contains the pattern select, start, and BUSY bits.
//=======================================================================

class DcvSdramBist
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
    unsigned int edatAddr_PtrOffset;       // The hydrant pointer for edatAddr. To determine the depth.
    unsigned int statusRdy;          // memory controller init completed. This belongs in the STATUS Register


	bool runTest(const utl_IPinML iPins);

};


class ChkCleanup : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_EnableDutSafeMode : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_DisableDutSafeMode : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};


class GX1_BistTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class Spearless_BistTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

//=======================================================================

class CaptureMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class VmcMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class  SpearHydrantTest: public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

//////////////////////////////////////////////////////////////////////////
// Prototype board only (aka "Spearless")

class Spearless_DataBusTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class Spearless_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class Spearless_AdcTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class Spearless_CalResistorTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class Spearless_TemperatureTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

//////////////////////////////////////////////////////////////////////////
// Second prototype board (aka "Spearlet")

class Spearlet_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class Spearlet_AdcTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class Spearlet_DutIo : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class Spearlet_BistTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};


//////////////////////////////////////////////////////////////////////////
// GX1 (final board) only

class GX1_DataBusTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_PpmuRiseTimeChk : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

// derived class from dcvReg
class gx1_dcvReg : public LTXC::DCVAPI::dcvReg
{
	protected:
	virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
};


struct phxRegInfo;
class GX1_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	static LTXC::DCVAPI::DiagStatus GX_RegisterTest(
		const utl_IPinML& iPins,
		int   max_channels_per_section,
		const struct phxRegInfo *phxInfo);
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
	static int m_verbose;
};

// derived class from dcvRegSmasher
class gx1_dcvRegSmasher : public LTXC::DCVAPI::dcvRegSmasher
{
	protected:
	virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
};

class GX1_RegisterSmasher : public LTXC::DCVAPI::DcvTaskBase
{
public:
	static LTXC::DCVAPI::DiagStatus GX_RegisterSmasher(
		const utl_IPinML& iPins,
		int   max_channels_per_section,
		const struct phxRegInfo *phxInfo);
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
	static int m_verbose;
};

class GX1_AdcTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_CalResistorTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_TemperatureTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_DeltaTemperature : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_StableTemperature : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class GX1_PatternTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class HeatSinkTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_DataPathTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_DutIo : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class GX1_DgsTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};



