#include "FXCPM.h"
#include <EVm_Exception.h>
#include <FXInstrumentShadow.h>

const address_t FXCPM::MAX_CPM_BUFFER_SIZE = 4 * 1024; // in vectors
const unsigned char FXCPM::TSET_INDEX_MASK = 0x3F; // 6 bits
const unsigned char FXCPM::PIN_DATA_MASK = 0x3F; // 6 bits

const int32 FXCPM::OPCODE_MASK[OPCODE_LAST] = {
    0xFFFF,    //    OPCODE_NOP
    0x0000,    //    OPCODE_LCNT,  CX digital instruction, supported by substitution
    0x0000,    //    OPCODE_ENDL,  CX digital instruction, supported by substitution
    0x3006,  //    OPCODE_JMP
    0x3006,  //    OPCODE_CJMP
    0x3006,  //    OPCODE_JSR
    0x3006,  //    OPCODE_CJSR
    0x3006,  //    OPCODE_RTN
    0x3006,  //    OPCODE_CRTN
    0x0070,  //    OPCODE_HALT, CX digital instruction, no actual opcode, supported by substitution as MODE STOP
    0x0000,  //    OPCODE_CWAIT,  CX digital instruction, not supported ???
    0x0008,  //    OPCODE_REP

    0x0000,  //    OPCODE_KA, CX digital instruction, supported by sequence table
    0x0000,  //    OPCODE_RCODE, CX digital instruction, supported by conversion tool

    0x0000,  //    OPCODE_LWAL
    0x0000,  //    OPCODE_LWAH
    0x0000,  //    OPCODE_LWLH
    0x0000,  //    OPCODE_LWLL

    0x0000,  //    OPCODE_LSAL
    0x0000,  //    OPCODE_LSAH
    0x0000,  //    OPCODE_LSLH
    0x0000,  //    OPCODE_LSLL

    0x0000,  //    OPCODE_JMPI, CX digital instruction, not supported ???
    0x3006,  //    OPCODE_JSRI
    0x3006,  //    OPCODE_CJSRI
    0x0000,  //    OPCODE_FAIL, no actual opcode, supported by substitution as MODE STOP FAIL
    0x1001,  //    OPCODE_COND, 
    0x0180,  //    OPCODE_LCN1
    0x0280,  //    OPCODE_LCN2
    0x0480,  //    OPCODE_LCN3
    0x0880,  //    OPCODE_LCN4
    0x0180,  //    OPCODE_DCN1
    0x0280,  //    OPCODE_DCN2
    0x0480,  //    OPCODE_DCN3
    0x0880,  //    OPCODE_DCN4

    0x0070,  //    OPCODE_FLAG  // internal FX1 digital opcode
    0x0070,  //    OPCODE_MODE  // internal FX1 digital opcode

    0x0000,	 //		OPCODE_LDA   // internal FX1 digital DPM opcode
    0x0000,  //		OPCODE_SDP   // internal FX1 digital DPM opcode
    0x0000,  //		OPCODE_LLA   // internal FX1 digital DPM opcode

    0x0000,  //		OPCODE_ENDL1 // no actual opcode, supported by substitution CJMP+DNC1
    0x0000,  //		OPCODE_ENDL2 // no actual opcode, supported by substitution CJMP+DNC2
    0x0000,  //		OPCODE_ENDL3 // no actual opcode, supported by substitution CJMP+DNC3
    0x0000,  //		OPCODE_ENDL4 // no actual opcode, supported by substitution CJMP+DNC4

    0x0180,  //     OPCODE_LCR1
    0x0280,  //     OPCODE_LCR2
    0x0480,  //     OPCODE_LCR3
    0x0880   //     OPCODE_LCR4
};

