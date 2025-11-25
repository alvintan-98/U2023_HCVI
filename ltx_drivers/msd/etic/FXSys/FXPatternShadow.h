#ifndef FXPATTERNSHADOW_H
#define FXPATTERNSHADOW_H
#include <FXConst.h>
#include <SharedPatternData.h>
#include <string>
#include <EV_Attr.hxx> // EVP_ExecutionMode

const int FX1_SHADOW_CHAN_MAP_NAME_LENGTH = 64;
const int FX1_SHADOW_CHAN_MAP_LIST_LENGTH = 64;
const int FX1_SHADOW_PATTERN_COUNT = 256;
const int FX1_SHADOW_TSET_NAME_LENGTH = 64;

class FX1SharedChanMapData {
public:
	FX1SharedChanMapData();
	void Init();
	const char* GetName() const {return m_chanMapName;}
	void SetName(const char* name);
	int GetPgid() const {return m_pgid;}
	void SetPgid(int pgid) {m_pgid = pgid;}
private:
	char m_chanMapName[FX1_SHADOW_CHAN_MAP_NAME_LENGTH];
	int m_pgid;
};

class FX1SharedPatternLoadData : public PatternFileData
{
public:
	FX1SharedPatternLoadData();
	void Init();
	void InitChanMaps();

	EVP_ExecutionMode GetExecutionMode() const {return m_execMode;}
	void SetExecutionMode(EVP_ExecutionMode mode) {m_execMode = mode;}

	int GetChanMapListSize() const {return m_chanMapListSize;}
	void SetChanMapListSize(int size) {m_chanMapListSize = size;};
	const FX1SharedChanMapData& ChanMapData(int i) const;
	FX1SharedChanMapData& ChanMapData(int i);

	int GetUsedPinsPgid() const {return m_usedPinsPgid;}
	void SetUsedPinsPgid(int pgid) {m_usedPinsPgid = pgid;}

    int GetBurstWaitPinsPgid() const {return m_burstWaitPinsPgid;}
    void SetBurstWaitPinsPgid(int pgid) {m_burstWaitPinsPgid = pgid;}

    bool IsSwappedOut() const {return m_isSwappedOut != 0 ? true : false;}
    void SetSwappedOut(bool value) {m_isSwappedOut = value;}

    int32  GetCPMOverlayID() const {return m_CPMOverlayID;}
    void SetCPMOverlayID(int32 id) {m_CPMOverlayID = id;}

    bool HasKeepAlive() const {return m_hasKeepAlive;}
    void SetHasKeepAlive(bool value) {m_hasKeepAlive = value;}

    unsigned int GetKeepAliveOffset() const {return m_kaOffset;}
    void SetKeepAliveOffset(unsigned int value) {m_kaOffset = value;}
private:
//  Inherited from PatternFileData:
//    RevisionNumber	       revisionNumber;
//    PatternFileID 	       patternFileID;
//    char				   patternFileName[MAX_NAME_SIZE];
//    char				   fullPatternFileName[MAX_NAME_SIZE];
//    unsigned int		   patternSVMBase;
//    unsigned int          patternLVMBase;
//    BOOL	               patternParallelMode;
//    unsigned short			loadMode;
    EVP_ExecutionMode m_execMode; 
	int m_chanMapListSize;
	int m_usedPinsPgid;
    int m_burstWaitPinsPgid;
	FX1SharedChanMapData m_chanMapList[FX1_SHADOW_CHAN_MAP_LIST_LENGTH + 1]; // one extra element for out-of-range requests
    int32 m_CPMOverlayID;
    int m_isSwappedOut;

    bool m_hasKeepAlive;
    unsigned int m_kaOffset;
};

class FX1SharedTSet {
public:
    FX1SharedTSet();
    void Init();
    void InitTiming();
    
    void SetT0Period (const double period)
        {m_t0_period = period;}
    void GetT0Period (double& period)
        {period = m_t0_period;}

