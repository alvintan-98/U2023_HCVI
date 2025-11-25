#include <HsioCtrl.h>
#include "hsio_utilities.h"
#include "hsio_misc.h"
#include "hsio_timing.h"

//#include <RegHandler.hxx>  // Moved to hsio_utilities.h
#include <Hsio/Hsio.h>  // for StiHsio in HsioUtilities::hsioBurstRead ()
#include <InitTester.h> // for GetIDriverPointer in HsioUtilities::hsioBurstRead ()
#include <hsio_eye.h>

extern HSIO_PR_EYE_MEASURE_TIME  *hsioEyeMeasureTimePtr;   // Defined / initialized in hsio_driver.cpp

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Forward declarations

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Configure the SDRAM for TX
// ---------------------------------------------------------------------------
void HsioUtilities::configTxSdram (const utl_IPinML &iPins, int addr)
{
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::configTxSdram (iPins = %d, addr = %d (0x%08x))", iPins.GetPgid (), addr, addr);
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_TX16 (iPins, HsioIterator::hsio_resource_grp_16_tx);  // fmt016, one write per HSIO Lapis
    while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES) {
        HsioUtilities::configTxSdram (resource, addr);
    } // while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::configTxSdram (iPins ...)");
} // HsioUtilities::configTxSdram ()

// ---------------------------------------------------------------------------
// Configure the SDRAM for TX
// ---------------------------------------------------------------------------
void HsioUtilities::configTxSdram (int resource, int addr)
{
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::configTxSdram (resource = %d, addr = %d (0x%08x))", resource, addr, addr);
    if (resource != -1) {
        // Configure the SDRAM for TX DRIVE
        evReg.Write (SSDRCSR, resource, EVr_SERDES_SDRAM_TX_MODE);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::configTxSdram - Write (   SSDRCSR, %5d, 0x%08x)", resource, EVr_SERDES_SDRAM_TX_MODE);
        // Set the start addr of the TX in SDRAM
        evReg.Write (SSDRTXSA, resource, addr);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::configTxSdram - Write (  SSDRTXSA, %5d, 0x%08x)", resource, addr);
    } // if (resource != -1)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::configTxSdram (resource ...)");
} // HsioUtilities::configTxSdram ()

// ---------------------------------------------------------------------------
// Configure the SDRAM
// Input : iPins          contains HSIO pins to load
//         addr           is actual starting memory location of first two symbols
//         acqSize        is number of symbols
// ---------------------------------------------------------------------------

void HsioUtilities::configRxAcqSdram (const utl_IPinML &iPins, int addr, int acqSize)
{
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_RX16 (iPins, HsioIterator::hsio_resource_grp_16_rx);
    while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES) {
        HsioUtilities::configRxAcqSdram (resource, addr, acqSize);
    } // while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES)
} // HsioUtilities::configRxAcqSdram ()

// ---------------------------------------------------------------------------
// Configure the SDRAM
// Input : resource       contains HSIO resource to load
//         addr           is actual starting memory location of first two symbols
//         acqSize        is number of symbols
// ---------------------------------------------------------------------------

void HsioUtilities::configRxAcqSdram (int resource, int addr, int acqSize)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::configRxAcqSdram (resource = %d, addr = %d (0x%08x), acqSize = %d)", resource, addr, addr, acqSize);
    if (resource != -1) {
        // Configure the SDRAM for acquire
        evReg.Write (SSDRCSR, resource, EVr_SERDES_SDRAM_ACQ_MODE);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::configRxAcqSdram - Write (   SSDRCSR, %5d, 0x%08x)", resource, EVr_SERDES_SDRAM_ACQ_MODE);
        // Set the start address for SDRAM acquire data.
        evReg.Write (SACQSA, resource, addr);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::configRxAcqSdram - Write (    SACQSA, %5d, 0x%08x)", resource, addr);
        // Set the acquire size limit. This controls how much of
        // the SDRAM will be used before acquisition is halted.
        // Set to SDRAM size for now.
        evReg.Write (SACQSZE, resource, acqSize);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::configRxAcqSdram - Write (   SACQSZE, %5d, 0x%08x)", resource, acqSize);
    } // if (resource != -1)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::configRxAcqSdram (resource ...)");
} // HsioUtilities::configRxAcqSdram ()

// ---------------------------------------------------------------------------
// Configure the BRAM
// Input : iPins          contains HSIO pins to load
//         addr           is actual starting memory location of first two symbols
//         acqSize        is number of symbols
// ---------------------------------------------------------------------------

void HsioUtilities::configRxAcqBram (const utl_IPinML &iPins, int addr, int acqSize)
{
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_RX16 (iPins, HsioIterator::hsio_resource_grp_16_rx);
    while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES) {
        HsioUtilities::configRxAcqBram (resource, addr, acqSize);
    } // while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES)
} // HsioUtilities::configRxAcqSdram ()

// ---------------------------------------------------------------------------
// Configure the BRAM
// Input : resource       contains HSIO resource to load
//         addr           is actual starting memory location of first two symbols
//         acqSize        is number of symbols
// ---------------------------------------------------------------------------

void HsioUtilities::configRxAcqBram (int resource, int addr, int acqSize)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::configRxAcqBram (resource = %d, addr = %d (0x%08x))", resource, addr, addr, acqSize);
    if (resource != -1) {
        // Set the start address for BRAM acquire data.
        evReg.Write (SACQSA, resource, addr);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::configRxAcqBram - Write (    SACQSA, %5d, 0x%08x)", resource, addr);
        // Set the acquire size limit. This controls how much of
        // the BRAM will be used before acquisition is halted.
        evReg.Write (SACQSZE, resource, acqSize);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::configRxAcqBram - Write (   SACQSZE, %5d, 0x%08x)", resource, acqSize);
    } // if (resource != -1)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::configRxAcqBram (resource ...)");
} // HsioUtilities::configRxAcqSdram ()

// ---------------------------------------------------------------------------
// Configure the SDRAM for RX Compare
// ---------------------------------------------------------------------------

void HsioUtilities::configRxCmpSdram (const utl_IPinML &iPins, int addr)
{
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::configRxCmpSdram (iPins = %d, addr = %d (0x%08x))", iPins.GetPgid (), addr, addr);
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_RX16 (iPins, HsioIterator::hsio_resource_grp_16_rx);
    while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES) {
        HsioUtilities::configRxCmpSdram (resource, addr);
    } // while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::configRxCmpSdram (iPins ...)");
} // HsioUtilities::configRxCmpSdram ()

// ---------------------------------------------------------------------------
// Configure the SDRAM for RX Compare
// ---------------------------------------------------------------------------

void HsioUtilities::configRxCmpSdram (int resource, int addr)
{
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::configRxCmpSdram (resource = %d, addr = %d (0x%08x), acqSize = %d)", resource, addr, addr);
    if (resource != -1) {
        // Configure the SDRAM for compare
        evReg.Write (SSDRCSR, resource, EVr_SERDES_SDRAM_CMP_MODE);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::configRxCmpSdram - Write (  SSDRCSR, %5d, 0x%08x)", resource, EVr_SERDES_SDRAM_CMP_MODE);
        // Set the start address for SDRAM compare data
        evReg.Write (SSDRCMPSA, resource, addr);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::configRxCmpSdram - Write (SSDRCMPSA, %5d, 0x%08x)", resource, addr);
    } // if (resource != -1)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::configRxCmpSdram (resource ...)");
} // HsioUtilities::configRxCmpSdram ()





// ---------------------------------------------------------------------------
// Input : resource   is the actual HSIO resource to load
//         addr       is actual starting memory location of first two symbols
//         data       array contains two symbols per location in array
//         dataSize   indicates number of location to load in memory (which is half compared with number of symbols loaded)
// ---------------------------------------------------------------------------
bool HsioUtilities::loadTxBramMemory (int resource, int addr, const unsigned int *data, int dataSize)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::loadTxBramMemory (resource = %d, addr = %d (0x%08x), data = 0x%08x, dataSize = %d)", resource, addr, addr, data, dataSize);
    bool status = false;
    if ((data != NULL) && (UTL_PROPERTY_MANAGER::GetSimulation () == false)) {
        status = true;
        evReg.Write (STXBRIX, resource, addr);
        for (int ii = 0; ii < dataSize; ii++) {
            evReg.Write (STXBRD, resource, data[ii]);
        } // for (int ii = 0; ...)
    } // if ((data != NULL) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::loadTxBramMemory (resource ...) = %d", status);
    return (status);
} // HsioUtilities::loadTxBramMemory ()

// ---------------------------------------------------------------------------
// Input : resource   is the actual HSIO resource to read
//         addr       is actual starting memory location of first two symbols
//         dataSize   indicates number of location to read (each data contains two symbols)
// Output: data       array to store the read data (each data contains two symbols)
// ---------------------------------------------------------------------------
bool HsioUtilities::readTxBramMemory (int resource, int addr, unsigned int *data, int dataSize)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::readTxBramMemory (resource = %d, addr = %d (0x%08x), data = 0x%08x, dataSize = %d)", resource, addr, addr, data, dataSize);
    bool status = false;
    if ((data != NULL) && (UTL_PROPERTY_MANAGER::GetSimulation () == false)) {
        status = true;
        evReg.Write (STXBRIX, resource, addr);
        for (int ii = 0; ii < dataSize; ii++) {
            data[ii] = evReg.Read (STXBRD, resource);
        } // for (int ii = 0; ...)
    } // if ((data != NULL) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::readTxBramMemory (resource ...) = %d", status);
    return (status);
} // HsioUtilities::readTxBramMemory ()





// ---------------------------------------------------------------------------
// Input : resource   is the actual HSIO resource to load
//         addr       is actual starting memory location of first two symbols
//         data       array contains two symbols per location in array
//         dataSize   indicates number of location to load in memory (which is half compared with number of symbols loaded)
// ---------------------------------------------------------------------------
bool HsioUtilities::loadRxBramMemory (int resource, int addr, const unsigned int *data, int dataSize)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::loadRxBramMemory (resource = %d, addr = %d (0x%08x), data = 0x%08x, dataSize = %d)", resource, addr, addr, data, dataSize);
    bool status = false;
    if ((data != NULL) && (UTL_PROPERTY_MANAGER::GetSimulation () == false)) {
        status = true;
        evReg.Write (SRXBRIX, resource, addr);
        for (int ii = 0; ii < dataSize; ii++) {
            evReg.Write (SRXBRD, resource, data[ii]);
        } // for (int ii = 0; ...)
    } // if ((data != NULL) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::loadRxBramMemory (resource ...) = %d", status);
    return (status);
} // HsioUtilities::loadRxBramMemory ()

// ---------------------------------------------------------------------------
// Input : resource   is the actual HSIO resource to read
//         addr       is actual starting memory location of first two symbols
//         dataSize   indicates number of location to read (each data contains two symbols)
// Output: data       array to store the read data (each data contains two symbols)
// ---------------------------------------------------------------------------
bool HsioUtilities::readRxBramMemory (int resource, int addr, unsigned int *data, int dataSize)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::readRxBramMemory (resource = %d, addr = %d (0x%08x), data = 0x%08x, dataSize = %d)", resource, addr, addr, data, dataSize);
    bool status = false;
    if ((data != NULL) && (UTL_PROPERTY_MANAGER::GetSimulation () == false)) {
        status = true;
        evReg.Write (SRXBRIX, resource, addr);
        for (int ii = 0; ii < dataSize; ii++) {
            data[ii] = evReg.Read (SRXBRD, resource);
        } // for (int ii = 0; ...)
    } // if ((data != NULL) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::readRxBramMemory (resource ...) = %d", status);
    return (status);
} // HsioUtilities::readRxBramMemory ()





// ---------------------------------------------------------------------------
// Input : resource   is the actual HSIO resource to load
//         addr       is actual starting memory location of first two symbols
//         data       array contains two symbols per location in array
//         dataSize   indicates number of location to load in memory (which is half compared with number of symbols loaded)
// ---------------------------------------------------------------------------
bool HsioUtilities::loadSdramMemory (int resource, int addr, const unsigned int *data, int dataSize)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::loadSdramMemory (resource = %d, addr = %d (0x%08x), data = 0x%08x, dataSize = %d)", resource, addr, addr, data, dataSize);
    bool status = false;
    if ((data != NULL) && (UTL_PROPERTY_MANAGER::GetSimulation () == false)) {
        status = true;
        evReg.Write (SSDRIX, resource, addr);
        for (int ii = 0; ii < dataSize; ii++) {
            evReg.Write (SSDRDA, resource, data[ii]);
        } // for (int ii = 0; ...)
    } // if ((data != NULL) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::loadSdramMemory (resource ...) = %d", status);
    return (status);
} // HsioUtilities::loadSdramMemory ()

// ---------------------------------------------------------------------------
// Input : resource   is the actual HSIO resource to read
//         addr       is actual starting memory location of first two symbols
//         dataSize   indicates number of memory to read (each data contains two symbols)
// Output: data       array to store the read data (each data contains two symbols)
// ---------------------------------------------------------------------------
bool HsioUtilities::readSdramMemory (int resource, int addr, unsigned int *data, int dataSize)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::readSdramMemory (resource = %d, addr = %d (0x%08x), data = 0x%08x, dataSize = %d)", resource, addr, addr, data, dataSize);
    bool status = false;
    if ((data != NULL) && (UTL_PROPERTY_MANAGER::GetSimulation () == false)) {
        status = true;
        evReg.Write (SSDRIX, resource, addr);
        for (int ii = 0; ii < dataSize; ii++) {
            data[ii] = evReg.Read (SSDRDA, resource);
        } // for (int ii = 0; ...)
    } // if ((data != NULL) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::readSdramMemory (resource ...) = %d", status);
    return (status);
} // HsioUtilities::readSdramMemory ()

// ---------------------------------------------------------------------------
// Input : resource         contains HSIO resource to load
//         memType          is the memory (SDRAM, BRAM) to load the waveform to
//         memAddr          is actual starting memory location of first two symbols
//         dualSymbolsArray flat array containing two symbols per location
//         numMemLocations  is number of memory locations to load, indicates size of dualSymbolsArray
// ---------------------------------------------------------------------------
bool HsioUtilities::loadMasterWaveform (const int &resource, const HsioMemoryType memType, const int memAddr, const unsigned int *dualSymbolsArray, const int numDualSymbols)
{
    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::loadMasterWaveform (resource = %d, memType = %d, memAddr = %d (0x%08x), dualSymbolsArray = 0x%08x, numDualSymbols = %d)", resource, memType, memAddr, memAddr, dualSymbolsArray, numDualSymbols);
    bool status = true;
    switch (memType) {
    case HSIO_TX_SDRAM_PIN_MEMORY_MANAGER:
    case HSIO_RX_SDRAM_PIN_MEMORY_MANAGER:
        // HELP, Niraj : Do we need to configure the SDRAM before loading master waveform
        // HsioUtilities::configSdram (iPins, memAddr, (memType == HSIO_TX_SDRAM_PIN_MEMORY_MANAGER) ? HSIO_SDRAM_DRV : HSIO_SDRAM_CMP);
        status &= HsioUtilities::loadSdramMemory (resource, memAddr, dualSymbolsArray, numDualSymbols);
        break;
    case HSIO_TX_BRAM_PIN_MEMORY_MANAGER:
        status &= HsioUtilities::loadTxBramMemory (resource, memAddr, dualSymbolsArray, numDualSymbols);
        break;
    case HSIO_RX_BRAM_PIN_MEMORY_MANAGER:
        status &= HsioUtilities::loadRxBramMemory (resource, memAddr, dualSymbolsArray, numDualSymbols);
        break;
    case HSIO_TX_SEQUENCE_MEMORY_MANAGER: // Waveform can not be loaded in TX Sequence Memory
    case HSIO_RX_SEQUENCE_MEMORY_MANAGER: // Waveform can not be loaded in RX Sequence Memory
    default: // Waveform can not be loaded in unknown memory
        status = false;
        break;
    } // switch (memType)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::loadMasterWaveform (resource ...) = %d", status);
    return (status);
} // HsioUtilities::loadMasterWaveform ()

// ---------------------------------------------------------------------------
// Input : resource        is the actual HSIO resource to copy / load
//         srcMemType      is source memory type (SDRAM, BRAM)
//         srcMemAddr      is source actual starting memory location of first two symbols
//         numMemLocations is number of memory locations to copy
//         destMemType     is destination memory type (SDRAM, BRAM)
//         destMemAddr     is destination actual starting memory location of first two symbols
//         site            site whose HSIO pins resources needs copying (Supported : SITE_#n, ACTIVE_SITES, LOADED_SITES)
//         rptCount        is number of time source pattern needs to be copied / flattened out in destination pattern
// ---------------------------------------------------------------------------
bool HsioUtilities::copyHsioMemory (const int resource, const HsioMemoryType srcMemType, const int srcMemAddr, const int numMemLocations, const HsioMemoryType destMemType, const int destMemAddr, const int rptCount)
{
    TR_DEBUG9 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::copyHsioMemory (resource = %d, srcMemType = %d, srcMemAddr = %d (0x%08x), numMemLocations = %d, destMemType = %d, destMemAddr = %d (0x%08x), rptCount = %d)", resource, srcMemType, srcMemAddr, srcMemAddr, numMemLocations, destMemType, destMemAddr, destMemAddr, rptCount);
    bool status = false;
    unsigned int *dataCache = new unsigned int[numMemLocations];
    if (dataCache != NULL) {
        status = true;
        switch (srcMemType) {
        case HSIO_TX_SDRAM_PIN_MEMORY_MANAGER:
        case HSIO_RX_SDRAM_PIN_MEMORY_MANAGER:
            // HELP, Niraj : Do we need to configure the SDRAM before loading master waveform
            // HsioUtilities::configSdram (iPins, memAddr, (srcMemType == HSIO_TX_SDRAM_PIN_MEMORY_MANAGER) ? HSIO_SDRAM_DRV : HSIO_SDRAM_CMP);
            status &= HsioUtilities::readSdramMemory (resource, srcMemAddr, dataCache, numMemLocations);
            break;
        case HSIO_TX_BRAM_PIN_MEMORY_MANAGER:
            status &= HsioUtilities::readTxBramMemory (resource, srcMemAddr, dataCache, numMemLocations);
            break;
        case HSIO_RX_BRAM_PIN_MEMORY_MANAGER:
            status &= HsioUtilities::readRxBramMemory (resource, srcMemAddr, dataCache, numMemLocations);
            break;
        case HSIO_TX_SEQUENCE_MEMORY_MANAGER: // Waveform can not be copied from TX Sequence Memory
        case HSIO_RX_SEQUENCE_MEMORY_MANAGER: // Waveform can not be copied from RX Sequence Memory
        default: // Waveform can not be copied from unknown memory
            status = false;
            break;
        } // switch (srcMemType)
        int loopDestMemAddr = destMemAddr;
        for (int rpt_index = 0; ((rpt_index < rptCount) && (status == true)); rpt_index++) {
            switch (srcMemType) {
            case HSIO_TX_SDRAM_PIN_MEMORY_MANAGER:
            case HSIO_RX_SDRAM_PIN_MEMORY_MANAGER:
                // HELP, Niraj : Do we need to configure the SDRAM before loading master waveform
                // HsioUtilities::configSdram (iPins, memAddr, (destMemType == HSIO_TX_SDRAM_PIN_MEMORY_MANAGER) ? HSIO_SDRAM_DRV : HSIO_SDRAM_CMP);
                status &= HsioUtilities::loadSdramMemory (resource, loopDestMemAddr, dataCache, numMemLocations);
                break;
            case HSIO_TX_BRAM_PIN_MEMORY_MANAGER:
                status &= HsioUtilities::loadTxBramMemory (resource, loopDestMemAddr, dataCache, numMemLocations);
                break;
            case HSIO_RX_BRAM_PIN_MEMORY_MANAGER:
                status &= HsioUtilities::loadRxBramMemory (resource, loopDestMemAddr, dataCache, numMemLocations);
                break;
            case HSIO_TX_SEQUENCE_MEMORY_MANAGER: // Waveform can not be copied from TX Sequence Memory
            case HSIO_RX_SEQUENCE_MEMORY_MANAGER: // Waveform can not be copied from RX Sequence Memory
            default: // Waveform can not be copied from unknown memory
                status = false;
                break;
            } // switch (srcMemType)
            // Update the loopDestMemAddr for next repeat copy/load
            loopDestMemAddr += numMemLocations;
        } // for (int rpt_index = 0; ...)
        delete []dataCache;
    } // if (dataCache != NULL)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::copyHsioMemory (resource ...) = %d", status);
    return (status);
} // HsioUtilities::copyHsioMemory ()

// ---------------------------------------------------------------------------
// Input : tx_seq            identifies whether its TX Sequencer or RX Sequencer
//         ipins             contains HSIO pins to program the sequence table
//         seq_start_addr    is starting address in the sequence memory
//         seq_entries_array array of sequence entries of type SequencerAttributeStruct
//         num_seq_entries   is number of entries in seq_entries_array
// ---------------------------------------------------------------------------
bool HsioUtilities::loadHsioSequence (bool tx_seq, const utl_IPinML &iPins, const int seq_start_addr, SequencerAttributeStruct *seq_entries_array, int num_seq_entries)
{
    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::loadHsioSequence (tx_seq = %d, iPins = %d, seq_start_addr = %d (0x%08x), seq_entries_array = 0x%08x, num_seq_entries = %d)", tx_seq, iPins.GetPgid (), seq_start_addr, seq_start_addr, seq_entries_array, num_seq_entries);
    int status = 0;
    // Call the driver to load 'num_seq_entries' Tx/Rx 'seq_entries_array'
    // in hardware for 'iPins' pins starting at 'seq_start_addr' address.
    // Walk through all the sequence data and program one sequence record at a time
    for (int i = 0; i < num_seq_entries; ++i) {
        bool lastSeg = ((i + 1) == num_seq_entries) ? true : false;
        int dataSrcSel = seq_entries_array[i].data_source_select;    // Only used for TX side, allows unique datasrc / tch.
        int dataSrc = seq_entries_array[i].data_source;
        // int dataSrc = seq_entries_array[i].data_source;
        if (tx_seq == true) {
            // Load TX Segment Order Ram
            HsioUtilities::loadTxSegOrdRam (iPins, (seq_start_addr + i), seq_entries_array[i].rpt_cnt, lastSeg, (seq_start_addr + i));
            // Load TX Segment Definition Ram
            HsioUtilities::loadTxSegDefRam (iPins, (seq_start_addr + i), seq_entries_array[i].waveform_length, seq_entries_array[i].waveform_start_address, seq_entries_array[i].oob, seq_entries_array[i].jitter, seq_entries_array[i].subrate_used, dataSrcSel);
            // Load TX Data Soource Ram
            // Tx Data source ram is now loaded at ::start.  JH - 03/09/12
        } // if (tx_seq == true)
        else {
            // Load RX Segment Order Ram
            HsioUtilities::loadRxSegOrdRam (iPins, (seq_start_addr + i), seq_entries_array[i].rpt_cnt, lastSeg, (seq_start_addr + i));
            // Laod RX Segment Definition Ram
            HsioUtilities::loadRxSegDefRam (iPins, (seq_start_addr + i), seq_entries_array[i].waveform_length, seq_entries_array[i].waveform_start_address, dataSrc, seq_entries_array[i].match_key_index, seq_entries_array[i].sync, seq_entries_array[i].acquire, seq_entries_array[i].track, seq_entries_array[i].subrate_used, seq_entries_array[i].eyeMask);
        } // else part of
    } // for (int i = 0; ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::loadHsioSequence (...) = %d", status);
    return (status);
} // HsioUtilities::loadHsioSequence ()

