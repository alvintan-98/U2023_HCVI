#ifndef FXPATSEQENTRY_H
#define FXPATSEQENTRY_H

#include <mtplib/evx_typedefs.hxx>
#include <VectorBlock.h>
#include <vector>

using std::vector;

typedef enum {
    PT_CPM   =  0x00,
    PT_CPMK  =  0x01,
    PT_DPMO  =  0x02,
    PT_KAL   =  0x03,
    PT_ILDA  =  0x04,
    PT_DPMOS =  0x05, // DPMO Scan pattern
    PT_LAST
}   SEQ_ENTRY_TYPE;

typedef VectorBlock* VectorBlockPtr;

class FXPatSeqEntry{
public:
    FXPatSeqEntry() : m_SQSO(0), m_SQCN(0), m_SQSA(0), m_writtenToHardware(false) {}
    FXPatSeqEntry(const FXPatSeqEntry& pse);
    virtual ~FXPatSeqEntry() {}

    FXPatSeqEntry& operator=(const FXPatSeqEntry& pse);

    unsigned32 SQSO();
    unsigned32 SQCN();
    unsigned32 SQSA();

	bool EndBit();
    void SetEndBit(bool endBit);
    
	bool IgnoreFail();
    void SetIgnoreFail(bool ignoreFail);
    
    virtual int SourceSelectMode() const;

    SEQ_ENTRY_TYPE  Type();
    const char* TypeStr();
    void AddVectorBlock(VectorBlock* vb);
    int VectorBlockCount();
    VectorBlock* GetVectorBlock(int index);

    void Write(unsigned int address);
    void SetModified() {m_writtenToHardware = false;}
protected:
    unsigned32 m_SQSO;
    unsigned32 m_SQCN;
    unsigned32 m_SQSA;

    vector<VectorBlock*> m_vectorBlocks;

    bool m_writtenToHardware;

    static const char ptToStr[][PT_LAST];
    static const unsigned32 ST_END_OF_PATTERN;
    static const unsigned32 ST_IGNORE_FAIL;

    static const unsigned32 PT_MASK;
    static const unsigned32 PT_SHIFT;

    static const unsigned32 DPMO_START_MASK;
    static const unsigned32 DPMO_STOP_MASK;

    virtual void AcceptVectorBlock(VectorBlock* vb) = 0;
    virtual void ProcessStartBlock(VectorBlock* vb) = 0;
    virtual void ProcessLastBlock(VectorBlock* vb) = 0;

    void SetType(SEQ_ENTRY_TYPE type);
};

class DPMOPatSeqEntry: public FXPatSeqEntry {
public:
    DPMOPatSeqEntry();

protected:
    unsigned int m_patternCount;
    
    virtual void AcceptVectorBlock(VectorBlock* vb);
    virtual void ProcessStartBlock(VectorBlock *vb);
    virtual void ProcessLastBlock(VectorBlock *vb);
};


class KALPatSeqEntry: public DPMOPatSeqEntry {
public:
    KALPatSeqEntry();


    virtual void SetEndBit(bool endBit);
protected:
    VectorBlock* m_currentKABlock;
    virtual void AcceptVectorBlock(VectorBlock* vb);
    virtual void ProcessLastBlock(VectorBlock *vb);
};

class CPMPatSeqEntry: public FXPatSeqEntry {
public:
    CPMPatSeqEntry(MsdPatternExecMode execMode);
    CPMPatSeqEntry(const CPMPatSeqEntry& pse);
    void SetNextDPMOEntry(DPMOPatSeqEntry* dpmoEntry);

//    void SetStartOffset(unsigned int offset);
    void SetSourceSelectMode(int mode);

    void SetCPMStartAddr(unsigned int addr);
    void SetCPMStopAddr(unsigned int addr);
    unsigned int GetCPMStartAddr() const;

    void SetExecMode(MsdPatternExecMode execMode);
    virtual int SourceSelectMode() const;

protected:
    static const unsigned32 CPM_START_MASK;
    static const unsigned32 CPM_START_SHIFT;

    static const unsigned32 CPM_STOP_MASK;
    static const unsigned32 CPM_STOP_SHIFT;