const int32 FXCPM::OPCODE_VALUE[OPCODE_LAST] = {
    0x0000,  //    OPCODE_NOP,
    0x0000,  //    OPCODE_LCNT, CX digital instruction, supported by substitution as LCNx
    0x0000,  //    OPCODE_ENDL, CX digital instruction, supported by substitution as CJMP + DCNx
    0x2004,  //    OPCODE_JMP,
    0x0004,  //    OPCODE_CJMP,
    0x2006,  //    OPCODE_JSR,
    0x0006,  //    OPCODE_CJSR,
    0x3000,  //    OPCODE_RTN,
    0x1000,  //    OPCODE_CRTN,
    0x0000,  //    OPCODE_HALT, CX digital instruction, no actual opcode, supported by substitution as MODE STOP
    0x0000,  //    OPCODE_CWAIT, CX digital instruction, not supported
    0x0008,  //    OPCODE_REP,

    0x0000,  //    OPCODE_KA, CX digital instruction, supported by sequence table
    0x0000,  //    OPCODE_RCODE, CX digital instruction, supported by conversion tool

    0x0000,  //    OPCODE_LWAL,
    0x0000,  //    OPCODE_LWAH,
    0x0000,  //    OPCODE_LWLH,
    0x0000,  //    OPCODE_LWLL,

    0x0000,  //    OPCODE_LSAL,
    0x0000,  //    OPCODE_LSAH,
    0x0000,  //    OPCODE_LSLH,
    0x0000,  //    OPCODE_LSLL,

    0x0000,  //    OPCODE_JMPI, CX digital instruction, not supported ???
    0x3006,  //    OPCODE_JSRI,
    0x1006,  //    OPCODE_CJSRI,
    0x0000,  //    OPCODE_FAIL, no actual opcode, supported by substitution as MODE STOP FAIL
    0x0001,  //    OPCODE_COND,
    0x0180,  //    OPCODE_LCN1,
    0x0280,  //    OPCODE_LCN2,
    0x0480,  //    OPCODE_LCN3,
    0x0880,  //    OPCODE_LCN4,
    0x0100,  //    OPCODE_DCN1,
    0x0200,  //    OPCODE_DCN2,
    0x0400,  //    OPCODE_DCN3,
    0x0800,  //    OPCODE_DCN4,

	0x0020,  //    OPCODE_FLAG, // internal FX1 digital opcode
    0x0040,  //    OPCODE_MODE, // internal FX1 digital opcode

    0x0000,	 //		OPCODE_LDA   internal FX1 digital DPM opcode
    0x0000,  //		OPCODE_SDP   internal FX1 digital DPM opcode
    0x0000,  //		OPCODE_LLA   internal FX1 digital DPM opcode

    0x0000,  //		OPCODE_ENDL1 // no actual opcode, supported by substitution CJMP+DNC1
    0x0000,  //		OPCODE_ENDL2 // no actual opcode, supported by substitution CJMP+DNC2
    0x0000,  //		OPCODE_ENDL3 // no actual opcode, supported by substitution CJMP+DNC3
    0x0000,  //		OPCODE_ENDL4 // no actual opcode, supported by substitution CJMP+DNC4

    0x0180,  //    OPCODE_LCR1,
    0x0280,  //    OPCODE_LCR2,
    0x0480,  //    OPCODE_LCR3,
    0x0880   //    OPCODE_LCR4,
};

const int32 FXCPM::COND_ARG_DATA[CONDARG_LAST] = {
    0x0000,  // CONDARG_NONE = 0x00, // default cond arg;
    0x0000,  // CONDARG_TR == CONDARG_TRUE
    0x0000,  // CONDARG_AF, not supported
    0x0000,     // CONDARG_C1, CX digital condition, supported by conversion tool
    0x0000,     // CONDARG_C2, CX digital condition, supported by conversion tool
    0x0000,     // CONDARG_DM, CX digital condition, supported by conversion tool
    0x0000,     // CONDARG_DG, CX digital condition, supported by conversion tool
    0x0000,     // CONDARG_WG, CX digital condition, supported by conversion tool
    0x0000,     // CONDARG_SM, CX digital condition, supported by conversion tool
    0x0000,     // CONDARG_PF, CX digital condition, supported by conversion tool
    0x0000,     // CONDARG_SDM, CX digital condition, supported by conversion tool
    0x0000,     // CONDARG_PP, // PROM-Programming pulse in-progress, MTEST_DUTIO_DD1 condition, not supported
    0x0000,     // CONDARG_PI, // PMU-Integrating current measurement in-progress, MTEST_DUTIO_DD1 condition, not supported
    0x0000,     // CONDARG_AA, // Analog-Acquisition sampling burst in-progress, MTEST_DUTIO_DD1 condition, not supported
    0x0000,     // CONDARG_PA, // PDM-Acquisition count burst in-progress, MTEST_DUTIO_DD1 condition, not supported
    0x0004,  // CONDARG_NZC1,
    0x0005,  // CONDARG_NZC2,
    0x0006,  // CONDARG_NZC3,
    0x0007,  // CONDARG_NZC4,
    0x000F,  // CONDARG_GF, GFLAG
    0x000C,  // CONDARG_F1,
    0x000D,  // CONDARG_F2,
    0x000E,  // CONDARG_F3,
    0x0002,  // CONDARG_FAIL,
    0x0008,  // CONDARG_S1, CONDARG_CONT, HFi equivalent is CONT
    0x0003,  // CONDARG_PASS,
    0x000A,  // CONDARG_SEQF
    0x0100   // CONDARG_FALSE
};

const int32 FXCPM::COND_ARG_DATA_INVERT = 0x00000100;

const unsigned char FXCPM::WAVE_OPCODE_MASK = 0x07;
const unsigned char FXCPM::WAVE_OPCODE_TO_DATA[WTC_LAST] = {
    0x00, // WTC_HOLD
    0x01, // WTC_NEXT
    0x02  //WTC_START
    // need shift ??
};

