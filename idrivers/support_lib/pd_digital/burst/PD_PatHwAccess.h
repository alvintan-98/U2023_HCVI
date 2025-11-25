#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include <vector>
#include "testerbus/hwaccess/Register.h"

typedef enum { PD_CAPT_FC_OFF, PD_CAPT_FC_ON, PD_CAPT_FC_COND } PDCaptFcQualifier;
typedef enum { PD_CAPT_DC_OFF, PD_CAPT_DC_ON, PD_CAPT_DC_COND } PDCaptDcQualifier;
typedef enum { PD_HIST_CSR_ARM_OFF, PD_HIST_CSR_ARM_ON_A, PD_HIST_CSR_ARM_ON_B } PDHistCsrArm;
typedef enum { PD_CAPT_DATA, PD_CAPT_WAVEFORM, PD_CAPT_FAIL } PDCaptureMode;
typedef std::vector<LTXC::Core::HwStatus::ItemPtr> HwStatusItems;

class PD_PatSeqHwAccess {
public:
    PD_PatSeqHwAccess();

    // Clear pattern sequencer cache load enables.  This should be used rather than explicitly re-writing
    // each cache pointer and enable bit.
    void clearCacheLoadEnables(LTXC::Core::Register &reg) const;

    // Initiate pre-load of hardware caches before starting a burst
    void primeCaches(LTXC::Core::HWContext &hwc, HwStatusItems &patRunEnList, HwStatusItems &lvlBusyList) const;     // VGEN_CSR

    // Check the error from STATUS poller
    void checkStatus(LTXC::Core::HWContext &hwc, const std::string &callFrom, const std::string &burstName); 

    // Wait for cache pre-load to complete.  For best performance, initiate prime on all sequencers
    // before waiting for each sequencer to complete.
    void waitForPrimeDone(LTXC::Core::HWContext& hwc, HwStatusItems &patRunEnList, HwStatusItems &lvlBusyList); 

    // Stop sequencer and return it to the IDLE state                                    
    void stopSequencer(LTXC::Core::HWContext &hwc, HwStatusItems &patRunEnList) const;    // VGEN_CSR

    // Wait for all seqments to stop
    void waitForSequencerStop(LTXC::Core::HWContext &hwc, HwStatusItems &patRunens) const;

    // Returns true if any active sequencer is still running and not in KAP
    bool isSeqRunning(LTXC::Core::HWContext &hwc) const;                              // VGEN_CSR

    // Returns true if all active sequencers are running KAP  truct
    bool isSeqInKeepAlive(LTXC::Core::HWContext &hwc) const;                          // VGEN_CSR

    // Returns true if any active sequencer is still running.  if not check if it is in KeepAlive 
    bool isSeqRunningOrInKeepAlive(LTXC::Core::HWContext &hwc, bool *isInKeepAlive);

    // Returns true if sequencer encountered a STOP_FAIL microinsion            // VGEN_CSR
    bool hadStopFailInstruction(LTXC::Core::HWContext &hwc) const;
    bool hadStopFailInstruction(LTXC::Core::Register &reg) const;

    // Set start address and length for segment tables                         // PVSOT_PTR, PVSOT_LEN
    void setParallelSegTableLoadAddr(LTXC::Core::Register &reg, unsigned int addr, unsigned int length) const;
                                                                               // KAPVEC_PTR, KAPVEC_LEN     
    void setKeepAliveCacheLoadAddr(LTXC::Core::Register &reg, unsigned int addr, unsigned int length) const;   
        
    // Enable/disable the transition to keep-alive after a burst.  The keep-alive cache pointer must also be
    // loaded and enabled for keep-alive to operate.  The keep-alive enable can be changed while a burst is
    // currently in keep-alive mode, but the keep-alive cache pointer, length, and enable must not be changed.
    void setKeepAliveEnable(LTXC::Core::Register &reg, bool enable) const;

    // Set start address for a jump cache.
    // The loadEnable determines whether this jump cache will be pre-loaded by the "prime" operation.
    // Unused jump caches should be programmed with loadEnable false for best hardware performance
    // during the prime operation.
    void setJumpTableCacheLoadAddr(LTXC::Core::Register &reg, const unsigned int &addrBuffer) const;

    void setJSRI(LTXC::Core::HWContext &hwc, unsigned int idx, unsigned int offset, bool isShort) const;

    // Get sequencer flag state.  Throws exception if flagNum > 7.
    bool getSeqFlag(LTXC::Core::HWContext &hwc, unsigned int flagNum) const;           // SEQ_STAT_FLG

    // Bundle all stop on fail and stop on count and ignore fail count
    void setFccControl(LTXC::Core::Register &reg, unsigned int flag, bool sof_state, unsigned int soc_count, unsigned int if_count) const;

