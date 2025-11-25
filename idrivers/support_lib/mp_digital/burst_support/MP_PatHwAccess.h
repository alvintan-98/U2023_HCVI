#pragma once

// This file contains thin functions to read/write tester registers.  Each function requires
// a TesterBus Register object as a parameter.  The Register object should have the resources
// (channels) upon which it will operate preset by calling "reg.setResources(rsrcs)" before
// passing it to these functions.  Internally, each function relies on the TesterBus mechanisms
// to address specific registers.
// 
// An example use of some of these functions using the TesterBus Resource iterators:
//
//     void MP_PatternExec::Execute()
//     {
//         // get register object from current hardware context for this CPU thread
//         Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
//         Core::Register &reg(hwc.getRegister());
//     
//         // get/create helper objects
//         UTLBurstExecSupport beSup(burstId);
//         PatSeqHwAccess pAcc;
//     
//         // for each DigitalSlice in this pattern burst
//         for (UTLDigitalSliceIter sliceIter(beSup).Begin(); !sliceIter.End(); ++sliceIter) {
//     
//             // get the slice resources (channels) of my instrument hardware type
//             PinML slicePins = beSup.GetPins(*sliceIter);
//             utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
//             iPins.SetFilter(utl_HWAttr(myHwType));
//             const Core::Resource &myRsrcs(iPins.GetFilteredTesterBusResource());
//     
//             // iterate the hardware segments in the slice channels of my hardware type
//             for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
//
//                 // set channels to operate upon for this segment
//                 reg.setResources(*segItr);
//
//                 // perform various operations on the segment resources
//                 pAcc.setIgnoreCount(reg, slice.ignoreCount);
//                 pAcc.setStopOnFailEnable(reg, slice.stopOnFailEnable);
//                 pAcc.setParallelSegTableLoadAddr(reg, slice.parSegTabAddr, slice.parSegTabLength);
//                 pAcc.primeCaches(reg);
//             }
//         }
//     }
//
//
// Another example use of one of these functions:
//
//     // DIGITAL.SetFlag(int flagNum, BoolM state) sets sequencer flag to different state
//     // per site by calling something like the following in the physical driver.
//     void doSetFlag(int flagNum, BoolM state)
//     {
//         // get register object from current hardware context for this CPU thread
//         LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
//         LTXC::Core::Register &reg(hwc.getRegister());
//     
//         // get/create helper objects
//         UTLBurstExecSupport beSup(burstId);
//         PatSeqHwAccess pAcc;
//     
//         // for each DigitalSlice in this pattern burst
//         for (UTLDigitalSliceIter sliceIter(beSup).Begin(); !sliceIter.End(); ++sliceIter) {
//     
//             // get the slice resources (channels) of my hardware type
//             PinML slicePins = beSup.GetPins(*sliceIter);
//             utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
//             iPins.SetFilter(utl_HWAttr(myHwType));
//             const Core::Resource &myRsrcs(iPins.GetFilteredTesterBusResource());
//     
//             // for each site, set the per-site flag on all segments within that site
//             for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
//     
//                 LTXC::Core::Resource siteRsrcs = How do I get this??
//     
//                 // iterate the hardware segments in the per-site slice channels of my hardware type
//                 for (LTXC::Core::SegmentRsrcIter segItr(siteRsrcs); !segItr.atEnd(); ++segItr) {
//                     reg.setResources(*segItr);
//                     pAcc.setSeqFlag(reg, flagNum, state[*siteIter]);
//                 }
//             }
//         }
//     }


#include <vector>

namespace LTXC {
  namespace Core {
    class HWContext;
    class Register;
  }
}

typedef enum { MP_CAPT_FC_OFF, MP_CAPT_FC_ON, MP_CAPT_FC_COND } MpCaptFcQualifier;
typedef enum { MP_CAPT_DC_OFF, MP_CAPT_DC_ON, MP_CAPT_DC_COND } MpCaptDcQualifier;

