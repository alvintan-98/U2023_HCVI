#include <FXDPM.h>
#include "msd/etic/FXSys/FXConst.h"


const int FXDPM::REP_COUNT_LSB_MASK = 0x003F; // first 6 bits
const int FXDPM::REP_COUNT_MSB_MASK = 0x07C0; // five bits
const int FXDPM::REP_COUNT_MSB_SHIFT = 6;
const address_t FXDPM::MAX_DPM_BUFFER_SIZE = 64 * 1024;
const int FXDPM::NUM_REPEATS = FX1_MAX_DPM_REPEAT_COUNT + 1;           /* Number of repeats is (2 to the 11th) - 1 */
RepeatLookupRec* FXDPM::REPEAT_LOOKUP_TABLE = (RepeatLookupRec*) 0;

FXDPM* g_DPM = (FXDPM*) 0;

FXDPM& MsdDPM()
{
    if (!g_DPM) {
        g_DPM = CreateDPM();
    }
    return *g_DPM;
}

FXDPM::FXDPM() : FXPatternMem(), m_dpmBuffer(NULL), m_vectorCount(INVALID_ADDR), m_repCountAddrMod(0)
{
    // this call is required for proper memory manager initialization
    InitHeap(MSD_DPM_SIZE);
}

FXDPM::~FXDPM()
{
    FreeBuffer();
}

const int FXDPM::Load   ( address_t addr, int count, register_t data[] )
{
    //Note: must use read-modify-write for the first and last vectors
    if (count == 0 || NULL == data) 
        return 0;

    int chanIndex;
    int numChannels = NumChannels();
    FXDPMVectorBuffer& dpmData = *((FXDPMVectorBuffer*) data);
    address_t physStartAddr;

    if ((addr & 0x03) && !m_disableReadModifyWrite) {
        // Read and patch data for the first block
        ReadAndPatchFirstRec(addr, count, dpmData);
    }

    if (((addr + count) & 0x03) && !m_disableReadModifyWrite) {
        // Read and patch data for the last block
        ReadAndPatchLastRec(addr, count, dpmData);
    }

    // Now write the data to hardware
    physStartAddr = addr & 0xFFFFFFFC;
    address_t recCount = (((addr & 0x03) + count - 1) >> 2) + 1;
    
    SetAutoIncrementEnabled(true);
    try {
        WriteTSetRegisterBlock(physStartAddr, 0, recCount, dpmData);
        WriteRepCountLSBRegisterBlock(physStartAddr, 0, recCount, dpmData);
        WriteRepCountMSBRegisterBlock(physStartAddr, 0, recCount, dpmData);
        
        for (chanIndex = 0; chanIndex < numChannels; chanIndex++)
            WritePinDataRegisterBlock(m_chanMap[chanIndex], chanIndex, physStartAddr, 0, recCount, dpmData);            

        int numCtlPatgens = NumCtlPatgens();
        for (int ctlPatgenIndex = 0; ctlPatgenIndex < numCtlPatgens; ctlPatgenIndex++) {
            WriteDPRECRegisterBlock(m_ctlPatgenMap[ctlPatgenIndex] << 4, ctlPatgenIndex, physStartAddr, 0, recCount, dpmData);
        }
    }
    catch (...) {
        SetAutoIncrementEnabled(false);
        throw ;
    }
    SetAutoIncrementEnabled(false);


    return recCount * 4;
}

const int FXDPM::UnLoad ( address_t addr, int count, register_t data[] )
{
    if (count == 0 || NULL == data) 
        return 0;
    
    int chanIndex;
    int numChannels = NumChannels();
    FXDPMVectorBuffer& dpmData = *((FXDPMVectorBuffer*) data);
    address_t physStartAddr;

    // Now read the data from hardware
    physStartAddr = addr & 0xFFFFFFFC;
    address_t recCount = (((addr & 0x03) + count - 1) >> 2) + 1;
    
    SetAutoIncrementEnabled(false);
    ReadTSetRegisterBlock(physStartAddr, 0, recCount, dpmData);
    ReadRepCountLSBRegisterBlock(physStartAddr, 0, recCount, dpmData);
    ReadRepCountMSBRegisterBlock(physStartAddr, 0, recCount, dpmData);
    
    for (chanIndex = 0; chanIndex < numChannels; chanIndex++)
        ReadPinDataRegisterBlock(m_chanMap[chanIndex], chanIndex, physStartAddr, 0, recCount, dpmData);

    return recCount * 4;
}

const short FXDPM::GetWidth ( void ) const
{
    //TO DO: implement FXDPM::GetWidth
    return 16;
}


void FXDPM::FreeBuffer()
{
    delete m_dpmBuffer;
    m_dpmBuffer = NULL;
    m_bufferSize = 0;
    m_startAddr = INVALID_ADDR;
    m_CurAddr = INVALID_ADDR;
}

