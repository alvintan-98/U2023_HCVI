#ifndef FXPATTERNLOADDATA_H
#define FXPATTERNLOADDATA_H

#include <EVm_Include.h>
#include <PatternList.h>
#include "FXPatSequence.h"
#include <FXPatternShadow.h>
#include <Pgid.hxx>
#include <map>

// support class to use in STL map<> template
struct ltstr {
	bool operator()(const char* s1, const char* s2) const {
		return strcmp(s1, s2) < 0;
	}
};

typedef std::map<const char*, int, ltstr> NameToPgidMap;

enum MSD_SEGMENT_MODE {
    MSD_SEGMENT_UNKNOWN,
    MSD_SEGMENT_PER_SITE,
    MSD_SINGLE_SEGMENT
};

class DSPSendInitRec {
public:
    DSPSendInitRec() : cpmAddr(INVALID_ADDR), dspSegmentID(INVALID_ADDR), dspSegmentAddr(INVALID_ADDR) {}
    DSPSendInitRec(unsigned int aCPMAddr, unsigned int aDSPSegmentID, unsigned int aDSPSegmentAddr = 0) 
        : cpmAddr(aCPMAddr), dspSegmentID(aDSPSegmentID), dspSegmentAddr(aDSPSegmentAddr) {}

    unsigned int cpmAddr;
    unsigned int dspSegmentID;
    unsigned int dspSegmentAddr;
};

class FXPatternLoadData: public PatternFile {
public:
	FXPatternLoadData();

	FXPatternLoadData (const char *name, const char *fullName, Pattern *pattern, bool noDelete = 0);

	virtual ~FXPatternLoadData();

	PatternSequence* GetPatternSequence() {return m_patternSequence;}
	const PatternSequence* GetPatternSequence() const {return m_patternSequence;}

	int VSegID() const {return 0;}
	int32 VSegmentMask() const {return 0x00000001;}

	unsigned int PatternSequenceAddr() const {return m_patternSequence->StartAddr();}
	void SetPatternSequenceAddr(unsigned int seqStartAddr) {m_patternSequence->SetStartAddr(seqStartAddr);}

	void ClearChanMapPgids();
	void StoreChanMapPgid(const char* name, const EV_Pgid& pgid);

	// exposed for msd_unload_pattern_file() only
	// should not be used anywhere else
	//const NameToPgidMap& GetChanMapToPgid() const {return m_chanMapToPgid;}

	const EV_Pgid& UsedPins() const {return m_usedPins;}
	EV_Pgid& UsedPins() {return m_usedPins;}
	void SetUsedPins(const EV_Pgid& pins) {m_usedPins = pins;}

    void ClearWaveTypePins();


    const EV_Pgid& DspSendPins() const {return m_dspSendPins;}
    void SetDspSendPins(const EV_Pgid& dspSendPins) {m_dspSendPins = dspSendPins;}

	EVP_ExecutionMode ExecutionMode() const {return m_execMode;}
	void SetExecutionMode(EVP_ExecutionMode execMode) {m_execMode = execMode;}

	virtual void InitFromSharedMemory(const PatternFileData& pfd);
	virtual void WriteToSharedMemory(PatternFileData& pfd);

    bool CPMOverlayCreated() const;
    bool IsSwappedOut() const;
    void SetSwappedOut(bool value);
    int32 GetCPMOverlayID() const;
    void SetCPMOverlayID(int32 id);
    bool HWMultisiteAvailable() const {return m_isHWMultisiteAvailable;}
    void SetHWMultisiteAvailable(bool value) {m_isHWMultisiteAvailable = value;}
    void ClearSegIDs();

    const EV_Pgid& FirstPin() const {return m_firstPin;}
    void SetFirstPin(const EV_Pgid& pin) {m_firstPin = pin;}

    const EV_Pgid& BurstWaitPins() const {return m_burstWaitPins;}
    void SetBurstWaitPins(const EV_Pgid& pgid) {m_burstWaitPins = pgid;}

