//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: TIPattern_TRIL.cxx
// Created: Nov 02, 1996
// Description:
//

#include <TIPattern.hxx>

#define do_SEMAPHORE_CHECKS
#ifdef do_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif

//declaration of ev_i_am_object_mgr
#if PHASE_EV_LIB
extern int ev_i_am_object_mgr;
#endif


//****************************************************************************/
// Notify the Thread of changes to the pattern object. This is done in TIPattern
// because the Thread in an ancestor of TIPattern (the thread no longer contains
// PatternLVs).
//****************************************************************************/
void EVO_TIPattern::
NotifyThread (EVP_PatternLVEvent change_type,
              EVP_PatternLVStatus LoaderStatus,
              const EVO_Status &status,
              EVO_StatusData& status_data)
{
    int num_ancs = NumAncestors();
    BaseStatusObj *ancestor = NULL;
    // Allocate the memory for storing unique ancestor threads
    BaseStatusObj **UniquePatSetups = new BaseStatusObj *[num_ancs];
    
    if (((change_type & EVP_PatLVMarkDirty) == EVP_PatLVMarkDirty) || change_type == EVP_PatGwidChanged || (change_type == EVP_TriggersDirty))
    {
        int num_unique_patsetups = 0;
	num_unique_patsetups = EVO_TIPattern::GetUniqueAncestorObjects (this, num_ancs, UniquePatSetups, EV_PAT_SETUP);

	for (int ii = 0; ii < num_unique_patsetups; ii++) {
	    ancestor = UniquePatSetups[ii];
	    ancestor->SetAncChange(this, status, &status_data);
	}
    }


    /*
    // UDIG what needs to be done here ???


    else if ((change_type == EVP_PatDeallocated) || (change_type == EVP_AutoGenUpdate))
    {
	num_unique_threads = EVO_TIPattern::GetUniqueAncestorObjects (this, num_ancs, UniqueThreads, EV_PAT_SETUP);
	for (int ii = 0; ii < num_unique_threads; ii++) {
	    EVO_PatSetup *pat_setup = (EVO_PatSetup*) UniqueThreads[ii];
	    if (pat_setup  != NULL) {
		thread -> SetLoaderStatus (EVS_NeedsEvaluation);
		thread -> SetExecStatus (EVP_ResolveDirty);
		UpdateThreadDependants (LoaderStatus, (BaseSymbol *)thread);
	    }
	}
    }
    else if ((change_type == EVP_ChangePatternForReload) || (change_type == EVP_CPMPatternOverlay) ||
	     (change_type == EVP_MarkPatternForVerify))
    {
	int num_unique_threads = EVO_TIPattern::GetUniqueAncestorObjects (this, num_ancs, UniqueThreads, EV_THREAD);
	for (int ii = 0; ii < num_unique_threads; ii++) {
	    EVO_Thread *thread = (EVO_Thread *) UniqueThreads[ii];
	    UpdateThreadDependants (LoaderStatus, (BaseSymbol *)thread);
	}
    }

    */
    
    // Deallocate the memory of storing unique ancestor threads
    delete[] UniquePatSetups;
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
