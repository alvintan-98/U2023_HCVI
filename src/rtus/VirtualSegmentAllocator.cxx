/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: VirtualSegmentAllocator.cxx

	Created: 02-08-20 .Niraj.

	Purpose:

	History:

 ***************************************************************************/
#include <VirtualSegmentAllocator.hxx>
#include <rtts_stubs.h>
#include <PatSetup.hxx>
/* *************************************************************************** */

std::map<int, VirtualSegmentAllocator *>& VirtualSegmentAllocator::GetGlobalSegAllocator()
{
    static std::map<int, VirtualSegmentAllocator *> *GlobalSegAllocator = new std::map<int, VirtualSegmentAllocator *>();
    return *GlobalSegAllocator;
}

VirtualSegmentAllocator::
VirtualSegmentAllocator (int vsegid) :
    VirtualSegmentNumber (vsegid),
    GlobalStartAddressAcrossAllThreads (RESERVED_CPM_SIZE),
    ThreadIdMap (BASE_SHARED_SHMINFO, -1, 32),
    ThreadIdToPatIdMap (BASE_SHARED_SHMINFO, -1, 32, 0, 32),
    ThreadAllocators (BASE_SHARED_SHMINFO, 32),
    PatIdMap (BASE_SHARED_SHMINFO, -1, 32),
    PatIdToThreadIdMap (BASE_SHARED_SHMINFO, -1, 32, 0, 32),
    PatIdThreadAddrMap (BASE_SHARED_SHMINFO, -1, 32, 0, 32),
    PidRecordArray (BASE_SHARED_SHMINFO, sizeof (PidRecord), 10),
    BackupVSegAllocatorPtr (NULL),
    PatIdMapNeedsSort(true)
{
}

/* *************************************************************************** */

VirtualSegmentAllocator::
~VirtualSegmentAllocator ()
{
    // Delete all the thread allocators
    int num_allocators = ThreadAllocators.LargestDefined () + 1;
    for (int allocator_index = 0; allocator_index < num_allocators; allocator_index++) {
	ThreadAllocator *threadAllocator = ThreadAllocators[allocator_index].dref ();
	if (threadAllocator != NULL) {
	    delete threadAllocator;
	    ThreadAllocators.Zap (allocator_index);
	}
    }
    if (BackupVSegAllocatorPtr != NULL) {
	delete BackupVSegAllocatorPtr;
	BackupVSegAllocatorPtr = NULL;
    }
}

/* *************************************************************************** */

PidRecord &VirtualSegmentAllocator::
GetPidRecord (int pid_index)
{
    return (PidRecord &)(PidRecordArray[pid_index]);
}

/* *************************************************************************** */

int VirtualSegmentAllocator::
GetVSegId () const
{
    return (VirtualSegmentNumber);
}

/* *************************************************************************** */

ThreadAllocator *VirtualSegmentAllocator::
GetThreadAllocator (int ThreadReloadId) const
{
    int allocator_index = ThreadIdMap.FindValue (ThreadReloadId);
    if (allocator_index != -1) {
	return (ThreadAllocators[allocator_index].dref ());
    }
    return NULL;
}
/* *************************************************************************** */

ThreadAllocator *VirtualSegmentAllocator::
GetThreadAllocatorByIndex (int allocator_index) const
{
    int num_allocators = ThreadAllocators.LargestDefined () + 1;
    if ((allocator_index >= 0) && (allocator_index < num_allocators)) {
	return (ThreadAllocators[allocator_index].dref ());
    }
    return NULL;
}

/* *************************************************************************** */

int VirtualSegmentAllocator::
AddThreadId (int ThreadReloadId, boolean &lNewThread)
{
    lNewThread = FALSE;
    // Find if ThreadReloadId already exist
    int allocator_index = ThreadIdMap.FindValue (ThreadReloadId);
    // If not already in current SegmentAllocator, allocate one
    if (allocator_index == -1) {
	lNewThread = TRUE;
	allocator_index = ThreadIdMap.FindEmpty ();
	ThreadIdMap [allocator_index] = ThreadReloadId;
	ThreadAllocator *threadAllocator = new (BASE_SHARED_SHMINFO) ThreadAllocator (ThreadReloadId, EV_MAX_CPM_SIZE);
	tr_assert (threadAllocator != NULL);
	ThreadAllocators[allocator_index] = *threadAllocator;
	ThreadIdToPatIdMap[allocator_index];	// Presize
    }
    return (allocator_index);
}
/* *************************************************************************** */

void VirtualSegmentAllocator::
ClearThreadId (int ThreadReloadId)
{
    // Find if ThreadReloadId already exist
    int thread_index = ThreadIdMap.FindValue (ThreadReloadId);
    if (thread_index != -1) {
	// Remove the thread allocator
	ThreadAllocator *threadAllocator = GetThreadAllocatorByIndex (thread_index);
	if (threadAllocator != NULL) {
	    threadAllocator -> Zap ();
	}
	// Remove all the references of Pid for current ThreadReloadId
	ThreadIdToPatIdMap[thread_index].Zap ();
	// Remove all the occurances of ThreadReloadId from PatIdToThreadIdMap
	int NumPids = PatIdMap.LargestDefined () + 1;
	for (int pid_index = 0; pid_index < NumPids; pid_index++) {
	    int pid_to_thread_index = PatIdToThreadIdMap[pid_index].FindValue (ThreadReloadId);
	    if (pid_to_thread_index != -1) {
		PatIdToThreadIdMap[pid_index].Zap (pid_to_thread_index);
		PatIdThreadAddrMap[pid_index].Zap (pid_to_thread_index);
	    }
	}
    }
}

/* *************************************************************************** */

