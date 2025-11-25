#ifndef FAILINFODATABASE_HXX
#define FAILINFODATABASE_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: FailInfoDatabase.hxx

	Created: 02-11-08 .Niraj.

	Purpose:

	History:

 ***************************************************************************/
#include "tester_config.h"

#ifndef MULTISITE_HXX
#include <Multisite.hxx>
#endif

#ifndef VIRTARRAY_HXX
#include <dev/VirtArray.h>
#endif

#ifndef EV_SEGMENT_HXX
#include <Segments.hxx>
#endif

/* ***************************************************************************** */
#if !defined(PHASE_SA_TOOLS)

class FailInfoSiteRecord {
private:
    ev_SiteNumber	Site;
    int32		VSegmentId;
    VIntArray		FailCounts;
    VInt2dArray		BoardFailLogIndex;
    boolean		NeedSorting;
    boolean		Available;

    // Copy constructor and Assignment operators (Not implemented)
    FailInfoSiteRecord (const FailInfoSiteRecord &);
    FailInfoSiteRecord &operator= (const FailInfoSiteRecord &);

    // Private methods
    void SortDatabaseByCount ();
public:
    void Clear ();	// Clears the FailCounts to start adding new fail informations
    FailInfoSiteRecord ();	// Default constructor
    void MarkUsed (ev_SiteNumber site, int32 vsegid);
    ev_SiteNumber GetSiteNumber () const;
    int32 GetVSegmentId () const;
    boolean IsAvailable () const;
    void AddFail (int32 Count, int32 BoardId, int32 LogIndex);

    int32 GetIndexForCount (int32 Count, boolean CreateIfNotFound = FALSE) const;
    int32 NumFailCounts () const;
    int32 *GetFailCountsArray () const;
    const int32 *GetFailIndexes (int32 Count) const;
    void DebugDump (FILE *fp = stdout, int32 indent = 0) const;
};

/* ***************************************************************************** */

class FailInfoDatabase {
private:
    VIntPtrArray	FailInfoSiteRecords;

    // Copy constructor and Assignment operators (Not implemented)
    FailInfoDatabase (const FailInfoDatabase &);
    FailInfoDatabase &operator= (const FailInfoDatabase &);
public:
    FailInfoDatabase ();	// Default constructor
    ~FailInfoDatabase ();       // Destructor
    FailInfoSiteRecord *GetFailInfoSiteRecord (ev_SiteNumber site, int32 vsegid, boolean CreateIfNotFound = FALSE) const;
    void DebugDump (FILE *fp = stdout, int32 indent = 0) const;
};


#endif		/* #if !defined(PHASE_SA_TOOLS) */
/* ***************************************************************************** */

enum ev_Exec_Command {
    EV_EC_GetSegmentSiteFails,			/* Get the fail info per site / segment */
    EV_EC_GetHeaderInfo,			/* Get datalog header info */
    EV_EC_GetFailDlogInfo,			/* Get the fail only datalog info */
    EV_EC_GetAllDlogInfo,			/* Go back and get the datalog all info */
    EV_EC_ReadyNextSite,			/* Get next site setup and executed */
    EV_EC_QualifyPhantomFail,			/* Check to see if fail cycle has phantom fails (HFM on FXHS) */
    EV_EC_Done
};

enum ev_Exec_SyncFlag {
    evE_NOP,			/* either inactive or doing a task */
    evE_Active,			/* other side is active */
    evE_Datalog,		/* Need to enter datalog service */
    evE_Done,			/* done with action */
    evE_Error,			/* error condition */
    evE_Reset,			/* soft reset was hit */
    evE_NoSyncFlag
};

enum ev_Exec_FlagType {
    evE_EntryExit,		/* handshake in and out of service routines */
    evE_Command,		/* handshake for client - server commands */
    evE_SpareFlag1,
    evE_MaxExecFlags
};

enum ev_Exec_GenFlags {		/* generic global flags for pattern execution */
   evE_NoGenFlags =	0x0,
   evE_KAPExecution =	0x1
};

#define EV_EXEC_BUFF_SIZE		512		/* must be power of two so mask works */
#define EV_EXEC_BUFF_MASK		(EV_EXEC_BUFF_SIZE - 1)

struct ev_exec_comm_buff {
    int32				Buff[EV_EXEC_BUFF_SIZE];
    volatile unsigned32			WPtr;
    volatile unsigned32			RPtr;

};

struct ev_pattern_exec_comm_struct {
#if !defined(PHASE_SA_TOOLS)
    int32				Flags;
    volatile int32			TPAFlag;			/* tpa originated */
    volatile ev_Exec_GenFlags		GenericFlags;			/* comminication flags */
    volatile int32			DLTransaction;			/* transaction counter for DLOG */
    volatile int32			SoftReset;			/* will be true when reset is hit */
    volatile int32			TCFlag;				/* ev_exec originated */
    volatile ev_SiteMaskT		SiteMask;			/* site expansion */
    volatile boolean			ContinueDL;			/* continue after this datalog */
    volatile int32			Abort;				/* hard abort */
    unsigned32				TriggerFlags;
    int32				DatalogCount;

    /* Variables used by TPA during execution */
    boolean				DatalogPerformed;
    boolean				ExecStatus;
    boolean				PatternReExecuted;
    int					PatExecCxt;			/* MSDI, VLSI, etc. */
    volatile int			CommandNum;
    int32 				pins [MAX_TESTER_PINS_ARRAYSIZE + 1];
    int32 				attr [MAX_TESTER_PINS_ARRAYSIZE + 1];

    /* Variables and buffer used for TC to TPA communication */
    ev_exec_comm_buff			TCtoTPA;
    ev_exec_comm_buff			TPAtoTC;

    boolean				RunningContinousPattern;	/* TRUE when inside TestPatternContinue */  
    /* Used by VX4 tester to determine when to reset FACB after BasePeriod change */
    volatile double			EarlyFacbResetTime;

    void Reset ();			/* reset back to a testing condition */
    void ReadyExec (ev_Exec_SyncFlag tpa_flag, ev_Exec_SyncFlag tc_flag, boolean running_cont_pattern, int cxt = 0);
    void SetGenFlag(ev_Exec_GenFlags flag)	{ GenericFlags = ev_Exec_GenFlags(GenericFlags | flag); }
    void ResetGenFlag(ev_Exec_GenFlags flag)	{ GenericFlags = ev_Exec_GenFlags(GenericFlags & ~flag); }
    void ResetDLTransaction()                   { DLTransaction = 0; }
#endif
};

#endif		/* #if !defined(FAILINFODATABASE_HXX) */
