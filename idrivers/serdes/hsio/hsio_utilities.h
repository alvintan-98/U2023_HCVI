#ifndef HSIO_WAVEFORM_SUPPORT_H
#define HSIO_WAVEFORM_SUPPORT_H

#include "hsio_sequence_manager.h"
#include "HsioSupport.h"
#include "FX1/FX1_register_names.h"

// forward declaration
class utl_IPinML;

// ---------------------------------------------------------------------------

enum HSIO_SDRAM_TYPE {
    HSIO_SDRAM_DRV = 1,
    HSIO_SDRAM_CMP,
    HSIO_SDRAM_ACQ
}; // enum HSIO_SDRAM_TYPE

// ---------------------------------------------------------------------------

// Struct which identifies each Tx/Rx sequencer entry to load to hardware
struct SequencerAttributeStruct {
    int waveform_start_address;    // always in hardware address terms
    int waveform_length;           // always in user symbol count terms
    int rpt_cnt;                   // defaults to 1, 0 indicates infinite repeat
    int data_source_select;        // TX only, selects the data source per channel.
                                   // Another model would be to call load_seq with
                                   // single pin pgid so data_source could load per tch.
    int data_source;               // Chooses between BRAM, SDRAM, PRBS, toggle....
    bool track;                    // RX attr
    bool sync;                     // RX attr
    bool acquire;                  // RX attr
    bool subrate_used;             // TX replication, RX decimation
    bool oob;                      // TX attr
    char match_key_index;          // RX attr, -1 (invalid), 0 to 3 (valid)
    bool jitter;                   // TX attr
    bool eyeMask;                  // RX attr
}; // struct SequencerAttributeStruct

// ---------------------------------------------------------------------------
// Hsio utilities called by HSIO physical driver
// ---------------------------------------------------------------------------
class HsioUtilities {
public:
    // ---------------------------------------------------------------------------
    // ---------------------------------------------------------------------------
    // Declaration of hsio waveform and sequence support functions
    // ---------------------------------------------------------------------------
    // ---------------------------------------------------------------------------

    // ---------------------------------------------------------------------------
    // Configure the SDRAM for TX
    // ---------------------------------------------------------------------------
    static void configTxSdram (const utl_IPinML &iPins, int addr);

    // ---------------------------------------------------------------------------
    // Configure the SDRAM for TX
    // ---------------------------------------------------------------------------
    static void configTxSdram (int resource, int addr);

    // ---------------------------------------------------------------------------
    // Configure the SDRAM
    // Input : iPins          contains HSIO pins to load
    //         addr           is actual starting memory location of first two symbols
    //         acqSize        is number of symbols
    // ---------------------------------------------------------------------------
    static void configRxAcqSdram (const utl_IPinML &iPins, int addr, int acqSize);

    // ---------------------------------------------------------------------------
    // Configure the SDRAM
    // Input : resource       contains HSIO resource to load
    //         addr           is actual starting memory location of first two symbols
    //         acqSize        is number of symbols
    // ---------------------------------------------------------------------------
    static void configRxAcqSdram (int resource, int addr, int acqSize);

    // ---------------------------------------------------------------------------
    // Configure the BRAM
    // Input : iPins          contains HSIO pins to load
    //         addr           is actual starting memory location of first two symbols
    //         acqSize        is number of symbols
    // ---------------------------------------------------------------------------
    static void configRxAcqBram (const utl_IPinML &iPins, int addr, int acqSize);

    // ---------------------------------------------------------------------------
    // Configure the BRAM
    // Input : resource       contains HSIO resource to load
    //         addr           is actual starting memory location of first two symbols
    //         acqSize        is number of symbols
    // ---------------------------------------------------------------------------
    static void configRxAcqBram (int resource, int addr, int acqSize);

    // ---------------------------------------------------------------------------
    // Configure the SDRAM for RX Compare
    // ---------------------------------------------------------------------------
    static void configRxCmpSdram (const utl_IPinML &iPins, int addr);

