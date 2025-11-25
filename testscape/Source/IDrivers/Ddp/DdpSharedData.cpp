/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#include <string>
#include "../../IDrivers/DynamicDigital/Include/DdpCommon.h"
#include "DdpPinList.h"
#include "../ISharedMemory.h"


//#include "../IDriversRes.h"
//#include "../StepBusIo.h"
//#include "DdpDIDriver.h"
//#include "DdpAIDriver.h"
//#include "DdpLIDriver.h"
//#include "DdpVCDExport.h"
//#include "DdpPinList.h"
//#ifdef WIN32
//#include "OemRegistry.h"
//#endif

char* SharedDdpData::m_start;

void SharedDdpData::SetSharedMemoryPtr(void *ptr)
{
	m_start = (char*) ptr;
	SharedPatternList::SetSharedMemoryPtr(ptr);

	if (ptr) {
		int patternDataSize = SharedPatternList::GetSharedMemorySize();
		int waveformDataSize = SharedWaveformData::GetSharedMemorySize();

		SharedWaveformData::SetSharedMemoryPtr((char*)ptr + patternDataSize);
		VPinMap::SetSharedMemoryPtr((char*)ptr + patternDataSize + waveformDataSize);
	}
	else {
		SharedWaveformData::SetSharedMemoryPtr(NULL);
		VPinMap::SetSharedMemoryPtr(NULL);
	}
}

int SharedDdpData::GetSharedMemorySize(void)
{
	int patternDataSize = SharedPatternList::GetSharedMemorySize();
	int waveformDataSize =  SharedWaveformData::GetSharedMemorySize();
	int pinMappingSize = PinMapData::GetSharedMemorySize();
	int size = patternDataSize + waveformDataSize + pinMappingSize;
	return size;
}

void SharedDdpData::AttachSharedMemory(void)
{
	//SYS_TYPE sys_type = StiIDriver::GetSysType();
	SharedPatternList::SetNumberOfCages(OEM_CAGES);
	int size = GetSharedMemorySize();
	void* ptr = sharedMemory.GetMemoryPointer(MEM_ID_PATTERN_LIST);

	if (!ptr) {
		// First call, have to allocate and initialize shared memory
		ptr = sharedMemory.CreateMemory(MEM_NAME_PATTERN_LIST, MEM_ID_PATTERN_LIST, size);
		if (ptr) 
			*((RevisionNumber*)ptr) = 0;
		else {
			// could not create shared memory or memory already created
			ptr = sharedMemory.AttachMemory(MEM_NAME_PATTERN_LIST, MEM_ID_PATTERN_LIST, FALSE);
		}
	} 

	if (!ptr) {
		char msg[100];
		sprintf(msg, "DDP shared memory could not be created or attached, error code %d\n", sharedMemory.GetErrorType(MEM_ID_PATTERN_LIST));
		TraceDdpDriver (msg);
	}

	int actualSize = sharedMemory.GetMemorySize(MEM_ID_PATTERN_LIST);
	// Actual size can be zero if attaching to existing segment on WIN32
	// this should not be a problem

	if (actualSize < size && actualSize) {
		// The existing segment is less than needed
		sharedMemory.DeleteMemory(MEM_ID_PATTERN_LIST); // attempt to remove the segment
		ptr = sharedMemory.CreateMemory(MEM_NAME_PATTERN_LIST, MEM_ID_PATTERN_LIST, size);
		if (!ptr || sharedMemory.GetMemorySize(MEM_ID_PATTERN_LIST) < size) {
			ptr = NULL;
			char msg[100];
			sprintf(msg, "Failed to expand DDP shared memory.\n");
			TraceDdpDriver (msg);
		} 
	}
	SetSharedMemoryPtr(ptr);
}

void SharedDdpData::InitializeSharedMemory(void)
{
        if (!m_start)
	    return ;
        int patternDataSize = SharedPatternList::GetSharedMemorySize();
	int waveformDataSize =  SharedWaveformData::GetSharedMemorySize();

	memset(m_start, 0, patternDataSize + waveformDataSize);
	VPinMap::InitSharedMemory();
}

WaveformRec* SharedWaveformData::m_first = NULL;
WaveformEnableRec* SharedWaveformData::m_firstEnableRec = NULL;

void SharedWaveformData::SetSharedMemoryPtr(void *ptr)
{
	m_first = (WaveformRec*)ptr;
	if (ptr)
	    m_firstEnableRec = (WaveformEnableRec*)(m_first + MAX_WAVE_REC_COUNT);
	else
	    m_firstEnableRec = NULL;
}

int SharedWaveformData::GetSharedMemorySize(void)
{
	return MAX_WAVE_REC_COUNT * sizeof(WaveformRec) + 
		DDP_MEMORY_TYPE_COUNT * OEM_TOTAL_SLOTS * sizeof(WaveformEnableRec);
}


