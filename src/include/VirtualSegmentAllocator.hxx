#ifndef VIRTUALSEGMENTALLOCATOR_HXX
#define VIRTUALSEGMENTALLOCATOR_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: VirtualSegmentAllocator.hxx

	Created: 02-08-20 .Niraj Rangwala.

	Purpose:

	History:

 ***************************************************************************/

#ifndef BOARDALLOCATOR_HXX
#include <BoardAllocator.hxx>
#endif

#ifndef PRIMITIVE_ARRAYS_HXX
#include <PrimitiveArrays.hxx>
#endif

#ifndef PATTERN_LOAD_H
#include <pattern_load.h>
#endif

#ifndef ARRAY_TYPEDEFS_HXX
#include <array_typedefs.hxx>
#endif

typedef BoardAllocator ThreadAllocator;
typedef BoardAllocatorArray ThreadAllocatorArray;

enum PidRecordFlags {
    VSRecord_Virgin		= 0x00,
    VSRecord_NewInit		= 0x01,
    VSRecord_Updated		= 0x02,
    VSRecord_NeedsAllocation	= 0x04
    // MarkedForDelete	= 0x80
};

struct PidRecord {
    int MasterPid;
    int PatternSize;
    int ContigPatternSize;
    BaseSharedObjectPtr ObjectPtr;
    int ObjectType;
    int UpdateFlags;
public:
    PidRecord (const PidRecord &other);	         // Copy constructor
    PidRecord &operator= (const PidRecord &other);		// Assignment operator

    // Member access methods
    int GetContigPid () const		{ return -1; }		// No contig support needed at present
    int GetMasterPid () const		{ return MasterPid; }
    int GetPatternSize () const		{ return PatternSize; }
    int GetContigPatternSize () const	{ return ContigPatternSize; }
    int GetObjectType () const		{ return ObjectType; }
    BaseSharedObject* GetObject () const;
    void SetUpdateFlags (int flags)	{ UpdateFlags |= flags; }
    void ResetUpdateFlags (int flags)	{ UpdateFlags &= ~flags; }
    int GetUpdateFlags () const		{ return UpdateFlags; }
};

class VirtualSegmentAllocator {
    // Private data members
    int 			VirtualSegmentNumber;
    int				GlobalStartAddressAcrossAllThreads;

    IntArray 			ThreadIdMap;
    Int2dArray			ThreadIdToPatIdMap;	// Always in sync with ThreadIdMap
    ThreadAllocatorArray 	ThreadAllocators;	// Always in sync with ThreadIdMap

    IntArray			PatIdMap;
    Int2dArray			PatIdToThreadIdMap;	// Always in sync with PatIdMap
    Int2dArray			PatIdThreadAddrMap;	// Always in sync with PatIdMap and PatIdToThreadIdMap
    FlatArray			PidRecordArray;		// Always in sync with PatIdMap

    VirtualSegmentAllocator*	BackupVSegAllocatorPtr;	// Keeps pointer to backup VirtualSegmentAllocator object
    bool                        PatIdMapNeedsSort;

    static std::map<int, VirtualSegmentAllocator *>& GetGlobalSegAllocator();

    // Private methods
    int AddPatternId (int Pid, boolean &lNewPattern);
    int AddThreadId (int ThreadReloadId, boolean &lNewThread);
    void SortPatternsByUsageAndContigSize ();
    PidRecord &GetPidRecord (int pid_index);
    void UpdateBackupObject (const VirtualSegmentAllocator &other);
    VirtualSegmentAllocator (const VirtualSegmentAllocator &other);		// Not implemented
    VirtualSegmentAllocator &operator= (const VirtualSegmentAllocator &other);	// Not implemented
public:
    VirtualSegmentAllocator (int VSegId);
    ~VirtualSegmentAllocator ();
    int GetVSegId () const;
    ThreadAllocator *GetThreadAllocator (int ThreadReloadId) const;
    ThreadAllocator *GetThreadAllocatorByIndex (int index) const;
    void ClearThreadId (int ThreadReloadId);	// Clears ThreadReloadId references, leaving its reference in ThreadIdMap as well as ThreadAllocator (Typically called from PSeqAllocator during reallocation)
    void RemovePatternId (int Pid);		// Deletes all Pid references, including its reference in PatIdMap (Typically called from Pattern destructor or from PatternExec Autogen allocate)
    void ClearPatternId (int Pid);		// Clears Pid references, leaving its reference in PatIdMap (Typically callled from PSeqAllocator during reallocation)
    void SubmitPatternInfo (int ThreadReloadId, int Pid, int MasterPid, int PatSize, int ContigPatSize, BaseSharedObject *objectPtr, ev_type object_type);
    void ComputePidAddress ();
    void NotifyThreadIdInformation ();
    void MergeThreadIdToPatIdMap (int ThreadReloadId, IntArray &patIdArray, IntArray *patIdThreadAddrArrayPtr) const;
    void DebugDump (FILE *fp = stdout, int32 indent = 0) const;
    bool PatIdMapSortRequired() const {  return PatIdMapNeedsSort; }
    
    static void DebugDumpAll (FILE *fp = stdout, int32 indent = 0);

	// Global Allocator methods
    static void ComputeAndNotifyPidAddress ();
    static void ClearThreadIdUsage (int threadId);
    static void SubmitPatternInfo (int threadId, int pid, int utl_patternlv, int pattern_size, int vsegment = 0);
    static void UnsubmitPatternId (int pid);
};

#endif