// ---------------------------------------------------------------------------
// Input : tx_seq            identifies whether its TX Sequencer or RX Sequencer
//         resource          contains HSIO resource to program the sequence table
//         seq_start_addr    is starting address in the sequence memory
//         seq_entries_array array of sequence entries of type SequencerAttributeStruct
//         num_seq_entries   is number of entries in seq_entries_array
// ---------------------------------------------------------------------------
bool HsioUtilities::loadHsioSequence (bool tx_seq, const int &resource, const int seq_start_addr, SequencerAttributeStruct *seq_entries_array, int num_seq_entries)
{
    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::loadHsioSequence (tx_seq = %d, resource = %d, seq_start_addr = %d (0x%08x), seq_entries_array = 0x%08x, num_seq_entries = %d)", tx_seq, resource, seq_start_addr, seq_start_addr, seq_entries_array, num_seq_entries);
    int status = 0;
    // Call the driver to load 'num_seq_entries' Tx/Rx 'seq_entries_array'
    // in hardware for 'iPins' pins starting at 'seq_start_addr' address.
    // Walk through all the sequence data and program one sequence record at a time
    for (int i = 0; i < num_seq_entries; ++i) {
        bool lastSeg = ((i + 1) == num_seq_entries) ? true : false;
        int dataSrcSel = seq_entries_array[i].data_source_select;    // Only used for TX side, allows unique datasrc / tch.
        int dataSrc = seq_entries_array[i].data_source;
        // int dataSrc = seq_entries_array[i].data_source;
        if (tx_seq == true) {
            // Load TX Segment Order Ram
            loadTxSegOrdRam (resource, (seq_start_addr + i), seq_entries_array[i].rpt_cnt, lastSeg, (seq_start_addr + i));
            // Load TX Segment Definition Ram
            loadTxSegDefRam (resource, (seq_start_addr + i), seq_entries_array[i].waveform_length, seq_entries_array[i].waveform_start_address, seq_entries_array[i].oob, seq_entries_array[i].jitter, seq_entries_array[i].subrate_used, dataSrcSel);
            // Load TX Data Soource Ram
        } // if (tx_seq == true)
        else {
            // Load RX Segment Order Ram
            loadRxSegOrdRam (resource, (seq_start_addr + i), seq_entries_array[i].rpt_cnt, lastSeg, (seq_start_addr + i));
            // Laod RX Segment Definition Ram
            loadRxSegDefRam (resource, (seq_start_addr + i), seq_entries_array[i].waveform_length, seq_entries_array[i].waveform_start_address, dataSrc, seq_entries_array[i].match_key_index, seq_entries_array[i].sync, seq_entries_array[i].acquire, seq_entries_array[i].track, seq_entries_array[i].subrate_used, seq_entries_array[i].eyeMask);
        } // else part of
    } // for (int i = 0; ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::loadHsioSequence (...) = %d", status);
    return (status);
} // HsioUtilities::loadHsioSequence ()

// ---------------------------------------------------------------------------
// Load the TX segment order ram
// ---------------------------------------------------------------------------
// Input :    iPins      contains HSIO pins to program transmit segment order ram
//            addr       is address at which segment order ram needs update
//            repCount   is repeat count of the given segment (0 = Infinite repeat)
//            lstSeg     is flag to indicate whether current segment is last in the sequence
//            segDefAddr is the address of the segment to run
// ---------------------------------------------------------------------------
void HsioUtilities::loadTxSegOrdRam (const utl_IPinML &iPins, int addr, int repCount, bool lastSeg, int segDefAddr)
{
    HsioIterator Loop_TX16 (iPins, HsioIterator::hsio_resource_grp_16_tx); // for iterating TX  FMT016 hsio resources
    int resource = NO_MORE_RESOURCES;
    while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES) {
        loadTxSegOrdRam (resource, addr, repCount, lastSeg, addr);
    } // while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES)
} // HsioUtilities::loadTxSegOrdRam ()

// ---------------------------------------------------------------------------
// Load the TX segment order ram
// ---------------------------------------------------------------------------
// Input :    resource   contains HSIO resource to program transmit segment order ram
//            addr       is address at which segment order ram needs update
//            repCount   is repeat count of the given segment (0 = Infinite repeat)
//            lstSeg     is flag to indicate whether current segment is last in the sequence
//            segDefAddr is the address of the segment to run
// ---------------------------------------------------------------------------
void HsioUtilities::loadTxSegOrdRam (const int &resource, int addr, int repCount, bool lastSeg, int segDefAddr)
{
    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::loadTxSegOrdRam (resource = %d, addr = %d (0x%08x), repCount = %d, lastSeg = %d, segDefAddr = %d)", resource, addr, addr, repCount, lastSeg, segDefAddr);
    // repCount   = how many times to repeat segment.
    // lastSeg    = is this the last segment in sequence?
    // segDefAddr = address of the segment to run.
    int reg_STXSODA_value = (segDefAddr & 0x3FF)         | 0x00000400;  // SD_TX_SEGDEF_ADDR
    reg_STXSODA_value |= ((lastSeg << 11) & 0x800)       | 0x00001000;  // SD_TX_LAST_SEGMENT
    reg_STXSODA_value |= ((repCount << 13) & 0x1FFFE000) | 0x20000000;  // SD_TX_SEG_RPT_CNT
    evReg.Write (STXSOIX, resource, addr);                  // Index (starting addr of reg_STXSODA_value write)
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxSegOrdRam - Write (   STXSOIX, %5d, 0x%08x)", resource, addr);
    evReg.Write (STXSODA, resource, reg_STXSODA_value);     // Segment Order Ram value
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxSegOrdRam - Write (   STXSODA, %5d, 0x%08x)", resource, reg_STXSODA_value);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::loadTxSegOrdRam (...)");
} // HsioUtilities::loadTxSegOrdRam ()

// ---------------------------------------------------------------------------
// Load the TX segment def ram
// ---------------------------------------------------------------------------
// Input :    iPins      contains HSIO pins to program transmit segment definition ram
//            addr       is address at which segment definition ram needs update
//            segLength  is length of the TX segment to run (must be multiple of 40 UIs or four 10-bit symbols)
//            segPtr     is segment pointer for each channel (at present segPtr is not used)
//            outOfBand  is flag to indicate whether current segment needs to generate OOB
//            jitter     is flag to indicate whether current segment needs to generate Jitter
//            replicate  is flag to indicate whether current segment has replication enabled (rate programmed via STREPDECRT)
//            dataSrcSel is data source selection for the current segment
// ---------------------------------------------------------------------------
void HsioUtilities::loadTxSegDefRam (const utl_IPinML &iPins, int addr, int segLength, int segPtr, bool outOfBand, bool jitter, bool replicate, int dataSrcSel)
{
    HsioIterator Loop_TX16 (iPins, HsioIterator::hsio_resource_grp_16_tx);  // for iterating TX  FMT016 hsio resources
    int resource = NO_MORE_RESOURCES;
    while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES) {
        loadTxSegDefRam (resource, addr, segLength, segPtr, outOfBand, jitter, replicate, dataSrcSel);
    } // while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES)
} // HsioUtilities::loadTxSegDefRam ()

// ---------------------------------------------------------------------------
// Load the TX segment def ram
// ---------------------------------------------------------------------------
// Input :    resource   contains HSIO resource to program transmit segment definition ram
//            addr       is address at which segment definition ram needs update
//            segLength  is length of the TX segment to run (must be multiple of 40 UIs or four 10-bit symbols)
//            segPtr     is segment pointer for each channel (at present segPtr is not used)
//            outOfBand  is flag to indicate whether current segment needs to generate OOB
//            jitter     is flag to indicate whether current segment needs to generate Jitter
//            replicate  is flag to indicate whether current segment has replication enabled (rate programmed via STREPDECRT)
//            dataSrcSel is data source selection for the current segment
// ---------------------------------------------------------------------------
void HsioUtilities::loadTxSegDefRam (const int &resource, int addr, int segLength, int segPtr, bool outOfBand, bool jitter, bool replicate, int dataSrcSel)
{
    TR_DEBUG9 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::loadTxSegDefRam (resource = %d, addr = %d (0x%08x), segLength = %d, segPtr = %d, outOfBand = %d, jitter = %d, replicate = %d, dataSrcSel = %d)", resource, addr, addr, segLength, segPtr, outOfBand, jitter, replicate, dataSrcSel);

    bool plog = false;
    if (TR_DEBUG (EV_HSIO_DEBUG, BIT_28, FALSE)) {
        plog = true;
    }
    int reg_STXSADA_value = (outOfBand & 0x01)      | 0x00000002;  // SD_TX_OOB
    reg_STXSADA_value |= ((dataSrcSel & 0x0F) << 2) | 0x00000040;  // SD_TX_DATA_SRC_SEL
    reg_STXSADA_value |= (jitter << 7)              | 0x00000100;  // SD_TX_JITTER_ENABLE
    reg_STXSADA_value |= (replicate << 9)           | 0x00000400;  // SD_TX_REPLICATE
    if (addr >= 1) {
        reg_STXSADA_value |= (plog << 11)               | 0x00001000;  // SD_TX_PLOG
    }
    else {
        reg_STXSADA_value |= 0x00001000;  // SD_TX_PLOG
    }

    evReg.Write (STXSLIX, resource, addr);                  // Index (addr of data write for seg length), F016
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxSegDefRam - Write (   STXSLIX, %5d, 0x%08x)", resource, addr);
    evReg.Write (STXSLDA, resource, segLength);             // length of the segment measured in symbols (10 ui), F016
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxSegDefRam - Write (   STXSLDA, %5d, 0x%08x)", resource, segLength);
    evReg.Write (STXSAIX, resource, addr);                  // Index (addr of data write for seg attribute), F016
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxSegDefRam - Write (   STXSAIX, %5d, 0x%08x)", resource, addr);
    evReg.Write (STXSADA, resource, reg_STXSADA_value);     // Segment Data Attribute
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxSegDefRam - Write (   STXSADA, %5d, 0x%08x)", resource, reg_STXSADA_value);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::loadTxSegDefRam (...)");
} // HsioUtilities::loadTxSegDefRam ()

// ---------------------------------------------------------------------------
// Load the data source ram
// ---------------------------------------------------------------------------
// Input :    resource   contains HSIO resource to program transmit segment data source select ram
//            addr       is address within the data source select ram
//            dataSrc    is data source slection value for the given data source select ram address
// ---------------------------------------------------------------------------
void HsioUtilities::loadTxDataSrcRam (const int &resource, int addr, int dataSrc)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::loadTxDataSrcRam (resource = %d, addr = %d (0x%08x), dataSrc = %d)", resource, addr, addr, dataSrc);
    evReg.Write (STXDSRCIX, resource, addr);                // Index (within the data source ram memory)
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxDataSrcRam - Write ( STXDSRCIX, %5d, 0x%08x)", resource, addr);
    evReg.Write (STXDSRCDA, resource, dataSrc);             // Source Select value
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxDataSrcRam - Write ( STXDSRCDA, %5d, 0x%08x)", resource, dataSrc);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::loadTxDataSrcRam (...)");
} // HsioUtilities::loadTxDataSrcRam ()

// ---------------------------------------------------------------------------
// Input : resource               contains HSIO resource to program the sequence Segment pointer table
//         seq_start_addr         is starting address in the sequence memory
//         segPtr_entries_array   array of sequence entries of type int
//         num_seq_entries        is number of entries in seq_entries_array
// ---------------------------------------------------------------------------
void HsioUtilities::loadTxSequenceSegPtr (const int &resource, const int seq_start_addr, int *segPtr_entries_array, int num_seq_entries)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::loadTxSequenceSegPtr (resource = %d, seq_start_addr = %d (0x%08x), segPtr_entries_array = 0x%08x, num_seq_entries = %d)", resource, seq_start_addr, seq_start_addr, segPtr_entries_array, num_seq_entries);
    for (int i = 0; i < num_seq_entries; ++i) {
        int addr = (seq_start_addr + i);
        int segPtr = segPtr_entries_array[i];
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::loadTxSequenceSegPtr (entry = %d, seq_addr = %d, segPtr = 0x%08x)", i, addr, segPtr);
        evReg.Write (STXSPIX, resource, addr);                  // Index (addr of data write for seg index ptr), F004
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxSequenceSegPtr - Write (   STXSPIX, %5d, 0x%08x)", resource, addr);
        evReg.Write (STXSPDA, resource, segPtr);                // segment index pointer ram,  F004
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadTxSequenceSegPtr - Write (   STXSPDA, %5d, 0x%08x)", resource, segPtr);
    } // for (int i = 0; ...)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::loadTxSequenceSegPtr (...)");
} // HsioUtilities::loadTxSequenceSegPtr ()

// ---------------------------------------------------------------------------
// Load the RX segment order ram
// ---------------------------------------------------------------------------
// Input :    iPins      contains HSIO pins to program receive segment order ram
//            addr       is address at which segment order ram needs update
//            repCount   is repeat count of the given segment (0 = Infinite repeat)
//            lstSeg     is flag to indicate whether current segment is last in the sequence
//            segDefAddr is the address of the segment to run
// ---------------------------------------------------------------------------
void HsioUtilities::loadRxSegOrdRam (const utl_IPinML &iPins, int addr, int repCount, bool lastSeg, int segDefAddr)
{
    HsioIterator Loop_RX4 (iPins, HsioIterator::hsio_resource_grp_4_rx);   // for iterating RX  FMT004 hsio resources
    int resource = NO_MORE_RESOURCES;
    while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES) {
        loadRxSegOrdRam (resource, addr, repCount, lastSeg, segDefAddr);
    } // while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES)
} // HsioUtilities::loadRxSegOrdRam ()

// ---------------------------------------------------------------------------
// Load the RX segment order ram
// ---------------------------------------------------------------------------
// Input :    resource   contains HSIO resource to program receive segment order ram
//            addr       is address at which segment order ram needs update
//            repCount   is repeat count of the given segment (0 = Infinite repeat)
//            lstSeg     is flag to indicate whether current segment is last in the sequence
//            segDefAddr is the address of the segment to run
// ---------------------------------------------------------------------------
void HsioUtilities::loadRxSegOrdRam (const int &resource, int addr, int repCount, bool lastSeg, int segDefAddr)
{
    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::loadRxSegOrdRam (resource = %d, addr = %d (0x%08x), repCount = %d, lastSeg = %d, segDefAddr = %d)", resource, addr, addr, repCount, lastSeg, segDefAddr);
    /* repCount   - how many times to repeat segment.
       lastSeg    - is this the last segment in sequence?
       segDefAddr - address of the segment to run.
    */
    int reg_SRXSODA_value = (segDefAddr & 0x3FF)         | 0x00000400;  // SD_RX_SEGDEF_ADDR
    reg_SRXSODA_value |= ((lastSeg << 11) & 0x800)       | 0x00001000;  // SD_RX_LAST_SEGMENT
    reg_SRXSODA_value |= ((repCount << 13) & 0x1FFFE000) | 0x20000000;  // SD_RX_SEG_RPT_CNT
    evReg.Write (SRXSOIX, resource, addr);                          // Index (addr of reg_SRXSODA_value write for seg index ptr), F004
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadRxSegOrdRam - Write (   SRXSOIX, %5d, 0x%08x)", resource, addr);
    evReg.Write (SRXSODA, resource, reg_SRXSODA_value);             // segment index pointer ram,  F004
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadRxSegOrdRam - Write (   SRXSODA, %5d, 0x%08x)", resource, reg_SRXSODA_value);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::loadRxSegOrdRam (...)");
} // HsioUtilities::loadRxSegOrdRam ()

// ---------------------------------------------------------------------------
// Load the RX segment definition rams
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO pins to program transmit segment definition ram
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
void HsioUtilities::loadRxSegDefRam (const utl_IPinML &iPins, int addr, int segLength, int segPtr, int dataSrcSel, int matchSelect, bool syncSearch, bool compAcqEnable, bool track, bool decimate, bool eyeMask)
{
    HsioIterator Loop_RX4 (iPins, HsioIterator::hsio_resource_grp_4_rx);   // for iterating RX  FMT004 hsio resources
    int resource = NO_MORE_RESOURCES;
    while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES) {
        loadRxSegDefRam (resource, addr, segLength, segPtr, dataSrcSel, matchSelect, syncSearch, compAcqEnable, track, decimate, eyeMask);
    } // while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES)
} // HsioUtilities::loadRxSegDefRam ()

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
void HsioUtilities::loadRxSegDefRam (const int &resource, int addr, int segLength, int segPtr, int dataSrcSel, int matchSelect, bool syncSearch, bool compAcqEnable, bool track, bool decimate, bool eyeMask)
{
    TR_DEBUG12 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::loadRxSegDefRam (resource = %d, addr = %d (0x%08x), segLength = %d, segPtr = %d, dataSrcSel = %d, matchSelect = %d, syncSearch = %d, compAcqEnable = %d, track = %d, decimate = %d, eyeMask = %d)", resource, addr, addr, segLength, segPtr, dataSrcSel, matchSelect, syncSearch, compAcqEnable, track, decimate, eyeMask);
    bool matchSearch = (matchSelect == -1) ? false : true;
    if (matchSelect == -1) {
        // For entries without the match keys, set the SD_RX_MCH_KEY_SEL = 0
        matchSelect = 0;
    } // if (matchSelect == -1)
    bool oob = false; // not supported on RX
    bool dlog = false;
    if (TR_DEBUG (EV_HSIO_DEBUG, BIT_28, FALSE)) {
        dlog = true;  // Store the first 64 fails
    }
    int reg_SRXSADA_data = compAcqEnable             | 0x00000002;  // SD_RX_COMPACQ
    reg_SRXSADA_data |= ((dataSrcSel & 0x0F) << 2)   | 0x00000040;  // SD_RX_DATA_SRC
    reg_SRXSADA_data |= (matchSearch << 7)           | 0x00000100;  // SD_RX_MATCH_SEARCH
    reg_SRXSADA_data |= (syncSearch << 9)            | 0x00000400;  // SD_RX_SYNC_SEARCH
    reg_SRXSADA_data |= ((matchSelect & 0x03) << 11) | 0x00002000;  // SD_RX_MCH_KEY_SEL
    reg_SRXSADA_data |= (oob << 14)                  | 0x00008000;  // SD_RX_OOB
    reg_SRXSADA_data |= (dlog << 16)                 | 0x00020000;  // SD_RX_DLOG
    reg_SRXSADA_data |= (decimate << 18)             | 0x00080000;  // SD_RX_DECIMATE
    reg_SRXSADA_data |= (track << 21)                | 0x00800000;  // SD_RX_TRACK
    reg_SRXSADA_data |= (eyeMask << 24)              | 0x02000000;  // SD_RX_EYEMASK

    evReg.Write (SRXSLIX, resource, addr);             // (addr of data write for seg length), F004
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadRxSegDefRam - Write (   SRXSLIX, %5d, 0x%08x)", resource, addr);
    evReg.Write (SRXSLDA, resource, segLength);        // segment length, in symbols (10 ui)., F004
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadRxSegDefRam - Write (   SRXSLDA, %5d, 0x%08x)", resource, segLength);
    evReg.Write (SRXSPIX, resource, addr);             // (addr of data write for seg index ptr), F004
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadRxSegDefRam - Write (   SRXSPIX, %5d, 0x%08x)", resource, addr);
    evReg.Write (SRXSPDA, resource, segPtr);           // segment index pointer ram, FMT004
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadRxSegDefRam - Write (   SRXSPDA, %5d, 0x%08x)", resource, segPtr);
    evReg.Write (SRXSAIX, resource, addr);             // (addr of data write for seg attribute), F004
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadRxSegDefRam - Write (   SRXSAIX, %5d, 0x%08x)", resource, addr);
    evReg.Write (SRXSADA, resource, reg_SRXSADA_data); // segment attribute data, F004
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::loadRxSegDefRam - Write (   SRXSADA, %5d, 0x%08x)", resource, reg_SRXSADA_data);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::loadRxSegDefRam (...)");
} // HsioUtilities::loadRxSegDefRam ()

// ---------------------------------------------------------------------------
// Set start address & replication rate
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO pins to start the transmit sequence
//            addr          is sequence starting address
//            rep_rate      is replication rate for the transmit sequence
//            disparity     is flag to enable / disable the transmit disparity
// ---------------------------------------------------------------------------
void HsioUtilities::setTxSeqVars (const utl_IPinML &iPins, int addr, int rep_rate, bool disparity)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setTxSeqVars (iPins = %d, addr = %d (0x%08x), rep_rate = %d, disparity = %d)", iPins.GetPgid (), addr, addr, rep_rate, disparity);
    int resource = NO_MORE_RESOURCES;
    // Step 1 : Write FMT016 registers (STXSOSTADR - addr, STREPDECRT - rep_rate)
    HsioIterator Loop_TX16 (iPins, HsioIterator::hsio_resource_grp_16_tx);  // for iterating TX  FMT016 hsio resources, one write per HSIO Lapis
    while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES) {
        // Define which TX pattern sequence to start
        evReg.Write (STXSOSTADR, resource, addr);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setTxSeqVars - Write (STXSOSTADR, %5d, 0x%08x)", resource, addr);
        // Set the SD TX replication rate
        evReg.Write (STREPDECRT, resource, rep_rate);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setTxSeqVars - Write (STREPDECRT, %5d, 0x%08x)", resource, rep_rate);
    } // while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES)
    // Step 2 : Write FMT004 registers (STXDPCTL - disparity)
    unsigned32 reg_STXDPCTL_value = (disparity == true) ? EVr_SERDES_TX_TRANSLATE_DISPARITY_ON : EVr_SERDES_TX_TRANSLATE_DISPARITY_OFF;
    HsioIterator Loop_TX4 (iPins, HsioIterator::hsio_resource_grp_4_tx);   // for iterating TX  FMT004 hsio resources, one write per HSIO TX Lane
    while ((resource = Loop_TX4.Next ()) != NO_MORE_RESOURCES) {
        // Define which TX disparity control
        evReg.Write (STXDPCTL, resource, reg_STXDPCTL_value);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setTxSeqVars - Write (STXDPCTL, %5d, 0x%08x)", resource, reg_STXDPCTL_value);
    } // while ((resource = Loop_TX4.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setTxSeqVars (...)");
} // HsioUtilities::setTxSeqVars ()