const unsigned char FXCPM::WAVE_REGSEND_SHIFT = 4;
const unsigned char FXCPM::WAVE_CAPTURE_SHIFT = 0;

const unsigned char FXCPM::SYNC_TRIGGER_BIT = 0x08;
const unsigned char FXCPM::SYNC_TRIGGER_MASK = 0x08;

const unsigned char FXCPM::RESYNC_BIT = 0x80;
const unsigned char FXCPM::RESYNC_MASK = 0x80;

const int32 FXCPM::FLAG_F1_STATE_BIT = 0x0001;
const int32 FXCPM::FLAG_F1_RW_BIT    = 0x0002;
const int32 FXCPM::FLAG_F2_STATE_BIT = 0x0004;
const int32 FXCPM::FLAG_F2_RW_BIT    = 0x0008;
const int32 FXCPM::FLAG_F3_STATE_BIT = 0x0010;
const int32 FXCPM::FLAG_F3_RW_BIT    = 0x0020;
const int32 FXCPM::FLAG_NS_STATE_BIT = 0x0040;  // not used in FX1 ??
const int32 FXCPM::FLAG_NS_RW_BIT    = 0x0080;  // not used in FX1 ??
const int32 FXCPM::FLAG_S1_STATE_BIT = 0x0100;  // CONT in HFi
const int32 FXCPM::FLAG_S1_RW_BIT    = 0x0200;  // CONT in HFi
const int32 FXCPM::FLAG_GF_STATE_BIT = 0x0400;
const int32 FXCPM::FLAG_GF_RW_BIT    = 0x0800;
const int32 FXCPM::FLAG_SF_STATE_BIT = 0x1000;  // not used in FX1 ??
const int32 FXCPM::FLAG_SF_RW_BIT    = 0x2000;  // not used in FX1 ??

const int32 FXCPM::MODE_TM_STATE_BIT  = 0x0040;  // Track mode, not used in FX1??
const int32 FXCPM::MODE_TM_RW_BIT     = 0x0080;  // Track mode, not used in FX1??
const int32 FXCPM::MODE_TCI_STATE_BIT = 0x0010;
const int32 FXCPM::MODE_TCI_RW_BIT    = 0x0020;
const int32 FXCPM::MODE_IF_STATE_BIT  = 0x0100;
const int32 FXCPM::MODE_IF_RW_BIT     = 0x0200;
const int32 FXCPM::MODE_SF_STATE_BIT  = 0x4000; // STOPF
const int32 FXCPM::MODE_ST_STATE_BIT  = 0x8000; // STOP

const int32 FXCPM::LDA_OPCODE_BIT = 0x80000000;
const int32 FXCPM::LLA_OPCODE_BIT = 0x20000000;
const int32 FXCPM::SDP_OPCODE_BIT = 0x40000000;
const int32 FXCPM::DPM_ADDR_MASK  = 0x0FFFFFFF;

const int32 FXCPM::KA_START_ADDR =  MSD_KA_SWITCH_ADDR;

FXCPM& MsdCPM()
{
    FXCPM* cpm = fx_inst_shadow().CPM();
    if (!cpm) {
        throw base_msd_exception("Can not access CPM memory manager.", __FILE__, __LINE__);
    }
    return *cpm;
}

FXCPM::FXCPM()
    : FXPatternMem(), m_cpmBuffer(NULL), m_sourceSelectFACPM(0), m_sourceSelectTSCLTSA(0),
    m_useDPMData(false), m_sourceSelectMode(2), m_igenAddrShift(0), m_apginsUsed(false)
{    
    // this call is required for proper memory manager initialization
    InitHeap(MSD_CPM_SIZE);
}