    // ---------------------------------------------------------------------------
    // Configure the SDRAM for RX Compare
    // ---------------------------------------------------------------------------
    static void configRxCmpSdram (int resource, int addr);





    // ---------------------------------------------------------------------------
    // Input : resource   is the actual HSIO resource to load
    //         addr       is actual starting memory location of first two symbols
    //         data       array contains two symbols per location in array
    //         dataSize   indicates number of location to load in memory (which is half compared with number of symbols loaded)
    // ---------------------------------------------------------------------------
    static bool loadTxBramMemory (int resource, int addr, const unsigned int *data, int dataSize);

    // ---------------------------------------------------------------------------
    // Input : resource   is the actual HSIO resource to read
    //         addr       is actual starting memory location of first two symbols
    //         dataSize   indicates number of location to read (each data contains two symbols)
    // Output: data       array to store the read data (each data contains two symbols)
    // ---------------------------------------------------------------------------
    static bool readTxBramMemory (int resource, int addr, unsigned int *data, int dataSize);





    // ---------------------------------------------------------------------------
    // Input : resource   is the actual HSIO resource to load
    //         addr       is actual starting memory location of first two symbols
    //         data       array contains two symbols per location in array
    //         dataSize   indicates number of location to load in memory (which is half compared with number of symbols loaded)
    // ---------------------------------------------------------------------------
    static bool loadRxBramMemory (int resource, int addr, const unsigned int *data, int dataSize);

    // ---------------------------------------------------------------------------
    // Input : resource   is the actual HSIO resource to read
    //         addr       is actual starting memory location of first two symbols
    //         dataSize   indicates number of location to read (each data contains two symbols)
    // Output: data       array to store the read data (each data contains two symbols)
    // ---------------------------------------------------------------------------
    static bool readRxBramMemory (int resource, int addr, unsigned int *data, int dataSize);





    // ---------------------------------------------------------------------------
    // Input : resource   is the actual HSIO resource to load
    //         addr       is actual starting memory location of first two symbols
    //         data       array contains two symbols per location in array
    //         dataSize   indicates number of location to load in memory (which is half compared with number of symbols loaded)
    // ---------------------------------------------------------------------------
    static bool loadSdramMemory (int resource, int addr, const unsigned int *data, int dataSize);

    // ---------------------------------------------------------------------------
    // Input : resource   is the actual HSIO resource to read
    //         addr       is actual starting memory location of first two symbols
    //         dataSize   indicates number of memory to read (each data contains two symbols)
    // Output: data       array to store the read data (each data contains two symbols)
    // ---------------------------------------------------------------------------
    static bool readSdramMemory (int resource, int addr, unsigned int *data, int dataSize);

    // ---------------------------------------------------------------------------
    // Input : resource         contains HSIO resource to load
    //         memType          is the memory (SDRAM, BRAM) to load the waveform to
    //         memAddr          is actual starting memory location of first two symbols
    //         dualSymbolsArray flat array containing two symbols per location
    //         numMemLocations  is number of memory locations to load, indicates size of dualSymbolsArray
    // ---------------------------------------------------------------------------
    static bool loadMasterWaveform (const int &resource, const HsioMemoryType memType, const int memAddr, const unsigned int *dualSymbolsArray, const int numMemLocations);

    // ---------------------------------------------------------------------------
    // Input : tx_seq            identifies whether its TX Sequencer or RX Sequencer
    //         ipins             contains HSIO pins to program the sequence table
    //         seq_start_addr    is starting address in the sequence memory
    //         seq_entries_array array of sequence entries of type SequencerAttributeStruct
    //         num_seq_entries   is number of entries in seq_entries_array
    // ---------------------------------------------------------------------------
    static bool loadHsioSequence (bool tx_seq, const utl_IPinML &iPins, const int seq_start_addr, SequencerAttributeStruct *seq_entries_array, int num_seq_entries);

