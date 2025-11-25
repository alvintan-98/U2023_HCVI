#ifndef FXCPM_H
#define FXCPM_H

#include "FXPatternMem.h"
#include <OpCode.h>
#include <FlagState.h>
#include <ModeState.h>
#include <WaveTypeControl.h>

class FXCPM;

FXCPM& MsdCPM();

class FXCPMVectorBuffer {
public:
    FXCPMVectorBuffer(address_t recCount, int chanCount, int ctlPatgenCount, int chanPatgenCount);
    ~FXCPMVectorBuffer();

    // addressing is vector-based, but each FACPM location holds 4 vectors
    PatternMemRegister& FACPM(address_t addr, int chanIndex);

    // addressing is vector-based, but each TSCLTSA location holds 4 vectors
    PatternMemRegister& TSCLTSA(address_t addr);

    // addressing is vector-based, but each CTCCON location holds data for 4 vectors
    PatternMemRegister& CTCCON(address_t addr, int ctlPatgenIndex);

    // addressing is vector-based, but each APGINS location holds data for 2 vectors
    PatternMemRegister& APGINS(address_t addr, int chanPatgenIndex);

    int32& IGINS(address_t addr);

    int32& IGDAT(address_t addr);

    int32& DPACM(address_t addr);
    int Offset() const {return m_offset;}
    void SetOffset(int offset) {m_offset = offset;}
private:
    PatternMemRegister* m_FACPM_Buffer;
    PatternMemRegister* m_TSCLTSA_Buffer;
    PatternMemRegister* m_CTCCON_Buffer;
    PatternMemRegister* m_APGINS_Buffer;
    int32* m_IGINS_Buffer;
    int32* m_IGDAT_Buffer;
    int32* m_DPACM_Buffer;

    int m_chanCount;
    int m_ctlPatgenCount;
    int m_chanPatgenCount;
    int m_recCount;
    int m_offset; 
    PatternMemRegister m_dummyReg;
    bool ValidOpcodeIndex(int i);
    bool ValidTSCLTSAIndex(int i);
    bool ValidFACPMIndex(int i);
    bool ValidCTCCONIndex(int i);
    bool ValidAPGINSIndex(int i);
};

class FXCPM: public FXPatternMem {
public: 
    FXCPM();

	virtual const int Load   ( address_t addr, int count, register_t data[] );
	virtual const int UnLoad ( address_t addr, int count, register_t data[] );
	virtual const short GetWidth ( void ) const;
    virtual void FlushBuffer();

    virtual void FreeBuffer();

//    void SetVectorData ( address_t addr, int repCount, 
//                         char tsetIndex, const unsigned char data[]);
//    void SetCurrentVectorData (int repCount, 
//                         char tsetIndex, const unsigned char data[]);

    void SetExecMode(MsdPatternExecMode execMode);

    void SetVectorData(address_t addr, OpCodeType opCode, CondArgType condArg, int32 operand, 
                       char tsetIndex, const unsigned char data[]);

    void SetOpcode(address_t addr, OpCodeType opCode, CondArgType condArg = CONDARG_NONE, int32 operand = 0);
    void SetOpcode(OpCodeType opCode, CondArgType condArg = CONDARG_NONE, int32 operand = 0);

    void SetMode(address_t addr, unsigned int modeState);
    void SetMode(unsigned int modeState);

    void SetFlags(address_t addr, unsigned int flagState);
    void SetFlags(unsigned int flagState);

    void SetTSetIndex(address_t addr, char tsetIndex);

    void SetWavetypeOpcode(address_t addr, int chan, WaveSource src, WaveTypeOpcode opcode);
    void SetWavetypeOpcode(int chan, WaveSource src, WaveTypeOpcode opcode);
    void SetWavetypeOpcode(WaveSource src, WaveTypeOpcode opcode);

	void SetSyncTrigger(address_t addr, int chan);
	void ClearSyncTrigger(address_t addr, int chan);
	void SetSyncTrigger(int chan);
	void ClearSyncTrigger(int chan);
	void SetSyncTrigger();
	void ClearSyncTrigger();