// ---------------------------------------------------------------------------
// Set start address & replication rate
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO pins to start the transmit sequence
//            addr          is sequence starting address
//            rep_rate      is replication rate for the transmit sequence
// ---------------------------------------------------------------------------
void HsioUtilities::setTxSeqVars (const utl_IPinML &iPins, int addr, int rep_rate)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setTxSeqVars (iPins = %d, addr = %d (0x%08x), rep_rate = %d)", iPins.GetPgid (), addr, addr, rep_rate);
    int resource = NO_MORE_RESOURCES;
    // Step 1 : Write FMT016 registers (STXSOSTADR - addr, STREPDECRT - rep_rate)
    HsioIterator Loop_TX16 (iPins, HsioIterator::hsio_resource_grp_16_tx);  // for iterating TX  FMT016 hsio resources, one write per HSIO Lapis
    while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES) {
        // Define which TX pattern sequence to start
        evReg.Write (STXSOSTADR, resource, addr);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setTxSeqVars - Write (STXSOSTADR, %5d, 0x%08x)", resource, addr);
        // Set the SD TX replication rate
        evReg.Write (STREPDECRT, resource, rep_rate);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setTxSeqVars - Write (STREPDECRT, %5d, 0x%08x)", resource, rep_rate);
    } // while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setTxSeqVars (...)");
} // HsioUtilities::setTxSeqVars ()

// ---------------------------------------------------------------------------
// Set Disparity and Prbs type
// ---------------------------------------------------------------------------
// Input :    resource      contains HSIO pins to start the transmit sequence
//            disparity     is flag to enable / disable the transmit disparity
//            prbsType      is Prbs type for the whole functional run
//            prbsSeed      is Prbs Seed for the Prbs
//            toggleFirst   is First bit of the toggle sequence
// ---------------------------------------------------------------------------
void HsioUtilities::setTxPrbsAndDisparity (const int &resource, bool disparity, int prbsType, int prbsSeed, int toggleFirst)
{
    // For inverted PRBS patterns, check bit 0x10.  ie.  (0x10 & prbsType)
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setTxPrbsAndDisparity (resource = %d, disparity = %d, prbsType = %d, prbsSeed = %d, toggleFirst = %d)", resource, disparity, prbsType, prbsSeed, toggleFirst);
    // Write FMT004 registers (STXDPCTL - toggle init value, disparity and prbs type)
    unsigned32 reg_STXDPCTL_value = ( ((toggleFirst == 1) ? EVr_SERDES_TX_TOGGLE_INIT_BIT_ONE : EVr_SERDES_TX_TOGGLE_INIT_BIT_ZERO) |
                                      ((disparity == true) ? EVr_SERDES_TX_TRANSLATE_DISPARITY_ON : EVr_SERDES_TX_TRANSLATE_DISPARITY_OFF) |
                                      (((prbsType & HSIO_PRBS_INVERT) == 0) ? EVr_SERDES_TX_PRBS_INV_DIS : EVr_SERDES_TX_PRBS_INV_EN)  |
                                      (EVr_SERDES_TX_PRBS7_SELECT | (prbsType & 0x03)) );
    evReg.Write (STXDPCTL, resource, reg_STXDPCTL_value);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setTxPrbsAndDisparity - Write (STXDPCTL,  %5d, 0x%08x)", resource, reg_STXDPCTL_value);
    unsigned32 reg_STXPRBSSD_value = ( (prbsSeed == -1) ? 1 : prbsSeed );
    evReg.Write (STXPRBSSD, resource, reg_STXPRBSSD_value);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setTxPrbsAndDisparity - Write (STXPRBSSD, %5d, 0x%08x)", resource, reg_STXPRBSSD_value);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setTxPrbsAndDisparity (...)");
} // HsioUtilities::setTxSeqVars ()

// ---------------------------------------------------------------------------
// Set start address & decimation rate
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO pins to start the receive sequence
//            addr          is sequence starting address
//            dec_rate      is decimation rate for the receive sequence
//            disparity     is flag to enable / disable the receive disparity
// ---------------------------------------------------------------------------
void HsioUtilities::setRxSeqVars (const utl_IPinML &iPins, int addr, int dec_rate, bool disparity)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setRxSeqVars (iPins = %d, addr = %d (0x%08x), dec_rate = %d, disparity = %d)", iPins.GetPgid (), addr, addr, dec_rate, disparity);
    int resource = NO_MORE_RESOURCES;
    // Step 1 : Write FMT016 registers (SRXSOSTADR - addr, SRREPDECRT - dec_rate)
    HsioIterator Loop_RX16 (iPins, HsioIterator::hsio_resource_grp_16_rx);  // for iterating RX  FMT016 hsio resources, one write per HSIO Lapis
    while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES) {
        // Define which RX pattern sequence to start
        evReg.Write (SRXSOSTADR, resource, addr);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setRxSeqVars - Write (SRXSOSTADR, %5d, 0x%08x)", resource, addr);
        // Set the SD RX replication rate
        evReg.Write (SRREPDECRT, resource, dec_rate);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setRxSeqVars - Write (SRREPDECRT, %5d, 0x%08x)", resource, dec_rate);
    } // while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES)
    // Step 2 : Write FMT004 registers (SRXDPCTL - disparity)
    unsigned32 reg_SRXDPCTL_value = (disparity == true) ? EVr_SERDES_RX_TRANSLATE_DISPARITY_ON : EVr_SERDES_RX_TRANSLATE_DISPARITY_OFF;
    HsioIterator Loop_RX4 (iPins, HsioIterator::hsio_resource_grp_4_rx);  // for iterating RX  FMT016 hsio resources, one write per HSIO RX Lane
    while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES) {
        // Define which RX disparity control
        evReg.Write (SRXDPCTL, resource, reg_SRXDPCTL_value);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setRxSeqVars - Write (SRXDPCTL, %5d, 0x%08x)", resource, reg_SRXDPCTL_value);
    } // while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setRxSeqVars (...)");
} // HsioUtilities::setRxSeqVars ()

// ---------------------------------------------------------------------------
// Set start address & decimation rate
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO pins to start the receive sequence
//            addr          is sequence starting address
//            dec_rate      is decimation rate for the receive sequence
// ---------------------------------------------------------------------------
void HsioUtilities::setRxSeqVars (const utl_IPinML &iPins, int addr, int dec_rate)
{
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setRxSeqVars (iPins = %d, addr = %d (0x%08x), dec_rate = %d)", iPins.GetPgid (), addr, addr, dec_rate);
    int resource = NO_MORE_RESOURCES;
    // Step 1 : Write FMT016 registers (SRXSOSTADR - addr, SRREPDECRT - dec_rate)
    HsioIterator Loop_RX16 (iPins, HsioIterator::hsio_resource_grp_16_rx);  // for iterating RX  FMT016 hsio resources, one write per HSIO Lapis
    while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES) {
        // Define which RX pattern sequence to start
        evReg.Write (SRXSOSTADR, resource, addr);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setRxSeqVars - Write (SRXSOSTADR, %5d, 0x%08x)", resource, addr);
        // Set the SD RX replication rate
        evReg.Write (SRREPDECRT, resource, dec_rate);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setRxSeqVars - Write (SRREPDECRT, %5d, 0x%08x)", resource, dec_rate);
    } // while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setRxSeqVars (...)");
} // HsioUtilities::setRxSeqVars ()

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
void HsioUtilities::setRxPrbsDisparityAndAcqMode (const int &resource, bool disparity, int prbsType, int prbsSeed, int compAcqMode, int toggleFirst)
{
    // For inverted PRBS patterns, check bit 0x10.  ie.  (0x10 & prbsType)
    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setRxPrbsDisparityAndAcqMode (resource = %d, disparity = %d, prbsType = %d, prbsSeed = %d, compAcqMode = %d, toggleFirst = %d)", resource, disparity, prbsType, prbsSeed, compAcqMode, toggleFirst);
    unsigned32 reg_SRXDPCTL_value = ( ((toggleFirst == 1) ? EVr_SERDES_RX_TOGGLE_INIT_BIT_ONE : EVr_SERDES_RX_TOGGLE_INIT_BIT_ZERO) |
                                      ((disparity == true) ? EVr_SERDES_RX_TRANSLATE_DISPARITY_ON : EVr_SERDES_RX_TRANSLATE_DISPARITY_OFF) |
                                      (((prbsType & HSIO_PRBS_INVERT) == 0) ? EVr_SERDES_RX_PRBS_INV_DIS : EVr_SERDES_RX_PRBS_INV_EN)  |
                                      (EVr_SERDES_RX_PRBS7_SELECT | (prbsType & 0x03)) );
    reg_SRXDPCTL_value |= ((compAcqMode & 0x03) << 3) | 0x00000020;  // SD_RX_COMPACQ_MODE
    evReg.Write (SRXDPCTL, resource, reg_SRXDPCTL_value);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setRxPrbsDisparityAndAcqMode - Write (SRXDPCTL,  %5d, 0x%08x)", resource, reg_SRXDPCTL_value);
    unsigned32 reg_SRXPRBSSD_value = ( (prbsSeed == -1) ? 1 : prbsSeed );
    evReg.Write (SRXPRBSSD, resource, reg_SRXPRBSSD_value);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setRxPrbsDisparityAndAcqMode - Write (SRXPRBSSD, %5d, 0x%08x)", resource, reg_SRXPRBSSD_value);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setRxPrbsDisparityAndAcqMode (...)");
} // HsioUtilities::setTxSeqVars ()

// ---------------------------------------------------------------------------
// Set the idle symbol for transmit pins
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO transmit pins for which to set the Idle Symbol
//            idle_sym      is 10-bit Idle Symbol (Transmitted as part of Home Keep Alive)
// ---------------------------------------------------------------------------
void HsioUtilities::setTxIdleSymbol (const utl_IPinML &iPins, int idle_sym)
{
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setTxIdleSymbol (iPins = %d, idle_sym = %d (0x%08x))", iPins.GetPgid (), idle_sym, idle_sym);
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_TX4 (iPins, HsioIterator::hsio_resource_grp_4_tx);   // for iterating TX  FMT004 hsio resources, one write per HSIO TX Lane
    while ((resource = Loop_TX4.Next ()) != NO_MORE_RESOURCES) {
        // Set the TX Idle symbol
        evReg.Write (STXIDSYM, resource, idle_sym);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setTxIdleSymbol - Write (STXIDSYM, %5d, 0x%08x)", resource, idle_sym);
    } // while ((resource = Loop_TX4.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setTxIdleSymbol (...)");
} // HsioUtilities::setTxIdleSymbol ()

// ---------------------------------------------------------------------------
// Start the transmit sequencer
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO transmit pins to start the sequencer
//            triggered     is flag indicating whether to start immediate (non-triggered) or start on next trigger event
//            primeSdram    is flag to indicate whether to prime the SDRAM or not
// ---------------------------------------------------------------------------
bool HsioUtilities::startTxSequence (const utl_IPinML &iPins, bool triggered, const char *sequenceName, bool primeSdram)
{
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::startTxSequence (iPins = %d, triggered = %d, primeSdram = %d)", iPins.GetPgid (), triggered, primeSdram);
    bool status = true;
    int resource = NO_MORE_RESOURCES;

    int MaxSdPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_SD_PER_SYSTEM");
    unsigned32  *reg_SLNCHCTL_value_array = new unsigned32[ MaxSdPerSystem ];
    memset (reg_SLNCHCTL_value_array, 0, sizeof (unsigned32) * MaxSdPerSystem);

    HsioIterator Loop_TX2 (iPins, HsioIterator::hsio_resource_grp_2_tx);  // fmt002, one per TX P/N channel
    while ((resource = Loop_TX2.Next ()) != NO_MORE_RESOURCES) {
        int hsio_normal_channel_index = Loop_TX2.GetInstance ();
        int hsio_normal_sd_index = hsio_normal_channel_index / HSIO_NUM_RESOURCES_PER_SD;
        int hsio_normal_tx_channel_index_on_sd = ((hsio_normal_channel_index & ~0x3) % HSIO_NUM_RESOURCES_PER_SD) / HSIO_NUM_RESOURCES_PER_LANE;
        int reg_SLNCHCTL_value = (0x3 << ((hsio_normal_tx_channel_index_on_sd * 2) + EVr_SERDES_SLNCHCTL_CHNL_SELECT_OFFSET));
        reg_SLNCHCTL_value_array[hsio_normal_sd_index] |= reg_SLNCHCTL_value;
    } // while ((resource = Loop_TX2.Next ()) != NO_MORE_RESOURCES)

    HsioIterator Loop_TX16 (iPins, HsioIterator::hsio_resource_grp_16_tx);  // fmt016, one write per HSIO Lapis
    while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES) {
        // poll for SD not busy before for launch
        if (HsioUtilities::pollHsioForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startTxSequence - SD is busy #1");
            EV_String errorStr;
            errorStr.sprintf ("Failed to start TX sequence: %s. SDRam is busy for channel %d.", sequenceName, resource);
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        } // if (HsioUtilities::pollHsioForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0))

        // enable the TX channels which are active for current SD (based on active site)
        int hsio_normal_channel_index = Loop_TX16.GetInstance ();
        int hsio_normal_sd_index = hsio_normal_channel_index / HSIO_NUM_RESOURCES_PER_SD;
        evReg.Write (SLNCHCTL, resource, reg_SLNCHCTL_value_array[hsio_normal_sd_index]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startTxSequence - Write (  SLNCHCTL, %5d, 0x%08x)", resource, reg_SLNCHCTL_value_array[hsio_normal_sd_index]);

        if (primeSdram == true) {
            // prime the SD SDRAM fifo (not needed but safe for bram use model)
            evReg.Write (SSDRCSR, resource, EVr_SERDES_SDRAM_PRIME);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startTxSequence - Write (   SSDRCSR, %5d, 0x%08x)", resource, EVr_SERDES_SDRAM_PRIME);
        }

        // poll for SD not busy before for launch
        if (HsioUtilities::pollHsioForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startTxSequence - SD is busy #2");
            EV_String errorStr;
            errorStr.sprintf ("Failed to start TX sequence: %s. SDRam is busy for channel %d.", sequenceName, resource);
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        } // if (HsioUtilities::pollHsioForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0))

        // If not triggered start, do the CPU start
        if (triggered == false) {
            // start these pins NOW
            evReg.Write (SLNCHCTL, resource, EVr_SERDES_SLNCHCTL_TX_LAUNCH_CPU);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startTxSequence - Write (  SLNCHCTL, %5d, 0x%08x)", resource, EVr_SERDES_SLNCHCTL_TX_LAUNCH_CPU);
        } // if (triggered == false)
        else {
            // start these pins on next triggered event
            evReg.Write (SLNCHCTL, resource, EVr_SERDES_SLNCHCTL_TX_LAUNCH_TRIGGER);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startTxSequence - Write (  SLNCHCTL, %5d, 0x%08x)", resource, EVr_SERDES_SLNCHCTL_TX_LAUNCH_TRIGGER);
        } // else part of if (triggered == false)
    } // while ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES)

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::startTxSequence (iPins ...) = %d", status);

    delete []reg_SLNCHCTL_value_array;

    return (status);
} // HsioUtilities::startTxSequence ()

// ---------------------------------------------------------------------------
// Start the receive sequencer
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO receive pins to start the sequencer
//            triggered     is flag indicating whether to start immediate (non-triggered) or start on next trigger event
//            primeSdram    is flag to indicate whether to prime the SDRAM or not
// ---------------------------------------------------------------------------
bool HsioUtilities::startRxAcqSequence (const utl_IPinML &iPins, bool triggered, const char *sequenceName, bool primeSdram)
{
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::startRxAcqSequence (iPins = %d, triggered = %d, primeSdram = %d)", iPins.GetPgid (), triggered, primeSdram);
    bool status = true;
    int resource = NO_MORE_RESOURCES;

    int MaxSdPerSystem = HSIOSupport::GetHardwareConstraint("HSIO_MAX_SD_PER_SYSTEM");
    unsigned32  *reg_SLNCHCTL_value_array = new unsigned32[ MaxSdPerSystem ];
    memset (reg_SLNCHCTL_value_array, 0, sizeof (unsigned32) * MaxSdPerSystem);

    HsioIterator Loop_RX2 (iPins, HsioIterator::hsio_resource_grp_2_rx);  // fmt002, one per RX P/N channel
    while ((resource = Loop_RX2.Next ()) != NO_MORE_RESOURCES) {
        int hsio_normal_channel_index = Loop_RX2.GetInstance ();
        int hsio_normal_sd_index = hsio_normal_channel_index / HSIO_NUM_RESOURCES_PER_SD;
        int hsio_normal_rx_channel_index_on_sd = ((hsio_normal_channel_index & ~0x3) % HSIO_NUM_RESOURCES_PER_SD) / HSIO_NUM_RESOURCES_PER_LANE;
        int reg_SLNCHCTL_value = (0x3 << ((hsio_normal_rx_channel_index_on_sd * 2) + EVr_SERDES_SLNCHCTL_CHNL_SELECT_OFFSET + 16));
        reg_SLNCHCTL_value_array[hsio_normal_sd_index] |= reg_SLNCHCTL_value;
    } // while ((resource = Loop_RX2.Next ()) != NO_MORE_RESOURCES)

    HsioIterator Loop_RX16 (iPins, HsioIterator::hsio_resource_grp_16_rx);  // fmt016, one write per HSIO Lapis
    while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES) {
        // poll for SD not busy before for launch
        if (HsioUtilities::pollHsioForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startRxAcqSequence - SD is busy #1");
            EV_String errorStr;
            errorStr.sprintf ("Failed to start RX sequence: %s. SDRam is busy for channel %d.", sequenceName, resource);
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        } // if (HsioUtilities::pollHsioForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0))

        // enable the RX channels which are active for current SD (based on active site)
        int hsio_normal_channel_index = Loop_RX16.GetInstance ();
        int hsio_normal_sd_index = hsio_normal_channel_index / HSIO_NUM_RESOURCES_PER_SD;
        evReg.Write (SLNCHCTL, resource, reg_SLNCHCTL_value_array[hsio_normal_sd_index]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startRxAcqSequence - Write (  SLNCHCTL, %5d, 0x%08x)", resource, reg_SLNCHCTL_value_array[hsio_normal_sd_index]);

        if (primeSdram == true) {
            // prime the SD SDRAM fifo (not needed but safe for bram use model)
            evReg.Write (SSDRCSR, resource, EVr_SERDES_SDRAM_PRIME);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startRxAcqSequence - Write (   SSDRCSR, %5d, 0x%08x)", resource, EVr_SERDES_SDRAM_PRIME);
        }

        // poll for SD not busy before for launch
        if (HsioUtilities::pollHsioForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG0(EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startRxAcqSequence - SD is busy #2");
            EV_String errorStr;
            errorStr.sprintf ("Failed to start RX sequence: %s. SDRam is busy for channel %d.", sequenceName, resource);
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        } // if (HsioUtilities::pollHsioForState (BPEST, resource, EVr_BIBB_SD_BUSY, 0))

        // If not triggered start, do the CPU start
        if (triggered == false) {
            // start these pins NOW
            evReg.Write (SLNCHCTL, resource, EVr_SERDES_SLNCHCTL_RX_LAUNCH_CPU);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startRxAcqSequence - Write (  SLNCHCTL, %5d, 0x%08x)", resource, EVr_SERDES_SLNCHCTL_RX_LAUNCH_CPU);
        } // if (triggered == false)
        else {
            // start these pins on next triggered event
            evReg.Write (SLNCHCTL, resource, EVr_SERDES_SLNCHCTL_RX_LAUNCH_TRIGGER);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::startRxAcqSequence - Write (  SLNCHCTL, %5d, 0x%08x)", resource, EVr_SERDES_SLNCHCTL_RX_LAUNCH_TRIGGER);
        } // else part of if (triggered == false)
    } // while ((resource = Loop_RX16.Next ()) != NO_MORE_RESOURCES)

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::startRxAcqSequence (iPins ...) = %d", status);

    delete []reg_SLNCHCTL_value_array;

    return (status);
} // HsioUtilities::startRxAcqSequence ()

// ---------------------------------------------------------------------------
// Stop the sequencer for given pins (both TX and RX pins allowed)
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO pins for which to stop the sequencer
// ---------------------------------------------------------------------------
bool HsioUtilities::stopSequences (const utl_IPinML &iPins, const char *sequenceName)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::stopSequences (iPins = %d)", iPins.GetPgid ());
    bool status = true;
    int resource = NO_MORE_RESOURCES;

    // Note: Need to have separate loops for TX and RX, since the pins passed could only be TX (or RX pins)
    //       and so we should only stop the TX (or RX sequencer) and poll.
    HsioIterator Loop_16_tx (iPins, HsioIterator::hsio_resource_grp_16_tx);  // fmt016, one write per HSIO Lapis
    while ((resource = Loop_16_tx.Next ()) != NO_MORE_RESOURCES) {
        // stop these pins NOW
        evReg.Write (SLNCHCTL, resource, EVr_SERDES_SLNCHCTL_TX_HALT_CPU);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::stopSequences - Write (  SLNCHCTL, %5d, 0x%08x)", resource, EVr_SERDES_SLNCHCTL_TX_HALT_CPU);
    } // while ((resource = Loop_16_tx.Next ()) != NO_MORE_RESOURCES)
    HsioIterator Loop_16_rx (iPins, HsioIterator::hsio_resource_grp_16_rx);  // fmt016, one write per HSIO Lapis
    while ((resource = Loop_16_rx.Next ()) != NO_MORE_RESOURCES) {
        // stop these pins NOW
        evReg.Write (SLNCHCTL, resource, EVr_SERDES_SLNCHCTL_RX_HALT_CPU);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::stopSequences - Write (  SLNCHCTL, %5d, 0x%08x)", resource, EVr_SERDES_SLNCHCTL_RX_HALT_CPU);
    } // while ((resource = Loop_16_rx.Next ()) != NO_MORE_RESOURCES)
    // Now poll the SDONEST for TX channels
    HsioIterator Loop_16_tx_2 (iPins, HsioIterator::hsio_resource_grp_16_tx);  // fmt016, one write per HSIO Lapis
    while ((resource = Loop_16_tx_2.Next ()) != NO_MORE_RESOURCES) {
        if (HsioUtilities::pollHsioForState (SDONEST, resource, EVr_SDONEST_SD_TX_DONE, EVr_SDONEST_SD_TX_DONE)) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::stopSequences - TX pin(s) failed to halt");
            EV_String errorStr;
            errorStr.sprintf ("Failed to stop the sequence: %s. Resource %d failed to halt.", sequenceName, resource);
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        } // if (HsioUtilities::pollHsioForState (SDONEST, resource, EVr_SDONEST_SD_TX_DONE, EVr_SDONEST_SD_TX_DONE))
    } // while ((resource = Loop_16_tx_2.Next ()) != NO_MORE_RESOURCES)
    // Now poll the SDONEST for RX channels
    HsioIterator Loop_16_rx_2 (iPins, HsioIterator::hsio_resource_grp_16_rx);  // fmt016, one write per HSIO Lapis
    while ((resource = Loop_16_rx_2.Next ()) != NO_MORE_RESOURCES) {
        if (HsioUtilities::pollHsioForState (SDONEST, resource, EVr_SDONEST_SD_RX_DONE, EVr_SDONEST_SD_RX_DONE)) {
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::stopSequences - RX pin(s) failed to halt");
            EV_String errorStr;
            errorStr.sprintf ("Failed to stop the sequence: %s. Resource %d failed to halt.", sequenceName, resource);
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        } // if (HsioUtilities::pollHsioForState (SDONEST, resource, EVr_SDONEST_SD_RX_DONE, EVr_SDONEST_SD_RX_DONE))
    } // while ((resource = Loop_16_rx_2.Next ()) != NO_MORE_RESOURCES)

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::stopSequences (...) = %d", status);
    return (status);
} // HsioUtilities::stopSequences ()