int VirtualSegmentAllocator::
AddPatternId (int Pid, boolean &lNewPattern)
{
    lNewPattern = FALSE;
    // Find if Pid already exist
    int pid_index = PatIdMap.FindValue (Pid);
    // If not already in current SegmentAllocator, allocate one
    if (pid_index == -1) {
	lNewPattern = TRUE;
	pid_index = PatIdMap.FindEmpty ();
	PatIdMap [pid_index] = Pid;
	PatIdToThreadIdMap[pid_index];	// Presize
	PatIdThreadAddrMap[pid_index];	// Presize
	PidRecordArray[pid_index];	// Presize
    }
    return (pid_index);
}

/* *************************************************************************** */

void VirtualSegmentAllocator::
RemovePatternId (int Pid)
{
    ClearPatternId (Pid);
    // Find if Pid already exist
    int pid_index = PatIdMap.FindValue (Pid);
    // If already in current SegmentAllocator, remove all its references
    if (pid_index != -1) {
	// Remove the Pid from lookup map, reset to default value
	PatIdMap.Zap (pid_index);
	// Remove the Pid record
	PidRecordArray.Zap (pid_index);
    }
}

/* *************************************************************************** */

void VirtualSegmentAllocator::
ClearPatternId (int Pid)
{
    // Find if Pid already exist
    int pid_index = PatIdMap.FindValue (Pid);
    // If already in current SegmentAllocator, remove all its references
    if (pid_index != -1) {
	// Remove all references of ThreadId for current PatId
	PatIdToThreadIdMap[pid_index].Zap ();
	// Remove all references of Thread Addresses for current PatId
	PatIdThreadAddrMap[pid_index].Zap ();
	// Remove all the occurances of Pid from ThreadIdToPatIdMap
	int NumThreadIds = ThreadIdMap.LargestDefined () + 1;
	for (int thread_index = 0; thread_index < NumThreadIds; thread_index++) {
	    int thread_to_pid_index = ThreadIdToPatIdMap[thread_index].FindValue (Pid);
	    if (thread_to_pid_index != -1) {
		ThreadIdToPatIdMap[thread_index].Zap (thread_to_pid_index);
	    }
	}
    }
}
/* *************************************************************************** */

void VirtualSegmentAllocator::
SubmitPatternInfo (int ThreadReloadId, int Pid, int MasterPid, int PatSize, int ContigPatSize, BaseSharedObject *objectPtr, ev_type object_type)
{
    boolean lNewPattern = FALSE, lNewThread = FALSE;
    tr_assert (Pid >= 0);
    // First find, whether we already have a record for current Pid
    int pid_index = AddPatternId (Pid, lNewPattern);
    if (ThreadReloadId >= 0) {		// Valid ThreadReloadId
	// Second find, whether we already have a record for current ThreadReloadId
	int thread_index = AddThreadId (ThreadReloadId, lNewThread);
	// Now add ThreadReloadId for current Pattern
	int pid_to_thread_index = PatIdToThreadIdMap[pid_index].FindValue (ThreadReloadId);
	if (pid_to_thread_index == -1) {
	    PatIdToThreadIdMap[pid_index].StickIt (ThreadReloadId);
	}
	// Now add Pid for current ThreadReloadId
	int thread_to_pid_index = ThreadIdToPatIdMap[thread_index].FindValue (Pid);
	if (thread_to_pid_index == -1) {
	    ThreadIdToPatIdMap[thread_index].StickIt (Pid);
	}
    }
    // Now update PidRecord
    PidRecord &Record = GetPidRecord (pid_index);
    if (lNewPattern == FALSE) {
	// Look for what has changed between old record and new record
	// Check for change in MasterPid
	if (Record.MasterPid != MasterPid) {
	    Record.UpdateFlags |= VSRecord_Updated;
	}
	// Check for change in PatternSize
	if (Record.GetPatternSize () != PatSize) {
	    Record.UpdateFlags |= VSRecord_Updated;
	}
	// Check for change in ContigPatternSize
	if (Record.GetContigPatternSize () != ContigPatSize) {
	    Record.UpdateFlags |= VSRecord_Updated;
	}
    }
    else {
	Record.UpdateFlags = VSRecord_NewInit;
    }
    Record.MasterPid         = MasterPid;
    Record.PatternSize       = PatSize;
    Record.ContigPatternSize = ContigPatSize;
    Record.ObjectPtr         = *objectPtr;
    Record.ObjectType        = object_type;
    PatIdMapNeedsSort = true;
}
/* *************************************************************************** */

void VirtualSegmentAllocator::
SortPatternsByUsageAndContigSize ()
{
    int NumPids = PatIdMap.LargestDefined () + 1;
    // Sort the patterns in descending order by first usage and within that on ContigSize
    for (int ii = 0; ii < (NumPids - 1); ii++) {
	int iiNumUsages = PatIdToThreadIdMap[ii].LargestDefined () + 1;
	int iiUsagePatternIndex = ii;
	PidRecord &iiRecord = GetPidRecord (ii);
	int iiContigPatternSize = iiRecord.GetContigPatternSize ();
	if (iiContigPatternSize == 0) {
	    continue;	// with next ii'th element
	}
	// Find the largest element with whom to exchange with ii'th position
	for (int jj = ii + 1; jj < NumPids; jj++) {
	    int jjNumUsages = PatIdToThreadIdMap[jj].LargestDefined () + 1;
	    PidRecord &jjRecord = GetPidRecord (jj);
	    int jjContigPatternSize = jjRecord.GetContigPatternSize ();
	    // If NumUsages are more, put it on top
	    if (iiNumUsages < jjNumUsages) {
		iiNumUsages = jjNumUsages;
		iiContigPatternSize = jjContigPatternSize;
		iiUsagePatternIndex = jj;
	    }
	    // If NumUsages are same, then check for ContigPatternSize between them
	    else if ((iiNumUsages == jjNumUsages) && (iiContigPatternSize < jjContigPatternSize)) {
		iiNumUsages = jjNumUsages;
		iiContigPatternSize = jjContigPatternSize;
		iiUsagePatternIndex = jj;
	    }
	}
	if (iiUsagePatternIndex != ii) {
	    /* Exchange ii'th element with iiUsagePatternIndex'th element */
	    // Exchange Pid
	    int temp_pid = PatIdMap[ii];
	    PatIdMap[ii] = PatIdMap[iiUsagePatternIndex];
	    PatIdMap[iiUsagePatternIndex] = temp_pid;
	    // Exchange PatIdToThreadIdMap
	    PatIdToThreadIdMap.Swap (ii, iiUsagePatternIndex);
	    // Exchange PatIdThreadAddrMap
	    PatIdThreadAddrMap.Swap (ii, iiUsagePatternIndex);
	    // Exchange PidRecordArray
	    PidRecord tempRecord = GetPidRecord (ii);
	    GetPidRecord (ii) = GetPidRecord (iiUsagePatternIndex);
	    GetPidRecord (iiUsagePatternIndex) = tempRecord;
	}
    }
    PatIdMapNeedsSort = false;
}

