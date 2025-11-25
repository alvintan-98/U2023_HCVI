//
// Copyright (c) 2002 StepTech Inc.
// All Rights Reserved
//

#include "ISharedMemory.h"
#include "TraceMessage.h"
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>

StiSharedMemory sharedMemory;

char	stiSharedMemDir[512] = "";
static char stiSharedMemFileName[] = "shared_memory_key";
static char stiSharedMemFile[512] = "";

static BOOL GetSharedMemFile(void)
{
  FILE *aFile;
  char msg[100];

  strcpy(stiSharedMemFile, stiSharedMemDir);
  strcat(stiSharedMemFile, stiSharedMemFileName);
  if ( access( stiSharedMemFile, F_OK ) != 0 ) //	if this is not X series
  {
		FILE* sm = fopen(stiSharedMemFile, "a+");
                // SPR 158660
                if (sm == NULL) 
                  return FALSE;
		fclose(sm);
		if ( access( stiSharedMemFile, F_OK ) != 0 )
      return (FALSE);
  }
  aFile = fopen (stiSharedMemFile, "r");
  if (aFile == NULL) {
      sprintf(msg, "Can not open shared memory file %s", stiSharedMemFile);
      StiTraceForEnvision (msg , STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
      return (FALSE);
  }
  else {
    fclose(aFile);
    chmod(stiSharedMemFile, S_IWUSR | S_IWGRP | S_IWOTH | S_IRUSR | S_IRGRP | S_IROTH);
    return (TRUE);
  }
}


void* StiSharedMemory::AttachMemory(const char * segmentName, int id, BOOL read_only)
{
	key_t key;
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return NULL;
	if (memory[id]!=NULL)
		return NULL;  /// ???

	if (!GetSharedMemFile())
		return NULL;

	key=ftok(stiSharedMemFile, id+1); //ftok is undefined for id=0;
	if (key==(key_t)-1)
	{
		error[id]=STI_FILE_NOT_FOUND;
		return NULL;
	}
	int shmid;
	int flag=0;

	shmid=shmget(key,0,flag);
	if (shmid==-1)
	{
		error[id]=STI_SHMGET_FAILED;
		return NULL;
	}
	if (read_only)
		flag=SHM_RDONLY;
	else 
		flag=0;

	memory[id]=shmat (shmid, 0, flag);	
	if (memory[id]==(void *)-1)
	{
		memory[id]=NULL;
		error[id]=STI_SHMAT_FAILED;
		return NULL;
	}

	shmid_ds buf;
	shmctl(shmid, IPC_STAT, &buf);
	mem_size[id] = buf.shm_segsz;

	mem_handle[id] = shmid;
	error[id]=STI_NO_ERROR;
	return memory[id];
}

void* StiSharedMemory::CreateMemory(const char * segmentName, int id, int size)
{
	key_t key;
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return NULL;
	if (memory[id]!=NULL)
		return NULL;  /// ???

	if (!GetSharedMemFile())
		return NULL;

	key=ftok(stiSharedMemFile, id+1); //ftok is undefined for id=0;
	if (key==(key_t)-1)
	{
		error[id]=STI_FILE_NOT_FOUND;
		StiTraceForEnvision ("Can not create shared memory key" , STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
		return NULL;
	}
	int shmid;
	int flag=0;

    // need to determine if shared memory already exists
    flag=438;
    shmid=shmget(key,size,flag);
    if (shmid==-1 && ENOENT == errno) {
		flag=IPC_CREAT|438;
		shmid=shmget(key,size,flag);
		if (shmid==-1) {
			error[id]=STI_SHMGET_FAILED;
			StiTraceForEnvision ("Can not get shared memory handle" , STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
			return NULL;
		}		
	}
	else {
	    error[id]=STI_ALREADY_EXISTS;
//	    StiTraceForEnvision ("Can not create shared memory" , STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
	    return NULL;
	}

	flag=0;
	memory[id]=shmat (shmid, 0, flag);	
	if (memory[id]==(void *)-1)
	{
		memory[id]=NULL;
		error[id]=STI_SHMAT_FAILED;
		StiTraceForEnvision ("Can not get pointer to shared memory" , STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
		return NULL;
	}
	
	mem_size[id] = size;
	mem_handle[id] = shmid;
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


int	StiSharedMemory::DetachMemory(int id)
{
	//int val;
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return -1;

	if (memory[id]==NULL)
		return 0;

	/*val=*/shmdt((char *)memory[id]);

	memory[id]=NULL;
	mem_size[id] = -1;
	mem_handle[id] = -1;
	error[id]=STI_NO_ERROR;
	return 1;
}

int	StiSharedMemory::DeleteMemory(int id)
{
	//int val;
	if (id>MAX_SHARED_MEM_ID-1 || id<0)
		return -1;

	if (memory[id]==NULL)
		return 0;

	/*val=*/shmdt((char *)memory[id]);
	shmctl(mem_handle[id], IPC_RMID, NULL);

	memory[id]=NULL;
	mem_size[id] = -1;
	mem_handle[id] = -1;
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
		mem_handle[i] = -1;
		error[i]=STI_NO_ERROR;		
	}
}