// ---------------------------------------------------------------------------------------------
//                                  Pattern Sequencer Access Functions
// ---------------------------------------------------------------------------------------------

class MP_PatSeqHwAccess {
public:

    MP_PatSeqHwAccess();

    // Clear pattern sequencer cache load enables.  This should be used rather than explicitly re-writing
    // each cache pointer and enable bit.
    void clearCacheLoadEnables(LTXC::Core::Register &reg) const;

    // Initiate pre-load of hardware caches before starting a burst
    void primeCaches(LTXC::Core::Register &reg) const;

    // Wait for cache pre-load to complete.  For best performance, initiate prime on all sequencers
    // before waiting for each sequencer to complete.
    void waitForPrimeDone(LTXC::Core::Register &reg) const;

    // Stop sequencer and return it to the IDLE state
    void stopSequencer(LTXC::Core::Register &reg) const;

    // Returns true if sequencer is still running and not in KAP
    bool isSeqRunning(LTXC::Core::Register &reg) const;

    // Returns true if sequencer encountered a STOP_FAIL microinstruction
    bool hadStopFailInstruction(LTXC::Core::Register &reg) const;

    // Returns true if sequencer had one or more single pass matches that failed to match
    bool hadSinglePassMatchFail(LTXC::Core::Register &reg) const;

    // Returns true if sequencer is running KAP
    bool isSeqInKeepAlive(LTXC::Core::Register &reg) const;

    // Returns true if any active sequencer is still running.  if not check if it is in KeepAlive 
    bool isSeqRunningOrInKeepAlive(LTXC::Core::Register &reg, bool *isInKeepAlive);

    // Set the SPMATCH mode
    void setSPMatchMode(LTXC::Core::Register &reg, bool is_cmp_drv) const;

    // Set start address and length for parallel segment table.
    // Throws exception if the addr is too big or the length is > maxSegLength.
    void setParallelSegTableLoadAddr(LTXC::Core::Register &reg, unsigned int addr, unsigned int length) const;

    // Set start address, length and number of scan channels for scan segment table.
    // Throws exception if the addr is too big or the length is > maxSegLength.
    void setScanSegTableLoadAddr(LTXC::Core::Register &reg, unsigned int addr, unsigned int length, unsigned int nch) const;

    // Set start address for a jump cache.
    // The loadEnable determines whether this jump cache will be pre-loaded by the "prime" operation.
    // Unused jump caches should be programmed with loadEnable false for best hardware performance
    // during the prime operation.
    // Throws exception if the addr > 1023 or the index (cache number) is not 4 thru 15.
    void setJumpTableCacheLoadAddr(LTXC::Core::Register &reg, unsigned int addr, unsigned int index, bool loadEnable) const;

    // Set start address for the keep-alive cache.  (This is really jump cache #16).
    // Throws exception if the length > 256.
    void setKeepAliveCacheLoadAddr(LTXC::Core::Register &reg, unsigned int addr, unsigned int length) const;

    // Enable/disable the transition to keep-alive after a burst.  The keep-alive cache pointer must also be
    // loaded and enabled for keep-alive to operate.  The keep-alive enable can be changed while a burst is
    // currently in keep-alive mode, but the keep-alive cache pointer, length, and enable must not be changed.
    void setKeepAliveEnable(LTXC::Core::Register &reg, bool enable) const;

    // Set sequencer flag.  After the set operation, a resume trigger must be issued by the system global driver
    // to cause the set to take effect synchronously across all sequencers.  Throws exception if flagNum > 7.
    void setSeqFlag(LTXC::Core::Register &reg, unsigned int flagNum, bool state) const;

    // Get sequencer flag state.  Throws exception if flagNum > 7.
    bool getSeqFlag(LTXC::Core::Register &reg, unsigned int flagNum) const;