    void SetC0Period (const double period)
        {m_c0_period = period;}
    void GetC0Period (double& period)
        {period = m_c0_period;}

	const char* GetName() const {return m_tsetName;}
	void SetName(const char* name);
	int GetRefCount() const {return m_refCount;}
	int IncRefCount() {return ++m_refCount;}
	int DecRefCount() {return m_refCount ? --m_refCount : 0;}
    void Free() {m_refCount = 0;}
private:
    double   m_t0_period;       // The user setting for the timeset period.
                                // TR_NO_FLOAT indicates that it's undefined.
    double   m_c0_period;       // The user setting for the sync clock period.
                                // TR_NO_FLOAT indicates that it's undefined.
	char m_tsetName[FX1_SHADOW_TSET_NAME_LENGTH];
	int m_refCount;
};

class FX1SharedPatternList {
public:
    FX1SharedPatternList();
    void Init();
    void InitTiming ();
    void InitPatterns ();

    void SetTSetT0Period (const int tset, const double period)
        {m_timesets[tset].SetT0Period(period);}
    void GetTSetT0Period (const int tset, double& period)
        {m_timesets[tset].GetT0Period(period);}

    void SetTSetC0Period (const int tset, const double period)
        {m_timesets[tset].SetC0Period(period);}
    void GetTSetC0Period (const int tset, double& period)
        {m_timesets[tset].GetC0Period(period);}

	FX1SharedTSet& GetTSet(int tset) {return m_timesets[tset];}
	
	RevisionNumber GetRevisionNumber() const {return m_revisionNumber;}
	void SetRevisionNumver(RevisionNumber value) {m_revisionNumber = value;}
	
	PatternFileID GetNextID() {return m_nextID++;}
	FX1SharedPatternLoadData& GetPatternLoadData(int i) {return m_patternFiles[i];}
	CurPatternRec& GetCurPatternRec() {return m_curPattern;}
private:
	RevisionNumber  m_revisionNumber;
	PatternFileID   m_nextID;
	CurPatternRec   m_curPattern;

	FX1SharedTSet m_timesets[Num_MSD_TimeSets];
	FX1SharedPatternLoadData m_patternFiles[FX1_SHADOW_PATTERN_COUNT];
};

class FX1SharedWaveformList {
public:
    FX1SharedWaveformList();
    void Init();
private:
    int m_size;
};

// inline definitions
inline FX1SharedChanMapData::FX1SharedChanMapData()
{
	Init();
}

inline void FX1SharedChanMapData::Init()
{
	m_pgid = TR_NULL_PIN;
	m_chanMapName[0] = '\0';
}

inline void FX1SharedChanMapData::SetName(const char* name) 
{
	strncpy(m_chanMapName, name, sizeof(m_chanMapName));
	m_chanMapName[sizeof(m_chanMapName) - 1] = '\0';
}

inline const FX1SharedChanMapData& FX1SharedPatternLoadData::ChanMapData(int i) const 
{
	if (i >= 0 && i < FX1_SHADOW_CHAN_MAP_LIST_LENGTH)
		return m_chanMapList[i];
	else
		return m_chanMapList[FX1_SHADOW_CHAN_MAP_LIST_LENGTH];
}

inline FX1SharedChanMapData& FX1SharedPatternLoadData::ChanMapData(int i) 
{
	if (i >= 0 && i < FX1_SHADOW_CHAN_MAP_LIST_LENGTH)
		return m_chanMapList[i];
	else
		return m_chanMapList[FX1_SHADOW_CHAN_MAP_LIST_LENGTH];
}

inline void FX1SharedTSet::SetName(const char* name)
{
	strncpy(m_tsetName, name, sizeof(m_tsetName));
	m_tsetName[sizeof(m_tsetName) - 1] = '\0';
}

#endif // FXPATTERNSHADOW_H
