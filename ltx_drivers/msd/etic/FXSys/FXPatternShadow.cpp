#include <FXPatternShadow.h>

FX1SharedTSet::FX1SharedTSet()
{
    Init();
}

void FX1SharedTSet::Init()
{
    InitTiming();
	m_tsetName[0] = '\0';
	m_refCount = 0;
}

void FX1SharedTSet::InitTiming()
{
    m_t0_period = m_c0_period = TR_NO_FLOAT;
}

FX1SharedPatternLoadData::FX1SharedPatternLoadData()
{
	Init();
}

void FX1SharedPatternLoadData::Init()
{
	revisionNumber = 0;
	patternFileID = 0;
	patternFileName[0] = '\0';
	fullPatternFileName[0] = '\0';
	patternSVMBase = 0;
	patternLVMBase = 0;
	patternParallelMode = FALSE;
	loadMode = 0;
    m_execMode = EVP_ExecuteNormal;
	m_usedPinsPgid = TR_NULL_PIN;
    m_burstWaitPinsPgid = TR_NULL_PIN;
    m_CPMOverlayID = INVALID_ADDR;

    m_hasKeepAlive = false;
    m_kaOffset = INVALID_ADDR;

	InitChanMaps();
}

void FX1SharedPatternLoadData::InitChanMaps()
{
	m_chanMapListSize = 0;
	for (int i = 0; i <= FX1_SHADOW_CHAN_MAP_LIST_LENGTH; i++)
		m_chanMapList[i].Init();
}

FX1SharedPatternList::FX1SharedPatternList()
{
    Init();
}

void FX1SharedPatternList::Init()
{
	m_revisionNumber = 0;
	m_nextID = 1;
	m_curPattern.revisionNumber = 0;
	m_curPattern.patternFileID = 0;

    // Can not use InitTiming(), because need to clear the timing set allocation as well
    for (int i = 0; i < Num_MSD_TimeSets; i++) 
        m_timesets[i].Init();

    InitPatterns();
}

void FX1SharedPatternList::InitTiming()
{
    for (int i = 0; i < Num_MSD_TimeSets; i++) 
        m_timesets[i].InitTiming();
}

void FX1SharedPatternList::InitPatterns()
{
    for (int i = 0; i < FX1_SHADOW_PATTERN_COUNT; i++) 
        m_patternFiles[i].Init();
}


FX1SharedWaveformList::FX1SharedWaveformList()
{
    Init();
}

void FX1SharedWaveformList::Init() 
{
    m_size = 0;
}