void FXDPM::FlushBuffer()
{
    if (m_bufferSize == 0 || NULL == m_dpmBuffer) 
        return;    
    
    // Write to hardware vectors from the start address (not necessarily the beginning of the buffer)
    // up to, but not including m_currentByte. 
    // User is expected to call IncVector before calling FlushBuffer
    address_t vectorsToWrite = m_CurAddr - m_startAddr;
    Load(m_startAddr, vectorsToWrite, (register_t*)m_dpmBuffer);

    //
    //startAddr    currByte
    // |            |
    // xxxxxxxxxxxxx                 
    //---|---|---|---|--
    //              |
    //          new startAddr, currByte
    //
    // the buffer is now "shifted" by the number of full records written
    m_startAddr = m_CurAddr;
}


void FXDPM::WriteTSetRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer)
{
    address_t addr = physStartAddr;

    int numberOfWrites = recCount + 1;
    if (!m_autoIncrementEnabled) 
        throw base_msd_exception("Internal loader error: address auto-increment must be enabled for loading DPM memory.", __FILE__, __LINE__);

    msd_start_block_write(numberOfWrites);

        WriteDPMAddressPtr(addr);
    	for (address_t i = startRec; i < recCount; i++, addr+=4) {
            WriteTSetRegister(dpmBuffer[i].m_TSDLTSA.as_int32);
    	}
    msd_execute_block_write();
}

void FXDPM::ReadTSetRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer)
{
    address_t addr = physStartAddr;
    if (m_autoIncrementEnabled) 
        WriteDPMAddressPtr(addr);
    for (address_t i = startRec; i < recCount; i++, addr+=4) {
        if (!m_autoIncrementEnabled) 
            WriteDPMAddressPtr(addr);
        dpmBuffer[i].m_TSDLTSA.as_int32 = ReadTSetRegister();
    }
}


void FXDPM::WriteRepCountMSBRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer)
{
    if (!m_autoIncrementEnabled) 
        throw base_msd_exception("Internal loader error: address auto-increment must be enabled for loading DPM memory.", __FILE__, __LINE__);

    address_t addr = physStartAddr;
    int numberOfWrites = recCount + 1;
    msd_start_block_write(numberOfWrites);

        WriteDPMAddressPtr(addr);
    	for (address_t i = startRec; i < recCount; i++, addr+=4) {
            WriteRepCountMSBRegister(dpmBuffer[i].m_DPAIM1.as_int32);
    	}
    msd_execute_block_write();
}

void FXDPM::ReadRepCountMSBRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer)
{
    address_t addr = physStartAddr;
    if (m_autoIncrementEnabled) 
        WriteDPMAddressPtr(addr);
    for (address_t i = startRec; i < recCount; i++, addr+=4) {
        if (!m_autoIncrementEnabled) 
            WriteDPMAddressPtr(addr);
        dpmBuffer[i].m_DPAIM1.as_int32 = ReadRepCountMSBRegister();
    }
}


void FXDPM::WriteRepCountLSBRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer)
{
    if (!m_autoIncrementEnabled) 
        throw base_msd_exception("Internal loader error: address auto-increment must be enabled for loading DPM memory.", __FILE__, __LINE__);

    address_t addr = physStartAddr;
    int numberOfWrites = recCount + 1;
    msd_start_block_write(numberOfWrites);

        WriteDPMAddressPtr(addr);
    	for (address_t i = startRec; i < recCount; i++, addr+=4) {
            WriteRepCountLSBRegister(dpmBuffer[i].m_DPAIM0.as_int32);
    	}
    msd_execute_block_write();
}

void FXDPM::ReadRepCountLSBRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer)
{
    address_t addr = physStartAddr;
    if (m_autoIncrementEnabled) 
        WriteDPMAddressPtr(addr);
    for (address_t i = startRec; i < recCount; i++, addr+=4) {
        if (!m_autoIncrementEnabled) 
            WriteDPMAddressPtr(addr);
        dpmBuffer[i].m_DPAIM0.as_int32 = ReadRepCountLSBRegister();
    }
}


void FXDPM::WritePinDataRegisterBlock(int chan, int chanIndex, address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer)
{
    if (!m_autoIncrementEnabled) 
        throw base_msd_exception("Internal loader error: address auto-increment must be enabled for loading DPM memory.",__FILE__, __LINE__);

    EV_Pgid chanPgid = EVm_ChannelToPgid(chan);
    address_t addr = physStartAddr;
    int numberOfWrites = recCount + 1;
    msd_start_block_write(numberOfWrites);

        WriteDPMAddressPtr(addr);
    	for (address_t i = startRec; i < recCount; i++, addr+=4) {
            msd_write_int(FADPM, chanPgid, dpmBuffer[i].m_FADPM[chanIndex].as_int32);
    	}    
     msd_execute_block_write();
}