const int FXCPM::Load   ( address_t addr, int count, register_t data[] )
{
    //Note: must use read-modify-write for the first and last vectors
    if (count == 0 || NULL == data) 
        return 0;

    FXCPMVectorBuffer& cpmData = *((FXCPMVectorBuffer*) data);

    if ((addr & 0x03) && !m_disableReadModifyWrite) {
        // Read and patch data for the first block
        ReadAndPatchFirstRec(addr, count, cpmData);
    }

    if (((addr + count) & 0x03) && !m_disableReadModifyWrite) {
        // Read and patch data for the last block
        ReadAndPatchLastRec(addr, count, cpmData);
    }

    // Now write the data to hardware
    address_t recCount = (((addr & 0x03) + count - 1) >> 2) + 1;

    SetAutoIncrementEnabled(true);
    try {
        WriteTSetRegisterBlock(addr, count, cpmData);
    
        int chanIndex;
        int numChannels = NumChannels();
        for (chanIndex = 0; chanIndex < numChannels; chanIndex++) {
            WritePinDataRegisterBlock(addr, m_chanMap[chanIndex], chanIndex, count, cpmData);
        }
    
        int numCtlPatgens = NumCtlPatgens();
        for (int ctlPatgenIndex = 0; ctlPatgenIndex < numCtlPatgens; ctlPatgenIndex++) {
            WriteCTCCONRegisterBlock(addr, m_ctlPatgenMap[ctlPatgenIndex] << 4, ctlPatgenIndex, count, cpmData);
        }

        if (m_apginsUsed) {
            int numChanPatgens = NumChanPatgens();
            for (int chanPatgenIndex = 0; chanPatgenIndex < numChanPatgens; chanPatgenIndex++) {
                WriteAPGINSRegisterBlock(addr, m_chanPatgenMap[chanPatgenIndex] << 2, chanPatgenIndex, count, cpmData);
            }
            m_apginsUsed = false;
        }

        if (m_execMode == MSD_PATTERN_EXEC_DVM) {
            WriteMainOpcodeBlockDVM(addr, count, cpmData);
            WriteDPMOpcodeBlockDVM(addr, count, cpmData);
        }
        else {
            WriteMainOpcodeBlock(addr, count, cpmData);
            WriteDPMOpcodeBlock(addr, count, cpmData);
        }
    }
    catch (...) {
        SetAutoIncrementEnabled(false);
        throw ;
    }
    SetAutoIncrementEnabled(false);

    return recCount * 4;
}

const int FXCPM::UnLoad ( address_t addr, int count, register_t data[] )
{
    if (count == 0 || NULL == data) 
        return 0;

    int chanIndex;
    int numChannels = NumChannels();
    FXCPMVectorBuffer& cpmData = *((FXCPMVectorBuffer*) data);
    address_t physStartAddr;

    // Now read the data from hardware
    physStartAddr = addr & 0xFFFFFFFC;
    address_t recCount = (((addr & 0x03) + count - 1) >> 2) + 1;

    SetAutoIncrementEnabled(false);
    ReadTSetRegisterBlock(addr, count, cpmData);

    for (chanIndex = 0; chanIndex < numChannels; chanIndex++) {
        ReadPinDataRegisterBlock(addr, m_chanMap[chanIndex], chanIndex, count, cpmData);
    }

    ReadMainOpcodeBlock(addr, count, cpmData);

    ReadDPMOpcodeBlock(addr, count, cpmData);

    return 0;
}

const short FXCPM::GetWidth ( void ) const
{
    //TO DO: implement FXCPM::GetWidth
    return 16;
}

void FXCPM::FlushBuffer()
{
    if (m_bufferSize == 0 || NULL == m_cpmBuffer) 
        return;    

    // Write to hardware vectors from the start address (not necessarily the beginning of the buffer)
    // up to, but not including m_currentByte. 
    // User is expected to call IncVector before calling FlushBuffer
    address_t vectorsToWrite = m_CurAddr - m_startAddr;
    Load(m_startAddr, vectorsToWrite, (register_t*)m_cpmBuffer);

    m_startAddr += vectorsToWrite;
}


void FXCPM::FreeBuffer()
{
    if (m_cpmBuffer) 
        delete m_cpmBuffer;
    m_cpmBuffer = NULL;
    m_bufferSize = 0;
    m_startAddr = INVALID_ADDR;
    m_CurAddr = INVALID_ADDR;
}


void FXCPM::ReadAndPatchFirstRec(address_t addr, int count, FXCPMVectorBuffer& cpmData)
{
    FXCPMVectorBuffer* oldFirstRec = new FXCPMVectorBuffer(1, NumChannels(), NumCtlPatgens(), NumChanPatgens());

    address_t physStartAddr = addr & 0xFFFFFFFC;
    UnLoad(physStartAddr, 4, (register_t*)oldFirstRec);
    address_t recIndex = 0;
    int numChannels = NumChannels();

    for (int i = 0; i < (int)(addr - physStartAddr); i++) {
        cpmData.TSCLTSA(0).as_char[ByteIndex(i)] = oldFirstRec->TSCLTSA(0).as_char[ByteIndex(i)];
        for (int chanIndex = 0; chanIndex < numChannels; chanIndex++) 
            cpmData.FACPM(0,chanIndex).as_char[ByteIndex(i)] = oldFirstRec->FACPM(0,chanIndex).as_char[ByteIndex(i)];
    }
    delete oldFirstRec;
}