void VirtualSegmentAllocator::
NotifyThreadIdInformation ()
{
#ifdef PHASE_EXEC_LIB
   /* Submit Pid array for respective ThreadIds to the TPA */
    int num_threadIds = ThreadIdMap.LargestDefined() + 1;
    for (int ii = 0; ii < num_threadIds; ii++) {
	int threadReloadId = ThreadIdMap[ii];
	if (threadReloadId != -1) {
            IntArray patIdArray (BASE_SHARED_SHMINFO, -1, 32);
            IntArray patIdContigSizeArray (BASE_SHARED_SHMINFO, -1, 32);
            MergeThreadIdToPatIdMap (threadReloadId, patIdArray, &patIdContigSizeArray);
	    int num_thread_pids = patIdArray.LargestDefined () + 1;
	    int num_pids_contig_sizes = patIdContigSizeArray.LargestDefined () + 1;
	    tr_assert (num_thread_pids == num_pids_contig_sizes);
	    ev_PT_reconfigure (TPA_0, threadReloadId, patIdArray.GetArray (), num_thread_pids, patIdContigSizeArray.GetArray (), num_pids_contig_sizes);
	}
    }
#endif
}

/* *************************************************************************** */

void VirtualSegmentAllocator::
ComputePidAddress ()
{
#ifdef PHASE_EXEC_LIB
    // From the PatIdToThreadIdMap, get sorted list of patterns by usage within which by contigsize
    SortPatternsByUsageAndContigSize ();
    int NumPids = PatIdMap.LargestDefined () + 1;
    char *PatternProcessed = new char[NumPids];
    memset (PatternProcessed, FALSE, NumPids * sizeof (char));
    int pid_index = 0;
    for (pid_index = 0; pid_index < NumPids; pid_index++) {
	// If current pattern is not yet processed
	if (PatternProcessed[pid_index] == FALSE) {
	    PidRecord &Record = GetPidRecord (pid_index);
	    // If current pattern has non-zero ContigSize
	    if (Record.GetContigPatternSize () > 0) {
		int UsedInNumThreads = PatIdToThreadIdMap[pid_index].LargestDefined () + 1;
		boolean lGlobalAddressUsed = FALSE;
		for (int thread_index = 0; thread_index < UsedInNumThreads; thread_index++) {
		    int ThreadReloadId = PatIdToThreadIdMap[pid_index][thread_index];
		    if (ThreadReloadId == -1) {
			// Invalid ThreadReloadId, continue with next Thread
			continue;
		    }
		    ThreadAllocator *threadAllocator = GetThreadAllocator (ThreadReloadId);
		    tr_assert (threadAllocator != NULL);
		    threadAllocator -> DeletePattern (PatIdMap[pid_index]);
		    boolean lFoundAddress = FALSE;
		    int32 dummy_free_block_index = -1;
		    // Step 1 : Try and allocate the pattern at its earlier address
		    int StartAddress = PatIdThreadAddrMap[pid_index][thread_index];
		    if (StartAddress != -1) {
			int return_addr = threadAllocator -> CheckUnusedMemory (StartAddress, Record.GetContigPatternSize (), Record.GetContigPid (), EVP_ExecuteNormal, FALSE, OVERLAY_BLOCK_SIZE, dummy_free_block_index);
			// Only if we could allocate it at StartAddress, we have found the allocation address
			if (return_addr == StartAddress) {
			    lFoundAddress = TRUE;
			}
		    }
		    // Step 2 : If could not be allocated to original address, try and allocate at address used in other threads
		    if (lFoundAddress == FALSE) {
			for (int other_thread_index = 0; ((other_thread_index < UsedInNumThreads) && (lFoundAddress == FALSE)); other_thread_index++) {
			    if (other_thread_index == thread_index) {
				// Skip the current thread_index (as already checked before)
				continue;
			    }
			    StartAddress = PatIdThreadAddrMap[pid_index][other_thread_index];
			    if (StartAddress == -1) {
				continue;
			    }
			    int return_addr = threadAllocator -> CheckUnusedMemory (StartAddress, Record.GetContigPatternSize (), Record.GetContigPid (), EVP_ExecuteNormal, FALSE, OVERLAY_BLOCK_SIZE, dummy_free_block_index);
			    // Only if we could allocate it at StartAddress, we have found the allocation address
			    if (return_addr == StartAddress) {
				lFoundAddress = TRUE;
			    }
			} /* end of for (int other_thread_index = 0; ... ) */
		    } /* end of if (lFoundAddress == ...) */
		    // Step 2b: If backup object exist, check its address for current Pid and ThreadReloadId
		    if (BackupVSegAllocatorPtr != NULL) {
			int current_pattern_id = PatIdMap[pid_index];
			int current_thread_reload_id = ThreadReloadId;
			int bkp_pid_index = BackupVSegAllocatorPtr -> PatIdMap.FindValue (current_pattern_id);
			if (bkp_pid_index != -1) {
			    int bkp_thread_index = BackupVSegAllocatorPtr -> PatIdToThreadIdMap[bkp_pid_index].FindValue (current_thread_reload_id);
			    // Step 2b1: Try to allocate the pattern at its earlier backup address
			    if (bkp_thread_index != -1) {
				StartAddress = BackupVSegAllocatorPtr -> PatIdThreadAddrMap[bkp_pid_index][bkp_thread_index];
				if (StartAddress != -1) {
				    int return_addr = threadAllocator -> CheckUnusedMemory (StartAddress, Record.GetContigPatternSize (), Record.GetContigPid (), EVP_ExecuteNormal, FALSE, OVERLAY_BLOCK_SIZE, dummy_free_block_index);
				    // Only if we could allocate it at StartAddress, we have found the allocation address
				    if (return_addr == StartAddress) {
					lFoundAddress = TRUE;
				    }
				}
			    }
			    // Step 2b2: If could not be allocated to original address, try and allocate at address used in other threads
			    if (lFoundAddress == FALSE) {
				int bkp_UsedInNumThreads = BackupVSegAllocatorPtr -> PatIdToThreadIdMap[bkp_pid_index].LargestDefined () + 1;
				for (int other_bkp_thread_index = 0; ((other_bkp_thread_index < bkp_UsedInNumThreads) && (lFoundAddress == FALSE)); other_bkp_thread_index++) {
				    if (other_bkp_thread_index == bkp_thread_index) {
					// Skip the current bkp_thread_index (as already checked before)
					continue;
				    }
				    StartAddress = BackupVSegAllocatorPtr -> PatIdThreadAddrMap[bkp_pid_index][other_bkp_thread_index];
				    if (StartAddress == -1) {
					continue;
				    }
				    int return_addr = threadAllocator -> CheckUnusedMemory (StartAddress, Record.GetContigPatternSize (), Record.GetContigPid (), EVP_ExecuteNormal, FALSE, OVERLAY_BLOCK_SIZE, dummy_free_block_index);
				    // Only if we could allocate it at StartAddress, we have found the allocation address
				    if (return_addr == StartAddress) {
					lFoundAddress = TRUE;
				    }
				} /* end of for (int other_bkp_thread_index = 0; ... ) */
			    } /* end of if (lFoundAddress == ...) */
			} /* end of if (bkp_pid_index != -1) */
		    } /* end of if (BackupVSegAllocatorPtr != NULL) */
		    // Step 3 : If cound not be allocated at any of last valid addresses, allocate at GlobalNextAddress
		    if (lFoundAddress == FALSE) {
			StartAddress = GlobalStartAddressAcrossAllThreads;
			int return_addr = threadAllocator -> CheckUnusedMemory (StartAddress, Record.GetContigPatternSize (), Record.GetContigPid (), EVP_ExecuteNormal, FALSE, OVERLAY_BLOCK_SIZE, dummy_free_block_index);
			if (return_addr != EVe_PT_MEM_FULL) {
			    lFoundAddress = TRUE;
			    // return_addr could be different than StartAddress, so update StartAddress as return_addr for allocation address
			    StartAddress = return_addr;
			    if (return_addr == GlobalStartAddressAcrossAllThreads) {
				lGlobalAddressUsed = TRUE;
			    }
			}
			else {
			    // Try and see if it could be allocated anywhere in current thread starting from RESERVED_CPM_SIZE
			    StartAddress = RESERVED_CPM_SIZE;
			    return_addr = threadAllocator -> CheckUnusedMemory (StartAddress, Record.GetContigPatternSize (), Record.GetContigPid (), EVP_ExecuteNormal, FALSE, OVERLAY_BLOCK_SIZE, dummy_free_block_index);
			    if (return_addr != EVe_PT_MEM_FULL) {
				lFoundAddress = TRUE;
				// return_addr could be different than StartAddress, so update StartAddress as return_addr for allocation address
				StartAddress = return_addr;
			    }
			}
		    }
		    // Step 4 : If addres was found, allocate the pattern at StartAddress
		    //          else allocate the pattern at the end of the memory
		    if (lFoundAddress == TRUE) {
			// Set the Pid to be used when creating records by ThreadAllocator (should be done before AllocatePattern() is called)
			ThreadAllocator::SetPatternId (PatIdMap[pid_index]);
			// Allocate the pattern at the StartAddress in current thread
			threadAllocator -> AllocatePattern (GetVSegId (), StartAddress, Record.GetContigPatternSize (), Record.GetContigPid (), EVP_ExecuteNormal, FALSE, OVERLAY_BLOCK_SIZE);
			// Update the address in PatIdThreadAddrMap
			PatIdThreadAddrMap[pid_index][thread_index] = StartAddress;
		    }
		    else {
			// Set the Pid to be used when creating records by ThreadAllocator (should be done before AllocatePattern() is called)
			ThreadAllocator::SetPatternId (PatIdMap[pid_index]);
			// Allocate the pattern at the end by forcing overflow
			threadAllocator -> ForceAddPatternAtEnd (GetVSegId (), Record.GetContigPatternSize (), PatIdMap[pid_index], Record.GetContigPid (), EVP_ExecuteNormal);
			// Set the address in PatIdThreadAddrMap with invalid address
			PatIdThreadAddrMap[pid_index][thread_index] = -1;
		    }
		    // Mark the current pattern processed (for other threads, it will again set it processed)
		    PatternProcessed[pid_index] = TRUE;
		    // If part of contig chain, update the other pattern addresses for current thread
		    if ((Record.GetPatternSize() != Record.GetContigPatternSize ()) && (Record.GetContigPatternSize () > 0)) {
			tr_assert (Record.GetObjectType () == EV_PATTERN_LV);
			PatternLV *MasterPatLV = (PatternLV *) Record.GetObject ();
			tr_assert (MasterPatLV != NULL);
			PatternLV *ChildPatLV = MasterPatLV -> GetToPattern ();
			int NextPatternLoadAddress = ((lFoundAddress == TRUE) ? (StartAddress + Record.GetPatternSize ()) : -1);
			while (ChildPatLV != NULL) {
			    int child_plvid = ChildPatLV -> GetPatternLVID ();
			    int child_plvid_index = PatIdMap.FindValue (child_plvid);
			    // Mark the current child pattern processed (for other threads, it will again set it processed)
			    PatternProcessed[child_plvid_index] = TRUE;
			    tr_assert (child_plvid_index != -1);
			    PatIdThreadAddrMap[child_plvid_index][thread_index] = NextPatternLoadAddress;
			    PidRecord &ChildRecord = GetPidRecord (child_plvid_index);
			    NextPatternLoadAddress += ((lFoundAddress == TRUE) ? ChildRecord.GetPatternSize () : 0);
			    // Get next pattern in contigous chain
			    ChildPatLV = ChildPatLV -> GetToPattern ();
			} /* end of while (ChildPatLV != ...) */
		    } /* end of if ((Record.GetPatternSize() != ...)) */
		} /* end of for (int thread_index = 0; ...) */
		if (lGlobalAddressUsed == TRUE) {
		    // Increment the GlobalStartAddressAcrossAllThreads by ContigPatternSize
		    GlobalStartAddressAcrossAllThreads += Record.GetContigPatternSize ();
		    // Update it to next mod OVERLAY_BLOCK_SIZE
		    int fill_size = (OVERLAY_BLOCK_SIZE - (Record.GetContigPatternSize () % OVERLAY_BLOCK_SIZE)) % OVERLAY_BLOCK_SIZE;
		    GlobalStartAddressAcrossAllThreads += fill_size;
		    // If exceeded the MaxSize, mod with MaxSize
		    GlobalStartAddressAcrossAllThreads %= EV_MAX_CPM_SIZE;
		    if (GlobalStartAddressAcrossAllThreads < RESERVED_CPM_SIZE) {
		        GlobalStartAddressAcrossAllThreads = RESERVED_CPM_SIZE;
		    }
		} /* end of if (lGlobalAddressUsed == ...) */
	    } /* end of if (Record.GetContigPatternSize () > ...) */
	} /* end of if (PatternProcessed[pid_index] == ...) */
    } /* end of for (int pid_index = 0; ...) */
    // Free the dynamic memory of PatternProcessed (not needed any longer)
    delete []PatternProcessed;
    // Now check for each ThreadAllocator for overflow and process them
    int NumThreadReloadIds = ThreadIdMap.LargestDefined () + 1;
    for (int thread_index = 0; thread_index < NumThreadReloadIds; thread_index++) {
	ThreadAllocator *threadAllocator = GetThreadAllocatorByIndex (thread_index);
	if (threadAllocator == NULL) {
	    continue;	// with next ThreadAllocator
	}
	if (threadAllocator -> GetOverflowFlag() == TRUE) {
	    // Check whether all patterns fit in current thread
	    int TotalThreadRequirement = 0;
	    int num_pids_in_thread = ThreadIdToPatIdMap[thread_index].LargestDefined() + 1;
	    int ii = 0;
	    for ( ii = 0; ii < num_pids_in_thread; ii++) {
		int Pid = ThreadIdToPatIdMap[thread_index][ii];
		if (Pid != -1) {
		    pid_index = PatIdMap.FindValue (Pid);
		    tr_assert (pid_index != -1);
		    PidRecord &Record = GetPidRecord (pid_index);
		    int ContigSizeNeeded = Record.GetContigPatternSize ();
		    if (ContigSizeNeeded > 0) {
			int ExtraVectorsNeeded = (OVERLAY_BLOCK_SIZE - (ContigSizeNeeded % OVERLAY_BLOCK_SIZE)) % OVERLAY_BLOCK_SIZE;
			TotalThreadRequirement += (ContigSizeNeeded + ExtraVectorsNeeded);
		    }
		}
	    }
	    // Try to arrange patterns in current thread only if current thread fits
            // PAR UDIG - not sure if this function is relevant
            if (TotalThreadRequirement > (EV_MAX_CPM_SIZE - RESERVED_CPM_SIZE)) {
                // Update thread with Error condition. Can not fit all patterns.
                // Display error message and still do the allocation/overlap patterns
                int threadId = threadAllocator -> GetBoardId ();
                UTL_BurstLoader *loader = UTL_BurstLoader::GetLoaderByThreadID(threadId);
                const char* thread_name = (loader) ? loader->GetName() : NULL;
                char ErrorMsgBuffer[500];
                sprintf (ErrorMsgBuffer, "CPM memory overlow for Virtual Segment Id : %d, Thread Id : %d, Thread Name : %s. Could not compress all patterns. After compression require %d vectors, whereas total available vectors are %d.",
                         GetVSegId (), threadId, EV_NS(thread_name), TotalThreadRequirement, (EV_MAX_CPM_SIZE - RESERVED_CPM_SIZE));
                tr_error_handler (ERR_EVERROR, EV_PT_ALLOC, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, ErrorMsgBuffer);
            }
	    // There are various techniques which can be used here.
	    // Step 1 : Try to move/allocate only those patterns which are beyond MaxCpm
	    //	    Findout which pattern are allocated beyond end of CPM memory (> MaxCpm)
	    //	    and delete their allocation and try allocating them from 0.
	    //	    If there remains no pattern at the end with allocated address > MaxCpm,
	    //	    clear the Overflow flag and skip rest of the Steps.
	    // Step 2 : Try smart move, which ensures minimum overlay, but still fits all patterns
	    //	    (not implemented yet)
	    // Step 3 : Brute force allocation (allocate first come fist basis)
	    //	    (final step)
	    //
	    // At present only Step 3 is implemented. In future Step 1 and multiple Step 2
	    // can be implemented to make it more smart.
	    threadAllocator -> Zap ();	// Clear all previous allocation, as well as Overflowflag
	    int ThreadReloadId = ThreadIdMap[thread_index];
	    tr_assert (ThreadReloadId >= 0);
	    int StartAddress = RESERVED_CPM_SIZE;
	    for (ii = 0; ii < num_pids_in_thread; ii++) {
		int Pid = ThreadIdToPatIdMap[thread_index][ii];
		if (Pid != -1) {
		    pid_index = PatIdMap.FindValue (Pid);
		    tr_assert (pid_index != -1);
		    PidRecord &Record = GetPidRecord (pid_index);
		    int ContigSizeNeeded = Record.GetContigPatternSize ();
		    if (ContigSizeNeeded > 0) {
			// Set the Pid to be used when creating records by ThreadAllocator (should be done before AllocatePattern() is called)
			ThreadAllocator::SetPatternId (PatIdMap[pid_index]);
			// Allocate the pattern at the StartAddress in current thread
			int allocate_status = threadAllocator -> AllocatePattern (GetVSegId (), StartAddress, ContigSizeNeeded, Record.GetContigPid (), EVP_ExecuteNormal, FALSE, OVERLAY_BLOCK_SIZE);
			int pid_to_thread_index = PatIdToThreadIdMap[pid_index].FindValue (ThreadReloadId);
			tr_assert (pid_to_thread_index >= 0);
			PatIdThreadAddrMap[pid_index][pid_to_thread_index] = (allocate_status != EVe_PT_MEM_FULL) ? StartAddress : -1;
			// If part of contig chain, update the other pattern addresses for current thread
			if (Record.GetPatternSize() != ContigSizeNeeded) {
			    tr_assert (Record.GetObjectType () == EV_PATTERN_LV);
			    PatternLV *MasterPatLV = (PatternLV *) Record.GetObject ();
			    tr_assert (MasterPatLV != NULL);
			    PatternLV *ChildPatLV = MasterPatLV -> GetToPattern ();
			    int NextPatternLoadAddress = StartAddress + Record.GetPatternSize ();
			    while (ChildPatLV != NULL) {
				int child_plvid = ChildPatLV -> GetPatternLVID ();
				int child_plvid_index = PatIdMap.FindValue (child_plvid);
				tr_assert (child_plvid_index != -1);
				PatIdThreadAddrMap[child_plvid_index][pid_to_thread_index] = (allocate_status != EVe_PT_MEM_FULL) ? NextPatternLoadAddress : -1;
				PidRecord &ChildRecord = GetPidRecord (child_plvid_index);
				NextPatternLoadAddress += ChildRecord.GetPatternSize ();
				ChildPatLV = ChildPatLV -> GetToPattern ();	// Get next pattern in contigous chain
			    }
			}
			if (allocate_status != EVe_PT_MEM_FULL) {
			    // Update the StartAddress for next pattern allocation
			    int ExtraVectorsNeeded = (OVERLAY_BLOCK_SIZE - (ContigSizeNeeded % OVERLAY_BLOCK_SIZE)) % OVERLAY_BLOCK_SIZE;
			    StartAddress += (ContigSizeNeeded + ExtraVectorsNeeded);
			    // If exceeded the MaxSize, mod with MaxSize (possible as threads larger than 4k, we would still try and allocate)
			    StartAddress %= EV_MAX_CPM_SIZE;
			    if (StartAddress < RESERVED_CPM_SIZE) {
				StartAddress = RESERVED_CPM_SIZE;
			    }
			}
		    }
		}
	    }
	}
	// Go though all the allocated addresses and make sure they are valid value (>32).
	// Note : If Pattern size is 0, (error during translation/loading), it doesn't get
	//        allocated. To protect from crashing at other places, force their address
	//        to 32. This is hack.
	int ThreadReloadId = ThreadIdMap[thread_index];
	tr_assert (ThreadReloadId >= 0);
	int num_pids_in_thread = ThreadIdToPatIdMap[thread_index].LargestDefined() + 1;
	for (int ii = 0; ii < num_pids_in_thread; ii++) {
	    int Pid = ThreadIdToPatIdMap[thread_index][ii];
	    if (Pid != -1) {
		pid_index = PatIdMap.FindValue (Pid);
		tr_assert (pid_index != -1);
		int pid_to_thread_index = PatIdToThreadIdMap[pid_index].FindValue (ThreadReloadId);
		tr_assert (pid_to_thread_index >= 0);
		if (PatIdThreadAddrMap[pid_index][pid_to_thread_index] < RESERVED_CPM_SIZE) {
		    // Program it to some value which is although valid, would not be normally be assigned
		    // by the allocator. Hence RESERVED_CPM_SIZE - 4.
		    PatIdThreadAddrMap[pid_index][pid_to_thread_index] = RESERVED_CPM_SIZE - 4;
		}
	    }
	}
    }
    // Not backup the current VirtualSegmentAllocater for use by next resolve
    if (BackupVSegAllocatorPtr == NULL) {
	BackupVSegAllocatorPtr = new VirtualSegmentAllocator (VirtualSegmentNumber);
    }
    if (BackupVSegAllocatorPtr != NULL) {
	BackupVSegAllocatorPtr -> UpdateBackupObject (*this);
    }
#endif
}