    // Enable/disable sequencer trigger.  Throws exception if triggerNum > 7.
    void setTriggerEnable(LTXC::Core::Register &reg, unsigned int triggerNum, bool state) const;

    // Set ignore failures in first "count" user cycles of a burst.  Zero means ignore nothing.
    // The hardware counts cycles in terms of instructions (8 vector groups), but this function expects
    // the count to be in user cycle terms.
    void setIgnoreFailCount(LTXC::Core::Register &reg, unsigned int count) const;

    // Set burst to stop after "count" user cycles.  Zero disables this feature.
    // The hardware counts cycles in terms of instructions (8 vector groups), but this function expects
    // the count to be in user cycle terms.
    void setStopOnCount(LTXC::Core::Register &reg, unsigned int count) const;

    // Returns total number of user cycles executed.  A pattern TC_OFF / TC_ON pair will not
    // effect this count.  The hardware counts cycles in terms of instructions (8 vector groups), but
    // this function returns cycles in user cycle terms.
    unsigned int getTotalCycleCount(LTXC::Core::Register &reg) const;

    // Returns number of "inhibited" user cycles executed.  A pattern TC_OFF / TC_ON pair can suppress
    // counting for a group of vectors.  Cycle counting is also suppressed during a Match Repeat vector.
    // The hardware counts cycles in terms of instructions (8 vector groups), but this function returns
    // cycles in user cycle terms.
    unsigned int getInhibitedCycleCount(LTXC::Core::Register &reg) const;

    // Returns fail count for a pin.  Hardware only allows a single resource to be read at a time.
    unsigned int getPinFailCount(LTXC::Core::Register &reg) const;

    // Returns per-pin fail bits.
    unsigned int getPinFailFlags(LTXC::Core::Register &reg) const;
};

// ---------------------------------------------------------------------------------------------
//                                  Pattern Memory Access Functions
// ---------------------------------------------------------------------------------------------

class MP_PatMemHwAccess {
public:

    // Clear all scan configuration
    void clearScanConfig(LTXC::Core::Register &reg) const;

    // Set scanIn or scanOut bus per resource (channel).  Disables mapping if scanId < 0.
    // All pins (resources) referenced by the Register will be written.
    // Throws exception if the scanId or scanBus are too big.
    void setScanConfig(LTXC::Core::Register &reg, int scanId, unsigned int scanBus, bool scanOut) const;

    void setDmaDCMPRegister(LTXC::Core::Register &reg) const;

    // Load stream data from buffer to pattern memory starting at vecAddr.  Uses DMA if useDma is true. 
    // Throws exception if the buffer packet format is bad or the transfer encounters a CRC error.
    // The expected number of words to transfer and the expected CRC are encoded in the buffer packet.
    // There are multiple legal stream packet formats, depending on the type of data to be transferred.
    // See the hardware spec for legal packet format encoding.
    void loadStreamToPatMemory(LTXC::Core::Register &reg, const unsigned int &buffer,
                               unsigned int numWrds,
                               unsigned int vecAddr, bool useDma) const;

    void completeLoadStreamToPatMemory(LTXC::Core::HWContext &hwc) const;

    // Load pattern DRAM data from buffer to pattern memory starting at vecAddr.  Uses DMA if useDma
    // is true.  The bufSize is the size of the buffer data as number of 32-bit words.
    void loadBufferToPatMemory(LTXC::Core::Register &reg, const unsigned int &buffer, unsigned int bufSize,
                               unsigned int vecAddr, bool useDma) const;

    // Set operand field at a given SODIMM address.
    // Throws exception if the rawMemAddr or operand are too big.
    void setOperand(LTXC::Core::Register& reg, unsigned int rawMemAddr, unsigned int operand) const;