void HsioUtilities::setSyncKeyAndMask (const int &resource, int SyncKeyRegValue, int SyncMaskRegValue)
{
    evReg.Write (SSYNCKEY, resource, SyncKeyRegValue);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "evR_hsio_syncword_driver - Write (SSYNCKEY, %d, 0x%08x)", resource, SyncKeyRegValue);
    evReg.Write (SSYNCMSK, resource, SyncMaskRegValue);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "evR_hsio_syncword_driver - Write (SSYNCMSK, %d, 0x%08x)", resource, SyncMaskRegValue);
}

// ---------------------------------------------------------------------------
// Set the match key data and mask.
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO receive pins to set the match key
//            numKeys       is number of match keys defined
//            KeyDataLower  is array of lower 20-bits of match keys
//            KeyDataUpper  is array of upper 20-bits of match keys
//            KeyMaskLower  is array of lower 20-bits of match keys mask
//            KeyMaskUpper  is array of upper 20-bits of match keys mask
// ---------------------------------------------------------------------------
void HsioUtilities::setMatchKeyData (const utl_IPinML &iPins, int numKeys, const unsigned32 *KeyDataLower, const unsigned32 *KeyDataUpper, const unsigned32 *KeyMaskLower, const unsigned32 *KeyMaskUpper)
{
    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setMatchKeyData (iPins = %d, numKeys = %d, KeyDataLower = 0x%08x, KeyDataUpper = 0x%08x, KeyMaskLower = 0x%08x, KeyMaskUpper = 0x%08x)", iPins.GetPgid (), numKeys, KeyDataLower, KeyDataUpper, KeyMaskLower, KeyMaskUpper);
    if ((numKeys < 1) || (numKeys > 4)) return;

    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_RX4 (iPins, HsioIterator::hsio_resource_grp_4_rx);  // fmt004, one write per rx resource
    while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES) {
        if (TR_DEBUG (EV_HSIO_DEBUG, BIT_28, FALSE)) {
            // set the match found control mode, to Stores status of first 32 match segments (special debug mode)
            evReg.Write (SMCHFNDCTL, resource, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE | EVr_SMCHFNDCTL_SD_MCH_FND_MODE);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write (SMCHFNDCTL, %5d, 0x%08x)", resource, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE | EVr_SMCHFNDCTL_SD_MCH_FND_MODE);
        }
        else {
            // set the match found control mode, to Stores status of first 32 match segments that fail to find the match (default mode)
            evReg.Write (SMCHFNDCTL, resource, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE);
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write (SMCHFNDCTL, %5d, 0x%08x)", resource, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE);
        }
        // set the match key 0 data
        evReg.Write (SMCHKEY0A, resource, KeyDataLower[0]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY0A, %5d, 0x%08x)", resource, KeyDataLower[0]);
        evReg.Write (SMCHKEY0B, resource, KeyDataUpper[0]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY0B, %5d, 0x%08x)", resource, KeyDataUpper[0]);
        evReg.Write (SMCHMSK0A, resource, KeyMaskLower[0]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK0A, %5d, 0x%08x)", resource, KeyMaskLower[0]);
        evReg.Write (SMCHMSK0B, resource, KeyMaskUpper[0]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK0B, %5d, 0x%08x)", resource, KeyMaskUpper[0]);
        if (numKeys == 1) continue;
        // set the match key 1 data
        evReg.Write (SMCHKEY1A, resource, KeyDataLower[1]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY1A, %5d, 0x%08x)", resource, KeyDataLower[1]);
        evReg.Write (SMCHKEY1B, resource, KeyDataUpper[1]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY1B, %5d, 0x%08x)", resource, KeyDataUpper[1]);
        evReg.Write (SMCHMSK1A, resource, KeyMaskLower[1]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK1A, %5d, 0x%08x)", resource, KeyMaskLower[1]);
        evReg.Write (SMCHMSK1B, resource, KeyMaskUpper[1]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK1B, %5d, 0x%08x)", resource, KeyMaskUpper[1]);
        if (numKeys == 2) continue;
        // set the match key 2 data
        evReg.Write (SMCHKEY2A, resource, KeyDataLower[2]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY2A, %5d, 0x%08x)", resource, KeyDataLower[2]);
        evReg.Write (SMCHKEY2B, resource, KeyDataUpper[2]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY2B, %5d, 0x%08x)", resource, KeyDataUpper[2]);
        evReg.Write (SMCHMSK2A, resource, KeyMaskLower[2]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK2A, %5d, 0x%08x)", resource, KeyMaskLower[2]);
        evReg.Write (SMCHMSK2B, resource, KeyMaskUpper[2]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK2B, %5d, 0x%08x)", resource, KeyMaskUpper[2]);
        if (numKeys == 3) continue;
        // set the match key 3 data
        evReg.Write (SMCHKEY3A, resource, KeyDataLower[3]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY3A, %5d, 0x%08x)", resource, KeyDataLower[3]);
        evReg.Write (SMCHKEY3B, resource, KeyDataUpper[3]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY3B, %5d, 0x%08x)", resource, KeyDataUpper[3]);
        evReg.Write (SMCHMSK3A, resource, KeyMaskLower[3]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK3A, %5d, 0x%08x)", resource, KeyMaskLower[3]);
        evReg.Write (SMCHMSK3B, resource, KeyMaskUpper[3]);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK3B, %5d, 0x%08x)", resource, KeyMaskUpper[3]);
    } // while ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setMatchKeyData (iPins ...)");
} // HsioUtilities::setMatchKeyData ()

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
void HsioUtilities::setMatchKeyData (const int &resource, int numKeys, const unsigned32 *KeyDataLower, const unsigned32 *KeyDataUpper, const unsigned32 *KeyMaskLower, const unsigned32 *KeyMaskUpper)
{
    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setMatchKeyData (resource = %d, numKeys = %d, KeyDataLower = 0x%08x, KeyDataUpper = 0x%08x, KeyMaskLower = 0x%08x, KeyMaskUpper = 0x%08x)", resource, numKeys, KeyDataLower, KeyDataUpper, KeyMaskLower, KeyMaskUpper);
    if ((numKeys < 1) || (numKeys > 4))
        return;

    if (TR_DEBUG (EV_HSIO_DEBUG, BIT_28, FALSE)) {
        // set the match found control mode, to Stores status of first 32 match segments (special debug mode)
        evReg.Write(SMCHFNDCTL, resource, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE | EVr_SMCHFNDCTL_SD_MCH_FND_MODE);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write (SMCHFNDCTL, %5d, 0x%08x)", resource, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE | EVr_SMCHFNDCTL_SD_MCH_FND_MODE);
    } else {
        // set the match found control mode, to Stores status of first 32 match segments that fail to find the match (default mode)
        evReg.Write(SMCHFNDCTL, resource, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write (SMCHFNDCTL, %5d, 0x%08x)", resource, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE);
    }
    // set the match key 0 data
    evReg.Write(SMCHKEY0A, resource, KeyDataLower[0]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY0A, %5d, 0x%08x)", resource, KeyDataLower[0]);
    evReg.Write(SMCHKEY0B, resource, KeyDataUpper[0]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY0B, %5d, 0x%08x)", resource, KeyDataUpper[0]);
    evReg.Write(SMCHMSK0A, resource, KeyMaskLower[0]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK0A, %5d, 0x%08x)", resource, KeyMaskLower[0]);
    evReg.Write(SMCHMSK0B, resource, KeyMaskUpper[0]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK0B, %5d, 0x%08x)", resource, KeyMaskUpper[0]);
    if (numKeys == 1)
        return;
    // set the match key 1 data
    evReg.Write(SMCHKEY1A, resource, KeyDataLower[1]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY1A, %5d, 0x%08x)", resource, KeyDataLower[1]);
    evReg.Write(SMCHKEY1B, resource, KeyDataUpper[1]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY1B, %5d, 0x%08x)", resource, KeyDataUpper[1]);
    evReg.Write(SMCHMSK1A, resource, KeyMaskLower[1]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK1A, %5d, 0x%08x)", resource, KeyMaskLower[1]);
    evReg.Write(SMCHMSK1B, resource, KeyMaskUpper[1]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK1B, %5d, 0x%08x)", resource, KeyMaskUpper[1]);
    if (numKeys == 2)
        return;
    // set the match key 2 data
    evReg.Write(SMCHKEY2A, resource, KeyDataLower[2]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY2A, %5d, 0x%08x)", resource, KeyDataLower[2]);
    evReg.Write(SMCHKEY2B, resource, KeyDataUpper[2]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY2B, %5d, 0x%08x)", resource, KeyDataUpper[2]);
    evReg.Write(SMCHMSK2A, resource, KeyMaskLower[2]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK2A, %5d, 0x%08x)", resource, KeyMaskLower[2]);
    evReg.Write(SMCHMSK2B, resource, KeyMaskUpper[2]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK2B, %5d, 0x%08x)", resource, KeyMaskUpper[2]);
    if (numKeys == 3)
        return;
    // set the match key 3 data
    evReg.Write(SMCHKEY3A, resource, KeyDataLower[3]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY3A, %5d, 0x%08x)", resource, KeyDataLower[3]);
    evReg.Write(SMCHKEY3B, resource, KeyDataUpper[3]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHKEY3B, %5d, 0x%08x)", resource, KeyDataUpper[3]);
    evReg.Write(SMCHMSK3A, resource, KeyMaskLower[3]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK3A, %5d, 0x%08x)", resource, KeyMaskLower[3]);
    evReg.Write(SMCHMSK3B, resource, KeyMaskUpper[3]);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::setMatchKeyData - Write ( SMCHMSK3B, %5d, 0x%08x)", resource, KeyMaskUpper[3]);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::setMatchKeyData (resource ...)");
} // HsioUtilities::setMatchKeyData ()

// ---------------------------------------------------------------------------
// returns whether given RX pins are ready for launch
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO receive pins to check ready for launch status
// ---------------------------------------------------------------------------
bool HsioUtilities::getRxLaunchStatus (const utl_IPinML &iPins)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::getRxLaunchStatus (iPins = %d)", iPins.GetPgid ());
    bool ready = true;  // defaults to true (ready)
    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_RX4 (iPins, HsioIterator::hsio_resource_grp_4_rx);  // fmt004, one read/write per rx resource
    while ((ready == true) && ((resource = Loop_RX4.Next ()) != NO_MORE_RESOURCES)) {
        int hwLaunchStatus = evReg.Read(SRXLNCHST, resource);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getRxLaunchStatus -    Read ( SRXLNCHST,  %5d, 0x%08x)", resource, hwLaunchStatus);
        ready &= (EVr_SERDES_RX_READY_FOR_LAUNCH & hwLaunchStatus);
    } // while ((ready == true) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::getRxLaunchStatus (...) = %d", ready);
    return (ready);
} // HsioUtilities::getRxLaunchStatus ()

// ---------------------------------------------------------------------------
// returns whether given TX pins are ready for launch
// ---------------------------------------------------------------------------
// Input :    iPins         contains HSIO transmit pins to check ready for launch status
// ---------------------------------------------------------------------------
bool HsioUtilities::getTxLaunchStatus (const utl_IPinML &iPins)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::getTxLaunchStatus (iPins = %d)", iPins.GetPgid ());
    bool ready = true;  // defaults to true (ready)

    int resource = NO_MORE_RESOURCES;
    HsioIterator Loop_TX16 (iPins, HsioIterator::hsio_resource_grp_16_tx);  // fmt016, one write per TX SD resource
    while ((ready == true) && ((resource = Loop_TX16.Next ()) != NO_MORE_RESOURCES)) {
        int hwLaunchStatus = evReg.Read(STXLNCHST, resource);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getTxLaunchStatus -    Read ( STXLNCHST,  %5d, 0x%08x)", resource, hwLaunchStatus);
        ready &= (EVr_SERDES_TX_READY_FOR_LAUNCH & hwLaunchStatus);
    } // while ((ready == true) && ...)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::getTxLaunchStatus (...) = %d", ready);
    return (ready);
} // HsioUtilities::getTxLaunchStatus ()

// ---------------------------------------------------------------------------
// get the capture error code for a HSIO Rx resource
// ---------------------------------------------------------------------------
// Input :    resource       is HSIO tester resource to get the error code
//            normResource   is the normalized HSIO tester channel
// ---------------------------------------------------------------------------
enum SERDES_SEGMGR_STATE_ENUM {
    SERDES_SEGMGR_STATE_IDLE,
    SERDES_SEGMGR_STATE_UKA,
    SERDES_SEGMGR_STATE_PIPE_M3,
    SERDES_SEGMGR_STATE_PIPE_M2,
    SERDES_SEGMGR_STATE_PIPE_M1,
    SERDES_SEGMGR_STATE_RUN,
    SERDES_SEGMGR_STATE_HKA,
    SERDES_SEGMGR_STATE_INFINITE_RPT
};
int HsioUtilities::getRxHardwareStatusCode (const int &resource, const int &normResource)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::getRxHardwareStatusCode (resource = %d, normResource = %d)", resource, normResource);
    int faultCount = 0;
    int status = SERDES_STATUS_IDLE;

    // No read back of the hardware if we are in simulation
    if (UTL_PROPERTY_MANAGER::GetSimulation ()) {
        return (status);
    } // if (UTL_PROPERTY_MANAGER::GetSimulation ())

    // Has the Lodi failed in any way?
    int lodi_any_fault = evReg.Read(BFAULT, resource);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getRxHardwareStatusCode -  Read ( BFAULT,     %5d, 0x%08x)", resource, lodi_any_fault);
    if ((lodi_any_fault & EVr_BFAULT_ANY_FAULT) != 0) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... Over-voltage or Power fault detected");
        return (SERDES_STATUS_ALARM);
    }

    // any error from timing driver?
    int hsio_timing_error = 0;
    HsioTiming *hsioTimingPtr = HsioTiming::getInstance ();
    if (hsioTimingPtr != NULL) {
        hsio_timing_error = hsioTimingPtr -> GetFirstError (resource);
    } // if (hsioTimingPtr != NULL)
    if (hsio_timing_error != 0) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... Period Lock error");
        return (SERDES_STATUS_PERIOD_LOCK);
    } // if (hsio_timing_error != 0)

    // get the signal detected and tracked status
    // Note:  The Rx channels are positioned in bits 4 - 7 of the sigdetmsk and scrlockmsk registers.
    int rxChannelOnBrd = ((normResource) & 0x1C) >> 2; // 0 - 7
    int rxChannelOnSd = ((normResource) & 0xC) >> 2; // 0 - 3
    int writeValue = 0x8000 | (0x1FF & ~(0x10 << (rxChannelOnBrd & 0x03)));
    evReg.Write (SIGDETMSK, resource, writeValue);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getRxHardwareStatusCode - Write ( SIGDETMSK,  %5d, 0x%08x)", resource, writeValue);
    evReg.Write (CDRLOCKMSK, resource, writeValue);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getRxHardwareStatusCode - Write ( CDRLOCKMSK, %5d, 0x%08x)", resource, writeValue);
    int error_status = evReg.Read (SERRORST, resource);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getRxHardwareStatusCode -  Read ( SERRORST,   %5d, 0x%08x)", resource, error_status);

    int hwLaunchState = evReg.Read(SRXLNCHST, resource);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getRxHardwareStatusCode -  Read ( SRXLNCHST,  %5d, 0x%08x)", resource, hwLaunchState);
    int32 hwLaunchControl = evReg.Read(SLNCHCTL, resource);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getRxHardwareStatusCode -  Read ( SLNCHCTL,   %5d, 0x%08x)", resource, hwLaunchControl);

    if ( (TR_DEBUG (EV_HSIO_DEBUG, BIT_28, FALSE)) && (!(resource & 0x01)) ){
        // Special Debug Mode used and even numbered resources (HSIOP)
//    if ( (error_status & (EVr_SERRORST_SD_SYNC_TIMEOUT0  << rxChannelOnSd)) ||
//         (error_status & (EVr_SERRORST_SD_MATCH_TIMEOUT0 << rxChannelOnSd)) ||
//         (error_status & (EVr_SERRORST_SD_FAIL_STATUS0   << rxChannelOnSd)) ) {

        printf ("*** RX - readback for resource %d (normalized %d, chan on board %d) ***\n", resource, normResource, rxChannelOnBrd);
        printf ("    Write value for SIGDETMSK and CDRLOCLMSK registers = 0x%08x\n", writeValue);
        printf ("    Error status register        (SERRORST) = 0x%08x\n", error_status);
        printf ("    Launch state register       (SRXLNCHST) = 0x%08x\n", hwLaunchState);
        printf ("    Launch control register      (SLNCHCTL) = 0x%08x\n", hwLaunchControl);

        int trigCtl = evReg.Read(STRIGCTRL, resource);
        printf ("    Trigger control register    (STRIGCTRL) = 0x%08x\n", trigCtl);
        int bPest = evReg.Read(BPEST, resource);
        printf ("    General busy status register    (BPEST) = 0x%08x\n", bPest);
        int eyeMaskCtl = evReg.Read(SEMCTL, resource);
        printf ("    Eye Measure control register   (SEMCLT) = 0x%08x\n", eyeMaskCtl);
        int rxDoneStatus = evReg.Read(SDONEST, resource);
        printf ("    SD Done status register       (SDONEST) = 0x%08x\n", rxDoneStatus);
        int rxCpuCsr = evReg.Read(SCPUCSR, resource);
        printf ("    SD CPU CSR register           (SCPUCSR) = 0x%08x\n", rxCpuCsr);
        int sdramStatus = evReg.Read(SSDRCSR, resource);
        printf ("    SDRAM control status register (SSDRCSR) = 0x%08x\n", sdramStatus);
        int chCtl = evReg.Read(BCHCTL, resource);
        printf ("    BI Channel Control register    (BCHCTL) = 0x%08x\n", chCtl);
        int chSel = evReg.Read(BCHSEL, resource);
        printf ("    BI Channel Control register    (BCHSEL) = 0x%08x\n", chSel);
        int dutRlyCtrl = evReg.Read(BDUTRLYCTL, resource);
        printf ("    DUT Relay control register (BDUTRLYCTL) = 0x%08x\n", dutRlyCtrl);
        int prbsSeedValue = evReg.Read(SRXPRBSSD, resource);
        printf ("    prbsSeedValue register      (SRXPRBSSD) = 0x%08x\n", prbsSeedValue);
        int syncKey = evReg.Read(SSYNCKEY, resource);
        printf ("    syncKey register             (SSYNCKEY) = 0x%08x\n", syncKey);
        int syncMask = evReg.Read(SSYNCMSK, resource);
        printf ("    syncMask register            (SSYNCMSK) = 0x%08x\n", syncMask);
        int syncFound = evReg.Read(SSYNCFND, resource);
        printf ("    ssyncfnd register            (SSYNCFND) = 0x%08x\n", syncFound);
        if (syncFound & 0x01) {
            int syncOffset = (syncFound >> 1) & 0x0F;
            int syncLoc = (syncFound >> 5) & 0x7FFFFFF;
            printf ("      Sync Found at %d, Offset %d\n", syncLoc, syncOffset);
        }
        int mchFound = evReg.Read(SMCHFNDCTL, resource);
        printf ("    match found register       (SMCHFNDCTL) = 0x%08x\n", mchFound);
        int num_matches = (mchFound & EVr_SMCHFNDCTL_SD_MCH_FND_CNT) >> 8;
        printf ("    Matches Found = %d\n", num_matches);
        if (num_matches > 0) {
            evReg.Write(SMCHFNDCTL, resource, EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE); // start reading from index 0
            for (int i = 0; i < num_matches; i++) {
                int mchFoundData0_reg = evReg.Read(SMCHFNDD0, resource);
                int mchFoundData1_reg = evReg.Read(SMCHFNDD1, resource);
                int mchFoundData2_reg = evReg.Read(SMCHFNDD2, resource);
                int matchKeyUpper = (mchFoundData2_reg << 1) & 0xFFFFE; // Upper 19
                    matchKeyUpper |= (mchFoundData1_reg >> 31) & 0x01;
                int matchKeyLower = (mchFoundData1_reg >> 11) & 0xFFFFF;
                printf ("      %d: reg2 -> 0x%08x, reg1 -> 0x%08x, reg0 -> 0x%08x\n",
                            i+1, mchFoundData2_reg, mchFoundData1_reg, mchFoundData0_reg);
                printf ("          Segment Order address:  %d, found at symbol %d\n", (mchFoundData1_reg >> 1) & 0x3FF, mchFoundData0_reg);
                printf ("             Match Key -> 0x%05x 0x%05x\n", matchKeyUpper, matchKeyLower);
            }
        }
        int acqCount = evReg.Read (SACQCNT, resource);
        printf ("    Acquired Count                (SACQCNT) = %d\n", acqCount);
        int cmpCount = evReg.Read (SCMPCNT, resource);
        printf ("    Compare Count (Sdram only)    (SCMPCNT) = %d\n", cmpCount);
        int failCount = evReg.Read (SFLCOUNT, resource);
        printf ("    Compare Fail Count            (SCMPCNT) = %d\n", failCount);
        int dp_cntl = evReg.Read(SRXDPCTL, resource);
        printf ("    Data Flow register           (SRXDPCTL) = 0x%08x\n", dp_cntl);
#if 0
        printf ("    Dump of the Segment Order RAM for the first 30 locations for resource '%d':\n", resource);
        for (int i = 0; i < 30; i++) {
            evReg.Write (SRXSOIX, resource, i);
            printf ("      %d:  Segment Order = 0x%08x\n", i, evReg.Read(SRXSODA, resource));
        }
        printf ("    Dump of the Segment Definition RAM for the first 30 locations for resource '%d':\n", resource);
        for (int i = 0; i < 30; i++) {
            evReg.Write (SRXSLIX, resource, i);
            evReg.Write (SRXSPIX, resource, i);
            evReg.Write (SRXSAIX, resource, i);
            printf ("      %d:  Segment Length = 0x%08x, Segment Pointer = 0x%08x, Segment Attributes = 0x%08x\n", i, evReg.Read(SRXSLDA, resource), evReg.Read(SRXSPDA, resource), evReg.Read(SRXSADA, resource));
        }
#endif
#if 0
        int dlogCtrl = evReg.Read(SDLOGCTL, resource);
        printf ("    dLog Control register        (SDLOGCTL) = 0x%08x\n", dlogCtrl);
        int dlogInd = evReg.Read(SDLOGIX, resource);
        printf ("    dLog Ind register             (SDLOGIX) = 0x%08x\n", dlogInd);
        printf ("    ================  SA_DLOG =================\n");
        printf ("    =              0           1           2           3           4\n");
        evReg.Write (SDLOGIX, resource, 0);
        for (int i = 0; i < 64; i++) {
            int dlog0 = evReg.Read (SDLOGDA0, resource);
            int dlog1 = evReg.Read (SDLOGDA1, resource);
            int dlog2 = evReg.Read (SDLOGDA2, resource);
            int dlog3 = evReg.Read (SDLOGDA3, resource);
            int dlog4 = evReg.Read (SDLOGDA4, resource);
            //            printf ("    =  [%2d] : 0x%08x, 0x%08x, 0x%08x, 0x%08x, 0x%08x\n", i, dlog0, dlog1, dlog2, dlog3, dlog4);
            int sym1          = dlog0 & 0x3FF;
            int sym2          = (dlog0 >> 10) & 0x3FF;
            int sym3          = (dlog0 >> 20) & 0x3FF;
            int sym4          = ( ((dlog0 >> 30) & 0x03) | ((dlog1 & 0xFF) << 2) );
            int expSym1       = (dlog1 >> 8)  & 0x03FF;
            int expSym2       = (dlog1 >> 18) & 0x03FF;
            int expDataHi     = ( ((dlog1 >> 28) & 0xF) | ((dlog2 & 0xFFFF) << 4) );
            int expSym3       = expDataHi & 0x3FF;
            int expSym4       = (expDataHi >> 10) & 0x3FF;
            int rptCount      = ((dlog2 >> 16) & 0x0FFFF);
            int segOrdAddr    = dlog3 & 0x3FF;
            int segSymCnt     = dlog4;
            printf ("    (0) 0x%04x, (1) 0x%04x, (2) 0x%04x, (3) 0x%04x [ Expect: (0) 0x%04x, (1) 0x%04x, (2) 0x%04x, (3) 0x%04x ] -- @ symbol = %d, segment Addr = %d, repeat %d.\n",
                    sym1, sym2, sym3, sym4, expSym1, expSym2, expSym3, expSym4, segSymCnt, segOrdAddr, rptCount);
        }
        printf ("    ===========================================\n");
#endif
#if 0
        printf ("    ======= Rx Disparity Table (10PN10P) ======\n");
        for (int ii = 0; ii < 1024; ii++) {
            evReg.Write(S10PN10PAD, resource, ii);
            int dispValue = evReg.Read(S10PN10PDA, resource);
            if ((ii % 16) == 0) {
                printf ("\n  [0x%04x] = ", ii);
            }
            printf ("  0x%04x", dispValue);
        }
        printf ("\n    ===========================================\n");

#endif
        printf ("\n");
    }

    if ((error_status & EVr_SERRORST_SD_SDRAM_CPU_FAULT)) {
        // write to SDram attempted while it was busy
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... Memory interface error");
        return (SERDES_STATUS_MEMORY_INTERFACE);
    } // if ((error_status & EVr_SERRORST_SD_SDRAM_CPU_FAULT))

    if (error_status & EVr_SERRORST_SD_TRACK_ERROR) {
        // track mode change was too fast for Lapis
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... Tracking error");
        return (SERDES_STATUS_TRACKING);
    } // if ((error_status & EVr_SERRORST_SD_TRACK_ERROR))

    if (!(error_status & EVr_SERRORST_SD_LAPIS_CDRLOCK)) {
        // not tracked
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... CDR error");
        return (SERDES_STATUS_CLOCK_DATA_RECOVERY);
    } // if (!(error_status & EVr_SERRORST_SD_LAPIS_CDRLOCK))

    // For Sync ...
    if (error_status & (EVr_SERRORST_SD_SYNC_TIMEOUT0 << rxChannelOnSd)) {
        // if there is a Sync timeout error
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... Sync Key timeout error");
        return (SERDES_STATUS_SYNC_KEY_TIMEOUT);
    } // if (error_status & (EVr_SERRORST_SD_SYNC_TIMEOUT0 << rxChannelOnSd))

    // For Matching ...
    if (error_status & (EVr_SERRORST_SD_MATCH_TIMEOUT0 << rxChannelOnSd)) {
        // if there is a match timeout error
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... Match Key timeout error");
        return (SERDES_STATUS_MATCH_KEY_TIMEOUT);
    } // if (error_status & (EVr_SERRORST_SD_MATCH_TIMEOUT0 << rxChannelOnSd))

    // For Acquire ...
    if (error_status & (EVr_SERRORST_SD_FAIL_STATUS0 << rxChannelOnSd)) {
        // track mode change was too fast for Lapis
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... Compare Failures occurred");
        return (SERDES_STATUS_COMPARE_FAILURES);
    } // if (error_status & (EVr_SERRORST_SD_FAIL_STATUS0 << rxChannelOnSd))

    if (error_status & (EVr_SERRORST_SD_ACQ_FIFO_UNDERFLOW0 << rxChannelOnSd)) {
        // if there is under flow, acquired symbols before the underflow are valid
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... Acquisition underflow error");
        return (SERDES_STATUS_ACQUISITION_UNDERFLOW);
    } // if (error_status & (EVr_SERRORST_SD_ACQ_FIFO_UNDERFLOW0 << rxChannelOnSd))

    if (error_status & (EVr_SERRORST_SD_CMP_FIFO_OVERFLOW0 << rxChannelOnSd)) {
        // if there is compare over flow
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getRxHardwareStatusCode () ... Compare overflow error");
        return (SERDES_STATUS_COMPARE_OVERFLOW);
    } // if (error_status & (EVr_SERRORST_SD_CMP_FIFO_OVERFLOW0 << rxChannelOnSd))

    // Get the launch status
    hwLaunchState = (hwLaunchState & EVr_SERDES_RX_SEGMGR_STATE) >> 1;
    switch (hwLaunchState) {
    case SERDES_SEGMGR_STATE_IDLE:
        status = SERDES_STATUS_IDLE;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getRxHardwareStatusCode () ... HW Idle");
        break;
    case SERDES_SEGMGR_STATE_UKA:
        status = SERDES_STATUS_USER_KEEP_ALIVE;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getRxHardwareStatusCode () ... HW in User Keep Alive");
        break;
    case SERDES_SEGMGR_STATE_PIPE_M3:
    case SERDES_SEGMGR_STATE_PIPE_M2:
    case SERDES_SEGMGR_STATE_PIPE_M1:
    case SERDES_SEGMGR_STATE_RUN:
        status = SERDES_STATUS_RUNNING;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getRxHardwareStatusCode () ... HW running");
        break;
    case SERDES_SEGMGR_STATE_HKA:
        status = SERDES_STATUS_HOME_KEEP_ALIVE;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getRxHardwareStatusCode () ... HW in Home Keep Alive");
        break;
    case SERDES_SEGMGR_STATE_INFINITE_RPT:
        status = SERDES_STATUS_INFINITE_REPEAT;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getRxHardwareStatusCode () ... HW in Infinite Repeat");
        break;
    default:
        break;
    } // switch (hwLaunchState)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::getRxHardwareStatusCode (...) = %d", status);
    return (status);
} // HsioUtilities::getRxHardwareStatusCode ()