void FXCPM::ReadAndPatchLastRec(address_t addr, int count, FXCPMVectorBuffer& cpmData)
{
    FXCPMVectorBuffer* oldLastRec = new FXCPMVectorBuffer(1, NumChannels(), NumCtlPatgens(), NumChanPatgens());
    address_t physStartAddr = (addr + count) & 0xFFFFFFFC;
    UnLoad(physStartAddr, 4, (register_t*)oldLastRec);
    address_t recAddr = count - 1;
    int numChannels = NumChannels();

    for (int i = (addr + count) & 0x03; i < 4; i++) {
        cpmData.TSCLTSA(recAddr).as_char[ByteIndex(i)] = oldLastRec->TSCLTSA(0).as_char[ByteIndex(i)];
        for (int chanIndex = 0; chanIndex < numChannels; chanIndex++) 
            cpmData.FACPM(recAddr,chanIndex).as_char[ByteIndex(i)] = oldLastRec->FACPM(0,chanIndex).as_char[ByteIndex(i)];
    }
    delete oldLastRec;
}

void FXCPM::WriteTSetRegisterBlock(address_t addr, address_t count, FXCPMVectorBuffer& cpmData)
{
    // TSet data is adressed by vector address, but can be written only in packs of 4 vectors
    address_t physStartAddr = FirstRecordAddress(addr);
    address_t lastRecAddr = LastRecordAddress(addr, count); // last address in the last 4-vector record
    int numberOfWrites;
    if (m_autoIncrementEnabled) 
        numberOfWrites = (lastRecAddr - physStartAddr + 1) / 4 + 1;
    else
        numberOfWrites = (lastRecAddr - physStartAddr + 1) / 2;
    
    msd_start_block_write(numberOfWrites);
        if (m_autoIncrementEnabled)
            WriteTSetAddressPtr(physStartAddr);
    
        for (addr = physStartAddr; addr <= lastRecAddr; addr+=4) {
            if (!m_autoIncrementEnabled)
                WriteTSetAddressPtr(addr);
            WriteTSetRegister(cpmData.TSCLTSA(addr).as_int32);
    	}
    msd_execute_block_write();
}

void FXCPM::ReadTSetRegisterBlock(address_t addr, address_t count, FXCPMVectorBuffer& cpmData)
{
    // TSet data is adressed by vector address, but can be written only in packs of 4 vectors
    address_t physStartAddr = FirstRecordAddress(addr);
    address_t lastRecAddr = LastRecordAddress(addr, count); // last address in the last 4-vector record
    if (m_autoIncrementEnabled) 
        WriteTSetAddressPtr(physStartAddr);
    for (addr = physStartAddr; addr <= lastRecAddr; addr+=4) {
        if (!m_autoIncrementEnabled) 
            WriteTSetAddressPtr(addr);
        cpmData.TSCLTSA(addr).as_int32 = ReadTSetRegister();
	}
}

void FXCPM::WriteCTCCONRegisterBlock(address_t addr, int ctlPatgenChan, int ctlPatgenIndex, address_t count, FXCPMVectorBuffer& cpmData)
{
    EV_Pgid chanPgid = EVm_ChannelToPgid(ctlPatgenChan);
    address_t physStartAddr = FirstRecordAddress(addr); // first address in the first 4-vector record (word)
    address_t lastRecAddr = LastRecordAddress(addr, count); // last address in the last 4-vector record
    int numberOfWrites;
    if (m_autoIncrementEnabled) 
        numberOfWrites = (lastRecAddr - physStartAddr + 1) / 4 + 1;
    else
        numberOfWrites = (lastRecAddr - physStartAddr + 1) / 2;

    msd_start_block_write(numberOfWrites);

        if (m_autoIncrementEnabled) 
            WriteCTCCONAddressPtr(physStartAddr);
    	for (addr = physStartAddr; addr <= lastRecAddr; addr+=4 /* skip the whole 4-vector record */) {
            if (!m_autoIncrementEnabled) 
                WriteCTCCONAddressPtr(addr);
            WriteCTCCONRegister(chanPgid, cpmData.CTCCON(addr, ctlPatgenIndex).as_int32);
    	}
    msd_execute_block_write();
}

void FXCPM::WriteAPGINSRegisterBlock(address_t addr, int chanPatgenChan, int chanPatgenIndex, address_t count, FXCPMVectorBuffer& cpmData)
{
    EV_Pgid chanPgid = EVm_ChannelToPgid(chanPatgenChan);
    address_t physStartAddr = addr & 0xFFFFFFFE; // first address in the first 2-vector record (word)
    address_t lastRecAddr = ((addr + count - 1) | 0x01); // last address in the last 2-vector record
    int numberOfWrites = (lastRecAddr - physStartAddr + 1) / 2;
    /* no autoincrement for now
    if (m_autoIncrementEnabled) 
        numberOfWrites = count * 2; //(lastRecAddr - physStartAddr + 1) / 4 + 1;
    else
        numberOfWrites = (lastRecAddr - physStartAddr + 1) / 2;
    */
    msd_start_block_write(numberOfWrites);

//        if (m_autoIncrementEnabled) 
//            WriteCTCCONAddressPtr(physStartAddr);
    	for (addr = physStartAddr; addr <= lastRecAddr; addr += 2 /* skip the whole 4-vector record */) {
//            if (!m_autoIncrementEnabled) 
            WriteAPGINSAddressPtr(addr);
            WriteAPGINSRegister(chanPgid, cpmData.APGINS(addr, chanPatgenIndex).as_int32);
    	}
    msd_execute_block_write();
}