    // Set opcode/operand fields at a given vector address.
    // Throws exception if the vecAddr, opcode, or operand are too big.
    //
    // ** IMPORTANT **: Modifies the passed opcode and operand parameters to return the original
    //                  values for those items before the requested change was performed.  This
    //                  is done because modifications to the loaded pattern memory must often
    //                  be undone after running a burst to avoid corrupting the pattern when
    //                  it is reused in another burst.  Since this function requires a
    //                  read-modify-write of pattern memory, the original values can be returned
    //                  with no additional register reads.
    void setOpcodeOperand(LTXC::Core::Register &reg, unsigned int vecAddr, unsigned int &opcode, unsigned int &operand) const;

    // Get opcode/operand fields at a given vector address.  Throws exception if the vecAddr is too big.
    // Provided if necessary (probably not).
    void getOpcodeOperand(LTXC::Core::Register &reg, unsigned int vecAddr, unsigned int &opcode, unsigned int &operand) const;

    // Set the ptr for loading the GWID data bit table used by HW decompress.
    bool setGWIDTablePtr(LTXC::Core::Register &reg, int channelNum) const;

    // Load the GWID data 32 bits at a time.
    bool loadGWIDTable(LTXC::Core::Register &reg, unsigned int data) const;

    // Set the XPAT_SIGID and the MPAT_SIGID registers
    void setSigIDRegister(LTXC::Core::Register &reg, int mode, unsigned int sigId) const;

    // Set the Decompression Mode Register
    void setModeRegister(LTXC::Core::Register &reg, unsigned int mode) const;

    // Set the vector Addr for loading compressed data
    void setVecAddr(LTXC::Core::HWContext &hwc, unsigned int vecAddr) const;

    // Load the compressed data
    void loadCompressedStreamToPatMemory(LTXC::Core::Register &reg, const unsigned int &buffer,  
                unsigned int bufSize, bool useDma) const;
    // Load the compressed data
    void completeLoadCompressedStreamToPatMemory(LTXC::Core::HWContext &hwc, bool useDma) const;

private:
    // Flush the pipeline when finished loading compressed data.
    void flushDCMPRegister(LTXC::Core::Register &reg) const;
    // Flush the pipeline when finished loading the vector load stream data.
    void flushVLDRegister(LTXC::Core::Register &reg) const;
    void resetVLDRegister(LTXC::Core::Register &reg) const;
    void resetDCMPRegister(LTXC::Core::Register &reg) const;


    // Get DRAM Operand/Opcode Address given a vector address
    unsigned int getDramOperAddr(unsigned int vecAddr) const;
};

// ---------------------------------------------------------------------------------------------
//                                  Data Capture Access Functions
// ---------------------------------------------------------------------------------------------

class MP_PatCaptHwAccess {
public:

    // Insure capture cache has been flushed to capture ram.  Must be done after a burst to insure
    // any partial cache data is transferred to capture ram.
    void flushCaptCache(LTXC::Core::Register &reg) const;

    // Reset the capture store engine (clear all related registers)
    void resetCaptStoreEngine(LTXC::Core::Register &reg) const;

    // Set starting address in fail capture memory and enable auto-flush of cache to capture ram when
    // it's full.  Throws exception if the addr is too big.
    void setFailCaptStartAddress(LTXC::Core::Register &reg, unsigned int addr) const;

    // Enable / disable cycle counting during a Match Vector
    void setCaptMatchCycleEnable(LTXC::Core::Register &reg, bool state) const;

    // Set number of user cycles to delay from burst start before capturing.  Uses the hardware TRIGGER
    // cycle count, but not the hardware ARM feature.  ARM is always disabled and TRIGGER is always
    // enabled if this feature is used.
    // The hardware counts cycles in terms of instructions (8 vector groups), but this function expects
    // the count to be in user cycle terms.
    void setCaptStartCycle(LTXC::Core::Register &reg, unsigned int cycleCount) const;