	void SetResyncBit(address_t addr, int chan);
	void ClearResyncBit(address_t addr, int chan);
	void SetResyncBit(int chan);
	void ClearResyncBit(int chan);
	void SetResyncBit();
	void ClearResyncBit();

    void SetSourceSelectMode(int sourceSelectMode);
    void SetUseDPMData(bool useDPMData);

    static const int32 LDA_OPCODE_BIT;
    static const int32 LLA_OPCODE_BIT;
    static const int32 SDP_OPCODE_BIT;
    static const int32 DPM_ADDR_MASK;

    static address_t BaseIGENAddrDVM(address_t addr);
    static void GetIGENAddrRangeDVM(address_t dataAddr, address_t vectorCount, address_t& baseIGENAddr, address_t& igenCount);
protected:
    FXCPMVectorBuffer* m_cpmBuffer;

    unsigned char m_sourceSelectFACPM; // default per-pin source select for FACPM
    unsigned char m_sourceSelectTSCLTSA;  // global source select bits for TSCLTSA register

    int m_sourceSelectMode;
    bool m_useDPMData;
    address_t m_igenAddrShift;
    bool m_apginsUsed;

    static const address_t MAX_CPM_BUFFER_SIZE;      // in vectors
    static const unsigned char TSET_INDEX_MASK;
    static const unsigned char PIN_DATA_MASK;

    static const int32 OPCODE_MASK[OPCODE_LAST];
    static const int32 OPCODE_VALUE[OPCODE_LAST];
    static const int32 COND_ARG_DATA[CONDARG_LAST];
	static const int32 COND_ARG_DATA_INVERT;

    static const unsigned char WAVE_OPCODE_MASK;
    static const unsigned char WAVE_OPCODE_TO_DATA[WTC_LAST];
    static const unsigned char WAVE_REGSEND_SHIFT;
    static const unsigned char WAVE_CAPTURE_SHIFT;

	static const unsigned char SYNC_TRIGGER_BIT;
	static const unsigned char SYNC_TRIGGER_MASK;

	static const unsigned char RESYNC_BIT;
	static const unsigned char RESYNC_MASK;

    static const int32 FLAG_S1_RW_BIT;
    static const int32 FLAG_S1_STATE_BIT;
    static const int32 FLAG_F1_RW_BIT;
    static const int32 FLAG_F1_STATE_BIT;
    static const int32 FLAG_F2_RW_BIT;
    static const int32 FLAG_F2_STATE_BIT;
    static const int32 FLAG_F3_RW_BIT;
    static const int32 FLAG_F3_STATE_BIT;
    static const int32 FLAG_GF_RW_BIT;
    static const int32 FLAG_GF_STATE_BIT;
    static const int32 FLAG_NS_STATE_BIT;  // not used in FX1 ??
    static const int32 FLAG_NS_RW_BIT;  // not used in FX1 ??
    static const int32 FLAG_SF_STATE_BIT;  // not used in FX1 ??
    static const int32 FLAG_SF_RW_BIT;  // not used in FX1 ??

    static const int32 MODE_TM_STATE_BIT;  // Track mode, not used in FX1??
    static const int32 MODE_TM_RW_BIT;  // Track mode, not used in FX1??
    static const int32 MODE_IF_STATE_BIT;
    static const int32 MODE_IF_RW_BIT;
    static const int32 MODE_TCI_STATE_BIT;
    static const int32 MODE_TCI_RW_BIT;
    static const int32 MODE_SF_STATE_BIT; // STOPF
    static const int32 MODE_ST_STATE_BIT; // STOP

protected:
	static const int32 KA_START_ADDR;
    void IntSetTSetIndex(char tsetIndex);
    void IntSetOpcode(OpCodeType opCode, CondArgType condArg, int32 operand);
    void IntSetMode(unsigned int modeState);
    void IntSetFlags(unsigned int flagState);
    void IntSetWavetypeOpcode(int ctlPatgenIndex, WaveSource src, WaveTypeOpcode opcode);
    void IntSetSyncTrigger(int ctlPatgenIndex, bool value = true);
    void IntSetResyncBit(int ctlPatgenIndex, bool value = true);