void FXDPM::ReadPinDataRegisterBlock(int chan, int chanIndex, address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer)
{
    EV_Pgid chanPgid = EVm_ChannelToPgid(chan);
    address_t addr = physStartAddr;
    if (m_autoIncrementEnabled) 
        WriteDPMAddressPtr(addr);
    for (address_t i = startRec; i < recCount; i++, addr+=4) {
        if (!m_autoIncrementEnabled) 
            WriteDPMAddressPtr(addr);
        dpmBuffer[i].m_FADPM[chanIndex].as_int32 = ReadPinDataRegister(chanPgid, chan);
    }
}
                                                                                                          
void FXDPM::WriteDPRECRegisterBlock(int ctlPatgenChan, int ctlPatgenIndex, address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer)
{
    if (!m_autoIncrementEnabled) 
        throw base_msd_exception("Internal loader error: address auto-increment must be enabled for loading DPM memory.",__FILE__, __LINE__);

    EV_Pgid chanPgid = EVm_ChannelToPgid(ctlPatgenChan);
    address_t addr = physStartAddr;
    int numberOfWrites = recCount + 1;
    msd_start_block_write(numberOfWrites);

        WriteDPMAddressPtr(addr);
        for (address_t i = startRec; i < recCount; i++, addr+=4) {
            msd_write_int(DPREC, chanPgid, 0);
        }    
     msd_execute_block_write();
}


void FXDPM::ReadAndPatchFirstRec(address_t addr, int count, FXDPMVectorBuffer& dpmData)
{
    FXDPMVectorBuffer* oldFirstRec = new FXDPMVectorBuffer(1, NumChannels());
    address_t physStartAddr = addr & 0xFFFFFFFC;
    UnLoad(physStartAddr, 4, (register_t*)oldFirstRec);
    address_t recIndex = 0;
    int numChannels = NumChannels();

    for (int i = 0; i < (int)(addr - physStartAddr); i++) {
        dpmData[recIndex].m_TSDLTSA.as_char[ByteIndex(i)] = (*oldFirstRec)[0].m_TSDLTSA.as_char[ByteIndex(i)];
        dpmData[recIndex].m_DPAIM0.as_char[ByteIndex(i)] = (*oldFirstRec)[0].m_DPAIM0.as_char[ByteIndex(i)];
        dpmData[recIndex].m_DPAIM1.as_char[ByteIndex(i)] = (*oldFirstRec)[0].m_DPAIM1.as_char[ByteIndex(i)];
        for (int chanIndex = 0; chanIndex < numChannels; chanIndex++)
            dpmData[recIndex].m_FADPM[chanIndex].as_char[ByteIndex(i)] = (*oldFirstRec)[0].m_FADPM[chanIndex].as_char[ByteIndex(i)];
    }
    delete oldFirstRec;
}

void FXDPM::ReadAndPatchLastRec(address_t addr, int count, FXDPMVectorBuffer& dpmData)
{
    FXDPMVectorBuffer* oldLastRec = new FXDPMVectorBuffer(1, NumChannels());
    address_t physStartAddr = (addr + count) & 0xFFFFFFFC;
    UnLoad(physStartAddr, 4, (register_t*)oldLastRec);
    address_t recIndex = ((addr & 0x03) + count - 1) >> 2;
    int numChannels = NumChannels();

    for (int i = (addr + count) & 0x03; i < 4; i++) {
        dpmData[recIndex].m_TSDLTSA.as_char[ByteIndex(i)] = (*oldLastRec)[0].m_TSDLTSA.as_char[ByteIndex(i)];
        dpmData[recIndex].m_DPAIM0.as_char[ByteIndex(i)] = (*oldLastRec)[0].m_DPAIM0.as_char[ByteIndex(i)];
        dpmData[recIndex].m_DPAIM1.as_char[ByteIndex(i)] = (*oldLastRec)[0].m_DPAIM1.as_char[ByteIndex(i)];
        for (int chanIndex = 0; chanIndex < numChannels; chanIndex++) 
            dpmData[recIndex].m_FADPM[chanIndex].as_char[ByteIndex(i)] = (*oldLastRec)[0].m_FADPM[chanIndex].as_char[ByteIndex(i)];
    }
    delete oldLastRec;
}


FXDPMVectorBuffer::FXDPMVectorBuffer(address_t recCount, int chanCount)
{
    m_chanCount = chanCount;
    m_buffer = new char[RecSize() * recCount];
}

FXDPMVectorBuffer::~FXDPMVectorBuffer()
{
    if (m_buffer) 
        delete[] m_buffer;    
}

FXDPMVectorRec& FXDPMVectorBuffer::operator[](address_t recIndex)
{
    char* recStart = m_buffer + RecSize() * recIndex;
    return *((FXDPMVectorRec*)recStart);
}

