















                            OBSOLETE FILE







#if !defined(_TASK01_H_)
#define      _TASK01_H_

/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   Task01.h
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains wrapper class declarations for the Diamond diags.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * Jun 27, 2005 B. White       -  Created
 *-------------------------------------------------------------------------------
 * INCLUDES
 */

#include "dcTaskBase.h"


class CSCDumpDP96BoardVersionsWrapper: public CTaskBase
{
public:
    CSCDumpDP96BoardVersionsWrapper();
    ~CSCDumpDP96BoardVersionsWrapper();
    virtual void registerTask();
    virtual int  runTask();
};


class CSCCaldiagInitWrapper: public CTaskBase
{
public:
    CSCCaldiagInitWrapper();
    ~CSCCaldiagInitWrapper();
    virtual void registerTask();
    virtual int runTask();
};


class CSCDriverRefDiagWrapper: public CTaskBase
{
public:
    CSCDriverRefDiagWrapper();
    ~CSCDriverRefDiagWrapper();
    virtual void registerTask();
    virtual int  runTask();
};


class CSCCompareRefDiagWrapper: public CTaskBase
{
public:
    CSCCompareRefDiagWrapper();
    ~CSCCompareRefDiagWrapper();
    virtual void registerTask();
    virtual int  runTask();
};

class CSCAdcDiagWrapper: public CTaskBase
{
public:
    CSCAdcDiagWrapper()  {};
    ~CSCAdcDiagWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};


class CSCBaseRegTestWrapper: public CTaskBase
{
public:
    CSCBaseRegTestWrapper()  {};
    ~CSCBaseRegTestWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCPateRegTestWrapper: public CTaskBase
{
public:
    CSCPateRegTestWrapper()  {};
    ~CSCPateRegTestWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};


class CSCPmuFIMIWrapper: public CTaskBase
{
public:
    CSCPmuFIMIWrapper()  {};
    ~CSCPmuFIMIWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCPmuFVMVWrapper: public CTaskBase
{
public:
    CSCPmuFVMVWrapper()  {};
    ~CSCPmuFVMVWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCCheckBIWrapper: public CTaskBase
{
public:
    CSCCheckBIWrapper()  {};
    ~CSCCheckBIWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCPeTempWrapper: public CTaskBase
{
public:
    CSCPeTempWrapper()  {};
    ~CSCPeTempWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDriverDisableWrapper: public CTaskBase
{
public:
    CSCDriverDisableWrapper()  {};
    ~CSCDriverDisableWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCPmuClampWrapper: public CTaskBase
{
public:
    CSCPmuClampWrapper()  {};
    ~CSCPmuClampWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCHiSpeedCmpWrapper: public CTaskBase
{
public:
    CSCHiSpeedCmpWrapper()  {};
    ~CSCHiSpeedCmpWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcDramWrapper: public CTaskBase
{
public:
    CSCMcDramWrapper()  {};
    ~CSCMcDramWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcDramStressWrapper: public CTaskBase
{
public:
    CSCMcDramStressWrapper()  {};
    ~CSCMcDramStressWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcDramStressCaptureWrapper: public CTaskBase
{
public:
    CSCMcDramStressCaptureWrapper()  {};
    ~CSCMcDramStressCaptureWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcPatternBurstWrapper: public CTaskBase
{
public:
    CSCMcPatternBurstWrapper()  {};
    ~CSCMcPatternBurstWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCCeTestWrapper: public CTaskBase
{
public:
    CSCCeTestWrapper()  {};
    ~CSCCeTestWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcBitWalkWrapper: public CTaskBase
{
public:
    CSCMcBitWalkWrapper()  {};
    ~CSCMcBitWalkWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcDriverLeakageWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcDriverLeakageInternalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcDriverLeakageLooseWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcRepeatWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcMultRepeatWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcProgressiveRepeatWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcLoopWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcLoopBoundaryWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcFailLastVecWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcFailPerChannelWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcCaptureFailWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcMultiPeriodWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDMMcheckWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCACDiagWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCACCharWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCScanPatternWrapper: public CTaskBase
{
public:
    CSCScanPatternWrapper()  {};
    ~CSCScanPatternWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCVMCSequencerWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcExpandedPeriodBitsTestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCChkRegmOmniWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCChkRegmMcWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCChkPgBracSfWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCChkPgBracScfWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCACDoublePulseWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCSlewRateWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCPmuVForceMeasureWrapper: public CTaskBase
{
public:
    CSCPmuVForceMeasureWrapper()  {};
    ~CSCPmuVForceMeasureWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCICVPRAMexMemTestWrapper: public CTaskBase
{
public:
    CSCICVPRAMexMemTestWrapper()  {};
    ~CSCICVPRAMexMemTestWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCEnableDriversWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCCheckTriggerWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCC2CWideWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCCreateDeskewFileWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};
#endif   //   _TASK01_H_