    void IntSetMainOpcode(OpCodeType opCode);
	void SubstituteOpcode(OpCodeType opCode, CondArgType condArg, int32 operand);
    void IntSetDPMOpcode(OpCodeType opCode, int32 operand);
    void IntSetCondArg(CondArgType condArg);
    void IntSetOpcodeData(int32 operand);
    void IntAddOpcodeData(int32 operand);

    bool IsDPMOpcode(OpCodeType opCode);
    bool OpcodeNeedsData(OpCodeType opCode);
    bool OpcodeNeedsCondition(OpCodeType opCode);
	bool OpcodeNeedsSubstitution(OpCodeType opCode);
    unsigned char TSCLTSASourceSelectBits();

    int32 FlagStateToData(unsigned int flagState);
    int32 ModeStateToData(unsigned int modeState);

    void ReadAndPatchFirstRec(address_t addr, int count, FXCPMVectorBuffer& cpmData);
    void ReadAndPatchLastRec(address_t addr, int count, FXCPMVectorBuffer& cpmData);

    void WriteTSetAddressPtr(address_t addr);
    void WriteTSetRegisterBlock(address_t addr, address_t count, FXCPMVectorBuffer& cpmData);
    void WriteTSetRegister(int32 data);
    void ReadTSetRegisterBlock(address_t addr, address_t count, FXCPMVectorBuffer& cpmData);
    int32 ReadTSetRegister() const;

    void WriteCTCCONAddressPtr(address_t addr);
    void WriteCTCCONRegisterBlock(address_t addr, int ctlPatgenChan, int ctlPatgenIndex, address_t count, FXCPMVectorBuffer& cpmData);
    void WriteCTCCONRegister(const EV_Pgid& chanPgid, int32 data);
    int32 ReadCTCCONRegister(const EV_Pgid& chanPgid) const;

    void WriteAPGINSAddressPtr(address_t addr);
    void WriteAPGINSRegisterBlock(address_t addr, int chanPatgenChan, int chanPatgenIndex, address_t count, FXCPMVectorBuffer& cpmData);
    void WriteAPGINSRegister(const EV_Pgid& chanPgid, int32 data);
    int32 ReadAPGINSRegister(const EV_Pgid& chanPgid) const;

    void WritePinDataAddressPtr(address_t addr);
    void WritePinDataRegisterBlock(address_t addr, int chan, int chanIndex, address_t count, FXCPMVectorBuffer& cpmData);
    void WritePinDataRegister(const EV_Pgid& chanPgid, int chan, int32 data);
    void ReadPinDataRegisterBlock(address_t addr, int chan, int chanIndex, address_t count, FXCPMVectorBuffer& cpmData);
    int32 ReadPinDataRegister(const EV_Pgid& chanPgid, int chan);

    void WriteMainOpcodeAddressPtr(address_t addr);
    void WriteMainOpcodeBlock(address_t addr, address_t count, FXCPMVectorBuffer& cpmData);
    void WriteMainOpcodeBlockDVM(address_t addr, address_t count, FXCPMVectorBuffer& cpmData);
    void WriteMainOpcodeRegister(int32 data);
    void WriteMainOpcodeDataRegister(int32 data);
    void ReadMainOpcodeBlock(address_t addr, address_t count, FXCPMVectorBuffer& cpmData);
    int32 ReadMainOpcodeRegister() const;
    int32 ReadMainOpcodeDataRegister() const;

    void WriteDPMOpcodeAddressPtr(address_t addr);
    void WriteDPMOpcodeBlock(address_t startAddr, address_t count, FXCPMVectorBuffer& cpmData);
    void WriteDPMOpcodeBlockDVM(address_t startAddr, address_t count, FXCPMVectorBuffer& cpmData);
    void WriteDPMOpcodeRegister(int32 data);
    void ReadDPMOpcodeBlock(address_t startAddr, address_t count, FXCPMVectorBuffer& cpmData);
    int32 ReadDPMOpcodeRegister() const;

    address_t FirstRecordAddress(address_t addr); // first address in the first 4-vector record (word)
    address_t LastRecordAddress(address_t addr, int count);// last address in the last 4-vector record
};

// inline definitions

