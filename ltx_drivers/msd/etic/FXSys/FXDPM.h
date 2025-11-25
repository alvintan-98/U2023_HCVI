#ifndef FXDPM_H
#define FXDPM_H

#include <FXPatternMem.h>
#include <EVm_Exception.h>
#include "msd/etic/EVm_Trace.h"

class FXDPM;

FXDPM& MsdDPM();

struct FXDPMVectorRec {
    PatternMemRegister m_TSDLTSA;
    PatternMemRegister m_DPAIM0;
    PatternMemRegister m_DPAIM1;
    PatternMemRegister m_FADPM[1];
    static int RecSize(int pinCount) {return sizeof(FXDPMVectorRec) + sizeof(int32)*(pinCount - 1);}
    static FXDPMVectorRec* CreateVectorRec(int pinCount) {return (FXDPMVectorRec*)(new char[RecSize(pinCount)]);}
};

class FXDPMVectorBuffer {
public:
    FXDPMVectorBuffer(address_t recCount, int chanCount);
    ~FXDPMVectorBuffer();

    FXDPMVectorRec& operator[](address_t recIndex);
private:
    char* m_buffer;
    int m_chanCount;
    address_t RecSize() const {return sizeof(FXDPMVectorRec) + sizeof(int32)*(m_chanCount - 1);}
};

struct RepeatLookupRec {
	int32 dpaimValue;
	int32 userValue;
};

class FXDPM: public FXPatternMem {
public:
    FXDPM();
    ~FXDPM();

	virtual const int Load   ( address_t addr, int count, register_t data[] );
	virtual const int UnLoad ( address_t addr, int count, register_t data[] );
	virtual const short GetWidth ( void ) const;

    virtual void FreeBuffer();
    
    // Write to hardware vectors from the start address (not necessarily the beginning of the buffer)
    // up to, but not including m_currentByte. 
    // User is expected to call IncVector before calling FlushBuffer
    virtual void FlushBuffer();

    void SetExecMode(MsdPatternExecMode execMode);

    void SetTSetIndex(address_t addr, char tsetIndex);
    void SetPinState(address_t addr, int pinIndex, char pinState);

    void SetTSDLTSA(address_t addr, char value);
    void SetDPAIM0(address_t addr, char value);
    void SetDPAIM1(address_t addr, char value);
    void SetFADPM(address_t addr, int pinIndex, char value);

    char GetTSDLTSA(address_t addr) ;
    char GetDPAIM0(address_t addr) ;
    char GetDPAIM1(address_t addr) ;
    char GetFADPM(address_t addr, int pinIndex) ;

protected:
    address_t m_vectorCount;

    FXDPMVectorBuffer* m_dpmBuffer;
    address_t m_repCountAddrMod;
   
    static const address_t MAX_DPM_BUFFER_SIZE;      // in records
    static const int REP_COUNT_LSB_MASK;
    static const int REP_COUNT_MSB_MASK;
    static const int REP_COUNT_MSB_SHIFT;
	static const int NUM_REPEATS;

	static RepeatLookupRec* REPEAT_LOOKUP_TABLE;
    
    void IntSetTSDLTSA(char value);
    void IntSetDPAIM0(char value);
    void IntSetDPAIM1(char value);
    void IntSetFADPM(int chanIndex, char value);

    char IntGetTSDLTSA() const;
    char IntGetDPAIM0() const;
    char IntGetDPAIM1() const;
    char IntGetFADPM(int chanIndex) const;
    
    void IntSetTSetIndex(char tsetIndex);
    void IntSetPinState(int pinIndex, char pinState);

    void WriteDPMAddressPtr(address_t ptr);
    address_t ReadDPMAddressPtr() const;

    void WriteTSetRegister(int32 data);
    int32 ReadTSetRegister() const;
    
    void WriteRepCountMSBRegister(int32 data);
    int32 ReadRepCountMSBRegister() const;

    void WriteRepCountLSBRegister(int32 data);
    int32 ReadRepCountLSBRegister() const;

    int32 ReadPinDataRegister(const EV_Pgid& chanPgid, int chan);

    void WriteTSetRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer);
    void ReadTSetRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer);
    
    void WriteRepCountMSBRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer);
    void ReadRepCountMSBRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer);

    void WriteRepCountLSBRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer);
    void ReadRepCountLSBRegisterBlock(address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer);

    void WritePinDataRegisterBlock(int chan, int chanIndex, address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer);
    void ReadPinDataRegisterBlock(int chan, int chanIndex, address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer);

    void WriteDPRECRegisterBlock(int ctlPatgenChan, int ctlPatgenIndex, address_t physStartAddr, address_t startRec, address_t recCount, FXDPMVectorBuffer& dpmBuffer);

    void ReadAndPatchFirstRec(address_t addr, int count, FXDPMVectorBuffer& dpmData);
    void ReadAndPatchLastRec(address_t addr, int count, FXDPMVectorBuffer& dpmData);
};


// Create system-specific FXDPM object.
// This function implementation is system-dependent.
// See FXDPMImp.cpp files for each platform (Solaris/FXDPMImp.cpp and Win32/FXDPMImp.cpp)
FXDPM* CreateDPM();

// inline function definitions

inline void FXDPM::SetTSDLTSA(address_t addr, char value)
{
    SetCurAddr(addr);
    IntSetTSDLTSA(value);
}

