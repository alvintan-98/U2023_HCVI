#ifndef ISharedMemory_H
#define ISharedMemory_H

#include "IDriversEntry.h"

#ifndef WIN32
#include "MSVSDefs.h"
#endif

#define MAX_SHARED_MEM_ID 20

#define MEM_ID_BOARD_SHADOW     0
#define MEM_ID_REGISTER_SHADOW  1
#define MEM_ID_PATTERN_LIST     2
#define MEM_ID_PIN_MAP         	3
#define MEM_ID_CHANNEL_MAP      4

// MSD object independent shadow segment for FX1
#define MEM_ID_FX_IND_SHADOW 5
#define MEM_ID_FX_TMP_CXT_SHADOW 6

// the following defines a RANGE of values
// used to support FX1 digital instrument shadow objects
#define MEM_ID_FX_CXT_SHADOW_FIRST  7
#define MEM_ID_FX_CXT_SHADOW_LAST  16

#define MEM_NAME_PATTERN_LIST  "StiPatternList"
#define MEM_NAME_PIN_MAP       "StiPinMap"

typedef enum 
{
	STI_NO_ERROR=0,
	STI_FILE_NOT_FOUND,
	STI_SHMGET_FAILED,
	STI_SHMAT_FAILED,
	STI_WRONG_ID,
	STI_ALREADY_EXISTS
} STI_SHARED_MEMORY_ERROR;

class IDRIVERS_API StiSharedMemory
{
public:
    // Creates shared memory segment by segmentName.
	// If memory already exists in the system, but was not attached, returns NULL.
	// Unix implementation ignores the segmentName and uses id to reference the segments
	// Segment id is later used to reference segments
	void* CreateMemory(const char * segmentName, int id, int size);

	// Attempts to attach to existing shared memory segment, if 
	// segment does not exist, fails and returns NULL
	void* AttachMemory(const char * segmentName, int id, BOOL read_only=0);

	// Returns pointer to a segment already opened by CreateMemory
	void* GetMemoryPointer(int id);
	int GetMemorySize(int id);

	// Detach from memory segment
	int	DetachMemory(int id);

	// Detach from memory segment and attempt to remove it from the system
	int	DeleteMemory(int id);

	// Returns last error
	STI_SHARED_MEMORY_ERROR GetErrorType(int id);
	StiSharedMemory();
	~StiSharedMemory();
private:
	void * memory[MAX_SHARED_MEM_ID];
	int    mem_size[MAX_SHARED_MEM_ID];
#ifdef WIN32
	HANDLE mem_handle[MAX_SHARED_MEM_ID];
#else
	int	mem_handle[MAX_SHARED_MEM_ID];
#endif

	STI_SHARED_MEMORY_ERROR error[MAX_SHARED_MEM_ID];
};

extern IDRIVERS_API StiSharedMemory sharedMemory;
#endif //SharedMemory