    // Set maximum number of user cycles to fail capture.  Throws exception if count > 2^11 - 1
    // Note: The hardware may capture up to the next higher multiple of 8 cycles, but extra cycles are
    // ignored during readback.
    void setFailCaptMaxSampleCount(LTXC::Core::Register &reg, unsigned int count) const;

    // Set maximum number of user cycles to data capture.  Throws exception if count > 2^11 - 1
    // Note: The hardware may capture up to the next higher multiple of 8 cycles, but extra cycles are
    // ignored during readback.
    void setDataCaptMaxSampleCount(LTXC::Core::Register &reg, unsigned int count) const;

    // Set operational qualifiers for FC field and DC field in pattern vectors
    void setCaptQualifyModes(LTXC::Core::Register &reg, MpCaptFcQualifier fcMode, MpCaptDcQualifier dcMode) const;

    // Set Arm mode
    void setCaptArmMode(LTXC::Core::Register &reg, unsigned int mode) const;

    // Set Arm Addres
    void setCaptArmAddress(LTXC::Core::Register &reg, unsigned int vMemAddr) const;

    // Set Trigger mode
    void setCaptTrigMode(LTXC::Core::Register &reg, unsigned int mode) const;

    // Get Arm mode
    int getCaptArmMode(LTXC::Core::Register &reg) const;

    // Get Arm Addres
    unsigned int getCaptArmAddress(LTXC::Core::Register &reg) const;

    // Get Trigger mode
    int getCaptTrigMode(LTXC::Core::Register &reg) const;

    // Get number of cycles to delay from burst start before capturing.
    unsigned int getCaptStartCycle(LTXC::Core::Register &reg) const;

    // Get maximum number of cycles to fail capture.
    unsigned int getFailCaptMaxSampleCount(LTXC::Core::Register &reg) const;

    // Get starting address in fail capture memory.
    unsigned int getFailCaptStartAddress(LTXC::Core::Register &reg) const;

    // Get number of fail capture (FC) user cycles captured.
    int getFailCaptSampleCount(LTXC::Core::Register &reg) const;

    // Get number of words of capture data to be returned per cycle
    int getCaptWordsPerCycle(LTXC::Core::Register &reg) const;

    // Retrieve numCycles (records) of fail capture data beginning from capture ram startAddr.
    // Uses DMA if useDma is true.
    //
    // The caller is responsible for not requesting data beyond the valid captured data.
    // Returns data in a user-supplied buffer which must be properly sized to hold all
    // the returned data.  The bufSize (as number of 32-bit words) parameter allows this
    // function to verify that a buffer overrun will not occur.  Each requested cycle
    // returns from 3 to 7 words, as determined by the current setting of the WORDN field
    // of the DCM_MAP_P register.  The default value for the WORDN field will return 5 words
    // per cycle.  See hardware spec for decoding of returned data.
    void getFailCaptureData(LTXC::Core::Register &reg, unsigned int startAddr, unsigned int numCycles,
                        unsigned int &buffer, unsigned int bufSize, bool useDma) const;

    // Retrieve numCycles (records) of data capture data beginning from capture ram startAddr.
    // Uses DMA if useDma is true.
    //
    // The caller is responsible for not requesting data beyond the valid captured data.
    // Returns data in a user-supplied buffer which must be properly sized to hold all
    // the returned data.  The bufSize (as number of 32-bit words) parameter allows this
    // function to verify that a buffer overrun will not occur.  Each requested cycle
    // returns from 3 to 7 words, as determined by the current setting of the WORDN field
    // of the DCM_MAP_P register.  The default value for the WORDN field will return 5 words
    // per cycle.  See hardware spec for decoding of returned data.
    void getDataCaptureData(LTXC::Core::Register &reg, unsigned int startAddr, unsigned int numCycles,
                        unsigned int &buffer, unsigned int bufSize, bool useDma) const;

    // Special function to allow registering a set of returned capture data in a simulation EUT context only
    void setSimCaptData(std::vector<unsigned int>* data, int wordPerCycle = 5);
};