    // ---------------------------------------------------------------------------
    // Input : tx_seq            identifies whether its TX Sequencer or RX Sequencer
    //         resource          contains HSIO resource to program the sequence table
    //         seq_start_addr    is starting address in the sequence memory
    //         seq_entries_array array of sequence entries of type SequencerAttributeStruct
    //         num_seq_entries   is number of entries in seq_entries_array
    // ---------------------------------------------------------------------------
    static bool loadHsioSequence (bool tx_seq, const int &resource, const int seq_start_addr, SequencerAttributeStruct *seq_entries_array, int num_seq_entries);

    // ---------------------------------------------------------------------------
    // Input : resource       is the actual HSIO resource to copy / load
    //         srcMemType     is source memory type (SDRAM, BRAM)
    //         srcMemAddr     is source actual starting memory location of first two symbols
    //         numMemLocations is number of memory locations to copy
    //         destMemType    is destination memory type (SDRAM, BRAM)
    //         destMemAddr    is destination actual starting memory location of first two symbols
    //         site           site whose HSIO pins resources needs copying (Supported : SITE_#n, ACTIVE_SITES, LOADED_SITES)
    //         rptCount       is number of time source pattern needs to be copied / flattened out in destination pattern
    // ---------------------------------------------------------------------------
    static bool copyHsioMemory (const int resource, const HsioMemoryType srcMemType, const int srcMemAddr, const int numMemLocations, const HsioMemoryType destMemType, const int destMemAddr, const int rptCount);

    // ---------------------------------------------------------------------------
    // Load the TX segment order ram
    // ---------------------------------------------------------------------------
    // Input :    ipins      contains HSIO pins to program transmit segment order ram
    //            addr       is address at which segment order ram needs update
    //            repCount   is repeat count of the given segment (0 = Infinite repeat)
    //            lstSeg     is flag to indicate whether current segment is last in the sequence
    //            segDefAddr is the address of the segment to run
    // ---------------------------------------------------------------------------
    static void loadTxSegOrdRam (const utl_IPinML &ipins, int addr, int repCount, bool lastSeg, int segDefAddr);

    // ---------------------------------------------------------------------------
    // Load the TX segment order ram
    // ---------------------------------------------------------------------------
    // Input :    resource   contains HSIO pins to program transmit segment order ram
    //            addr       is address at which segment order ram needs update
    //            repCount   is repeat count of the given segment (0 = Infinite repeat)
    //            lstSeg     is flag to indicate whether current segment is last in the sequence
    //            segDefAddr is the address of the segment to run
    // ---------------------------------------------------------------------------
    static void loadTxSegOrdRam (const int &resource, int addr, int repCount, bool lastSeg, int segDefAddr);

    // ---------------------------------------------------------------------------
    // Load the TX segment def ram
    // ---------------------------------------------------------------------------
    // Input :    ipins      contains HSIO pins to program transmit segment definition ram
    //            addr       is address at which segment definition ram needs update
    //            segLength  is length of the TX segment to run (must be multiple of 40 UIs or four 10-bit symbols)
    //            segPtr     is segment pointer for each channel (at present same as addr to one-to-one mapping)
    //            outOfBand  is flag to indicate whether current segment needs to generate OOB
    //            jitter     is flag to indicate whether current segment needs to generate Jitter
    //            replicate  is flag to indicate whether current segment has replication enabled (rate programmed via STREPDECRT)
    //            dataSrcSel is data source selection for the current segment
    // ---------------------------------------------------------------------------
    static void loadTxSegDefRam (const utl_IPinML &ipins, int addr, int segLength, int segPtr, bool outOfBand, bool jitter, bool replicate, int dataSrcSel);

