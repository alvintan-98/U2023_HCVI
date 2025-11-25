#include "FXPatternLoadData.h"
#include <EVm_ChanMapImp.h>
#include <EVm_Iterator.h>
#include <EVm_Exception.h>
#include "msd/etic/EVm_Trace.h"
#include <FXInstrumentShadow.h>

FXPatternLoadData::FXPatternLoadData() : PatternFile()
{
    Init();
}

FXPatternLoadData::FXPatternLoadData (const char *name, const char *fullName, Pattern *pattern, bool noDelete)
    : PatternFile(name, fullName, pattern, noDelete)
{
    Init();
}

FXPatternLoadData::~FXPatternLoadData()
{
     if (m_patternSequence) {
         delete m_patternSequence;
         m_patternSequence = (PatternSequence*) 0;
     }
}

void FXPatternLoadData::Init(void)
{ 
    m_patternSequence = (PatternSequence*) 0;
    m_execMode = EVP_ExecuteNormal;
    m_CPMOverlayID = INVALID_ADDR;
    m_isSwappedOut = false;

    m_hasKeepAlive = false;
    m_kaOffset = INVALID_ADDR;

    SetSVMBase(INVALID_ADDR);
    SetLVMBase(INVALID_ADDR);

    ClearSegIDs();
}


void FXPatternLoadData::ClearSegIDs()
{
    m_isHWMultisiteAvailable = false;
    for (int i = 0; i < Num_MSD_PECs; i++) {
        m_chanSegID[i] = -1;
        m_segID[i] = -1;
    }
}


void FXPatternLoadData::InitFromSharedMemory(const PatternFileData& pfd)
{
	PatternFile::InitFromSharedMemory(pfd);
	const FX1SharedPatternLoadData& fxpfd = (const FX1SharedPatternLoadData&) pfd;

	m_execMode = fxpfd.GetExecutionMode();
	ClearChanMapPgids();

	const char* name;
	for (int i = 0; i < fxpfd.GetChanMapListSize(); i++) {
		name = fxpfd.ChanMapData(i).GetName();
		EV_Pgid pgid(fxpfd.ChanMapData(i).GetPgid());
		StoreChanMapPgid(name, pgid);
	}

	m_usedPins = fxpfd.GetUsedPinsPgid();
    m_burstWaitPins = fxpfd.GetBurstWaitPinsPgid();

    m_hasKeepAlive = fxpfd.HasKeepAlive();
    m_kaOffset = fxpfd.GetKeepAliveOffset();
}

void FXPatternLoadData::WriteToSharedMemory(PatternFileData& pfd)
{
	PatternFile::WriteToSharedMemory(pfd);
	FX1SharedPatternLoadData& fxpfd = (FX1SharedPatternLoadData&) pfd;
	fxpfd.SetExecutionMode(ExecutionMode());

	NameToPgidMap::iterator i = m_chanMapToPgid.begin();
	const char* name;
	int pgid;
	int n = 0;
	while (i != m_chanMapToPgid.end()) {
		name = (*i).first;
		pgid = (*i).second;
		fxpfd.ChanMapData(n).SetName(name);
		fxpfd.ChanMapData(n).SetPgid(pgid);
		n++;
		i++;
	}

	fxpfd.SetUsedPinsPgid(m_usedPins);
    fxpfd.SetBurstWaitPinsPgid(m_burstWaitPins);

    fxpfd.SetHasKeepAlive(m_hasKeepAlive);
    fxpfd.SetKeepAliveOffset(m_kaOffset);

////    m_sharedPFD = &fxpfd;
}


void FXPatternLoadData::ClearChanMapPgids()
{
    // Deallocate used Pgids
    for (NameToPgidMap::const_iterator i = m_chanMapToPgid.begin(); i != m_chanMapToPgid.end(); i++){
        MSDDeallocatePgid((*i).second);
    }	
	m_chanMapToPgid.clear();
}

void FXPatternLoadData::StoreChanMapPgid(const char* name, const EV_Pgid& pgid)
{
	m_chanMapToPgid[name] = int(pgid);
}


void FXPatternLoadData::ClearWaveTypePins()
{
    for (NameToPgidMap::const_iterator i = m_waveTypeToPgid.begin(); i != m_waveTypeToPgid.end(); i++){
        MSDDeallocatePgid((*i).second);
    }	
    m_waveTypeToPgid.clear();
}


// create from scratch;
FXPatternList::FXPatternList(FXInstrumentShadow* fxShadow) 
	: PatternList(false, 0), m_usedPins(TR_NULL_PIN), m_usedPinsAllocated(false), 
	m_tSetList(NULL), m_fxShadow(fxShadow)
{
	InitFromSharedMemory();
	m_tSetList = new TSetList(&m_fxShadow->System().PatternList());
    m_segmentMode = MSD_SEGMENT_UNKNOWN;
}