    static const int CPM_DEFAULT_SSEL_MODE;
    static const unsigned32 SSEL_MODE_MASK;
    static const unsigned32 SSEL_MODE_SHIFT;
    static const unsigned32 CPM_SSEL_MODE[4];

    bool m_usingDPMRegisterSend;
    bool m_usingDSPSend;
    MsdPatternExecMode m_execMode;

    virtual void AcceptVectorBlock(VectorBlock* vb);
    virtual void ProcessStartBlock(VectorBlock *vb);
    virtual void ProcessLastBlock(VectorBlock *vb);

};


class ILDAPatSeqEntry: public FXPatSeqEntry {
public:
    ILDAPatSeqEntry();

protected:
    virtual void AcceptVectorBlock(VectorBlock* vb);
    virtual void ProcessStartBlock(VectorBlock *vb);
    virtual void ProcessLastBlock(VectorBlock *vb);
};


class PatSeqEntryPatchData {
public:
    PatSeqEntryPatchData(int index, FXPatSeqEntry* originalEntry);
    int Index();
    FXPatSeqEntry* OriginalEntry();
private:
    int m_index;
    FXPatSeqEntry* m_originalEntry;
};


// inline definitions

inline unsigned32 FXPatSeqEntry::SQSO() 
{
    return m_SQSO;
}

inline unsigned32 FXPatSeqEntry::SQCN()
{
    return m_SQCN;
}

inline unsigned32 FXPatSeqEntry::SQSA()
{
    return m_SQSA;
}

inline bool FXPatSeqEntry::EndBit()
{
    return (m_SQSA & ST_END_OF_PATTERN) ? true : false;
}

inline bool FXPatSeqEntry::IgnoreFail()
{
    return (m_SQSA & ST_IGNORE_FAIL) ? true : false;
}

inline SEQ_ENTRY_TYPE  FXPatSeqEntry::Type()
{
    return (SEQ_ENTRY_TYPE)((m_SQSO & PT_MASK) >> PT_SHIFT);
}

inline void FXPatSeqEntry::SetEndBit(bool endBit) 
{
    if (endBit)
        m_SQSA |= ST_END_OF_PATTERN;
    else
        m_SQSA &= (~ST_END_OF_PATTERN);

    m_writtenToHardware = false;
}

inline void FXPatSeqEntry::SetIgnoreFail(bool ignoreFail)
{
    if (ignoreFail)
        m_SQSA |= ST_IGNORE_FAIL;
    else
        m_SQSA &= ~ST_IGNORE_FAIL;

    m_writtenToHardware = false;
}

inline void FXPatSeqEntry::SetType(SEQ_ENTRY_TYPE type)
{
    m_SQSO = (type << PT_SHIFT) | (m_SQSO & (~PT_MASK));
    m_writtenToHardware = false;
}

inline const char* FXPatSeqEntry::TypeStr()
{
    const char* result = ptToStr[Type()];
    return result;
}

inline void CPMPatSeqEntry::SetSourceSelectMode(int mode)
{
    if (mode > 3)
        mode = 3;
    m_SQCN = (m_SQCN & (~SSEL_MODE_MASK)) | CPM_SSEL_MODE[mode];
    m_writtenToHardware = false;
}

inline int CPMPatSeqEntry::SourceSelectMode() const
{
    int result = (m_SQCN & SSEL_MODE_MASK) >> SSEL_MODE_SHIFT;
    return result;
}

inline PatSeqEntryPatchData::PatSeqEntryPatchData(int index, FXPatSeqEntry* originalEntry)
    : m_index(index), m_originalEntry(originalEntry)
{

}

inline int PatSeqEntryPatchData::Index()
{
    return m_index;
}

inline FXPatSeqEntry::FXPatSeqEntry(const FXPatSeqEntry& pse)
{
    *this = pse;
}

inline FXPatSeqEntry& FXPatSeqEntry::operator=(const FXPatSeqEntry& pse)
{
    m_SQSA = pse.m_SQSA;
    m_SQSO = pse.m_SQSO;
    m_SQCN = pse.m_SQCN;
    m_vectorBlocks = pse.m_vectorBlocks;
    m_writtenToHardware = pse.m_writtenToHardware;

    return (*this);
}

inline FXPatSeqEntry* PatSeqEntryPatchData::OriginalEntry()
{
    return m_originalEntry;
}


#endif //FXPATSEQENTRY_H

