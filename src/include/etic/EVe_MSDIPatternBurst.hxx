#ifndef EVE_MSDIPATTERNBURST_HXX
#define EVE_MSDIPATTERNBURST_HXX

/*
  Confidential and Proprietary.  Copyright 2006 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file is the header file for the EVe_MSDIPatternBurst class
  Created:      04/30/07 Brian Paulson
  Source:       /vobs/src/etic/EVe_MSDIPatternBurst.cxx

*/


#include <etic/BaseEtic.hxx>
#include <pattern_exec.hxx>
#include <SiteSegmentMap.hxx>
#include <CCTSupport.hxx>
#include <etic/EVe_Frequency.hxx>
#include </vobs/ltx_drivers/msd/etic/EVm_Include.h>  //for MSD enums

class EV_PWTBase;

class EVe_MSDIPatternBurst : public EVe_BaseEtic {
    enum TC_TPA_SyncFlag {
        CLEAR,
        READY,
        DONE,
        READY_NO_DLOG,
        ERROR
    };

    enum Which_DWBF {
        DWBF0 = 0x1,
        DWBF1 = 0x2,
        DWBF2 = 0x4,
        DWBF3 = 0x8,
        DWBF4 = 0x10,
        DWBF5 = 0x20,
        DWBF6 = 0x40,
        DWBF7 = 0x80
    };
    struct FailCountsFOM {
        int32 paired_tsfcda;
        int32 paired_tsfcdb;
        int32 failed_cpm_addr[2];
        int32 failed_dpm_addr[2];
        char which_dwbfs;
    };
    
  public:
    EVe_MSDIPatternBurst(int        patrow_index, 
        ev_RTLS_patt_control    analysis_mode, 
        ev_RTLS_expected        expect, 
        int                     ignore_count,
        const char*                   log_msg,
//        EVe_MSDIPatternBurstStruct* exec_info,
//        EV_Pgid                 pgid,
        const ev_MinorId&       minor_id,
        const char*             file,
        unsigned32              line,
        EVe_ExecPhase           exec_phase = EVe_EXEC_ALL_PHASES);

    boolean *GetResults();
#if !TPA
    ev_RTLS_types EticType() const;
//    void SetExec (EVe_MSDIPatternBurstStruct *exec_info);
//    EVe_MSDIPatternBurstStruct* GetExec ();
    void SetPgid (EV_Pgid pgid);
    void FormatBreakBefore(char* buf, int buflen) const;
    void FormatBreakAfter(char* buf, int buflen) const;
    int32 GetPatRowIndex() const;
    void UpdateTestSummaryLocal(const ev_multi_boolean &results) const;
    int     i_PatternCount(ev_RTLS_tc_counter_type p_type, ev_SiteNumber site = 1) const;
#endif
    virtual const ev_multi_boolean &i_GetResult () const;
    virtual boolean ParamCheck() const;
    virtual void TriggerAfterHook() const;
    virtual void LastTestHook() const;
    virtual  boolean GetSyncronousExecFlag();
    virtual  void Reset();
    virtual void UpdateCache(int section_id);
    virtual void UpdateFromCache(int section_id);

  private:
    int32           PatRowIndex;
    ev_RTLS_patt_control    DatalogMode;
    ev_RTLS_expected        Expect;
    char            LogMsg[128];
    int32           IgnCount;
    int32           NumRemainingActiveSites;
    EV_Pgid         Pgid;
    unsigned32          TriggerFlags;
    int             DatalogCount;
    TC_TPA_SyncFlag     TCSyncFlag;
    TC_TPA_SyncFlag     TPASyncFlag;
    ev_PackedSiteInfo       DatalogSite;                
    ev_PackedSiteInfo       EnabledSites;               
    ev_PackedSiteInfo       DisabledSites;              
    boolean         DatalogPerformed;
    boolean         ExecStatus;
    ev_multi_int32        FailDlogCount;
    EV_SiteSegmentMap       SiteQuadMapping;
    boolean         SiteQuadMapped;
    EVe_TestPatternsResult  Returns;
//    EVe_MSDIPatternBurstStruct  ExecObj;
    ev_tpa_num                  TpaIds;        // all TPAs for pgid
    ev_multi_int32                TPAsPerSite;   // all TPAs for pgid by site
    boolean         RunningBCycle;
    boolean         NormalMode;
    EVe_ExecPhase   Phase;         // represents execution phase - used when executed as a part of ConcurrentTest
#if TPA
    static int32                AIgnCount; // ignore fail count (FDM A&B cycle)
    static int32                BIgnCount;
#endif


#if defined(TPA)
  //    void     Execute ();
#endif
    ETIC_DECLARATIONS(EVe_MSDIPatternBurst);
};