inline void FXCPM::SetTSetIndex(address_t addr, char tsetIndex)
{
    SetCurAddr(addr);
    IntSetTSetIndex(tsetIndex);
}


inline void FXCPM::SetOpcode(address_t addr, OpCodeType opCode, CondArgType condArg, int32 operand)
{
    SetCurAddr(addr);
    IntSetOpcode(opCode, condArg, operand);
}

inline void FXCPM::SetOpcode(OpCodeType opCode, CondArgType condArg, int32 operand)
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    IntSetOpcode(opCode, condArg, operand);
}

inline void FXCPM::SetMode(address_t addr, unsigned int modeState)
{
    SetCurAddr(addr); // will check and throw exception if invalid
    IntSetMode(modeState);
}

inline void FXCPM::SetMode(unsigned int modeState)
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    IntSetMode(modeState);
}

inline void FXCPM::SetFlags(address_t addr, unsigned int flagState)
{
    SetCurAddr(addr);
    IntSetFlags(flagState);
}

inline void FXCPM::SetFlags(unsigned int flagState)
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    IntSetFlags(flagState);
}

inline void FXCPM::SetWavetypeOpcode(address_t addr, int chan, WaveSource src, WaveTypeOpcode opcode)
{
    SetCurAddr(addr);
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetWavetypeOpcode(ctlPatgenIndex, src, opcode);
}

inline void FXCPM::SetWavetypeOpcode(int chan, WaveSource src, WaveTypeOpcode opcode)
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetWavetypeOpcode(ctlPatgenIndex, src, opcode);
}

inline void FXCPM::SetWavetypeOpcode(WaveSource src, WaveTypeOpcode opcode)
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    for (int ctlPatgenIndex = 0; ctlPatgenIndex < NumCtlPatgens(); ctlPatgenIndex++) 
        IntSetWavetypeOpcode(ctlPatgenIndex, src, opcode);    
}

inline void FXCPM::SetSyncTrigger(address_t addr, int chan)
{
    SetCurAddr(addr);
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetSyncTrigger(ctlPatgenIndex, true);
}

inline void FXCPM::ClearSyncTrigger(address_t addr, int chan)
{
    SetCurAddr(addr);
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetSyncTrigger(ctlPatgenIndex, false);
}

inline void FXCPM::SetSyncTrigger(int chan)
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetSyncTrigger(ctlPatgenIndex, true);
}

inline void FXCPM::ClearSyncTrigger(int chan)
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetSyncTrigger(ctlPatgenIndex, false);
}

inline void FXCPM::SetSyncTrigger()
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    for (int ctlPatgenIndex = 0; ctlPatgenIndex < NumCtlPatgens(); ctlPatgenIndex++) 
	    IntSetSyncTrigger(ctlPatgenIndex, true);
}

inline void FXCPM::ClearSyncTrigger()
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    for (int ctlPatgenIndex = 0; ctlPatgenIndex < NumCtlPatgens(); ctlPatgenIndex++) 
        IntSetSyncTrigger(ctlPatgenIndex, false);
}

inline void FXCPM::SetResyncBit(address_t addr, int chan)
{
    SetCurAddr(addr);
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetResyncBit(ctlPatgenIndex, true);
}

inline void FXCPM::ClearResyncBit(address_t addr, int chan)
{
    SetCurAddr(addr);
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetResyncBit(ctlPatgenIndex, false);
}

inline void FXCPM::SetResyncBit(int chan)
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetResyncBit(ctlPatgenIndex, true);
}

inline void FXCPM::ClearResyncBit(int chan)
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    int ctlPatgenIndex = CtlPatgenIndex(chan);
    IntSetResyncBit(ctlPatgenIndex, false);
}

inline void FXCPM::SetResyncBit()
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    for (int ctlPatgenIndex = 0; ctlPatgenIndex < NumCtlPatgens(); ctlPatgenIndex++) 
        IntSetResyncBit(ctlPatgenIndex, true);
}

inline void FXCPM::ClearResyncBit()
{
    SetCurAddr(m_CurAddr); // will check and throw exception if invalid
    for (int ctlPatgenIndex = 0; ctlPatgenIndex < NumCtlPatgens(); ctlPatgenIndex++) 
        IntSetResyncBit(ctlPatgenIndex, false);
}