// ---------------------------------------------------------------------------
// get the send error code for a HSIO Tx resource
// ---------------------------------------------------------------------------
// Input :    resource       is HSIO tester resource to get the error code
// ---------------------------------------------------------------------------
int HsioUtilities::getTxHardwareStatusCode (const int& resource)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::getTxHardwareStatusCode (resource = %d)", resource);
    int status = SERDES_STATUS_IDLE;

    // No read back of the hardware if we are in simulation
    if (UTL_PROPERTY_MANAGER::GetSimulation ()) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getTxHardwareStatusCode () ... HW Idle (%d)", (int)SERDES_STATUS_IDLE);
        return (status);
    } // if (UTL_PROPERTY_MANAGER::GetSimulation ())

    // Has the Lodi failed in any way?
    int lodi_any_fault = evReg.Read(BFAULT, resource);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getTxHardwareStatusCode -  Read ( BFAULT,     %5d, 0x%08x)", resource, lodi_any_fault);
    if ((lodi_any_fault & EVr_BFAULT_ANY_FAULT) != 0) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getTxHardwareStatusCode () ... Over-voltage or Power fault detected");
        return (SERDES_STATUS_ALARM);  // An alarm means that nothing ran and all bets are off.
    }

    // any error from timing driver?
    int hsio_timing_error = 0;
    HsioTiming *hsioTimingPtr = HsioTiming::getInstance ();
    if (hsioTimingPtr != NULL) {
        hsio_timing_error = hsioTimingPtr -> GetFirstError (resource);
    } // if (hsioTimingPtr != NULL)
    if (hsio_timing_error != 0) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getTxHardwareStatusCode () ... Period Lock error detected");
        return (SERDES_STATUS_PERIOD_LOCK);
    } // if (hsio_timing_error != 0)

    int error_status = evReg.Read (SERRORST, resource);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getTxHardwareStatusCode -  Read ( SERRORST,   %5d, 0x%08x)", resource, error_status);
    if ((error_status & EVr_SERRORST_SD_SDRAM_CPU_FAULT)) {
        // write to SDram attempted while it was busy
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::getTxHardwareStatusCode () ... Memory interface error");
        return (SERDES_STATUS_MEMORY_INTERFACE);
    } // if ((error_status & EVr_SERRORST_SD_SDRAM_CPU_FAULT))

    // Get the launch status
    int hwLaunchState = evReg.Read(STXLNCHST, resource);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getTxHardwareStatusCode -  Read ( STXLNCHST,  %5d, 0x%08x)", resource, hwLaunchState);
    int32 hwLaunchControl = evReg.Read(SLNCHCTL, resource);
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::getTxHardwareStatusCode -  Read ( SLNCHCTL,  %5d, 0x%08x)", resource, hwLaunchControl);

    if ( (TR_DEBUG (EV_HSIO_DEBUG, BIT_28, FALSE)) && (!(resource & 0x01)) ) {
        // Special Debug Mode used and even numbered resources (HSIOP)

        printf ("*** TX - readback for resource %d ***\n", resource);
        printf ("    Error status register        (SERRORST) = 0x%08x\n", error_status);
        printf ("    Launch state register       (STXLNCHST) = 0x%08x\n", hwLaunchState);
        printf ("    Launch control register      (SLNCHCTL) = 0x%08x\n", hwLaunchControl);

        int trigCtl = evReg.Read(STRIGCTRL, resource);
        printf ("    Trigger control register    (STRIGCTRL) = 0x%08x\n", trigCtl);
        int bPest = evReg.Read(BPEST, resource);
        printf ("    General busy status register    (BPEST) = 0x%08x\n", bPest);
        int eyeMaskCtl = evReg.Read(SEMCTL, resource);
        printf ("    Eye Measure control register   (SEMCLT) = 0x%08x\n", eyeMaskCtl);
        int rxDoneStatus = evReg.Read(SDONEST, resource);
        printf ("    SD Done status register       (SDONEST) = 0x%08x\n", rxDoneStatus);
        int rxCpuCsr = evReg.Read(SCPUCSR, resource);
        printf ("    SD CPU CSR register           (SCPUCSR) = 0x%08x\n", rxCpuCsr);
        int sdramStatus = evReg.Read(SSDRCSR, resource);
        printf ("    SDRAM control status register (SSDRCSR) = 0x%08x\n", sdramStatus);
        int chCtl = evReg.Read(BCHCTL, resource);
        printf ("    BI Channel Control register    (BCHCTL) = 0x%08x\n", chCtl);
        int chSel = evReg.Read(BCHSEL, resource);
        printf ("    BI Channel Control register    (BCHSEL) = 0x%08x\n", chSel);
        int dutRlyCtrl = evReg.Read(BDUTRLYCTL, resource);
        printf ("    DUT Relay control register (BDUTRLYCTL) = 0x%08x\n", dutRlyCtrl);
        int prbsSeedValue = evReg.Read(STXPRBSSD, resource);
        printf ("    prbsSeedValue register     (STXPRBSSD)  = 0x%08x\n", prbsSeedValue);
        int dp_cntl = evReg.Read(STXDPCTL, resource);
        printf ("    Data Flow register           (STXDPCTL) = 0x%08x\n", dp_cntl);
#if 0
        printf ("    Dump of the Segment Order RAM for the first 30 locations for resource '%d':\n", resource);
        for (int i = 0; i < 30; i++) {
            evReg.Write (STXSOIX, resource, i);
            printf ("      %d:  Segment Order = 0x%08x\n", i, evReg.Read(STXSODA, resource));
        }
        printf ("    Dump of the Segment Definition RAM for the first 30 locations for resource '%d':\n", resource);
        for (int i = 0; i < 30; i++) {
            evReg.Write (STXSLIX, resource, i);
            evReg.Write (STXSPIX, resource, i);
            evReg.Write (STXSAIX, resource, i);
            printf ("      %d:  Segment Length = 0x%08x, Segment Pointer = 0x%08x, Segment Attributes = 0x%08x\n", i, evReg.Read(STXSLDA, resource), evReg.Read(STXSPDA, resource), evReg.Read(STXSADA, resource));
        }
        printf ("    Dump of Data src table:\n");
        int dataSrcValue;
        evReg.Write (STXDSRCIX, resource, 0);                // Index (within the data source ram memory)
        for (int ii = 0; ii < 16; ii++) {
            dataSrcValue = evReg.Read(STXDSRCDA, resource);
            printf ("      %d:  Data Source = 0x%08x\n", ii, dataSrcValue);
        }
#endif
#if 0
        int plogCtrl = evReg.Read(SPLOGCTL, resource);
        printf ("    pLog Control register      (SPLOGCTL)   = 0x%08x\n", plogCtrl);
        int plogInd = evReg.Read(SPLOGIX, resource);
        printf ("    pLog Ind register          (SPLOGIX)    = 0x%08x\n", plogInd);
        printf ("    ================  SA_PLOG =================\n");
    //        printf ("    =              0           1           2\n");
        evReg.Write (SPLOGIX, resource, 0);
        for (int i = 0; i < 64; i++) {
            int dlog0 = evReg.Read (SPLOGDA0, resource);
            int dlog1 = evReg.Read (SPLOGDA1, resource);
            int dlog2 = evReg.Read (SPLOGDA2, resource);
        //            printf ("    =  [%2d] : 0x%08x, 0x%08x, 0x%08x\n", i, dlog0, dlog1, dlog2);
        int sym1 = dlog0 & 0x3FF;
        int sym2 = (dlog0 >> 10) & 0x3FF;
        int sym3 = (dlog0 >> 20) & 0x3FF;
        int sym4 = ( ((dlog0 >> 30) & 0x03) | ((dlog1 & 0xFF) << 2) );
        int segSymCnt = ( ((dlog1 >> 8) & 0x00FFFFFF) | ((dlog2 & 0x3F) << 24) );
        int segOrdAddr = ((dlog2 >> 6) & 0x3FF);
        int rptCount = ((dlog2 >> 16) & 0x0FFFF);
            printf ("    (0) 0x%04x, (1) 0x%04x, (2) 0x%04x, (3) 0x%04x -- symbol count = %d, segment Order Addr = %d, repeat %d.\n",
                    sym1, sym2, sym3, sym4, segSymCnt, segOrdAddr, rptCount);
        }
        printf ("    ===========================================\n");
#endif
#if 0
        printf ("    ======= Tx Disparity Table (10P10PN) ======\n");
        for (int ii = 0; ii < 1024; ii++) {
            evReg.Write(S10P10PNAD, resource, ii);
            int dispValue = evReg.Read(S10P10PNDA, resource);
            if ((ii % 16) == 0) {
                printf ("\n  [0x%04x] = ", ii);
            }
            printf ("  0x%04x", dispValue);
        }
        printf ("\n    ===========================================\n");

#endif
        printf ("\n");
    }

    hwLaunchState = (hwLaunchState & EVr_SERDES_TX_SEGMGR_STATE) >> 1;
    switch (hwLaunchState) {
    case SERDES_SEGMGR_STATE_IDLE:
        status = SERDES_STATUS_IDLE;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getTxHardwareStatusCode () ... HW Idle");
        break;
    case SERDES_SEGMGR_STATE_UKA:
        status = SERDES_STATUS_USER_KEEP_ALIVE;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getTxHardwareStatusCode () ... HW in User Keep Alive");
        break;
    case SERDES_SEGMGR_STATE_PIPE_M3:
    case SERDES_SEGMGR_STATE_PIPE_M2:
    case SERDES_SEGMGR_STATE_PIPE_M1:
    case SERDES_SEGMGR_STATE_RUN:
        status = SERDES_STATUS_RUNNING;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getTxHardwareStatusCode () ... HW running");
        break;
    case SERDES_SEGMGR_STATE_HKA:
        status = SERDES_STATUS_HOME_KEEP_ALIVE;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getTxHardwareStatusCode () ... HW in Home Keep Alive");
        break;
    case SERDES_SEGMGR_STATE_INFINITE_RPT:
        status = SERDES_STATUS_INFINITE_REPEAT;
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::getTxHardwareStatusCode () ... HW in Infinite Repeat");
        break;
    default:
        break;
    } // switch (hwLaunchState)

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::getTxHardwareStatusCode () - status = %d", status);
    return (status);
}// HsioUtilities::getTxHardwareStatus ()

//-------------------------------------------------------------------------------
#define BSCNT    0x14 // Burst cnt
#define BSDRINDH 0x15 // index (25:16)
#define BSDRINDL 0x16 // index (15:0)
#define BSDRDATA 0x17 // SDRam data
#define BCHANID  0x18 // chan select
#define BBCHCTL  0x19 // Channel Enable selection by hardware control register.

// ---------------------------------------------------------------------------
// Burst read the capture waveform data for RX pins' waveform
// ---------------------------------------------------------------------------
// Input :    int           slot number to read
//            channelOnSlot normalized channel on slot
//            addr          is the address of the capture memory
//            size          the amount of data to read
//            rawData       is the pointer to store the data
// ---------------------------------------------------------------------------
void HsioUtilities::hsioBurstRead (int slot, int channelOnSlot, const unsigned int addr, const unsigned int size, unsigned short * raw_data)
{
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_3, 0, "Enter HsioUtilities::hsioBurstRead (slot = %d, channelOnSlot = %d, addr = %ld, size = %ld, raw_data = 0x%08x)", slot, channelOnSlot, addr, size, raw_data);
    StiHsio *hsio = (StiHsio *) GetIDriverPointer (TH_SLOT_HSIO);

    // do the burst read
    hsio -> WriteRegister (slot, BBCHCTL, 0x2); // bit 0 must be set to "0"
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::hsioBurstRead - WriteRegister (slot = %d, reg = %d (  BBCHCTL), data     = 0x%08x)", slot, BBCHCTL, 0x2);
    hsio -> WriteRegister (slot, BCHANID, channelOnSlot); // select the channel
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::hsioBurstRead - WriteRegister (slot = %d, reg = %d (  BCHANID), data     = 0x%08x)", slot, BCHANID, channelOnSlot);
    hsio -> WriteRegister (slot, BSDRINDH, ((addr & 0x3ff0000) >> 16) ); //Set the address of the SDRAM to read back from  (25:16)
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::hsioBurstRead - WriteRegister (slot = %d, reg = %d ( BSDRINDH), data     = 0x%08x)", slot, BSDRINDH, ((addr & 0x3ff0000) >> 16));
    hsio -> WriteRegister (slot, BSDRINDL, addr & 0xffff ); //Set the address of the SDRAM to read back from  (15:0)
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::hsioBurstRead - WriteRegister (slot = %d, reg = %d ( BSDRINDL), data     = 0x%08x)", slot, BSDRINDL, (addr & 0xffff));
    hsio -> WriteRegister (slot, BSCNT , size - 1);
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::hsioBurstRead - WriteRegister (slot = %d, reg = %d (    BSCNT), data     = 0x%08x)", slot, BSCNT, (size - 1));
    hsio -> ReadBurst (slot, BSDRDATA, size, raw_data); // start burst read. It reads 10 bits per element
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::hsioBurstRead - ReadBurst     (slot = %d, reg = %d ( BSDRDATA), raw_data = 0x%08x)", slot, BSDRDATA, raw_data);
    hsio -> WriteRegister (slot, BSCNT , 0);
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::hsioBurstRead - WriteRegister (slot = %d, reg = %d (    BSCNT), data     = 0x%08x)", slot, BSCNT, 0);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Exit  HsioUtilities::hsioBurstRead (...)");
} // HsioUtilities::hsioBurstRead ()

