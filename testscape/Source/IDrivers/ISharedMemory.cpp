//
// Copyright (c) 2002 StepTech Inc.
// All Rights Reserved
//
#include "StdAfx.h"
#include "ISharedMemory.h"

StiSharedMemory sharedMemory;

void* StiSharedMemory::CreateMemory(const char * segmentName, int id, int size)
{
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return NULL;

	if (memory[id] != NULL)
		return memory[id];

	HANDLE shmHandle;
/*
	shmHandle  = OpenFileMapping(PAGE_READONLY, TRUE, segmentName);
    if (NULL != shmHandle) {
		error[id]=STI_ALREADY_EXISTS;
		CloseHandle(shmHandle);
		return NULL;
	}
*/
	shmHandle  = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, size, segmentName);

    if (NULL == shmHandle) {
		DWORD winError = GetLastError();
		error[id]=STI_SHMGET_FAILED;
		return NULL;
	}

	memory[id] = MapViewOfFile(shmHandle, FILE_MAP_WRITE, 0, 0, 0);

	if (NULL == memory[id]) {
		DWORD winError = GetLastError();
		error[id]=STI_SHMAT_FAILED;
		return NULL;
	}

	mem_size[id] = size;
	mem_handle[id] = shmHandle;
	error[id]=STI_NO_ERROR;
	return memory[id];
}

void* StiSharedMemory::AttachMemory(char * segmentName, int id, BOOL read_only)
{
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return NULL;

	if (memory[id] != NULL)
		return memory[id];

	DWORD flProtect;
	if (read_only)
		flProtect = PAGE_READONLY;
	else
		flProtect = PAGE_READWRITE;

	HANDLE shmHandle;

	// We use CreateFileMapping, not OpenFileMapping to avoid security issues
	shmHandle  = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 1, segmentName);
//	shmHandle  = OpenFileMapping(flProtect, TRUE, segmentName);

	DWORD winError = GetLastError();
    if (NULL == shmHandle) {
		error[id]=STI_SHMGET_FAILED;
		return NULL;
	}
	else {
		if (ERROR_ALREADY_EXISTS != winError) {
			CloseHandle(shmHandle);
			error[id]=STI_SHMGET_FAILED;
			return NULL;
		}
	}

	if (read_only)
		flProtect = FILE_MAP_READ;
	else
		flProtect = FILE_MAP_WRITE;
	memory[id] = MapViewOfFile(shmHandle, flProtect, 0, 0, 0);

	if (NULL == memory[id]) {
		DWORD winError = GetLastError();
		error[id]=STI_SHMAT_FAILED;
		return NULL;
	}
	
	mem_size[id] = 0;
	mem_handle[id] = shmHandle;
	error[id]=STI_NO_ERROR;
	return memory[id];
}


void* StiSharedMemory::GetMemoryPointer(int id)
{
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return NULL;

	return memory[id];
}

int StiSharedMemory::GetMemorySize(int id)
{
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return -1;

	return mem_size[id];
}

int	StiSharedMemory::DeleteMemory(int id)
{
	return DetachMemory(id);
}

int	StiSharedMemory::DetachMemory(int id)
{
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return -1;

	if (memory[id]==NULL)
		return 0;

	UnmapViewOfFile(memory[id]);
	CloseHandle(mem_handle[id]);

	memory[id]=NULL;
	mem_size[id] = -1;
	mem_handle[id] = INVALID_HANDLE_VALUE;
	error[id]=STI_NO_ERROR;
	return 1;

}

STI_SHARED_MEMORY_ERROR StiSharedMemory::GetErrorType(int id)
{
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return STI_WRONG_ID;
	return error[id];
}

StiSharedMemory::~StiSharedMemory()
{
	int i;
	for (i=0;i<MAX_SHARED_MEM_ID;i++)
		DetachMemory(i);
}

StiSharedMemory::StiSharedMemory()
{
	int i;
	for (i=0;i<MAX_SHARED_MEM_ID-1;i++)
	{
		memory[i]=NULL;
		mem_size[i] = -1;
		mem_handle[i] = INVALID_HANDLE_VALUE;
		error[i]=STI_NO_ERROR;		
	}
}