inline void FXCPM::IntSetTSetIndex(char tsetIndex)
{
    m_cpmBuffer->TSCLTSA(m_CurAddr).as_char[ByteIndex()] = (tsetIndex & TSET_INDEX_MASK) | TSCLTSASourceSelectBits();
}

inline void FXCPM::IntSetMainOpcode(OpCodeType opCode)
{
    int32 opcodeMask = OPCODE_MASK[opCode];
    int32 opcodeValue = OPCODE_VALUE[opCode];
    int32& IGINSData = m_cpmBuffer->IGINS(m_CurAddr >> m_igenAddrShift);
    IGINSData = (IGINSData & ~opcodeMask) | (opcodeValue & opcodeMask);
}

inline void FXCPM::IntSetDPMOpcode(OpCodeType opCode, int32 operand)
{
    if (OPCODE_LDA == opCode) {
        int32& dpacm = m_cpmBuffer->DPACM(m_CurAddr >> m_igenAddrShift);
        dpacm |= LDA_OPCODE_BIT;
        dpacm = (dpacm & ~DPM_ADDR_MASK) | (operand & DPM_ADDR_MASK);
    }

    if (OPCODE_LLA == opCode) {
        int32& dpacm = m_cpmBuffer->DPACM(m_CurAddr >> m_igenAddrShift);
        dpacm |= LLA_OPCODE_BIT;
        dpacm = (dpacm & ~DPM_ADDR_MASK) | (operand & DPM_ADDR_MASK);
    }

    if (OPCODE_SDP == opCode) {
        m_cpmBuffer->DPACM(m_CurAddr >> m_igenAddrShift) |= SDP_OPCODE_BIT;
    }
}

inline void FXCPM::IntSetCondArg(CondArgType condArg)
{
    int32 condArgData = COND_ARG_DATA[condArg & ~CONDARG_INVERT];
	if (condArg & CONDARG_INVERT)
		condArgData |= COND_ARG_DATA_INVERT;
    m_cpmBuffer->IGDAT(m_CurAddr >> m_igenAddrShift) = condArgData;
}

inline void FXCPM::IntSetOpcodeData(int32 operand)
{
    m_cpmBuffer->IGDAT(m_CurAddr >> m_igenAddrShift) = operand;
}

inline void FXCPM::IntAddOpcodeData(int32 operand)
{
    m_cpmBuffer->IGDAT(m_CurAddr >> m_igenAddrShift) |= operand;
}

inline void FXCPM::IntSetMode(unsigned int modeState)
{
    int32 modeData = ModeStateToData(modeState);
    IntSetMainOpcode(OPCODE_MODE);
    IntAddOpcodeData(modeData);
}

inline void FXCPM::IntSetFlags(unsigned int flagState)
{
    int32 flagData = FlagStateToData(flagState);
    IntSetMainOpcode(OPCODE_FLAG);
    IntAddOpcodeData(flagData);
}

inline void FXCPM::IntSetWavetypeOpcode(int ctlPatgenIndex, WaveSource src, WaveTypeOpcode opcode)
{
    if (WS_DSPSEND == src)
        return;
    unsigned char data = WAVE_OPCODE_TO_DATA[opcode]; // as written to CTCCON memory
    unsigned char mask = WAVE_OPCODE_MASK;
	unsigned char shift;

	switch (src) {
	case WS_CAPTURE: shift = WAVE_CAPTURE_SHIFT; break;
	case WS_REGSEND: shift = WAVE_REGSEND_SHIFT; break;
	default: shift = 0;
	}
    data = data << shift;
    mask = mask << shift;

    unsigned char& ctccon = m_cpmBuffer->CTCCON(m_CurAddr, ctlPatgenIndex).as_char[ByteIndex()];
    ctccon = (ctccon & ~mask) | data;
}

inline void FXCPM::IntSetSyncTrigger(int ctlPatgenIndex, bool value)
{
	unsigned char data = value ? SYNC_TRIGGER_BIT : 0x00;
    unsigned char& ctccon = m_cpmBuffer->CTCCON(m_CurAddr, ctlPatgenIndex).as_char[ByteIndex()];
    ctccon = (ctccon & ~SYNC_TRIGGER_MASK) | data;
}

