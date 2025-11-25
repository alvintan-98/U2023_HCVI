#pragma once
/*************************************************************************\
* (c) Copyright 2015-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_Checker.h
//
// Purpose: Class declarations for all checker tasks.
//
// History:
//   20150916 - 
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "dev/DcvReg.h"

#define	SYS_CONFIG_READY	1


#if (!SYS_CONFIG_READY)
struct phxRegInfo
{
   const char* regName;
   unsigned int regNum;  //Numeric constant for register address
   unsigned int wrMask;
   unsigned int weMask;
   unsigned int rdMask;
   unsigned int segNum;
   unsigned int regFmt;  // Resource spacing - One register per how many resources
   unsigned int specialHandling;  // for instrument-specific test code
};
#endif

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

class DPS1_BistTest : public LTXC::DCVAPI::DcvTaskBase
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

// derived class from dcvReg
class DPS1_dcvReg : public LTXC::DCVAPI::dcvReg
{
	protected:
	virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
};

struct phxRegInfo;
class DPS1_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	static LTXC::DCVAPI::DiagStatus DPS_RegisterTest(
		const utl_IPinML& iPins,
		int   max_channels_per_section,
		const struct phxRegInfo *phxInfo);
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
	static int m_verbose;
};

class DPS1_DutIOTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class DPS1_PwrCalculationTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	int	verbose;

	void	InitParams(const utl_IPinML& iPins);
	void	GetParams();

	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class DPS1_DataMemTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	int	verbose;

	void	InitParams(const utl_IPinML& iPins);
	void	GetParams();

	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class DPS1_FpgaRevTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class DPS1_CalBusConnectTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) ;
};

class DPS1_CurrentSinkTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class DPS1_InterSampleDelayTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) ;
};

class DPS1_TriggerTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class DPS1_CalFactorTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&) {};
};

class DPS1_Ref3V0Test : public LTXC::DCVAPI::DcvTaskBase
{
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class DPS1_PathDropKelvinTest : public LTXC::DCVAPI::DcvTaskBase
{
	int	verbose;
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class DPS1_GangSwitchTest : public LTXC::DCVAPI::DcvTaskBase
{
	int	verbose;
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class DPS1_GangIClampTest : public LTXC::DCVAPI::DcvTaskBase
{
	int	verbose;
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class DPS1_GangClampSwitchTest : public LTXC::DCVAPI::DcvTaskBase
{
	int	verbose;
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class DPS1_SwitchAmplifierTest : public LTXC::DCVAPI::DcvTaskBase
{
	int	verbose;
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class DPS1_LowSenseCMRTest : public LTXC::DCVAPI::DcvTaskBase
{
	int	verbose;
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};

class DPS1_PowerTest : public LTXC::DCVAPI::DcvTaskBase
{
	int	verbose;
public:
	virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
	virtual void TaskSetup(const utl_IPinML&) {};
	virtual void TaskCleanup(const utl_IPinML&);
};
