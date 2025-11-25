#ifndef PATTERNMEM_H
#define PATTERNMEM_H

#include "CMemory.h"
#include <vector>
#include <algorithm>
#include <EVm_WriteReg.h>
#include <EVm_ReadReg.h>
#include <EVm_ChanMap.h>
#include "PatternExecMode.h"

using std::vector;

typedef vector<int> FXChanList;

// Register record is an integer, which contains timeset or pin data for 4 vectors
// a union is used to provide convinient access to each byte as char value
// However, first vector is the MSB of int32 value, which happens to be as_char[3], not as_char[0]
//
// FACPM register bit chart:
// +-----+-----------------+-----+-----------------+-----+-----------------+-----+-----------------+
// | SS0 |     CPDAT0      | SS1 |     CPDAT1      | SS2 |     CPDAT2      | SS3 |     CPDAT3      |
// +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
// |31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0|
// +-WIN32: as_char[3]-----+-WIN32: as_char[2]-----+-WIN32: as_char[1]-----+-WIN32: as_char[0] ----+
// |                       |                       |                       |                       |
// +-Unix:  as_char[ ]-----+-Unix:  as_char[ ]-----+-Unix:  as_char[ ]-----+-Unix:  as_char[ ]-----+
//
union PatternMemRegister {
    int32 as_int32;
    unsigned char as_char[sizeof(int32)];
    int   as_int;
};


class FXPatternMem : public CMemory {
public:
    FXPatternMem();
    
    virtual void ClearChannelMap();
    void AddChannel(int chan);

    void SetNumSites(int numSites);
    
    int NumChannels() const;
    int NumSites() const;
    int NumCtlPatgens() const;
    int NumChanPatgens() const;

    virtual void SetCurAddr ( const unsigned long addr );

    // Move on to the next vector. increments the byte position first, then record number if needed.
    // When incremented past buffer end, calls FlushBuffer() automatically
    void IncVector();

    // Write to hardware vectors from the start address (not necessarily the beginning of the buffer)
    // up to, but not including m_currentByte. 
    // User is expected to call IncVector before calling FlushBuffer
    virtual void FlushBuffer() = 0;
                                      
    virtual void FreeBuffer() = 0;

    static unsigned char PinStateToPinData(unsigned char pinState);
	static address_t VectorCharOffset(address_t vectorIndex);

    void EnableReadModifyWrite();
    void DisableReadModifyWrite();
    int CtlPatgenIndex(int chan);
    int ChanPatgenIndex(int chan);
    void SetAutoIncrementEnabled(bool enabled);
protected:
    static const unsigned char PIN_STATE_TO_DATA[];
    static const int32 CBALL_AUTO_INCREMENT_WRITE_BIT;
    static const int32 CBALL_AUTO_INCREMENT_BIT;

    vector<int> m_chanMap;
    vector<int> m_ctlPatgenMap; // hold channels for each used control Patgen
    vector<int> m_chanPatgenMap; // hold channels for each used channel Patgen
	EV_Pgid m_firstChanPgid;
    int m_numSites;

    MsdPatternExecMode m_execMode;

    address_t m_startAddr;
    address_t m_bufferSize; // number of RECORDS = vectors / 4 allocated for external buffer

    bool m_disableReadModifyWrite;
    bool m_autoIncrementEnabled;

    bool IsValidAddr(address_t addr) const;
    bool IsValidAddr() const;

    address_t RecIndex(address_t addr) const;
    address_t ByteIndex(address_t addr) const;
    address_t ApginsByteIndex(address_t addr) const;
    address_t RecIndex() const;
    address_t ByteIndex() const;
    address_t ApginsByteIndex() const;

    void WriteRegister(reg_names reg, int32 data)const;
    int32 ReadRegister(reg_names reg) const;

    void WriteRegister(reg_names reg, const EV_Pgid& pgid, int32 data) const;
    int32 ReadRegister(reg_names reg, const EV_Pgid& pgid) const;
};
                      
// Inline definitions
inline int FXPatternMem::NumChannels() const 
{
    return (int) m_chanMap.size();
}

inline int FXPatternMem::NumSites() const 
{
    return m_numSites;
}