inline void FXDPM::SetDPAIM0(address_t addr, char value)
{
    SetCurAddr(addr);
    IntSetDPAIM0(value);
}

inline void FXDPM::SetDPAIM1(address_t addr, char value)
{
    SetCurAddr(addr);
    IntSetDPAIM1(value);
}

inline void FXDPM::SetFADPM(address_t addr, int chanIndex, char value)
{
    SetCurAddr(addr);
    IntSetFADPM(chanIndex, value);
}


inline void FXDPM::SetTSetIndex(address_t addr, char tsetIndex)
{
    SetCurAddr(addr);
    IntSetTSetIndex(tsetIndex);
}

inline void FXDPM::SetPinState(address_t addr, int pinIndex, char pinState)
{
    SetCurAddr(addr);
    IntSetPinState(pinIndex, pinState);
}

inline char FXDPM::GetTSDLTSA(address_t addr)
{
    SetCurAddr(addr);
    return IntGetTSDLTSA();
}

inline char FXDPM::GetDPAIM0(address_t addr)
{
    SetCurAddr(addr);
    return IntGetDPAIM0();
}

inline char FXDPM::GetDPAIM1(address_t addr)
{
    SetCurAddr(addr);
    return IntGetDPAIM1();
}

inline char FXDPM::GetFADPM(address_t addr, int pinIndex)
{
    SetCurAddr(addr);
    return IntGetFADPM(pinIndex);
}

inline void FXDPM::IntSetTSDLTSA(char value)
{
    (*m_dpmBuffer)[RecIndex()].m_TSDLTSA.as_char[ByteIndex()] = value;
}

inline void FXDPM::IntSetDPAIM0(char value)
{
    (*m_dpmBuffer)[RecIndex()].m_DPAIM0.as_char[ByteIndex()] = value;
}

inline void FXDPM::IntSetDPAIM1(char value)
{
    (*m_dpmBuffer)[RecIndex()].m_DPAIM1.as_char[ByteIndex()] = value;
}

inline void FXDPM::IntSetFADPM(int pinIndex, char value)
{
    (*m_dpmBuffer)[RecIndex()].m_FADPM[pinIndex].as_char[ByteIndex()] = value;
}


inline char FXDPM::IntGetTSDLTSA() const
{
    return (*m_dpmBuffer)[RecIndex()].m_TSDLTSA.as_char[ByteIndex()];
}

inline char FXDPM::IntGetDPAIM0() const
{
    return (*m_dpmBuffer)[RecIndex()].m_DPAIM0.as_char[ByteIndex()];
}

inline char FXDPM::IntGetDPAIM1() const
{
    return (*m_dpmBuffer)[RecIndex()].m_DPAIM1.as_char[ByteIndex()];
}

inline char FXDPM::IntGetFADPM(int pinIndex) const
{
    return (*m_dpmBuffer)[RecIndex()].m_FADPM[pinIndex].as_char[ByteIndex()];
}


inline void FXDPM::IntSetTSetIndex(char tsetIndex)
{
    (*m_dpmBuffer)[RecIndex()].m_TSDLTSA.as_char[ByteIndex()] = tsetIndex;
}

inline void FXDPM::IntSetPinState(int pinIndex, char pinState)
{
    char pinData = PIN_STATE_TO_DATA[pinState]; // as written to Pattern memory
    int startChanIndex = pinIndex * m_numSites;
    int endChanIndex = (pinIndex + 1) * m_numSites;
    
    for (int chanIndex = startChanIndex; chanIndex < endChanIndex; chanIndex++) {
        (*m_dpmBuffer)[RecIndex()].m_FADPM[chanIndex].as_char[ByteIndex()] = pinData;
    }
}

inline void FXDPM::WriteDPMAddressPtr(address_t ptr)
{
    WriteRegister(DPASTR, (int32)ptr);
}

inline address_t FXDPM::ReadDPMAddressPtr() const
{
    address_t ptr = (address_t)ReadRegister(_DPASTR4, m_firstChanPgid);
    return ptr;
}

inline void FXDPM::WriteTSetRegister(int32 data)
{
    WriteRegister(TSDLTSA, data);
}

inline int32 FXDPM::ReadTSetRegister() const
{
    return ReadRegister(_TSDLTSA16, m_firstChanPgid);
}


inline void FXDPM::WriteRepCountMSBRegister(int32 data)
{
    WriteRegister(DPAIM1, data);
}

inline int32 FXDPM::ReadRepCountMSBRegister() const
{
    return ReadRegister(_DPAIM116, m_firstChanPgid);
}


inline void FXDPM::WriteRepCountLSBRegister(int32 data)
{
    WriteRegister(DPAIM0, data);
}

inline int32 FXDPM::ReadRepCountLSBRegister() const
{
    return ReadRegister(_DPAIM016, m_firstChanPgid);
}

inline int32 FXDPM::ReadPinDataRegister(const EV_Pgid& chanPgid, int chan)
{
    return ReadRegister(FADPM, chanPgid);
}

inline void FXDPM::SetExecMode(MsdPatternExecMode execMode) 
{
    m_execMode = execMode;
    if (m_execMode == MSD_PATTERN_EXEC_DVM) 
        m_repCountAddrMod = 0x01;
    else
        m_repCountAddrMod = 0x00;
}


#endif // FXDPM_H