// ---------------------------------------------------------------------------
// Read the capture waveform data for RX pins' waveform
// ---------------------------------------------------------------------------
// Input :    tRes          HSIO resource receive pin to read
//            slot          physical slot number of the instrument
//            chanOnSlot    normalized channel on slot
//            dataSource    type of the memory (BRAM, SDRAM)
//            addr          is the address of the capture memory
//            dataPtr       is the pointer to user data
//            symbolCount   is the number of symbols to read
// ---------------------------------------------------------------------------
bool HsioUtilities::readCaptureWaveform (const int tRes, int slot, int chanOnSlot, HSIO_DATA_SOURCE_TYPE dataSource, const int &addr, unsigned int *dataPtr, const int &symbolCount)
{
    // Plagerized from HsioUtilities::loadRxBramSymbols ()
    TR_DEBUG5 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::readCaptureWaveform (addr = %d (0x%08x), dataPtr = 0x%08x, symbolCount = %d, tChan = %d)",
                    addr, addr, dataPtr, symbolCount, tRes);

    bool status = false;

    int acquired_symbol_count = evReg.Read(SACQCNT, tRes);
    int acqSize = evReg.Read(SACQSZE, tRes);
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::readCaptureWaveform - Read (   SACQCNT, %5d) = 0x%08x, acquired_symbol_count = %d", tRes, acquired_symbol_count, acquired_symbol_count);
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::readCaptureWaveform - Read (   SACQSZE, %5d) = 0x%08x, acquire_symbol_limit = %d", tRes, acqSize, acqSize);
    // check for both SDRAM and BRAM
    if (symbolCount > acquired_symbol_count) {
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_3, 0, "HsioUtilities::readCaptureWaveform() - Error:  The requested number of symbols to be read (%d) is greater than the actual number of symbols captured (%d) on channel: %d", symbolCount, acquired_symbol_count, tRes);
        EV_String errorStr;
        errorStr.sprintf ("  HsioUtilities::readCaptureWaveform() - The requested number of symbols to be read (%d) is greater than the actual number of symbols captured (%d) on channel: %d", symbolCount, acquired_symbol_count, tRes);
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    } // if (symbolCount > acquired_symbol_count)

    const unsigned int HSIO_MAX_BURST_READ_SIZE = 1024;
    // Grab a temporary buffer to read in to.
    unsigned short * rawData = new unsigned short[HSIO_MAX_BURST_READ_SIZE*2];
    int dataIndex = 0;
    unsigned int thisSize, thisAddr;

    if (dataPtr != NULL) {
        status = true;
        thisAddr = addr;
        thisSize = symbolCount;
        if (dataSource == HSIO_DATA_SOURCE_TYPE_SDRAM) {
            // burst read in blocks of symbolCount HSIO_MAX_BURST_READ_SIZE
            while (thisSize > HSIO_MAX_BURST_READ_SIZE) {
                TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "........ HsioUtilities::readCaptureWaveform (slot = %d , channel = %d, address = %d, size = %d)",
                                                    slot, chanOnSlot, thisAddr, thisSize);
                HsioUtilities::hsioBurstRead (slot, chanOnSlot, thisAddr, HSIO_MAX_BURST_READ_SIZE, rawData);
                memcpy (&dataPtr[dataIndex], rawData, sizeof (unsigned short) * HSIO_MAX_BURST_READ_SIZE);
                thisSize -= HSIO_MAX_BURST_READ_SIZE;
                dataIndex += (HSIO_MAX_BURST_READ_SIZE >> 1);
                thisAddr += (HSIO_MAX_BURST_READ_SIZE >> 1);
            } // while (thisSize > HSIO_MAX_BURST_READ_SIZE)
            // do the last burst read
            TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "........ HsioUtilities::readCaptureWaveform (slot = %d , channel = %d, address = %d, size = %d)", slot, chanOnSlot, thisAddr, thisSize);
            if (HsioUtilities::pollHsioForState (BPEST, tRes, EVr_BIBB_ANY_BUSY, 0)) {
                EV_String errorStr;
                errorStr.sprintf ("  HsioUtilities::readCaptureWaveform() - time out waiting for burst read on channel: %d", tRes);
                UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
            // SPR153263: For smaller size reading of capture data using burst read, at times gets incorrect data
            //            Temp. solution is to use CPU reads instead of burst reads
            // HsioUtilities::hsioBurstRead (slot, chanOnSlot, thisAddr, thisSize, rawData);
            // memcpy (&dataPtr[dataIndex], rawData, sizeof (unsigned short) * thisSize);
            HsioUtilities::readSdramMemory (tRes, thisAddr, &dataPtr[dataIndex], (thisSize >> 1));
            dataIndex += thisSize;
        }
        else {          // HSIO_BRAM_DATA_LOCATION
            // Read Bram memory, each read is 2 symbols
            HsioUtilities::readRxBramMemory (tRes, addr, dataPtr, (symbolCount >> 1));
        }
    } // if (dataPtr != NULL)
    delete [] rawData;

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::readCaptureWaveform (...) = %d", (int)status);
    return (status);
} // HsioUtilities::readCaptureWaveform ()

// ---------------------------------------------------------------------------
// Wait for the given Rx pins' sequence to finish.  Return true if finished with no error.
// ---------------------------------------------------------------------------
// Input :    pins         contains HSIO pins to wait for
//            waitSettings  is the settings involved in the wait
//            timeoutResult is the result of the wait to return.  FALSE if capture operation completed with no errors
// ---------------------------------------------------------------------------
bool HsioUtilities::sequenceWaitUntilRxDone (const utl_IPinML &pins, const SequencerWaitStruct &waitSettings, TMResultM &Result)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::sequenceWaitUntilRxDone (pins = %d, ...)", pins.GetPgid ());
    bool status = true;

    // No read back of the hardware if we are in simulation
//    if (UTL_PROPERTY_MANAGER::GetSimulation ()) {
//        return (status);
//    } // if (UTL_PROPERTY_MANAGER::GetSimulation ())

    // Initialize Result to TM_PASS
    SiteIter site_iter = ActiveSites.Begin ();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        SITE _site = site_iter.GetValue ();
        Result[_site] = TM_PASS;
    }

    int lodi_any_fault = 0;
    int resource = NO_MORE_RESOURCES;
    double _timeout = waitSettings.timeout;
    HsioIterator RX2Iter(pins, HsioIterator::hsio_resource_grp_2_rx, UTL::ACTIVE_SITES);
    while ((resource = RX2Iter.Next()) != NO_MORE_RESOURCES) {
        const SITE site = RX2Iter.GetSite();
        int normResource = RX2Iter.GetInstance();
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::sequenceWaitUntilRxDone (site = %d)", (int)site);

        // has play list execution (Sequence) finished?
        bool seqTimeout = HsioUtilities::pollHsioForState (SDONEST,
                                                           resource,
                                                           EVr_SDONEST_SD_RX_DONE,
                                                           EVr_SDONEST_SD_RX_DONE,
                                                           _timeout);
        // Only wait once.
        _timeout = 0;
        if ( seqTimeout ) {
            // Poll to complete timed out
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::sequenceWaitUntilRxDone () ... Timed out waiting for Rx sequence to complete");
            Result[site] = TM_TIMEOUT;
            status = false;
            if (TR_DEBUG (EV_HSIO_DEBUG, BIT_3, FALSE)) {
                // Go get the Hardware Status.
                HsioUtilities::getRxHardwareStatusCode (resource, normResource);
            }
            continue;  // with next resource.
        } // if (pollHsioForState ()

        // Go get the Hardware Status.
        int errCodeStatus = HsioUtilities::getRxHardwareStatusCode (resource, normResource);
        if ( (errCodeStatus != SERDES_STATUS_IDLE) &&
             (errCodeStatus != SERDES_STATUS_RUNNING) &&
             (errCodeStatus != SERDES_STATUS_INFINITE_REPEAT) &&
             (errCodeStatus != SERDES_STATUS_USER_KEEP_ALIVE) &&
             (errCodeStatus != SERDES_STATUS_HOME_KEEP_ALIVE) ) {
            // There was a fault detected.
            Result[site] = TM_FAIL;
            status = false;
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::sequenceWaitUntilRxDone () ... Rx Error Code = %d", (int)errCodeStatus);
            continue;  // with next resource.
        } // if (errCodeStatus != SERDES_STATUS_IDLE)
    } // while ((resource = RX2Iter.Next()) != NO_MORE_RESOURCES)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::sequenceWaitUntilRxDone (...) = %d", (int)status);
    return (status);
} // bool HsioUtilities::sequenceWaitUntilRxDone ()

// ---------------------------------------------------------------------------
// Wait for the given Tx pins' sequence to finish.  Return true if finished with no error.
// ---------------------------------------------------------------------------
// Input :    pins         contains HSIO pins to wait for
//            waitSettings  is the settings involved in the wait
//            timeoutResult is the result of the wait to return.  FALSE if capture operation completed with no errors
// ---------------------------------------------------------------------------
bool HsioUtilities::sequenceWaitUntilTxDone (const utl_IPinML &pins, const SequencerWaitStruct &waitSettings, TMResultM &Result)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::sequenceWaitUntilTxDone (pins = %d, ...)", pins.GetPgid ());
    bool status = true;

    // No read back of the hardware if we are in simulation
//    if (UTL_PROPERTY_MANAGER::GetSimulation ()) {
//        return (status);
//    } // if (UTL_PROPERTY_MANAGER::GetSimulation ())

    // Initialize Result to TM_PASS
    SiteIter site_iter = ActiveSites.Begin ();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        SITE _site = site_iter.GetValue ();
        Result[_site] = TM_PASS;
    }

    int lodi_any_fault = 0;
    int resource = NO_MORE_RESOURCES;
    double _timeout = waitSettings.timeout;
    HsioIterator TX2Iter(pins, HsioIterator::hsio_resource_grp_2_tx, UTL::ACTIVE_SITES);
    while ((resource = TX2Iter.Next()) != NO_MORE_RESOURCES) {
        const SITE site = TX2Iter.GetSite();
        int normResource = TX2Iter.GetInstance();
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::sequenceWaitUntilTxDone (site = %d)", (int)site);

        // has play list execution (Sequence) finished?
        bool seqTimeout = HsioUtilities::pollHsioForState (SDONEST,
                                                           resource,
                                                           EVr_SDONEST_SD_TX_DONE,
                                                           EVr_SDONEST_SD_TX_DONE,
                                                           _timeout);
        // Only wait once.
        _timeout = 0;
        if ( seqTimeout ) {
            // Poll to complete timed out
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::sequenceWaitUntilTxDone () ... Timed out waiting for Tx sequence to complete");
            Result[site] = TM_TIMEOUT;
            status = false;
            if (TR_DEBUG (EV_HSIO_DEBUG, BIT_3, FALSE)) {
                // Go get the Hardware Status.
                HsioUtilities::getTxHardwareStatusCode (resource);
            }
            continue;  // with next resource.
        } // if (pollHsioForState ()

        // Go get the Hardware Status.
        int errCodeStatus = HsioUtilities::getTxHardwareStatusCode (resource);
        if ( (errCodeStatus != SERDES_STATUS_IDLE) &&
             (errCodeStatus != SERDES_STATUS_RUNNING) &&
             (errCodeStatus != SERDES_STATUS_INFINITE_REPEAT) &&
             (errCodeStatus != SERDES_STATUS_USER_KEEP_ALIVE) &&
             (errCodeStatus != SERDES_STATUS_HOME_KEEP_ALIVE) ) {
            // There was a fault detected.
            Result[site] = TM_FAIL;
            status = false;
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::sequenceWaitUntilTxDone () ... Tx Error Code = %d", (int)errCodeStatus);
            continue;  // with next resource.
        } // if (errCodeStatus != SERDES_STATUS_IDLE)
    }
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::sequenceWaitUntilTxDone (...) = %d", (int)status);
    return (status);
} // bool HsioUtilities::sequenceWaitUntilTxDone ()

// ---------------------------------------------------------------------------
// Wait for the given Rx pins' waveform to finish.  Return true if finished with no error.
// ---------------------------------------------------------------------------
// Input :    pins         contains HSIO pins to wait for
//            waitSettings  is the settings involved in the wait
//            timeoutResult is the result of the wait to return.  FALSE if capture operation completed with no errors
// ---------------------------------------------------------------------------
#define MATCH_FOUND_RAM_SIZE 32
bool HsioUtilities::waveformWaitUntilRxDone (const utl_IPinML &pins, const SequencerWaitStruct &waitSettings, TMResultM &Result)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::waveformWaitUntilRxDone (pins = %d, ...)", pins.GetPgid ());
    bool status = true;

    // No read back of the hardware if we are in simulation
//    if (UTL_PROPERTY_MANAGER::GetSimulation ()) {
//        return (status);
//    } // if (UTL_PROPERTY_MANAGER::GetSimulation ())

    int lodi_any_fault = 0;
    int resource = NO_MORE_RESOURCES;
    double _timeout = waitSettings.timeout;
    HsioIterator RX2Iter(pins, HsioIterator::hsio_resource_grp_2_rx, UTL::ACTIVE_SITES);
    while ((resource = RX2Iter.Next()) != NO_MORE_RESOURCES) {
        const SITE site = RX2Iter.GetSite();
        int normResource = RX2Iter.GetInstance();
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilRxDone (site = %d)", (int)site);

        // has play list execution (Sequence) finished?
        bool seqTimeout = HsioUtilities::pollHsioForState (SDONEST,
                                                           resource,
                                                           EVr_SDONEST_SD_RX_DONE,
                                                           EVr_SDONEST_SD_RX_DONE,
                                                           _timeout);
        // Only wait once.
        _timeout = 0;

        // Go get the Hardware Status.
        int errCodeStatus = HsioUtilities::getRxHardwareStatusCode (resource, normResource);
        // Get the current location of the hardware.
        int hwLaunchState = evReg.Read(SRXLNCHST, resource);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Read ( SRXLNCHST, %5d, 0x%08x)", resource, hwLaunchState);
        int currentLocation = (hwLaunchState & EVr_SERDES_RX_CURRENT_SEGORD_ADDR) >> 4;
        if ( seqTimeout ) {
            // Poll to complete timed out
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilRxDone () ... Timed out waiting for Rx sequence to complete");
            // Determine where we are in the play list.  The Timeout may have occurred because of an
            //   infinite repeat.
            // Get the launch status
            if (currentLocation < waitSettings.segAddr) {
                // The timeout occurred before the sequence entry that we are interested in.
                Result[site] = TM_TIMEOUT;
                status = false;
            } // if (currentLocation < waitSettings.segAddr)
            else if (currentLocation == waitSettings.segAddr) {
                // The timeout occurred at the sequence entry.
                if (errCodeStatus == SERDES_STATUS_INFINITE_REPEAT) {
                    // It's because it's an infinite repeat.
                    // HELP, Jeff : Should an infinite repeat be treated as an error?
                    Result[site] = TM_FAIL;
                    status = false;
                } // if (errCodeStatus == SERDES_STATUS_INFINITE_REPEAT)
            } // else if (currentLocation == waitSettings.segAddr)
            // The timeout occurred after the sequence entry.  No error.
            continue;  // with next resource.
        } // if (pollHsioForState ()

        if ( (errCodeStatus != SERDES_STATUS_IDLE) &&
             (errCodeStatus != SERDES_STATUS_RUNNING) &&
             (errCodeStatus != SERDES_STATUS_USER_KEEP_ALIVE) &&
             (errCodeStatus != SERDES_STATUS_HOME_KEEP_ALIVE) ) {
            // There was a fault detected.  Cache the special faults for different reporting.
            if (errCodeStatus == SERDES_STATUS_TRACKING) {
                if (waitSettings.track == true) {
                    Result[site] = TM_FAIL;
                    status = false;
                }
                continue;  // with next resource.
            }
            // Determine if there was a sync Key failure.
            if (errCodeStatus == SERDES_STATUS_SYNC_KEY_TIMEOUT) {
                if (waitSettings.sync == true) {
                    Result[site] = TM_FAIL;
                    status = false;
                }
                continue;  // with next resource.
            }
            // Determine if there was a Match Key failure.
            if (errCodeStatus == SERDES_STATUS_MATCH_KEY_TIMEOUT) {
                if (waitSettings.match == true) {
                    bool matchError = false;
                    int match_found_ctrl_reg = evReg.Read(SMCHFNDCTL, resource);
                    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Read ( SMCHFNDCTL, %5d, 0x%08x)", resource, match_found_ctrl_reg);
                    if (match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_MODE) {
                        // We are setup to log all the matches, hence check each matches and find whether it passed or failed
                        int num_matches = ((match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_CNT) >> 8);
                        evReg.Write(SMCHFNDCTL, resource, EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE); // start reading from index 0
                        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Write ( SMCHFNDCTL, %5d, 0x%08x)", resource, EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE);
                        int i;
                        for (i = 0; i < num_matches; i++) {
                            int match_found_data1_reg = evReg.Read(SMCHFNDD1, resource); // data register auto increments after read
                            int match_seg_addr = (match_found_data1_reg & EVr_SMCHFNDD1_SD_MCH_SEGORD_ADDR) >> 1;
                            TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Read ( SMCHFNDD1, %5d) = 0x%08x, match_seg_addr = %d", resource, match_found_data1_reg, match_seg_addr);
                            evReg.Read(SMCHFNDD2, resource); // advance the index pointer
                            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Read ( SMCHFNDD2, %5d) = ignored", resource);
                            if (waitSettings.segAddr == match_seg_addr) {
                                if ((match_found_data1_reg & EVr_SMCHFNDD1_SD_MCH_FOUND) != EVr_SMCHFNDD1_SD_MCH_FOUND) {
                                    // matched failed
                                    matchError = true;
                                    break;
                                } else {
                                    break; // match found
                                } // if ((match_found_data1_reg ...
                            } // if (waitSettings.segAddr == match_seg_addr)
                            else if (waitSettings.segAddr < match_seg_addr) {
                                // match infor for this segment is not logged. This should not happen.
                                matchError = true;
                                break;
                            } // else if (waitSettings.segAddr > match_seg_addr)
                        } // for (i = 0; i < num_matches; i++)
                        // we didn't make a pass/fail decision by looking at first 32 entries
                        if (i == MATCH_FOUND_RAM_SIZE) {
                            // we don't know if this segment is a pass or fail
                            matchError = true;
                            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilRxDone () ... Match error - unknown segment pass/fail");
                        } // if (i == MATCH_FOUND_RAM_SIZE)
                    } // if (match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_MODE)
                    else {
                        // We are setup to log only the failing matches, hence check each failing matches
                        int num_failed_matches = ((match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_CNT) >> 8);
                        evReg.Write(SMCHFNDCTL, resource, EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE); // start reading from index 0
                        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Write (SMCHFNDCTL, %5d, 0x%08x)", resource, EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE);
                        int i;
                        for (i = 0; i < num_failed_matches; i++) {
                            int match_found_data1_reg = evReg.Read(SMCHFNDD1, resource);
                            int failed_seg_addr = (match_found_data1_reg & EVr_SMCHFNDD1_SD_MCH_SEGORD_ADDR) >> 1;
                            TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Read ( SMCHFNDD1, %5d) = 0x%08x, failed_seg_addr = %d", resource, match_found_data1_reg, failed_seg_addr);
                            evReg.Read(SMCHFNDD2, resource); // advance the index pointer
                            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Read ( SMCHFNDD2, %5d) = ignored", resource);
                            if (waitSettings.segAddr < failed_seg_addr) {
                                // match found
                                break;
                            } // if (waitSettings.segAddr < failed_seg_addr)
                            else if (waitSettings.segAddr == failed_seg_addr) {
                                // matched failed
                                matchError = true;
                                break;
                            } // else if (waitSettings.segAddr == failed_seg_addr)
                        } // for (i = 0; i < num_failed_matches; i++)
                        // we didn't make a pass/fail decision by looking at first 32 entries
                        // Also, hardware tried to write to log more failed match segments.
                        if ((i == MATCH_FOUND_RAM_SIZE) && (match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_OVERFLOW)) {
                            // we don't know if this segment is among those failed segments that were not logged
                            matchError = true;
                            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilRxDone () ... Match error - unknown failed segment logged");
                        } // if ((i == MATCH_FOUND_RAM_SIZE) && ...
                    } // else part of if (match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_MODE)
                    if (matchError) {
                        Result[site] = TM_FAIL;
                        status = false;
                    } // if (matchError)
                } // if (waitSettings.match == true)
                continue; // with next resource.
            } // if (errCodeStatus == SERDES_STATUS_MATCH_KEY_TIMEOUT)

            // Determine if there was an Acquire Count failure.
            if (waitSettings.acquire) {
                int rxChannelOnSd = ((normResource) & 0xC) >> 2; // 0 - 3
                int error_status = evReg.Read(SERRORST, resource);
                TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Read ( SERRORST, %5d, 0x%08x)", resource, error_status);
                int acquired_symbol_count = 0;
                if (error_status & (EVr_SERRORST_SD_ACQ_FIFO_UNDERFLOW0 << rxChannelOnSd)) {
                    // if there is under flow, acquired symbols before the underflow are valid
                    acquired_symbol_count = evReg.Read(SACQFLCNT, resource) - 4;
                    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Read ( SACQFLCNT, %5d) = 0x%08x, acquired_symbol_count = %d", resource, (acquired_symbol_count + 4), acquired_symbol_count);
                    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilRxDone () ... Acquisition underflow error");
                } // if (error_status & (EVr_SERRORST_SD_ACQ_FIFO_UNDERFLOW0 << index_0_to_3))
                else {
                    // if there is no underflow, all the symbols acquired are valid
                    acquired_symbol_count = evReg.Read(SACQCNT, resource);
                    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilRxDone - Read (   SACQCNT, %5d) = 0x%08x, acquired_symbol_count = %d", resource, acquired_symbol_count, acquired_symbol_count);
                } // else
                if (waitSettings.lastSymbol > acquired_symbol_count) {
                    // acquire not OK
                    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilRxDone () ... Acquisition count error");
                    Result[site] = TM_FAIL;
                    status = false;
                    continue; // with next resource.
                } // if (waitSettings.lastSymbol > acquired_symbol_count)
            } // if (waitSettings.acquire)

            // For the rest of the Error conditions
            Result[site] = TM_FAIL;
            status = false;
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilRxDone () ... Rx Error Code = %d", (int)errCodeStatus);
            continue;  // with next resource.
        } // if (errCodeStatus != SERDES_STATUS_IDLE) && ...

        Result[site] = TM_PASS;
    } // while ((resource = RX2Iter.Next()) != NO_MORE_RESOURCES)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::waveformWaitUntilRxDone (...) = %d", (int)status);
    return (status);
} // bool HsioUtilities::waveformWaitUntilRxDone ()

// ---------------------------------------------------------------------------
// Wait for the given Tx pins' waveform to finish.  Return true if finished with no error.
// ---------------------------------------------------------------------------
// Input :    pins         contains HSIO pins to wait for
//            waitSettings  is the settings involved in the wait
//            timeoutResult is the result of the wait to return.  FALSE if capture operation completed with no errors
// ---------------------------------------------------------------------------
bool HsioUtilities::waveformWaitUntilTxDone (const utl_IPinML &pins, const SequencerWaitStruct &waitSettings, TMResultM &Result)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::waveformWaitUntilTxDone (pins = %d, ...)", pins.GetPgid ());
    bool status = true;

    // No read back of the hardware if we are in simulation