inline void FXCPM::IntSetResyncBit(int ctlPatgenIndex, bool value)
{
	unsigned char data = value ? RESYNC_BIT : 0x00;
    unsigned char& ctccon = m_cpmBuffer->CTCCON(m_CurAddr, ctlPatgenIndex).as_char[ByteIndex()];
    ctccon = (ctccon & ~RESYNC_MASK) | data;
}

inline bool FXCPM::OpcodeNeedsData(OpCodeType opCode)
{
    bool result = 
        (OPCODE_NOP == opCode) ||
        (OPCODE_RTN == opCode) ||
        (OPCODE_CRTN == opCode) ||
        (OPCODE_HALT == opCode) ||
        (OPCODE_CWAIT == opCode) ||
        (OPCODE_JMPI == opCode) ||
        (OPCODE_JSRI == opCode) ||
        (OPCODE_CJSRI == opCode) ||
        (OPCODE_FAIL == opCode) ||
        (OPCODE_DCN1 == opCode) ||
        (OPCODE_DCN2 == opCode) ||
        (OPCODE_DCN3 == opCode) ||
        (OPCODE_DCN4 == opCode);

    return !result;
}

inline bool FXCPM::OpcodeNeedsCondition(OpCodeType opCode)
{
    return (OPCODE_COND == opCode);
}

inline bool FXCPM::OpcodeNeedsSubstitution(OpCodeType opCode)
{
	bool result =
		(OPCODE_LCNT == opCode) ||
		(OPCODE_ENDL == opCode) ||
		(OPCODE_HALT == opCode) ||
		(OPCODE_KA == opCode) ||
		(OPCODE_FAIL == opCode) ||
		(OPCODE_ENDL1 == opCode) ||
		(OPCODE_ENDL2 == opCode) ||
		(OPCODE_ENDL3 == opCode) ||
		(OPCODE_ENDL4 == opCode);

    return result;
}

inline bool FXCPM::IsDPMOpcode(OpCodeType opCode)
{
    bool result = 
        (OPCODE_LDA == opCode) ||
        (OPCODE_SDP == opCode) ||
        (OPCODE_LLA == opCode);

    return result;
}

inline unsigned char FXCPM::TSCLTSASourceSelectBits()
{
    if (m_useDPMData)
        return 0x40;
    else
        return 0x80;    
}

inline int32 FXCPM::FlagStateToData(unsigned int flagState)
{
    int32 flagData = 
        ((flagState & FLAG_S1) ? (FLAG_S1_RW_BIT | FLAG_S1_STATE_BIT) : 0) |
        ((flagState & FLAG_F1) ? (FLAG_F1_RW_BIT | FLAG_F1_STATE_BIT) : 0) |
        ((flagState & FLAG_F2) ? (FLAG_F2_RW_BIT | FLAG_F2_STATE_BIT) : 0) |
        ((flagState & FLAG_F3) ? (FLAG_F3_RW_BIT | FLAG_F3_STATE_BIT) : 0) |
        ((flagState & FLAG_GF) ? (FLAG_GF_RW_BIT | FLAG_GF_STATE_BIT) : 0) |

        ((flagState & FLAG_NOTS1) ? (FLAG_S1_RW_BIT) : 0) |
        ((flagState & FLAG_NOTF1) ? (FLAG_F1_RW_BIT) : 0) |
        ((flagState & FLAG_NOTF2) ? (FLAG_F2_RW_BIT) : 0) |
        ((flagState & FLAG_NOTF3) ? (FLAG_F3_RW_BIT) : 0) |
        ((flagState & FLAG_NOTGF) ? (FLAG_GF_RW_BIT) : 0);
    return flagData;
}

inline int32 FXCPM::ModeStateToData(unsigned int modeState)
{
    int32 modeData =
        ((modeState & MODE_IFON) ? (MODE_IF_RW_BIT | MODE_IF_STATE_BIT) : 0) |
        ((modeState & MODE_TCION) ? (MODE_TCI_RW_BIT | MODE_TCI_STATE_BIT) : 0) |

        ((modeState & MODE_IFOFF) ? (MODE_IF_RW_BIT) : 0) |
        ((modeState & MODE_TCIOFF) ? (MODE_TCI_RW_BIT) : 0);

    return modeData;
}

