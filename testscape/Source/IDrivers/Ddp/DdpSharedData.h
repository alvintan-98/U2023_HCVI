/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

//-----------------------------------------------------------------------------
// Support for export of DDP HRAM contents as waveform.
// 
//-----------------------------------------------------------------------------

#ifndef DDP_SHAREDDATA_H
#define DDP_SHAREDDATA_H
#include "../IDriversEntry.h"
#include "../../IDrivers/DynamicDigital/Include/DdpAssert.h"
#include <signal.h>
#include <iostream>
#include "../../IDrivers/DynamicDigital/Include/DdpCommon.h"

typedef struct { short slot; short chan; bool HVDP; BOOL shared;} DUTPin;

struct InternalPinMapData {
	bool InitStatus;
	unsigned short ActiveSites;
	short currentSite;
	bool InMapping;
	short maxSites;
	short maxMappedSite;

	DUTPin pinMap[MAX_SITES][MAX_DIG_PINS];
	short unitMap[MAX_SITES][OEM_TOTAL_SLOTS];
	short HVDPMap[OEM_TOTAL_SLOTS];
};

class PinMapData {
public:
	bool* InitStatus;
	unsigned short* ActiveSites;
	short* currentSite;
	bool* InMapping;
	short* maxSites;
	short* maxMappedSite;

	DUTPin* pinMap[MAX_SITES];
	DUTPin pinMapDefault[MAX_DIG_PINS];
	short* unitMap[MAX_SITES];
	short DefaultUnitMap[OEM_TOTAL_SLOTS];
	short* HVDPMap;

	unsigned int LastError;

	PinMapData();
	~PinMapData();

	void ClearPinMap();
	void ClearPinMapDefault();
	void ClearUnitMap();
	void ClearDefaultUnitMap();
	void ClearHVDPMap();


	void SetSharedMemoryPtr(void *ptr, BOOL copyData = FALSE);
	static int GetSharedMemorySize(void);
	void CopyDataToSharedMemory();
private:
	InternalPinMapData m_data;
/*
	bool _InitStatus;
	unsigned short _ActiveSites;
	short _currentSite;
	bool _InMapping;
	short _maxSites;
	short _maxMappedSite;

	DUTPin _pinMap[MAX_SITES][MAX_DIG_PINS];
	short _unitMap[MAX_SITES][OEM_TOTAL_SLOTS];
	short _HVDPMap[OEM_TOTAL_SLOTS];
*/
	BOOL m_localMemUsed;
	void AttachToLocalMemory();
	void AttachToSharedMemory(void *ptr);
	InternalPinMapData* m_sharedMemStart;
};

#define MAX_WAVE_REC_COUNT 1024
#define WAVEFORM_REC_NAME_LENGTH 128

class SharedWaveformData;

class IDRIVERS_API SharedDdpData {
public:
	SharedDdpData() {}
	~SharedDdpData() {}

	static void SetSharedMemoryPtr(void *ptr);
	static int GetSharedMemorySize(void);
	static void AttachSharedMemory(void);
	static void InitializeSharedMemory(void);
	static void ClearSharedMemory(void);
private:
	static char* m_start;
};

typedef enum {
	DDP_SEND_MEMORY = 1,
	DDP_ACQUIRE_MEMORY,
	DDP_ASYNC_MEMORY,
	DDP_MEMORY_TYPE_COUNT = DDP_ASYNC_MEMORY
} DDP_MEMORY_TYPE;

typedef struct {
	char name[WAVEFORM_REC_NAME_LENGTH];
	int slot;
	DDP_MEMORY_TYPE mem_type;
	int	size;
	ULONG address;
	int nbits;
	int mode;
} WaveformRec;

typedef struct {
	char name[WAVEFORM_REC_NAME_LENGTH];
	char chanmap[WAVEFORM_REC_NAME_LENGTH];
} WaveformEnableRec;

class IDRIVERS_API SharedWaveformData {
public:
	SharedWaveformData() {}
	~SharedWaveformData() {}

	static void SetSharedMemoryPtr(void *ptr);
	static int GetSharedMemorySize(void);

	static WaveformRec* GetWaveformRec(int i);
private:
	static WaveformRec* m_first;
	static WaveformEnableRec* m_firstEnableRec;
};

#endif //DDP_SHAREDDATA_H