    // ---------------------------------------------------------------------------
    // Load the TX segment def ram
    // ---------------------------------------------------------------------------
    // Input :    resource   contains HSIO resource to program transmit segment definition ram
    //            addr       is address at which segment definition ram needs update
    //            segLength  is length of the TX segment to run (must be multiple of 40 UIs or four 10-bit symbols)
    //            segPtr     is segment pointer for each channel (at present same as addr to one-to-one mapping)
    //            outOfBand  is flag to indicate whether current segment needs to generate OOB
    //            jitter     is flag to indicate whether current segment needs to generate Jitter
    //            replicate  is flag to indicate whether current segment has replication enabled (rate programmed via STREPDECRT)
    //            dataSrcSel is data source selection for the current segment
    // ---------------------------------------------------------------------------
    static void loadTxSegDefRam (const int &resource, int addr, int segLength, int segPtr, bool outOfBand, bool jitter, bool replicate, int dataSrcSel);

    // ---------------------------------------------------------------------------
    // Load the data source ram
    // ---------------------------------------------------------------------------
    // Input :    resource   contains HSIO resource to program transmit segment data source select ram
    //            addr       is address within the data source select ram
    //            dataSrc    is data source slection value for the given data source select ram address
    // ---------------------------------------------------------------------------
    static void loadTxDataSrcRam (const int &resource, int addr, int dataSrc);

    // ---------------------------------------------------------------------------
    // Input : resource               contains HSIO resource to program the sequence Segment pointer table
    //         seq_start_addr         is starting address in the sequence memory
    //         segPtr_entries_array   array of sequence entries of type int
    //         num_seq_entries        is number of entries in seq_entries_array
    // ---------------------------------------------------------------------------
    static void loadTxSequenceSegPtr (const int &resource, const int seq_start_addr, int *segPtr_entries_array, int num_seq_entries);

    // ---------------------------------------------------------------------------
    // Load the RX segment order ram
    // ---------------------------------------------------------------------------
    // Input :    ipins      contains HSIO pins to program receive segment order ram
    //            addr       is address at which segment order ram needs update
    //            repCount   is repeat count of the given segment (0 = Infinite repeat)
    //            lstSeg     is flag to indicate whether current segment is last in the sequence
    //            segDefAddr is the address of the segment to run
    // ---------------------------------------------------------------------------
    static void loadRxSegOrdRam (const utl_IPinML &ipins, int addr, int repCount, bool lastSeg, int segDefAddr);

    // ---------------------------------------------------------------------------
    // Load the RX segment order ram
    // ---------------------------------------------------------------------------
    // Input :    resource   contains HSIO pins to program receive segment order ram
    //            addr       is address at which segment order ram needs update
    //            repCount   is repeat count of the given segment (0 = Infinite repeat)
    //            lstSeg     is flag to indicate whether current segment is last in the sequence
    //            segDefAddr is the address of the segment to run
    // ---------------------------------------------------------------------------
    static void loadRxSegOrdRam (const int &resource, int addr, int repCount, bool lastSeg, int segDefAddr);

    // ---------------------------------------------------------------------------
    // Load the RX segment definition rams
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO pins to program transmit segment definition ram
    //            addr          is address at which segment definition ram needs update
    //            segLength     is length of the RX segment to run (must be multiple of 40 UIs or four 10-bit symbols)
    //            segPtr        is segment pointer for each channel (at present same as addr to one-to-one mapping)
    //            dataSrcSel    is data source selection for the current segment
    //            matchSelect   is match key selection for the current segment
    //            syncSearch    is flag to identify whether current segment is sync search segment
    //            compAcqEnable is flag to identify whether its Compare or Acquire operation
    //            track         is flag to identify whether traking is enabled or not
    //            decimate      is flag to indicate whether current segment has decimation enabled (rate programmed via SRREPDECRT)
    //            eyeMask       is flag to indicate whether current segment has eyeMask enabled
    // ---------------------------------------------------------------------------
    static void loadRxSegDefRam (const utl_IPinML &ipins, int addr, int segLength, int segPtr, int dataSrcSel, int matchSelect, bool syncSearch, bool compAcqEnable, bool track, bool decimate, bool eyeMask);