    // Returns total number of user cycles executed. A pattern TC_OFF / TC_ON pair will affect this count.
    unsigned int getTotalCycleCount(LTXC::Core::HWContext &hwc) const;    // FCC_TSTCB

    // Return the current instruction pointer
    unsigned int getCurrentInstructionPointer(LTXC::Core::HWContext &hwc) const; // PVP_IPTR

    // Returns pin fail count for resources in the given Register.  If multiple resources (pins) are
    // specified in the Register resources, a broadcast read will be performed, where the read of
    // multiple resources are OR-ed together.  Only pins on a single sequencer can be OR-ed together
    // in this manner.
    unsigned int getPinFailCount(LTXC::Core::HWContext &hwc) const;    // PFC_FAIL

    // Returns per-pin fail flags for each channel: need to perform 2 read for all 64 channels in the segment.
    unsigned int getPinFailFlags(LTXC::Core::HWContext &hwc) const; // PFC_FAIL
};

// ---------------------------------------------------------------------------------------------
//                                  Vector Memory Access Functions
// ---------------------------------------------------------------------------------------------
class PD_PatMemHwAccess {
public:
    PD_PatMemHwAccess();

    // Flush the pipeline when finished loading the vector load stream data.
    void flushVLDRegister(LTXC::Core::Register &reg) const;

    void resetVLDRegister(LTXC::Core::Register &reg) const;

    void resetDCMPRegister(LTXC::Core::Register &reg) const;

    void setDmaDCMPRegister(LTXC::Core::Register &reg) const;

    // Load stream data from buffer to pattern memory starting at vecAddr.  Uses DMA if useDma is true.
    // Throws exception if the buffer packet format is bad or the transfer encounters a CRC error.
    // The expected number of words to transfer and the expected CRC are encoded in the buffer packet.
    // There are multiple legal stream packet formats, depending on the type of data to be transferred.
    // See the hardware spec for legal packet format encoding.
    void loadStreamToPatMemory(LTXC::Core::Register &reg, const unsigned int &buffer, unsigned int numWrds, bool useDma) const;
    void completeLoadStreamToPatMemory(LTXC::Core::Register &reg) const;

    // Load the compressed data
    void loadCompressedStreamToPatMemory(const LTXC::Core::Resource &segRsrc, 
					 unsigned int startAddr,
					 const std::vector<std::vector<unsigned int> > & vBuf, 
					 const std::vector<std::vector<unsigned int> >& blockCompressedSize,
					 const std::vector<bool>& signalsToLoad, 
					 int signalCount, 
					 int currentBlock, 
					 bool dmaUsed, 
					 const std::vector<int> & pgidToSigIdLookup) const;
    // Load the compressed data
    void waitLoadCompressedStreamToPatMemory(LTXC::Core::Register &reg) const;

  // Load pattern DRAM data from buffer to pattern memory starting at vecAddr.  Uses DMA if useDma
  // is true.  The bufSize is the size of the buffer data as number of 32-bit words.
    void loadBufferToPatMemory(LTXC::Core::HWContext& hwc, const unsigned int &buffer, unsigned int bufSize,
                             unsigned int vecAddr, bool useDma) const;

    // Set the SIGNAL_ID and VLD_SIGNAL_ID registers
    void setSigIDRegister(LTXC::Core::Register &reg, int data_ratio, unsigned int sigId) const;

    // Disable the SIGNAL_ID for VLD_SIGNAL_ID register
    void disableSigIDRegister(LTXC::Core::Register &reg) const;

    // Set the Decompression Mode Register
    void setModeRegister(LTXC::Core::Register &reg, unsigned int mode) const;

    // Flush the pipeline when finished loading compressed data.
    void flushDCMPRegister(LTXC::Core::Register &reg) const;

    // Set opcode/operand fields at a given vector address.
    // Throws exception if the vecAddr, opcode, or operand are too big.
    void setOpcodeOperand(LTXC::Core::Register &reg, unsigned int startAddr, unsigned int vecAddr, unsigned int opcode, unsigned int operand) const;  // VMEM_DAT, VMEM_PAGE

    // Get opcode/operand fields at a given vector address.  Throws exception if the vecAddr is too big.
    // Provided if necessary (probably not).
    void getOpcodeOperand(LTXC::Core::Register &reg, unsigned int vecAddr, unsigned int * opcode, unsigned int * operand) const; //VMEM_DAT, VMEM_PAGE

    unsigned int getDramOperAddr(unsigned int vecAddr) const;

    void setVecAddr(LTXC::Core::Register &reg, unsigned int vecAddr) const;
};

// ---------------------------------------------------------------------------------------------
//                                  Data Capture Access Functions
// ---------------------------------------------------------------------------------------------

class PD_PatCaptHwAccess {
public:

    // Insure capture cache has been flushed to capture ram.  Must be done after a burst to insure
    // any partial cache data is transferred to capture ram.
    void flushCaptCache(LTXC::Core::HWContext &hwc) const;

