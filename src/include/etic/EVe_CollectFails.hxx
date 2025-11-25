#ifndef EVE_COLLECTFAILS_HXX
#define EVE_COLLECTFAILS_HXX
// Copyright (C) LTX Corp 2000-2001
//               ALL RIGHTS RESERVED
//
// Author: Loren Stauffer
// Module: EVe_CollectFails.hxx
// Created: August 4, 2000
// Description:  ETIC to support interim CollectFails solution for FusionHF.
//
// History:
//    10-28-04  glm  Add validate functions

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <pattern_exec.hxx>

class EVe_CollectFails : public EVe_BaseEtic {
    public:
#if !TPA
	EVe_CollectFails (//EVO_Thread *thread,
		EVe_TestPatternsStruct &exec_info,
		EV_Pgid pgid,
		boolean	single_exec,
		int32 max_fails,
		ev_ArrayId *fail_counts,
		ev_multi_int32 *num_counts,
		const ev_MinorId& minor_id,
		const char *file,
		unsigned32 line);

	const ev_multi_int32 &GetIntResult () const;
#else
#endif
#if !TPA
    virtual void FormatBreakBefore(char *,int) const;
    virtual boolean ParamCheck() const;
#endif

    private:
#if !TPA
//	EVO_Thread			*Thread;		/* Which thread is used */
#else
//	void				*Thread;
#endif
	EV_Pgid				Pgid;			/* Pins to test */
	EVe_TestPatternsStruct		ExecObj;		/* Pattern execution information */
	EVe_TestPatternsResult		Returns;
	boolean				SingleExec;		/* Only count fails of single pattern execution */
	int32				MaxFails;		/* Max number of fails to allow before aborting */
	volatile boolean		Abort;			/* if Fail Logging limit is reached */
	ev_multi_int32			NumFails;		/* Number of fails counted */
	ev_ArrayId			*FailCounts;		/* Array of pattern counts that failed */
	ev_multi_int32			*NumCounts;		/* Number of counts executed to achieve NumFails */
	ev_PackedSiteInfo		EnabledSites;		/* For running multiple sites */
	ev_PackedSiteInfo		PreEnabledSites;	/* For running multiple sites */
	tr_float_t			DataRetentionTime;
	volatile EVe_TMSCommBlock	Comm;			/* Used to send count data from tpa to Ev_exec */
    virtual void TriggerAfterHook() const;
	ETIC_DECLARATIONS(EVe_CollectFails);
};

#if TPA

#include <MemoryDescriptor.hxx>

#define EV_COLLECTFAILS_HANDLE 0x7777
#define DWBF_PER_TESTER      (PINS_PER_TPA / PINS_PER_DWBF)
#define FARM_PER_DWBF        (PINS_PER_DWBF / PINS_PER_FARM)
#define EV_MAX_DWBF_LOG_SIZE 32767

enum ev_CollectFailStatus {    
    evfs_DONE     = 0xFFFFFFFF,
    evfs_NEXTEXEC = 0xFFFFFFFE,
    evfs_ERROR    = 0xFFFFFFFD
};

class ev_DWBFCache;
class ev_FARMCache;
class ev_PINCache;

class ev_CollectFailsCache : public EV_BaseTSCache {
    public:
	ev_CollectFailsCache ();
	virtual ~ev_CollectFailsCache ();

	void Configure (int32 pins); /* used to set the DWConfig array to the users test program */
	void Setup (int32 pin, int32 max_fails, boolean single_exec, ev_PackedSiteInfo *sites);     /* Used to setup the DWEnabled array to the users test pin */
	void Reset ();               /* Clears the DWEnabled array */
	void ResetConfig ();         /* Clears the DWConfig array */

	boolean CheckForFails ();    /* Determine per pin if a fail ocurred during the previous execution */
	unsigned32 ProcessFails (volatile EVe_TMSCommBlock *comm);
	unsigned32 ProcessFailsX2 (volatile EVe_TMSCommBlock *comm);
	int32 GetNumFails (int32 t_pin);
	unsigned32 GetNumCounts (int32 t_pin);
	boolean IsLogFull (int32 t_pin);