    // ---------------------------------------------------------------------------
    // Load the RX segment definition rams
    // ---------------------------------------------------------------------------
    // Input :    resource      contains HSIO resource to program transmit segment definition ram
    //            addr          is address at which segment definition ram needs update
    //            segLength     is length of the RX segment to run (must be multiple of 40 UIs or four 10-bit symbols)
    //            segPtr        is segment pointer for each channel (at present same as addr to one-to-one mapping)
    //            dataSrcSel    is data source selection for the current segment
    //            matchSelect   is match key selection for the current segment
    //            syncSearch    is flag to identify whether current segment is sync search segment
    //            compAcqEnable is flag to identify whether its Compare or Acquire operation
    //            track         is flag to identify whether traking is enabled or not
    //            decimate      is flag to indicate whether current segment has decimation enabled (rate programmed via SRREPDECRT)
    //            eyeMask       is flag to indicate whether current segment has eyeMask enabled
    // ---------------------------------------------------------------------------
    static void loadRxSegDefRam (const int &resource, int addr, int segLength, int segPtr, int dataSrcSel, int matchSelect, bool syncSearch, bool compAcqEnable, bool track, bool decimate, bool eyeMask);

    // ---------------------------------------------------------------------------
    // Set start address & replication rate
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO pins to start the transmit sequence
    //            addr          is sequence starting address
    //            rep_rate      is replication rate for the transmit sequence
    //            disparity     is flag to enable / disable the transmit disparity
    // ---------------------------------------------------------------------------
    static void setTxSeqVars (const utl_IPinML &ipins, int addr, int rep_rate, bool disparity);

    // ---------------------------------------------------------------------------
    // Set start address & replication rate
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO pins to start the transmit sequence
    //            addr          is sequence starting address
    //            rep_rate      is replication rate for the transmit sequence
    // ---------------------------------------------------------------------------
    static void setTxSeqVars (const utl_IPinML &ipins, int addr, int rep_rate);

    // ---------------------------------------------------------------------------
    // Set Disparity and Prbs type
    // ---------------------------------------------------------------------------
    // Input :    resource      contains HSIO pins to start the transmit sequence
    //            disparity     is flag to enable / disable the transmit disparity
    //            prbsType      is Prbs type for the whole functional run
    //            prbsSeed      is Prbs Seed for the Prbs
    //            toggleFirst   is First bit of the toggle sequence
    // ---------------------------------------------------------------------------
    static void setTxPrbsAndDisparity (const int &resource, bool disparity, int prbsType, int prbsSeed, int toggleFirst);

    // ---------------------------------------------------------------------------
    // Set start address & decimation rate
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO pins to start the receive sequence
    //            addr          is sequence starting address
    //            dec_rate      is decimation rate for the receive sequence
    //            disparity     is flag to enable / disable the receive disparity
    // ---------------------------------------------------------------------------
    static void setRxSeqVars (const utl_IPinML &ipins, int addr, int dec_rate, bool disparity);

    // ---------------------------------------------------------------------------
    // Set start address & decimation rate
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO pins to start the receive sequence
    //            addr          is sequence starting address
    //            dec_rate      is decimation rate for the receive sequence
    // ---------------------------------------------------------------------------
    static void setRxSeqVars (const utl_IPinML &ipins, int addr, int dec_rate);

    // ---------------------------------------------------------------------------
    // Set Disparity, Prbs type and Compare/Acq Mode
    // ---------------------------------------------------------------------------
    // Input :    resource      contains HSIO pins to start the transmit sequence
    //            disparity     is flag to enable / disable the transmit disparity
    //            prbsType      is Prbs type for the whole functional run
    //            prbsSeed      is Prbs Seed for the Prbs
    //            compAcqMode   is Comp/Acq mode
    //            toggleFirst   is First bit of the toggle sequence
    // ---------------------------------------------------------------------------
    static void setRxPrbsDisparityAndAcqMode (const int &resource, bool disparity, int prbsType, int prbsSeed, int compAcqMode, int toggleFirst);