WaveformRec* SharedWaveformData::GetWaveformRec(int i)
{
	if (!m_first || i >= MAX_WAVE_REC_COUNT || !m_first[i].slot)
		return NULL;

	return &m_first[i];
}


void PinMapData::SetSharedMemoryPtr(void *ptr, BOOL copyData)
{
	if (ptr) {
		AttachToSharedMemory(ptr);
		if (copyData) 
			CopyDataToSharedMemory();
	}
	else
		AttachToLocalMemory();
}

void PinMapData::AttachToSharedMemory(void *ptr)
{
	m_sharedMemStart = (InternalPinMapData*) ptr;

	InitStatus = &m_sharedMemStart->InitStatus;
	ActiveSites = &m_sharedMemStart->ActiveSites;
	currentSite = &m_sharedMemStart->currentSite;
	InMapping = &m_sharedMemStart->InMapping;
	maxSites = &m_sharedMemStart->maxSites;
	maxMappedSite = &m_sharedMemStart->maxMappedSite;

	int i = 0;
	for (i = 0; i < MAX_SITES; i++) {
		pinMap[i] = &m_sharedMemStart->pinMap[i][0];
	}

	for (i = 0; i < MAX_SITES; i++) {
		unitMap[i] = &m_sharedMemStart->unitMap[i][0];
	}

	HVDPMap = &m_sharedMemStart->HVDPMap[0];

	m_localMemUsed = FALSE;
}

void PinMapData::AttachToLocalMemory()
{
	InitStatus = &m_data.InitStatus;
	InMapping = &m_data.InMapping;
	ActiveSites = &m_data.ActiveSites;
	currentSite = &m_data.currentSite;
	maxSites = &m_data.maxSites;
	maxMappedSite = &m_data.maxMappedSite;

	int i;
	for (i = 0; i < MAX_SITES; i++)
		pinMap[i] = &m_data.pinMap[i][0];

	for (i = 0; i < MAX_SITES; i++)
		unitMap[i] = &m_data.unitMap[i][0];

	HVDPMap = &m_data.HVDPMap[0];

	m_localMemUsed = TRUE;
}

void PinMapData::CopyDataToSharedMemory()
{
	*InitStatus = m_data.InitStatus;
	*InMapping = m_data.InMapping;
	*ActiveSites = m_data.ActiveSites;
	*currentSite = m_data.currentSite;
	*maxSites = m_data.maxSites;
	*maxMappedSite = m_data.maxMappedSite;

	int i;
	for (i = 0; i < MAX_SITES; i++)
		memcpy(pinMap[i], m_data.pinMap[i], sizeof(DUTPin) * MAX_DIG_PINS);

	for (i = 0; i < MAX_SITES; i++)
		memcpy(unitMap[i], m_data.unitMap[i], sizeof(short) * OEM_TOTAL_SLOTS);

	memcpy(HVDPMap, m_data.HVDPMap, sizeof(short) * OEM_TOTAL_SLOTS);
}

int PinMapData::GetSharedMemorySize(void)
{
	int size = sizeof(InternalPinMapData);
/*
	size += sizeof(bool); //InitStatus
	size += sizeof(unsigned short); //ActiveSites
	size += sizeof(short); //currentSite
	size += sizeof(bool); //InMapping
	size += sizeof(short); //maxSites
	size += sizeof(short); //maxMappedSite

	size += sizeof(DUTPin) * MAX_DIG_PINS * MAX_SITES; // for current mapping
	size += sizeof(short) * OEM_TOTAL_SLOTS * MAX_SITES; // current unit mapping
	size += sizeof(short) * OEM_TOTAL_SLOTS; // HVDP mapping
*/
	return size;
}

PinMapData::PinMapData() {
	m_data.InitStatus = false;
	m_data.InMapping = false;
	m_data.ActiveSites = 0x1;
	m_data.currentSite = 0;
	m_data.maxSites = 0;
	m_data.maxMappedSite = 0;
	LastError = DDP_SUCCESS;

	ClearPinMapDefault();
	ClearDefaultUnitMap();
	AttachToLocalMemory();
}


PinMapData::~PinMapData() {

}

void PinMapData::ClearPinMap()
{
	for (int i = 0; i < MAX_SITES; i++)
		memset(pinMap[i], 0, sizeof(DUTPin) * MAX_DIG_PINS);
}

void PinMapData::ClearPinMapDefault()
{
	memset(pinMapDefault, 0, sizeof(pinMapDefault));
}

void PinMapData::ClearUnitMap()
{
	for (int i = 0; i < MAX_SITES; i++)
		memset(unitMap[i], 0, sizeof(short) * OEM_TOTAL_SLOTS);
}

void PinMapData::ClearDefaultUnitMap()
{
	memset(DefaultUnitMap, 0, sizeof(DefaultUnitMap));
}

void PinMapData::ClearHVDPMap()
{
	memset(HVDPMap, 0, sizeof(short) * OEM_TOTAL_SLOTS);
}