    bool HasKeepAlive() const {return m_hasKeepAlive;}
    void SetHasKeepAlive(bool hasKeepAlive) {m_hasKeepAlive = hasKeepAlive;}

    unsigned int KeepAliveOffset() const {return m_kaOffset;}
    void SetKeepAliveOffset(unsigned int value) {m_kaOffset = value;}

    time_t GetFileModificationTime() const {return m_fileModificationTime;}
    void SetFileModificationTime(time_t t) {m_fileModificationTime = t;}
protected:
	EVP_ExecutionMode m_execMode; 
	PatternSequence* m_patternSequence;
	NameToPgidMap m_chanMapToPgid;
    NameToPgidMap m_waveTypeToPgid;

	EV_Pgid m_usedPins;
    EV_Pgid m_dspSendPins;
    //FX1SharedPatternLoadData* m_sharedPFD;

	int32 m_CPMOverlayID;
    bool m_isSwappedOut;

    vector<DSPSendInitRec> m_dspSendInitList;
    bool m_isHWMultisiteAvailable;
    int m_chanSegID[Num_MSD_PECs];
    int m_segID[Num_MSD_PECs];
    EV_Pgid m_firstPin;
    EV_Pgid m_burstWaitPins;

    bool m_hasKeepAlive;
    unsigned int m_kaOffset;

    time_t m_fileModificationTime;

	void Init(void); 
};

class TSetRec
{
public:
	TSetRec();
	TSetRec(const char* name);

	const char* Name() const {return m_name;}
	void SetName(const char* name);
	int IncRefCount() {return ++m_refCount;}
	int DecRefCount() {return m_refCount ? --m_refCount : 0;}
	int RefCount() const {return m_refCount;}
	void SetRefCount(int value) {m_refCount = value;}
private:
	int m_refCount;
	char m_name[256];
};

typedef TSetRec* TSetRecPtr;

class TSetList
{
public:
	TSetList(FX1SharedPatternList* spl);
	void RemoveTSet(const char* name);
	int FindTSet(const char* name);
	TSetRec* GetTSetRec(int i);
	int TSetCount();
    void Clear();
private:
	FX1SharedPatternList* m_patternListShadow;
	TSetRec m_tSet[MSD_MAX_TSET_COUNT];
};

class FXInstrumentShadow;

class FXPatternList: public PatternList {
public:
    FXPatternList(FXInstrumentShadow* fxShadow);

	virtual ~FXPatternList();

	const FXPatternLoadData *FirstPatternFile(void)  const {return (const FXPatternLoadData*) PatternList::FirstPatternFile();}
	const FXPatternLoadData *CurPatternFile  (void)  const {return (const FXPatternLoadData*) PatternList::CurPatternFile();}
	const FXPatternLoadData *FindPatternFile (const char *name) const {return (const FXPatternLoadData*) PatternList::FindPatternFile(name);}
    const bool                CurPatternFile  (const char  *patternName) {return PatternList::CurPatternFile(patternName);}
    


	// Timing sets are accounted for in a dynamic array
	// The index in array returned by FindTimingSet() is also hardware tset index 
	// as assigned and used by pattern loader.
	// When patterns are unloaded, certain locations in the array 
	// are no longer used and are assigned NULL value. These locations are reused when new
	// patterns with new timing sets are loaded. GetTSetRec() returns whatever location contains,
	// GetTSetRec(i) will return NULL for unused locations.
	TSetRec* GetTSetRec(int i);
	int TSetListSize(); // current size of timing set list. Not all of the elements may be in use.

	const EV_Pgid& AllUsedPins() const {return m_usedPins;}

    void ClearUsedPins();

	void RemovePatternTimingSets(const Pattern* p);
    void RemoveAllTimingSets();

