//
// Copyright (C) LTX 1995-2001
//               ALL RIGHTS RESERVED
//
// Author: Gerald Chan
// Module: EVe_TestPatterns.hxx
// Created: Jan 16, 1995
// Description:
//
//     6- 1-95  JFA  Added Callback function declaration.
//     6-29-95  JWY  Added ParamCheck()
//    10-30-95  vas  Revised for D100 multiple TPAs
//    12-05-95  vas  Added member TPAsPerSite
//     9-03-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     7- 5-01  JFA  Added support to datalog message.
//    11-14-03  GLM  Added validate functions.
//     4-25-07  GLM  Added external ProfilerTimers

#ifndef EVE_TEST_PATTERNS_HXX
#define EVE_TEST_PATTERNS_HXX

#include <etic/BaseEtic.hxx>
#include <pattern_exec.hxx>
#include <SiteSegmentMap.hxx>

class EV_PWTBase;

class EVe_TestPatterns : public EVe_BaseEtic {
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
    EVe_TestPatterns(int        thread_index, 
        ev_RTLS_patt_control    analysis_mode, 
        ev_RTLS_expected        expect, 
        int                     ignore_count,
        const char*                   log_msg,
        tr_float_t              data_retention_time,
        EVe_TestPatternsStruct* exec_info,
        EV_Pgid                 pgid,
        const ev_MinorId&       minor_id,
        const char*             file,
        unsigned32              line,
        EVe_ExecPhase           exec_phase = EVe_EXEC_ALL_PHASES);

    boolean *GetResults();
    virtual const ev_multi_boolean &i_GetResult () const;
    virtual void TriggerAfterHook() const;
    virtual void LastTestHook() const;
    virtual boolean ParamCheck() const;
    virtual boolean AllSitesPassed() const;
#if !TPA
    void DataLog (FILE *file, int mode = 0) const;
    void FormatBreakBefore(char* buf, int buflen) const;
    void FormatBreakAfter(char* buf, int buflen) const;
    ev_RTLS_types EticType() const;
    EV_Pgid i_ResultPins (int channel) const;
    boolean i_ResultAttr(EV_Pgid pin, ev_SiteNumber site) const;
    void    i_ResultAttr(EV_Pgid pin, ev_multi_boolean& attr) const;
    int     i_ResultInt(EV_Pgid pin, ev_SiteNumber site) const;
    void    i_ResultInt(EV_Pgid pin, ev_multi_int32 &int_value) const;
    int     i_ResultSize() const;
    int     i_PatternCount(ev_RTLS_tc_counter_type p_type, ev_SiteNumber site = 1) const;
    int     i_PatternPid(ev_RTLS_pattern_type p_type, ev_SiteNumber site = 1) const;
    int     i_PatternOffs(ev_RTLS_pattern_type p_type, ev_SiteNumber site = 1) const;
    int     i_ScanRegNum(ev_SiteNumber site = 1) const;
    int     i_ScanBitNum(ev_SiteNumber site = 1) const;
    int     i_FailWord(ev_SiteNumber site = 1) const;

#else
#endif

  private:
    int32           ThreadIndex;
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
    EVe_TestPatternsStruct  ExecObj;
    ev_tpa_num                  TpaIds;        // all TPAs for pgid
    ev_multi_int32                TPAsPerSite;   // all TPAs for pgid by site
    boolean         RunningBCycle;
    tr_float_t          DataRetentionTime;
    boolean         NormalMode;
    EVe_ExecPhase   Phase;         // represents execution phase - used when executed as a part of ConcurrentTest
#if TPA
    static int32                AIgnCount; // ignore fail count (FDM A&B cycle)
    static int32                BIgnCount;
#endif

    virtual  boolean GetSyncronousExecFlag();
    virtual  void Reset();
    virtual void UpdateCache(int section_id);
    virtual void UpdateFromCache(int section_id);

#if !TPA
#else
    
    
    void     ExecuteTS ();
#endif
    ETIC_DECLARATIONS(EVe_TestPatterns);
};


#if !TPA

extern const ev_multi_boolean &
Test_Patterns (int thread_index, 
        ev_RTLS_patt_control analysis_mode, 
        ev_RTLS_expected expect, 
        int ignore_count,
        tr_float_t data_retention_time,
        const ev_MinorId& minor_id,
        const char *source_file,
        unsigned32 line_num);

extern const ev_multi_boolean &
Test_Patterns (int thread_index, 
        ev_RTLS_patt_control analysis_mode, 
        ev_RTLS_expected expect, 
        int ignore_count,
        const char* log_msg,
        tr_float_t data_retention_time,
        const ev_MinorId& minor_id,
        const char *source_file,
        unsigned32 line_num);

extern const ev_multi_boolean &
Test_Patterns (EVe_ExecPhase exec_phase,
	       int thread_index, 
	       ev_RTLS_patt_control analysis_mode, 
	       ev_RTLS_expected expect, 
	       int ignore_count,
	       tr_float_t data_retention_time,
	       const ev_MinorId& minor_id,
	       const char *source_file,
	       unsigned32 line_num,
	       boolean force_default_exec_mode);

extern const ev_multi_boolean &
Test_Patterns (EVe_ExecPhase exec_phase,
	       int thread_index, 
	       ev_RTLS_patt_control analysis_mode, 
	       ev_RTLS_expected expect, 
	       int ignore_count,
	       const char* log_msg,
	       tr_float_t data_retention_time,
	       const ev_MinorId& minor_id,
	       const char *source_file,
	       unsigned32 line_num,
	       boolean force_default_exec_mode);


const ev_multi_boolean &
test_patterns(int thread_index, 
        ev_RTLS_patt_control analysis_mode, 
        ev_RTLS_expected expect, 
        int ignore_count,
        tr_float_t data_retention_time = TR_NO_FLOAT,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);
        
const ev_multi_boolean &
test_patterns(int thread_index, 
        ev_RTLS_patt_control analysis_mode, 
        ev_RTLS_expected expect, 
        int ignore_count,
        const char* log_msg,
        tr_float_t data_retention_time = TR_NO_FLOAT,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);

const ev_multi_boolean &
test_patterns(EVe_ExecPhase exec_phase,
	      int thread_index, 
	      ev_RTLS_patt_control analysis_mode, 
	      ev_RTLS_expected expect, 
	      int ignore_count,
	      tr_float_t data_retention_time = TR_NO_FLOAT,
	      const ev_MinorId& minor_id = ev_MinorId::NIL,
	      const char *source_file = __FILE__,
	      unsigned32 line_num = __LINE__,
	      boolean force_default_exec_mode = FALSE);

const ev_multi_boolean &
test_patterns(EVe_ExecPhase exec_phase,
	      int thread_index, 
	      ev_RTLS_patt_control analysis_mode, 
	      ev_RTLS_expected expect, 
	      int ignore_count,
	      const char* log_msg,
	      tr_float_t data_retention_time = TR_NO_FLOAT,
	      const ev_MinorId& minor_id = ev_MinorId::NIL,
	      const char *source_file = __FILE__,
	      unsigned32 line_num = __LINE__,
	      boolean force_default_exec_mode = FALSE);


#endif//#if !TPA
#endif