    // ---------------------------------------------------------------------------
    // Set the idle symbol for transmit pins
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO transmit pins for which to set the Idle Symbol
    //            idle_sym      is 10-bit Idle Symbol (Transmitted as part of Home Keep Alive)
    // ---------------------------------------------------------------------------
    static void setTxIdleSymbol (const utl_IPinML &ipins, int idle_sym);

    // ---------------------------------------------------------------------------
    // Start the transmit sequencer
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO transmit pins to start the sequencer
    //            triggered     is flag indicating whether to start immediate (non-triggered) or start on next trigger event
    //            sequenceName  is name of sequence. Only needed for error msg display
    //            primeSdram    is flag to indicate whether to prime the SDRAM or not
    // ---------------------------------------------------------------------------
    static bool startTxSequence (const utl_IPinML &ipins, bool triggered, const char *sequenceName, bool primeSdram);

    // ---------------------------------------------------------------------------
    // Start the receive sequencer
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO receive pins to start the sequencer
    //            triggered     is flag indicating whether to start immediate (non-triggered) or start on next trigger event
    //            sequenceName  is name of sequence. Only needed for error msg display
    //            primeSdram    is flag to indicate whether to prime the SDRAM or not
    // ---------------------------------------------------------------------------
    static bool startRxAcqSequence (const utl_IPinML &ipins, bool triggered, const char *sequenceName, bool primeSdram);

    // ---------------------------------------------------------------------------
    // Stop the sequencer for given pins (both TX and RX pins allowed)
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO pins for which to stop the sequencer
    //            sequenceName  is name of sequence. Only needed for error msg display
    // ---------------------------------------------------------------------------
    static bool stopSequences (const utl_IPinML &ipins, const char *sequenceName);


    // ---------------------------------------------------------------------------
    // Set the sync key and mask.
    // ---------------------------------------------------------------------------
    // Input :    resource      	is the resource to set the sync key and sync mask
    //            SyncKeyRegValue     	is the vlaue to be programmed into sync key register
    //            SyncDataRegValue  	is the vlaue to be programmed into sync mask register
    // ---------------------------------------------------------------------------
    static void setSyncKeyAndMask (const int &resource, int SyncKeyRegValue, int SyncMaskRegValue);

    // ---------------------------------------------------------------------------
    // Set the match key data and mask.
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO receive pins to set the match key
    //            numKeys       is number of match keys defined
    //            KeyDataLower  is array of lower 20-bits of match keys
    //            KeyDataUpper  is array of upper 20-bits of match keys
    //            KeyMaskLower  is array of lower 20-bits of match keys mask
    //            KeyMaskUpper  is array of upper 20-bits of match keys mask
    // ---------------------------------------------------------------------------
    static void setMatchKeyData (const utl_IPinML &ipins, int numKeys, const unsigned32 *KeyDataLower, const unsigned32 *KeyDataUpper, const unsigned32 *KeyMaskLower, const unsigned32 *KeyMaskUpper);

    // ---------------------------------------------------------------------------
    // Set the match key data and mask.
    // ---------------------------------------------------------------------------
    // Input :    resource      is the resource to set the match key
    //            numKeys       is number of match keys defined
    //            KeyDataLower  is array of lower 20-bits of match keys
    //            KeyDataUpper  is array of upper 20-bits of match keys
    //            KeyMaskLower  is array of lower 20-bits of match keys mask
    //            KeyMaskUpper  is array of upper 20-bits of match keys mask
    // ---------------------------------------------------------------------------
    static void setMatchKeyData (const int &resource, int numKeys, const unsigned32 *KeyDataLower, const unsigned32 *KeyDataUpper, const unsigned32 *KeyMaskLower, const unsigned32 *KeyMaskUpper);

    // ---------------------------------------------------------------------------
    // returns whether given RX pins are ready for launch
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO receive pins to check ready for launch status
    // ---------------------------------------------------------------------------
    static bool getRxLaunchStatus (const utl_IPinML &ipins);

