
#if !defined(_TASK_DPIN96_DIAG_H_)
#define      _TASK_DPIN96_DIAG_H_

/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   taskDpin96Diag.h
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

class CSCDcComparatorPretestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcDriverPretestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcFV16PretestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcClampPretestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcMVPretestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcFIPretestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcMIPretestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcCompMIPretestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDispCorValWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDispErrorsWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDispOverallWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDumpCalConstWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDispErrorsPerChanWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
    void UpdateCharParams();

private:
	int	m_iChan;
};

class CSCDispErrorsPerCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
    void UpdateCharParams();

private:
	int	m_iCalItem;
};

class CSCDispLimitsWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDacCalWrapper: public CTaskBase
{
public:
    CSCDacCalWrapper()  {};
    ~CSCDacCalWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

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

class CSCAdcDiagAbridgedWrapper: public CTaskBase
{
public:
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

class CSCRegWriteStressWrapper: public CTaskBase
{
public:
    CSCRegWriteStressWrapper()  {};
    ~CSCRegWriteStressWrapper()  {};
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

class CSCMcDramWalk1Wrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcDramCaptureWalk1Wrapper: public CTaskBase
{
public:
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


class CSCDcmScramblerTestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcDMALoadWrapper: public CTaskBase
{
public:
    CSCMcDMALoadWrapper()  {};
    ~CSCMcDMALoadWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcDMALoadStressWrapper: public CTaskBase
{
public:
    CSCMcDMALoadStressWrapper()  {};
    ~CSCMcDMALoadStressWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcParallelLoadWrapper: public CTaskBase
{
public:
    CSCMcParallelLoadWrapper()  {};
    ~CSCMcParallelLoadWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMcScanLoadWrapper: public CTaskBase
{
public:
    CSCMcScanLoadWrapper()  {};
    ~CSCMcScanLoadWrapper()  {};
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

class CSCPmuHVLeakageWrapper: public CTaskBase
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

class CSCCalBusStateTestWrapper: public CTaskBase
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

class CSCScanStressWrapper: public CTaskBase
{
public:
    CSCScanStressWrapper()  {};
    ~CSCScanStressWrapper()  {};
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

class CSCCheckTriggerFromDibuWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

//************************************

class CSCDpinTestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCVernierCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMultiBoardAcWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCAcContinuityWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDumpAcCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};


class CSCACMimiCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};



class CSCMcTightPatternBurstWrapper: public CTaskBase
{
public:
    CSCMcTightPatternBurstWrapper()  {};
    ~CSCMcTightPatternBurstWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};



class CSCACVernierFuncWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};


class CSCVmcVecMemoryFillWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCVmcVecMemoryShiftAndFillWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCVmcVecMemoryFpgaMemoryTestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCVmcVecMemoryInsertWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCVmcVecMemoryDeleteWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcmMemoryFillWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcmMemoryShiftAndFillWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcmFpgaMemoryTestWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDramCheckUpWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcmCheckUpWrapper: public CTaskBase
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
    void UpdateCharParams(void);
};

class CSCC2CWideCompareWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCSlot2SlotCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCMultiPinVernierCalWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
    void UpdateCharParams(void);
private:
	std::string m_chnlList;
};

class CSCNvmGetMirror : public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCNvmMirror : public CTaskBase
{            
public:      
    virtual void registerTask();
    virtual int  runTask();
};

class CSCCreateDeskewFileWrapper : public CTaskBase
{            
public:      
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDcmDeserWrapper: public CTaskBase
{
public:
    CSCDcmDeserWrapper()  {};
    ~CSCDcmDeserWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCDutIoWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCCalDumpWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};
class CSCCalEEPRomStoreWrapper : public CTaskBase
{
public:
    CSCCalEEPRomStoreWrapper ()  {};
    ~CSCCalEEPRomStoreWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};
class CSCCalEEPRomRestoreWrapper : public CTaskBase
{
public:
    CSCCalEEPRomRestoreWrapper()  {};
    ~CSCCalEEPRomRestoreWrapper()  {};
    virtual void registerTask();
    virtual int  runTask();
};

class CSCScanRWaveWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

class CSCCleanUpWrapper: public CTaskBase
{
public:
    virtual void registerTask();
    virtual int  runTask();
};

#endif   //   _TASK_DPIN96_DIAG_H_