FXPatternList::~FXPatternList()
{
    if (m_usedPinsAllocated) 
        MSDDeallocatePgid(m_usedPins);
    if (m_tSetList)
        delete m_tSetList;
}

PatternFile* FXPatternList::CreatePatternFile(const PatternFileData* pfd)
{
	PatternFile* pf = new FXPatternLoadData();
	if (pfd)
		pf->InitFromSharedMemory(*pfd);
	return pf;
}

void FXPatternList::AddPatternPins(const FXPatternLoadData* pf)
{
    const EV_Pgid& usedPins = pf->UsedPins();
    if (!usedPins.Valid()) {
        sprintf(traceBuf, "Internal loader error: FXPatternList::AddPatternPins(const Pattern* p): invalid pattern label pins in pattern \"%s\"", pf->GetName());
        throw base_msd_exception(traceBuf, __FILE__, __LINE__);
    }

	if (!m_usedPinsAllocated) {
        m_usedPins = MSDCreatePgid();
		m_usedPinsAllocated = true;
	}

    MSDUnlockPgid(m_usedPins);
	{
		MsdPinIterator i(usedPins);
		for (i.Start(); !i.Done(); i.Next())
			m_usedPins+=i.Pin();
	}
    MSDLockPgid(m_usedPins);
}


void FXPatternList::RemoveAllTimingSets()
{
    m_tSetList->Clear();
}

void FXPatternList::RemovePatternTimingSets(const Pattern* p)
{
    const TimingSet* ts = NULL;
    int numTSets =  p->NumTimingSets();
    for (int i = 0; i < numTSets; i++) {
        ts = p->GetAtTimingSet(i);
        m_tSetList->RemoveTSet(ts->Name());
    }
}


TSetRec* FXPatternList::GetTSetRec(int i)
{
    return m_tSetList->GetTSetRec(i);
}

int FXPatternList::TSetListSize()
{
    return m_tSetList->TSetCount();
}

void FXPatternList::AfterAddPatternFile(PatternFile *patternFile, BOOL addToShared)
{
    const Pattern* p = patternFile->GetPattern();
    if (p) {
		// Timing sets are added explicitly by MsdPatternLoader
		// do not add them here again
        // AddPatternTimingSets(p);
		FXPatternLoadData* pf = (FXPatternLoadData*)patternFile;
        AddPatternPins(pf);
    }

    if (NumPatternFiles() == 1) {
        // just added the first pattern. Need to override default current pattern setting
        CurPatternFile(NULL);
    }
}

void FXPatternList::BeforeRemovePatternFile(PatternFile *patternFile, BOOL deleteFromShared)
{
    const Pattern* p = patternFile->GetPattern();
	if (p && deleteFromShared) {
        RemovePatternTimingSets(p);
	}
}

void FXPatternList::CreateSharedPatternListData()
{
	m_sharedData = new FXSharedPatternListInterface(m_fxShadow);
}

void FXPatternList::ClearUsedPins()
{
    if (m_usedPinsAllocated)
        MSDDeallocatePgid(m_usedPins);
    
    m_usedPinsAllocated = false;
    m_usedPins = TR_NULL_PIN;
}

void FXPatternList::SaveToSharedMemory()
{
    FXPatternLoadData *pf;
    FX1SharedPatternLoadData* fxpfd;
    for (int i = 0; i < m_sharedData->PatternFileCount(); i++) {
        fxpfd = (FX1SharedPatternLoadData*) m_sharedData->GetPatternData(i);
        pf = (FXPatternLoadData*) IntFindPatternFile(fxpfd->patternFileName);
        if (pf) {
            fxpfd->SetSwappedOut(pf->IsSwappedOut());
			fxpfd->SetCPMOverlayID(pf->GetCPMOverlayID());
        }
    }

    if (m_curPatternFile) 
        m_sharedData->SetCurrentPattern(m_curPatternFile->GetID());
    else
        m_sharedData->SetCurrentPattern((PatternFileID)0);
}

TSetList::TSetList(FX1SharedPatternList* spl)
{
	memset(m_tSet, 0, sizeof(m_tSet));
	m_patternListShadow = spl;
}


void TSetList::RemoveTSet(const char* name)
{
    int i = FindTSet(name);
    if (i > -1) 
        m_patternListShadow->GetTSet(i).DecRefCount();
}

int TSetList::FindTSet(const char* name)
{
    int i;
    for (i = 0; i < FX1_NUM_AVAILABLE_TSETS; i++) {
		FX1SharedTSet& tset = m_patternListShadow->GetTSet(i);	
		if (tset.GetRefCount() && _stricmp(tset.GetName(), name) == 0)
            return i;
    }
    
    return -1;
}