    // Reset the capture store engine (clear all related registers)
    void resetCaptStoreEngine(LTXC::Core::HWContext &hwc) const;

    // Set/Get Current Capture address in capture memory // CSC_PTR
    // When this value is == CSC_LEN, it will stop capture
    void setCurrentCaptAddress(LTXC::Core::HWContext &hwc, unsigned int addr) const;       

    unsigned int getCurrentCaptAddress(LTXC::Core::HWContext &hwc) const;  // CSC_PTR

    // Set number of cycles to delay from burst start before capturing
    void setCaptStartCycle(LTXC::Core::HWContext &hwc, unsigned int cycleCount, PDCaptureMode mode) const;
                                             // CGEN_TRIG_CNT, CGEN_INPUT_FILT_CSR (TRIG_MD), CGEN_CSR (MODE)

    // Setup memory for waveform capture
    void setupWFCaptureControl(LTXC::Core::HWContext &hwc ) const;
                                             // CGEN_CSR, CLC_CSR

    // Set ARM vector address, and is only used in ARM-on-Vector mode
    void setArmStartAddress(LTXC::Core::HWContext &hwc, unsigned int startAddress) const;
                                             // CGEN_ARM_ADR, CGEN_INPUT_FILT_CSR (ARM_MD)

    // Set proper trigger and arm mode in accordance with the trigger "start cycle"
    // and arm "start address" parameters
    void setTriggerAndArmMode(LTXC::Core::HWContext &hwc, int startCycle, int startAddress ) const;
                        // CGEN_INPUT_FILT_CSR (TRIG_MD, ARM_MD) CGEN_TRIG_CNT CGEN_ARM_ADR

    // Set maximum number of cycles to capture
    void setCaptMaxSampleCount(LTXC::Core::HWContext &hwc, unsigned int count) const;
                                             // CGEN_LEN, CGEN_INPUT_FILT_CSR (STR_MD)

    // Set trigger mode. Useful when we need restore previously saved values
    void setCaptTriggerMode(LTXC::Core::HWContext &hwc, unsigned int mode) const;
											// CGEN_INPUT_FILT_CSR (TRIG_MD)

    // Set Arm mode. Useful when we need restore previously saved values
    void setCaptArmMode(LTXC::Core::HWContext &hwc, unsigned int mode) const;
											// CGEN_INPUT_FILT_CSR (ARM_MD)

    // Set operational qualifier for DC field in pattern vectors
    void setDCQualifyMode(LTXC::Core::HWContext &hwc, unsigned int mode) const;
                                             // CGEN_INPUT_FILT_CSR (DC_QUAL_MD)

    // Get Arm start address
    int getArmStartAddress(LTXC::Core::HWContext &hwc) const;   // CGEN_ARM_ADR

    // Get number of cycles to delay from burst start before capturing
    int getCaptStartCycle(LTXC::Core::HWContext &hwc) const;   // CGEN_TRIG_CNT

    // Get maximum number of cycles to capture
    int getCaptMaxSampleCount(LTXC::Core::HWContext &hwc) const;	// CGEN_LEN

    // Get Data Capture Qual mode
    int getDCQualMode(LTXC::Core::HWContext &hwc) const;   // CGEN_INPUT_FILT_CSR - DC_QUAL_MD

    // Get Trig mode
    int getCaptTrigMode(LTXC::Core::HWContext &hwc) const;   // CGEN_INPUT_FILT_CSR - TRIG_MD

    // Get ARM mode
    int getCaptArmMode(LTXC::Core::HWContext &hwc) const;   // CGEN_INPUT_FILT_CSR - ARM_MD

    // Set starting address in capture load cache (CLC)
    void setCLCStartAddress(LTXC::Core::HWContext &hwc, unsigned int addr) const;	// CLC_DAT_P

    // Get the capture load pointer. This will tell how many 32 bit words are
    // currently captured in CLC
    unsigned int getCaptureDataPtr(LTXC::Core::HWContext &hwc) const;		// CLC_DAT_P

    // Special function to allow registering a set of returned capture data in a simulation EUT context only
    void setSimCaptData(std::vector<unsigned int>* data);

    // Retrieve numCycles (records) of capture data beginning from capture ram startAddr.
    // Uses DMA if useDma is true.
    //
    // The caller is responsible for not requesting data beyond the valid captured data.
    // Returns data in a user-supplied buffer which must be properly sized to hold all
    // the returned data.  The bufSize (as number of 32-bit words) parameter allows this
    // function to verify that a buffer overrun will not occur.  Each requested cycle
    // returns from 3 to 7 words, as determined by the current setting of the WORDN field
    // of the DCM_MAP_P register.  The default value for the WORDN field will return 5 words
    // per cycle.  See hardware spec for decoding of returned data.
    void getCaptureData(LTXC::Core::HWContext &hwc, unsigned int startAddr, unsigned int dataSize,
                        std::vector<unsigned int> &buffer, bool useDma) const;
                                            // CLC_CSR (MODE), CLC_DAT_P, CLC_DAT
    void getFailCaptureData(LTXC::Core::HWContext &hwc, unsigned int startAddr, 
                        std::vector<unsigned int> &buffer, unsigned int bufSize) const;

};

