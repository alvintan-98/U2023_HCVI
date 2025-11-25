//
// Copyright (C) LTX 1995-2001
//               ALL RIGHTS RESERVED
//
// Author: Gerald Chan 
// Module: EVe_TestPatternConinue.hxx
// Created: Jan 16, 1995
// Description:
//
//    6- 1-95  JFA  Added Callback function declaration.
//   11-06-95  vas  Revised for D100 multiple TPAs
//    4-08-97  RST  Added AutoProfiler.
//    7- 6-01  JFA  Added support to datalog message.
//   11-17-03  GLM  Added validate functions.
//    4-25-07  GLM  Added external ProfilerTimers

#ifndef EVE_TEST_PATTERN_CONTINUE_HXX
#define EVE_TEST_PATTERN_CONTINUE_HXX
 
#include <etic/BaseEtic.hxx>
#include "string.h"
#include "UTL_CommonPatExec.h"
#include <SiteSegmentMap.hxx>

class EVe_TestPatternContinue : public EVe_BaseEtic {
  public:
    enum Action_E {
        START,
        STOP
    };
    enum Status_E {
        NO_ERROR,
        PATTERN_STOP_BEFORE_CONTINUOUS,
        PATTERN_RESTART_FAILED,
        GLOBAL_FAIL_RESPONSE_LOG_MISMATCH
    };
    enum TC_TPA_SyncFlag {
        CLEAR,
        READY,
        DONE
    };

    EVe_TestPatternContinue(EVe_TestPatternContinue::Action_E action,
        int               thread_index,
	boolean           datalog_control,
        EV_Pgid           pgid,
        const char*             log_msg,
        const ev_MinorId& minor_id,
        const char*       file,
        unsigned32        line);

    virtual void TriggerAfterHook() const;
    virtual void FormatBreakBefore(char *,int) const;
#if !TPA
    const ev_multi_boolean &i_GetResult () const;
    ev_RTLS_types EticType () const;
    void FormatBreakAfter (char *buff, int) const;
    void DataLog (FILE *, int mode = 0) const;
    void UpdateTestSummaryLocal(const ev_multi_boolean& results) const;
    EVe_TestPatternContinue::Status_E GetStatus () const;

    EV_Pgid     i_ResultPins (int channel) const;
    boolean     i_ResultAttr(EV_Pgid pin, ev_SiteNumber site) const;
    void        i_ResultAttr(EV_Pgid pin, ev_multi_boolean& attr) const;
    int         i_ResultInt(EV_Pgid pin, ev_SiteNumber site) const;
    void        i_ResultInt(EV_Pgid pin, ev_multi_int32 &int_value) const;
    int         i_ResultSize() const;
    int         i_PatternCount(ev_RTLS_tc_counter_type p_type, ev_SiteNumber site = 1) const;
    int         i_PatternPid(ev_RTLS_pattern_type p_type, ev_SiteNumber site = 1) const;
    int         i_PatternOffs(ev_RTLS_pattern_type p_type, ev_SiteNumber site = 1) const;
    int     	i_ScanRegNum(ev_SiteNumber site = 1) const;
    int     	i_ScanBitNum(ev_SiteNumber site = 1) const;
    int         i_FailWord(ev_SiteNumber site = 1) const;
#endif

  private:
#if defined (TPA)

    void ExecuteTS ();				 	

#else


#endif
    Action_E            Action;
    int             ThreadIndex;
    boolean         DlogDisable;
    EV_Pgid         Pgid;
    unsigned32          TriggerFlags;
    int             NumRemainingActiveSites;
    EV_SiteSegmentMap       SiteQuadMapping;
    boolean         SiteQuadMapped;
    ev_PackedSiteInfo       DisabledSites;
    ev_PackedSiteInfo       ActiveSitesOnEntry;
    ev_PackedSiteInfo       DatalogSites;
    boolean         AtLeastOneSiteFailed;
    Status_E            ExecStatus;
    reg_names           BusyReg;
    ev_multi_boolean        Results;
    EVe_TestPatternsResult  Returns;
    ev_tpa_num                  TpaIds;        // all TPAs for pgid
    ev_multi_int32                TPAsPerSite;   // all TPAs for pgid by site
    ev_PackedSiteInfo       FailedSites;
    TC_TPA_SyncFlag             TCSyncFlag;
    TC_TPA_SyncFlag             TPASyncFlag;
    boolean         DatalogPerformed;
    int32           DatalogCount;
    boolean                     RunningBCycle;
    char LogMsg[128];

    ETIC_DECLARATIONS (EVe_TestPatternContinue);
};

#if !TPA

const ev_multi_boolean &
test_pattern_continue (const ev_MinorId& minor_id = ev_MinorId::NIL,
      const char *source_file      = __FILE__,
      unsigned32 line_num        = __LINE__);

const ev_multi_boolean &
test_pattern_continue (const char* log_msg,
      const ev_MinorId& minor_id = ev_MinorId::NIL,
      const char *source_file      = __FILE__,
      unsigned32 line_num        = __LINE__);

const ev_multi_boolean &
test_pattern_continue (boolean datalog_control,
      const char* log_msg,
      const ev_MinorId& minor_id = ev_MinorId::NIL,
      const char *source_file      = __FILE__,
      unsigned32 line_num        = __LINE__);

boolean 
validate_test_pattern_continue ( const char *method_name,
                                 boolean runtime,
                                 const char *datalog_control_name,  boolean datalog_control,
                                 const char *log_msg_name,          const char* log_msg,
                                 const ev_MinorId& minor_id = ev_MinorId::NIL,
                                 const char *source_file      = __FILE__,
                                 unsigned32 line_num        = __LINE__);

boolean 
validate_test_pattern_continue ( const char *method_name,
                                 boolean runtime,
                                 const char *log_msg_name,          const char* log_msg,
                                 const ev_MinorId& minor_id = ev_MinorId::NIL,
                                 const char *source_file      = __FILE__,
                                 unsigned32 line_num        = __LINE__);
boolean 
validate_test_pattern_continue ( const char *method_name,
                                 boolean runtime,
                                 const ev_MinorId& minor_id = ev_MinorId::NIL,
                                 const char *source_file      = __FILE__,
                                 unsigned32 line_num        = __LINE__);

void
stop_test_pattern_continue (const ev_MinorId& minor_id = ev_MinorId::NIL,
      const char *source_file      = __FILE__,
      unsigned32 line_num        = __LINE__);

const ev_multi_boolean &
continuous_pattern (const ev_MinorId& minor_id = ev_MinorId::NIL,
      const char *source_file      = __FILE__,
      unsigned32 line_num        = __LINE__);

void
continuous_pattern_stop (const ev_MinorId& minor_id = ev_MinorId::NIL,
      const char *source_file      = __FILE__,
      unsigned32 line_num        = __LINE__);
      
#endif
#endif