void FXCPM::WritePinDataRegisterBlock(address_t addr, int chan, int chanIndex, address_t count, FXCPMVectorBuffer& cpmData)
{
    EV_Pgid chanPgid = EVm_ChannelToPgid(chan);
    address_t physStartAddr = FirstRecordAddress(addr); // first address in the first 4-vector record (word)
    address_t lastRecAddr = LastRecordAddress(addr, count); // last address in the last 4-vector record
    int numberOfWrites;
    if (m_autoIncrementEnabled) 
        numberOfWrites = (lastRecAddr - physStartAddr + 1) / 4 + 1;
    else
        numberOfWrites = (lastRecAddr - physStartAddr + 1) / 2;

    msd_start_block_write(numberOfWrites);
        if (m_autoIncrementEnabled) 
            WritePinDataAddressPtr(physStartAddr);
    	for (addr = physStartAddr; addr <= lastRecAddr; addr+=4 /* skip the whole 4-vector record */) {
            if (!m_autoIncrementEnabled) 
                WritePinDataAddressPtr(addr);
            WritePinDataRegister(chanPgid, chan, cpmData.FACPM(addr, chanIndex).as_int32);
    	}
    msd_execute_block_write();
}

void FXCPM::ReadPinDataRegisterBlock(address_t addr, int chan, int chanIndex, address_t count, FXCPMVectorBuffer& cpmData)
{
    EV_Pgid chanPgid = EVm_ChannelToPgid(chan);
    address_t physStartAddr = FirstRecordAddress(addr);
    address_t lastRecAddr = LastRecordAddress(addr, count);  // last address in the last 4-vector record

    if (m_autoIncrementEnabled) 
        WritePinDataAddressPtr(physStartAddr);
    for (addr = physStartAddr; addr <= lastRecAddr; addr+=4 /* skip the whole 4-vector record */) {
        if (!m_autoIncrementEnabled) 
            WritePinDataAddressPtr(addr);
        cpmData.FACPM(addr,chanIndex).as_int32 = ReadPinDataRegister(chanPgid, chan);
    }
}

void FXCPM::WriteMainOpcodeBlock(address_t startAddr, address_t count, FXCPMVectorBuffer& cpmData)
{
    int numberOfWrites;
    if (m_autoIncrementEnabled) {
        numberOfWrites = 2 * count + 2;
        msd_start_block_write(numberOfWrites);
            WriteMainOpcodeAddressPtr(startAddr);
            for (address_t addr = startAddr; addr < startAddr + count; addr++) {
                WriteMainOpcodeRegister(cpmData.IGINS(addr));
            }

            WriteMainOpcodeAddressPtr(startAddr);
            for (address_t addr = startAddr; addr < startAddr + count; addr++) {
                WriteMainOpcodeDataRegister(cpmData.IGDAT(addr));
            }
        msd_execute_block_write();
    }
    else {
        numberOfWrites = 3 * count;

        msd_start_block_write(numberOfWrites);
            for (address_t addr = startAddr; addr < startAddr + count; addr++) {
                WriteMainOpcodeAddressPtr(addr);
                WriteMainOpcodeRegister(cpmData.IGINS(addr));
                WriteMainOpcodeDataRegister(cpmData.IGDAT(addr));
            }
        msd_execute_block_write();
    }
}

void FXCPM::WriteMainOpcodeBlockDVM(address_t startAddr, address_t count, FXCPMVectorBuffer& cpmData)
{
    int numberOfWrites;
    if (m_autoIncrementEnabled) {
        numberOfWrites = count + 2;
        msd_start_block_write(numberOfWrites);
            WriteMainOpcodeAddressPtr(startAddr >> 1);
            for (address_t addr = startAddr >> 1; addr < ((startAddr + count) >> 1); addr++) {
                WriteMainOpcodeRegister(cpmData.IGINS(addr));
            }
            if (count & 0x01) 
                WriteMainOpcodeRegister(FXCPM::OPCODE_VALUE[OPCODE_NOP]);
            

            WriteMainOpcodeAddressPtr(startAddr >> 1);
            for (address_t addr = startAddr >> 1; addr < ((startAddr + count) >> 1); addr++) {
                WriteMainOpcodeDataRegister(cpmData.IGDAT(addr));
            }
            if (count & 0x01) 
                WriteMainOpcodeDataRegister(0);
        msd_execute_block_write();
    }
    else {
        numberOfWrites = 3 * (count >> 1);

        msd_start_block_write(numberOfWrites);
            for (address_t addr = startAddr >> 1; addr < ((startAddr + count) >> 1); addr++) {
                WriteMainOpcodeAddressPtr(addr);
                WriteMainOpcodeRegister(cpmData.IGINS(addr));
                WriteMainOpcodeDataRegister(cpmData.IGDAT(addr));
            }
            if (count & 0x01) {
                WriteMainOpcodeAddressPtr((startAddr + count) >> 1);
                WriteMainOpcodeRegister(FXCPM::OPCODE_VALUE[OPCODE_NOP]);
                WriteMainOpcodeDataRegister(0);
            }
        msd_execute_block_write();
    }
}

