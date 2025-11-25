#ifndef EVE_BITMAP_HXX
#define EVE_BITMAP_HXX
//
// Copyright (C) Trillium A Division of LTX 1996-97
//               ALL RIGHTS RESERVED
//
// Author: Mark Deome 
// Module: EVe_BitMap.hxx
// Created: June 16, 1999.
// Description:  ETIC to support interim BitMap solution for
//               FusionHF.
//
// History:

#include <etic/BaseEtic.hxx>
#include <pattern_exec.hxx>
#include <MemoryBitMap.hxx>

#include <Vx6_MemoryDescriptor.hxx>

class EV_BitMapContainer;
class EV_MemoryDescriptor;

#define EVe_BufferSize 	1024

class EVe_BitMap : public EVe_BaseEtic {
private:
    struct BitMapRecord {
	int32 fail_count;
	int32 data[(EV_MAX_POSSIBLE_TESTER_PINS / 32) + 2];
    };
    struct FailCountsFOM {
        int32 paired_tsfcda;
        char which_dwbfs;
    };
public:
#if !TPA
    EVe_BitMap (//EVO_Thread *thread,
		EV_BitMapContainer *bit_map_holder,
		EV_MemoryDescriptor *desc,
		tr_float_t data_retention_time,
		tr_float_t time_out,
		EV_BitMapCollection bit_map_mode,
		int mem_id,
		int x_tot,
		int y_tot,
		int z_tot,
                EVe_TestPatternsStruct &exec_info,
                EV_Pgid pgid,
		int max_fail_to_log,
                const ev_MinorId& minor_id,
                const char *file,
                unsigned32 line);

    unsigned32 GetDataFromTpa (EV_MemoryPageDescriptor * PageDesc, unsigned32 &Site, unsigned32 &Dloc, unsigned32 &fail_word, unsigned32 &Xloc, unsigned32 &Yloc, unsigned32 &Zloc, unsigned32 &page_index);
    // Public interface to certain information contained in ev_PackedSiteInfo.  These data are
    // required for Regcap Burst Read
    boolean ES_IsSiteSet(ev_SiteNumber site) const;
    void ES_RemoveSite(ev_SiteNumber site);
    int ES_NumberOfSites(void);
    int GetMaxFailToLog(void);

#else
    boolean CheckSites ();
    void EntrySetup ();					/* setup before execution */
    void ExitService (boolean Execute_MTO);				/* clean back up after execution */
    void GetResultsFailData ();
    boolean NotifyReadyForBitMap(void);
    boolean WaitForBitMapDone(void);
    int32 SimulateLogs (int exec_num);			/* used for internal testing */
#endif

private:
#if !TPA
//    EVO_Thread			*Thread;		/* Which thread is used */
#else
//    void			*Thread;
#endif
    EV_Pgid			Pgid;			/* Pins of FLM channels */
    int				Latency;		/* DUT latency offset */
    int				MemId;			/* Memory Descriptor id */
    int				XSize;			/* size of X bus */
    int				YSize;			/* size of Y bus */
    int				ZSize;			/* size of Z bus */
    int 			BitMapPin;		/* Need the fail injection pin */
    EV_BitMapCollection		BitMapMode;		/* BitMap collection mode */
    int				MaxFailToLog;		/* Hook up to MEMtest Max_fail_to_log field */
#if !TPA
    EV_BitMapContainer		*BitMapHolder;		/* Pointer to BitMap object */
    EV_MemoryDescriptor 	*MemDesc;		/* Info of MUT */
    EVm_BitLookup 		*BitLookup;		/* fail bit to data and site lookup */
#else
    void			*BitMapHolder;		/* Not understood in TPA */
    void		 	*MemDesc;
    void			*BitLookup;
#endif
    int				NumBitLookup;		/* size of fail bit lookup */
    EVe_TestPatternsStruct 	ExecObj;		/* Pattern execution information */
    boolean			NoError;		/* Only continue if no error */
    ev_PackedSiteInfo		EnabledSites;		/* For running multiple sites */
    tr_float_t			DataRetentionTime;	/* Hook up to MEMtest data_retention_time field */
    tr_float_t			TimeOut;		/* Timeout after this amount of collection */
    ev_multi_boolean		Results;		/* Pass / Fail per site */
    int				NumDataWords;		/* A fail record is a variable sized array */
    EVe_TestPatternsResult 	Returns;
    volatile int		WritePtr;		/* Where TPA is writing to */
    volatile int		ReadPtr;		/* Where Ev_exec has read from */
    volatile int		LastWritePtr;		/* Where Ev_exec is done */
    volatile int 		Buff [EVe_BufferSize];	/* rotating buffer */
    volatile boolean		Abort;			/* if Fail Logging limit is reached */
    volatile boolean 		TpaSendEvtcSwitch;	/* TRUE to tell evtc to switch to MTO method */
    volatile boolean		TpaWaitSwitch;		/* TRUE to tell tpa that evtc switched to MTO method */
    volatile boolean 		TpaSendEvtcRCSwitch;	/* TRUE to tell evtc to switch to RegCap MTO method */
    volatile boolean		TpaWaitRCSwitch;	/* TRUE to tell tpa that evtc switched to RegCap MTO method */
    volatile boolean            TpaDataXferFlag;        /* TRUE to tell evtc data is transferred, ready to process */
    volatile boolean            TpaDataXferAck;         /* TRUE to tell tpa processing is started, FALSE when processing done */
    volatile boolean		ForceSwMTO;		/* TRUE if EV_SW_MTO env is set. */
    volatile boolean		ForceHwMTO;		/* TRUE if EV_HW_MTO env is set. */
    volatile boolean            ForceNoREGCAP;          /* True if EV_NO_REGCAP_FLMY env is set */
    volatile boolean            RegCapHWOK;             /* TRUE if RegCap enabled Hw is present */
    volatile EV_PECLookups      SpLookup[32];           /* Site and pin from each PEC channel */
    volatile EV_RegCapToPECLookup RcLookup[32];         /* Regcap pin to PEC channel */
    volatile EV_RegCapInfo      RcInfo;                 /* Regcap configuration info */

    virtual void TriggerAfterHook() const;
    virtual void FormatBreakAfter(char* buf, int buflen) const;
    virtual void DataLog(FILE *, int) const;
    virtual const ev_multi_boolean &i_GetResult () const;
    virtual boolean AllSitesPassed() const;
    virtual ev_RTLS_types EticType() const;
#if !TPA   
    boolean IsRegCapOK(void);
#endif

    ETIC_DECLARATIONS(EVe_BitMap);
};

#if !TPA
ev_multi_boolean ev_bit_map (	int thread_index, 
				EV_BitMapContainer *bit_map_holder,
				EV_BitMapCollection CollectionMode = EVM_NoBitMap,
				int max_fail_to_log = TR_NO_INT,
				tr_float_t data_retention_time = TR_NO_FLOAT,
				tr_float_t time_out = TR_NO_FLOAT,
                		const ev_MinorId& minor_id = ev_MinorId::NIL,
                		const char *file = __FILE__,
                		unsigned32 line = __LINE__);


#endif		/* #if !TPA */

#endif		/* ifndef EVE_BITMAP_HXX */