inline address_t FXCPM::FirstRecordAddress(address_t addr)
{
    address_t result = addr & 0xFFFFFFFC; // first address in the first 4-vector record (word)
    return result;
}

inline address_t FXCPM::LastRecordAddress(address_t addr, int count)
{
    // last address in the last 4-vector record
    address_t result = ((addr + count - 1) | 0x03); 
    return result;
}

inline void FXCPM::WriteDPMOpcodeRegister(int32 data)
{
    WriteRegister(DPACM, data);
}

inline int32 FXCPM::ReadDPMOpcodeRegister() const
{
    return ReadRegister(_DPACM16, m_firstChanPgid);
}

inline void FXCPM::WriteMainOpcodeRegister(int32 data)
{
    WriteRegister(IGINS, data);
}

inline int32 FXCPM::ReadMainOpcodeRegister() const
{
    return ReadRegister(_IGINS4, m_firstChanPgid);
}

inline void FXCPM::WriteMainOpcodeDataRegister(int32 data)
{
    WriteRegister(IGDAT, data);
}

inline int32 FXCPM::ReadMainOpcodeDataRegister() const
{
    return ReadRegister(_IGDAT4, m_firstChanPgid);
}


inline void FXCPM::WriteDPMOpcodeAddressPtr(address_t addr)
{
    WriteRegister(CPMPTR, addr);
}

inline void FXCPM::WritePinDataRegister(const EV_Pgid& chanPgid, int chan, int32 data)
{
    WriteRegister(FACPM, chanPgid, data);
}

inline int32 FXCPM::ReadPinDataRegister(const EV_Pgid& chanPgid, int chan)
{
    return ReadRegister(FACPM, chanPgid);
}

inline void FXCPM::WriteMainOpcodeAddressPtr(address_t addr)
{
    WriteRegister(IGSTART, addr);
}

inline void FXCPM::WriteTSetRegister(int32 data)
{
    WriteRegister(TSCLTSA, data);
}

inline int32 FXCPM::ReadTSetRegister() const
{
	return ReadRegister(_TSCLTSA16, m_firstChanPgid);
}

inline void FXCPM::WriteCTCCONRegister(const EV_Pgid& chanPgid, int32 data)
{
    WriteRegister(CTCCON, chanPgid, data);
}

inline int32 FXCPM::ReadCTCCONRegister(const EV_Pgid& chanPgid) const
{
	return ReadRegister(CTCCON, chanPgid);
}

inline void FXCPM::WriteAPGINSRegister(const EV_Pgid& chanPgid, int32 data)
{
    WriteRegister(_APGINS4, chanPgid, data);
}

inline int32 FXCPM::ReadAPGINSRegister(const EV_Pgid& chanPgid) const
{
	return ReadRegister(_APGINS4, chanPgid);
}

inline void FXCPM::WritePinDataAddressPtr(address_t addr)
{
    WriteRegister(CPMPTR, addr);
}

inline void FXCPM::WriteCTCCONAddressPtr(address_t addr)
{
    WriteRegister(CPMPTR, addr);
}

inline void FXCPM::WriteAPGINSAddressPtr(address_t addr)
{
    WriteRegister(CPMPTR, addr);
}

inline void FXCPM::WriteTSetAddressPtr(address_t addr)
{
    WriteRegister(CPMPTR, addr);
}

inline void FXCPM::SetSourceSelectMode(int sourceSelectMode)
{
    m_sourceSelectMode = sourceSelectMode > 3 ? 3 : sourceSelectMode;
}

inline void FXCPM::SetUseDPMData(bool useDPMData)
{
    m_useDPMData = useDPMData;
}

inline address_t FXCPM::BaseIGENAddrDVM(address_t dataAddr)
{
    address_t baseIGENAddrDVM = (dataAddr >> 1) & 0xFFFFFFFC;
    return baseIGENAddrDVM;
}

