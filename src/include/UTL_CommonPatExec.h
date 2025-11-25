#if !defined(UTL_COMMON_PAT_EXEC_H)
#define UTL_COMMON_PAT_EXEC_H

#if !defined(MULTI_INT32_HXX)
#include <Multi_Int32.hxx>
#endif

#if !defined(TESTER_CONFIG_H)
#endif

#if !defined(STAGE_DEPENDENCIES)
#include <stage_dependencies.h>
#endif

struct EVe_TPResultInfo {
    int32 result_size;    /* num elements used */
    int32 scan_bit;      /* holds the tpa scan chain bit value */
};

typedef struct {
    int32 PatternCount;
    int32 CpmPid;
    int32 CpmOffset;
    int32 DpmPid;
    int32 DpmOffset;
    int32 VSegmentId;
    unsigned char SiteNr;
} MultiSegmentResultRecord;

enum  ev_PattSysStatus {
    EVp_PAT_KAP_RUNNING,
    EVp_PAT_STOPPED,
    EVp_PAT_FORCE_STOP,
    EVp_PAT_UNABLE_FORCE_STOP
};

#if defined(TPA)
ev_PattSysStatus ev_CheckToStopPattern (bool lCheckHWMSCxt = false);
#endif		/* #if defined(TPA) */


struct EVe_TestPatternsResult {
    int32 pins[MAX_TESTER_PINS_ARRAYSIZE+1];	/* pin number of result - the last entry is used for sum where applicable */
    int32 attr[MAX_TESTER_PINS_ARRAYSIZE+1];	/* attributes of result (PASS or FAIL) - the last entry is used for sum where applicable */
					/* for DNT it holds PASS/FAIL info for SVM (X1) mode, and A-cycle PASS/FAIL info for DVM (X2) mode */
    int32 value[MAX_TESTER_PINS_ARRAYSIZE+1];	/* test result values */
					/* for DNT it holds PASS/FAIL info for DVM (X2) mode */
    EVe_TPResultInfo info;
    ev_multi_int32 pattern_count[EVr_NUM_TEST_COUNT_REGS];	/* test cycle counters A and B */
    ev_multi_int32 pattern_pid[EVr_MAX_PATTERN_TYPE];		/* end address pattern id */
    ev_multi_int32 pattern_offs[EVr_MAX_PATTERN_TYPE];		/* end address offset from id */
    ev_multi_int32 fail_word;
    ev_multi_int32 wf_source;		/* Waveform source for the current count */
    ev_multi_int32 fail_AB;		/* contains the 2 response log bits (OR'd for all pins) per site, used to determine A/B fails */
  EVe_TestPatternsResult();
    ev_multi_int32 segments;		/* +ve value indicate the segment failure, 0 indicate don't care, -ve value indicate needs more processing for resolving ambigous segment failures in time */
    MultiSegmentResultRecord ms_results[32];
    MultiSegmentResultRecord &GetMultiSegmentResultRecord (ev_SiteNumber site, int32 vsegment, boolean MarkSiteMultiSegment);
    void ResolveMultiSegmentFails (ev_SiteNumber site);
    void ClearAttrArray ();		/* clear the attr[] array to FR_DONT_CARE */
private:
    int32 num_ms_result_records;
};

#endif // !defined(UTL_COMMON_PAT_EXEC_H)
