#include <FXInstrumentShadow.h>
#include "msd/etic/EVm_ChanMap.h"
#include <ISharedMemory.h>
#include <EVm_Exception.h>

const char FX_IND_SHADOW_SHMEM_NAME [] = "FXIndInstShadow";

char* msd_get_shared_memory_name(int shMemID, char* shMemName)
{
    sprintf(shMemName, "FXCxtInstShadow%d", shMemID);
    return shMemName;
}

void* msd_get_ind_shmem()
{
    void* sharedIndMemStart = sharedMemory.GetMemoryPointer(MEM_ID_FX_IND_SHADOW);
    char shmemName[32];
    strcpy(shmemName, FX_IND_SHADOW_SHMEM_NAME);

    if (sharedIndMemStart == NULL) 
        sharedIndMemStart = sharedMemory.AttachMemory(shmemName, MEM_ID_FX_IND_SHADOW);

    if (sharedIndMemStart == NULL) {
        int sizeInd = FXInstrumentShadow::SizeInd();
        sharedIndMemStart = sharedMemory.CreateMemory(shmemName, MEM_ID_FX_IND_SHADOW, sizeInd);
    }

    return sharedIndMemStart;
}

void* msd_get_tmp_cxt_shmem()
{
    void* sharedTmpCxtMemStart = sharedMemory.GetMemoryPointer(MEM_ID_FX_TMP_CXT_SHADOW);
    char shmemName[32];  
    strcpy(shmemName, FX_IND_SHADOW_SHMEM_NAME);

    if (sharedTmpCxtMemStart == NULL) 
        sharedTmpCxtMemStart = sharedMemory.AttachMemory(shmemName, MEM_ID_FX_TMP_CXT_SHADOW);

    if (sharedTmpCxtMemStart == NULL) {
        int sizeCxt = FXInstrumentShadow::SizeCxt();
        sharedTmpCxtMemStart = sharedMemory.CreateMemory(shmemName, MEM_ID_FX_TMP_CXT_SHADOW, sizeCxt);
    }

    return sharedTmpCxtMemStart;
}

// Search through possible shadow shared memory segment IDs
// to find existing shadow for MSD object
FXInstrumentShadow* msd_find_shared_mem_segment(int msdID, bool assumeOwnership)
{
    void* sharedCxtMemStart;
    FXInstrumentShadow* fxShadow;

    for (int segID = MEM_ID_FX_CXT_SHADOW_FIRST; segID <= MEM_ID_FX_CXT_SHADOW_LAST; segID++) {
        sharedCxtMemStart = sharedMemory.GetMemoryPointer(segID);

        if (sharedCxtMemStart == NULL) {
            char shMemName[32];
            msd_get_shared_memory_name(segID, shMemName);
            sharedCxtMemStart = sharedMemory.AttachMemory(shMemName, segID);
        }

        if (sharedCxtMemStart != NULL) {
            void* sharedIndMemStart = msd_get_ind_shmem();
            void* sharedTmpCxtMemStart = msd_get_tmp_cxt_shmem();
            fxShadow = fx_create_shadow_obj(sharedCxtMemStart, assumeOwnership, sharedIndMemStart, sharedTmpCxtMemStart);
            if (fxShadow->MsdID() == msdID) 
                break;
        }
        fxShadow = NULL;
    }

    return fxShadow;
}

int msd_find_free_shmem_id()
{
    void *sharedMemStart;
    char shMemName[32];
    int segID = -1;

    for (segID = MEM_ID_FX_CXT_SHADOW_FIRST; segID <= MEM_ID_FX_CXT_SHADOW_LAST; segID++) {
        sharedMemStart = sharedMemory.GetMemoryPointer(segID);

        if (sharedMemStart == NULL) {
            msd_get_shared_memory_name(segID, shMemName);
            sharedMemStart = sharedMemory.AttachMemory(shMemName, segID);

            if (sharedMemStart == NULL)
                return segID;
            else
                sharedMemory.DetachMemory(segID);
        }
    }

    return -1;
}

MSD_ETIC_API MSD_STATUS msd_connect_inst_shadow(int msdObjID)
{
    if (msdObjID < 0)
        msdObjID = MsdObjectID();

    FXInstrumentShadow* fxShadow = fx_lookup_shadow(msdObjID);

    if (NULL == fxShadow)
        fxShadow = msd_find_shared_mem_segment(msdObjID, false);

    if (NULL == fxShadow) 
        return MSD_ERROR;

    fx_set_current_shadow(fxShadow);
    return MSD_OK;
}

void* msd_create_new_cxt_shmem(int& shMemID)
{
    shMemID = msd_find_free_shmem_id();
    int sizeCxt = FXInstrumentShadow::SizeCxt();
        void* shMemStart = NULL;

        if (shMemID >= 0) {
            char shMemName[32];
            msd_get_shared_memory_name(shMemID, shMemName);

        shMemStart = sharedMemory.CreateMemory(shMemName, shMemID, sizeCxt);
        };
    return shMemStart;
}

// Create a new msd instrument shadow shared memory or attach to existing one
// Will initialize the attached memory.
// Assumes the caller is the "master" of the segment
MSD_ETIC_API MSD_STATUS msd_init_inst_shadow(int msdObjID)
{
    if (msdObjID < 0) 
        msdObjID = MsdObjectID();

    FXInstrumentShadow* fxShadow = fx_lookup_shadow(msdObjID);

    if (NULL == fxShadow)
        fxShadow = msd_find_shared_mem_segment(msdObjID, true);

    if (NULL == fxShadow) {
        int shMemID;
        void* sharedCxtMemStart = msd_create_new_cxt_shmem(shMemID);
        bool isHeapMemory = false;

        if (NULL == sharedCxtMemStart) {
            throw base_msd_exception("Failed to create shared memory segment for FX MSD shadow.", __FILE__, __LINE__);
        }

        void* sharedIndMemStart = msd_get_ind_shmem();
        void* sharedTmpCxtMemStart = msd_get_tmp_cxt_shmem();

        fxShadow = fx_create_new_shadow_obj(sharedCxtMemStart, shMemID, msdObjID, isHeapMemory, 
            sharedIndMemStart, sharedTmpCxtMemStart);
    }
    else {
        fxShadow->Init();
        fxShadow->SaveChanges();
    }

    fx_set_current_shadow(fxShadow);
    return MSD_OK;
}


// Detach from instrument shadow and attempt to remove the segment from the system
MSD_ETIC_API MSD_STATUS msd_close_inst_shadow()
{
    fx_delete_all_inst_shadows();
    fx_set_current_shadow(NULL);
    return MSD_OK;
}