    // ---------------------------------------------------------------------------
    // returns whether given TX pins are ready for launch
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains HSIO transmit pins to check ready for launch status
    // ---------------------------------------------------------------------------
    static bool getTxLaunchStatus (const utl_IPinML &ipins);

    // ---------------------------------------------------------------------------
    // Input :    resource       is HSIO tester resource to get the error code
    //            normResource   is the normalized HSIO tester channel
    // ---------------------------------------------------------------------------
    static int getRxHardwareStatusCode (const int &resource, const int &normResource);

    // ---------------------------------------------------------------------------
    // get the send error code for a HSIO Tx resource
    // ---------------------------------------------------------------------------
    // Input :    resource       is HSIO tester resource to get the error code
    // ---------------------------------------------------------------------------
    static int getTxHardwareStatusCode (const int &resource);

    // ---------------------------------------------------------------------------
    // Burst read the capture waveform data for RX pins' waveform
    // ---------------------------------------------------------------------------
    // Input :    int           slot number to read
    //            channelOnSlot normalized channel on slot
    //            addr          is the address of the capture memory
    //            size          the amount of data to read
    //            rawData       is the pointer to store the data
    // ---------------------------------------------------------------------------
    static void hsioBurstRead (int slot, int channelOnSlot, const unsigned int addr, const unsigned int size, unsigned short * raw_data);

    // ---------------------------------------------------------------------------
    // Read the capture waveform data for RX pins' waveform
    // ---------------------------------------------------------------------------
    // Input :    ipins         contains the HSIO pins to read
    //            addr          is the address of the capture memory
    //            dataPtr       is the pointer to user data
    //            symbolCount   is the number of symbols to read
    //            site          is the site of the pins to read.
    // ---------------------------------------------------------------------------
    //    static bool readCaptureWaveform (const utl_IPinML &ipins, const int &addr, HsioDataLocationType memType, unsigned int *dataPtr, const int &symbolCount, const UTL::SITE &site);
        static bool readCaptureWaveform (const int tRes, int slot, int chanOnSlot, HSIO_DATA_SOURCE_TYPE dataSource, const int &addr, unsigned int *dataPtr, const int &symbolCount);

    // ---------------------------------------------------------------------------
    // Wait for the given RX pins' sequence to finish
    // ---------------------------------------------------------------------------
    // Input :    pins         contains HSIO pins to wait for
    //            waitSettings  is the settings involved in the wait
    //            timeoutResult is the result of the wait to return.  FALSE if capture operation completed with no errors
    // ---------------------------------------------------------------------------
    static bool sequenceWaitUntilRxDone (const utl_IPinML &pins, const SequencerWaitStruct &waitSettings, TMResultM &Result);

    // ---------------------------------------------------------------------------
    // Wait for the given TX pins' sequence to finish
    // ---------------------------------------------------------------------------
    // Input :    pins         contains HSIO pins to wait for
    //            waitSettings  is the settings involved in the wait
    //            timeoutResult is the result of the wait to return.  FALSE if capture operation completed with no errors
    // ---------------------------------------------------------------------------
    static bool sequenceWaitUntilTxDone (const utl_IPinML &pins, const SequencerWaitStruct &waitSettings, TMResultM &Result);

    // ---------------------------------------------------------------------------
    // Wait for the given Rx pins' waveform to finish.  Return true if finished with no error.
    // ---------------------------------------------------------------------------
    // Input :    pins         contains HSIO pins to wait for
    //            waitSettings  is the settings involved in the wait
    //            timeoutResult is the result of the wait to return.  FALSE if capture operation completed with no errors
    // ---------------------------------------------------------------------------
    static bool waveformWaitUntilRxDone (const utl_IPinML &pins, const SequencerWaitStruct &waitSettings, TMResultM &Result);