/* *************************************************************************** */

void VirtualSegmentAllocator::
MergeThreadIdToPatIdMap (int ThreadReloadId, IntArray &patIdArray, IntArray *patIdThreadAddrArrayPtr) const
{
    // Find if ThreadReloadId already exist
    int thread_index = ThreadIdMap.FindValue (ThreadReloadId);
    if (thread_index != -1) {
	VirtualSegmentAllocator *non_const_this = (VirtualSegmentAllocator *) this;
	int num_pids_in_thread = ThreadIdToPatIdMap[thread_index].LargestDefined() + 1;
	for (int ii = 0; ii < num_pids_in_thread; ii++) {
	    int Pid = ThreadIdToPatIdMap[thread_index][ii];
	    if (Pid != -1) {
		int pid_index = PatIdMap.FindValue (Pid);
		tr_assert (pid_index != -1);
		// Add the current Pid and its address for ThreadRealodId only if not available
		if (patIdArray.FindValue (Pid) == -1) {
		    int index = patIdArray.StickIt (Pid);
		    if (patIdThreadAddrArrayPtr != NULL) {
			int pid_to_thread_index = PatIdToThreadIdMap[pid_index].FindValue (ThreadReloadId);
			if (pid_to_thread_index != -1) {
			    (*patIdThreadAddrArrayPtr)[index] = PatIdThreadAddrMap[pid_index][pid_to_thread_index];
			}
		    }
		}
	    }
	}
    }
}


