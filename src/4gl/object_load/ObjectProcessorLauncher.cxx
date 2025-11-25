#include "EV_String.hxx"
#include "ShmemMutex.h"
#include <GhostExec.hxx>

void ObjectProcessorLauncher(const char* args)
{
    SharedMemory::lock shmLock;

    tr_sp->load_mode_flag = EVx_LOAD_RUNNING;

    EV_String         evArgs(args);
    BaseSharedString* tmp = new (BASE_SHMINFO) BaseSharedString(evArgs);

    EV_Command(EXEC_OBJECT_PROCESSOR, tmp);
}

void WaitForObjectProcessorDone()
{
    SharedMemory::reverse_lock reverseShmLock;
    for (;;)
    {
        {
            SharedMemory::lock shmLock;
            //fprintf(stderr, "tr_sp->load_mode_flag  = %d\n", tr_sp->load_mode_flag);
            if (tr_sp->load_mode_flag != EVx_LOAD_RUNNING)
                break;
        }
        usleep(1000000);
    }
}