    // ---------------------------------------------------------------------------
    // Wait for the given Tx pins' waveform to finish.  Return true if finished with no error.
    // ---------------------------------------------------------------------------
    // Input :    pins         contains HSIO pins to wait for
    //            waitSettings  is the settings involved in the wait
    //            timeoutResult is the result of the wait to return.  FALSE if capture operation completed with no errors
    // ---------------------------------------------------------------------------
    static bool waveformWaitUntilTxDone (const utl_IPinML &pins, const SequencerWaitStruct &waitSettings, TMResultM &Result);

    // ---------------------------------------------------------------------------
    // Poll the HSIO register for a known state
    // ---------------------------------------------------------------------------
    // Input :    reg           is the register name to poll
    //            resource      is the resource to poll
    //            mask          is the mask of the bits to poll
    //            state         is the condition of the bits polled to be true
    //            timeout       is the timeout value to wait for the state to be true.
    // ---------------------------------------------------------------------------
    static bool pollHsioForState (reg_names reg, int resource, int mask, int state, double timeout = 0.4); // default to 400ms timeout

    // ---------------------------------------------------------------------------
    // Check to see if the jitter Table needs to be set up.  Return true if finished with no error.
    // ---------------------------------------------------------------------------
    // Input :    pins         contains HSIO pins
    // ---------------------------------------------------------------------------
    static bool setupTxJitterTableIfNotAlready (const utl_IPinML& pins);

    // ---------------------------------------------------------------------------
    // Setup the Tx Jitter Table  Return true if finished with no error.
    // ---------------------------------------------------------------------------
    // Input :    sd_idx         Index of the SD to set up
    // ---------------------------------------------------------------------------
    static bool doSetupTxJitterTable (int sd_idx);

    // ---------------------------------------------------------------------------
    // Enable/Disable the Eye Mask measurement
    // ---------------------------------------------------------------------------
    // Input :    pins              HSIO pins of interests
    //            numOfTestPoints   number of test points
    // ---------------------------------------------------------------------------
    static void setEyeMeasure(const utl_IPinML &pins, const int numOfTestPoints);

    // ---------------------------------------------------------------------------
    // Setup the Eye Mask timing test points
    // ---------------------------------------------------------------------------
    // Input :    pins              HSIO pins of interests
    //            timePoints        timing test points array
    // ---------------------------------------------------------------------------
    static void setupRxEyeMeasureTimeArray(const utl_IPinML &pins, const FloatM1D &timePoints);

    // ---------------------------------------------------------------------------
    // Setup the Eye Mask level test points
    // ---------------------------------------------------------------------------
    // Input :    pins              HSIO pins of interests
    //            levelPoints       level test points array
    // ---------------------------------------------------------------------------
    static void setupRxEyeMeasureLevelArray(const utl_IPinML &pins, const FloatM1D &levelPoints);

    // ---------------------------------------------------------------------------
    // Read EyeMask test result
    // ---------------------------------------------------------------------------
    // Input :    pins              HSIO pins of interests
    //            return TM_PASS, TM_FAIL, TM_NOTEST for each site.
    // ---------------------------------------------------------------------------
    static TMResultM readResult(const utl_IPinML &pins);

    // ---------------------------------------------------------------------------
    // Read EyeMask test result
    // ---------------------------------------------------------------------------
    // Input :    pins              HSIO pins of interests
    // Output:    states   array to store those pins get eyeMeasure aborted
    //            return TM_PASS, TM_FAIL, TM_NOTEST for each site.
    // ---------------------------------------------------------------------------
    static TMResultM readResult(const utl_IPinML &pins, BoolM1D &eyeMeasAborted);


    // ---------------------------------------------------------------------------
    // Read EyeMask bit error count test result
    // ---------------------------------------------------------------------------
    // Input :    pins              HSIO pins of interests
    //            return true(PASS)/false(FAIL) for each site and
    //            testPointBer contains bit error couter value of each test points.
    // ---------------------------------------------------------------------------
    static TMResultM readBitErrorCnt(const  utl_IPinML &pins, UnsignedM2D &testPointBER);

}; // class HsioUtilities

// ---------------------------------------------------------------------------

#endif // #ifndef HSIO_WAVEFORM_SUPPORT_H