#if !TPA

const ev_multi_boolean &
msdi_pattern_burst (const char* pattern_str,
		    const char* start_label_str,
		    ev_RTLS_patt_control analysis_mode,
		    ev_RTLS_expected expect,
		    int ignore_count,
		    const char* ignore_label_str,
		    const char* log_msg,
		    boolean run_to_end_flag = FALSE,
		    const ev_MinorId& minor_id = ev_MinorId::NIL,
		    const char *source_file = __FILE__,
		    unsigned32 line_num = __LINE__);
            
const ev_multi_boolean &
msdi_pattern_burst (const char* pattern_str,
		    const char* start_label_str,
		    ev_RTLS_patt_control analysis_mode,
		    ev_RTLS_expected expect,
		    int ignore_count,
		    const char* ignore_label_str,
		    boolean run_to_end_flag = FALSE,
		    const ev_MinorId& minor_id = ev_MinorId::NIL,
		    const char *source_file = __FILE__,
		    unsigned32 line_num = __LINE__);
            
const ev_multi_boolean &
msdi_pattern_burst (EVe_ExecPhase exec_phase,
		    const char* pattern_str,
		    const char* start_label_str,
		    ev_RTLS_patt_control analysis_mode,
		    ev_RTLS_expected expect,
		    int ignore_count,
		    const char* ignore_label_str,
		    const char* log_msg,
		    boolean run_to_end_flag = FALSE,
		    const ev_MinorId& minor_id = ev_MinorId::NIL,
		    const char *source_file = __FILE__,
		    unsigned32 line_num = __LINE__);

const ev_multi_boolean &
msdi_pattern_burst (EVe_ExecPhase exec_phase,
		    const char* pattern_str,
		    const char* start_label_str,
		    ev_RTLS_patt_control analysis_mode,
		    ev_RTLS_expected expect,
		    int ignore_count,
		    const char* ignore_label_str,
		    boolean run_to_end_flag = FALSE,
		    const ev_MinorId& minor_id = ev_MinorId::NIL,
		    const char *source_file = __FILE__,
		    unsigned32 line_num = __LINE__);

const ev_multi_boolean &
msdi_wait_pattern_burst (ev_RTLS_patt_control analysis_mode,
		    const char* log_msg,
		    ev_multi_boolean* stopped,
		    double timeout = TR_NO_FLOAT,
		    ev_SiteInfo site_list = ev_SiteInfo(ev_ActiveSites),
		    boolean site_list_valid = FALSE,
		    MSD_PATTERN_WAIT_MODE wait_mode = MSD_WAIT_BURST,
		    const char *source_file = __FILE__,
		    unsigned32 line_num = __LINE__);
            
void
Msdi_Exec_Pattern_Burst (EVe_ExecPhase exec_phase,
		    const char* pattern_str,
		    const char* start_label_str,
		    const char *source_file,
		    unsigned32 line_num);

void
msdi_exec_pattern_burst (EVe_ExecPhase exec_phase,
		    const char* pattern_str,
		    const char* start_label_str,
		    const char *source_file = __FILE__,
		    unsigned32 line_num = __LINE__);

void setup_msdi_pattern_burst (const char *pat, 
			       const char *label, 
			       const char *trg_label,
			       const ev_MinorId& minor_id, 
			       const char *source_file, 
			       unsigned32 line_num);

#endif //#if !TPA
#endif