inline void FXCPM::GetIGENAddrRangeDVM(address_t dataAddr, address_t vectorCount, address_t& baseIGENAddr, address_t& igenCount)
{
    // start address for IGEN fragment is cpmAddr / 2, aligned to lower 4 vector boundary
    baseIGENAddr = BaseIGENAddrDVM(dataAddr);
    address_t igenEndAddr = FXCPM::BaseIGENAddrDVM(dataAddr + vectorCount - 1) | 0x03;

    if (igenEndAddr > dataAddr)
        igenEndAddr = dataAddr - 1;

    igenCount = igenEndAddr - baseIGENAddr + 1;
}

inline void FXCPM::SetExecMode(MsdPatternExecMode execMode) 
{
    m_execMode = execMode;
    if (m_execMode == MSD_PATTERN_EXEC_DVM) 
        m_igenAddrShift = 1;
    else
        m_igenAddrShift = 0;
}

inline PatternMemRegister& FXCPMVectorBuffer::FACPM(address_t addr, int chanIndex) 
{
    int i = m_recCount * chanIndex + ((addr + m_offset) >> 2);
    if (ValidFACPMIndex(i)) 
        return m_FACPM_Buffer[i];
    else
        return m_dummyReg;
}

// addressing is vector-based, but each TSCLTSA location holds 4 vectors
inline PatternMemRegister& FXCPMVectorBuffer::TSCLTSA(address_t addr) 
{
    int i = (addr + m_offset) >> 2;
    if (ValidTSCLTSAIndex(i))
        return m_TSCLTSA_Buffer[i];
    else
        return m_dummyReg;
}

inline PatternMemRegister& FXCPMVectorBuffer::CTCCON(address_t addr, int ctlPatgenIndex) 
{
    int i = m_recCount * ctlPatgenIndex + ((addr + m_offset) >> 2);
    if (ValidCTCCONIndex(i)) 
        return m_CTCCON_Buffer[i];
    else
        return m_dummyReg;
}

inline PatternMemRegister& FXCPMVectorBuffer::APGINS(address_t addr, int chanPatgenIndex) 
{
    int i = ( m_recCount * 2 ) * chanPatgenIndex + ((addr + m_offset) >> 1);
    if (ValidAPGINSIndex(i)) 
        return m_APGINS_Buffer[i];
    else
        return m_dummyReg;
}

inline int32& FXCPMVectorBuffer::IGINS(address_t addr) 
{
    int i = addr + m_offset;
    if (ValidOpcodeIndex(i))
        return m_IGINS_Buffer[i];
    else
        return m_dummyReg.as_int32;
}

inline int32& FXCPMVectorBuffer::IGDAT(address_t addr) 
{
    int i = addr + m_offset;
    if (ValidOpcodeIndex(i))
        return m_IGDAT_Buffer[i];
    else
        return m_dummyReg.as_int32;
}

inline int32& FXCPMVectorBuffer::DPACM(address_t addr) 
{
    int i = addr + m_offset;
    if (ValidOpcodeIndex(i))
        return m_DPACM_Buffer[i];
    else
        return m_dummyReg.as_int32;
}

inline bool FXCPMVectorBuffer::ValidOpcodeIndex(int i)
{
    if (i >= 0 && i < m_recCount << 2) 
        return true;
    else
        return false;
}

inline bool FXCPMVectorBuffer::ValidTSCLTSAIndex(int i)
{
    if (i >= 0 && i < m_recCount) 
        return true;
    else
        return false;
}

inline bool FXCPMVectorBuffer::ValidFACPMIndex(int i)
{
    if (i >= 0 && i < m_recCount * m_chanCount) 
        return true;
    else
        return false;
}

inline bool FXCPMVectorBuffer::ValidCTCCONIndex(int i)
{
    if (i >= 0 && i < m_recCount * m_ctlPatgenCount) 
        return true;
    else
        return false;
}

inline bool FXCPMVectorBuffer::ValidAPGINSIndex(int i)
{
    if (i >= 0 && i < m_recCount * m_chanPatgenCount * 2) // 2 vectors per record, not 4 as normally
        return true;
    else
        return false;
}

#endif //FXCPM_H