	void DebugDump ();

    private:
	ev_DWBFCache *DWConfig[DWBF_PER_TESTER];  /* Contains all DWBF's in users program positioned by tester channel */
	ev_DWBFCache *DWEnabled[DWBF_PER_TESTER]; /* Contains all DWBF's in users test pin positioned by order in pin */

	int32 NumDWConfig;  /* Number of entries in DWConfig */
	int32 NumDWEnabled; /* Number of entries in DWEnabled */
};

class ev_DWBFCache {
    public:
	ev_DWBFCache (int32 channel);
	~ev_DWBFCache ();

	int32 GetChannel ();
	int32 GetIndex ();
	boolean IsEnabled ();
	boolean HasFails ();

	void ConfigChannel (int32 channel);             /* Add FARM to FAConfig for channel */
	void EnableChannel (int32 channel, int32 site); /* Add FARM to FAEnabled for channel */
	void Reset ();                                  /* Clear flags and NULLify FAEnabled array */

	boolean CheckForFails (); /* Determine if a fail ocurred on any channels on this DWBF */
	unsigned32 ProcessFails (volatile EVe_TMSCommBlock *comm);
	unsigned32 ProcessFailsX2 (volatile EVe_TMSCommBlock *comm);
	void ProcessFailsFast ();
	void ProcessFailsFastX2 ();
	int32 GetNumFails (int32 t_pin);
	unsigned32 GetNumCounts (int32 t_pin);
	boolean IsLogFull (int32 t_pin);

	void DebugDump ();

	static void SetSingleExec (boolean single_exec);

    private:
	ev_FARMCache *FAConfig[FARM_PER_DWBF];  /* Contains FARMs on this DWBF in users program positioned by tester channel */
	ev_FARMCache *FAEnabled[FARM_PER_DWBF]; /* Contains FARMs on this DWBF in users program positioned by order in pin */

	int32 NumFAConfig;  /* Number of entries in FAConfig */
	int32 NumFAEnabled; /* Number of entries in FAEnabled */

	int32 Channel;      /* First tester channel on this DWBF */
	int32 Index;        /* Position in ev_CollectFailsCache::DWConfig array */
	boolean Enabled;    /* Was any pin in FAEnabled Enabled for the last pattern execution */
	boolean Fails;      /* Were any fails reported by CheckForFails on this DWBFs pins during last pattern execution */
	unsigned32 FAMask;

	EV_RegHolder Ptr;
	EV_RegHolder Count;
	EV_RegHolder BdFlag;

	static boolean SingleExec;
};

class ev_FARMCache {
    public:
	ev_FARMCache (int32 channel);
	~ev_FARMCache ();

	int32 GetChannel ();
	int32 GetIndex ();
	boolean IsEnabled ();
	boolean HasFails ();

	void ConfigChannel (int32 channel);             /* Add channel to PConfig */
	void EnableChannel (int32 channel, int32 site); /* Add channel to PEnabled */
	void Reset ();                                  /* Clear flags and NULLify PEnabled array */

	boolean CheckForFails (); /* Determine if any channels in PEnabled had a fail during the last pattern execution */
	unsigned32 ProcessFails (unsigned32 count, volatile EVe_TMSCommBlock *comm);
	unsigned32 ProcessFailsX2 (unsigned32 count, volatile EVe_TMSCommBlock *comm);
	boolean ProcessFailsFast ();
	boolean ProcessFailsFastX2 ();
	int32 GetNumFails (int32 t_pin);
	void UpdateNumCounts (unsigned32 update_count);
	unsigned32 GetNumCounts (int32 t_pin);
	boolean IsLogFull ();

	void DebugDump ();