TSetRec* TSetList::GetTSetRec(int i)
{
	TSetRec& tsr = m_tSet[i];
	FX1SharedTSet& tset = m_patternListShadow->GetTSet(i);
	tsr.SetName(tset.GetName());
	tsr.SetRefCount(tset.GetRefCount());

	if (tsr.RefCount() == 0)
		return NULL;
	else
		return &tsr;
}

int TSetList::TSetCount()
{
    return FX1_NUM_AVAILABLE_TSETS;
}

void TSetList::Clear()
{
    for (int i = 0; i < FX1_NUM_AVAILABLE_TSETS; i++) 
        m_patternListShadow->GetTSet(i).Free();
}

FXSharedPatternListInterface::FXSharedPatternListInterface(FXInstrumentShadow* fxShadow) 
	: SharedPatternListBase()
{
	m_spl = &(fxShadow->System().PatternList());
	m_curPatternRec = &(m_spl->GetCurPatternRec());
}

FXSharedPatternListInterface::~FXSharedPatternListInterface() 
{

}

PatternFileData* FXSharedPatternListInterface::GetPatternData (const char *name)
{
	if (NULL == m_spl || NULL == name || '\0' == *name) 
		return NULL;

	for (int i = 0; i < FX1_SHADOW_PATTERN_COUNT; i++) {
		FX1SharedPatternLoadData& pfd = m_spl->GetPatternLoadData(i);
		if (pfd.patternFileID > 0 && strcmp(name, pfd.patternFileName) == 0)
			return &pfd;
	}
	return NULL;
}

PatternFileData* FXSharedPatternListInterface::GetPatternData (const PatternFileID patternFileID)
{
	if (NULL == m_spl || 0 == patternFileID) 
		return NULL;

	for (int i = 0; i < FX1_SHADOW_PATTERN_COUNT; i++) {
		FX1SharedPatternLoadData& pfd = m_spl->GetPatternLoadData(i);
		if (pfd.patternFileID == patternFileID)
			return &pfd;
	}

	return NULL;
}

PatternFileData* FXSharedPatternListInterface::GetPatternData (int index)
{
	if (NULL == m_spl || index < 0 || index >= FX1_SHADOW_PATTERN_COUNT) 
		return NULL;

	FX1SharedPatternLoadData& pfd = m_spl->GetPatternLoadData(index);
	if (pfd.patternFileID)
		return &pfd;
	else
		return NULL;
}

const PatternFileData* FXSharedPatternListInterface::GetPatternData (const char *name) const
{
	if (NULL == m_spl || NULL == name || '\0' == *name) 
		return NULL;

	for (int i = 0; i < FX1_SHADOW_PATTERN_COUNT; i++) {
		FX1SharedPatternLoadData& pfd = m_spl->GetPatternLoadData(i);
		if (pfd.patternFileID > 0 && strcmp(name, pfd.patternFileName) == 0)
			return &pfd;
	}
	return NULL;
}

const PatternFileData* FXSharedPatternListInterface::GetPatternData (const PatternFileID patternFileID) const
{
	if (NULL == m_spl || 0 == patternFileID) 
		return NULL;

	for (int i = 0; i < FX1_SHADOW_PATTERN_COUNT; i++) {
		FX1SharedPatternLoadData& pfd = m_spl->GetPatternLoadData(i);
		if (pfd.patternFileID == patternFileID)
			return &pfd;
	}

	return NULL;
}

const PatternFileData* FXSharedPatternListInterface::GetPatternData (int index) const
{
	if (NULL == m_spl || index < 0 || index >= FX1_SHADOW_PATTERN_COUNT) 
		return NULL;

	FX1SharedPatternLoadData& pfd = m_spl->GetPatternLoadData(index);
	if (pfd.patternFileID)
		return &pfd;
	else
		return NULL;
}

int FXSharedPatternListInterface::PatternFileCount(void) const
{
    int n = 0;
    while (n < FX1_SHADOW_PATTERN_COUNT && m_spl->GetPatternLoadData(n).patternFileID) 
        n++;

    return n;
}

PatternFileID FXSharedPatternListInterface::GetNextID()
{
	PatternFileID id = m_spl->GetNextID();
    return id;
}

PatternFileData* FXSharedPatternListInterface::GetNextFileData()
{
	if (NULL == m_spl)
		return NULL;

	for (int i = 0; i < FX1_SHADOW_PATTERN_COUNT; i++) {
		FX1SharedPatternLoadData& pfd = m_spl->GetPatternLoadData(i);
		if (0 == pfd.patternFileID)
			return &pfd;
	}

	return NULL;
}

unsigned int FXSharedPatternListInterface::GetPatternFileDataSize() const
{
    return sizeof(FX1SharedPatternLoadData);
}