void VirtualSegmentAllocator::
DebugDumpAll (FILE *fout, int32 indent)
{
    std::map<int, VirtualSegmentAllocator *>::iterator SegIter;
    for (SegIter = GetGlobalSegAllocator().begin(); SegIter != GetGlobalSegAllocator().end(); SegIter++) {
	VirtualSegmentAllocator* vsa = SegIter->second;
	if (vsa) vsa->DebugDump(fout, indent);
    }
}

/* *************************************************************************** */

void VirtualSegmentAllocator::
DebugDump (FILE *fout, int32 indent) const
{
    VirtualSegmentAllocator *non_const_this = (VirtualSegmentAllocator *) this;
    fprintf (fout, "%sDebugDump of VirtualSegmentAllocator (%d) :\n", EV_NS(BaseSharedObject::Indent (indent)), GetVSegId ());
    int NumThreadReloadIds = ThreadIdMap.LargestDefined () + 1;
    fprintf (fout, "%sNumThreadIds = %d, GlobalStartAddressAcrossAllThreads = %d\n", EV_NS(BaseSharedObject::Indent (indent)), NumThreadReloadIds, GlobalStartAddressAcrossAllThreads);
    fprintf (fout, "%s%8s  %8s  %-20s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS("Index"), EV_NS("ThreadId"), EV_NS("Pids [Address]"));
    fprintf (fout, "%s%8s  %8s  %-20s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS("-----"), EV_NS("--------"), EV_NS("--------------------"));
    int thread_index = 0;
    for (thread_index = 0; thread_index < NumThreadReloadIds; thread_index++) {
	fprintf (fout, "%s%8d  %8d  ", EV_NS(BaseSharedObject::Indent (indent + 1)), thread_index, ThreadIdMap[thread_index]);
	int num_pids_in_thread = ThreadIdToPatIdMap[thread_index].LargestDefined() + 1;
	for (int ii = 0; ii < num_pids_in_thread; ii++) {
	    int Pid = ThreadIdToPatIdMap[thread_index][ii];
	    int PidAddress = -1;
	    if (Pid >= 0) {
		int pid_index = PatIdMap.FindValue (Pid);
		int pid_to_thread_index = PatIdToThreadIdMap[pid_index].FindValue (ThreadIdMap[thread_index]);
		if (pid_to_thread_index >= 0) {
		    PidAddress = PatIdThreadAddrMap[pid_index][pid_to_thread_index];
		}
	    }
	    fprintf (fout, "%d [%d], ", ThreadIdToPatIdMap[thread_index][ii], PidAddress);
	}
	fprintf (fout, "\n");
    }
    for (thread_index = 0; thread_index < NumThreadReloadIds; thread_index++) {
	fprintf (fout, "%sThreadAllocator[%d] : ", EV_NS(BaseSharedObject::Indent (indent + 1)), thread_index);
	ThreadAllocator *threadAllocator = GetThreadAllocatorByIndex (thread_index);
	if (threadAllocator != NULL) {
	    threadAllocator -> DebugDump (fout, indent + 1);
	}
    }
    int NumPids = PatIdMap.LargestDefined () + 1;
    int NumPidRecords = PidRecordArray.LargestDefined () + 1;
    fprintf (fout, "%sNumPatternIds = %d, NumPidRecords = %d\n", EV_NS(BaseSharedObject::Indent (indent)), NumPids, NumPidRecords);
    fprintf (fout, "%s%8s  %8s  %8s  %8s  %8s  %8s  %30s  %8s  %8s  \n",
	     EV_NS(BaseSharedObject::Indent (indent + 1)),
	     EV_NS("Index"),
	     EV_NS("Pid"),
	     EV_NS("MPid"),
	     EV_NS("PatSize"),
	     EV_NS ("MPatSize"),
	     EV_NS("ObjType"),
	     EV_NS("Name"),
	     EV_NS("Flags"),
	     EV_NS("ThreadIds [Address]"));
    fprintf (fout, "%s%8s  %8s  %8s  %8s  %8s  %8s  %30s  %8s  %8s  \n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS("-----"), EV_NS("---"), EV_NS("----"), EV_NS("-------"), EV_NS ("--------"), EV_NS("-------"), EV_NS("------------------------------"), EV_NS("-----"), EV_NS("-------------------"));
    for (int pid_index = 0; pid_index < NumPids; pid_index++) {
	fprintf (fout, "%s%8d  %8d  ", EV_NS(BaseSharedObject::Indent (indent + 1)), pid_index, PatIdMap[pid_index]);
	PidRecord &Record = non_const_this -> GetPidRecord (pid_index);
	ev_type obj_type = (ev_type)Record.GetObjectType ();
	BaseSharedObject *ObjectPtr = Record.GetObject ();
	PatternLV *PatLV = NULL;
        //	EVO_Thread *ThreadPtr = NULL;
	switch (obj_type) {
	case EV_PATTERN_LV:
	    PatLV = (PatternLV *) ObjectPtr;
	    tr_assert (PatLV != NULL);
	    break;
	}
	fprintf (fout, "%8d  %8d  %8d  %8s  %08x  ",
		 Record.GetMasterPid (),
		 Record.GetPatternSize (),
		 Record.GetContigPatternSize (),
		 EV_NS((obj_type == EV_PATTERN_LV) ? "Pattern" : "Unknown"),
                 //		 EV_NS((PatLV != NULL) ? PatLV -> GetName () : ((ThreadPtr != NULL) ? ThreadPtr -> GetName () : "")),
		 Record.GetUpdateFlags ());
	int UsedInNumThreads = PatIdToThreadIdMap[pid_index].LargestDefined () + 1;
	for (thread_index = 0; thread_index < UsedInNumThreads; thread_index++) {
	    fprintf (fout, "%d [%d], ", PatIdToThreadIdMap[pid_index][thread_index], PatIdThreadAddrMap[pid_index][thread_index]);
	}
	fprintf (fout, "\n");
    }
    if (BackupVSegAllocatorPtr != NULL) {
	fprintf (fout, "\n%sBegin DebugDump of BackupVSegAllocator:\n", EV_NS(BaseSharedObject::Indent (indent)));
	BackupVSegAllocatorPtr -> DebugDump (fout, indent + 1);
	fprintf (fout, "%sEnd DebugDump of BackupVSegAllocator\n\n", EV_NS(BaseSharedObject::Indent (indent)));
    }
}

/* *************************************************************************** */

void VirtualSegmentAllocator::
UpdateBackupObject (const VirtualSegmentAllocator &other)
{
    // This method doesnot copy all members of VirtualSegmentAllocator
    // It copies only those members, which are used for identifying last pattern resolve address
    PatIdMap		= other.PatIdMap;
    PatIdToThreadIdMap	= other.PatIdToThreadIdMap;
    PatIdThreadAddrMap	= other.PatIdThreadAddrMap;
}

void VirtualSegmentAllocator::
ComputeAndNotifyPidAddress ()
{
    std::map<VirtualSegmentAllocator *, bool> sortRequired;
    for (auto it1 = GetGlobalSegAllocator().begin(); it1 != GetGlobalSegAllocator().end(); ++it1)
        if (it1 -> second != NULL) {
            if (it1 -> second->PatIdMapSortRequired()) {
                sortRequired[it1->second] = true;
                it1 -> second -> ComputePidAddress();
            }
            else
                sortRequired[it1->second] = false;
        }
    // Submit Pid array for respective ThreadIds to the TPA
    for (auto it2 = GetGlobalSegAllocator().begin(); it2 != GetGlobalSegAllocator().end(); ++it2)
        if (it2 -> second != NULL)
            if (sortRequired[it2->second])
                it2 -> second -> NotifyThreadIdInformation();
}

void VirtualSegmentAllocator::
ClearThreadIdUsage (int threadId)
{
    for (auto it1 = GetGlobalSegAllocator().begin(); it1 != GetGlobalSegAllocator().end(); ++it1)
        if (it1 -> second != NULL)
            it1 -> second -> ClearThreadId(threadId);
}

void VirtualSegmentAllocator::
SubmitPatternInfo (int threadId, int pid, int utl_patternlv, int pattern_size, int vsegment)
{
    auto it1 = GetGlobalSegAllocator().find(vsegment);
    if ((it1 == GetGlobalSegAllocator().end()) || (it1 -> second == NULL)) {
        VirtualSegmentAllocator *vseg = new VirtualSegmentAllocator(vsegment);
        GetGlobalSegAllocator()[vsegment] = vseg;
        it1 = GetGlobalSegAllocator().find(vsegment); 
    }
    PatternLV *cpmPatLVPtr = EV_CURTP -> GetPatternLV(utl_patternlv);
    if (cpmPatLVPtr != NULL)
        it1 -> second -> SubmitPatternInfo (threadId, pid, pid, pattern_size, pattern_size, cpmPatLVPtr, EV_PATTERN_LV);
}

void VirtualSegmentAllocator::
UnsubmitPatternId (int pid)
{
    for (auto it1 = GetGlobalSegAllocator().begin(); it1 != GetGlobalSegAllocator().end(); ++it1)
        if (it1 -> second != NULL)
            it1 -> second -> RemovePatternId(pid);
}

/* *************************************************************************** */

PidRecord::
PidRecord (const PidRecord &other)	
{ 
    *this = other; 
}

PidRecord& PidRecord::operator= (const PidRecord &other)
{
  MasterPid	  = other.MasterPid;
  PatternSize	  = other.PatternSize;
  ContigPatternSize = other.ContigPatternSize;
  ObjectPtr	  = other.ObjectPtr;
  ObjectType	  = other.ObjectType;
  UpdateFlags	  = other.UpdateFlags;
  return (*this);
}

/* *************************************************************************** */

BaseSharedObject* PidRecord::
GetObject () const 
{ 
    return (ObjectPtr.dref ()); 
}

/* *************************************************************************** */