inline int FXPatternMem::NumCtlPatgens() const
{
    return (int) m_ctlPatgenMap.size();
}

inline int FXPatternMem::NumChanPatgens() const
{
    return (int) m_chanPatgenMap.size();
}

inline void FXPatternMem::SetNumSites(int numSites)
{
    m_numSites = numSites;
}

inline void FXPatternMem::AddChannel(int chan)
{
    m_chanMap.push_back(chan);
	if (m_firstChanPgid == EV_Pgid::NIL)
		m_firstChanPgid = EVm_ChannelToPgid(chan);

    if (std::find(m_ctlPatgenMap.begin(), m_ctlPatgenMap.end(), chan >> 4) == m_ctlPatgenMap.end())
        // a new control Patgen encountered
        m_ctlPatgenMap.push_back(chan >> 4);    

    if (std::find(m_chanPatgenMap.begin(), m_chanPatgenMap.end(), chan >> 2) == m_chanPatgenMap.end())
        // a new control Patgen encountered
        m_chanPatgenMap.push_back(chan >> 2);    

}

inline int FXPatternMem::CtlPatgenIndex(int chan)
{
    size_t i;
    for (i = 0; i < m_ctlPatgenMap.size(); i++) 
        if (m_ctlPatgenMap[i] == chan >> 4) 
            break;        
    return (int)i;
}

inline int FXPatternMem::ChanPatgenIndex(int chan)
{
    size_t i;
    for (i = 0; i < m_chanPatgenMap.size(); i++) 
        if (m_chanPatgenMap[i] == chan >> 2) 
            break;        
    return (int)i;
}


inline address_t FXPatternMem::RecIndex(address_t addr) const
{
    return (addr - (m_startAddr & 0xFFFFFFFC)) >> 2;
}

inline address_t FXPatternMem::ByteIndex(address_t addr) const
{
#ifdef WIN32
    return (3 - (addr & 0x03));
#else
#ifdef __linux__
    return (3 - (addr & 0x03));
#else
    return (addr & 0x03);
#endif
#endif
}

inline address_t FXPatternMem::ApginsByteIndex(address_t addr) const
{
    return ((addr & 0x01) ? ByteIndex(3) : ByteIndex(1));
}

inline address_t FXPatternMem::RecIndex() const
{
    return RecIndex(m_CurAddr);
}

inline address_t FXPatternMem::ByteIndex() const
{
    return ByteIndex(m_CurAddr);
}

inline address_t FXPatternMem::ApginsByteIndex() const
{
    return ApginsByteIndex(m_CurAddr);
}

inline bool FXPatternMem::IsValidAddr(address_t addr) const
{
    if (addr < (m_startAddr & 0xFFFFFFFC) || addr > ((m_startAddr & 0xFFFFFFFC) + m_bufferSize * 4)) 
        return false;
    else
        return true;
}

inline bool FXPatternMem::IsValidAddr() const
{
	return IsValidAddr(m_CurAddr);
}

inline void FXPatternMem::IncVector()
{
    m_CurAddr++;
    if (RecIndex() == m_bufferSize)
        FlushBuffer();    
}

inline void FXPatternMem::WriteRegister(reg_names reg, int32 data) const
{
    msd_write_int(reg, (int)data);
}

inline int32 FXPatternMem::ReadRegister(reg_names reg) const
{
    int32 result = msd_read_int(reg);
	return result;
}


inline void FXPatternMem::WriteRegister(reg_names reg, const EV_Pgid& pgid, int32 data) const
{
    msd_write_int(reg, pgid, (int)data);
}

inline int32 FXPatternMem::ReadRegister(reg_names reg, const EV_Pgid& pgid) const
{
    ev_multi_int32 value_multi = msd_read_int(reg, pgid);
    int32 value = MultiIntToInt(value_multi);

    return value;
}

inline unsigned char FXPatternMem::PinStateToPinData(unsigned char pinState)
{
    return PIN_STATE_TO_DATA[pinState];
}

inline void FXPatternMem::EnableReadModifyWrite()
{
    m_disableReadModifyWrite = false;
}

inline void FXPatternMem::DisableReadModifyWrite()
{
    m_disableReadModifyWrite = true;
}

#endif // PATTERNMEM_H