    private:
	ev_PINCache *PConfig[PINS_PER_FARM];  /* Contains channels on this FARM in users program positioned by tester channel */
	ev_PINCache *PEnabled[PINS_PER_FARM]; /* Contains channels on this FARM in users program positioned by order in pin  */

	int32 NumPConfig;  /* Number of entries in PConfig */
	int32 NumPEnabled; /* Number of entries in PEnabled */

	int32 Channel;     /* First tester channel on this DWBF */
	int32 Index;       /* Position in ev_DWBFCache::FAConfig */
	boolean Enabled;   /* Was any channel in PEnabled Enabled for the last pattern execution */
	boolean Fails;     /* Were any fails reported by CheckForFails on this FARMs channels during last pattern execution */
	boolean LogFull;   /* Were any fails reported by CheckForFails on this FARMs channels during last pattern execution */
	unsigned32 LastLogCount;

	unsigned32 NextPtrCount;
	unsigned32 LastPtr;
};

class ev_PINCache {
    public:
	ev_PINCache (int32 channel);

	int32 GetChannel ();
	int32 GetSite ();
	boolean IsEnabled ();
	boolean HasFails ();

	void EnableChannel (int32 site); /* Enable this channel for fail collection */
	void Reset ();                   /* Clear flags */

	boolean CheckForFails (); /* Read the FFlag register to determine if a fail was reported on this channel */
	unsigned32 ProcessFails (unsigned32 count, volatile EVe_TMSCommBlock *comm);
	unsigned32 ProcessFailsX2 (unsigned32 count, volatile EVe_TMSCommBlock *comm);
	boolean ProcessFailsFast ();
	boolean ProcessFailsFastX2 ();
	int32 GetNumFails ();
	unsigned32 GetNumCounts ();
	void NextData (unsigned32 ptr);
	void SetLastLogCount (unsigned32 count);

	void DebugDump ();

	static void SetMaxFails (int32 max_fails);
	static void SetEnabledSites (ev_PackedSiteInfo *sites);

    private:
	int32 Channel;     /* Tester channel of this pin */
	int32 Site;        /* Which site this channel was in the users pin - only valid when Enabled */
	boolean Enabled;   /* Was this channel Enabled for the last pattern execution */
	boolean Fails;     /* Were any fails reported by CheckForFails on this channel during last pattern execution */
	boolean Processed; /* Has this channel had it's fails process this execution already (ex: by ProcessFailsFast) */
	unsigned32 NumFails;
	unsigned32 LastLogCount;
	unsigned32 Data;

	EV_RegHolder Ptr;         /* FALOGP  */
	EV_RegHolder Log;         /* FALOGD  */
	EV_RegHolder FFlag;       /* FAFMTMD */

	static int32 MaxFails;
	static ev_PackedSiteInfo *EnabledSites;
};
#endif /* #if TPA */

#if !TPA

const ev_multi_int32 &ev_collect_fails (	int32 pgid,
				int32 thread_index,
				int32 max_fails,
				ev_multi_evc_ArrayId *fail_counts,
				ev_multi_int32 *num_counts,
				boolean single_exec = TRUE,
                		const ev_MinorId& minor_id = ev_MinorId::NIL,
                		const char *file = __FILE__,
                		unsigned32 line = __LINE__);
				
// validate function prototypes
boolean
validate_ev_collect_fails ( const char *method_name,
                            boolean runtime,
                            evc_Pgid pin_def,
                            const char *thread_index_name,     int32 thread_index,
                            const char *max_fails_name,        int32 max_fails,
                            const char *fail_counts_name,      ev_multi_evc_ArrayId *fail_counts,
                            const char *num_counts_name,       ev_multi_int32 *num_counts,
                            const char *single_exec_name,      boolean single_exec = TRUE,
                            const ev_MinorId& minor_id = ev_MinorId::NIL,
                            const char *file = __FILE__,
                            unsigned32 line = __LINE__);

#endif		/* #if !TPA */

#endif		/* ifndef EVE_COLLECTFAILS_HXX */