// ---------------------------------------------------------------------------------------------
//                                  History Capture Access Functions
// ---------------------------------------------------------------------------------------------

class PD_HistRamHwAccess {
public:
    
    // Reset History Ram
    // In normal mode, No Wrap, arm immidiatly, trigger off and capture fail only
    void resetHistRamCapture(LTXC::Core::Register &reg, bool captureAll=false, bool enableLog16=false) const;

    // Get the next write address pointer in history ram
    unsigned int getHistRamWriteAddressPtr(LTXC::Core::HWContext &hwc) const; // HIST_WADR

    // Get History Ram fail data information
    void getHistRamFailInfo(LTXC::Core::HWContext &hwc, unsigned int startAddr, int numEntries,
                std::vector<unsigned int> &vecAddr, std::vector<unsigned int> &vecCycle, 
                std::vector<unsigned int> &vecBuffer) const; 

private:
        // Get HistoryRam final fail data
    void getHistRamFailDat(LTXC::Core::Register &reg, unsigned int startAddr, 
                std::vector<unsigned int> &buffer, unsigned int bufSize) const;  // HIST_FAILDAT_P  
   
        // Get HistoryRam parallel pattern vector generator address at the hydrant pointer
    void getHistRamParVecAddr(LTXC::Core::Register &reg, unsigned int startAddr,
                std::vector<unsigned int> &buffer, unsigned int bufSize) const; // HIST_PVPGADDR
   
    // Query current history ram tester cycle counter
    void getHistRamTestCycleCounter(LTXC::Core::Register &reg, unsigned int startAddr,
                std::vector<unsigned int> &buffer, unsigned int bufSize) const;   // HIST_TSTC

};

enum QUALIFY_MODE
{
	DC_DISABLED = 0,
	DC_ALWAYS = 1,
	DC_RANGE = 2
};

// ---------------------------------------------------------------------------

//
// Purpose: Utility class to automatically enable the tester bus tracer for registering
//          all register read/write operation to log file.
//          Destruction of object, disables the tracer (if enabled).
//
// Setup  : setenv SIM_TRACE_FILE <filePath/Name>      // absolute path to log filename
//          setenv SIM_TRACE_ENABLE "0,Process=utlrt"  // enable the tracer for Process utlrt and disable it by default
//                                                     // It will be dynamically enabled/disabled using PD_TesterBusTracer usage.
//          setenv PD_TRACER_DEBUG 0x1                 // To enable Pat_LoadSlice trace
//
// Usage  : PD_TesterBusTracer Tracer;               // To enable the tracer (if not already enabled)
//          PD_TesterBusTracer Tracer(true);         // To enable the tracer (if not already enabled)
//          PD_TesterBusTracer Tracer(PDLoadSlice);  // To enable the tracer (based on PD_TRACER_DEBUG environment variable)
//
// Example: $ setenv SIM_TRACE_FILE $HOME/SimTrace/SwTraceLog
//          $ setenv SIM_TRACE_ENABLE "0,Process=utlrt"
//          $ setenv PD_TRACER_DEBUG 0x1             // To enable PD_TesterBusTracer with PdTracerEnum
//          $ launcher -f
//
class PD_TesterBusTracer {
private:
    bool tracerEnabled;

    static unsigned int GetTracerBits();
    PD_TesterBusTracer(const PD_TesterBusTracer& other); // Not implemented
    PD_TesterBusTracer& operator=(const PD_TesterBusTracer& other); // Not implemented

public:
    enum PdTracerEnum {
        Pat_LoadSlice = 0x001,
        WFC_Execute   = 0x002,
        RA_PatSelect  = 0x010,
        RA_RPTI       = 0x020,
        RA_TimesetMap = 0x040,
        PB_ExecPrep   = 0x080,
        PB_Execute    = 0x100,
        Pat_UpdateRepeatCount = 0x200,
        RA_TimingExec = 0x400
    };

    // Constructor to enable the tracer based on PD_TRACER_DEBUG environment variable, otherwise no-action
    PD_TesterBusTracer(const PdTracerEnum flag);

    // Constructor to enable the unconditionally
    PD_TesterBusTracer(const bool enableTrace = true);

    // Disable the tracer (if enabled by its constructor), otherwise no-action
    ~PD_TesterBusTracer();
}; // class PD_TesterBusTracer

// ---------------------------------------------------------------------------