//    if (UTL_PROPERTY_MANAGER::GetSimulation ()) {
//        return (status);
//    } // if (UTL_PROPERTY_MANAGER::GetSimulation ())

    int lodi_any_fault = 0;
    int resource = NO_MORE_RESOURCES;
    double _timeout = waitSettings.timeout;
    HsioIterator TX2Iter(pins, HsioIterator::hsio_resource_grp_2_tx, UTL::ACTIVE_SITES);
    while ((resource = TX2Iter.Next()) != NO_MORE_RESOURCES) {
        const SITE site = TX2Iter.GetSite();
        int normResource = TX2Iter.GetInstance();
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilTxDone (site = %d)", (int)site);

        // has play list execution (Sequence) finished?
        bool seqTimeout = HsioUtilities::pollHsioForState (SDONEST,
                                                           resource,
                                                           EVr_SDONEST_SD_TX_DONE,
                                                           EVr_SDONEST_SD_TX_DONE,
                                                           _timeout);
        // Only wait once.
        _timeout = 0;

        // Go get the Hardware Status.
        int errCodeStatus = HsioUtilities::getTxHardwareStatusCode (resource);
        // Get the current location of the hardware.
        int hwLaunchState = evReg.Read(STXLNCHST, resource);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_24, 0, "HsioUtilities::waveformWaitUntilTxDone - Read ( STXLNCHST, %5d, 0x%08x)", resource, hwLaunchState);
        int currentLocation = (hwLaunchState & EVr_SERDES_TX_CURRENT_SEGORD_ADDR) >> 4;
        if ( seqTimeout ) {
            // Poll to complete timed out
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilTxDone () ... Timed out waiting for Rx sequence to complete");
            // Determine where we are in the play list.  The Timeout may have occurred because of an
            //   infinite repeat.
            // Get the launch status
            if (currentLocation < waitSettings.segAddr) {
                // The timeout occurred before the sequence entry that we are interested in.
                Result[site] = TM_TIMEOUT;
                status = false;
            } // if (currentLocation < waitSettings.segAddr)
            else if (currentLocation == waitSettings.segAddr) {
                // The timeout occurred at the sequence entry.
                if (errCodeStatus == SERDES_STATUS_INFINITE_REPEAT) {
                    // It's because it's an infinite repeat.
                    // HELP, Jeff : Should an infinite repeat be treated as an error?
                    Result[site] = TM_FAIL;
                    status = false;
                } // if (errCodeStatus == SERDES_STATUS_INFINITE_REPEAT)
            } // else if (currentLocation == waitSettings.segAddr)
            // The timeout occurred after the sequence entry.  No error.
            continue;  // with next resource.
        } // if (pollHsioForState ()

        if ( (errCodeStatus != SERDES_STATUS_IDLE) &&
             (errCodeStatus != SERDES_STATUS_RUNNING) &&
             (errCodeStatus != SERDES_STATUS_USER_KEEP_ALIVE) &&
             (errCodeStatus != SERDES_STATUS_HOME_KEEP_ALIVE) ) {
            Result[site] = TM_FAIL;
            status = false;
            TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "      HsioUtilities::waveformWaitUntilTxDone () ... Tx Error Code = %d", (int)errCodeStatus);
            continue;  // with next resource.
        } // if (errCodeStatus != SERDES_STATUS_IDLE) && ...

        Result[site] = TM_PASS;
    } // while ((resource = TX2Iter.Next()) != NO_MORE_RESOURCES)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::waveformWaitUntilTxDone (...) = %d", (int)status);
    return (status);
} // bool HsioUtilities::waveformWaitUntilTxDone ()

// ---------------------------------------------------------------------------
// Poll the hsio register until the state is achieved or timeout occurs.
// ---------------------------------------------------------------------------
// Input :    reg           is the HSIO register to read for polling
//            resource      is the HSIO resource to read for polling
//            mask          is the mask bits which we are interested in comparing with state
//            state         is the register bits we are polling for after applying mask
//            timeout       is the timeout for the polling
// ---------------------------------------------------------------------------
bool HsioUtilities::pollHsioForState (reg_names reg, int resource, int mask, int state, double timeout)
{
    TR_DEBUG6 (EV_HSIO_DEBUG, BIT_3, 0, "HsioUtilities::pollHsioForState (reg: 0x%08x (%s), resource: %d, mask: 0x%08x, state: 0x%08x, timeout: %g)", reg, (reg <= LAST_REG) ? reg_info[reg].name : "Unknown", resource, mask, state, timeout);
    // Poll the register until the state is achieved or timeout occurs.
    // The actual times vary for DCMs (about 1-2 us) and PLLs (1-30 ms).
    // Let's give it plenty of slack to avoid spurious errors.

    double endtime = ev_GetTime () + timeout;
    bool timed_out = true;  // default to timeout happened

    // no polling under simulator, simply return
    if (UTL_PROPERTY_MANAGER::GetSimulation ()) {
        timed_out = false;
        return (timed_out);
    } // if (UTL_PROPERTY_MANAGER::GetSimulation ())

    while (timed_out && (ev_GetTime() < endtime)) {
        if ((evReg.Read (reg, resource) & mask) == state) timed_out = false;
    } //  while (timed_out && ...)

    // If a thread swap occured during the system time call, the
    // timeout may be set incorrectly. Try once more for thread safety.
    if ((evReg.Read (reg, resource) & mask) == state) timed_out = false;
    TR_DEBUG4 (EV_HSIO_DEBUG, BIT_3, 0, "HsioUtilities::pollHsioForState (reg: 0x%08x (%s), resource: %d, ...) = %d", reg, (reg <= LAST_REG) ? reg_info[reg].name : "Unknown", resource, timed_out);
    return (timed_out);
} // HsioUtilities::pollHsioForState ()

//-----------------------------------------------------------------------------
// Check to see if the jitter Table needs to be set up.  Return true if finished with no error.
// ---------------------------------------------------------------------------
// Input :    pins         contains HSIO pins
// ---------------------------------------------------------------------------
bool HsioUtilities::setupTxJitterTableIfNotAlready (const utl_IPinML& pins)
//-----------------------------------------------------------------------------
// Program jitter table content if it is not loaded yet, or it's loaded but UI
//   or subRate has been changed since
//-----------------------------------------------------------------------------
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setupTxJitterTableIfNotAlready()");
    bool status = true;
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    HsioTiming *hsioTiming = HsioTiming::getInstance();
    int resource = NO_MORE_RESOURCES;
    HsioIterator TxHsioSDIter (pins, HsioIterator::hsio_resource_grp_16_tx, UTL::ACTIVE_SITES);
    while ((resource = TxHsioSDIter.Next ()) != NO_MORE_RESOURCES) {
        int bd_idx = HSIOSupport::ConvertResourceToBoardIndex (resource);
        int sd_idx = HSIOSupport::ConvertResourceToSdIndex (resource);

        double boardRefClkPeriod = hsioTiming -> GetHsioRefClkPeriod (resource);
        int board_lapis_m_n_subrate = hsioTiming -> GetHsioMNSubRateValue (resource);
        int fbDiv  = (board_lapis_m_n_subrate >> 16) & 0xFF;
        int inDiv  = (board_lapis_m_n_subrate >>  8) & 0xFF;
        int subDiv = (board_lapis_m_n_subrate >>  0) & 0xFF;
        int subDivVal  = (1 << subDiv);
        double userPeriod = (boardRefClkPeriod * inDiv * subDivVal) / (2 * fbDiv);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::setupTxJitterTableIfNotAlready() - boardIndex = %d, sdIndex = %d", bd_idx, sd_idx);
        TR_DEBUG7 (EV_HSIO_DEBUG, BIT_3, 0, "    HsioUtilities::setupTxJitterTableIfNotAlready() - RefClkPeriod = %f, m_n_subrate = %d, fbDiv = 0x%02, inDiv = 0x%02, subDiv = 0x%02, subDivVal = 0x%08, userPeriod = %f",
                   boardRefClkPeriod, board_lapis_m_n_subrate, fbDiv, inDiv, subDiv, subDivVal, userPeriod);

        if (hsioCtrl -> JitterState.GetHSIOJitterModeIsPattern (sd_idx)         // jitter mode is "pattern" (jitter mode can be "pattern" or "off")
               && (hsioCtrl -> JitterState.GetHSIOJitterFrequency (sd_idx) > 0) // user has asked for jitter
               && (!hsioCtrl -> JitterState.GetHSIOJitterLoaded (sd_idx) // and jitter table is not loaded
                   || (hsioCtrl -> JitterState.GetHSIOJitterUI (sd_idx) > userPeriod + 1.0e-12) // or user period has been changed since the last load
                   || (hsioCtrl -> JitterState.GetHSIOJitterUI (sd_idx) < userPeriod - 1.0e-12)
                   || (hsioCtrl -> JitterState.GetHSIOJitterSubRate (sd_idx) != subDivVal)))
        {
            hsioCtrl -> JitterState.SetHSIOJitterUI (sd_idx,userPeriod);
            hsioCtrl -> JitterState.SetHSIOJitterSubRate (sd_idx,subDivVal);
            hsioCtrl -> JitterState.SetHSIOJitterLoaded (sd_idx, false);
            // if the jitter tabel has not been loaded yet. We'll need to reload it
            if (HsioUtilities::doSetupTxJitterTable (sd_idx)) {
                hsioCtrl -> JitterState.SetHSIOJitterLoaded(sd_idx, true);
            } // if (doSetupTxJitterTable (sd_idx))
            else {   // something went wrong while setting up jitter table
                status = false;
            } // else
        } // if (...
    } // while((resource = TxHsioSDIter.Next ()) != NO_MORE_RESOURCES)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setupTxJitterTableIfNotAlready(...) status = %d", (int)status);
    return (status);
} //  HsioUtilities::setupTxJitterTableIfNotAlready ()

// ---------------------------------------------------------------------------
// Setup the Tx Jitter Table  Return true if finished with no error.
// ---------------------------------------------------------------------------
// Input :    sd_idx         Index of the SD to set up
// ---------------------------------------------------------------------------
bool HsioUtilities::doSetupTxJitterTable (int sd_idx)
{
#define JITTER_MEM_TABLE_SIZE 512
    const float point5 = 0.5;
    const int   two    = 2;

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::doSetupTxJitterTable (sd_idx = %d)", sd_idx);
    bool status = true;
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    int resource = HSIOSupport::ConvertSdIndexToSdFirstResource (sd_idx);

    if (HsioUtilities::pollHsioForState (SJITTERCSR, resource, EVr_SJITTERCSR_SD_JITTER_BUSY, 0)) {
        TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "evReg.Read(SJITTERCSR, resource) = %08x", evReg.Read(SJITTERCSR, resource));
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_3, 0, "Jitter Busy");
        EV_String errorStr;
        errorStr.sprintf ("  HsioUtilities::doSetupTxJitterTable() - Can not program jitter table, jitter is busy for channel %d", resource);
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    } // if (HsioUtilities::pollHsioForState (SJITTERCSR, resource, EVr_SJITTERCSR_SD_JITTER_BUSY, 0))

    // basic variables needed by this function
    SERDES_JITTER_WF_TYPE jitter_type = hsioCtrl -> JitterState.GetHSIOJitterType (sd_idx);
    float jitter_frequency = hsioCtrl -> JitterState.GetHSIOJitterFrequency (sd_idx);
    float jitter_period = 1.0/jitter_frequency;
    float user_period = hsioCtrl -> JitterState.GetHSIOJitterUI (sd_idx);
    int subrate = hsioCtrl -> JitterState.GetHSIOJitterSubRate (sd_idx);
    float hsUI = user_period/subrate;

    // trying to figure out jitter amplitude in steps
    int user_jitter_amplitude = hsioCtrl -> JitterState.GetHSIOJitterAmplitude (sd_idx);
    float hsUI_div_32 = hsUI/32.0;
    float jitter_amplitude_in_time = user_jitter_amplitude*user_period*0.005; // i.e. (user_jitter_amplitude*0.01)/2*UI
    int jitter_amplitude_in_steps = (int)( jitter_amplitude_in_time/hsUI_div_32 + 0.5); // round it

    float hsUI32 = hsUI*32.0;
    float max_jitter_period = JITTER_MEM_TABLE_SIZE*16*hsUI32;
    int steps_in_one_waveform =  (int)(jitter_period/hsUI32 + point5); // round it
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable () - jitter_period = %e, hsUI32 = %5e", jitter_period, hsUI32);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable () - initial steps_in_one_waveform = %5d", steps_in_one_waveform);

    double two_two = 4.0; // for triangle wave
    double two_pi = 2*3.1415926536; // for sine wave
    // double two_four = 8; // for square wave

    if (steps_in_one_waveform == 0) {
        EV_String errorStr;
        errorStr.sprintf ("  HsioUtilities::doSetupTxJitterTable() - Jitter frequency %e is too high. The highest jitter frequency supported is %e.", jitter_frequency, 2.0/hsUI32);
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    } // if (steps_in_one_waveform == 0)

    if(steps_in_one_waveform == 1 || steps_in_one_waveform == 2) {
        if(jitter_amplitude_in_steps > 1) {
            // There are two things user can do now
            // (1) fix the jitter frequency, reduce the jitter amplitude
            //     So, if steps_in_one_waveform is fixed at 1 or 2, jitter_amplitude_in_steps can only be 1
            int max_jitter_amplitude = (int)(hsUI_div_32*(1/*jitter_amplitude_in_steps*/ + 0.5)/(user_period*0.005) + 0.5);

            // (2) fix the jitter amplitude, reduce the jitter frequency. "need_steps_in_one_waveform" is going to be multiple of 4s.
            int need_steps_in_one_waveform = (int)(jitter_amplitude_in_steps*two_two + 3);
            need_steps_in_one_waveform = need_steps_in_one_waveform >> 2; // round it
            need_steps_in_one_waveform <<= 2;

            if(jitter_amplitude_in_steps*two_two > JITTER_MEM_TABLE_SIZE*16)
            {
                EV_String errorStr;
                errorStr.sprintf ("  HsioUtilities::doSetupTxJitterTable() - Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe biggest jitter amplitude that can be realized at slowest frequency %e is %d",
                        user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/max_jitter_period, (int)(hsUI_div_32*((JITTER_MEM_TABLE_SIZE*16)/two_two - 0.5)/(user_period*0.005) + 0.5));
                UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            else
            {
                EV_String errorStr;
                errorStr.sprintf ("  HsioUtilities::doSetupTxJitterTable() - Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe fastest jitter frequency at which this jitter amplitude can be realized is %e",
                        user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/((need_steps_in_one_waveform-two-point5)*hsUI32));
                UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            return false;
        }
    }
    if (steps_in_one_waveform == 1) { // special high speed mode
        // program the jitter HW
        evReg.Write (SJITTERCSR, resource, (EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE |
                                            EVr_SJITTERCSR_SD_JITTER_DN_PHASE |
                                            EVr_SJITTERCSR_SD_JITTER_DEPTH_WE |
                                            2) ); // 2 for 2 steps, see SD FPGA document
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "    HsioUtilities::doSetupTxJitterTable (): Write (reg=%d, resource=%d, value=0x%08x)", SJITTERCSR, resource, (EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE | EVr_SJITTERCSR_SD_JITTER_DN_PHASE | EVr_SJITTERCSR_SD_JITTER_DEPTH_WE | 2));
        evReg.Write (SJITTERIX, resource, 0); // start from jitter table address 0
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "    HsioUtilities::doSetupTxJitterTable (): Write (reg=%d, resource=%d, value=0x%08x)", SJITTERIX, resource, 0);
        evReg.Write (SJITTERDA, resource, 0xF); // duration min is 2, so waveform is duplicated for two periods
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "    HsioUtilities::doSetupTxJitterTable (): Write (reg=%d, resource=%d, value=0x%08x)", SJITTERDA, resource, 0xF);
        return true;
    } // else if (steps_in_one_waveform == 1)
    else if(steps_in_one_waveform == 2) { // repeat the waveform 8 times
        // program the jitter HW
        evReg.Write (SJITTERCSR, resource, (EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE |
                                            EVr_SJITTERCSR_SD_JITTER_DEPTH_WE |
                                            2) ); // 2 for 2 steps
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "    HsioUtilities::doSetupTxJitterTable (): Write (reg=%d, resource=%d, value=0x%08x)", SJITTERCSR, resource, (EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE | EVr_SJITTERCSR_SD_JITTER_DEPTH_WE | 2));
        evReg.Write (SJITTERIX, resource, 0); // start from jitter table address 0
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "    HsioUtilities::doSetupTxJitterTable (): Write (reg=%d, resource=%d, value=0x%08x)", SJITTERIX, resource, 0);
        evReg.Write (SJITTERDA, resource, 0x9); // one step up, followed by one step down
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "    HsioUtilities::doSetupTxJitterTable (): Write (reg=%d, resource=%d, value=0x%08x)", SJITTERDA, resource, 0x9);
        return true;
    } // else if(steps_in_one_waveform == 2)
    else {
        // round the steps in waveform to multiples of 4
        steps_in_one_waveform = (steps_in_one_waveform + two) >> 2; // round it
        steps_in_one_waveform <<= 2;
    } // else

    // every entry in jitter table has 16 steps in it
    int jitter_table_mem_size = ((steps_in_one_waveform - 1) / 16) + 1;

    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable () - user_period = %e", user_period);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable () - vertical step size = hsUI/32 = %e",  hsUI/32.0);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable () - jitter amplitude in time = user_period*ev_conf.HSIO_Jitter_State.GetHSIOJitterAmplitude(sd_idx)*0.01 = %e",
           user_period*user_jitter_amplitude*0.01);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable () - vertical number of steps = (jitter amplitude in time)/(vertical step size) = %5d", jitter_amplitude_in_steps);
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable () - adjusted steps_in_one_waveform = %5d", steps_in_one_waveform);

    if (jitter_table_mem_size > JITTER_MEM_TABLE_SIZE) {
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable () - jitter frequency %5d is too slow when user_period = %5d", jitter_frequency, user_period);
        EV_String errorStr;
        errorStr.sprintf ("  HsioUtilities::doSetupTxJitterTable() - Jitter frequency %e is too slow. The slowest jitter frequency that can be achieved is %e.", jitter_frequency, 1.0/max_jitter_period);
        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    } // if (jitter_table_mem_size > JITTER_MEM_TABLE_SIZE)

    if(jitter_amplitude_in_steps*two_two > steps_in_one_waveform) {
        // There are two things user can do now
        // (1) fix the jitter frequency, reduce the jitter amplitude
        //     So, if steps_in_one_waveform is fixed
        int max_jitter_amplitude = (int)(hsUI_div_32*(steps_in_one_waveform/two_two + 0.5)/(user_period*0.005) + 0.5);

        // (2) fix the jitter amplitude, reduce the jitter frequency
        int need_steps_in_one_waveform = (int)(jitter_amplitude_in_steps*two_two + 3);
        need_steps_in_one_waveform = need_steps_in_one_waveform >> 2; // round it
        need_steps_in_one_waveform <<= 2;

        if(jitter_amplitude_in_steps*two_two > JITTER_MEM_TABLE_SIZE*16) {
            EV_String errorStr;
            errorStr.sprintf ("  HsioUtilities::doSetupTxJitterTable() - Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe biggest jitter amplitude that can be realized at slowest frequency %e is %d",
                               user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/max_jitter_period, (int)(hsUI_div_32*((JITTER_MEM_TABLE_SIZE*16)/two_two - 0.5)/(user_period*0.005) + 0.5));
        }
        else {
            EV_String errorStr;
            errorStr.sprintf ("  HsioUtilities::doSetupTxJitterTable() - Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe fastest jitter frequency at which this jitter amplitude can be realized is %e",
                               user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/((need_steps_in_one_waveform-two-point5)*hsUI32));
        }
        return false;
    }

    // populate jitter values for the first quarter of the waveform
    int curr_step = 0;
    double pi = 3.1415926536;
    double target_step = 0.0;
    int steps_in_quarter_waveform = steps_in_one_waveform/4;
    int steps_in_half_waveform = steps_in_one_waveform/2;
    int steps_in_three_quarter_waveform = steps_in_one_waveform*3/4;
    bool quarterJitterTable[2048]; // true mean up, false means no move
    for (int index = 0; index < steps_in_quarter_waveform; index++) {
        switch (jitter_type) {
        case SERDES_JT_SQUARE_WAVE:
            target_step = (double)jitter_amplitude_in_steps;
            break;
        case SERDES_JT_TRIANGLE_WAVE:
            target_step = 4*(double)jitter_amplitude_in_steps*((double)index + 1.0)/(double)steps_in_one_waveform;
            break;
        default: // SERDES_JT_SINE_WAVE
            target_step = (double)jitter_amplitude_in_steps * (sin(two_pi * (((double)index + 1.0) / (double)steps_in_one_waveform)));
        } // switch (jitter_type)

        if (curr_step < target_step - 0.5) { //#up steps
            quarterJitterTable[index] = true;
            curr_step++;
        } // if (curr_step < target_step - 0.5)
        else {
            quarterJitterTable[index] = false;
        } // else
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable () - index = %5d, curr_step = %5d, target_step = %e", index, curr_step, target_step);
    } // for (int index = 0; index < steps_in_quarter_waveform; index++)

    curr_step = 0;
    evReg.Write (SJITTERCSR, resource, (EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE |
                                        EVr_SJITTERCSR_SD_JITTER_DEPTH_WE |
                                        (steps_in_one_waveform - 1)) );
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "    HsioUtilities::doSetupTxJitterTable (): Write (reg=%d, resource=%d, value=0x%08x)", SJITTERCSR, resource, (EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE | EVr_SJITTERCSR_SD_JITTER_DEPTH_WE | (steps_in_one_waveform - 1)));
    evReg.Write (SJITTERIX, resource, 0); // start from jitter table address 0
    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "    HsioUtilities::doSetupTxJitterTable (): Write (reg=%d, resource=%d, value=0x%08x)", SJITTERIX, resource, 0);
    // populate the whole jitter table from the quarter waveform, this way we garantee symmetry
    for (int jitter_mem_addr = 0; jitter_mem_addr < jitter_table_mem_size; jitter_mem_addr++) {
        signed int jitter_mem_data = 0x0L; //the 2-bit (per step) packed data (into 32 bit words) to be written to memory
        for (int jitter_mem_step = 0; jitter_mem_step < 16; jitter_mem_step++) {
            int index = ((jitter_mem_addr*16) + jitter_mem_step) % steps_in_one_waveform;
            if (index > steps_in_one_waveform) {
                break;
            } // if (index > steps_in_one_waveform)
            int this_step_data = 0;
            if (index < (steps_in_quarter_waveform)) { // first quarter only goes up
                if (quarterJitterTable[index]) {
                    this_step_data = 0x1L;
                } // if (quarterJitterTable[index])
                else {
                    this_step_data = 0x0L;
                } // else
            } // if (index < (steps_in_quarter_waveform))
            else if (index < (steps_in_half_waveform)) { // second quarter only goes down
                if (quarterJitterTable[steps_in_half_waveform - index - 1]) {
                    this_step_data = 0x2L;
                } // if (quarterJitterTable[steps_in_half_waveform - index - 1])
                else {
                    this_step_data = 0x0L;
                } // else
            } // else if (index < (steps_in_half_waveform))
            else if (index < (steps_in_three_quarter_waveform)) {
                if (quarterJitterTable[index - steps_in_half_waveform]) { // third quarter only goes down
                    this_step_data = 0x2L;
                } // if (quarterJitterTable[index - steps_in_half_waveform])
                else {
                    this_step_data = 0x0L;
                } // else
            } // else if (index < (steps_in_three_quarter_waveform))
            else { // forth quarter only goes up
                if (quarterJitterTable[steps_in_one_waveform - index - 1]) {
                    this_step_data = 0x1L;
                } // if (quarterJitterTable[steps_in_one_waveform - index - 1])
                else {
                    this_step_data = 0x0L;
                } // else
            } // else
            jitter_mem_data += (this_step_data << jitter_mem_step*2);

            // these are for debug printing only
            if (this_step_data == 0x1L) {// step up
                curr_step++;
            } // if (this_step_data == 0x1L)
            if (this_step_data == 0x2L) { // step down
                curr_step--;
            } // if (this_step_data == 0x2L)
            TR_DEBUG2 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable() - index = %5d, curr_step = %5d", index, curr_step);

        } // for (int jitter_mem_step = 0; jitter_mem_step < 16; jitter_mem_step++)
        evReg.Write (SJITTERDA, resource, jitter_mem_data);
        TR_DEBUG3 (EV_HSIO_DEBUG, BIT_24, 0, "    HsioUtilities::doSetupTxJitterTable (): Write (reg=%d, resource=%d, value=0x%08x)", SJITTERDA, resource, jitter_mem_data);
        TR_DEBUG2 (EV_HSIO_DEBUG, BIT_3, 0, "  HsioUtilities::doSetupTxJitterTable() - Jitter mem fill, addr: %5d, data = %x", jitter_mem_addr, jitter_mem_data);
    } // for (int jitter_mem_addr = 0; jitter_mem_addr < jitter_table_mem_size; jitter_mem_addr++)
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::doSetupTxJitterTable(...) status = %d", (int)status);
    return (status);
} // HsioUtilities::doSetupTxJitterTable ()