    MSD_SEGMENT_MODE SegmentMode() const {return m_segmentMode;}
    void SetSegmentMode(MSD_SEGMENT_MODE segmentMode) {m_segmentMode = segmentMode;}
    void SaveToSharedMemory();

protected:
	TSetList*    m_tSetList;

	EV_Pgid m_usedPins;
	bool m_usedPinsAllocated;
    MSD_SEGMENT_MODE m_segmentMode;

	virtual void AfterAddPatternFile(PatternFile *patternFile, BOOL addToShared);
	virtual void BeforeRemovePatternFile(PatternFile *patternFile, BOOL deleteFromShared);

	virtual void CreateSharedPatternListData();

	void AddPatternPins(const FXPatternLoadData* pf);
	virtual PatternFile* CreatePatternFile(const PatternFileData* pfd);
private:
    // create from scratch;
    FXPatternList();

    FXInstrumentShadow* m_fxShadow;
};


// Need this wrapper class because FX1SharedPatternList
// can not support SharedPatternListBase interface.
// FX1SharedPatternList object is not instantiated "properly"
// but rather is mapped into allocated shared memory space,
// so it's virtual method table is not initialized and virtual
// fuctions can not be used.
class FXSharedPatternListInterface: public SharedPatternListBase
{
 public:  
     // create or connect to shared memory segment
     FXSharedPatternListInterface(FXInstrumentShadow* fxShadow);

     virtual ~FXSharedPatternListInterface();

     virtual const PatternFileData* GetPatternData (const char *name) const ;
     virtual const PatternFileData* GetPatternData (const PatternFileID patternFileID) const;
     virtual const PatternFileData* GetPatternData (int index) const;

	 virtual PatternFileData* GetPatternData (const char *name);
     virtual PatternFileData* GetPatternData (const PatternFileID patternFileID);
     virtual PatternFileData* GetPatternData (int index);

     virtual int PatternFileCount(void) const;

 protected:
	 FX1SharedPatternList* m_spl;
//     RevisionNumber  *m_revisionNumber;
//     PatternFileID   *m_nextID;
//     CurPatternRec   *m_curPatternRec;
//     PatternFileData *m_patternFileData;

     virtual PatternFileID GetNextID();
     virtual PatternFileData *GetNextFileData();
     virtual unsigned int GetPatternFileDataSize() const;
};


//class FXPatternLoadData;
//class Pattern;
//class PatternSequence;

// Convenience access functions
// Implemented in FXInstrumentShadow.cpp

extern MSD_ETIC_API FXPatternList* MSDPatternList(); 


// inline definitions

inline bool FXPatternLoadData::CPMOverlayCreated() const
{
    return GetCPMOverlayID() != static_cast<int32>(INVALID_ADDR);
}

inline bool FXPatternLoadData::IsSwappedOut() const
{
////    if (m_sharedPFD)
////        m_isSwappedOut = m_sharedPFD->IsSwappedOut();
    return m_isSwappedOut;
}

inline void FXPatternLoadData::SetSwappedOut(bool value)
{
////    if (m_sharedPFD)
////        m_sharedPFD->SetSwappedOut(value);    
    m_isSwappedOut = value;
}

inline int32 FXPatternLoadData::GetCPMOverlayID() const
{
////    if (m_sharedPFD) 
////        m_CPMOverlayID = m_sharedPFD->GetCPMOverlayID();
    return m_CPMOverlayID;
}

inline void FXPatternLoadData::SetCPMOverlayID(int32 id)
{
////    if (m_sharedPFD) 
////        m_sharedPFD->SetCPMOverlayID(id);
    m_CPMOverlayID = id;
}

inline TSetRec::TSetRec(): m_refCount(0)
{
	m_name[0] = '\0';
}


inline TSetRec::TSetRec(const char* name) : m_refCount(0)
{
	SetName(name);
}

inline void TSetRec::SetName(const char* name)
{
    strncpy(m_name, name, 255);
    m_name[255] = '\0';
}


#endif // FXPATTERNLOADDATA_H