void FXCPM::ReadMainOpcodeBlock(address_t startAddr, address_t count, FXCPMVectorBuffer& cpmData)
{
    for (address_t addr = startAddr; addr < startAddr + count; addr++) {
        WriteMainOpcodeAddressPtr(addr);
        cpmData.IGINS(addr) = ReadMainOpcodeRegister();
        cpmData.IGDAT(addr) = ReadMainOpcodeDataRegister();
    }
}

void FXCPM::WriteDPMOpcodeBlock(address_t startAddr, address_t count, FXCPMVectorBuffer& cpmData)
{
    int numberOfWrites = 2 * count;

    msd_start_block_write(numberOfWrites);
        for (address_t addr = startAddr; addr < startAddr + count; addr++) {
            WriteDPMOpcodeAddressPtr(addr);
            WriteDPMOpcodeRegister(cpmData.DPACM(addr));
        }
    msd_execute_block_write();
}

void FXCPM::WriteDPMOpcodeBlockDVM(address_t startAddr, address_t count, FXCPMVectorBuffer& cpmData)
{
    int numberOfWrites;
    if (m_autoIncrementEnabled) {
        numberOfWrites = count + 2;
        msd_start_block_write(numberOfWrites);
	WriteDPMOpcodeAddressPtr(startAddr);
	for (address_t addr = startAddr >> 1; addr < ((startAddr + count + 1) >> 1); addr++) {
	    WriteDPMOpcodeRegister(cpmData.DPACM(addr));
	    WriteDPMOpcodeRegister(0);
	}
        msd_execute_block_write();
    }
    else {
        numberOfWrites = 4 * ((count + 1) >> 1);
        msd_start_block_write(numberOfWrites);
	for (address_t addr = startAddr >> 1; addr < ((startAddr + count + 1) >> 1); addr++) {
	    WriteDPMOpcodeAddressPtr(addr * 2);
	    WriteDPMOpcodeRegister(cpmData.DPACM(addr));
	    WriteDPMOpcodeAddressPtr(addr * 2 + 1);
	    WriteDPMOpcodeRegister(0);
	}
        msd_execute_block_write();
    }
}

void FXCPM::ReadDPMOpcodeBlock(address_t startAddr, address_t count, FXCPMVectorBuffer& cpmData)
{
    for (address_t addr = startAddr; addr < startAddr + count; addr++) {
        WriteDPMOpcodeAddressPtr(addr);
        cpmData.DPACM(addr) = ReadDPMOpcodeRegister();
    }
}

void FXCPM::IntSetOpcode(OpCodeType opCode, CondArgType condArg, int32 operand)
{
    if (IsDPMOpcode(opCode)) {
        IntSetDPMOpcode(opCode, operand);
    }
    else {
		if (OpcodeNeedsSubstitution(opCode))
			SubstituteOpcode(opCode, condArg, operand);
		else {
			IntSetMainOpcode(opCode);

			if (OpcodeNeedsCondition(opCode)) 
				IntSetCondArg(condArg);
			else if (OpcodeNeedsData(opCode))
				IntSetOpcodeData(operand);
		}
    }
}

void FXCPM::SubstituteOpcode(OpCodeType opCode, CondArgType condArg, int32 operand)
{
    switch (opCode) {
	case OPCODE_LCNT:
		IntSetOpcode(OPCODE_LCN1, condArg, operand);
		break;
	case OPCODE_ENDL:
	case OPCODE_ENDL1:
		IntSetOpcode(OPCODE_CJMP, condArg, operand);
		IntSetOpcode(OPCODE_DCN1, CONDARG_NONE, 0);
		break;
	case OPCODE_ENDL2:
		IntSetOpcode(OPCODE_CJMP, condArg, operand);
		IntSetOpcode(OPCODE_DCN2, CONDARG_NONE, 0);
		break;
	case OPCODE_ENDL3:
		IntSetOpcode(OPCODE_CJMP, condArg, operand);
		IntSetOpcode(OPCODE_DCN3, CONDARG_NONE, 0);
		break;
	case OPCODE_ENDL4:
		IntSetOpcode(OPCODE_CJMP, condArg, operand);
		IntSetOpcode(OPCODE_DCN4, CONDARG_NONE, 0);
		break;
    case OPCODE_HALT: 
		IntSetOpcode(OPCODE_MODE, condArg, MODE_ST_STATE_BIT);
        break;
    case OPCODE_FAIL: 
		IntSetOpcode(OPCODE_MODE, condArg, MODE_SF_STATE_BIT);
        break;
    case OPCODE_KA:
		IntSetOpcode(OPCODE_JMP, condArg, KA_START_ADDR);
        break;
    default:
        IntSetOpcode(opCode, condArg, operand);
    }

}