#define HSIO_EYE_MEASURE_WRITE   0x0012
#define HSIO_EYE_MEASURE_2_POINT 0x0001
#define HSIO_EYE_MEASURE_4_POINT 0x0005
#define HSIO_EYE_MEASURE_6_POINT 0x0009
#define HSIO_EYE_MEASURE_TIMING_STB_WRITE  0x00200400
enum EYE_MEASURE_TEST_POINT_IDX
{
    A = 0, B = 1, C = 2, D = 3, E = 4, F = 5
};
// ---------------------------------------------------------------------------
// Enable/Disable the Eye Mask measurements
// ---------------------------------------------------------------------------
// Input :    pins
//            numOfTestPoints
// ---------------------------------------------------------------------------
void HsioUtilities::setEyeMeasure(const utl_IPinML &pins, const int numOfTestPoints)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setEyeMeasure(pins = %d, numOfTestPoints = %d)", pins.GetPgid (), numOfTestPoints);
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    unsigned int val =  HSIO_EYE_MEASURE_WRITE;
    switch (numOfTestPoints) {
    case 0:
        break; // EE bit is cleared
    case 2:
        val |= HSIO_EYE_MEASURE_2_POINT;
        break;
    case 4:
        val |= HSIO_EYE_MEASURE_4_POINT;
        break;
    case 6:
        val |= HSIO_EYE_MEASURE_6_POINT;
        break;
    default:
        UTL_ReportError (UTL_ERR_INTERNAL, "Eye Measure Test Point array size checking internal error", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }
    hsioCtrl->HsioWrite(SEMCTL, pins, -1, val, HsioIterator::hsio_resource_grp_4_rx, "w SEMCTL.%d 0x%08x");
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setEyeMeasure(pins ...) = void");
}

// ---------------------------------------------------------------------------
// Setup the Eye Mask timing test points
// ---------------------------------------------------------------------------
// Input :    pins
//            timePoints: Timing Points Array
//
//      - convert timing array values to following HW register values and set the hardware
//
//        2 pt : SEMSTB0(A, B)                      T0:A  T1:B    T2:x    T3:x
//        4 pt : SEMSTB0(A, C/D), SEMSTB1(B,   x)   T0:A  T1:C/D  T2:B    T3:x
//        6 pt : SEMSTB0(A, C/D), SEMSTB1(E/F, B)   T0:A  T1:C/D  T2:E/F  T3:B
//
// ---------------------------------------------------------------------------
unsigned int timeToSEMSTB(const FloatS& timingLo, const FloatS& timingHi, int subRate)
{
    unsigned int regVal = HSIO_EYE_MEASURE_TIMING_STB_WRITE; // enable both write bits so clearing the data if not specified
    regVal = regVal | int (((32*subRate)-1)*timingLo);
    if (timingHi != UTL_VOID)
        regVal = regVal | (int (((32*subRate)-1)*timingHi) << 11) ;
    return (regVal);
}
void HsioUtilities::setupRxEyeMeasureTimeArray(const utl_IPinML &pins, const FloatM1D &timePoints)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setupRxEyeMeasureTimeArray (pins = %d, timePoints.size = %d)", pins.GetPgid (), timePoints.GetSize (1));
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    int size = timePoints.GetSize(1); // level, timing must be of the same size at this point
    HsioTiming *hsioTiming = HsioTiming::getInstance();
    int tch = NO_MORE_RESOURCES;
    HsioIterator ChanIter (pins, HsioIterator::hsio_resource_grp_4_rx, UTL::ACTIVE_SITES);
    while ((tch = ChanIter.Next ()) != NO_MORE_RESOURCES) {
        UTL::SITE siteIdx = ChanIter.GetSite();
        int board_lapis_m_n_subrate = hsioTiming -> GetHsioMNSubRateValue (tch);
        int subDiv = (board_lapis_m_n_subrate >>  0) & 0xFF;
        int subRate  = (1 << subDiv);
        unsigned int val;
        switch (size) {
          case 2:
              val = timeToSEMSTB(FloatS(timePoints[siteIdx][A]), FloatS(timePoints[siteIdx][B]), subRate);
              hsioCtrl->HsioWrite(SEMSTB0, tch, val, "w SEMSTB0.%d 0x%08x");
              break;
          case 4:
              val = timeToSEMSTB(FloatS(timePoints[siteIdx][A]), FloatS(timePoints[siteIdx][C]), subRate);
              hsioCtrl->HsioWrite(SEMSTB0, tch, val, "w SEMSTB0.%d 0x%08x");
              val = timeToSEMSTB(FloatS(timePoints[siteIdx][B]), UTL_VOID, subRate);
              hsioCtrl->HsioWrite(SEMSTB1, tch, val, "w SEMSTB1.%d 0x%08x");
              break;
          case 6:
              val = timeToSEMSTB(FloatS(timePoints[siteIdx][A]), FloatS(timePoints[siteIdx][C]), subRate);
              hsioCtrl->HsioWrite(SEMSTB0, tch, val, "w SEMSTB0.%d 0x%08x");
              val = timeToSEMSTB(FloatS(timePoints[siteIdx][E]), FloatS(timePoints[siteIdx][B]), subRate);
              hsioCtrl->HsioWrite(SEMSTB1, tch, val, "w SEMSTB1.%d 0x%08x");
              break;
          default:
              UTL_ReportError (UTL_ERR_INTERNAL, "Eye Measure Test Point array size checking internal error", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setupRxEyeMeasureTimeArray (pins ...) = void");
}

// ---------------------------------------------------------------------------
// Setup the Eye Mask level test points
// ---------------------------------------------------------------------------
// Input :    pins
//            levelPoints: levelArray
//
//      - convert array values to following HW register values and set the hardware
//
//                              2pt       4pt       6pt
//                              ---       ---       ---
//              BDCRHREF     -  A/B       A/B       A/B
//              BDCRHREFUP   -   x         C        C/E
//              BDCRHREFDN   -   x         D        D/F
// ---------------------------------------------------------------------------
void HsioUtilities::setupRxEyeMeasureLevelArray(const utl_IPinML &pins, const FloatM1D &levelPoints)
{
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::setupRxEyeMeasureLevelArray (pins = %d, levelPoints.size = %d)", pins.GetPgid (), levelPoints.GetSize (1));
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    int size = levelPoints.GetSize(1); // level, timing must be of the same size at this point

    int tch = NO_MORE_RESOURCES;
    HsioIterator ChanIter (pins, HsioIterator::hsio_resource_grp_4_rx, UTL::ACTIVE_SITES);
    while ((tch = ChanIter.Next ()) != NO_MORE_RESOURCES) {
        UTL::SITE siteIndex = ChanIter.GetSite();
        double val = levelPoints[siteIndex][A];
        hsioCtrl->HsioWrite(BDCRHREF, tch, val, "w BDCRHREF.%d %f");
        if (size > 2) {  // Program 4 and 6 points EyeMeasure
            val = levelPoints[siteIndex][C];
            hsioCtrl->HsioWrite(BDCRHREFU, tch, val, "w BDCRHREFUP.%d %f");
            val = levelPoints[siteIndex][D];
            hsioCtrl->HsioWrite(BDCRHREFD, tch, val, "w BDCRHREFDN.%d %f");
        }
    }
    hsioCtrl->PPmuNotBusy(pins, -1,EVr_HSIO_CPU_FIFO_NOT_EMPTY | EVr_HSIO_DAC_BUSY | EVr_HSIO_ANY_BUSY);

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::setupRxEyeMeasureLevelArray (pins ...) = void");
}

// ---------------------------------------------------------------------------
// Read EyeMask test result
// ---------------------------------------------------------------------------
// Input :    pins
// Output:    true: pass       false:fail
//
// Return  TM_PASS:   SEMCTL RxLane (DoneBit(15..18):True && AbortBit:False && SEMFLST failCnt:0) && EyeMeasureControlEnable && EMCacheEnabled
//         TM_FAIL:   SEMCTL RxLane (DoneBit(15..18):True && SEMFLST failCnt:0) || AbortBit:True) && EyeMeasureControlEnable && EMCacheEnabled
//         TM_NOTEST: SEMCTL RxLane (DoneBit(15..18):False) || no EyeMeasureContrlEnable || all other cases
// EyeMeasureControlEnable is from SEMCTL bit 1.
// There is no need to read segment attribute because TM_NOTEST is the initial software status value. And, all 4 DoneBits
// of the same SD will be updated at the same time. All those channels with no EyeMask attributes in segment attribute will
// have DoneBit as 0 that would not affect eyeMask's PASS/FAIL decision.
#define HSIO_EYE_MEASURE_DONE    0x8000
#define HSIO_EYE_MEASURE_ABORT   0x0400
#define HSIO_EYE_MEASURE_ENABLED 0x0001

TMResultM HsioUtilities::readResult(const utl_IPinML &pins)
{
    BoolM1D eyeMeasAborted(pins.GetNumPins(), false);
    return HsioUtilities:: readResult(pins, eyeMeasAborted);
}

TMResultM HsioUtilities::readResult(const utl_IPinML &pins, BoolM1D &eyeMeasAborted)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::readResult (pins = %d )", pins.GetPgid ());
    IntM1D IFailFlags(pins.GetNumPins(), 0);
    IntM1D IEMCtrl(pins.GetNumPins(), 0);
    TMResultM  status(TM_NOTEST);
    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();

    CHsioCtrl::HsioRead(SEMFLST, pins, -1, IFailFlags, HsioIterator::hsio_resource_grp_1);
    CHsioCtrl::HsioRead(SEMCTL,  pins, -1, IEMCtrl, HsioIterator::hsio_resource_grp_1);

    HsioIterator HsioChanIter(pins, HsioIterator::hsio_resource_grp_1, ACTIVE_SITES);
    int tChan = NO_MORE_RESOURCES;
    while ((tChan = HsioChanIter.Next()) != NO_MORE_RESOURCES) {
        UTL::SITE siteIndex = HsioChanIter.GetSite();
        int instance = HsioChanIter.GetInstance();
        const utl_PinSRec *pinSRec = HsioChanIter.GetPinSRec();
        int size = hsioEyeMeasureTimePtr->GetCache(instance).GetSize();
        if (size == 0) {
            continue;  // Skip TX pins or those RX pins without eyeMeasure setups. These pins won't affect the pass/fail of eyeMeasure return status
        }

        int pinIdx = pinSRec->GetPinIndex();
        //???cout << "SEMCTL[site:" << siteIndex <<"][pinIdx:" << pinIdx <<"] = 0x" << hex << IEMCtrl[siteIndex][pinIdx] << "     " << dec ;
        //???cout << "SEMFLST[site:" << siteIndex <<"][pinIdx:" << pinIdx <<"] = 0x"<< hex << IFailFlags[siteIndex][pinIdx] << dec << endl;
        unsigned int ISEMCTL = IEMCtrl[siteIndex][pinIdx];
        unsigned int ISEMFLST = IFailFlags[siteIndex][pinIdx];
        int laneOffset = (instance % HSIO_NUM_RESOURCES_PER_SD) / HSIO_NUM_RESOURCES_PER_LANE;
        if ((ISEMCTL & HSIO_EYE_MEASURE_ABORT) && (ISEMCTL & HSIO_EYE_MEASURE_ENABLED)) {
            //cout << "laneOffset:" << laneOffset << "EMask Abort  & Failing!!!!!!!!!!!" << endl;//???????????
            eyeMeasAborted[siteIndex][pinIdx] = true;
            status[siteIndex] = TM_FAIL; // Abort flag on(1st burst failed) or (eyeMeasure can not average center with good sample values, the whole SD won't do eyeMeasure
        }
        else if ((ISEMCTL & HSIO_EYE_MEASURE_ENABLED) && (ISEMCTL & (HSIO_EYE_MEASURE_DONE << laneOffset))) {
            if (ISEMFLST != 0) {
                //cout << "laneOffset:" << laneOffset << "EMask complete  & Failing!!!!!!!!!!!" << endl;//???????????
                status[siteIndex] = TM_FAIL;
             }
            else {
                //cout << "laneOffset:" << laneOffset << "EMask complete  & Passing**********" << endl;//???????????
                status[siteIndex] = TM_PASS;
            }
        }
    }
    TR_DEBUG2 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::readResult (pins = %d  ) = status[site_1]:%d..",
                       pins.GetPgid (), (int)status[SITE_1]);
    return status;
}

// ---------------------------------------------------------------------------
// Read EyeMask bit error count test result
// ---------------------------------------------------------------------------
// Input :    pins
// Output:    testPoint bit error couts of each test points
//
//      - Read the bit error counter values of eaching test points and overall per-site true(Pass)/false(FAIL).
//
TMResultM HsioUtilities::readBitErrorCnt(const  utl_IPinML &pins, UnsignedM2D &testPointsFailCount)
{
    TR_DEBUG1 (EV_HSIO_DEBUG, BIT_2, 0, "Enter HsioUtilities::readBitErrorCnt(pins = %d, testPointsFailCount)", pins.GetPgid ());
    TMResultM  status(TM_NOTEST);
    BoolM1D eyeMeasAborted(pins.GetNumPins(), false);
    status = HsioUtilities:: readResult(pins, eyeMeasAborted);

    CHsioCtrl *hsioCtrl = CHsioCtrl::GetInstance();
    int numOfPins = pins.GetNumPins();
    int maxNumOfTestPoints = 0;
    HsioIterator ChanIter(pins, HsioIterator::hsio_resource_grp_1, UTL::ACTIVE_SITES);// read both Rx_P and Rx_N if users specify both
    int tch = NO_MORE_RESOURCES;
    while ((tch = ChanIter.Next ()) != NO_MORE_RESOURCES) {
        int instance = ChanIter.GetInstance();
        int size = hsioEyeMeasureTimePtr->GetCache(instance).GetSize(); // size 0 means no eyeMeasure setup for this pin
        if (size == 0) {
            continue;  // Skip TX pins or those RX pins without eyeMeasure setups. These pins won't affect the pass/fail of eyeMeasure return status
        }
        UTL::SITE siteIndex = ChanIter.GetSite();
        int pinIndex = (ChanIter.GetPinSRec())->GetPinIndex();
        unsigned int iVal, numOfTestPoints;
        hsioCtrl->HsioRead(SEMCTL, tch, iVal);
        iVal = (iVal >> 2) & 3; // iVal 0: 2 test points, 1: 4 points, 2: 6 points, 3: not supported
        if (iVal == 0)
            numOfTestPoints = 2;
        else if (iVal == 1)
            numOfTestPoints = 4;
        else if (iVal == 2)
            numOfTestPoints = 6;
        else
            numOfTestPoints = 8; // no hardware support

        if ((testPointsFailCount.GetSize(1) != numOfTestPoints ) && (numOfTestPoints > maxNumOfTestPoints)) { //adjust errCntBuffer when necessary
            maxNumOfTestPoints = numOfTestPoints;
            testPointsFailCount.Resize(numOfPins, numOfTestPoints, SV_CONTENT_KEEP);
        }

        if (eyeMeasAborted[siteIndex][pinIndex]) {
            status[siteIndex] = TM_FAIL; 
            testPointsFailCount[siteIndex][pinIndex] = 0xFFFFFFFF; // set to the biggest possible number and skip reading
            continue; // from hardware counters which still contain the left over values if eyeMeas aborted
        }
        else {
            testPointsFailCount[siteIndex][pinIndex] = 0;
        }

        hsioCtrl->HsioRead(SEMFLST, tch, iVal);
        if (iVal == 0) {
            continue;
        }
        switch (numOfTestPoints) {
            case 2: // 2 test points
                hsioCtrl->HsioWrite(SEMFLCIX, tch, (unsigned int)0, "w SEMFLCIX.%d %08x");
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
                testPointsFailCount[siteIndex][pinIndex][A] = iVal;
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
                testPointsFailCount[siteIndex][pinIndex][B] = iVal;
                TR_DEBUG4 (EV_HSIO_DEBUG, BIT_2, 0, "HsioUtilities::readBitErrorCnt(site:%d, pins = %d, BER[A]:%d [B]:%d",
                            siteIndex, pinIndex,
                           (unsigned int)testPointsFailCount[siteIndex][pinIndex][A], (unsigned int)testPointsFailCount[siteIndex][pinIndex][B]);
                break;
            case 4: // 4 test points
                hsioCtrl->HsioWrite(SEMFLCIX, tch, (unsigned int)2, "w SEMFLCIX.%d %08x");
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
                testPointsFailCount[siteIndex][pinIndex][A] = iVal;
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
                testPointsFailCount[siteIndex][pinIndex][B] = iVal;
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
                testPointsFailCount[siteIndex][pinIndex][C] = iVal;
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
                testPointsFailCount[siteIndex][pinIndex][D] = iVal;
                TR_DEBUG6 (EV_HSIO_DEBUG, BIT_2, 0, "HsioUtilities::readBitErrorCnt(site:%d, pins = %d, BER[A]:%d [B]:%d [C]:%d [D]:%d",
                            siteIndex, pinIndex,
                           (unsigned int)testPointsFailCount[siteIndex][pinIndex][A], (unsigned int)testPointsFailCount[siteIndex][pinIndex][B],
                           (unsigned int)testPointsFailCount[siteIndex][pinIndex][C], (unsigned int)testPointsFailCount[siteIndex][pinIndex][D]);
                break;
            case 6: // 6 test points
                hsioCtrl->HsioWrite(SEMFLCIX, tch, (unsigned int)6, "w SEMFLCIX.%d %08x");
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
                testPointsFailCount[siteIndex][pinIndex][A] = iVal;
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
                testPointsFailCount[siteIndex][pinIndex][B] = iVal;
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);
                testPointsFailCount[siteIndex][pinIndex][E] = iVal; // doc 1: SD FPGA DOC #904-0048-00, Rev 11.01
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);      //        page 84/279. Section 1.14 EyeMask Control
                testPointsFailCount[siteIndex][pinIndex][C] = iVal; // doc 2: SERDES Pattern and BIST Use Models Revison 0.23
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);      //        page 14/27.. Section 5.2.1
                testPointsFailCount[siteIndex][pinIndex][D] = iVal; // doc 1 and 2's 6pt Eye Measure points map in
                hsioCtrl->HsioRead(SEMFLCDA, tch, iVal);      // following order:
                testPointsFailCount[siteIndex][pinIndex][F] = iVal; // doc1:A->doc2:A, B->B, C->E, D->C, E->D, F->F
                TR_DEBUG8 (EV_HSIO_DEBUG, BIT_2, 0, "HsioUtilities::readBitErrorCnt(site:%d, pins = %d, BER[A]:%d [B]:%d [C]:%d [D]:%d [E]:%d [F]:%d",
                            siteIndex, pinIndex,
                           (unsigned int)testPointsFailCount[siteIndex][pinIndex][A], (unsigned int)testPointsFailCount[siteIndex][pinIndex][B],
                           (unsigned int)testPointsFailCount[siteIndex][pinIndex][C], (unsigned int)testPointsFailCount[siteIndex][pinIndex][D],
                           (unsigned int)testPointsFailCount[siteIndex][pinIndex][E], (unsigned int)testPointsFailCount[siteIndex][pinIndex][F]);
                break;
            default:
                UTL_ReportError (UTL_ERR_INTERNAL, "readBitErrorCnt: internal error: Only support 2, 4, 6 mode EYE mask", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }

    TR_DEBUG3 (EV_HSIO_DEBUG, BIT_2, 0, "Exit  HsioUtilities::readBitErrorCnt(pins = %d, testPointsFailCount[s1][pin:0][A] = %d [s1][pin:0][B]:%d..",
                pins.GetPgid (), (unsigned int)testPointsFailCount[SITE_1][0][A], (unsigned int)testPointsFailCount[SITE_1][0][B]);
    return status;
}

// ---------------------------------------------------------------------------