FXCPMVectorBuffer::FXCPMVectorBuffer(address_t vectorCount, int chanCount, int ctlPatgenCount, int chanPatgenCount)
    : m_chanCount(chanCount), m_offset(0), m_ctlPatgenCount(ctlPatgenCount), m_chanPatgenCount(chanPatgenCount),
	  m_FACPM_Buffer(0), m_TSCLTSA_Buffer(0), m_CTCCON_Buffer(0), m_APGINS_Buffer(0), 
	  m_IGINS_Buffer(0), m_IGDAT_Buffer(0), m_DPACM_Buffer(0)
{
	if (0 == m_chanCount)
		throw base_msd_exception("Invalid number of channels (0) in creating CPMVector buffer", __FILE__, __LINE__);

	if (0 == m_ctlPatgenCount)
		throw base_msd_exception("Invalid number of control PatGens (0) in creating CPMVector buffer", __FILE__, __LINE__);

    if (0 == m_chanPatgenCount)
        throw base_msd_exception("Invalid number of channel PatGens (0) in creating CPMVector buffer", __FILE__, __LINE__);

    vectorCount = (vectorCount | 0x03) + 1; // make sure size is a multiple of 4
    m_recCount = vectorCount >> 2;
	if (0 == m_recCount)
		throw base_msd_exception("Invalid number of records (0) in creating CPMVector buffer", __FILE__, __LINE__);

	try {
		m_FACPM_Buffer = new PatternMemRegister[m_recCount * chanCount];
		memset(m_FACPM_Buffer, 0, m_recCount * chanCount * sizeof(PatternMemRegister));

		m_TSCLTSA_Buffer = new PatternMemRegister[m_recCount];
		memset(m_TSCLTSA_Buffer, 0, m_recCount * sizeof(PatternMemRegister));

		m_CTCCON_Buffer = new PatternMemRegister[m_recCount * m_ctlPatgenCount];
		memset(m_CTCCON_Buffer, 0, m_recCount * m_ctlPatgenCount * sizeof(PatternMemRegister));

        // APGINS is one location for 2 vectors, needs twice the space of FACPM
        m_APGINS_Buffer = new PatternMemRegister[m_recCount * m_chanPatgenCount * 2]; 
        memset(m_APGINS_Buffer, 0, m_recCount * m_chanPatgenCount * sizeof(PatternMemRegister) * 2);

		m_IGINS_Buffer = new int32[m_recCount << 2];
		memset(m_IGINS_Buffer, 0, (m_recCount << 2) * sizeof(int32));
		m_IGDAT_Buffer = new int32[m_recCount << 2];
		memset(m_IGDAT_Buffer, 0, (m_recCount << 2) * sizeof(int32));
		m_DPACM_Buffer = new int32[m_recCount << 2];
		memset(m_DPACM_Buffer, 0, (m_recCount << 2) * sizeof(int32));
	}
	catch (...) {
		if (m_FACPM_Buffer) 
			delete[] m_FACPM_Buffer;
		if (m_TSCLTSA_Buffer) 
			delete[] m_TSCLTSA_Buffer;
		if (m_CTCCON_Buffer) 
			delete[] m_CTCCON_Buffer;
        if (m_APGINS_Buffer) 
            delete[] m_APGINS_Buffer;
		if (m_IGINS_Buffer) 
			delete[] m_IGINS_Buffer;
		if (m_IGDAT_Buffer) 
			delete[] m_IGDAT_Buffer;
		if (m_DPACM_Buffer) 
			delete[] m_DPACM_Buffer;
		throw;
	}
}

FXCPMVectorBuffer::~FXCPMVectorBuffer()
{
    if (m_FACPM_Buffer) 
        delete[] m_FACPM_Buffer;
    if (m_TSCLTSA_Buffer) 
        delete[] m_TSCLTSA_Buffer;
    if (m_CTCCON_Buffer) 
        delete[] m_CTCCON_Buffer;
    if (m_APGINS_Buffer) 
        delete[] m_APGINS_Buffer;
    if (m_IGINS_Buffer) 
        delete[] m_IGINS_Buffer;
    if (m_IGDAT_Buffer) 
        delete[] m_IGDAT_Buffer;
    if (m_DPACM_Buffer) 
        delete[] m_DPACM_Buffer;
}
